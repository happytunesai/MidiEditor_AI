/*
 * test_beat_grid
 *
 * Audio transcription: tempo and bars - the C++ port
 * of MuScriptor's utils/beats.py and utils/midi.py and of beat-this' chunking
 * and peak picking against a golden file made with the Python originals
 * (tests/golden/muscriptor/beats.json, written by
 * tests/golden/tools/make_beat_golden.py).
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
 *  8. The editor's own, where it differs from the originals on purpose
 *     (tests/golden/muscriptor/beats_editor.json names the golden cases this
 *     changes and why): beat lines on the tracked beats without a meter, one
 *     tempo from the line through all the beats, bar lines that follow the
 *     downbeats through the piece (bars of another length, their time
 *     signatures in the file), bar lines moved by whole beats, the beat at half
 *     and at twice the tracked tempo.
 *  9. What a check against the recording reads and how it pairs notes: the
 *     marker of a snapped file, notes paired one to one (a roll the document
 *     holds every other hit of, a doubled note, an octave doubling), a snapped
 *     note's own tolerance, and a shift that repeating music makes unclear.
 */

#include <QtTest/QtTest>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QObject>

#include <algorithm>
#include <cmath>
#include <limits>
#include <tuple>
#include <vector>

#include "../src/generator/BeatGrid.h"
#include "../src/generator/BeatTracker.h"
#include "../src/generator/MuScriptorTokens.h"
#include "../src/generator/TranscribeMidi.h"
// TranscribeCompare is pure (QtCore and MuScriptorTokens, which this program links)
// but not one of its sources: compiled in here for section 9. Should it become one
// of the sources, this line goes.
#include "../src/generator/TranscribeCompare.cpp"

using MuScriptorTokens::Note;

class TestBeatGrid : public QObject {
    Q_OBJECT

private:
    QJsonObject _golden;
    QJsonObject _editor;   ///< beats_editor.json: where the editor differs from the originals on purpose

    using Meters = std::vector<std::pair<int, int>>;

    /** The case \a name of \a section in \a file (empty when there is none). */
    static QJsonObject caseOf(const QJsonObject &file, const char *section, const QString &name) {
        for (const QJsonValue &c : file.value(QLatin1String(section)).toArray())
            if (c.toObject().value(QStringLiteral("name")).toString() == name) return c.toObject();
        return QJsonObject();
    }

    /** The grid of the golden case \a name of "grids", with its downbeats. */
    BeatGrid::Grid detectedGrid(const QString &name) const {
        const QJsonObject item = caseOf(_golden, "grids", name);
        BeatGrid::Grid grid;
        QString error;
        BeatGrid::detect(doubles(item.value(QStringLiteral("beats"))), doubles(item.value(QStringLiteral("downbeats"))),
                         &grid, &error);
        return grid;
    }

    /** Is \a beat a bar line of \a meters ((beat, beats in a bar), the first at 0)? */
    static bool isBarLine(int beat, const Meters &meters) {
        for (size_t k = meters.size(); k-- > 0;)
            if (beat >= meters[k].first) return (beat - meters[k].first) % meters[k].second == 0;
        return false;
    }

    /** How many of \a downbeats (seconds) sit on a bar line of \a timeline. */
    static int onBarLines(const std::vector<double> &downbeats, const BeatGrid::Timeline &timeline) {
        int on = 0;
        for (double d : downbeats) {
            const double position = timeline.beatsAt(d);
            const double beat = std::nearbyint(position);
            if (std::fabs(position - beat) < 0.3 && isBarLine(int(beat), timeline.meters)) ++on;
        }
        return on;
    }

    /** The file's second of \a tick under \a tempo ((tick, microseconds per beat) changes). */
    static double secondsOfTick(int tick, const std::vector<std::pair<int, int>> &tempo, int ticksPerBeat = 480) {
        double seconds = 0.0;
        for (size_t i = 0; i < tempo.size(); ++i) {
            const bool last = i + 1 == tempo.size();
            const int end = last ? tick : std::min(tick, tempo[i + 1].first);
            if (end > tempo[i].first) seconds += double(end - tempo[i].first) * tempo[i].second / 1e6 / ticksPerBeat;
            if (!last && tick <= tempo[i + 1].first) break;
        }
        return seconds;
    }

    /** The timeline layoutTimed() lays \a notes on for \a written (its resolved grid). */
    static BeatGrid::Timeline timelineOf(const BeatGrid::Grid &written, const QList<Note> &notes) {
        double earliest = -written.onsetDelay;
        for (const Note &n : notes) earliest = std::min(earliest, n.onset - written.onsetDelay);
        return BeatGrid::timelineFor(written, earliest);
    }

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
        QFile own(QStringLiteral(MUSCRIPTOR_GOLDEN_DIR) + QStringLiteral("/beats_editor.json"));
        QVERIFY2(own.open(QIODevice::ReadOnly), "tests/golden/muscriptor/beats_editor.json is missing");
        _editor = QJsonDocument::fromJson(own.readAll()).object();
        QVERIFY(!_editor.isEmpty());
        // every case it names exists in the originals' file
        for (const QJsonValue &c : _editor.value(QStringLiteral("midi")).toArray())
            QVERIFY(!caseOf(_golden, "midi", c.toObject().value(QStringLiteral("name")).toString()).isEmpty());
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
        // where the editor differs from the original on purpose: its own expectations
        const QJsonObject own = caseOf(_editor, "midi", item.value(QStringLiteral("name")).toString());
        QJsonObject resolved = item.value(QStringLiteral("resolved")).toObject();
        if (own.contains(QStringLiteral("first_downbeat")))
            resolved[QStringLiteral("first_downbeat")] = own.value(QStringLiteral("first_downbeat"));
        compareGrid(timed.grid, resolved);

        const QJsonArray wantTempo = item.value(QStringLiteral("tempo_changes")).toArray();
        QCOMPARE(int(timed.tempoChanges.size()), int(wantTempo.size()));
        for (size_t i = 0; i < timed.tempoChanges.size(); ++i) {
            QCOMPARE(timed.tempoChanges[i].first, wantTempo.at(int(i)).toArray().at(0).toInt());
            QCOMPARE(timed.tempoChanges[i].second, wantTempo.at(int(i)).toArray().at(1).toInt());
        }
        QCOMPARE(timed.beatsPerBar, item.value(QStringLiteral("beats_per_bar")).toInt(0));
        // the golden grids carry no downbeats: every bar is counted from the first one
        QVERIFY(timed.meterChanges.empty());
        QVERIFY(timed.barShifts.empty());
        const QJsonValue wantOffset = own.contains(QStringLiteral("bar_offset")) ? own.value(QStringLiteral("bar_offset"))
                                                                                : item.value(QStringLiteral("bar_offset"));
        if (wantOffset.isNull()) QCOMPARE(timed.barOffset, 0.0);
        else
            QVERIFY2(std::fabs(timed.barOffset - wantOffset.toDouble()) < 6e-5,
                     qPrintable(QStringLiteral("bar offset %1").arg(timed.barOffset, 0, 'f', 6)));

        if (!own.isEmpty()) {
            // The editor's cases are all of one tempo: the grid is moved as a whole, so a
            // beat sits on a beat line and every note at its time in the recording, later
            // by the bar offset (a tick of rounding between the two ways to get there).
            QVERIFY(timed.grid.steady);
            const double perSecond = timed.grid.bpm / 60.0 * 480.0;
            const double line = (timed.grid.firstDownbeat + timed.barOffset) * timed.grid.bpm / 60.0;
            QVERIFY2(std::fabs(line - std::nearbyint(line)) < 1e-6, qPrintable(QStringLiteral("beat %1").arg(line, 0, 'f', 6)));
            QCOMPARE(int(timed.notes.size()), int(notes.size()));
            const double later = timed.barOffset - timed.grid.onsetDelay;
            for (int i = 0; i < int(notes.size()); ++i) {   // not snapped: in the notes' order
                const double on = (notes[i].onset + later) * perSecond;
                const double off = notes[i].drum ? on + 480.0 / 32.0 : (notes[i].offset + later) * perSecond;
                QVERIFY(qAbs(timed.notes[i].on - int(std::nearbyint(on))) <= 1);
                QVERIFY(qAbs(timed.notes[i].off - int(std::nearbyint(off))) <= 1);
            }
            return;
        }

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

        // What one run of frames reads of the padded signal, without the padded copy of
        // the whole recording: the same samples, wherever the window lies.
        std::vector<float> recording;
        for (int i = 0; i < 40; ++i) recording.push_back(float(i * i % 17) + 0.5f * float(i));
        const int pad = 6;
        const std::vector<float> whole = BeatTracker::reflectPadded(recording, pad);
        QCOMPARE(int(whole.size()), 52);
        for (int first : {0, 3, 6, 10, 30, 40}) {       // positions in the padded signal
            for (int count : {1, 5, 12}) {
                if (first + count > int(whole.size())) continue;
                const std::vector<float> part = BeatTracker::mirroredWindow(recording, first - pad, count);
                QCOMPARE(part == std::vector<float>(whole.begin() + first, whole.begin() + first + count), true);
            }
        }
        QCOMPARE(BeatTracker::mirroredWindow(recording, -pad, int(whole.size())) == whole, true);
        // a window that reaches further than there is anything to mirror stays inside the recording
        const std::vector<float> beyond = BeatTracker::mirroredWindow({1.0f, 2.0f}, -5, 12);
        QCOMPARE(int(beyond.size()), 12);
        for (float v : beyond) QVERIFY(v == 1.0f || v == 2.0f);
        QCOMPARE(BeatTracker::mirroredWindow({}, -2, 4) == std::vector<float>(4, 0.0f), true);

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
        g.beatsPerBar = 0;       // no meter: bars of one beat - a beat line on the beat, then the headroom
        QVERIFY(close(g.barOffset(), 0.0));
        QVERIFY(close(g.barOffset(0.6), 1.0));
        g.firstDownbeat = 0.6;   // a beat 0.1 s after a beat line counted from second 0
        QVERIFY(close(g.barOffset(), 0.4));
        QVERIFY(close(g.barOffset(0.6), 0.9));
    }

    void beatLinesWithoutAMeter() {
        // A steady 120 BPM whose beats start at 0.6 s, no downbeats (so no meter), notes on
        // the eighths 5 ms late. The file's beat lines must sit on the tracked beats:
        // counted from second 0 instead they would be 0.2 beat off every note, and
        // snapping would move each note onto a line that is not its beat.
        std::vector<double> beats;
        for (int k = 0; k < 40; ++k) beats.push_back(0.6 + 0.5 * k);
        BeatGrid::Grid grid;
        QString error;
        QVERIFY(BeatGrid::detect(beats, {}, &grid, &error));
        QCOMPARE(grid.beatsPerBar, 0);
        QVERIFY(grid.steady);
        QList<Note> notes;
        for (int j = 0; j < 78; ++j) {
            const double onset = 0.6 + 0.25 * j + 0.005;
            notes.append({false, 0, 48 + j % 24, onset, onset + 0.2});
        }
        for (bool snap : {false, true}) {
            BeatGrid::Options options;
            options.quantize = snap;
            const TranscribeMidi::Timed timed = TranscribeMidi::layoutTimed(notes, &grid, options);
            QCOMPARE(timed.beatsPerBar, 0);
            QVERIFY(std::fabs(timed.grid.onsetDelay - 0.005) < 1e-4);
            if (snap) QVERIFY(timed.grid.subdivision > 0);
            // the beat at 0.6 s is the file's third beat line (1.0 s)
            QVERIFY2(std::fabs(timed.barOffset - 0.4) < 1e-6,
                     qPrintable(QStringLiteral("bar offset %1").arg(timed.barOffset, 0, 'f', 6)));
            // snapped or not, every note stays on its eighth: 1.0 s + a quarter of a second each
            std::vector<int> starts;
            for (const TranscribeMidi::TimedNote &n : timed.notes) starts.push_back(n.on);
            std::sort(starts.begin(), starts.end());
            QCOMPARE(int(starts.size()), 78);
            for (int j = 0; j < 78; ++j) QVERIFY(qAbs(starts[size_t(j)] - (960 + 240 * j)) <= 1);
        }
    }

    void tracksOfTheSnappedFile() {
        // What the report says about a snapped transcription must be what the file holds.
        // A bass note just before an eighth and a piano note just after it both land on
        // it, and the file sorts the piano (the lower program) first - so it gets the
        // earlier track and channel. Two guitar notes of one pitch on one eighth merge.
        std::vector<double> beats;
        for (int k = 0; k < 40; ++k) beats.push_back(0.6 + 0.5 * k);
        BeatGrid::Grid grid;
        QString error;
        QVERIFY(BeatGrid::detect(beats, {}, &grid, &error));
        QList<Note> notes;
        for (int j = 0; j < 78; ++j) {
            const double onset = 0.6 + 0.25 * j + 0.005;
            notes.append({false, 24, 48 + j % 24, onset, onset + 0.2});
        }
        notes.append({false, 33, 40, 1.08, 1.3});    // the bass, first by the recording
        notes.append({false, 0, 72, 1.12, 1.3});     // the piano
        notes.append({false, 24, 90, 2.105, 2.12});  // one guitar key twice on one eighth
        notes.append({false, 24, 90, 2.13, 2.3});
        std::sort(notes.begin(), notes.end(), [](const Note &a, const Note &b) { return a.onset < b.onset; });

        const QList<TranscribeMidi::Track> heard = TranscribeMidi::layout(notes);
        QCOMPARE(int(heard.size()), 3);
        QCOMPARE(heard[1].program, 33);
        QCOMPARE(heard[0].notes, 80);

        BeatGrid::Options options;
        options.quantize = true;
        options.strength = 1.0;
        const TranscribeMidi::Timed timed = TranscribeMidi::layoutTimed(notes, &grid, options);
        QVERIFY(timed.grid.subdivision > 0);
        const QList<TranscribeMidi::Track> written = TranscribeMidi::layout(timed);
        QCOMPARE(int(written.size()), 3);
        QCOMPARE(written[0].program, 24);
        QCOMPARE(written[0].notes, 79);   // the merged pair is one note in the file
        QCOMPARE(written[1].program, 0);
        QCOMPARE(written[1].channel, 1);
        QCOMPARE(written[2].program, 33);
        QCOMPARE(written[2].channel, 2);
        int total = 0;
        for (const TranscribeMidi::Track &t : written) total += t.notes;
        QCOMPARE(total, int(timed.notes.size()));
        // the file agrees: the piano's program change on the second channel, the bass's on the third
        const QByteArray smf = TranscribeMidi::writeTimed(timed, TranscribeMidi::Options());
        QVERIFY(smf.contains(QByteArray::fromHex("00c100")));
        QVERIFY(smf.contains(QByteArray::fromHex("00c221")));
    }

    void trackerConfigIsChecked() {
        // The numbers of beat_this.json drive divisions and loops: a folder added by hand
        // with a hop of 0 would divide by zero, and a chunk no longer than its two borders
        // would never advance through the piece.
        QVERIFY(BeatTracker::configError(1024, 441, 128, 50, 1500, 6).isEmpty());
        QVERIFY(!BeatTracker::configError(1024, 0, 128, 50, 1500, 6).isEmpty());
        QVERIFY(!BeatTracker::configError(256, 441, 128, 50, 1500, 6).isEmpty());   // a window shorter than the hop
        QVERIFY(!BeatTracker::configError(1024, 441, 0, 50, 1500, 6).isEmpty());
        QVERIFY(!BeatTracker::configError(1024, 441, 128, 0, 1500, 6).isEmpty());
        QVERIFY(!BeatTracker::configError(1024, 441, 128, 50, 12, 6).isEmpty());
        QVERIFY(!BeatTracker::configError(1024, 441, 128, 50, 1500, -1).isEmpty());
    }

    void oneTempoSitsOnTheFittedBeats() {
        // The tracker took a pickup for the first beat and the first downbeat, 100 ms
        // before the real beat (which regularizedBeats then drops as an extra one). One
        // tempo is the line through all the beats: its beat lines are the piece's, not
        // 100 ms early throughout for that one beat.
        std::vector<double> beats{0.90}, downbeats{0.90};
        for (int k = 0; k < 60; ++k) beats.push_back(1.0 + 0.5 * k);
        for (int k = 0; k < 14; ++k) downbeats.push_back(3.0 + 2.0 * k);
        BeatGrid::Grid grid;
        QString error;
        QVERIFY(BeatGrid::detect(beats, downbeats, &grid, &error));
        QVERIFY(grid.steady);
        QCOMPARE(grid.beatsPerBar, 4);
        QVERIFY(close(grid.firstDownbeat, 0.90));
        const BeatGrid::Grid written = BeatGrid::resolve(&grid, BeatGrid::Options(), {});
        QVERIFY(written.steady);
        QVERIFY2(written.firstDownbeat > 0.98 && written.firstDownbeat < 1.0,
                 qPrintable(QStringLiteral("first downbeat %1").arg(written.firstDownbeat, 0, 'f', 6)));
        const double period = 60.0 / written.bpm;
        for (int k = 0; k < 60; ++k) {
            const double lines = (1.0 + 0.5 * k - written.firstDownbeat) / period;
            QVERIFY(std::fabs(lines - std::nearbyint(lines)) * period < 0.02);
        }
        // the real downbeats (3 s, 5 s, ...) on bar lines of the timeline, no bar of another length
        const BeatGrid::Timeline timeline = BeatGrid::timelineFor(written, 0.0);
        QVERIFY(timeline.meters == (Meters{{0, 4}}));
        QVERIFY(timeline.barShifts.empty());
        QCOMPARE(onBarLines(std::vector<double>(downbeats.begin() + 1, downbeats.end()), timeline), 14);
        // a bar line given by hand is taken as it is
        BeatGrid::Options byHand;
        byHand.hasFirstDownbeat = true;
        byHand.firstDownbeat = 0.90;
        QVERIFY(close(BeatGrid::resolve(&grid, byHand, {}).firstDownbeat, 0.90));
        // beats that sit on one line exactly keep the tracked time to the last bit
        const BeatGrid::Grid waltz = detectedGrid(QStringLiteral("waltz"));
        QVERIFY(waltz.steady);
        QVERIFY(BeatGrid::resolve(&waltz, BeatGrid::Options(), {}).firstDownbeat == waltz.firstDownbeat);
    }

    void barLinesFollowTheDownbeats_data() {
        QTest::addColumn<int>("tempoMap");
        QTest::newRow("tempo map") << 1;
        QTest::newRow("one tempo") << 0;
    }

    void barLinesFollowTheDownbeats() {
        QFETCH(int, tempoMap);
        // 120 BPM from 0.3 s on; the downbeats are given as beat numbers
        std::vector<double> beats;
        for (int k = 0; k < 120; ++k) beats.push_back(0.3 + 0.5 * k);
        const auto gridWith = [&beats](const std::vector<int> &downbeatsAt) {
            std::vector<double> downbeats;
            for (int i : downbeatsAt) downbeats.push_back(beats[size_t(i)]);
            BeatGrid::Grid grid;
            QString error;
            BeatGrid::detect(beats, downbeats, &grid, &error);
            grid.beatsPerBar = 4;   // most bars have four beats: what the softer rule names
            return grid;
        };
        BeatGrid::Options options;
        options.tempoMap = tempoMap;
        const auto timelineWith = [&](const std::vector<int> &downbeatsAt) {
            const BeatGrid::Grid grid = gridWith(downbeatsAt);
            return BeatGrid::timelineFor(BeatGrid::resolve(&grid, options, {}), 0.0);
        };

        // Four-beat bars, then the downbeats one beat later (beat 41 instead of 40), a stray
        // one (63), and later two beats on (79 instead of 81). The file starts one bar
        // before the first downbeat (beat 4 of the file).
        const std::vector<int> moving{0,  4,  8,  12, 16, 20, 24, 28, 32, 36, 41, 45, 49, 53,
                                      57, 61, 63, 65, 69, 73, 77, 79, 83, 87, 91, 95, 99};
        const BeatGrid::Grid grid = gridWith(moving);
        QCOMPARE(int(grid.downbeats.size()), int(moving.size()));
        const BeatGrid::Grid written = BeatGrid::resolve(&grid, options, {});
        QCOMPARE(written.steady, tempoMap == 0);
        const BeatGrid::Timeline timeline = BeatGrid::timelineFor(written, 0.0);
        // one bar of five beats and one of two bring the bar lines back onto the downbeats
        QVERIFY(timeline.meters == (Meters{{0, 4}, {40, 5}, {45, 4}, {81, 2}, {83, 4}}));
        QCOMPARE(int(timeline.barShifts.size()), 2);
        QCOMPARE(timeline.barShifts[0].bar, 11);
        QCOMPARE(timeline.barShifts[0].beats, 5);
        QVERIFY(std::fabs(timeline.barShifts[0].seconds - 20.0) < 1e-6);   // 40 beats into the file
        QCOMPARE(timeline.barShifts[1].bar, 21);
        QCOMPARE(timeline.barShifts[1].beats, 2);
        QVERIFY(std::fabs(timeline.barShifts[1].seconds - 40.5) < 1e-6);
        // every downbeat but the stray one is a bar line now; counted from the first
        // downbeat alone only the first ten are
        QCOMPARE(onBarLines(grid.downbeats, timeline), int(moving.size()) - 1);
        BeatGrid::Grid firstOnly = written;
        firstOnly.downbeats.clear();
        const BeatGrid::Timeline plain = BeatGrid::timelineFor(firstOnly, 0.0);
        QVERIFY(plain.meters == (Meters{{0, 4}}));
        QVERIFY(plain.barShifts.empty());
        QCOMPARE(onBarLines(grid.downbeats, plain), 10);
        // the beats themselves stay where they are: only the bars are counted anew
        for (double beat : beats) QVERIFY(std::fabs(timeline.beatsAt(beat) - plain.beatsAt(beat)) < 1e-6);

        // what is written: the time signature changes at their ticks, and they are in the file
        const TranscribeMidi::Timed timed = TranscribeMidi::layoutTimed({}, &grid, options);
        QCOMPARE(timed.beatsPerBar, 4);
        QVERIFY(timed.meterChanges == (Meters{{40 * 480, 5}, {45 * 480, 4}, {81 * 480, 2}, {83 * 480, 4}}));
        QCOMPARE(int(timed.barShifts.size()), 2);
        const QByteArray smf = TranscribeMidi::writeTimed(timed, TranscribeMidi::Options());
        QCOMPARE(int(smf.count(QByteArray::fromHex("ff5804"))), 5);
        QVERIFY(smf.contains(QByteArray::fromHex("00ff580404021808")));              // 4/4 at tick 0
        QVERIFY(smf.contains(QByteArray::fromHex("ff580405021808")));
        QVERIFY(smf.contains(QByteArray::fromHex("ff580402021808")));

        // a single downbeat off the bar lines is a slip of the tracker ...
        const BeatGrid::Timeline stray = timelineWith({0, 4, 8, 12, 16, 20, 24, 26, 28, 32, 36, 40, 44, 48});
        QVERIFY(stray.meters == (Meters{{0, 4}}));
        QVERIFY(stray.barShifts.empty());
        // ... and so are three in a row that come back
        const BeatGrid::Timeline three = timelineWith({0, 4, 8, 12, 16, 20, 24, 26, 30, 34, 36, 40, 44, 48, 52});
        QVERIFY(three.meters == (Meters{{0, 4}}));
        QVERIFY(three.barShifts.empty());
        // downbeats a beat early from beat 19 on: the bar before them has three beats
        const BeatGrid::Timeline early = timelineWith({0, 4, 8, 12, 16, 19, 23, 27, 31, 35});
        QVERIFY(early.meters == (Meters{{0, 4}, {20, 3}, {23, 4}}));
        QCOMPARE(int(early.barShifts.size()), 1);
        QCOMPARE(early.barShifts[0].bar, 6);
        QCOMPARE(early.barShifts[0].beats, 3);

        // a bar line or a tempo given by hand: the downbeats were tracked for neither
        BeatGrid::Options byHand = options;
        byHand.hasFirstDownbeat = true;
        byHand.firstDownbeat = 0.3;
        QVERIFY(BeatGrid::resolve(&grid, byHand, {}).downbeats.empty());
        BeatGrid::Options ownTempo = options;
        ownTempo.bpm = 100.0;
        QVERIFY(BeatGrid::resolve(&grid, ownTempo, {}).downbeats.empty());
    }

    void barLinesFollowTheDownbeatsOfASong() {
        // the real recording of the golden file, with the downbeats the tracker gave
        const QJsonObject want = _editor.value(QStringLiteral("downbeats")).toArray().at(0).toObject();
        const QJsonObject tracked = caseOf(_golden, "grids", want.value(QStringLiteral("grid")).toString());
        const QJsonObject item = caseOf(_golden, "midi", want.value(QStringLiteral("name")).toString());
        QVERIFY(!tracked.isEmpty() && !item.isEmpty());
        QList<Note> notes;
        for (const QJsonValue &n : item.value(QStringLiteral("notes")).toArray()) {
            const QJsonArray w = n.toArray();
            notes.append({w.at(0).toInt() != 0, w.at(1).toInt(), w.at(2).toInt(), w.at(3).toDouble(), w.at(4).toDouble()});
        }
        const std::vector<double> downbeats = doubles(tracked.value(QStringLiteral("downbeats")));
        const BeatGrid::Grid grid = detectedGrid(want.value(QStringLiteral("grid")).toString());
        QCOMPARE(grid.beatsPerBar, 4);
        QCOMPARE(int(grid.downbeats.size()), int(downbeats.size()));

        const TranscribeMidi::Timed timed = TranscribeMidi::layoutTimed(notes, &grid, BeatGrid::Options());
        QVERIFY(!timed.grid.steady);
        QCOMPARE(timed.beatsPerBar, 4);
        Meters wantMeters;
        for (const QJsonValue &m : want.value(QStringLiteral("meter_changes")).toArray())
            wantMeters.push_back({m.toArray().at(0).toInt() * 480, m.toArray().at(1).toInt()});
        QVERIFY(!wantMeters.empty());
        QVERIFY(timed.meterChanges == wantMeters);
        const QJsonArray wantShifts = want.value(QStringLiteral("bar_shifts")).toArray();
        QCOMPARE(int(timed.barShifts.size()), int(wantShifts.size()));
        for (size_t i = 0; i < timed.barShifts.size(); ++i) {
            const QJsonArray w = wantShifts.at(int(i)).toArray();
            QCOMPARE(timed.barShifts[i].bar, w.at(0).toInt());
            QCOMPARE(timed.barShifts[i].beats, w.at(1).toInt());
            QVERIFY(std::fabs(timed.barShifts[i].seconds - w.at(2).toDouble()) < 0.05);
        }
        QCOMPARE(int(timed.tempoChanges.size()), want.value(QStringLiteral("tempo_changes")).toInt());
        QVERIFY(std::fabs(timed.barOffset - want.value(QStringLiteral("bar_offset")).toDouble()) < 6e-5);

        // the tracked downbeats on the written bar lines: nearly all of them now (the rest
        // are where the tracker lost the beat), half of them counted from the first alone
        // (a downbeat or two sit at the edge of what this count takes for "on a beat")
        const BeatGrid::Timeline timeline = timelineOf(timed.grid, notes);
        const int on = onBarLines(downbeats, timeline);
        QVERIFY2(qAbs(on - want.value(QStringLiteral("downbeats_on_bar_lines")).toInt()) <= 3,
                 qPrintable(QStringLiteral("%1 of %2 downbeats on a bar line").arg(on).arg(int(downbeats.size()))));
        BeatGrid::Grid firstOnly = timed.grid;
        firstOnly.downbeats.clear();
        const int before = onBarLines(downbeats, timelineOf(firstOnly, notes));
        QVERIFY2(qAbs(before - want.value(QStringLiteral("downbeats_on_bar_lines_original")).toInt()) <= 3,
                 qPrintable(QStringLiteral("%1 of %2 downbeats on a bar line counted from the first").arg(before).arg(int(downbeats.size()))));

        // the bars are counted anew, the notes are not moved: each plays at its time in
        // the recording, later by the bar offset
        const double later = timed.barOffset - timed.grid.onsetDelay;
        QCOMPARE(int(timed.notes.size()), int(notes.size()));
        for (int i = 0; i < int(notes.size()); ++i)
            QVERIFY(std::fabs(secondsOfTick(timed.notes[i].on, timed.tempoChanges) - (notes[i].onset + later)) < 0.005);
    }

    void barShiftMovesEveryBarLine() {
        // a waltz at 150 BPM (a beat = 0.4 s), the first downbeat at 0.6 s
        const BeatGrid::Grid grid = detectedGrid(QStringLiteral("waltz"));
        QCOMPARE(grid.beatsPerBar, 3);
        QVERIFY(close(grid.firstDownbeat, 0.6));
        struct Row {
            int shift;
            double firstDownbeat;
            double barOffset;
        };
        // a bar line on 0.6 s: 0.6 s later it is the file's second; one beat later: 0.2 s; ...
        const Row rows[] = {{0, 0.6, 0.6}, {1, 1.0, 0.2}, {-1, 0.2, 1.0}, {2, 1.4, 1.0}, {3, 1.8, 0.6}};
        for (int tempoMap : {0, 1}) {
            for (const Row &row : rows) {
                BeatGrid::Options options;
                options.tempoMap = tempoMap;
                options.barShift = row.shift;
                const TranscribeMidi::Timed timed = TranscribeMidi::layoutTimed({}, &grid, options);
                QCOMPARE(timed.beatsPerBar, 3);
                QVERIFY2(close(timed.grid.firstDownbeat, row.firstDownbeat),
                         qPrintable(QStringLiteral("shift %1: first downbeat %2").arg(row.shift).arg(timed.grid.firstDownbeat, 0, 'f', 6)));
                QVERIFY2(std::fabs(timed.barOffset - row.barOffset) < 1e-6,
                         qPrintable(QStringLiteral("shift %1: bar offset %2").arg(row.shift).arg(timed.barOffset, 0, 'f', 6)));
                // every downbeat moved alike: the bars keep their length
                QVERIFY(timed.meterChanges.empty());
                QVERIFY(timed.barShifts.empty());
            }
        }
        // without a meter there are no bars to move
        const BeatGrid::Grid noMeter = detectedGrid(QStringLiteral("no_downbeats"));
        QCOMPARE(noMeter.beatsPerBar, 0);
        BeatGrid::Options moved;
        moved.barShift = 2;
        QCOMPARE(TranscribeMidi::layoutTimed({}, &noMeter, moved).barOffset,
                 TranscribeMidi::layoutTimed({}, &noMeter, BeatGrid::Options()).barOffset);
    }

    void halfAndDoubleTempoKeepTheBarsOnTheDownbeats() {
        // The tracker counted a song at twice or at half the tempo it is felt in - what
        // "Beat: half as fast / twice as fast" corrects. 120 BPM as tracked from 0.3 s on,
        // a downbeat on every fourth beat.
        std::vector<double> beats, downbeats;
        for (int k = 0; k < 120; ++k) beats.push_back(0.3 + 0.5 * k);
        for (int k = 0; k < 120; k += 4) downbeats.push_back(beats[size_t(k)]);
        BeatGrid::Grid grid;
        QString error;
        QVERIFY(BeatGrid::detect(beats, downbeats, &grid, &error));
        QCOMPARE(grid.beatsPerBar, 4);
        struct Row {
            double scale;
            double bpm;
            int beatsPerBar;
            double linesPerTrackedBeat;
        };
        // every other tracked beat is a beat: 60 BPM in bars of two; a beat between every
        // two: 240 BPM in bars of eight
        const Row rows[] = {{0.5, 60.0, 2, 0.5}, {2.0, 240.0, 8, 2.0}};
        for (int tempoMap : {0, 1}) {
            for (const Row &row : rows) {
                BeatGrid::Options options;
                options.tempoMap = tempoMap;
                options.beatScale = row.scale;
                const BeatGrid::Grid written = BeatGrid::resolve(&grid, options, {});
                QVERIFY2(std::fabs(written.bpm - row.bpm) < 1e-6,
                         qPrintable(QStringLiteral("scale %1: %2 BPM").arg(row.scale).arg(written.bpm, 0, 'f', 6)));
                QCOMPARE(written.beatsPerBar, row.beatsPerBar);
                QCOMPARE(written.steady, tempoMap == 0);
                const BeatGrid::Timeline timeline = BeatGrid::timelineFor(written, 0.0);
                // the bars keep one length and every tracked downbeat is still a bar line:
                // counting the beats anew must not look like downbeats that moved
                QVERIFY(timeline.meters == (Meters{{0, row.beatsPerBar}}));
                QVERIFY(timeline.barShifts.empty());
                QCOMPARE(onBarLines(downbeats, timeline), int(downbeats.size()));
                // the music stays where it is: a tracked beat is half a beat or two beats now
                const double first = timeline.beatsAt(beats[0]);
                for (size_t k = 0; k < beats.size(); ++k)
                    QVERIFY(std::fabs(timeline.beatsAt(beats[k]) - (first + row.linesPerTrackedBeat * double(k))) < 1e-6);
            }
        }
    }

    void fileWithBarsOfAnotherLength() {
        // the conductor track: the time signature the file starts with, then tempo and
        // time signature changes in the order of their ticks
        TranscribeMidi::Timed timed;
        timed.tempoChanges = {{0, 500000}, {3840, 480000}};
        timed.beatsPerBar = 4;
        timed.meterChanges = {{1920, 5}, {4320, 4}};
        const QByteArray smf = TranscribeMidi::writeTimed(timed, TranscribeMidi::Options());
        const int at = int(smf.indexOf("MTrk")) + 8;
        const QByteArray conductor = smf.mid(at);
        QVERIFY(conductor.startsWith(QByteArray::fromHex("00ff580404021808")));          // 4/4 at tick 0
        QVERIFY(conductor.contains(QByteArray::fromHex("00ff510307a120")));              // 500000 at tick 0
        QVERIFY(conductor.contains(QByteArray::fromHex("8f00ff580405021808")));          // +1920: 5/4
        QVERIFY(conductor.contains(QByteArray::fromHex("8f00ff5103075300")));            // +1920: 480000
        QVERIFY(conductor.contains(QByteArray::fromHex("8360ff580404021808")));          // +480: 4/4 again
        // an odd bar right at the start is the file's first time signature
        timed.meterChanges = {{0, 1}, {480, 4}};
        const QByteArray pickup = TranscribeMidi::writeTimed(timed, TranscribeMidi::Options());
        QVERIFY(pickup.mid(int(pickup.indexOf("MTrk")) + 8).startsWith(QByteArray::fromHex("00ff580401021808")));
        QCOMPARE(int(pickup.count(QByteArray::fromHex("ff5804"))), 2);
        // without a meter there is no time signature at all
        timed.beatsPerBar = 0;
        QVERIFY(!TranscribeMidi::writeTimed(timed, TranscribeMidi::Options()).contains(QByteArray::fromHex("ff5804")));
    }

    // ---- 9. what a check against the recording reads and how it pairs notes ----

    void snappedFileSaysSo() {
        // A snapped transcription moved its notes by up to half a step: the file must say
        // so, or a check against the recording takes the moved notes for unheard ones.
        std::vector<double> beats;
        for (int k = 0; k < 40; ++k) beats.push_back(0.6 + 0.5 * k);
        BeatGrid::Grid grid;
        QString error;
        QVERIFY(BeatGrid::detect(beats, {}, &grid, &error));
        QList<Note> notes;
        for (int j = 0; j < 60; ++j) {
            const double onset = 0.6 + 0.25 * j + 0.005;
            notes.append({false, 0, 60 + j % 12, onset, onset + 0.2});
        }
        BeatGrid::Options snap;
        snap.quantize = true;
        snap.strength = 0.5;
        const TranscribeMidi::Timed snapped = TranscribeMidi::layoutTimed(notes, &grid, snap);
        QVERIFY(snapped.grid.subdivision > 0);
        QCOMPARE(snapped.snapSubdivision, snapped.grid.subdivision);
        QCOMPARE(snapped.snapStrength, 0.5);
        const QByteArray smf = TranscribeMidi::writeTimed(snapped, TranscribeMidi::Options());
        const QString marker = TranscribeMidi::snapMarker(snapped.grid.subdivision, 0.5);
        QCOMPARE(marker, QStringLiteral("muscriptor:snap=1/%1,0.50").arg(snapped.grid.subdivision));
        QVERIFY(smf.contains(marker.toUtf8()));
        // not snapped: no marker
        const TranscribeMidi::Timed plain = TranscribeMidi::layoutTimed(notes, &grid, BeatGrid::Options());
        QCOMPARE(plain.snapSubdivision, 0);
        QVERIFY(!TranscribeMidi::writeTimed(plain, TranscribeMidi::Options()).contains("muscriptor:snap="));
        // read back - and nothing else is taken for it
        int steps = 0;
        double strength = 0.0;
        QVERIFY(TranscribeMidi::parseSnapMarker(QStringLiteral("muscriptor:snap=1/4,1.00"), &steps, &strength));
        QCOMPARE(steps, 4);
        QCOMPARE(strength, 1.0);
        QVERIFY(!TranscribeMidi::parseSnapMarker(QStringLiteral("muscriptor:bar_offset=0.5"), &steps, &strength));
        QVERIFY(!TranscribeMidi::parseSnapMarker(QStringLiteral("muscriptor:snap=1/0,1.00"), &steps, &strength));
        QVERIFY(!TranscribeMidi::parseSnapMarker(QStringLiteral("muscriptor:snap=1/4,7"), &steps, &strength));
        QVERIFY(!TranscribeMidi::parseSnapMarker(QStringLiteral("muscriptor:snap=1/4"), &steps, &strength));
    }

    void comparedNotesArePairedOneToOne() {
        using TranscribeCompare::DocumentNote;
        TranscribeCompare::Options options;   // 80 ms
        // a 32nd roll, 62.5 ms apart: the document holds every other hit - the other four
        // are missing, although each lies within 80 ms of a written one
        QList<DocumentNote> roll;
        QList<Note> rollHeard;
        for (int k = 0; k < 8; ++k) {
            const double at = 1.0 + 0.0625 * k;
            rollHeard.append({true, MuScriptorTokens::kDrumProgram, 38, at, at + 0.01});
            if (k % 2 == 0) roll.append({true, 38, at});
        }
        TranscribeCompare::Result r = TranscribeCompare::compare(roll, {rollHeard}, options);
        QCOMPARE(r.heardBy, (QList<int>{1, 1, 1, 1}));
        QCOMPARE(int(r.missing.size()), 4);
        for (const Note &n : r.missing) QCOMPARE(int(std::lround((n.onset - 1.0) / 0.0625) % 2), 1);
        // a note written twice is not heard twice off one note of a reading
        const QList<DocumentNote> doubled = {{false, 60, 1.00}, {false, 60, 1.03}};
        r = TranscribeCompare::compare(doubled, {{Note{false, 0, 60, 1.01, 1.3}}}, options);
        QCOMPARE(r.heardBy, (QList<int>{1, 0}));
        QVERIFY(r.missing.isEmpty());
        // ... but with anyOctave an arrangement's octave doubling shares the one note
        const QList<DocumentNote> octaves = {{false, 60, 1.0}, {false, 48, 1.0}};
        options.anyOctave = true;
        r = TranscribeCompare::compare(octaves, {{Note{false, 0, 60, 1.0, 1.3}}}, options);
        QCOMPARE(r.heardBy, (QList<int>{1, 1}));
        QVERIFY(r.missing.isEmpty());
        options.anyOctave = false;
        // a snapped note may be further off: its own tolerance, not the 80 ms
        const QList<Note> late = {Note{false, 0, 64, 1.12, 1.4}};
        r = TranscribeCompare::compare({{false, 64, 1.0}}, {late}, options);
        QCOMPARE(r.heardBy, (QList<int>{0}));
        QCOMPARE(int(r.missing.size()), 1);
        DocumentNote moved{false, 64, 1.0};
        moved.tolerance = 0.15;
        r = TranscribeCompare::compare({moved}, {late}, options);
        QCOMPARE(r.heardBy, (QList<int>{1}));
        QVERIFY(r.missing.isEmpty());
    }

    void anOffsetOneBeatOffIsNotClear() {
        // A kick every half second, the recording 1.3 s earlier than the document: every
        // shift by a beat fits nearly as well as the right one - no clear estimate.
        QList<TranscribeCompare::DocumentNote> document;
        QList<Note> reading;
        for (int i = 0; i < 40; ++i) {
            document.append({true, 36, 0.5 * i});
            reading.append({true, MuScriptorTokens::kDrumProgram, 36, 0.5 * i - 1.3, 0.5 * i - 1.29});
        }
        TranscribeCompare::Offset offset = TranscribeCompare::likelyOffset(document, {reading});
        QVERIFY(std::fabs(offset.seconds - 1.3) < 0.011);
        QVERIFY(offset.runnerUp >= offset.pairs - 2);
        QVERIFY(!TranscribeCompare::isClearOffset(offset));
        // a melody that does not repeat decides it
        for (int k = 0; k < 20; ++k) {
            const double at = 0.37 + 0.83 * k;
            document.append({false, 60 + k, at});
            reading.append({false, 0, 60 + k, at - 1.3, at - 1.0});
        }
        offset = TranscribeCompare::likelyOffset(document, {reading});
        QVERIFY(std::fabs(offset.seconds - 1.3) < 0.011);
        QVERIFY(TranscribeCompare::isClearOffset(offset));
    }

    void timelineLooksUpOnlyBetweenItsKnots() {
        // inside, between and beyond the knots as before
        BeatGrid::Timeline t;
        t.times = {1.0, 2.0, 4.0};
        t.positions = {0.0, 2.0, 4.0};
        QCOMPARE(t.beatsAt(1.5), 1.0);
        QCOMPARE(t.beatsAt(3.0), 3.0);
        QCOMPARE(t.beatsAt(5.0), 5.0);   // the last stretch's slope goes on
        QCOMPARE(t.beatsAt(0.5), -1.0);
        QCOMPARE(t.secondsAt(3.0), 3.0);
        // a NaN fails every comparison: it takes the first end instead of reading past
        // the last knot
        const double nan = std::numeric_limits<double>::quiet_NaN();
        QCOMPARE(t.beatsAt(nan), 0.0);
        QCOMPARE(t.secondsAt(nan), 1.0);
        // knots out of order give some value of theirs, never one from beyond the ends
        BeatGrid::Timeline jumbled;
        jumbled.times = {0.0, 3.0, 1.0, 2.0, 4.0};
        jumbled.positions = {0.0, 10.0, 20.0, 30.0, 40.0};
        for (double s = 0.25; s < 4.0; s += 0.25) {
            const double b = jumbled.beatsAt(s);
            QVERIFY2(std::isfinite(b) && b >= -40.0 && b <= 80.0, qPrintable(QString::number(s)));
        }
    }
};

QTEST_APPLESS_MAIN(TestBeatGrid)
#include "test_beat_grid.moc"
