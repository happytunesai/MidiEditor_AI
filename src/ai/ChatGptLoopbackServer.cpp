#include "ChatGptLoopbackServer.h"

#include <QHostAddress>
#include <QTcpServer>
#include <QTcpSocket>

namespace {

QByteArray pageFor(const QString &message)
{
    // Static text only: nothing from the request is ever reflected into the page.
    QByteArray html;
    // Dark and centred like the sign-in pages the browser came from, so the hand-back
    // reads as the last step of the same flow, not as a broken page.
    html += "<!DOCTYPE html><html><head><meta charset=\"utf-8\"><title>MidiEditor AI</title>"
            "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">"
            "<style>"
            "html,body{height:100%;margin:0}"
            "body{display:flex;align-items:center;justify-content:center;background:#0b1020;"
            "color:#e6e9f2;font-family:'Segoe UI',system-ui,-apple-system,sans-serif}"
            ".card{max-width:30em;padding:2.2em 2.6em;border:1px solid #2a3350;border-radius:14px;"
            "background:#121933;text-align:center}"
            "h1{margin:0 0 .6em;font-size:1.5em;font-weight:600}"
            "p{margin:0;font-size:1.1em;line-height:1.5;color:#c3c9db}"
            "</style></head><body><div class=\"card\"><h1>MidiEditor AI</h1><p>";
    html += message.toHtmlEscaped().toUtf8();
    html += "</p></div></body></html>";
    return html;
}

} // namespace

ChatGptLoopbackServer::ChatGptLoopbackServer(QObject *parent) : QObject(parent)
{
    _overallTimer.setSingleShot(true);
    connect(&_overallTimer, &QTimer::timeout, this, [this]() {
        if (_finished)
            return;
        stop();
        emit timedOut();
    });
}

ChatGptLoopbackServer::~ChatGptLoopbackServer()
{
    stop();
}

bool ChatGptLoopbackServer::start(const QString &expectedState, int timeoutMs)
{
    stop();
    _finished = false;
    _expectedState = expectedState;
    if (_expectedState.isEmpty()) {
        emit failed(QStringLiteral("internal error: no state"));
        return false;
    }
    _server = new QTcpServer(this);
    _server->setMaxPendingConnections(kMaxPendingSockets);
    connect(_server, &QTcpServer::newConnection, this, &ChatGptLoopbackServer::onNewConnection);
    // 127.0.0.1 exactly: the redirect URI names this address, and no other interface
    // (LAN, IPv6 any) may ever see the authorization code.
    if (!_server->listen(QHostAddress(QHostAddress::LocalHost), 0)) {
        const QString why = _server->errorString();
        delete _server;
        _server = nullptr;
        emit failed(QStringLiteral("Could not open a local port for the sign-in: %1").arg(why));
        return false;
    }
    _port = _server->serverPort();
    _overallTimer.start(qMax(1, timeoutMs));
    return true;
}

bool ChatGptLoopbackServer::isListening() const
{
    return _server && _server->isListening();
}

quint16 ChatGptLoopbackServer::port() const
{
    return _port;
}

QString ChatGptLoopbackServer::listenAddress() const
{
    return isListening() ? _server->serverAddress().toString() : QString();
}

QString ChatGptLoopbackServer::redirectUri() const
{
    return QStringLiteral("http://127.0.0.1:%1%2").arg(port()).arg(ChatGptOAuth::callbackPath());
}

void ChatGptLoopbackServer::stop()
{
    _overallTimer.stop();
    dropAllPending();
    if (_server) {
        _server->close();
        _server->deleteLater();
        _server = nullptr;
    }
}

ChatGptLoopbackServer::RequestHead ChatGptLoopbackServer::parseRequestHead(const QByteArray &raw)
{
    RequestHead head;
    const int end = raw.indexOf("\r\n\r\n");
    if (end < 0)
        return head;
    const QList<QByteArray> lines = raw.left(end).split('\n');
    if (lines.isEmpty())
        return head;
    const QList<QByteArray> requestLine = lines.first().trimmed().split(' ');
    if (requestLine.size() != 3 || !requestLine.at(2).startsWith("HTTP/1."))
        return head;
    head.method = requestLine.at(0);
    head.target = requestLine.at(1);
    if (head.method.isEmpty() || head.target.isEmpty())
        return head;
    int hostCount = 0;
    for (int i = 1; i < lines.size(); ++i) {
        const QByteArray line = lines.at(i).trimmed();
        const int colon = line.indexOf(':');
        if (colon <= 0)
            continue;
        if (line.left(colon).trimmed().toLower() == "host") {
            head.host = line.mid(colon + 1).trimmed();
            ++hostCount;
        }
    }
    // A request with two Host headers is ambiguous; refuse it rather than guess.
    head.ok = hostCount == 1;
    return head;
}

void ChatGptLoopbackServer::onNewConnection()
{
    if (!_server)
        return;
    while (_server->hasPendingConnections()) {
        QTcpSocket *s = _server->nextPendingConnection();
        if (!s)
            break;
        if (_finished) {
            s->abort();
            s->deleteLater();
            continue;
        }
        // All slots taken: push out the connection that has waited longest instead of
        // refusing the new one. Otherwise a few idle connections from another local
        // process could keep the browser's real callback out until the sign-in times out.
        if (_pending.size() >= kMaxPendingSockets) {
            QTcpSocket *oldest = nullptr;
            quint64 oldestOrder = 0;
            for (auto it = _pending.cbegin(); it != _pending.cend(); ++it) {
                if (!oldest || it.value().order < oldestOrder) {
                    oldest = it.key();
                    oldestOrder = it.value().order;
                }
            }
            if (oldest)
                dropSocket(oldest);
        }
        // Never buffer more than one oversized head inside the socket either.
        s->setReadBufferSize(kMaxHeadBytes + 1);

        Pending p;
        p.order = _nextOrder++;
        // The deadline timer is a child of the server, not a free single-shot that
        // captures `this`: the socket may outlive the server (respond() hands it over),
        // and a pending single-shot would then call into a deleted server.
        p.deadline = new QTimer(this);
        p.deadline->setSingleShot(true);
        connect(p.deadline, &QTimer::timeout, this, [this, s]() { dropSocket(s); });
        p.deadline->start(kHeadDeadlineMs);
        _pending.insert(s, p);

        connect(s, &QTcpSocket::readyRead, this, [this, s]() { onReadyRead(s); });
        connect(s, &QTcpSocket::disconnected, this, [this, s]() { dropSocket(s); });
    }
}

void ChatGptLoopbackServer::dropSocket(QTcpSocket *socket)
{
    auto it = _pending.find(socket);
    if (it == _pending.end())
        return;
    QTimer *deadline = it.value().deadline;
    _pending.erase(it);
    if (deadline) {
        deadline->stop();
        deadline->deleteLater();
    }
    socket->disconnect(this);
    socket->abort();
    socket->deleteLater();
}

void ChatGptLoopbackServer::dropAllPending()
{
    const auto sockets = _pending.keys();
    for (QTcpSocket *s : sockets)
        dropSocket(s);
}

void ChatGptLoopbackServer::onReadyRead(QTcpSocket *s)
{
    auto it = _pending.find(s);
    if (it == _pending.end())
        return;
    const qint64 room = kMaxHeadBytes + 1 - it.value().buffer.size();
    if (room > 0)
        it.value().buffer += s->read(room);
    const QByteArray buf = it.value().buffer;
    if (buf.indexOf("\r\n\r\n") < 0) {
        if (buf.size() > kMaxHeadBytes)
            respond(s, 431, "Request Header Fields Too Large", QStringLiteral("Request too large."), false);
        return;
    }

    const RequestHead head = parseRequestHead(buf);
    if (!head.ok) {
        respond(s, 400, "Bad Request", QStringLiteral("Bad request."), false);
        return;
    }
    if (head.method != "GET") {
        respond(s, 405, "Method Not Allowed", QStringLiteral("Not supported."), false);
        return;
    }
    if (head.host != QByteArray("127.0.0.1:") + QByteArray::number(_port)) {
        respond(s, 400, "Bad Request", QStringLiteral("Bad request."), false);
        return;
    }
    const ChatGptOAuth::Callback cb = ChatGptOAuth::parseCallbackTarget(head.target);
    if (cb.path != ChatGptOAuth::callbackPath()) {
        respond(s, 404, "Not Found", QStringLiteral("Not found."), false);
        return;
    }
    if (cb.duplicateParameter || cb.state.isEmpty()
        || !ChatGptOAuth::constantTimeEquals(cb.state.toUtf8(), _expectedState.toUtf8())) {
        respond(s, 400, "Bad Request",
                QStringLiteral("This sign-in link is no longer valid. Please return to MidiEditor AI."), false);
        return;
    }

    if (cb.error == QLatin1String("access_denied")) {
        respond(s, 200, "OK", QStringLiteral("Sign-in was cancelled. You can close this tab and return to MidiEditor AI."),
                true);
        emit accessDenied();
        return;
    }
    if (!cb.error.isEmpty() || cb.code.isEmpty()) {
        respond(s, 200, "OK",
                QStringLiteral("Sign-in did not complete. You can close this tab and return to MidiEditor AI."), true);
    } else {
        // The code exchange and the ID-token check still lie ahead, so the page must not
        // claim success; the app reports the outcome.
        respond(s, 200, "OK", QStringLiteral("You can close this tab and return to MidiEditor AI."), true);
    }
    emit callbackAccepted(cb);
}

void ChatGptLoopbackServer::respond(QTcpSocket *s, int status, const QByteArray &reason, const QString &message,
                                    bool closeServerAfter)
{
    auto it = _pending.find(s);
    if (it != _pending.end()) {
        if (QTimer *deadline = it.value().deadline) {
            deadline->stop();
            deadline->deleteLater();
        }
        _pending.erase(it);
    }
    s->disconnect(this);

    const QByteArray body = pageFor(message);
    QByteArray resp;
    resp += "HTTP/1.1 " + QByteArray::number(status) + ' ' + reason + "\r\n";
    resp += "Content-Type: text/html; charset=utf-8\r\n";
    resp += "Content-Length: " + QByteArray::number(body.size()) + "\r\n";
    resp += "Cache-Control: no-store\r\n";
    resp += "Pragma: no-cache\r\n";
    resp += "Referrer-Policy: no-referrer\r\n";
    resp += "X-Content-Type-Options: nosniff\r\n";
    resp += "Content-Security-Policy: default-src 'none'; style-src 'unsafe-inline'\r\n";
    resp += "Connection: close\r\n\r\n";
    resp += body;
    s->write(resp);

    // Let the page reach the browser, then close; a stalled peer is cut off. The socket
    // leaves the server's ownership so stopping or deleting the server (which happens right
    // after the accepted callback) cannot cut the page off mid-write.
    s->setParent(nullptr);
    connect(s, &QTcpSocket::disconnected, s, &QObject::deleteLater);
    QTimer::singleShot(2000, s, [s]() {
        s->abort();
        s->deleteLater();
    });
    // A request cut off at the head limit leaves unread bytes in the system's receive
    // queue; closing then resets the connection and the browser may lose the error page.
    // Such a peer gets its page, further input is discarded, and the close waits for the
    // peer (it was told "Connection: close") or for the cut-off above.
    if (status == 431 || s->bytesAvailable() > 0) {
        s->readAll();
        connect(s, &QTcpSocket::readyRead, s, [s]() { s->readAll(); });
    } else {
        s->disconnectFromHost();
    }

    if (closeServerAfter) {
        _finished = true;
        _overallTimer.stop();
        dropAllPending();
        if (_server) {
            _server->close();
            _server->deleteLater();
            _server = nullptr;
        }
    }
}
