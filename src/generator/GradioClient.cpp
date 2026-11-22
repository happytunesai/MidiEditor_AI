#include "GradioClient.h"

#include <QHash>
#include <QHostAddress>
#include <QHttpMultiPart>
#include <QHttpPart>
#include <QJsonDocument>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QRandomGenerator>
#include <QUrlQuery>

#include <memory>

namespace {

constexpr int kJsonTimeoutMs = 60000;
// The queue stream sends a heartbeat every 15 s, so 120 s of silence means the
// connection is gone (inactivity timeout, not a cap on the generation time).
constexpr int kStreamInactivityMs = 120000;
// No answer of a Gradio app comes near this: a generated MIDI file has a few
// hundred KB, /config a few MB. The limit only keeps a broken or hostile
// server from filling the memory.
constexpr qint64 kMaxBodyBytes = 32 * 1024 * 1024;
constexpr int kMaxServerTextChars = 500;
// Bytes of a body that are looked at for an error text (UTF-8: more than
// kMaxServerTextChars characters cannot be needed from it).
constexpr int kMaxServerTextBytes = 4 * kMaxServerTextChars;
const char kTooLarge[] = "tooLarge";

// Aborts the reply once its body outgrows kMaxBodyBytes; describeReplyError()
// then reports the message instead of a timeout.
void limitBody(QNetworkReply *reply, const QString &message) {
    auto stopWhenTooLarge = [reply, message](qint64 received) {
        if (received > kMaxBodyBytes && reply->isRunning()) {
            reply->setProperty(kTooLarge, message);
            reply->abort();
        }
    };
    QObject::connect(reply, &QNetworkReply::downloadProgress, reply,
                     [stopWhenTooLarge](qint64 received, qint64) { stopWhenTooLarge(received); });
    // The progress signal comes only every 100 ms or so, time enough for a
    // fast server to send far more. These bodies are read once they are
    // complete, so what waits in the reply is the size so far.
    QObject::connect(reply, &QNetworkReply::readyRead, reply,
                     [reply, stopWhenTooLarge]() { stopWhenTooLarge(reply->bytesAvailable()); });
}

QString answerTooLarge() {
    return GradioClient::tr("The server's answer is larger than %1 MB.")
        .arg(kMaxBodyBytes / (1024 * 1024));
}

} // namespace

GradioClient::GradioClient(QObject *parent)
    : QObject(parent), _nam(new QNetworkAccessManager(this)) {
}

GradioClient::~GradioClient() {
    cancel();
}

void GradioClient::setRootUrl(const QUrl &root) {
    _root = root;
}

QUrl GradioClient::rootUrl() const {
    return _root;
}

void GradioClient::setToken(const QString &token) {
    _token = token.trimmed();
}

void GradioClient::setApiPrefix(const QString &prefix) {
    _prefix = prefix;
}

QString GradioClient::apiPrefix() const {
    return _prefix;
}

bool GradioClient::busy() const {
    for (const QPointer<QNetworkReply> &r : _replies) {
        if (r && r->isRunning()) {
            return true;
        }
    }
    return false;
}

QNetworkRequest GradioClient::makeRequest(const QUrl &url) const {
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::UserAgentHeader, QStringLiteral("MidiEditor AI"));
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute,
                         QNetworkRequest::NoLessSafeRedirectPolicy);
    request.setTransferTimeout(kJsonTimeoutMs);
    if (!_token.isEmpty() && sendsTokenTo(url, _root)) {
        request.setRawHeader("Authorization", "Bearer " + _token.toUtf8());
        // and never on to another host
        request.setAttribute(QNetworkRequest::RedirectPolicyAttribute,
                             QNetworkRequest::SameOriginRedirectPolicy);
    }
    return request;
}

bool GradioClient::sendsTokenTo(const QUrl &url, const QUrl &root) {
    // Never in clear text: over plain http everyone on the network path could
    // read the token, and a redirect to https comes only after it was sent.
    const QLatin1String https("https");
    if (url.scheme() != https || !isHuggingFaceHost(url)) {
        return false;
    }
    // The configured Space itself and the Hub's own API - not a host a server
    // names in its answer (a file URL on another Space would get the token).
    const QString host = url.host().toLower();
    return host == QLatin1String("huggingface.co")
        || (root.scheme() == https && isHuggingFaceHost(root) && host == root.host().toLower());
}

QUrl GradioClient::apiUrl(const QString &path) const {
    return QUrl(baseOf(_root) + _prefix + path);
}

void GradioClient::trackReply(QNetworkReply *reply) {
    for (int i = _replies.size() - 1; i >= 0; --i) {
        if (!_replies[i]) {
            _replies.removeAt(i);
        }
    }
    _replies.append(reply);
}

void GradioClient::cancel() {
    ++_generation;
    const QList<QPointer<QNetworkReply>> replies = _replies;
    _replies.clear();
    for (const QPointer<QNetworkReply> &r : replies) {
        if (r) {
            r->abort();
        }
    }
}

QString GradioClient::describeReplyError(QNetworkReply *reply, const QByteArray &body) {
    // Our own cancel() never gets here (the generation check drops it): an
    // abort is the transfer timeout or a download that grew too large.
    if (reply->error() == QNetworkReply::OperationCanceledError) {
        const QString tooLarge = reply->property(kTooLarge).toString();
        return !tooLarge.isEmpty()
            ? tooLarge
            : tr("No answer from the server for %1 s.").arg(kJsonTimeoutMs / 1000);
    }
    const int status = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
    QString detail;
    const QJsonDocument doc = QJsonDocument::fromJson(body);
    if (doc.isObject()) {
        const QJsonObject o = doc.object();
        const QJsonValue d = o.value(QStringLiteral("detail"));
        detail = d.isString() ? d.toString()
                              : o.value(QStringLiteral("error")).toString();
    }
    if (detail.isEmpty() && !body.isEmpty()) {
        detail = QString::fromUtf8(body.left(kMaxServerTextBytes));
    }
    QString text = status > 0 ? QStringLiteral("HTTP %1").arg(status) : reply->errorString();
    const QString said = serverText(detail);
    if (!said.isEmpty()) {
        text += QStringLiteral(". ") + said;
    }
    return text;
}

void GradioClient::getJson(const QUrl &url, JsonCallback done) {
    QNetworkReply *reply = _nam->get(makeRequest(url));
    limitBody(reply, answerTooLarge());
    trackReply(reply);
    const int gen = _generation;
    connect(reply, &QNetworkReply::finished, this, [this, reply, gen, done]() {
        reply->deleteLater();
        if (gen != _generation) {
            return;
        }
        const QByteArray body = reply->readAll();
        if (reply->error() != QNetworkReply::NoError) {
            done(false, QJsonObject(), describeReplyError(reply, body));
            return;
        }
        const QJsonDocument doc = QJsonDocument::fromJson(body);
        if (!doc.isObject()) {
            done(false, QJsonObject(), tr("The server did not answer with JSON."));
            return;
        }
        done(true, doc.object(), QString());
    });
}

void GradioClient::fetchConfig(JsonCallback done) {
    // Every run starts here. A root that download() would refuse is turned
    // down now and not after the generation, when the GPU time is spent.
    if (!acceptsFileUrl(_root, _root)) {
        const QString error =
            tr("The server address %1 cannot be used: a server on another computer needs an "
               "https address (plain http works only for a server on this computer, for "
               "example http://127.0.0.1:7860).")
                .arg(_root.toDisplayString().left(120));
        const int gen = _generation;
        QMetaObject::invokeMethod(this, [this, gen, done, error]() {
            if (gen == _generation) {
                done(false, QJsonObject(), error);
            }
        }, Qt::QueuedConnection);
        return;
    }
    getJson(QUrl(baseOf(_root) + QStringLiteral("/config")), done);
}

void GradioClient::fetchSpaceInfo(const QString &spaceId, JsonCallback done) {
    getJson(QUrl(QStringLiteral("https://huggingface.co/api/spaces/") + spaceId), done);
}

void GradioClient::upload(const QByteArray &bytes, const QString &fileName, UploadCallback done) {
    auto *multi = new QHttpMultiPart(QHttpMultiPart::FormDataType);
    QHttpPart part;
    part.setHeader(QNetworkRequest::ContentDispositionHeader,
                   QStringLiteral("form-data; name=\"files\"; filename=\"%1\"").arg(fileName));
    part.setHeader(QNetworkRequest::ContentTypeHeader, QStringLiteral("audio/midi"));
    part.setBody(bytes);
    multi->append(part);

    QNetworkReply *reply = _nam->post(makeRequest(apiUrl(QStringLiteral("/upload"))), multi);
    multi->setParent(reply);
    limitBody(reply, answerTooLarge());
    trackReply(reply);
    const int gen = _generation;
    connect(reply, &QNetworkReply::finished, this, [this, reply, gen, done]() {
        reply->deleteLater();
        if (gen != _generation) {
            return;
        }
        const QByteArray body = reply->readAll();
        if (reply->error() != QNetworkReply::NoError) {
            done(false, QString(), describeReplyError(reply, body));
            return;
        }
        QString error;
        const QString path = parseUploadResponse(body, &error);
        done(!path.isEmpty(), path, error);
    });
}

void GradioClient::predict(int fnIndex, const QJsonArray &data, const QString &sessionHash,
                           MessageCallback onMessage, PredictCallback done) {
    QJsonObject body;
    body[QStringLiteral("data")] = data;
    body[QStringLiteral("event_data")] = QJsonValue::Null;
    body[QStringLiteral("fn_index")] = fnIndex;
    body[QStringLiteral("trigger_id")] = QJsonValue::Null;
    body[QStringLiteral("session_hash")] = sessionHash;

    QNetworkRequest request = makeRequest(apiUrl(QStringLiteral("/queue/join")));
    request.setHeader(QNetworkRequest::ContentTypeHeader, QStringLiteral("application/json"));
    QNetworkReply *reply = _nam->post(request, QJsonDocument(body).toJson(QJsonDocument::Compact));
    limitBody(reply, answerTooLarge());
    trackReply(reply);
    const int gen = _generation;
    connect(reply, &QNetworkReply::finished, this,
            [this, reply, gen, sessionHash, onMessage, done]() {
        reply->deleteLater();
        if (gen != _generation) {
            return;
        }
        const QByteArray answer = reply->readAll();
        if (reply->error() != QNetworkReply::NoError) {
            done(false, QJsonArray(), describeReplyError(reply, answer));
            return;
        }
        const QString eventId =
            QJsonDocument::fromJson(answer).object().value(QStringLiteral("event_id")).toString();
        if (eventId.isEmpty()) {
            const QString said = serverText(QString::fromUtf8(answer.left(kMaxServerTextBytes)));
            done(false, QJsonArray(),
                 said.isEmpty() ? tr("The Space did not accept the request.")
                                : tr("The Space did not accept the request. %1").arg(said));
            return;
        }
        openStream(gen, sessionHash, eventId, onMessage, done);
    });
}

void GradioClient::openStream(int generation, const QString &sessionHash, const QString &eventId,
                              MessageCallback onMessage, PredictCallback done) {
    QUrl url = apiUrl(QStringLiteral("/queue/data"));
    QUrlQuery query;
    query.addQueryItem(QStringLiteral("session_hash"), sessionHash);
    url.setQuery(query);
    QNetworkRequest request = makeRequest(url);
    request.setRawHeader("Accept", "text/event-stream");
    request.setRawHeader("Cache-Control", "no-cache");
    request.setTransferTimeout(kStreamInactivityMs);

    struct StreamState {
        QByteArray buffer;
        qsizetype searched = 0; ///< leading bytes known to hold no end of an event
        bool finished = false;
    };
    auto state = std::make_shared<StreamState>();
    QNetworkReply *reply = _nam->get(request);
    trackReply(reply);

    // Feeds the buffered SSE events through the message handler until one of
    // them finishes the call (then done() has been called exactly once).
    auto pump = [this, generation, state, eventId, onMessage, done, reply]() {
        if (generation != _generation || state->finished) {
            return;
        }
        for (const QByteArray &payload : takeSseData(state->buffer)) {
            const QJsonDocument doc = QJsonDocument::fromJson(payload);
            if (!doc.isObject()) {
                continue;
            }
            const QJsonObject msg = doc.object();
            const Completion c = interpretMessage(msg, eventId);
            if (c.finished) {
                state->finished = true;
                done(c.ok, c.data, c.error);
                // The server closes the stream after close_stream anyway; drop
                // it now so the connection is free for the next call.
                QMetaObject::invokeMethod(reply, "abort", Qt::QueuedConnection);
                return;
            }
            if (msg.value(QStringLiteral("event_id")).toString() == eventId && onMessage) {
                onMessage(msg);
            }
        }
        // The complete events are gone: what is left is ONE unfinished event.
        // The inactivity timeout never ends a stream that keeps sending bytes
        // without a blank line, so the size has to.
        if (state->buffer.size() > kMaxBodyBytes) {
            state->finished = true;
            state->buffer.clear();
            done(false, QJsonArray(),
                 tr("The server sent more than %1 MB without completing a message.")
                     .arg(kMaxBodyBytes / (1024 * 1024)));
            QMetaObject::invokeMethod(reply, "abort", Qt::QueuedConnection);
        }
    };
    connect(reply, &QNetworkReply::readyRead, this, [reply, state, pump]() {
        if (state->finished) {
            return; // the abort is queued; nothing is collected any more
        }
        state->buffer += reply->readAll();
        if (state->buffer.size() <= kMaxBodyBytes
                && !GradioClient::hasEventEnd(state->buffer, state->searched)) {
            return;
        }
        // pump() takes the complete events out (or ends the call over the
        // size limit): what stays in the buffer has not been searched.
        state->searched = 0;
        pump();
    });
    connect(reply, &QNetworkReply::finished, this,
            [this, reply, generation, state, pump, done]() {
        reply->deleteLater();
        if (generation != _generation || state->finished) {
            return;
        }
        state->buffer += reply->readAll();
        // A last event without its trailing blank line still counts.
        state->buffer += "\n\n";
        pump();
        if (state->finished) {
            return;
        }
        state->finished = true;
        if (reply->error() != QNetworkReply::NoError
                && reply->error() != QNetworkReply::OperationCanceledError) {
            done(false, QJsonArray(), describeReplyError(reply, QByteArray()));
        } else if (reply->error() == QNetworkReply::OperationCanceledError) {
            done(false, QJsonArray(),
                 tr("The connection to the Space timed out (no data for %1 s).")
                     .arg(kStreamInactivityMs / 1000));
        } else {
            done(false, QJsonArray(), tr("The Space closed the connection before the result arrived."));
        }
    });
}

void GradioClient::download(const QUrl &url, BytesCallback done) {
    const int gen = _generation;
    // The address comes from the server's answer. A file: or UNC address
    // would be opened right inside get(), on this thread, with a Windows
    // logon to whatever host it names - so the check comes before any request.
    if (!acceptsFileUrl(url, _root)) {
        // The address is the server's text like any other: short and marked.
        const QString error =
            tr("The server named a file address that is not fetched. Generated files are "
               "fetched only over https from the server itself, or over http from a server on "
               "this computer. %1")
                .arg(serverText(url.toDisplayString().left(120)))
                .trimmed(); // an empty address leaves nothing to quote
        QMetaObject::invokeMethod(this, [this, gen, done, error]() {
            if (gen == _generation) {
                done(false, QByteArray(), error);
            }
        }, Qt::QueuedConnection);
        return;
    }
    // what acceptsFileUrl() judged: an http address on the https root's host goes over https
    QNetworkRequest request = makeRequest(secureFileUrl(url, _root));
    // ... and a redirect must not lead where the address itself may not point.
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute,
                         QNetworkRequest::SameOriginRedirectPolicy);
    QNetworkReply *reply = _nam->get(request);
    limitBody(reply, tr("The file is larger than %1 MB.").arg(kMaxBodyBytes / (1024 * 1024)));
    trackReply(reply);
    connect(reply, &QNetworkReply::finished, this, [this, reply, gen, done]() {
        reply->deleteLater();
        if (gen != _generation) {
            return;
        }
        const QByteArray body = reply->readAll();
        if (reply->error() != QNetworkReply::NoError) {
            done(false, QByteArray(), describeReplyError(reply, body));
            return;
        }
        done(true, body, QString());
    });
}

// ---- pure helpers ------------------------------------------------------------

QString GradioClient::newSessionHash() {
    static const char kAlphabet[] = "0123456789abcdefghijklmnopqrstuvwxyz";
    QString hash;
    for (int i = 0; i < 11; ++i) {
        hash += QLatin1Char(kAlphabet[QRandomGenerator::global()->bounded(36)]);
    }
    return hash;
}

bool GradioClient::hasEventEnd(const QByteArray &buffer, qsizetype &searched) {
    // An event that arrives in many pieces is not searched from its start
    // with every piece - only the new bytes can hold its end (three bytes
    // back: the blank line may lie across two pieces).
    const qsizetype from = qBound(qsizetype(0), searched - 3, buffer.size());
    if (buffer.indexOf("\n\n", from) < 0 && buffer.indexOf("\r\n\r\n", from) < 0) {
        searched = buffer.size();
        return false;
    }
    searched = 0;
    return true;
}

QList<QByteArray> GradioClient::takeSseData(QByteArray &buffer) {
    QList<QByteArray> out;
    while (true) {
        int idx = buffer.indexOf("\n\n");
        int sep = 2;
        const int crIdx = buffer.indexOf("\r\n\r\n");
        if (crIdx >= 0 && (idx < 0 || crIdx < idx)) {
            idx = crIdx;
            sep = 4;
        }
        if (idx < 0) {
            break;
        }
        const QByteArray chunk = buffer.left(idx);
        buffer.remove(0, idx + sep);
        QByteArray data;
        bool hasData = false;
        for (QByteArray line : chunk.split('\n')) {
            if (line.endsWith('\r')) {
                line.chop(1);
            }
            if (!line.startsWith("data:")) {
                continue;
            }
            QByteArray value = line.mid(5);
            if (value.startsWith(' ')) {
                value.remove(0, 1);
            }
            if (hasData) {
                data += '\n';
            }
            data += value;
            hasData = true;
        }
        if (hasData) {
            out.append(data);
        }
    }
    return out;
}

QString GradioClient::parseUploadResponse(const QByteArray &body, QString *error) {
    const QJsonDocument doc = QJsonDocument::fromJson(body);
    if (doc.isArray() && !doc.array().isEmpty() && doc.array().first().isString()) {
        return doc.array().first().toString();
    }
    if (error) {
        const QString said = serverText(QString::fromUtf8(body.left(kMaxServerTextBytes)));
        *error = said.isEmpty() ? tr("Unexpected upload answer.")
                                : tr("Unexpected upload answer. %1").arg(said);
    }
    return QString();
}

GradioClient::Completion GradioClient::interpretMessage(const QJsonObject &msg,
                                                        const QString &eventId) {
    Completion c;
    const QString kind = msg.value(QStringLiteral("msg")).toString();
    const QString id = msg.value(QStringLiteral("event_id")).toString();
    if (kind == QLatin1String("process_completed")) {
        if (id != eventId) {
            return c;
        }
        c.finished = true;
        const QJsonObject output = msg.value(QStringLiteral("output")).toObject();
        if (msg.value(QStringLiteral("success")).toBool()) {
            c.ok = true;
            c.data = output.value(QStringLiteral("data")).toArray();
        } else {
            const QString said = serverText(output.value(QStringLiteral("error")).toString());
            c.error = said.isEmpty()
                ? tr("The Space reported an error without a message (a wrong "
                     "input or an exhausted GPU quota are the usual causes).")
                : tr("The Space reported an error. %1").arg(said);
        }
    } else if (kind == QLatin1String("close_stream")) {
        c.finished = true;
        c.error = tr("The Space closed the stream before the result arrived.");
    } else if (kind == QLatin1String("unexpected_error")) {
        c.finished = true;
        const QString said = serverText(msg.value(QStringLiteral("message")).toString());
        c.error = said.isEmpty() ? tr("The Space reported an unexpected error.")
                                 : tr("The Space reported an unexpected error. %1").arg(said);
    } else if (kind == QLatin1String("server_stopped")) {
        c.finished = true;
        c.error = tr("The Space stopped (restart or sleep). Try again in a minute.");
    }
    return c;
}

QString GradioClient::apiPrefixOf(const QJsonObject &config) {
    // The prefix is appended to the root as text. Only a path keeps the
    // requests on the root's host: "@other.example" would turn the host the
    // user entered into the user name of another one.
    const QString prefix = config.value(QStringLiteral("api_prefix")).toString();
    return prefix.startsWith(QLatin1Char('/')) ? prefix : QStringLiteral("/gradio_api");
}

int GradioClient::fnIndexOf(const QJsonObject &config, const QString &apiName) {
    const QJsonArray deps = config.value(QStringLiteral("dependencies")).toArray();
    for (int i = 0; i < deps.size(); ++i) {
        const QJsonObject dep = deps.at(i).toObject();
        if (dep.value(QStringLiteral("api_name")).toString() == apiName) {
            return dep.contains(QStringLiteral("id")) ? dep.value(QStringLiteral("id")).toInt(i) : i;
        }
    }
    return -1;
}

QList<QJsonObject> GradioClient::inputComponentsOf(const QJsonObject &config, int fnIndex) {
    QList<QJsonObject> out;
    const QJsonArray deps = config.value(QStringLiteral("dependencies")).toArray();
    QJsonObject dep;
    for (int i = 0; i < deps.size(); ++i) {
        const QJsonObject d = deps.at(i).toObject();
        const int id = d.contains(QStringLiteral("id")) ? d.value(QStringLiteral("id")).toInt(i) : i;
        if (id == fnIndex) {
            dep = d;
            break;
        }
    }
    if (dep.isEmpty()) {
        return out;
    }
    QHash<int, QJsonObject> components;
    for (const QJsonValue &v : config.value(QStringLiteral("components")).toArray()) {
        const QJsonObject c = v.toObject();
        components.insert(c.value(QStringLiteral("id")).toInt(-1), c);
    }
    for (const QJsonValue &v : dep.value(QStringLiteral("inputs")).toArray()) {
        out.append(components.value(v.toInt(-1)));
    }
    return out;
}

QUrl GradioClient::fileUrl(const QJsonValue &fileData, const QUrl &root, const QString &prefix) {
    const QJsonObject o = fileData.toObject();
    const QString url = o.value(QStringLiteral("url")).toString();
    if (!url.isEmpty()) {
        return QUrl(url);
    }
    const QString path = o.value(QStringLiteral("path")).toString();
    if (path.isEmpty()) {
        return QUrl();
    }
    return QUrl(baseOf(root) + prefix + QStringLiteral("/file=") + path);
}

QString GradioClient::baseOf(const QUrl &root) {
    // QUrl::StripTrailingSlash keeps the "/" of a bare host URL
    // ("https://x.hf.space/"), which made "...hf.space//gradio_api".
    QString base = root.toString();
    while (base.endsWith(QLatin1Char('/'))) {
        base.chop(1);
    }
    return base;
}

bool GradioClient::isHuggingFaceHost(const QUrl &url) {
    const QString host = url.host().toLower();
    return host.endsWith(QLatin1String(".hf.space")) || host == QLatin1String("huggingface.co")
        || host.endsWith(QLatin1String(".huggingface.co"));
}

bool GradioClient::isLoopbackHost(const QUrl &url) {
    const QString host = url.host().toLower();
    if (host == QLatin1String("localhost")) {
        return true;
    }
    QHostAddress address;
    return address.setAddress(host) && address.isLoopback();
}

QUrl GradioClient::secureFileUrl(const QUrl &url, const QUrl &root) {
    if (url.scheme() != QLatin1String("http") || root.scheme() != QLatin1String("https")) {
        return url;
    }
    if (url.host().isEmpty() || url.host().toLower() != root.host().toLower()) {
        return url;
    }
    // The server answers over https; a proxy in front of it may still make it name its
    // files with http. The file is fetched over https from the same host - plain http
    // would put the token and the file on the wire in clear text.
    QUrl upgraded = url;
    upgraded.setScheme(QStringLiteral("https"));
    // the default http port belongs to the proxy's http side: the file is where the root is
    if (url.port(80) == 80) {
        upgraded.setPort(root.port());
    }
    return upgraded;
}

bool GradioClient::acceptsFileUrl(const QUrl &address, const QUrl &root) {
    const QUrl url = secureFileUrl(address, root);
    if (!url.isValid() || url.host().isEmpty()) {
        return false;
    }
    const bool localRoot = isLoopbackHost(root);
    const QString scheme = url.scheme();
    if (scheme != QLatin1String("https") && !(localRoot && scheme == QLatin1String("http"))) {
        return false;
    }
    // "localhost" and 127.0.0.1 are the same machine: a local server may name
    // itself either way.
    if (localRoot && isLoopbackHost(url)) {
        return true;
    }
    return url.host().toLower() == root.host().toLower();
}

QUrl GradioClient::rootFromUserInput(const QString &text) {
    QUrl url = QUrl::fromUserInput(text.trimmed());
    // fromUserInput() makes "name.hf.space" an http address. Hugging Face
    // serves https only, and the token never travels over http.
    if (url.scheme() == QLatin1String("http") && isHuggingFaceHost(url)) {
        url.setScheme(QStringLiteral("https"));
    }
    return url;
}

QString GradioClient::serverText(const QString &text) {
    QString clean;
    clean.reserve(qMin(text.size(), qsizetype(kMaxServerTextChars)) + 2);
    // Line breaks, control and format characters become single spaces: one
    // line, nothing that moves a terminal or a log, and no invisible
    // characters (a language model reads those although nobody sees them).
    // The scan stops at the first surplus character, so a huge text costs
    // nothing.
    const qsizetype size = text.size();
    for (qsizetype i = 0; i < size && clean.size() <= kMaxServerTextChars; ++i) {
        const QChar ch = text.at(i);
        const bool pair = ch.isHighSurrogate() && i + 1 < size && text.at(i + 1).isLowSurrogate();
        const bool keep = pair ? QChar::isPrint(QChar::surrogateToUcs4(ch, text.at(i + 1)))
                               : (!ch.isSurrogate() && ch.isPrint() && !ch.isSpace());
        if (keep) {
            // The quotation mark belongs to the frame around the text: the
            // text itself cannot close it.
            clean += ch == QLatin1Char('"') ? QChar(QLatin1Char('\'')) : ch;
            if (pair) {
                clean += text.at(i + 1);
            }
        } else if (!clean.isEmpty() && !clean.endsWith(QLatin1Char(' '))) {
            clean += QLatin1Char(' ');
        }
        if (pair) {
            ++i;
        }
    }
    const bool cut = clean.size() > kMaxServerTextChars;
    if (cut) {
        clean.truncate(kMaxServerTextChars);
        if (clean.at(clean.size() - 1).isHighSurrogate()) {
            clean.chop(1); // half a character
        }
    }
    clean = clean.trimmed();
    if (clean.isEmpty()) {
        return QString();
    }
    if (cut) {
        clean += QStringLiteral("...");
    }
    return tr("Server text: \"%1\"").arg(clean);
}
