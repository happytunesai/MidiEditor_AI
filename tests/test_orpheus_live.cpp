/*
 * test_orpheus_live
 *
 * Experimental MidiCreator (playground): the OrpheusBackend's native path end
 * to end on a REAL model - the same requests the MidiCreator panel and the
 * Song Builder send, through tokens, the generator, the Space's MIDI form and
 * the conversion onto the prompt's grid. Every test SKIPs unless
 * ORPHEUS_MODEL_DIR names an Orpheus model folder; the settings go to a
 * throwaway scope (the model folder is registered there, never in the user's):
 *   set ORPHEUS_MODEL_DIR=<folder with orpheus.onnx> & ctest --test-dir build -R OrpheusLive -V
 * For listening: ORPHEUS_PROMPT_MID = another prompt file, ORPHEUS_DUMP_DIR = a
 * folder that gets the prompt and the first variants as .mid files, ORPHEUS_EVENTS =
 * the continuation's length (96).
 *
 *  1. continue: ten variants, each with new notes after the prompt's end;
 *  2. compose from a seed (tempo, meter, key, instruments);
 *  3. re-pitch: the chosen notes get pitches within their instrument, the
 *     files keep every note's timing; the same seed gives the same pitches.
 */

#include <QtTest/QtTest>
#include <QColor>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QObject>
#include <QSignalSpy>
#include <QTemporaryDir>

#include "../src/AppPaths.h"
#include "../src/generator/NativeModels.h"
#include "../src/generator/OrpheusBackend.h"
#include "../src/generator/OrpheusConvert.h"
#include "../src/generator/OrpheusGenerator.h"

#include "../src/gui/Appearance.h"
QColor Appearance::borderColor() { return QColor(); }
QColor *Appearance::channelColor(int) {
    static QColor c(128, 128, 128);
    return &c;
}
QColor *Appearance::trackColor(int) {
    static QColor c(128, 128, 128);
    return &c;
}

#include "../src/gui/EventWidget.h"
void EventWidget::setEvents(QList<MidiEvent *>) {}
void EventWidget::reload() {}
QList<MidiEvent *> EventWidget::events() { return {}; }

using Mode = MidiComposerBackend::Mode;

class TestOrpheusLive : public QObject {
    Q_OBJECT

private:
    QString _model;  ///< its name in the model lists
    QTemporaryDir _data;

    static QByteArray read(const QString &path) {
        QFile f(path);
        return f.open(QIODevice::ReadOnly) ? f.readAll() : QByteArray();
    }

    static QByteArray promptFile() {
        const QString own = qEnvironmentVariable("ORPHEUS_PROMPT_MID");
        if (!own.isEmpty()) return read(own);
        return read(QDir(QStringLiteral(MIDITOKENIZER_GOLDEN_DIR)).filePath(QStringLiteral("orpheus_check_v3_hybrid.mcp.mid")));
    }

    static void dump(const QString &name, const QByteArray &bytes) {
        const QString dir = qEnvironmentVariable("ORPHEUS_DUMP_DIR");
        if (dir.isEmpty()) return;
        QFile f(QDir(dir).filePath(name));
        if (f.open(QIODevice::WriteOnly)) f.write(bytes);
    }

    // runs one request; the variants and the seed (empty on failure, with the error)
    QList<QByteArray> run(OrpheusBackend &backend, const MidiComposerBackend::Request &request, qint64 *seed,
                          QString *error) {
        QSignalSpy done(&backend, &OrpheusBackend::finished);
        QSignalSpy failed(&backend, &OrpheusBackend::failed);
        QStringList statuses;
        QObject::connect(&backend, &OrpheusBackend::statusChanged, &backend,
                         [&statuses](const QString &text) { statuses << text; });
        QElapsedTimer t;
        t.start();
        backend.start(request);
        while (done.isEmpty() && failed.isEmpty() && t.elapsed() < 600000) done.wait(500);
        qInfo("%s: %lld ms (%s)", request.mode == Mode::Inpaint ? "re-pitch"
                                  : request.mode == Mode::Compose ? "compose" : "continue", t.elapsed(),
              qPrintable(statuses.value(statuses.size() - 1)));
        if (!failed.isEmpty()) {
            *error = failed.first().first().toString();
            return {};
        }
        if (done.isEmpty()) {
            *error = QStringLiteral("timeout");
            return {};
        }
        *seed = done.first().at(2).toLongLong();
        return done.first().first().value<QList<QByteArray>>();
    }

private slots:
    void initTestCase() {
        const QString dir = qEnvironmentVariable("ORPHEUS_MODEL_DIR");
        if (dir.isEmpty()) QSKIP("set ORPHEUS_MODEL_DIR to an Orpheus model folder to run");
        if (!OrpheusBackend::nativeAvailable()) QSKIP("built without ONNX Runtime");
        QVERIFY(_data.isValid());
        AppPaths::setSettingsScopeForTests(QStringLiteral("MidiEditorTests"), QStringLiteral("OrpheusLive"));
        AppPaths::settings()->clear();
        if (qEnvironmentVariable("ORPHEUS_DEVICE") == QLatin1String("cuda"))
            AppPaths::settings()->setValue(QStringLiteral("Generator/native_device"), QStringLiteral("cuda"));
        QCOMPARE(NativeModels::instance()->addCustomFolder(dir), QString());
        for (const NativeModels::Model &m : NativeModels::installed())
            if (m.family == NativeModels::Family::Orpheus) _model = m.name;
        QVERIFY(!_model.isEmpty());
        QVERIFY(OrpheusBackend::isOrpheusModel(_model));
        QVERIFY(NativeModels::isOrpheusName(_model));
        QVERIFY(!promptFile().isEmpty());
    }

    void cleanupTestCase() {
        if (!_model.isEmpty()) AppPaths::settings()->clear();
    }

    void continue_tenVariantsOnThePromptsGrid() {
        OrpheusBackend backend;
        MidiComposerBackend::Request r;
        r.mode = Mode::Continue;
        r.model = _model;
        r.promptSmf = promptFile();
        r.generateEvents = qEnvironmentVariableIsSet("ORPHEUS_EVENTS") ? qEnvironmentVariableIntValue("ORPHEUS_EVENTS") : 96;
        r.temperature = 0.9;
        r.topP = 0.96;
        r.seed = 11;
        qint64 seed = -1;
        QString error;
        const QList<QByteArray> variants = run(backend, r, &seed, &error);
        QVERIFY2(!variants.isEmpty(), qPrintable(error));
        QCOMPARE(seed, qint64(11));
        QVERIFY(variants.size() >= 8);  // a variant without new notes is dropped
        dump(QStringLiteral("prompt.mid"), r.promptSmf);
        for (int i = 0; i < 3; ++i) dump(QStringLiteral("continue_v%1.mid").arg(i + 1), variants[i]);
        const OrpheusConvert::Song prompt = OrpheusConvert::read(r.promptSmf);
        for (const QByteArray &v : variants) {
            const OrpheusConvert::Song song = OrpheusConvert::read(v);
            QVERIFY(song.ok);
            int after = 0;
            for (const OrpheusConvert::Note &n : song.notes)
                if (n.tick >= prompt.endTick * song.tpq / prompt.tpq - song.tpq) ++after;
            QVERIFY2(after > 10, qPrintable(QStringLiteral("only %1 new notes").arg(after)));
        }
    }

    void compose_fromASeed() {
        OrpheusBackend backend;
        MidiComposerBackend::Request r;
        r.mode = Mode::Compose;
        r.model = _model;
        r.instrumentPrograms = {0, 33};
        r.drumKit = QStringLiteral("Standard");
        r.bpm = 100;
        r.timeSignature = QStringLiteral("4/4");
        r.keySignature = QStringLiteral("Am");
        r.generateEvents = 64;
        r.temperature = 0.9;
        r.topP = 0.96;
        qint64 seed = -1;
        QString error;
        const QList<QByteArray> variants = run(backend, r, &seed, &error);
        QVERIFY2(!variants.isEmpty(), qPrintable(error));
        QVERIFY(seed >= 0);
        for (const QByteArray &v : variants) {
            const OrpheusConvert::Song song = OrpheusConvert::read(v);
            QVERIFY(song.ok);
            QVERIFY(!song.notes.isEmpty());
        }
    }

    void repitch_keepsTimingAndInstruments() {
        const QByteArray smf = promptFile();
        const OrpheusConvert::Song song = OrpheusConvert::read(smf);
        // the notes of the first pitched channel in the second half
        int channel = -1;
        for (const OrpheusConvert::Note &n : song.notes)
            if (n.channel != 9) {
                channel = n.channel;
                break;
            }
        QVERIFY(channel >= 0);
        QList<MidiComposerBackend::NoteRef> chosen;
        for (const OrpheusConvert::Note &n : song.notes)
            if (n.channel == channel && n.tick >= song.endTick / 2 && chosen.size() < 16)
                chosen.append({int(n.tick), n.channel, n.pitch});
        QVERIFY(chosen.size() >= 8);

        OrpheusBackend backend;
        MidiComposerBackend::Request r;
        r.mode = Mode::Inpaint;
        r.model = _model;
        r.promptSmf = smf;
        r.repitch = chosen;
        r.temperature = 1.0;
        r.topP = 0.96;
        r.seed = 5;
        qint64 seed = -1;
        QString error;
        const QList<QByteArray> variants = run(backend, r, &seed, &error);
        QVERIFY2(!variants.isEmpty(), qPrintable(error));
        QCOMPARE(variants.size(), 10);
        const QList<QList<int>> pitches = backend.lastPitches();
        QCOMPARE(pitches.size(), 10);
        for (int i = 0; i < 3; ++i) dump(QStringLiteral("repitch_v%1.mid").arg(i + 1), variants[i]);
        int changed = 0, reached = 0;
        for (int v = 0; v < 10; ++v) {
            QCOMPARE(pitches[v].size(), chosen.size());
            for (int i = 0; i < chosen.size(); ++i) {
                if (pitches[v][i] < 0) continue;  // TMIDIX dropped it (a duplicate) - unchanged
                ++reached;
                QVERIFY(pitches[v][i] >= 12 && pitches[v][i] <= 120);  // within the instrument's range
                if (pitches[v][i] != chosen[i].pitch) ++changed;
            }
            const OrpheusConvert::Song out = OrpheusConvert::read(variants[v]);
            QCOMPARE(out.notes.size(), song.notes.size());
            QCOMPARE(out.endTick, song.endTick);
        }
        qInfo("%d of %d pitches changed over ten variants (%d reached)", changed, int(10 * chosen.size()), reached);
        QVERIFY(reached >= 10 * (chosen.size() - 2));
        // (a plain repeated line may well keep its pitches: only the default prompt must change)
        if (qEnvironmentVariable("ORPHEUS_PROMPT_MID").isEmpty()) QVERIFY(changed > 0);

        // the same seed: the same pitches
        QList<QByteArray> again = run(backend, r, &seed, &error);
        QVERIFY2(!again.isEmpty(), qPrintable(error));
        QCOMPARE(backend.lastPitches(), pitches);
    }
};

QTEST_MAIN(TestOrpheusLive)
#include "test_orpheus_live.moc"
