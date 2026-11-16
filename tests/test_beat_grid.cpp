/*
 * test_beat_grid
 *
 * Experimental audio transcription (playground): tempo and bars - the C++ port
 * of MuScriptor's utils/beats.py and utils/midi.py and of beat-this' chunking
 * and peak picking against a golden file made with the Python originals
 * (tests/golden/muscriptor/beats.json, written by
 * MidiGenerators/native/tools/make_beat_golden.py).
 *
 *  1. The tracker's chunk layout for several piece lengths.
 *  2. Beats and downbeats picked from frame logits (a real excerpt, plateaus,
 *     noise).
 *  3. The grid of tracked beats: a real excerpt and a whole song, and planted
 *     faults - a missing and an extra beat, an accelerando, a waltz, bars that
 *     disagree, no downbeats, too few beats.
 *  4. The transcription's lag against the beats and the subdivision it sits on.
 *  5. What is written: the resolved grid, the tempo changes, the bar offset and
 *     every note's ticks - default, a forced tempo map, one tempo, a given
 *     tempo, doubled and halved beats, quantised, a given meter and downbeat,
 *     no grid at all.
 *  6. The file itself: tempo changes, time signature and marker in the
 *     conductor track.
 *  7. The tracker's pure helpers: reflect padding, putting chunks together.
 */

#include <QtTest/QtTest>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QObject>

#include <algorithm>
#include <cmath>
#include <tuple>
#include <vector>

#include "../src/generator/BeatGrid.h"
#include "../src/generator/BeatTracker.h"
#include "../src/generator/MuScriptorTokens.h"
#include "../src/generator/TranscribeMidi.h"

using MuScriptorTokens::Note;

class TestBeatGrid : public QObject {
    Q_OBJECT

private:
    QJsonObject _golden;

    static std::vector<double> doubles(const QJsonValue &v) {
        std::vector<double> out;
        for (const QJsonValue &x : v.toArray()) out.push_back(x.toDouble());
        return out;
    }

    static std::vector<float> floats(const QJsonValue &v) {
        std::vector<float> out;
        for (const QJsonValue &x : v.toArray()) out.push_back(float(x.toDouble()));
        return out;
    }

    static bool close(double a, double b, double tolerance = 1e-9) {
        return std::fabs(a - b) <= tolerance * std::max(1.0, std::max(std::fabs(a), std::fabs(b)));
    }

    static bool closeAll(const std::vector<double> &a, const std::vector<double> &b, double tolerance = 1e-9) {
        if (a.size() != b.size()) return false;
        for (size_t i = 0; i < a.size(); ++i)
            if (!close(a[i], b[i], tolerance)) return false;
        return true;
    }

    /** A grid as the golden file holds one (null = none). */
    static BeatGrid::Grid gridOf(const QJsonObject &o) {
        BeatGrid::Grid g;
        g.bpm = o.value(QStringLiteral("bpm")).toDouble();
        g.beatsPerBar = o.value(QStringLiteral("beats_per_bar")).toInt(0);
        g.firstDownbeat = o.value(QStringLiteral("first_downbeat")).toDouble();
        g.beats = doubles(o.value(QStringLiteral("beats")));
        g.hasOnsetDelay = !o.value(QStringLiteral("onset_delay")).isNull();
        g.onsetDelay = o.value(QStringLiteral("onset_delay")).toDouble();
        g.subdivision = o.value(QStringLiteral("beat_subdivision")).toInt(0);
        g.steady = o.value(QStringLiteral("steady")).toBool();
        return g;
    }

    static void compareGrid(const BeatGrid::Grid &have, const QJsonObject &want) {
        QVERIFY2(close(have.bpm, want.value(QStringLiteral("bpm")).toDouble()),
                 qPrintable(QStringLiteral("bpm %1").arg(have.bpm, 0, 'g', 12)));
        QCOMPARE(have.beatsPerBar, want.value(QStringLiteral("beats_per_bar")).toInt(0));
        QVERIFY(close(have.firstDownbeat, want.value(QStringLiteral("first_downbeat")).toDouble()));
        QCOMPARE(have.steady, want.value(QStringLiteral("steady")).toBool());
        QCOMPARE(have.subdivision, want.value(QStringLiteral("beat_subdivision")).toInt(0));
        QVERIFY(closeAll(have.beats, doubles(want.value(QStringLiteral("beats")))));
        if (!want.value(QStringLiteral("onset_delay")).isNull())
            QVERIFY(close(have.onsetDelay, want.value(QStringLiteral("onset_delay")).toDouble()));
    }

private slots:
    void initTestCase() {
        QFile f(QStringLiteral(MUSCRIPTOR_GOLDEN_DIR) + QStringLiteral("/beats.json"));
        QVERIFY2(f.open(QIODevice::ReadOnly), "tests/golden/muscriptor/beats.json is missing");
        _golden = QJsonDocument::fromJson(f.readAll()).object();
        QVERIFY(!_golden.isEmpty());
    }

    void chunkLayout() {
        const QJsonArray cases = _golden.value(QStringLiteral("split")).toArray();
        QVERIFY(cases.size() >= 8);
        for (const QJsonValue &c : cases) {
            const int frames = c.toObject().value(QStringLiteral("frames")).toInt();
            const QJsonArray starts = c.toObject().value(QStringLiteral("starts")).toArray();
            const QJsonArray lengths = c.toObject().value(QStringLiteral("lengths")).toArray();
            const std::vector<BeatGrid::Chunk> chunks = BeatGrid::splitPiece(frames);
            QCOMPARE(int(chunks.size()), int(starts.size()));
            for (size_t i = 0; i < chunks.size(); ++i) {
                QCOMPARE(chunks[i].start, starts.at(int(i)).toInt());
                QCOMPARE(chunks[i].to - chunks[i].from + chunks[i].left + chunks[i].right, lengths.at(int(i)).toInt());
                QVERIFY(chunks[i].from >= 0 && chunks[i].to <= frames);
            }
        }
        QVERIFY(BeatGrid::splitPiece(0).empty());
    }

    void peaks_data() {
        QTest::addColumn<QJsonObject>("item");
        for (const QJsonValue &c : _golden.value(QStringLiteral("peaks")).toArray())
            QTest::newRow(qPrintable(c.toObject().value(QStringLiteral("name")).toString())) << c.toObject();
    }

    void peaks() {
        QFETCH(QJsonObject, item);
        std::vector<double> beats, downbeats;
        BeatGrid::pickPeaks(floats(item.value(QStringLiteral("beat"))), floats(item.value(QStringLiteral("downbeat"))), 50,
                            &beats, &downbeats);
        QVERIFY(closeAll(beats, doubles(item.value(QStringLiteral("beats"))), 1e-12));
        QVERIFY(closeAll(downbeats, doubles(item.value(QStringLiteral("downbeats"))), 1e-12));
    }

    void grids_data() {
        QTest::addColumn<QJsonObject>("item");
        for (const QJsonValue &c : _golden.value(QStringLiteral("grids")).toArray())
            QTest::newRow(qPrintable(c.toObject().value(QStringLiteral("name")).toString())) << c.toObject();
    }

    void grids() {
        QFETCH(QJsonObject, item);
        const std::vector<double> beats = doubles(item.value(QStringLiteral("beats")));
        const std::vector<double> downbeats = doubles(item.value(QStringLiteral("downbeats")));
        QVERIFY(closeAll(BeatGrid::regularizedBeats(beats), doubles(item.value(QStringLiteral("regularized"))), 1e-12));
        BeatGrid::Grid grid;
        QString error;
        const bool ok = BeatGrid::detect(beats, downbeats, &grid, &error);
        QCOMPARE(ok, !item.value(QStringLiteral("error")).toBool());
        if (!ok) {
            QVERIFY(!error.isEmpty());
            return;
        }
        double bpm, residual;
        BeatGrid::fitTempo(grid.beats, &bpm, &residual);
        QVERIFY(close(residual, item.value(QStringLiteral("residual")).toDouble(), 1e-7));
        compareGrid(grid, item.value(QStringLiteral("grid")).toObject());
        QVERIFY(!grid.hasOnsetDelay);
    }

    void onsetDelays_data() {
        QTest::addColumn<QJsonObject>("item");
        for (const QJsonValue &c : _golden.value(QStringLiteral("delays")).toArray())
            QTest::newRow(qPrintable(c.toObject().value(QStringLiteral("name")).toString())) << c.toObject();
    }

    void onsetDelays() {
        QFETCH(QJsonObject, item);
        const BeatGrid::Grid grid = gridOf(item.value(QStringLiteral("grid")).toObject());
        const BeatGrid::Grid measured = BeatGrid::withOnsetDelay(grid, doubles(item.value(QStringLiteral("onsets"))));
        QVERIFY(measured.hasOnsetDelay);
        QVERIFY2(close(measured.onsetDelay, item.value(QStringLiteral("onset_delay")).toDouble(), 1e-9),
                 qPrintable(QStringLiteral("delay %1").arg(measured.onsetDelay, 0, 'g', 12)));
        QCOMPARE(measured.subdivision, item.value(QStringLiteral("beat_subdivision")).toInt(0));
    }

    void written_data() {
        QTest::addColumn<QJsonObject>("item");
        for (const QJsonValue &c : _golden.value(QStringLiteral("midi")).toArray())
            QTest::newRow(qPrintable(c.toObject().value(QStringLiteral("name")).toString())) << c.toObject();
    }

    void written() {
        QFETCH(QJsonObject, item);
        QList<Note> notes;
        for (const QJsonValue &n : item.value(QStringLiteral("notes")).toArray()) {
            const QJsonArray w = n.toArray();
            notes.append({w.at(0).toInt() != 0, w.at(1).toInt(), w.at(2).toInt(), w.at(3).toDouble(), w.at(4).toDouble()});
        }
        const bool hasGrid = !item.value(QStringLiteral("grid")).isNull();
        const BeatGrid::Grid detected = gridOf(item.value(QStringLiteral("grid")).toObject());
        const QJsonObject o = item.value(QStringLiteral("options")).toObject();
        BeatGrid::Options options;
        options.bpm = o.value(QStringLiteral("bpm")).toDouble(0.0);
        options.beatsPerBar = o.value(QStringLiteral("beats_per_bar")).toInt(0);
        options.hasFirstDownbeat = o.contains(QStringLiteral("first_downbeat"));
        options.firstDownbeat = o.value(QStringLiteral("first_downbeat")).toDouble();
        if (o.contains(QStringLiteral("tempo_map"))) options.tempoMap = o.value(QStringLiteral("tempo_map")).toBool() ? 1 : 0;
        options.beatScale = o.value(QStringLiteral("beat_scale")).toDouble(1.0);
        options.quantize = o.value(QStringLiteral("quantize")).toBool();
        options.subdivision = o.value(QStringLiteral("subdivision")).toInt(0);
        options.strength = o.value(QStringLiteral("strength")).toDouble(1.0);

        const TranscribeMidi::Timed timed = TranscribeMidi::layoutTimed(notes, hasGrid ? &detected : nullptr, options);
        compareGrid(timed.grid, item.value(QStringLiteral("resolved")).toObject());

        const QJsonArray wantTempo = item.value(QStringLiteral("tempo_changes")).toArray();
        QCOMPARE(int(timed.tempoChanges.size()), int(wantTempo.size()));
        for (size_t i = 0; i < timed.tempoChanges.size(); ++i) {
            QCOMPARE(timed.tempoChanges[i].first, wantTempo.at(int(i)).toArray().at(0).toInt());
            QCOMPARE(timed.tempoChanges[i].second, wantTempo.at(int(i)).toArray().at(1).toInt());
        }
        QCOMPARE(timed.beatsPerBar, item.value(QStringLiteral("beats_per_bar")).toInt(0));
        if (item.value(QStringLiteral("bar_offset")).isNull()) QCOMPARE(timed.barOffset, 0.0);
        else QVERIFY(std::fabs(timed.barOffset - item.value(QStringLiteral("bar_offset")).toDouble()) < 6e-5);

        using Row = std::tuple<int, int, int, int, int>;
        std::vector<Row> have, want;
        for (const TranscribeMidi::TimedNote &n : timed.notes)
            have.emplace_back(int(n.drum), n.drum ? MuScriptorTokens::kDrumProgram : n.program, n.pitch, n.on, n.off);
        for (const QJsonValue &n : item.value(QStringLiteral("written")).toArray()) {
            const QJsonArray w = n.toArray();
            want.emplace_back(w.at(0).toInt(), w.at(1).toInt(), w.at(2).toInt(), w.at(3).toInt(), w.at(4).toInt());
        }
        std::sort(have.begin(), have.end());
        QCOMPARE(int(have.size()), int(want.size()));
        int different = 0;
        for (size_t i = 0; i < have.size(); ++i) different += have[i] != want[i];
        QCOMPARE(different, 0);
        for (const TranscribeMidi::TimedNote &n : timed.notes) QVERIFY(n.on >= 0);
    }

    void fileWithTempoMap() {
        // the conductor track of a timed file: name, time signature, the marker of the
        // delay, then the tempo changes at their ticks
        TranscribeMidi::Timed timed;
        timed.tempoChanges = {{0, 500000}, {1920, 480000}, {3840, 510000}};
        timed.beatsPerBar = 3;
        timed.barOffset = 0.94712;
        timed.grid.onsetDelay = 0.00861;   // the notes were moved back by their lag
        timed.notes = {{false, 24, 40, 480, 960}, {true, MuScriptorTokens::kDrumProgram, 36, 480, 495}};
        TranscribeMidi::Options options;
        options.title = QStringLiteral("Song");
        const QByteArray smf = TranscribeMidi::writeTimed(timed, options);
        QVERIFY(smf.startsWith("MThd"));
        QCOMPARE(int(quint8(smf[11])), 3);   // conductor + two tracks
        const int at = int(smf.indexOf("MTrk")) + 8;
        const QByteArray conductor = smf.mid(at, int(smf.indexOf("MTrk", at)) - at);
        QVERIFY(conductor.contains(QByteArray::fromHex("ff580403021808")));              // 3/4
        QVERIFY(conductor.contains("muscriptor:bar_offset=0.9471"));
        QVERIFY(conductor.contains("muscriptor:onset_delay=0.0086"));   // what a comparison with the recording needs
        QVERIFY(conductor.contains(QByteArray::fromHex("00ff510307a120")));              // 500000 at tick 0
        QVERIFY(conductor.contains(QByteArray::fromHex("8f00ff5103075300")));            // +1920: 480000
        QVERIFY(conductor.contains(QByteArray::fromHex("8f00ff510307c830")));            // +1920: 510000
        // without a delay there is no marker, without a meter no time signature
        timed.barOffset = 0.0;
        timed.grid.onsetDelay = 0.0;
        timed.beatsPerBar = 0;
        const QByteArray plain = TranscribeMidi::writeTimed(timed, options);
        QVERIFY(!plain.contains("onset_delay"));
        QVERIFY(!plain.contains("bar_offset"));
        QVERIFY(!plain.contains(QByteArray::fromHex("ff5804")));
    }

    void trackerHelpers() {
        // torch.stft's reflect padding: the edge sample is the mirror, not repeated
        const std::vector<float> padded = BeatTracker::reflectPadded({1.0f, 2.0f, 3.0f, 4.0f, 5.0f}, 2);
        QCOMPARE(padded == (std::vector<float>{3.0f, 2.0f, 1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 4.0f, 3.0f}), true);
        QCOMPARE(BeatTracker::reflectPadded({1.0f, 2.0f}, 2).size(), size_t(2));   // too short to mirror

        // two chunks of 20 frames with a border of 2 over a piece of 30 frames: the inner
        // parts at their places, the earlier chunk winning where they overlap
        const std::vector<BeatGrid::Chunk> plan = BeatGrid::splitPiece(30, 20, 2);
        QCOMPARE(int(plan.size()), 2);
        QCOMPARE(plan[0].start, -2);
        QCOMPARE(plan[1].start, 12);   // moved back to end with the piece
        std::vector<std::vector<float>> chunks(2);
        for (int k = 0; k < 20; ++k) {
            chunks[0].push_back(float(100 + k));   // frame = k - 2
            chunks[1].push_back(float(200 + k));   // frame = k + 12
        }
        const std::vector<float> piece = BeatTracker::aggregate(chunks, 30, 20, 2);
        QCOMPARE(int(piece.size()), 30);
        QCOMPARE(piece[0], 102.0f);    // chunk 0, k = 2
        QCOMPARE(piece[15], 117.0f);   // chunk 0's last inner frame
        QCOMPARE(piece[14], 116.0f);   // both cover it: the earlier chunk's value
        QCOMPARE(piece[16], 204.0f);   // only chunk 1 from here
        QCOMPARE(piece[29], 217.0f);
        // a piece shorter than a chunk: one chunk, padded on both sides
        const std::vector<float> small = BeatTracker::aggregate({std::vector<float>(14, 7.0f)}, 10, 20, 2);
        QCOMPARE(int(small.size()), 10);
        for (float v : small) QCOMPARE(v, 7.0f);
        QVERIFY(!BeatTracker::isModelFolder(QStringLiteral(MUSCRIPTOR_GOLDEN_DIR)));
    }

    void likelyMeterBelowTheStrictRule() {
        // 4 beats in 8 of 10 bars: the original's rule (nine in ten) names no meter, the
        // most common bar length and its share are still told
        std::vector<double> beats, downbeats;
        for (int i = 0; i < 60; ++i) beats.push_back(0.5 * i);
        for (int index : {0, 4, 8, 12, 15, 19, 23, 27, 32, 36, 40}) downbeats.push_back(0.5 * index);
        QCOMPARE(BeatGrid::inferBeatsPerBar(beats, downbeats), 0);
        const BeatGrid::Meter meter = BeatGrid::likelyMeter(beats, downbeats);
        QCOMPARE(meter.beatsPerBar, 4);
        QVERIFY(std::fabs(meter.agreement - 0.8) < 1e-12);
        QVERIFY(meter.agreement >= BeatGrid::kLikelyMeterAgreement);
        // too few downbeats: nothing to say
        QCOMPARE(BeatGrid::likelyMeter(beats, {0.0, 2.0}).beatsPerBar, 0);
        QCOMPARE(BeatGrid::likelyMeter(beats, {0.0, 2.0}).agreement, 0.0);
    }

    void barOffsetOfAGrid() {
        BeatGrid::Grid g;
        g.bpm = 120.0;
        g.beatsPerBar = 4;       // a bar = 2 s
        g.firstDownbeat = 0.5;
        QVERIFY(close(g.barOffset(), 1.5));
        QVERIFY(close(g.barOffset(1.6), 3.5));   // whole bars more until the headroom fits
        g.firstDownbeat = 4.0;
        QVERIFY(close(g.barOffset(), 0.0));
        g.beatsPerBar = 0;       // no meter: only the headroom, in beats
        QVERIFY(close(g.barOffset(), 0.0));
        QVERIFY(close(g.barOffset(0.6), 1.0));
    }
};

QTEST_APPLESS_MAIN(TestBeatGrid)
#include "test_beat_grid.moc"
