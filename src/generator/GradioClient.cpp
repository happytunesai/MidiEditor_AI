#include "GradioClient.h"

#include "GeneratorLog.h"

#include <QHash>
#include <QHostAddress>
#include <QHttpMultiPart>
#include <QHttpPart>
#include <QJsonDocument>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QRandomGenerator>
#include <QRegularExpression>
#include <QStringList>
#include <QTimer>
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
void limitBody(QNetworkReply *reply, const UiText &message) {
    auto stopWhenTooLarge = [reply, message](qint64 received) {
        if (received > kMaxBodyBytes && reply->isRunning()) {
            reply->setProperty(kTooLarge, QVariant::fromValue(message));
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

UiText answerTooLarge() {
    return UiText::translate("GradioClient", "The server's answer is larger than %1 MB.")
        .arg(kMaxBodyBytes / (1024 * 1024))
        .withKind(UiErrorKind::Other);
}

// "<words>. <server text>" for words without a template of ours (Qt's own
// description of a failed connection): two foreign texts in a row. Every
// sentence of our own has a variant with the server text as a placeholder.
// The pattern has no catalog entry (lupdate reads string literals in calls
// only).
UiText withServerText(const UiText &words, const UiText &said) {
    static const char kPattern[] = "%1. %2";
    if (said.isEmpty()) {
        return words;
    }
    return UiText::translate("GradioClient", kPattern).arg(words).arg(said)
        .withKind(words.kind(), words.httpStatus());
}

// The HTTP status a failed reply failed with, 0 without one. A transfer that
// broke off after a good header (the connection dropped or stalled inside the
// body) still carries that header's 200: it is a failed connection, not an
// answer of the server.
int errorStatusOf(QNetworkReply *reply) {
    const int status = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
    return status < 400 && reply->error() != QNetworkReply::NoError ? 0 : status;
}

// How a failed reply failed, for GradioClient::failureStatus(): the HTTP
// status, 0 without one (connection, timeout), -1 for an answer that grew
// over the limit - the same file would grow over it again.
int failureStatusOf(QNetworkReply *reply) {
    if (reply->property(kTooLarge).isValid()) {
        return -1;
    }
    return errorStatusOf(reply);
}

} // namespace

struct GradioClient::DownloadBatch {
    QList<QUrl> urls;
    QList<QByteArray> files;
    QList<bool> arrived;
    int left = 0;
    int lost = 0;
    UiText firstError;
    FilesCallback done;
};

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
    // a repeat that waits for its pause is work in progress too
    if (_waiting > 0) {
        return true;
    }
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
    // A redirect stays on the server's own origin: no request (the prompt
    // upload included) and no token is led on to another host, port or scheme.
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute,
                         QNetworkRequest::SameOriginRedirectPolicy);
    request.setTransferTimeout(kJsonTimeoutMs);
    if (!_token.isEmpty() && sendsTokenTo(url, _root)) {
        request.setRawHeader("Authorization", "Bearer " + _token.toUtf8());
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
    // names in its answer (a file URL on another Space would get the token),
    // and not another port of the same host.
    const QString host = url.host().toLower();
    const int port = url.port(443);
    if (host == QLatin1String("huggingface.co")) {
        return port == 443;
    }
    return root.scheme() == https && isHuggingFaceHost(root) && host == root.host().toLower()
        && port == root.port(443);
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
    _waiting = 0; // their timers still fire, but run nothing
    const QList<QPointer<QNetworkReply>> replies = _replies;
    _replies.clear();
    for (const QPointer<QNetworkReply> &r : replies) {
        if (r) {
            r->abort();
        }
    }
}

void GradioClient::later(int delayMs, std::function<void()> step) {
    const int gen = _generation;
    ++_waiting;
    QTimer::singleShot(qMax(0, delayMs), this, [this, gen, step = std::move(step)]() {
        if (gen != _generation) {
            return; // cancel() has forgotten it already
        }
        --_waiting;
        if (step) {
            step();
        }
    });
}

void GradioClient::noteFailure(int status, bool quota) {
    _failureStatus = status;
    _failureWaited = false;
    _failureQuota = quota;
}

bool GradioClient::failureIsQuota() const {
    return _failureQuota;
}

bool GradioClient::mentionsQuota(const QString &serverWords) {
    return serverWords.contains(QLatin1String("quota"), Qt::CaseInsensitive);
}

bool GradioClient::mentionsQuota(const QByteArray &serverWords) {
    return mentionsQuota(QString::fromUtf8(serverWords.left(kMaxServerTextBytes)));
}

int GradioClient::failureStatus() const {
    return _failureStatus;
}

bool GradioClient::failureIsTransient() const {
    return isTransientStatus(_failureStatus) && !_failureWaited;
}

bool GradioClient::isTransientStatus(int status) {
    return status == 0 || (status >= 500 && status <= 599);
}

int GradioClient::retryDelayMs(int attempt) {
    // a hiccup of the connection or the proxy is over after a moment
    static const int delays[] = {1000, 3000};
    return attempt >= 0 && attempt < int(sizeof(delays) / sizeof(delays[0])) ? delays[attempt] : -1;
}

int GradioClient::startingRetryDelayMs(int attempt) {
    // 71 s in all: a Space that wakes from sleep needs about a minute
    static const int delays[] = {3000, 6000, 12000, 20000, 30000};
    return attempt >= 0 && attempt < int(sizeof(delays) / sizeof(delays[0])) ? delays[attempt] : -1;
}

bool GradioClient::waitOutStarting(int attempt, std::function<void()> again) {
    if (_failureStatus != 503) {
        return false;
    }
    const int delay = startingRetryDelayMs(attempt);
    if (delay < 0) {
        // waited long enough here: the caller's own repeat must not wait it out again
        _failureWaited = true;
        return false;
    }
    qCInfo(generatorLog).noquote() << "space: HTTP 503 from" << _root.host() << "(starting) - try" << attempt + 2
                                   << "in" << delay << "ms";
    // scheduled before the signal: a Cancel that a listener gives right away
    // drops the repeat like any other
    later(delay, std::move(again));
    const int seconds = delay / 1000;
    // (Gradio itself answers 503 when its queue is full - nothing was queued
    // then either, so the same wait fits)
    emit retrying(isHuggingFaceHost(_root)
                      ? UiText::translate("GradioClient", "The Space is starting (or its queue is full) - trying again in %1 s...").arg(seconds)
                      : UiText::translate("GradioClient", "The server is starting (or its queue is full) - trying again in %1 s...").arg(seconds));
    return true;
}

UiText GradioClient::describeReplyError(QNetworkReply *reply, const QByteArray &body) {
    // Our own cancel() never gets here (the generation check drops it): an
    // abort is the transfer timeout or a download that grew too large.
    if (reply->error() == QNetworkReply::OperationCanceledError) {
        const QVariant tooLarge = reply->property(kTooLarge);
        return tooLarge.isValid()
            ? tooLarge.value<UiText>()
            : UiText::translate("GradioClient", "No answer from the server for %1 s.").arg(kJsonTimeoutMs / 1000)
                  .withKind(UiErrorKind::Timeout);
    }
    const int status = errorStatusOf(reply);
    // the host and the first bytes of the answer for the log - never the request or its headers
    qCWarning(generatorLog).noquote() << "space: HTTP" << status << reply->url().host() << "-"
                                      << QString::fromUtf8(body.left(200)).simplified();
    // (the part of a body that broke off is no message of the server)
    return errorText(status, reply->errorString(), status > 0 ? body : QByteArray(),
                     reply->request().hasRawHeader("Authorization"));
}

bool GradioClient::looksLikeHtml(const QByteArray &body) {
    // Hugging Face and proxies answer an unknown address, a sleeping or broken
    // Space and their own failures with a web page, not with JSON.
    const QByteArray start = body.left(512).trimmed().toLower();
    return start.startsWith('<') || start.contains("<html") || start.contains("<!doctype");
}

UiText GradioClient::errorText(int status, const QString &networkError, const QByteArray &body, bool tokenSent) {
    QString detail;
    const QJsonDocument doc = QJsonDocument::fromJson(body);
    if (doc.isObject()) {
        const QJsonObject o = doc.object();
        const QJsonValue d = o.value(QStringLiteral("detail"));
        detail = d.isString() ? d.toString()
                              : o.value(QStringLiteral("error")).toString();
    }
    // A page's markup tells the user nothing (and fills the status line and
    // the AI tools' results); the status says what to do instead.
    if (detail.isEmpty() && !body.isEmpty() && !looksLikeHtml(body)) {
        detail = QString::fromUtf8(body.left(kMaxServerTextBytes));
    }
    // Every sentence is whole: one without the server's words, one with them
    // as a placeholder (%2 after the status, %1 where there is no status).
    const UiText said = serverText(detail);
    const bool quoted = !said.isEmpty();
    UiText text;
    if (status <= 0) {
        // Qt's own words about the failure: no template of ours
        text = networkError.trimmed().isEmpty()
            ? (quoted ? UiText::translate("GradioClient", "The connection failed. %1").arg(said)
                      : UiText::translate("GradioClient", "The connection failed."))
            : withServerText(UiText::verbatim(networkError.trimmed()), said);
    } else if ((status == 401 || status == 403) && tokenSent) {
        text = quoted
            ? UiText::translate("GradioClient", "HTTP %1 - the server refused the Hugging Face token (Settings > MIDI Models > Hugging Face "
                 "account: check the profile's token). %2").arg(status).arg(said)
            : UiText::translate("GradioClient", "HTTP %1 - the server refused the Hugging Face token (Settings > MIDI Models > Hugging Face "
                 "account: check the profile's token)").arg(status);
    } else if (status == 401 || status == 403) {
        text = quoted
            ? UiText::translate("GradioClient", "HTTP %1 - the server refuses access without a login. %2").arg(status).arg(said)
            : UiText::translate("GradioClient", "HTTP %1 - the server refuses access without a login").arg(status);
    } else if (status == 404) {
        text = quoted
            ? UiText::translate("GradioClient", "HTTP 404 - not found (check the server address; a Space that was renamed or deleted "
                  "answers this way too). %1").arg(said)
            : UiText::translate("GradioClient", "HTTP 404 - not found (check the server address; a Space that was renamed or deleted "
                  "answers this way too)");
    } else if (status == 429) {
        text = quoted
            ? UiText::translate("GradioClient", "HTTP 429 - too many requests; wait a moment and try again. %1").arg(said)
            : UiText::translate("GradioClient", "HTTP 429 - too many requests; wait a moment and try again");
    } else if (status == 502 || status == 503 || status == 504) {
        text = quoted
            ? UiText::translate("GradioClient", "HTTP %1 - the server is busy or starting (a sleeping Space takes about a minute to wake "
                  "up); try again shortly. %2").arg(status).arg(said)
            : UiText::translate("GradioClient", "HTTP %1 - the server is busy or starting (a sleeping Space takes about a minute to wake "
                  "up); try again shortly").arg(status);
    } else if (status >= 500) {
        text = quoted
            ? UiText::translate("GradioClient", "HTTP %1 - the server ran into an error of its own. %2").arg(status).arg(said)
            : UiText::translate("GradioClient", "HTTP %1 - the server ran into an error of its own").arg(status);
    } else {
        text = withServerText(UiText::verbatim(QStringLiteral("HTTP %1").arg(status)), said);
    }
    return status > 0 ? text.withKind(UiErrorKind::HttpStatus, status) : text.withKind(UiErrorKind::Network);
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
            const UiText error = describeReplyError(reply, body);
            noteFailure(failureStatusOf(reply), mentionsQuota(body));
            done(false, QJsonObject(), error);
            return;
        }
        const QJsonDocument doc = QJsonDocument::fromJson(body);
        if (!doc.isObject()) {
            noteFailure(-1);
            done(false, QJsonObject(), UiText::translate("GradioClient", "The server did not answer with JSON.")
                                           .withKind(UiErrorKind::Other));
            return;
        }
        done(true, doc.object(), UiText());
    });
}

void GradioClient::fetchConfig(JsonCallback done) {
    // Every run starts here. A root that download() would refuse is turned
    // down now and not after the generation, when the GPU time is spent.
    if (!acceptsFileUrl(_root, _root)) {
        const UiText error =
            UiText::translate("GradioClient", "The server address %1 cannot be used: a server on another computer needs an "
               "https address (plain http works only for a server on this computer, for "
               "example http://127.0.0.1:7860).")
                .arg(_root.toDisplayString().left(120))
                .withKind(UiErrorKind::Other);
        const int gen = _generation;
        QMetaObject::invokeMethod(this, [this, gen, done, error]() {
            if (gen == _generation) {
                noteFailure(-1);
                done(false, QJsonObject(), error);
            }
        }, Qt::QueuedConnection);
        return;
    }
    fetchConfigAttempt(0, std::move(done));
}

void GradioClient::fetchConfigAttempt(int attempt, JsonCallback done) {
    getJson(QUrl(baseOf(_root) + QStringLiteral("/config")),
            [this, attempt, done](bool ok, const QJsonObject &config, const UiText &error) {
                // A waking Space answers 503 until its app is up: the run waits
                // for it instead of failing on the first answer.
                if (!ok && waitOutStarting(attempt, [this, attempt, done]() { fetchConfigAttempt(attempt + 1, done); })) {
                    return;
                }
                done(ok, config, error);
            });
}

void GradioClient::fetchSpaceInfo(const QString &spaceId, JsonCallback done) {
    getJson(QUrl(QStringLiteral("https://huggingface.co/api/spaces/") + spaceId), done);
}

void GradioClient::upload(const QByteArray &bytes, const QString &fileName, UploadCallback done) {
    uploadAttempt(bytes, fileName, 0, std::move(done));
}

void GradioClient::uploadAttempt(const QByteArray &bytes, const QString &fileName, int attempt, UploadCallback done) {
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
    connect(reply, &QNetworkReply::finished, this, [this, reply, gen, bytes, fileName, attempt, done]() {
        reply->deleteLater();
        if (gen != _generation) {
            return;
        }
        const QByteArray body = reply->readAll();
        if (reply->error() != QNetworkReply::NoError) {
            const UiText error = describeReplyError(reply, body);
            noteFailure(failureStatusOf(reply), mentionsQuota(body));
            // refused by a starting Space: nothing was stored, the same upload goes again
            if (waitOutStarting(attempt, [this, bytes, fileName, attempt, done]() {
                    uploadAttempt(bytes, fileName, attempt + 1, done);
                })) {
                return;
            }
            done(false, QString(), error);
            return;
        }
        UiText error;
        const QString path = parseUploadResponse(body, &error);
        if (path.isEmpty()) {
            noteFailure(-1);
        }
        done(!path.isEmpty(), path, error);
    });
}

void GradioClient::predict(int fnIndex, const QJsonArray &data, const QString &sessionHash,
                           MessageCallback onMessage, PredictCallback done) {
    joinAttempt(fnIndex, data, sessionHash, 0, std::move(onMessage), std::move(done));
}

void GradioClient::joinAttempt(int fnIndex, const QJsonArray &data, const QString &sessionHash, int attempt,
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
            [this, reply, gen, fnIndex, data, sessionHash, attempt, onMessage, done]() {
        reply->deleteLater();
        if (gen != _generation) {
            return;
        }
        const QByteArray answer = reply->readAll();
        if (reply->error() != QNetworkReply::NoError) {
            const UiText error = describeReplyError(reply, answer);
            noteFailure(failureStatusOf(reply), mentionsQuota(answer));
            // A join refused with 503 queued nothing: the same call joins again
            // once the Space is up - no GPU time is spent twice.
            if (waitOutStarting(attempt, [this, fnIndex, data, sessionHash, attempt, onMessage, done]() {
                    joinAttempt(fnIndex, data, sessionHash, attempt + 1, onMessage, done);
                })) {
                return;
            }
            done(false, QJsonArray(), error);
            return;
        }
        const QString eventId =
            QJsonDocument::fromJson(answer).object().value(QStringLiteral("event_id")).toString();
        if (eventId.isEmpty()) {
            const UiText said = serverText(QString::fromUtf8(answer.left(kMaxServerTextBytes)));
            noteFailure(-1, mentionsQuota(answer));
            const UiErrorKind kind = mentionsQuota(answer) ? UiErrorKind::Quota : UiErrorKind::Other;
            done(false, QJsonArray(),
                 (said.isEmpty() ? UiText::translate("GradioClient", "The Space did not accept the request.")
                                 : UiText::translate("GradioClient", "The Space did not accept the request. %1").arg(said))
                     .withKind(kind));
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
        // A message handler may cancel the call, or end the client: then no
        // further event of this piece is looked at.
        const QPointer<GradioClient> alive(this);
        for (const QByteArray &payload : takeSseData(state->buffer)) {
            const QJsonDocument doc = QJsonDocument::fromJson(payload);
            if (!doc.isObject()) {
                continue;
            }
            const QJsonObject msg = doc.object();
            const Completion c = interpretMessage(msg, eventId);
            if (c.finished) {
                state->finished = true;
                if (!c.ok) {
                    // A stream that was closed or a server that stopped has not
                    // answered; an error the app reported is its answer.
                    const QString kind = msg.value(QStringLiteral("msg")).toString();
                    noteFailure(kind == QLatin1String("close_stream") || kind == QLatin1String("server_stopped")
                                    ? 0 : -1,
                                c.quota);
                }
                // The server closes the stream after close_stream anyway; drop
                // it now so the connection is free for the next call. Queued
                // before done(): what done() sets off may end this client and
                // its replies (a queued call to a deleted reply is dropped).
                QMetaObject::invokeMethod(reply, "abort", Qt::QueuedConnection);
                done(c.ok, c.data, c.error);
                return;
            }
            if (msg.value(QStringLiteral("event_id")).toString() == eventId && onMessage) {
                onMessage(msg);
                if (!alive || generation != _generation) {
                    return;
                }
            }
        }
        // The complete events are gone: what is left is ONE unfinished event.
        // The inactivity timeout never ends a stream that keeps sending bytes
        // without a blank line, so the size has to.
        if (state->buffer.size() > kMaxBodyBytes) {
            state->finished = true;
            state->buffer.clear();
            noteFailure(-1);
            QMetaObject::invokeMethod(reply, "abort", Qt::QueuedConnection);
            done(false, QJsonArray(),
                 UiText::translate("GradioClient", "The server sent more than %1 MB without completing a message.")
                     .arg(kMaxBodyBytes / (1024 * 1024))
                     .withKind(UiErrorKind::Other));
        }
    };
    connect(reply, &QNetworkReply::readyRead, this, [reply, state, pump]() {
        if (state->finished) {
            return; // the abort is queued; nothing is collected any more
        }
        if (reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt() >= 400) {
            // an error answer, not a stream: kept (its start) for the message
            // the finished handler gives, never fed to the event parser
            const QByteArray more = reply->readAll();
            state->buffer += more.left(qMax(qsizetype(0), qsizetype(kMaxServerTextBytes) - state->buffer.size()));
            if (state->buffer.size() >= kMaxServerTextBytes) {
                // all of it the message can use: the rest is not waited for
                // (an endless error body would keep the call open for good)
                QMetaObject::invokeMethod(reply, "abort", Qt::QueuedConnection);
            }
            return;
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
        const int status = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        if (status >= 400) {
            // readyRead has kept the start of the error answer's body: what
            // the server said about the failure ("Session not found"). It is
            // no stream - an event in it must not stand in for the answer.
            state->buffer += reply->readAll();
            const QByteArray errorBody = state->buffer.left(kMaxServerTextBytes);
            qCWarning(generatorLog).noquote() << "space: stream HTTP" << status << "-"
                                              << QString::fromUtf8(errorBody.left(200)).simplified();
            state->finished = true;
            noteFailure(status, mentionsQuota(errorBody));
            // (the reply may have been aborted once that start was in: the status
            // is the answer, not the abort)
            done(false, QJsonArray(),
                 errorText(status, reply->errorString(), errorBody, reply->request().hasRawHeader("Authorization")));
            return;
        }
        state->buffer += reply->readAll();
        // A last event without its trailing blank line still counts.
        state->buffer += "\n\n";
        const QPointer<GradioClient> alive(this);
        pump();
        if (!alive || generation != _generation || state->finished) {
            return;
        }
        state->finished = true;
        if (reply->error() != QNetworkReply::NoError
                && reply->error() != QNetworkReply::OperationCanceledError) {
            // no HTTP error (that is answered above): the connection failed
            const UiText error = describeReplyError(reply, QByteArray());
            noteFailure(failureStatusOf(reply));
            done(false, QJsonArray(), error);
        } else if (reply->error() == QNetworkReply::OperationCanceledError) {
            noteFailure(0);
            done(false, QJsonArray(),
                 UiText::translate("GradioClient", "The connection to the Space timed out (no data for %1 s).")
                     .arg(kStreamInactivityMs / 1000)
                     .withKind(UiErrorKind::Timeout));
        } else {
            noteFailure(0);
            done(false, QJsonArray(),
                 UiText::translate("GradioClient", "The Space closed the connection before the result arrived.")
                     .withKind(UiErrorKind::Network));
        }
    });
}

void GradioClient::download(const QUrl &url, BytesCallback done) {
    const int gen = _generation;
    // The address comes from the server's answer. A file: or UNC address
    // would be opened right inside get(), on this thread, with a Windows
    // logon to whatever host it names - so the check comes before any request.
    if (!acceptsFileUrl(url, _root)) {
        // The address is the server's text like any other: short and marked
        // (an empty one leaves nothing to quote).
        const UiText said = serverText(url.toDisplayString().left(120));
        const UiText error = (said.isEmpty()
            ? UiText::translate("GradioClient", "The server named a file address that is not fetched. Generated files are "
                 "fetched only over https from the server itself, or over http from a server on "
                 "this computer.")
            : UiText::translate("GradioClient", "The server named a file address that is not fetched. Generated files are "
                 "fetched only over https from the server itself, or over http from a server on "
                 "this computer. %1").arg(said))
            .withKind(UiErrorKind::Other);
        QMetaObject::invokeMethod(this, [this, gen, done, error]() {
            if (gen == _generation) {
                noteFailure(-1);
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
    limitBody(reply, UiText::translate("GradioClient", "The file is larger than %1 MB.")
                         .arg(kMaxBodyBytes / (1024 * 1024))
                         .withKind(UiErrorKind::Other));
    trackReply(reply);
    connect(reply, &QNetworkReply::finished, this, [this, reply, gen, done]() {
        reply->deleteLater();
        if (gen != _generation) {
            return;
        }
        const QByteArray body = reply->readAll();
        if (reply->error() != QNetworkReply::NoError) {
            const UiText error = describeReplyError(reply, body);
            noteFailure(failureStatusOf(reply), mentionsQuota(body));
            done(false, QByteArray(), error);
            return;
        }
        done(true, body, UiText());
    });
}

void GradioClient::downloadAll(const QList<QUrl> &urls, FilesCallback done) {
    auto batch = std::make_shared<DownloadBatch>();
    batch->urls = urls;
    batch->files = QList<QByteArray>(urls.size());
    batch->arrived = QList<bool>(urls.size(), false);
    batch->left = int(urls.size());
    batch->done = std::move(done);
    if (urls.isEmpty()) {
        // never from inside the call, like every other answer
        later(0, [batch]() { batch->done(QList<QByteArray>(), 0, UiText()); });
        return;
    }
    for (int i = 0; i < urls.size(); ++i) {
        fetchForBatch(batch, i, 0);
    }
}

void GradioClient::fetchForBatch(const std::shared_ptr<DownloadBatch> &batch, int index, int attempt) {
    download(batch->urls.at(index), [this, batch, index, attempt](bool ok, const QByteArray &bytes,
                                                                 const UiText &error) {
        if (!ok) {
            // The files were made already (a run's GPU time is spent): a
            // download that failed in passing is worth another try.
            const int delay = failureIsTransient() ? retryDelayMs(attempt) : -1;
            if (delay >= 0) {
                qCInfo(generatorLog).noquote() << "space: download" << index + 1 << "of" << batch->urls.size()
                                               << "failed (status" << failureStatus() << ") - try" << attempt + 2
                                               << "in" << delay << "ms";
                later(delay, [this, batch, index, attempt]() { fetchForBatch(batch, index, attempt + 1); });
                return;
            }
            ++batch->lost;
            if (batch->firstError.isEmpty()) {
                batch->firstError = error;
            }
        } else {
            batch->files[index] = bytes;
            batch->arrived[index] = true;
        }
        if (--batch->left > 0) {
            return;
        }
        QList<QByteArray> files;
        for (int i = 0; i < batch->files.size(); ++i) {
            if (batch->arrived.at(i)) {
                files.append(batch->files.at(i));
            }
        }
        const FilesCallback done = batch->done;
        done(files, batch->lost, batch->firstError);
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

QString GradioClient::parseUploadResponse(const QByteArray &body, UiText *error) {
    const QJsonDocument doc = QJsonDocument::fromJson(body);
    if (doc.isArray() && !doc.array().isEmpty() && doc.array().first().isString()) {
        return doc.array().first().toString();
    }
    if (error) {
        const UiText said = serverText(QString::fromUtf8(body.left(kMaxServerTextBytes)));
        *error = (said.isEmpty() ? UiText::translate("GradioClient", "Unexpected upload answer.")
                                 : UiText::translate("GradioClient", "Unexpected upload answer. %1").arg(said))
                     .withKind(UiErrorKind::Other);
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
            const QString raw = output.value(QStringLiteral("error")).toString();
            const UiText said = serverText(raw);
            // Decided here, on the server's own words or on the missing message -
            // never on the sentence below, which is translated (Phase 54, D2).
            c.quota = said.isEmpty() || mentionsQuota(raw);
            c.error = (said.isEmpty()
                ? UiText::translate("GradioClient", "The Space reported an error without a message (a wrong "
                     "input or an exhausted GPU quota are the usual causes).")
                : UiText::translate("GradioClient", "The Space reported an error. %1").arg(said))
                .withKind(c.quota ? UiErrorKind::Quota : UiErrorKind::Other);
        }
    } else if (kind == QLatin1String("close_stream")) {
        c.finished = true;
        c.error = UiText::translate("GradioClient", "The Space closed the stream before the result arrived.")
                      .withKind(UiErrorKind::Network);
    } else if (kind == QLatin1String("unexpected_error")) {
        c.finished = true;
        const QString raw = msg.value(QStringLiteral("message")).toString();
        const UiText said = serverText(raw);
        c.quota = mentionsQuota(raw);
        c.error = (said.isEmpty() ? UiText::translate("GradioClient", "The Space reported an unexpected error.")
                                  : UiText::translate("GradioClient", "The Space reported an unexpected error. %1").arg(said))
                      .withKind(c.quota ? UiErrorKind::Quota : UiErrorKind::Other);
    } else if (kind == QLatin1String("server_stopped")) {
        c.finished = true;
        c.error = UiText::translate("GradioClient", "The Space stopped (restart or sleep). Try again in a minute.")
                      .withKind(UiErrorKind::Network);
    }
    return c;
}

QString GradioClient::apiPrefixOf(const QJsonObject &config) {
    // The prefix is appended to the root as text. Only a path keeps the
    // requests on the root's host: "@other.example" would turn the host the
    // user entered into the user name of another one.
    const QString prefix = config.value(QStringLiteral("api_prefix")).toString();
    if (prefix.startsWith(QLatin1Char('/'))) {
        return prefix;
    }
    if (prefix.isEmpty()) {
        // The key came with Gradio 5, together with the /gradio_api routes.
        // A server without it (Gradio 4, e.g. a local copy pinned to it)
        // serves upload, queue and files at its root.
        const int major = config.value(QStringLiteral("version")).toString().section(QLatin1Char('.'), 0, 0).toInt();
        return major >= 5 ? QStringLiteral("/gradio_api") : QString();
    }
    return QStringLiteral("/gradio_api");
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

namespace {

// Handler \a fnIndex's components under \a key ("inputs" / "outputs"), in
// order; \a listed: whether the handler names that key at all.
QList<QJsonObject> componentsOf(const QJsonObject &config, int fnIndex, const QString &key, bool *listed) {
    QList<QJsonObject> out;
    if (listed) *listed = false;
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
    if (listed) *listed = dep.value(key).isArray();
    QHash<int, QJsonObject> components;
    for (const QJsonValue &v : config.value(QStringLiteral("components")).toArray()) {
        const QJsonObject c = v.toObject();
        components.insert(c.value(QStringLiteral("id")).toInt(-1), c);
    }
    for (const QJsonValue &v : dep.value(key).toArray()) {
        out.append(components.value(v.toInt(-1)));
    }
    return out;
}

} // namespace

QList<QJsonObject> GradioClient::inputComponentsOf(const QJsonObject &config, int fnIndex) {
    return componentsOf(config, fnIndex, QStringLiteral("inputs"), nullptr);
}

QList<QJsonObject> GradioClient::outputComponentsOf(const QJsonObject &config, int fnIndex, bool *listed) {
    return componentsOf(config, fnIndex, QStringLiteral("outputs"), listed);
}

QList<int> GradioClient::fileOutputsOf(const QJsonObject &config, int fnIndex, bool *listed) {
    QList<int> out;
    const QList<QJsonObject> outputs = outputComponentsOf(config, fnIndex, listed);
    for (int i = 0; i < outputs.size(); ++i) {
        if (outputs.at(i).value(QStringLiteral("type")).toString() == QLatin1String("file")) {
            out.append(i);
        }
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
    // ("https://x.hf.space/"), which made "...hf.space//gradio_api". A query
    // or fragment of an address copied from the browser
    // ("https://x.hf.space/?__theme=dark") would end up in front of the path.
    QString base = root.adjusted(QUrl::RemoveQuery | QUrl::RemoveFragment).toString();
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
    // the server itself: its host, and its port - another port of the host
    // is another server
    const auto portOf = [](const QUrl &u) { return u.port(u.scheme() == QLatin1String("http") ? 80 : 443); };
    return url.host().toLower() == root.host().toLower() && portOf(url) == portOf(root);
}

QUrl GradioClient::spaceRootOf(const QUrl &page) {
    const QString host = page.host().toLower();
    if (host != QLatin1String("huggingface.co") && host != QLatin1String("www.huggingface.co")
            && host != QLatin1String("hf.co")) {
        return QUrl();
    }
    const QStringList parts = page.path().split(QLatin1Char('/'), Qt::SkipEmptyParts);
    if (parts.size() < 3 || parts.at(0) != QLatin1String("spaces")) {
        return QUrl();
    }
    // Hugging Face's rule for a Space's own host: owner and name joined by
    // "-", lower case, "_" and "." turned into "-". Anything behind the name
    // (/tree/main, ?logs=...) belongs to the page, not to the app.
    static const QRegularExpression allowed(QStringLiteral("^[A-Za-z0-9][A-Za-z0-9._-]*$"));
    const QString owner = parts.at(1);
    const QString name = parts.at(2);
    if (!allowed.match(owner).hasMatch() || !allowed.match(name).hasMatch()) {
        return QUrl();
    }
    QString sub = (owner + QLatin1Char('-') + name).toLower();
    sub.replace(QLatin1Char('_'), QLatin1Char('-'));
    sub.replace(QLatin1Char('.'), QLatin1Char('-'));
    return QUrl(QStringLiteral("https://%1.hf.space").arg(sub));
}

QUrl GradioClient::rootFromUserInput(const QString &text) {
    QUrl url = QUrl::fromUserInput(text.trimmed());
    // The address copied from a Space's page on the Hub is the page, not the
    // app: its /config is the Hub's "not found" page.
    const QUrl space = spaceRootOf(url);
    if (space.isValid()) {
        return space;
    }
    // fromUserInput() makes "name.hf.space" an http address. Hugging Face
    // serves https only, and the token never travels over http.
    if (url.scheme() == QLatin1String("http") && isHuggingFaceHost(url)) {
        url.setScheme(QStringLiteral("https"));
    }
    return url;
}

UiText GradioClient::serverText(const QString &text) {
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
        return UiText();
    }
    if (cut) {
        clean += QStringLiteral("...");
    }
    return UiText::translate("GradioClient", "Server text: \"%1\"").arg(clean);
}
