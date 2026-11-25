#ifndef CHATGPTLOOPBACKSERVER_H
#define CHATGPTLOOPBACKSERVER_H

#include "ChatGptOAuth.h"

#include <QByteArray>
#include <QHash>
#include <QObject>
#include <QString>
#include <QTimer>

class QTcpServer;
class QTcpSocket;

/**
 * \class ChatGptLoopbackServer
 * \brief One-shot HTTP listener on 127.0.0.1 that receives the OAuth redirect.
 *
 * The rules come from the sign-in protocol and from what a loopback listener can be
 * attacked with:
 *  - bound to 127.0.0.1 only (never all interfaces), on a random port;
 *  - only "GET /auth/callback" with Host "127.0.0.1:<port>" is answered (the Host
 *    check defeats DNS rebinding from a web page);
 *  - other requests (the browser's /favicon.ico, a stale tab with an old state) get
 *    an error page and the server keeps listening, so they cannot abort the flow;
 *  - the first request with the matching state is answered with a result page, then
 *    the listener closes at once;
 *  - at most 8 pending sockets (a new connection pushes out the oldest one, so idle
 *    connections cannot lock the browser out), 8 KB of request head, 3 s per socket to
 *    send that head, and an overall timeout (default five minutes);
 *  - the pages never echo request data and carry no-store / no-referrer / CSP headers.
 * The state is the only parameter checked here; ChatGptAuth judges the rest of the
 * callback with ChatGptOAuth::judge().
 */
class ChatGptLoopbackServer : public QObject {
    Q_OBJECT
public:
    explicit ChatGptLoopbackServer(QObject *parent = nullptr);
    ~ChatGptLoopbackServer() override;

    /// Starts listening. Call before opening the browser.
    bool start(const QString &expectedState, int timeoutMs = 5 * 60 * 1000);
    bool isListening() const;
    quint16 port() const;
    /// The address the listener is bound to ("127.0.0.1"), empty when not listening.
    QString listenAddress() const;
    /// "http://127.0.0.1:<port>/auth/callback" (the port of the last start(), also after closing)
    QString redirectUri() const;
    /// Closes the listener and every open socket. Emits nothing.
    void stop();

    struct RequestHead {
        bool ok = false;
        QByteArray method;
        QByteArray target;
        QByteArray host;
    };
    /// Parses "METHOD target HTTP/1.x" and the Host header of a complete request head.
    static RequestHead parseRequestHead(const QByteArray &raw);

    static constexpr int kMaxPendingSockets = 8;
    static constexpr int kMaxHeadBytes = 8 * 1024;
    /// How long a connection may take to send its request head before it is dropped.
    static constexpr int kHeadDeadlineMs = 3 * 1000;

signals:
    /// A callback on the right path with the matching state (may still carry an error).
    void callbackAccepted(const ChatGptOAuth::Callback &callback);
    /// The user cancelled on the consent page (state already checked).
    void accessDenied();
    void timedOut();
    void failed(const QString &message);

private slots:
    void onNewConnection();

private:
    void onReadyRead(QTcpSocket *socket);
    void respond(QTcpSocket *socket, int status, const QByteArray &reason, const QString &message,
                 bool closeServerAfter);
    void dropSocket(QTcpSocket *socket);

    QTcpServer *_server = nullptr;
    QString _expectedState;
    quint16 _port = 0; ///< kept after the listener closes, so redirectUri() stays stable
    void dropAllPending();

    /// A connection that has not sent a complete request head yet.
    struct Pending {
        QByteArray buffer;
        QTimer *deadline = nullptr; ///< owned by the server, so it can never outlive it
        quint64 order = 0;          ///< accept order, used to push out the oldest connection
    };

    QTimer _overallTimer;
    QHash<QTcpSocket *, Pending> _pending;
    quint64 _nextOrder = 0;
    bool _finished = false;
};

#endif // CHATGPTLOOPBACKSERVER_H
