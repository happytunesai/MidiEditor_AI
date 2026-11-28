/*
 * test_chatgpt_loopback
 *
 * The OAuth redirect listener of the ChatGPT sign-in (src/ai/ChatGptLoopbackServer),
 * driven with real sockets on 127.0.0.1:
 *   - parseRequestHead (request line, Host header, duplicates, incomplete heads);
 *   - the listener is bound to 127.0.0.1 and the redirect URI names that address;
 *   - /favicon.ico gets 404, a wrong Host 400, a stale state 400, POST 405, an
 *     oversized head 431 - and the listener keeps waiting after each;
 *   - the matching request gets the result page with no-store / no-referrer / CSP
 *     headers, emits the callback once, never echoes request data and closes the
 *     listener; a cancel on the consent page emits accessDenied;
 *   - the overall timeout stops the listener;
 *   - a connection that sends no request head is dropped after the head deadline, a
 *     ninth connection pushes out the oldest one, and deleting the server while a
 *     per-connection deadline is pending (also right after a response) is safe.
 */

#include <QtTest/QtTest>

#include <QHostAddress>
#include <QPointer>
#include <QSignalSpy>
#include <QTcpSocket>

#include "../src/ai/ChatGptLoopbackServer.h"

Q_DECLARE_METATYPE(ChatGptOAuth::Callback)

namespace {

QByteArray roundTrip(quint16 port, const QByteArray &request, int timeoutMs = 4000)
{
    QTcpSocket c;
    QByteArray resp;
    bool closed = false;
    QObject::connect(&c, &QTcpSocket::readyRead, [&]() { resp += c.readAll(); });
    QObject::connect(&c, &QTcpSocket::disconnected, [&]() { closed = true; });
    c.connectToHost(QHostAddress(QHostAddress::LocalHost), port);
    if (!QTest::qWaitFor([&]() { return c.state() == QAbstractSocket::ConnectedState; }, timeoutMs))
        return QByteArray();
    c.write(request);
    (void)QTest::qWaitFor([&]() { return closed || c.state() == QAbstractSocket::UnconnectedState; }, timeoutMs);
    resp += c.readAll();
    return resp;
}

QByteArray get(quint16 port, const QByteArray &target, const QByteArray &host = QByteArray())
{
    const QByteArray h = host.isNull() ? QByteArray("127.0.0.1:") + QByteArray::number(port) : host;
    return "GET " + target + " HTTP/1.1\r\nHost: " + h + "\r\nUser-Agent: test\r\n\r\n";
}

int statusOf(const QByteArray &resp)
{
    const QList<QByteArray> first = resp.left(resp.indexOf("\r\n")).split(' ');
    return first.size() >= 2 ? first.at(1).toInt() : 0;
}

bool canConnect(quint16 port)
{
    QTcpSocket c;
    c.connectToHost(QHostAddress(QHostAddress::LocalHost), port);
    return QTest::qWaitFor([&]() { return c.state() == QAbstractSocket::ConnectedState; }, 1000);
}

} // namespace

class TestChatGptLoopback : public QObject {
    Q_OBJECT

private slots:
    void initTestCase() { qRegisterMetaType<ChatGptOAuth::Callback>(); }

    void parseRequestHeadCases()
    {
        auto h = ChatGptLoopbackServer::parseRequestHead("GET /auth/callback?x=1 HTTP/1.1\r\nhOsT: 127.0.0.1:5\r\n\r\n");
        QVERIFY(h.ok);
        QCOMPARE(h.method, QByteArray("GET"));
        QCOMPARE(h.target, QByteArray("/auth/callback?x=1"));
        QCOMPARE(h.host, QByteArray("127.0.0.1:5"));

        QVERIFY(!ChatGptLoopbackServer::parseRequestHead("GET / HTTP/1.1\r\nHost: a\r\n").ok);          // incomplete
        QVERIFY(!ChatGptLoopbackServer::parseRequestHead("GET /\r\nHost: a\r\n\r\n").ok);               // no version
        QVERIFY(!ChatGptLoopbackServer::parseRequestHead("GET / SPDY/3\r\nHost: a\r\n\r\n").ok);
        QVERIFY(!ChatGptLoopbackServer::parseRequestHead("GET / HTTP/1.1\r\n\r\n").ok);                 // no Host
        QVERIFY(!ChatGptLoopbackServer::parseRequestHead("GET / HTTP/1.1\r\nHost: a\r\nHost: b\r\n\r\n").ok);
    }

    void boundToLoopbackOnly()
    {
        ChatGptLoopbackServer srv;
        QVERIFY(srv.start(QStringLiteral("st")));
        QCOMPARE(srv.listenAddress(), QStringLiteral("127.0.0.1"));
        QVERIFY(srv.port() != 0);
        QCOMPARE(srv.redirectUri(), QStringLiteral("http://127.0.0.1:%1/auth/callback").arg(srv.port()));
        srv.stop();
        QVERIFY(!srv.isListening());
    }

    void rejectsOtherRequestsAndKeepsListening()
    {
        ChatGptLoopbackServer srv;
        QSignalSpy accepted(&srv, &ChatGptLoopbackServer::callbackAccepted);
        QVERIFY(srv.start(QStringLiteral("st-ok")));
        const quint16 port = srv.port();

        QCOMPARE(statusOf(roundTrip(port, get(port, "/favicon.ico"))), 404);
        QVERIFY(srv.isListening());

        QCOMPARE(statusOf(roundTrip(port, get(port, "/auth/callback?code=c&state=st-ok", "localhost:1234"))), 400);
        QVERIFY(srv.isListening());

        QCOMPARE(statusOf(roundTrip(port, get(port, "/auth/callback?code=c&state=stale"))), 400);
        QVERIFY(srv.isListening());

        QCOMPARE(statusOf(roundTrip(port, get(port, "/auth/callback?code=c"))), 400);
        QVERIFY(srv.isListening());

        const QByteArray post = "POST /auth/callback?code=c&state=st-ok HTTP/1.1\r\nHost: 127.0.0.1:"
                                + QByteArray::number(port) + "\r\nContent-Length: 0\r\n\r\n";
        QCOMPARE(statusOf(roundTrip(port, post)), 405);
        QVERIFY(srv.isListening());

        const QByteArray huge = "GET /auth/callback?pad=" + QByteArray(9000, 'a') + " HTTP/1.1\r\n";
        QCOMPARE(statusOf(roundTrip(port, huge)), 431);
        QVERIFY(srv.isListening());

        QCOMPARE(accepted.count(), 0);
    }

    void acceptsMatchingRequestOnceAndCloses()
    {
        ChatGptLoopbackServer srv;
        QSignalSpy accepted(&srv, &ChatGptLoopbackServer::callbackAccepted);
        QSignalSpy denied(&srv, &ChatGptLoopbackServer::accessDenied);
        QVERIFY(srv.start(QStringLiteral("st-ok")));
        const quint16 port = srv.port();

        const QByteArray resp =
            roundTrip(port, get(port, "/auth/callback?code=ECHO%3Cscript%3E&state=st-ok&client_id=oaiapp_1"));
        QCOMPARE(statusOf(resp), 200);
        QVERIFY(resp.contains("Content-Type: text/html; charset=utf-8"));
        QVERIFY(resp.contains("Cache-Control: no-store"));
        QVERIFY(resp.contains("Referrer-Policy: no-referrer"));
        QVERIFY(resp.contains("Content-Security-Policy: default-src 'none'; style-src 'unsafe-inline'"));
        QVERIFY(resp.contains("Connection: close"));
        // The exchange and the ID-token check are still ahead: the page must not claim success.
        QVERIFY(resp.contains("You can close this tab and return to MidiEditor AI."));
        QVERIFY(!resp.contains("signed in"));
        QVERIFY(!resp.contains("ECHO"));
        QVERIFY(!resp.contains("oaiapp_1"));
        QVERIFY(!resp.contains("st-ok"));

        QCOMPARE(accepted.count(), 1);
        QCOMPARE(denied.count(), 0);
        const auto cb = accepted.at(0).at(0).value<ChatGptOAuth::Callback>();
        QCOMPARE(cb.code, QStringLiteral("ECHO<script>"));
        QCOMPARE(cb.clientId, QStringLiteral("oaiapp_1"));
        QVERIFY(!srv.isListening());
        QVERIFY(!canConnect(port));
        // The redirect URI stays stable after the listener closed.
        QCOMPARE(srv.redirectUri(), QStringLiteral("http://127.0.0.1:%1/auth/callback").arg(port));
    }

    void accessDeniedWithMatchingState()
    {
        ChatGptLoopbackServer srv;
        QSignalSpy accepted(&srv, &ChatGptLoopbackServer::callbackAccepted);
        QSignalSpy denied(&srv, &ChatGptLoopbackServer::accessDenied);
        QVERIFY(srv.start(QStringLiteral("st-ok")));
        const quint16 port = srv.port();
        const QByteArray resp = roundTrip(port, get(port, "/auth/callback?error=access_denied&state=st-ok"));
        QCOMPARE(statusOf(resp), 200);
        QVERIFY(resp.contains("Sign-in was cancelled."));
        QCOMPARE(denied.count(), 1);
        QCOMPARE(accepted.count(), 0);
        QVERIFY(!srv.isListening());
    }

    void forgedAccessDeniedIsIgnored()
    {
        ChatGptLoopbackServer srv;
        QSignalSpy denied(&srv, &ChatGptLoopbackServer::accessDenied);
        QVERIFY(srv.start(QStringLiteral("st-ok")));
        const quint16 port = srv.port();
        QCOMPARE(statusOf(roundTrip(port, get(port, "/auth/callback?error=access_denied&state=wrong"))), 400);
        QCOMPARE(denied.count(), 0);
        QVERIFY(srv.isListening());
    }

    void timesOut()
    {
        ChatGptLoopbackServer srv;
        QSignalSpy timedOut(&srv, &ChatGptLoopbackServer::timedOut);
        QVERIFY(srv.start(QStringLiteral("st"), 150));
        QTRY_COMPARE_WITH_TIMEOUT(timedOut.count(), 1, 3000);
        QVERIFY(!srv.isListening());
    }

    void idleConnectionIsDroppedAfterHeadDeadline()
    {
        ChatGptLoopbackServer srv;
        QVERIFY(srv.start(QStringLiteral("st")));
        QTcpSocket idle;
        bool closed = false;
        QObject::connect(&idle, &QTcpSocket::disconnected, [&]() { closed = true; });
        idle.connectToHost(QHostAddress(QHostAddress::LocalHost), srv.port());
        QVERIFY(QTest::qWaitFor([&]() { return idle.state() == QAbstractSocket::ConnectedState; }, 2000));
        idle.write("GET /auth/callback HTTP/1.1\r\n"); // never completes the head
        QVERIFY(QTest::qWaitFor([&]() { return closed; }, ChatGptLoopbackServer::kHeadDeadlineMs + 3000));
        QVERIFY(srv.isListening());
    }

    void fullSlotsPushOutTheOldestConnection()
    {
        ChatGptLoopbackServer srv;
        QVERIFY(srv.start(QStringLiteral("st")));
        const quint16 port = srv.port();

        QList<QTcpSocket *> idle;
        bool firstClosed = false;
        for (int i = 0; i < ChatGptLoopbackServer::kMaxPendingSockets; ++i) {
            auto *c = new QTcpSocket(this);
            if (i == 0)
                QObject::connect(c, &QTcpSocket::disconnected, [&]() { firstClosed = true; });
            c->connectToHost(QHostAddress(QHostAddress::LocalHost), port);
            QVERIFY(QTest::qWaitFor([&]() { return c->state() == QAbstractSocket::ConnectedState; }, 2000));
            idle.append(c);
            QTest::qWait(30); // let the server accept them in this order
        }
        // A ninth connection is still served, and the oldest idle one goes instead.
        QCOMPARE(statusOf(roundTrip(port, get(port, "/favicon.ico"))), 404);
        QVERIFY(QTest::qWaitFor([&]() { return firstClosed; }, 2000));
        for (int i = 1; i < idle.size(); ++i)
            QCOMPARE(idle.at(i)->state(), QAbstractSocket::ConnectedState);
        qDeleteAll(idle);
    }

    void deletingServerWithPendingDeadlineIsSafe()
    {
        // A connection with a running head deadline, then the server goes away.
        auto *srv = new ChatGptLoopbackServer;
        QVERIFY(srv->start(QStringLiteral("st-ok")));
        const quint16 port = srv->port();
        QTcpSocket pending;
        pending.connectToHost(QHostAddress(QHostAddress::LocalHost), port);
        QVERIFY(QTest::qWaitFor([&]() { return pending.state() == QAbstractSocket::ConnectedState; }, 2000));
        pending.write("GET /auth/");
        QTest::qWait(100);

        // A second server answers the matching callback and is deleted right away, the
        // way the sign-in flow drops it. A third answers an oversized head with 431 - that
        // socket lingers after the answer, past the moment its head deadline would have
        // fired - and is deleted at once as well. A deadline that outlived its server
        // would now call into freed memory.
        auto *srv2 = new ChatGptLoopbackServer;
        QVERIFY(srv2->start(QStringLiteral("st-2")));
        const quint16 port2 = srv2->port();
        QObject::connect(srv2, &ChatGptLoopbackServer::callbackAccepted, srv2, &QObject::deleteLater);
        QPointer<ChatGptLoopbackServer> guard2(srv2);
        auto *srv3 = new ChatGptLoopbackServer;
        QVERIFY(srv3->start(QStringLiteral("st-3")));
        const quint16 port3 = srv3->port();

        QTcpSocket late;
        QTcpSocket huge;
        QByteArray hugeResp;
        QObject::connect(&huge, &QTcpSocket::readyRead, [&]() { hugeResp += huge.readAll(); });
        late.connectToHost(QHostAddress(QHostAddress::LocalHost), port2);
        huge.connectToHost(QHostAddress(QHostAddress::LocalHost), port3);
        QVERIFY(QTest::qWaitFor([&]() {
            return late.state() == QAbstractSocket::ConnectedState
                   && huge.state() == QAbstractSocket::ConnectedState;
        }, 2000));
        // Send the heads shortly before the deadlines would fire.
        QTest::qWait(ChatGptLoopbackServer::kHeadDeadlineMs - 600);
        late.write(get(port2, "/auth/callback?code=c&state=st-2"));
        huge.write("GET /auth/callback?pad=" + QByteArray(9000, 'a') + " HTTP/1.1\r\n");
        QVERIFY(QTest::qWaitFor([&]() { return guard2.isNull(); }, 2000));
        QVERIFY(QTest::qWaitFor([&]() { return hugeResp.contains("\r\n\r\n"); }, 2000));
        QCOMPARE(statusOf(hugeResp), 431);
        delete srv3;

        delete srv;
        // Run the event loop well past every deadline: nothing may call into the
        // deleted servers.
        QTest::qWait(ChatGptLoopbackServer::kHeadDeadlineMs + 1000);
        QVERIFY(!canConnect(port));
    }

    void startRejectsEmptyState()
    {
        ChatGptLoopbackServer srv;
        QSignalSpy failed(&srv, &ChatGptLoopbackServer::failed);
        QVERIFY(!srv.start(QString()));
        QCOMPARE(failed.count(), 1);
    }
};

QTEST_GUILESS_MAIN(TestChatGptLoopback)
#include "test_chatgpt_loopback.moc"
