#include "GradioClient.h"

#include <QHash>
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
constexpr qint64 kMaxDownloadBytes = 32 * 1024 * 1024;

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
    // The configured Space itself and the Hub's own API - not a host a server
    // names in its answer (a file URL on another Space would get the token).
    if (!isHuggingFaceHost(url)) {
        return false;
    }
    const QString host = url.host().toLower();
    return host == QLatin1String("huggingface.co")
        || (isHuggingFaceHost(root) && host == root.host().toLower());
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
        return reply->property("tooLarge").toBool()
            ? tr("The file is larger than %1 MB.").arg(kMaxDownloadBytes / (1024 * 1024))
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
        detail = QString::fromUtf8(body.left(300)).simplified();
    }
    QString text = status > 0 ? QStringLiteral("HTTP %1").arg(status) : reply->errorString();
    if (!detail.isEmpty()) {
        text += QStringLiteral(": ") + detail;
    }
    return text;
}

void GradioClient::getJson(const QUrl &url, JsonCallback done) {
    QNetworkReply *reply = _nam->get(makeRequest(url));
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
            done(false, QJsonArray(),
                 tr("The Space did not accept the request: %1")
                     .arg(QString::fromUtf8(answer.left(300)).simplified()));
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
    };
    connect(reply, &QNetworkReply::readyRead, this, [reply, state, pump]() {
        state->buffer += reply->readAll();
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
    QNetworkReply *reply = _nam->get(makeRequest(url));
    trackReply(reply);
    const int gen = _generation;
    connect(reply, &QNetworkReply::downloadProgress, this, [reply](qint64 received, qint64) {
        if (received > kMaxDownloadBytes) {
            reply->setProperty("tooLarge", true);
            reply->abort();
        }
    });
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
        *error = tr("Unexpected upload answer: %1")
                     .arg(QString::fromUtf8(body.left(200)).simplified());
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
            c.error = output.value(QStringLiteral("error")).toString();
            if (c.error.isEmpty()) {
                c.error = tr("The Space reported an error without a message (a wrong "
                             "input or an exhausted GPU quota are the usual causes).");
            }
        }
    } else if (kind == QLatin1String("close_stream")) {
        c.finished = true;
        c.error = tr("The Space closed the stream before the result arrived.");
    } else if (kind == QLatin1String("unexpected_error")) {
        c.finished = true;
        c.error = msg.value(QStringLiteral("message")).toString();
        if (c.error.isEmpty()) {
            c.error = tr("The Space reported an unexpected error.");
        }
    } else if (kind == QLatin1String("server_stopped")) {
        c.finished = true;
        c.error = tr("The Space stopped (restart or sleep). Try again in a minute.");
    }
    return c;
}

QString GradioClient::apiPrefixOf(const QJsonObject &config) {
    const QString prefix = config.value(QStringLiteral("api_prefix")).toString();
    return prefix.isEmpty() ? QStringLiteral("/gradio_api") : prefix;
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
