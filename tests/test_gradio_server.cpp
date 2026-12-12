/*
 * test_gradio_server
 *
 * MidiCreator: the Gradio client against a server on this computer - a
 * small HTTP/1.1 server on 127.0.0.1 that answers as the test says, so the
 * network state machines run for real without a Space.
 *
 *  1. /config: a JSON answer, a 404 with a JSON detail (said as the server's
 *     words, asked once - a client error is not repeated), an answer that is
 *     no JSON.
 *  2. A run (queue/join, then the queue/data event stream): the event id is
 *     taken from the join answer, the stream arrives in chunks that split
 *     events and their blank lines, carries comments (heartbeats) and events
 *     of other calls; the call ends once, with the result's data. A stream
 *     answered with an error page ends with the server's words; one that
 *     closes before the result says so; cancel() in the middle of the stream
 *     calls nothing back.
 *  3. Upload (the file goes up as multipart form data, the server path comes
 *     back) and download (the bytes, or the 404 as an error) - and the
 *     Hugging Face token never goes to a server that is not the Space over
 *     https.
 */

#include <QtTest/QtTest>
#include <QHostAddress>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QObject>
#include <QPointer>
#include <QTcpServer>
#include <QTcpSocket>
#include <QTimer>

#include <functional>
#include <memory>

#include "../src/generator/GradioClient.h"

namespace {

// One request as the server read it.
struct Request {
    QByteArray method;
    QByteArray path;     ///< with the query
    QByteArray headers;  ///< the whole head, lines as sent
    QByteArray body;
};

QByteArray reasonOf(int status) {
    switch (status) {
    case 200: return "OK";
    case 401: return "Unauthorized";
    case 404: return "Not Found";
    case 500: return "Internal Server Error";
    default: return "Status";
    }
}

// A complete answer, then the connection is closed.
void answer(QTcpSocket *socket, int status, const QByteArray &type, const QByteArray &body) {
    QByteArray head = "HTTP/1.1 " + QByteArray::number(status) + ' ' + reasonOf(status) + "\r\n";
    head += "Content-Type: " + type + "\r\n";
    head += "Content-Length: " + QByteArray::number(body.size()) + "\r\n";
    head += "Connection: close\r\n\r\n";
    socket->write(head + body);
    socket->disconnectFromHost();
}

void answerJson(QTcpSocket *socket, int status, const QJsonValue &json) {
    const QByteArray body = json.isArray() ? QJsonDocument(json.toArray()).toJson(QJsonDocument::Compact)
                                           : QJsonDocument(json.toObject()).toJson(QJsonDocument::Compact);
    answer(socket, status, "application/json", body);
}

// An event stream in chunks (chunked transfer, as Gradio sends it): every
// piece \a delayMs after the one before; \a end closes the stream after the
// last one, else it stays open (as a stream does until close_stream).
void stream(QTcpSocket *socket, const QList<QByteArray> &pieces, int delayMs, bool end) {
    socket->write("HTTP/1.1 200 OK\r\nContent-Type: text/event-stream\r\nCache-Control: no-cache\r\n"
                  "Transfer-Encoding: chunked\r\n\r\n");
    QPointer<QTcpSocket> s(socket);
    for (int i = 0; i <= pieces.size(); ++i) {
        QTimer::singleShot(delayMs * (i + 1), socket, [s, pieces, i, end]() {
            if (!s) return;
            if (i < pieces.size()) {
                s->write(QByteArray::number(pieces.at(i).size(), 16) + "\r\n" + pieces.at(i) + "\r\n");
            } else if (end) {
                s->write("0\r\n\r\n");
                s->disconnectFromHost();
            }
        });
    }
}

QByteArray sseEvent(const QJsonObject &message, const QByteArray &separator = "\n\n") {
    return "data: " + QJsonDocument(message).toJson(QJsonDocument::Compact) + separator;
}

// The server: every request is kept; \a respond answers it.
class FakeServer {
public:
    std::function<void(QTcpSocket *socket, const Request &request)> respond;
    QList<Request> requests;

    bool listen() {
        QObject::connect(&_server, &QTcpServer::newConnection, &_server, [this]() {
            while (QTcpSocket *socket = _server.nextPendingConnection()) accept(socket);
        });
        return _server.listen(QHostAddress::LocalHost);
    }
    QUrl root() const { return QUrl(QStringLiteral("http://127.0.0.1:%1").arg(_server.serverPort())); }
    bool anyHeader(const QByteArray &name) const {
        for (const Request &r : requests) {
            for (const QByteArray &line : r.headers.split('\n')) {
                if (line.trimmed().toLower().startsWith(name.toLower() + ':')) return true;
            }
        }
        return false;
    }

private:
    void accept(QTcpSocket *socket) {
        auto buffer = std::make_shared<QByteArray>();
        QObject::connect(socket, &QTcpSocket::readyRead, socket, [this, socket, buffer]() {
            *buffer += socket->readAll();
            for (;;) {
                const qsizetype headEnd = buffer->indexOf("\r\n\r\n");
                if (headEnd < 0) return;
                const QByteArray head = buffer->left(headEnd);
                qsizetype length = 0;
                for (const QByteArray &line : head.split('\n')) {
                    const QByteArray l = line.trimmed();
                    if (l.toLower().startsWith("content-length:")) length = l.mid(15).trimmed().toLongLong();
                }
                if (buffer->size() < headEnd + 4 + length) return;
                Request r;
                const QList<QByteArray> first = head.left(head.indexOf("\r\n")).split(' ');
                r.method = first.value(0);
                r.path = first.value(1);
                r.headers = head;
                r.body = buffer->mid(headEnd + 4, length);
                buffer->remove(0, headEnd + 4 + length);
                requests.append(r);
                if (respond) respond(socket, r);
            }
        });
        QObject::connect(socket, &QTcpSocket::disconnected, socket, &QObject::deleteLater);
    }

    QTcpServer _server;
};

} // namespace

class TestGradioServer : public QObject {
    Q_OBJECT

private slots:
    // /config: the app's description as JSON; a 404 is said with the
    // server's own words and asked once; an answer that is no JSON is refused.
    void config_answersAndErrors() {
        FakeServer server;
        QVERIFY(server.listen());
        int status = 200;
        QByteArray body;
        server.respond = [&](QTcpSocket *socket, const Request &r) {
            if (r.path != "/config") {
                answer(socket, 500, "text/plain", "unexpected request");
                return;
            }
            if (status == 200 && body.isEmpty()) {
                answerJson(socket, 200, QJsonObject{{"version", "5.9.1"}, {"components", QJsonArray()}});
            } else if (status == 200) {
                answer(socket, 200, "text/plain", body);
            } else {
                answerJson(socket, status, QJsonObject{{"detail", "Not Found"}});
            }
        };
        GradioClient client;
        client.setRootUrl(server.root());
        bool called = false, ok = false;
        QJsonObject config;
        QString error;
        auto done = [&](bool o, const QJsonObject &c, const UiText &e) {
            called = true;
            ok = o;
            config = c;
            error = e.english();
        };
        client.fetchConfig(done);
        QTRY_VERIFY(called);
        QVERIFY2(ok, qPrintable(error));
        QCOMPARE(config.value(QStringLiteral("version")).toString(), QStringLiteral("5.9.1"));
        QCOMPARE(GradioClient::apiPrefixOf(config), QStringLiteral("/gradio_api"));

        status = 404;
        called = false;
        client.fetchConfig(done);
        QTRY_VERIFY(called);
        QVERIFY(!ok);
        QVERIFY2(error.contains(QStringLiteral("HTTP 404")), qPrintable(error));
        QVERIFY2(error.contains(QStringLiteral("Server text: \"Not Found\"")), qPrintable(error));
        QTest::qWait(100);
        QCOMPARE(server.requests.size(), 2); // a client error is not asked again

        status = 200;
        body = "<html><body>Sleeping</body></html>";
        called = false;
        client.fetchConfig(done);
        QTRY_VERIFY(called);
        QVERIFY(!ok);
        QVERIFY2(error.contains(QStringLiteral("did not answer with JSON")), qPrintable(error));
        QVERIFY(!client.busy());
    }

    // A run: the join answers with the event id, the stream brings the
    // events in chunks that split an event and its blank line, with
    // heartbeats and another call's events in between; the call ends once,
    // with the result.
    void predict_streamInPiecesEndsOnceWithTheResult() {
        FakeServer server;
        QVERIFY(server.listen());
        const QByteArray completed =
            sseEvent(QJsonObject{{"msg", "process_completed"}, {"event_id", "E1"}, {"success", true},
                              {"output", QJsonObject{{"data", QJsonArray{"v1.mid", "v2.mid"}}}}});
        server.respond = [&](QTcpSocket *socket, const Request &r) {
            if (r.method == "POST" && r.path == "/gradio_api/queue/join") {
                answerJson(socket, 200, QJsonObject{{"event_id", "E1"}});
            } else if (r.method == "GET" && r.path.startsWith("/gradio_api/queue/data?session_hash=abc12345678")) {
                const QByteArray starts = sseEvent(QJsonObject{{"msg", "process_starts"}, {"event_id", "E1"}}, "\r\n\r\n");
                stream(socket,
                       {sseEvent(QJsonObject{{"msg", "estimation"}, {"event_id", "E1"}, {"rank", 0}}) + ": heartbeat\n\n"
                            + starts.left(20),
                        starts.mid(20, starts.size() - 22),
                        starts.right(2)
                            + sseEvent(QJsonObject{{"msg", "process_generating"}, {"event_id", "E2"}})
                            + sseEvent(QJsonObject{{"msg", "progress"}, {"event_id", "E1"},
                                                {"progress_data", QJsonArray{QJsonObject{{"index", 3}, {"length", 10}}}}}),
                        completed.left(completed.size() - 1),
                        completed.right(1)
                            + sseEvent(QJsonObject{{"msg", "process_completed"}, {"event_id", "E1"}, {"success", false}})},
                       20, false);
            } else {
                answer(socket, 404, "text/plain", "no such route");
            }
        };
        GradioClient client;
        client.setRootUrl(server.root());
        QList<QJsonObject> messages;
        int calls = 0;
        bool ok = false;
        QJsonArray data;
        QString error;
        client.predict(7, QJsonArray{"prompt", QJsonValue()}, QStringLiteral("abc12345678"),
                       [&](const QJsonObject &m) { messages << m; },
                       [&](bool o, const QJsonArray &d, const UiText &e) {
                           ++calls;
                           ok = o;
                           data = d;
                           error = e.english();
                       });
        QTRY_COMPARE(calls, 1);
        QVERIFY2(ok, qPrintable(error));
        QCOMPARE(data, QJsonArray({"v1.mid", "v2.mid"}));
        QStringList seen;
        for (const QJsonObject &m : messages) {
            seen << m.value(QStringLiteral("msg")).toString();
            QCOMPARE(m.value(QStringLiteral("event_id")).toString(), QStringLiteral("E1"));
        }
        QCOMPARE(seen, QStringList({"estimation", "process_starts", "progress"}));
        QTest::qWait(150);
        QCOMPARE(calls, 1); // the later "failed" completion of the same event is not heard
        QTRY_VERIFY(!client.busy()); // the stream is dropped after the result

        // what the join carried: the handler, the inputs and the session
        QVERIFY(!server.requests.isEmpty());
        const QJsonObject join = QJsonDocument::fromJson(server.requests.first().body).object();
        QCOMPARE(join.value(QStringLiteral("fn_index")).toInt(), 7);
        QCOMPARE(join.value(QStringLiteral("session_hash")).toString(), QStringLiteral("abc12345678"));
        QCOMPARE(join.value(QStringLiteral("data")).toArray().size(), 2);
    }

    // The stream answered with an error (the session is gone): the call ends
    // with the server's words. A stream that closes before the result says
    // that instead of waiting.
    void predict_streamErrorsAndEarlyEnd() {
        FakeServer server;
        QVERIFY(server.listen());
        bool earlyEnd = false;
        server.respond = [&](QTcpSocket *socket, const Request &r) {
            if (r.path == "/gradio_api/queue/join") {
                answerJson(socket, 200, QJsonObject{{"event_id", "E9"}});
            } else if (!earlyEnd) {
                answerJson(socket, 404, QJsonObject{{"detail", "Session not found."}});
            } else {
                stream(socket, {sseEvent(QJsonObject{{"msg", "estimation"}, {"event_id", "E9"}, {"rank", 2}})}, 10, true);
            }
        };
        GradioClient client;
        client.setRootUrl(server.root());
        int calls = 0;
        bool ok = true;
        QString error;
        auto done = [&](bool o, const QJsonArray &, const UiText &e) {
            ++calls;
            ok = o;
            error = e.english();
        };
        client.predict(0, QJsonArray(), QStringLiteral("s1"), nullptr, done);
        QTRY_COMPARE(calls, 1);
        QVERIFY(!ok);
        QVERIFY2(error.contains(QStringLiteral("HTTP 404")), qPrintable(error));
        QVERIFY2(error.contains(QStringLiteral("Session not found.")), qPrintable(error));

        earlyEnd = true;
        client.predict(0, QJsonArray(), QStringLiteral("s2"), nullptr, done);
        QTRY_COMPARE(calls, 2);
        QVERIFY(!ok);
        QVERIFY2(error.contains(QStringLiteral("closed the connection before the result")), qPrintable(error));
        QTest::qWait(100);
        QCOMPARE(calls, 2);
    }

    // An error answer to the stream is no stream: a result event inside its
    // body does not turn the error into a success, and an error body that
    // never ends does not keep the call open.
    void predict_errorStreamIsNoAnswer() {
        FakeServer server;
        QVERIFY(server.listen());
        const QByteArray completed =
            sseEvent(QJsonObject{{"msg", "process_completed"}, {"event_id", "E5"}, {"success", true},
                              {"output", QJsonObject{{"data", QJsonArray{"fake.mid"}}}}});
        bool endless = false;
        server.respond = [&](QTcpSocket *socket, const Request &r) {
            if (r.path == "/gradio_api/queue/join") {
                answerJson(socket, 200, QJsonObject{{"event_id", "E5"}});
            } else if (!endless) {
                answer(socket, 500, "text/event-stream", completed);
            } else {
                socket->write("HTTP/1.1 500 Internal Server Error\r\nContent-Type: text/event-stream\r\n"
                              "Transfer-Encoding: chunked\r\n\r\n");
                const QByteArray piece = completed + QByteArray(300, 'x');
                auto *timer = new QTimer(socket);
                QObject::connect(timer, &QTimer::timeout, socket, [socket, piece]() {
                    socket->write(QByteArray::number(piece.size(), 16) + "\r\n" + piece + "\r\n");
                });
                timer->start(10);
            }
        };
        GradioClient client;
        client.setRootUrl(server.root());
        int calls = 0;
        bool ok = true;
        QString error;
        auto done = [&](bool o, const QJsonArray &, const UiText &e) {
            ++calls;
            ok = o;
            error = e.english();
        };
        client.predict(0, QJsonArray(), QStringLiteral("s5"), nullptr, done);
        QTRY_COMPARE(calls, 1);
        QVERIFY(!ok);
        QVERIFY2(error.contains(QStringLiteral("HTTP 500")), qPrintable(error));

        endless = true;
        client.predict(0, QJsonArray(), QStringLiteral("s6"), nullptr, done);
        QTRY_COMPARE_WITH_TIMEOUT(calls, 2, 3000);
        QVERIFY(!ok);
        QVERIFY2(error.contains(QStringLiteral("HTTP 500")), qPrintable(error));
        QTRY_VERIFY(!client.busy());
    }

    // A message handler that cancels the call: the result that arrived in the
    // same piece of the stream is not handed on.
    void cancel_fromTheMessageHandler() {
        FakeServer server;
        QVERIFY(server.listen());
        server.respond = [&](QTcpSocket *socket, const Request &r) {
            if (r.path == "/gradio_api/queue/join") {
                answerJson(socket, 200, QJsonObject{{"event_id", "E7"}});
            } else {
                stream(socket,
                       {sseEvent(QJsonObject{{"msg", "estimation"}, {"event_id", "E7"}, {"rank", 0}})
                        + sseEvent(QJsonObject{{"msg", "process_completed"}, {"event_id", "E7"}, {"success", true},
                                               {"output", QJsonObject{{"data", QJsonArray{"late.mid"}}}}})},
                       10, true);
            }
        };
        GradioClient client;
        client.setRootUrl(server.root());
        int messages = 0, calls = 0;
        client.predict(0, QJsonArray(), QStringLiteral("s7"),
                       [&](const QJsonObject &) {
                           ++messages;
                           client.cancel();
                       },
                       [&](bool, const QJsonArray &, const UiText &) { ++calls; });
        QTRY_COMPARE(messages, 1);
        QTest::qWait(100);
        QCOMPARE(calls, 0);
        QCOMPARE(messages, 1);
        QVERIFY(!client.busy());
    }

    // A redirect to another origin (here another port of this computer) is
    // not followed: neither the request nor its body reaches that server.
    void redirect_staysOnTheServersOrigin() {
        FakeServer server;
        FakeServer elsewhere;
        QVERIFY(server.listen());
        QVERIFY(elsewhere.listen());
        server.respond = [&](QTcpSocket *socket, const Request &) {
            socket->write("HTTP/1.1 307 Temporary Redirect\r\nLocation: " + elsewhere.root().toEncoded()
                          + "/gradio_api/upload\r\nContent-Length: 0\r\nConnection: close\r\n\r\n");
            socket->disconnectFromHost();
        };
        elsewhere.respond = [&](QTcpSocket *socket, const Request &) {
            answerJson(socket, 200, QJsonArray{"/tmp/elsewhere.mid"});
        };
        GradioClient client;
        client.setRootUrl(server.root());
        bool called = false, ok = true;
        client.upload(QByteArray("MThd"), QStringLiteral("prompt.mid"), [&](bool o, const QString &, const UiText &) {
            called = true;
            ok = o;
        });
        QTRY_VERIFY(called);
        QVERIFY(!ok);
        QVERIFY(elsewhere.requests.isEmpty());
        QCOMPARE(server.requests.size(), 1);
    }

    // cancel() while the stream runs: nothing is called back, also not when
    // the server goes on sending (the result included).
    void cancel_midStreamCallsNothingBack() {
        FakeServer server;
        QVERIFY(server.listen());
        server.respond = [&](QTcpSocket *socket, const Request &r) {
            if (r.path == "/gradio_api/queue/join") {
                answerJson(socket, 200, QJsonObject{{"event_id", "E3"}});
            } else {
                stream(socket,
                       {sseEvent(QJsonObject{{"msg", "estimation"}, {"event_id", "E3"}, {"rank", 0}}),
                        sseEvent(QJsonObject{{"msg", "process_generating"}, {"event_id", "E3"}}),
                        sseEvent(QJsonObject{{"msg", "process_completed"}, {"event_id", "E3"}, {"success", true},
                                          {"output", QJsonObject{{"data", QJsonArray{"late.mid"}}}}})},
                       60, true);
            }
        };
        GradioClient client;
        client.setRootUrl(server.root());
        int messages = 0, calls = 0;
        client.predict(0, QJsonArray(), QStringLiteral("s3"), [&](const QJsonObject &) { ++messages; },
                       [&](bool, const QJsonArray &, const UiText &) { ++calls; });
        QTRY_VERIFY(messages >= 1);
        client.cancel();
        QVERIFY(!client.busy());
        QTest::qWait(300); // the rest of the stream, the result included, would have come by now
        QCOMPARE(calls, 0);
        QCOMPARE(messages, 1);
    }

    // A transfer that breaks off after a good header (the connection drops
    // inside the body) is a failed connection, not an answer "HTTP 200": it
    // may be tried again, and the piece that arrived is no server message.
    void brokenOffAfterAGoodHeader_isAConnectionFailure() {
        FakeServer server;
        QVERIFY(server.listen());
        server.respond = [&](QTcpSocket *socket, const Request &r) {
            if (r.path == "/gradio_api/queue/join") {
                answerJson(socket, 200, QJsonObject{{"event_id", "E7"}});
            } else if (r.path.startsWith("/gradio_api/file=")) {
                // 1000 bytes announced, 14 sent
                socket->write("HTTP/1.1 200 OK\r\nContent-Type: audio/midi\r\nContent-Length: 1000\r\n\r\n");
                socket->write(QByteArray("MThd\x00\x00\x00\x06\x00\x01\x00\x01\x01\xe0", 14));
                socket->flush();
                QTimer::singleShot(30, socket, [socket]() { socket->abort(); });
            } else {
                // a chunked stream cut inside a chunk
                socket->write("HTTP/1.1 200 OK\r\nContent-Type: text/event-stream\r\n"
                              "Transfer-Encoding: chunked\r\n\r\n40\r\ndata: {\"msg\":");
                socket->flush();
                QTimer::singleShot(30, socket, [socket]() { socket->abort(); });
            }
        };
        GradioClient client;
        client.setRootUrl(server.root());

        bool called = false, ok = true, transient = false;
        int status = -2;
        QString error;
        client.download(QUrl(server.root().toString() + QStringLiteral("/gradio_api/file=/tmp/cut.mid")),
                        [&](bool o, const QByteArray &, const UiText &e) {
                            called = true;
                            ok = o;
                            error = e.english();
                            status = client.failureStatus();
                            transient = client.failureIsTransient();
                        });
        QTRY_VERIFY(called);
        QVERIFY(!ok);
        QCOMPARE(status, 0);
        QVERIFY(transient);
        QVERIFY2(!error.contains(QStringLiteral("HTTP 200")), qPrintable(error));
        QVERIFY2(!error.contains(QStringLiteral("MThd")), qPrintable(error));

        called = false;
        ok = true;
        status = -2;
        client.predict(0, QJsonArray(), QStringLiteral("s1"), nullptr,
                       [&](bool o, const QJsonArray &, const UiText &e) {
                           called = true;
                           ok = o;
                           error = e.english();
                           status = client.failureStatus();
                       });
        QTRY_VERIFY(called);
        QVERIFY(!ok);
        QCOMPARE(status, 0);
        QVERIFY2(!error.contains(QStringLiteral("HTTP 200")), qPrintable(error));
    }

    // The prompt goes up as multipart form data ("files"), the server's path
    // comes back; a generated file comes down as bytes, a missing one as an
    // error. A token set for the Space is never sent to a server on this
    // computer (plain http, not the Space).
    void uploadDownload_andNoTokenToAnotherServer() {
        FakeServer server;
        QVERIFY(server.listen());
        const QByteArray midi("MThd\x00\x00\x00\x06\x00\x01\x00\x01\x01\xe0", 14);
        server.respond = [&](QTcpSocket *socket, const Request &r) {
            if (r.method == "POST" && r.path == "/gradio_api/upload") {
                answerJson(socket, 200, QJsonArray{"/tmp/gradio/abc/prompt.mid"});
            } else if (r.method == "GET" && r.path == "/gradio_api/file=/tmp/gradio/out/v1.mid") {
                answer(socket, 200, "audio/midi", midi);
            } else {
                answerJson(socket, 404, QJsonObject{{"detail", "File not found"}});
            }
        };
        GradioClient client;
        client.setRootUrl(server.root());
        client.setToken(QStringLiteral("hf_secretsecretsecret"));

        bool called = false, ok = false;
        QString path, error;
        client.upload(midi, QStringLiteral("prompt.mid"), [&](bool o, const QString &p, const UiText &e) {
            called = true;
            ok = o;
            path = p;
            error = e.english();
        });
        QTRY_VERIFY(called);
        QVERIFY2(ok, qPrintable(error));
        QCOMPARE(path, QStringLiteral("/tmp/gradio/abc/prompt.mid"));
        const Request &up = server.requests.last();
        QVERIFY(up.headers.toLower().contains("multipart/form-data"));
        QVERIFY(up.body.contains("name=\"files\""));
        QVERIFY(up.body.contains("filename=\"prompt.mid\""));
        QVERIFY(up.body.contains(midi));

        QByteArray bytes;
        called = false;
        const QUrl file = GradioClient::fileUrl(QJsonObject{{"path", "/tmp/gradio/out/v1.mid"}}, server.root(),
                                                QStringLiteral("/gradio_api"));
        client.download(file, [&](bool o, const QByteArray &b, const UiText &e) {
            called = true;
            ok = o;
            bytes = b;
            error = e.english();
        });
        QTRY_VERIFY(called);
        QVERIFY2(ok, qPrintable(error));
        QCOMPARE(bytes, midi);

        called = false;
        client.download(QUrl(server.root().toString() + QStringLiteral("/gradio_api/file=/tmp/gone.mid")),
                        [&](bool o, const QByteArray &b, const UiText &e) {
                            called = true;
                            ok = o;
                            bytes = b;
                            error = e.english();
                        });
        QTRY_VERIFY(called);
        QVERIFY(!ok);
        QVERIFY(bytes.isEmpty());
        QVERIFY2(error.contains(QStringLiteral("HTTP 404")), qPrintable(error));
        QVERIFY2(error.contains(QStringLiteral("File not found")), qPrintable(error));

        QCOMPARE(server.requests.size(), 3);
        QVERIFY(!server.anyHeader("Authorization"));
    }
};

QTEST_GUILESS_MAIN(TestGradioServer)
#include "test_gradio_server.moc"
