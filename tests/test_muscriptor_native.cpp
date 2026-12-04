/*
 * test_muscriptor_native
 *
 * Audio transcription: the native MuScriptor
 * generator on a REAL model against the Python reference of the same model.
 * (Without a model: what it refuses, and how it cuts a recording into chunks.)
 * Every test on a model SKIPs unless both are set:
 *   MUSCRIPTOR_MODEL_DIR  a folder with frontend.onnx, decoder.onnx,
 *                         muscriptor.json (a float32 export of the small model)
 *   MUSCRIPTOR_REF_AUDIO  ref_small.f32 - the 16 kHz excerpt of
 *                         muscriptor_dump_ref.py as raw float32; its notes are
 *                         the stream "ref_small" in tests/golden/muscriptor
 * Optional: MUSCRIPTOR_GPU=1 runs the comparison on the graphics card as well,
 * MUSCRIPTOR_DUMP_DIR gets the transcription as a MIDI file.
 * The beat tracker on a real model: MUSCRIPTOR_BEAT_DIR (a folder with the
 * beat-this export) + MUSCRIPTOR_BEAT_AUDIO (ref_small_long.f32 - its beats from
 * the Python original are the golden peaks "excerpt").
 *
 *   set MUSCRIPTOR_MODEL_DIR=... & set MUSCRIPTOR_REF_AUDIO=... & ctest --test-dir build -R MuScriptorNative -V
 */

#include <QtTest/QtTest>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QObject>
#include <QTemporaryDir>

#include <cmath>
#include <cstring>
#include <vector>

#include "../src/generator/AudioResample.h"
#include "../src/generator/BeatGrid.h"
#include "../src/generator/BeatTracker.h"
#include "../src/generator/MuScriptorGenerator.h"
#include "../src/generator/MuScriptorTokens.h"
#include "../src/generator/TranscribeMidi.h"

using namespace MuScriptorTokens;

class TestMuScriptorNative : public QObject {
    Q_OBJECT

private:
    QString _modelDir;
    std::vector<float> _audio;
    QList<Note> _want;

    bool ready() const { return !_modelDir.isEmpty() && !_audio.empty() && !_want.isEmpty(); }

    void compare(const QList<Note> &notes) {
        QCOMPARE(int(notes.size()), int(_want.size()));
        for (int i = 0; i < notes.size(); ++i) {
            QCOMPARE(notes[i].drum, _want[i].drum);
            QCOMPARE(notes[i].program, _want[i].program);
            QCOMPARE(notes[i].pitch, _want[i].pitch);
            QCOMPARE(notes[i].onset, _want[i].onset);
            QCOMPARE(notes[i].offset, _want[i].offset);
        }
    }

    void run(bool gpu) {
        MuScriptorGenerator generator;
        UiText error;
        QVERIFY2(generator.load(_modelDir, &error, gpu), qPrintable(error.english()));
        if (gpu && !generator.usesGpu()) QSKIP(qPrintable(QStringLiteral("no graphics card: ") + generator.deviceNote().english()));
        QElapsedTimer timer;
        timer.start();
        int calls = 0;
        const MuScriptorGenerator::Result result = generator.transcribe(
            _audio, {}, [&calls](const MuScriptorGenerator::Progress &) { ++calls; return true; }, &error);
        QVERIFY2(error.isEmpty(), qPrintable(error.english()));
        qInfo("%s: %d chunks, %d tokens, %d notes in %.1f s (%.1f ms per token) for %.1f s of audio",
              gpu ? "graphics card" : "processor", result.chunks, result.tokens, int(result.notes.size()),
              timer.elapsed() / 1000.0, double(timer.elapsed()) / qMax(1, result.tokens),
              double(_audio.size()) / MuScriptorGenerator::kSampleRate);
        QVERIFY(calls >= result.chunks);
        QCOMPARE(result.unfinishedChunks, 0);
        compare(result.notes);

        const QString dump = qEnvironmentVariable("MUSCRIPTOR_DUMP_DIR");
        if (!dump.isEmpty()) {
            TranscribeMidi::Options options;
            options.title = QStringLiteral("MuScriptor native (%1)").arg(gpu ? "gpu" : "cpu");
            QFile f(QDir(dump).filePath(gpu ? QStringLiteral("native_gpu.mid") : QStringLiteral("native_cpu.mid")));
            if (f.open(QIODevice::WriteOnly)) f.write(TranscribeMidi::write(result.notes, options));
        }
    }

private slots:
    // ---- always: the chunks of a reading with silence in front -------------------
    void chunksOfAReadingWithSilenceInFront() {
        // A reading whose chunks are cut elsewhere has silence in front. The transcriber
        // is told how much instead of being given a longer copy of the recording: its
        // chunks must be the very chunks of such a copy.
        std::vector<float> recording(23);
        for (size_t i = 0; i < recording.size(); ++i) recording[i] = float(i + 1);
        const int size = 8;   // samples in a chunk
        for (size_t lead : {size_t(0), size_t(3), size_t(8), size_t(13), size_t(40)}) {
            std::vector<float> copy(lead, 0.0f);
            copy.insert(copy.end(), recording.begin(), recording.end());
            const int chunks = MuScriptorGenerator::chunkCount(qint64(copy.size()), size);
            QCOMPARE(chunks, int((lead + recording.size() + size - 1) / size));
            for (int index = 0; index <= chunks; ++index) {   // one past the end too: silence
                std::vector<float> want(size, 0.0f);
                for (int k = 0; k < size; ++k) {
                    const size_t at = size_t(index) * size + size_t(k);
                    if (at < copy.size()) want[size_t(k)] = copy[at];
                }
                std::vector<float> chunk(size, 7.0f);   // whatever the chunk before left in it
                MuScriptorGenerator::fillChunk(recording, lead, index, &chunk);
                QVERIFY2(chunk == want, qPrintable(QStringLiteral("lead %1, chunk %2").arg(lead).arg(index)));
            }
        }
        // nothing to read: silence
        std::vector<float> chunk(size, 7.0f);
        MuScriptorGenerator::fillChunk({}, 5, 0, &chunk);
        QVERIFY(chunk == std::vector<float>(size, 0.0f));
        // a sample that is not a finite number (a damaged float file) is silence too: one
        // would turn the chunk's whole prefix into not-a-number
        const std::vector<float> damaged{0.5f, std::nanf(""), INFINITY, -INFINITY, -0.25f};
        std::vector<float> read(size, 7.0f);
        MuScriptorGenerator::fillChunk(damaged, 0, 0, &read);
        QVERIFY(read == (std::vector<float>{0.5f, 0.0f, 0.0f, 0.0f, -0.25f, 0.0f, 0.0f, 0.0f}));
    }

    // ---- always: what load() and transcribe() refuse ---------------------------
    void refusals() {
        if (!MuScriptorGenerator::available()) QSKIP("built without ONNX Runtime");
        MuScriptorGenerator generator;
        UiText error;
        QVERIFY(!generator.load(QStringLiteral(MUSCRIPTOR_GOLDEN_DIR), &error));  // no export in it
        QVERIFY(error.english().contains(QStringLiteral("frontend.onnx")));
        // the three files, but the description is not a MuScriptor export's
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        for (const char *name : {"frontend.onnx", "decoder.onnx", "muscriptor.json"}) {
            QFile f(dir.filePath(QLatin1String(name)));
            QVERIFY(f.open(QIODevice::WriteOnly));
            f.write("{}");
        }
        QVERIFY(MuScriptorGenerator::isModelFolder(dir.path()));
        error = UiText();
        QVERIFY(!generator.load(dir.path(), &error));
        QVERIFY(error.english().contains(QStringLiteral("muscriptor.json")));
        QVERIFY(generator.loadedFolder().isEmpty());
        // the right description with graphs that are none: the runtime's error, no crash
        {
            QFile f(dir.filePath(QStringLiteral("muscriptor.json")));
            QVERIFY(f.open(QIODevice::WriteOnly));
            f.write(QByteArray("{'family': 'muscriptor', 'vocab': 1393, 'dim': 768}").replace('\'', '"'));
        }
        error = UiText();
        QVERIFY(!generator.load(dir.path(), &error));
        QVERIFY(error.english().startsWith(QStringLiteral("The model could not be loaded")));
        // nothing loaded: transcribe says so
        error = UiText();
        QVERIFY(generator.transcribe({0.0f, 0.0f}, {}, {}, &error).notes.isEmpty());
        QCOMPARE(error.english(), QStringLiteral("No model loaded."));
    }

    void initTestCase() {
        _modelDir = qEnvironmentVariable("MUSCRIPTOR_MODEL_DIR");
        const QString audio = qEnvironmentVariable("MUSCRIPTOR_REF_AUDIO");
        if (_modelDir.isEmpty() || audio.isEmpty()) return;
        QVERIFY2(MuScriptorGenerator::isModelFolder(_modelDir), "MUSCRIPTOR_MODEL_DIR holds no export");
        QFile f(audio);
        QVERIFY2(f.open(QIODevice::ReadOnly), "MUSCRIPTOR_REF_AUDIO cannot be read");
        const QByteArray raw = f.readAll();
        _audio.resize(size_t(raw.size()) / sizeof(float));
        std::memcpy(_audio.data(), raw.constData(), _audio.size() * sizeof(float));

        QFile golden(QStringLiteral(MUSCRIPTOR_GOLDEN_DIR) + QStringLiteral("/tokens.json"));
        QVERIFY(golden.open(QIODevice::ReadOnly));
        const QString name = QFileInfo(audio).completeBaseName();
        for (const QJsonValue &s : QJsonDocument::fromJson(golden.readAll()).object().value(QStringLiteral("streams")).toArray()) {
            if (s.toObject().value(QStringLiteral("name")).toString() != name) continue;
            // The reference's tokens, read the editor's way: the notes still sounding where
            // the audio ends end there (the original ends them 10 ms after they began, as
            // the stream's own notes have it). The tokens are the model's part.
            OpenNoteTracker tracker;
            NoteAssembler assembler;
            for (const QJsonValue &c : s.toObject().value(QStringLiteral("chunks")).toArray()) {
                const QJsonObject chunk = c.toObject();
                const QJsonValue next = chunk.value(QStringLiteral("next"));
                QList<Action> actions;
                tracker.beginChunk(chunk.value(QStringLiteral("seek")).toDouble(), next.isNull() ? -1.0 : next.toDouble(),
                                   &actions);
                for (const QJsonValue &t : chunk.value(QStringLiteral("tokens")).toArray()) tracker.feed(t.toInt(), &actions);
                assembler.take(actions);
            }
            QList<Action> tail;
            tracker.finish(&tail, double(_audio.size()) / double(MuScriptorGenerator::kSampleRate));
            assembler.take(tail);
            _want = assembler.notes();
            QCOMPARE(int(_want.size()), int(s.toObject().value(QStringLiteral("notes")).toArray().size()));
        }
        QVERIFY2(!_want.isEmpty(), "no golden stream named like the reference audio");
    }

    void processor_notesOfThePythonReference() {
        if (!ready()) QSKIP("set MUSCRIPTOR_MODEL_DIR and MUSCRIPTOR_REF_AUDIO");
        run(false);
    }

    void graphicsCard_notesOfThePythonReference() {
        if (!ready()) QSKIP("set MUSCRIPTOR_MODEL_DIR and MUSCRIPTOR_REF_AUDIO");
        if (qEnvironmentVariable("MUSCRIPTOR_GPU") != QLatin1String("1")) QSKIP("set MUSCRIPTOR_GPU=1");
        run(true);
    }

    void instrumentListIsAHardLimit() {
        if (!ready()) QSKIP("set MUSCRIPTOR_MODEL_DIR and MUSCRIPTOR_REF_AUDIO");
        MuScriptorGenerator generator;
        UiText error;
        QVERIFY2(generator.load(_modelDir, &error), qPrintable(error.english()));
        const std::vector<float> start(_audio.begin(), _audio.begin() + std::min<size_t>(_audio.size(), 160000));
        const MuScriptorGenerator::Result result =
            generator.transcribe(start, {QStringLiteral("acoustic_piano"), QStringLiteral("kazoo")}, {}, &error);
        QVERIFY2(error.isEmpty(), qPrintable(error.english()));
        QVERIFY(!result.notes.isEmpty());
        for (const Note &n : result.notes) {
            QVERIFY(!n.drum);
            QCOMPARE(n.program, 0);
        }
        // a list that names nothing the model knows is an error, not "anything goes"
        error = UiText();
        QVERIFY(generator.transcribe(start, {QStringLiteral("kazoo")}, {}, &error).notes.isEmpty());
        QVERIFY(error.english().contains(QStringLiteral("instruments")));
    }

    void beatTracker_beatsOfThePythonOriginal() {
        const QString dir = qEnvironmentVariable("MUSCRIPTOR_BEAT_DIR");
        const QString audioPath = qEnvironmentVariable("MUSCRIPTOR_BEAT_AUDIO");
        if (dir.isEmpty() || audioPath.isEmpty()) QSKIP("set MUSCRIPTOR_BEAT_DIR and MUSCRIPTOR_BEAT_AUDIO");
        QFile f(audioPath);
        QVERIFY(f.open(QIODevice::ReadOnly));
        const QByteArray raw = f.readAll();
        std::vector<float> wav16(size_t(raw.size()) / sizeof(float));
        std::memcpy(wav16.data(), raw.constData(), wav16.size() * sizeof(float));
        QFile golden(QStringLiteral(MUSCRIPTOR_GOLDEN_DIR) + QStringLiteral("/beats.json"));
        QVERIFY(golden.open(QIODevice::ReadOnly));
        const QJsonObject want =
            QJsonDocument::fromJson(golden.readAll()).object().value(QStringLiteral("peaks")).toArray().at(0).toObject();
        std::vector<double> wantBeats, wantDown;
        for (const QJsonValue &v : want.value(QStringLiteral("beats")).toArray()) wantBeats.push_back(v.toDouble());
        for (const QJsonValue &v : want.value(QStringLiteral("downbeats")).toArray()) wantDown.push_back(v.toDouble());

        for (bool gpu : {false, true}) {
            if (gpu && qEnvironmentVariable("MUSCRIPTOR_GPU") != QLatin1String("1")) continue;
            BeatTracker tracker;
            UiText error;
            QVERIFY2(tracker.load(dir, &error, gpu), qPrintable(error.english()));
            QElapsedTimer timer;
            timer.start();
            // the editor's own resampler here, the original's (soxr) there: the same beats
            // but for a frame (20 ms) now and then
            const std::vector<float> wav22 = AudioResample::resample(wav16, 16000, BeatTracker::kSampleRate);
            std::vector<double> beats, downbeats;
            int calls = 0;
            QVERIFY2(tracker.track(wav22, &beats, &downbeats, [&calls](double) { ++calls; return true; }, &error),
                     qPrintable(error.english()));
            QVERIFY(calls >= 2);
            const auto shared = [](const std::vector<double> &a, const std::vector<double> &b) {
                int n = 0;
                for (double x : a)
                    for (double y : b)
                        if (std::fabs(x - y) <= 0.0201) { ++n; break; }
                return n;
            };
            const int sameBeats = shared(wantBeats, beats), sameDown = shared(wantDown, downbeats);
            qInfo("%s: %d beats (%d of the original's %d within a frame), %d downbeats (%d of %d) in %.1f s for %.0f s",
                  gpu && tracker.usesGpu() ? "graphics card" : "processor", int(beats.size()), sameBeats,
                  int(wantBeats.size()), int(downbeats.size()), sameDown, int(wantDown.size()), timer.elapsed() / 1000.0,
                  double(wav16.size()) / 16000.0);
            QVERIFY(std::abs(int(beats.size()) - int(wantBeats.size())) <= 2);
            QVERIFY(sameBeats >= int(wantBeats.size()) - 2);
            QVERIFY(sameDown >= int(wantDown.size()) - 2);
            // and the grid they make: the original's tempo
            BeatGrid::Grid grid;
            QVERIFY2(BeatGrid::detect(beats, downbeats, &grid, &error), qPrintable(error.english()));
            QVERIFY(std::fabs(grid.bpm - 168.0) < 1.0);
        }
        // a cancel after the front end
        BeatTracker tracker;
        UiText error;
        QVERIFY(tracker.load(dir, &error));
        std::vector<double> beats, downbeats;
        QVERIFY(!tracker.track(AudioResample::resample(wav16, 16000, BeatTracker::kSampleRate), &beats, &downbeats,
                               [](double) { return false; }, &error));
        QCOMPARE(error.english(), QStringLiteral("Cancelled."));
        // too short to tell a tempo
        QVERIFY(!tracker.track(std::vector<float>(1000, 0.0f), &beats, &downbeats, {}, &error));
    }

    void cancelStopsAtOnce() {
        if (!ready()) QSKIP("set MUSCRIPTOR_MODEL_DIR and MUSCRIPTOR_REF_AUDIO");
        MuScriptorGenerator generator;
        UiText error;
        QVERIFY2(generator.load(_modelDir, &error), qPrintable(error.english()));
        int calls = 0;
        const MuScriptorGenerator::Result result = generator.transcribe(
            _audio, {}, [&calls](const MuScriptorGenerator::Progress &) { ++calls; return false; }, &error);
        QCOMPARE(calls, 1);  // asked before the first chunk's first run already
        QVERIFY(result.notes.isEmpty());
        QCOMPARE(error.english(), QStringLiteral("Cancelled."));
        // a cancel in the middle: at the third question (inside or after the first chunk)
        calls = 0;
        error = UiText();
        QVERIFY(generator.transcribe(_audio, {}, [&calls](const MuScriptorGenerator::Progress &) { return ++calls < 3; },
                                     &error).notes.isEmpty());
        QCOMPARE(calls, 3);
        QCOMPARE(error.english(), QStringLiteral("Cancelled."));
        // and the generator is usable afterwards
        error = UiText();
        const std::vector<float> start(_audio.begin(), _audio.begin() + std::min<size_t>(_audio.size(), 80000));
        QVERIFY(generator.transcribe(start, {}, {}, &error).chunks == 1);
        QVERIFY2(error.isEmpty(), qPrintable(error.english()));
    }
};

QTEST_APPLESS_MAIN(TestMuScriptorNative)
#include "test_muscriptor_native.moc"
