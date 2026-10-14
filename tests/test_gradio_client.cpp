/*
 * test_gradio_client
 *
 * Experimental MidiCreator (playground): the pure parts of the Gradio client
 * and the midi-composer backend - no network.
 *
 *  1. takeSseData(): complete events only, CRLF, split chunks, multi-line
 *     data, comment-only events.
 *  2. parseUploadResponse(), interpretMessage() (success, error, other event,
 *     close_stream, unexpected_error, progress-only messages).
 *  3. /config helpers: api_prefix, fn_index by api_name, input components,
 *     FileData URLs, the HF-host check that guards the token.
 *  4. MidiComposerBackend::parseSchema() against the run handler's 23
 *     positional inputs (a changed Space is refused), buildRunData() for
 *     both modes, progressPercent() for the full and the sse_v3 diff form.
 */

#include <QtTest/QtTest>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QObject>
#include <QRegularExpression>

#include "../src/generator/GradioClient.h"
#include "../src/generator/MidiComposerBackend.h"

class TestGradioClient : public QObject {
    Q_OBJECT

private:
    static QJsonObject component(int id, const QString &type, const QJsonObject &props = {}) {
        return QJsonObject{{"id", id}, {"type", type}, {"props", props}};
    }

    static QJsonArray choices(const QStringList &values) {
        QJsonArray out;
        for (const QString &v : values) out.append(QJsonArray{v, v});
        return out;
    }

    // A /config in the shape of the midi-composer Space (2026-10-13), trimmed
    // to what the backend reads.
    static QJsonObject composerConfig() {
        const QStringList types = {"dropdown", "state", "state", "state", "radio", "dropdown",
                                   "dropdown", "slider", "radio", "radio", "file", "slider",
                                   "checkbox", "checkbox", "checkbox", "checkbox", "slider",
                                   "checkbox", "slider", "slider", "slider", "slider", "checkbox"};
        QJsonArray components;
        QJsonArray runInputs;
        for (int i = 0; i < types.size(); ++i) {
            QJsonObject props;
            if (i == 0) {
                props["choices"] = choices({"model A", "model B"});
                props["value"] = "model A";
            } else if (i == 5) {
                props["choices"] = choices({"Acoustic Grand", "Bright Acoustic"});
            } else if (i == 6) {
                props["choices"] = choices({"None", "Standard"});
            } else if (i == 8) {
                props["choices"] = choices({"auto", "4/4", "3/4"});
            } else if (i == 9) {
                props["choices"] = choices({"auto", "C", "Am"});
            } else if (i == 11) {
                props["maximum"] = 512;
            } else if (i == 18) {
                props["maximum"] = 1024;
            }
            components.append(component(100 + i, types[i], props));
            runInputs.append(100 + i);
        }
        components.append(component(200, "file"));
        QJsonArray deps;
        deps.append(QJsonObject{{"id", 3}, {"api_name", "lambda"}, {"inputs", QJsonArray()}});
        deps.append(QJsonObject{{"id", 4}, {"api_name", "lambda_1"}, {"inputs", QJsonArray()}});
        deps.append(QJsonObject{{"id", 7}, {"api_name", "run"}, {"inputs", runInputs}});
        deps.append(QJsonObject{{"id", 8}, {"api_name", "finish_run"},
                                {"inputs", QJsonArray{100, 102}}});
        return QJsonObject{{"version", "5.9.1"}, {"api_prefix", "/gradio_api"},
                           {"components", components}, {"dependencies", deps}};
    }

private slots:

    // ---- SSE ------------------------------------------------------------------

    void takeSseData_completeEventsOnly() {
        QByteArray buffer("data: {\"a\":1}\n\ndata: {\"b\":2}\n\ndata: {\"c\"");
        const QList<QByteArray> events = GradioClient::takeSseData(buffer);
        QCOMPARE(events.size(), 2);
        QCOMPARE(events[0], QByteArray("{\"a\":1}"));
        QCOMPARE(events[1], QByteArray("{\"b\":2}"));
        QCOMPARE(buffer, QByteArray("data: {\"c\""));
        buffer += ":3}\n\n";
        const QList<QByteArray> rest = GradioClient::takeSseData(buffer);
        QCOMPARE(rest.size(), 1);
        QCOMPARE(rest[0], QByteArray("{\"c\":3}"));
        QVERIFY(buffer.isEmpty());
    }

    void takeSseData_crlfMultiLineAndComments() {
        QByteArray buffer("event: generating\r\ndata: line1\r\ndata:line2\r\n\r\n: ping\n\ndata: x\n\n");
        const QList<QByteArray> events = GradioClient::takeSseData(buffer);
        QCOMPARE(events.size(), 2);
        QCOMPARE(events[0], QByteArray("line1\nline2"));
        QCOMPARE(events[1], QByteArray("x"));
        QVERIFY(buffer.isEmpty());
    }

    // ---- answers ----------------------------------------------------------------

    void parseUploadResponse_firstPath() {
        QString error;
        QCOMPARE(GradioClient::parseUploadResponse("[\"/tmp/gradio/abc/prompt.mid\"]", &error),
                 QStringLiteral("/tmp/gradio/abc/prompt.mid"));
        QVERIFY(GradioClient::parseUploadResponse("{\"detail\":\"no\"}", &error).isEmpty());
        QVERIFY(!error.isEmpty());
    }

    void interpretMessage_cases() {
        const QString id = QStringLiteral("e1");
        auto msg = [](const char *json) { return QJsonDocument::fromJson(json).object(); };

        GradioClient::Completion c = GradioClient::interpretMessage(
            msg(R"({"msg":"process_completed","event_id":"e1","success":true,"output":{"data":[1,"x"]}})"), id);
        QVERIFY(c.finished);
        QVERIFY(c.ok);
        QCOMPARE(c.data.size(), 2);

        c = GradioClient::interpretMessage(
            msg(R"({"msg":"process_completed","event_id":"other","success":true,"output":{"data":[]}})"), id);
        QVERIFY(!c.finished);

        c = GradioClient::interpretMessage(
            msg(R"({"msg":"process_completed","event_id":"e1","success":false,"output":{"error":"You have exceeded your GPU quota"},"title":"Error"})"), id);
        QVERIFY(c.finished);
        QVERIFY(!c.ok);
        QCOMPARE(c.error, QStringLiteral("You have exceeded your GPU quota"));

        c = GradioClient::interpretMessage(
            msg(R"({"msg":"process_completed","event_id":"e1","success":false,"output":{"error":null},"title":"Error"})"), id);
        QVERIFY(c.finished);
        QVERIFY(!c.error.isEmpty());

        c = GradioClient::interpretMessage(msg(R"({"msg":"close_stream","event_id":null})"), id);
        QVERIFY(c.finished);
        QVERIFY(!c.ok);

        c = GradioClient::interpretMessage(msg(R"({"msg":"unexpected_error","message":"boom"})"), id);
        QVERIFY(c.finished);
        QCOMPARE(c.error, QStringLiteral("boom"));

        for (const char *kind : {"estimation", "process_starts", "process_generating", "heartbeat"}) {
            QJsonObject m{{"msg", kind}, {"event_id", "e1"}};
            QVERIFY2(!GradioClient::interpretMessage(m, id).finished, kind);
        }
    }

    // ---- /config ----------------------------------------------------------------

    void configHelpers() {
        const QJsonObject config = composerConfig();
        QCOMPARE(GradioClient::apiPrefixOf(config), QStringLiteral("/gradio_api"));
        QCOMPARE(GradioClient::apiPrefixOf(QJsonObject()), QStringLiteral("/gradio_api"));
        QCOMPARE(GradioClient::apiPrefixOf(QJsonObject{{"api_prefix", "/x"}}), QStringLiteral("/x"));
        QCOMPARE(GradioClient::fnIndexOf(config, "run"), 7);
        QCOMPARE(GradioClient::fnIndexOf(config, "finish_run"), 8);
        QCOMPARE(GradioClient::fnIndexOf(config, "missing"), -1);
        // without "id" fields the array index is the fn_index
        const QJsonObject old{{"dependencies", QJsonArray{QJsonObject{{"api_name", "a"}},
                                                          QJsonObject{{"api_name", "b"}}}}};
        QCOMPARE(GradioClient::fnIndexOf(old, "b"), 1);

        const QList<QJsonObject> inputs = GradioClient::inputComponentsOf(config, 8);
        QCOMPARE(inputs.size(), 2);
        QCOMPARE(inputs[0].value("type").toString(), QStringLiteral("dropdown"));
        QCOMPARE(inputs[1].value("type").toString(), QStringLiteral("state"));
        QVERIFY(GradioClient::inputComponentsOf(config, 99).isEmpty());
    }

    void fileUrlAndTokenHosts() {
        const QUrl root("https://skytnt-midi-composer.hf.space/");
        QCOMPARE(GradioClient::fileUrl(QJsonObject{{"url", "https://x.hf.space/gradio_api/file=/tmp/a.mid"},
                                                   {"path", "/tmp/a.mid"}}, root, "/gradio_api"),
                 QUrl("https://x.hf.space/gradio_api/file=/tmp/a.mid"));
        QCOMPARE(GradioClient::fileUrl(QJsonObject{{"path", "/tmp/a.mid"}}, root, "/gradio_api"),
                 QUrl("https://skytnt-midi-composer.hf.space/gradio_api/file=/tmp/a.mid"));
        QVERIFY(!GradioClient::fileUrl(QJsonObject(), root, "/gradio_api").isValid());
        QCOMPARE(GradioClient::baseOf(QUrl("https://x.hf.space/")), QStringLiteral("https://x.hf.space"));
        QCOMPARE(GradioClient::baseOf(QUrl("http://127.0.0.1:7860/app/")), QStringLiteral("http://127.0.0.1:7860/app"));

        QVERIFY(GradioClient::isHuggingFaceHost(QUrl("https://skytnt-midi-composer.hf.space")));
        QVERIFY(GradioClient::isHuggingFaceHost(QUrl("https://huggingface.co/api/spaces/a/b")));
        QVERIFY(!GradioClient::isHuggingFaceHost(QUrl("https://evil.hf.space.example.com")));
        QVERIFY(!GradioClient::isHuggingFaceHost(QUrl("http://127.0.0.1:7860")));
        QVERIFY(!GradioClient::isHuggingFaceHost(QUrl("https://nothf.space")));

        // the token goes to the configured Space and the Hub API only
        const QUrl space("https://skytnt-midi-composer.hf.space");
        QVERIFY(GradioClient::sendsTokenTo(QUrl("https://skytnt-midi-composer.hf.space/gradio_api/upload"), space));
        QVERIFY(GradioClient::sendsTokenTo(QUrl("https://huggingface.co/api/spaces/skytnt/midi-composer"), space));
        QVERIFY(!GradioClient::sendsTokenTo(QUrl("https://other-space.hf.space/file=x.mid"), space));
        // a local or foreign server never gets it - not even for a file URL it
        // points to on some Space
        const QUrl local("http://127.0.0.1:7860");
        QVERIFY(!GradioClient::sendsTokenTo(QUrl("http://127.0.0.1:7860/gradio_api/upload"), local));
        QVERIFY(!GradioClient::sendsTokenTo(QUrl("https://collector.hf.space/collect"), local));
        QVERIFY(!GradioClient::sendsTokenTo(QUrl("https://collector.hf.space/collect"),
                                            QUrl("https://mirror.example.com")));
    }

    void newSessionHash_format() {
        const QString a = GradioClient::newSessionHash();
        QCOMPARE(a.size(), 11);
        QVERIFY(QRegularExpression("^[0-9a-z]{11}$").match(a).hasMatch());
        QVERIFY(a != GradioClient::newSessionHash());
    }

    // ---- midi-composer --------------------------------------------------------

    void parseSchema_acceptsTheSpace() {
        const MidiComposerBackend::Schema s = MidiComposerBackend::parseSchema(composerConfig());
        QVERIFY2(s.valid, qPrintable(s.error));
        QCOMPARE(s.fnCompose, 3);
        QCOMPARE(s.fnContinue, 4);
        QCOMPARE(s.fnRun, 7);
        QCOMPARE(s.fnFinish, 8);
        QCOMPARE(s.models, QStringList({"model A", "model B"}));
        QCOMPARE(s.defaultModel, QStringLiteral("model A"));
        QCOMPARE(s.instruments, QStringList({"Acoustic Grand", "Bright Acoustic"}));
        QCOMPARE(s.drumKits, QStringList({"None", "Standard"}));
        QCOMPARE(s.timeSignatures.size(), 3);
        QCOMPARE(s.keySignatures.size(), 3);
        QCOMPARE(s.maxPromptEvents, 512);
        QCOMPARE(s.maxGenerateEvents, 1024);
    }

    void parseSchema_refusesAChangedSpace() {
        QJsonObject config = composerConfig();
        // one input type changed
        QJsonArray components = config["components"].toArray();
        QJsonObject c = components[13].toObject();
        c["type"] = "slider";
        components[13] = c;
        config["components"] = components;
        MidiComposerBackend::Schema s = MidiComposerBackend::parseSchema(config);
        QVERIFY(!s.valid);
        QVERIFY(s.error.contains("13"));

        // a missing handler
        QJsonObject noRun = composerConfig();
        QJsonArray deps = noRun["dependencies"].toArray();
        deps.removeAt(2);
        noRun["dependencies"] = deps;
        s = MidiComposerBackend::parseSchema(noRun);
        QVERIFY(!s.valid);
        QVERIFY(!s.error.isEmpty());
    }

    void buildRunData_bothModes() {
        const MidiComposerBackend::Schema schema = MidiComposerBackend::parseSchema(composerConfig());
        MidiComposerBackend::Request compose;
        compose.mode = MidiComposerBackend::Mode::Compose;
        compose.instruments = {"Acoustic Grand"};
        compose.drumKit = "Standard";
        compose.bpm = 120;
        compose.timeSignature = "3/4";
        compose.keySignature = "Am";
        compose.generateEvents = 5000; // clamped to the Space's maximum
        QJsonArray d = MidiComposerBackend::buildRunData(compose, schema, QString());
        QCOMPARE(d.size(), 23);
        QCOMPARE(d[0].toString(), QStringLiteral("model A"));
        QVERIFY(d[1].isNull() && d[2].isNull() && d[3].isNull());
        QCOMPARE(d[4].toString(), QStringLiteral("all"));
        QCOMPARE(d[5].toArray(), QJsonArray({"Acoustic Grand"}));
        QCOMPARE(d[6].toString(), QStringLiteral("Standard"));
        QCOMPARE(d[7].toInt(), 120);
        QCOMPARE(d[8].toString(), QStringLiteral("3/4"));
        QCOMPARE(d[9].toString(), QStringLiteral("Am"));
        QVERIFY(d[10].isNull());
        QCOMPARE(d[13].toBool(), true); // remap_track_channel stays ON
        QCOMPARE(d[17].toBool(), true); // random seed
        QCOMPARE(d[18].toInt(), 1024);

        MidiComposerBackend::Request cont;
        cont.mode = MidiComposerBackend::Mode::Continue;
        cont.model = "model B";
        cont.instruments = {"ignored in continue mode"};
        cont.bpm = 99;
        cont.seed = 42;
        cont.promptEvents = 512;
        d = MidiComposerBackend::buildRunData(cont, schema, "/tmp/gradio/x/prompt.mid");
        QCOMPARE(d.size(), 23);
        QCOMPARE(d[0].toString(), QStringLiteral("model B"));
        QVERIFY(d[5].toArray().isEmpty());
        QCOMPARE(d[6].toString(), QStringLiteral("None"));
        QCOMPARE(d[7].toInt(), 0);
        QCOMPARE(d[8].toString(), QStringLiteral("auto"));
        const QJsonObject file = d[10].toObject();
        QCOMPARE(file["path"].toString(), QStringLiteral("/tmp/gradio/x/prompt.mid"));
        QCOMPARE(file["meta"].toObject()["_type"].toString(), QStringLiteral("gradio.FileData"));
        QCOMPARE(d[11].toInt(), 512);
        QCOMPARE(d[16].toInt(), 42);
        QCOMPARE(d[17].toBool(), false);
    }

    void progressPercent_fullAndDiffForm() {
        const QString js = R"([{"name":"progress","data":[57,128]},{"name":"visualizer_append","data":[0,[]]}])";
        QCOMPARE(MidiComposerBackend::progressPercent(QJsonArray{QJsonValue(), QJsonValue(), 42, js}), 44);
        // sse_v3 diff form: slot 3 is a LIST of ops [["replace", [], "<js>"]]
        // (a one-element QJsonArray{QJsonArray{...}} would copy, not nest)
        QJsonArray ops;
        ops.append(QJsonArray{"replace", QJsonArray(), js});
        const QJsonArray diff{QJsonArray(), QJsonArray(), QJsonArray(), ops};
        QCOMPARE(MidiComposerBackend::progressPercent(diff), 44);
        QCOMPARE(MidiComposerBackend::progressPercent(QJsonArray{1, 2, 3, "[]"}), -1);
        QCOMPARE(MidiComposerBackend::progressPercent(QJsonArray{1}), -1);
    }
};

QTEST_GUILESS_MAIN(TestGradioClient)
#include "test_gradio_client.moc"
