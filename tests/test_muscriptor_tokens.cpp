/*
 * test_muscriptor_tokens
 *
 * Audio transcription: the C++ port of MuScriptor's
 * token side and of its audio resampler against golden files made with the
 * Python original (tests/golden/muscriptor, written by
 * tests/golden/tools/make_muscriptor_golden.py).
 *
 *  1. The vocabulary: token <-> event for probes across every range.
 *  2. The instrument table, the conditioning groups and the forbidden tokens
 *     of an instrument list.
 *  3. Tie prologues (the forced start of a chunk).
 *  4. Token streams -> note actions, the open notes and the prompt before
 *     every chunk, the cleaned notes: two real transcriptions (one with a
 *     chunk that never ended), hand-made streams for every decode rule
 *     (malformed chunks, retriggers, the window, the end of the audio) and
 *     random ones.
 *  5. The resampler: seven sample rates to 16 kHz.
 *  6. The generator's pure helpers.
 *  7. The MIDI writer: tracks, channels, ticks, repeated notes, drum lengths.
 */

#include <QtTest/QtTest>
#include <QElapsedTimer>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QObject>

#include <algorithm>
#include <cmath>
#include <vector>

#include "../src/generator/AudioResample.h"
#include "../src/generator/MuScriptorGenerator.h"
#include "../src/generator/MuScriptorTokens.h"
#include "../src/generator/TranscribeCompare.h"
#include "../src/generator/TranscribeMidi.h"

using namespace MuScriptorTokens;

class TestMuScriptorTokens : public QObject {
    Q_OBJECT

private:
    static QJsonObject load(const QString &name) {
        QFile f(QStringLiteral(MUSCRIPTOR_GOLDEN_DIR) + QLatin1Char('/') + name);
        if (!f.open(QIODevice::ReadOnly)) return {};
        return QJsonDocument::fromJson(f.readAll()).object();
    }

    static QList<int> ints(const QJsonValue &v) {
        QList<int> out;
        for (const QJsonValue &x : v.toArray()) out << x.toInt();
        return out;
    }

    static QList<Key> keys(const QJsonValue &v) {
        QList<Key> out;
        for (const QJsonValue &x : v.toArray()) out << Key(x.toArray().at(0).toInt(), x.toArray().at(1).toInt());
        return out;
    }

    struct ParsedEvent {
        int tick = 0;
        int status = 0;  ///< 0x90 / 0x80 / 0xC0 with the channel, or 0xFF for meta
        int a = 0;       ///< pitch / program / meta type
        int b = 0;       ///< velocity
        QByteArray data; ///< meta data
    };

    static quint32 be(const QByteArray &d, int at, int n) {
        quint32 v = 0;
        for (int i = 0; i < n; ++i) v = (v << 8) | quint8(d[at + i]);
        return v;
    }

    /** Tracks of a file made by TranscribeMidi::write (no running status). */
    static QList<QList<ParsedEvent>> parse(const QByteArray &smf, int *division, int *format) {
        QList<QList<ParsedEvent>> tracks;
        if (smf.left(4) != "MThd") return tracks;
        *format = int(be(smf, 8, 2));
        *division = int(be(smf, 12, 2));
        int pos = 14;
        while (pos + 8 <= smf.size() && smf.mid(pos, 4) == "MTrk") {
            const int end = pos + 8 + int(be(smf, pos + 4, 4));
            pos += 8;
            QList<ParsedEvent> events;
            int tick = 0;
            while (pos < end) {
                quint32 delta = 0;
                quint8 c;
                do {
                    c = quint8(smf[pos++]);
                    delta = (delta << 7) | (c & 0x7F);
                } while (c & 0x80);
                tick += int(delta);
                ParsedEvent e;
                e.tick = tick;
                e.status = quint8(smf[pos++]);
                if (e.status == 0xFF) {
                    e.a = quint8(smf[pos++]);
                    const int len = quint8(smf[pos++]);
                    e.data = smf.mid(pos, len);
                    pos += len;
                } else if ((e.status & 0xF0) == 0xC0) {
                    e.a = quint8(smf[pos++]);
                } else {
                    e.a = quint8(smf[pos++]);
                    e.b = quint8(smf[pos++]);
                }
                events << e;
            }
            tracks << events;
        }
        return tracks;
    }

    QJsonObject _golden;

private slots:
    void initTestCase() {
        _golden = load(QStringLiteral("tokens.json"));
        QVERIFY2(!_golden.isEmpty(), "tests/golden/muscriptor/tokens.json is missing");
    }

    void vocabulary() {
        QCOMPARE(_golden.value(QStringLiteral("vocab_size")).toInt(), kVocab);
        QCOMPARE(_golden.value(QStringLiteral("eos")).toInt(), kEos);
        QCOMPARE(_golden.value(QStringLiteral("frame_rate")).toInt(), kFrameRate);
        const QJsonArray probes = _golden.value(QStringLiteral("vocab")).toArray();
        QVERIFY(probes.size() > 40);
        for (const QJsonValue &p : probes) {
            const QJsonArray row = p.toArray();
            const int token = row.at(0).toInt();
            const Event e = eventOf(token);
            QCOMPARE(typeName(e.type), row.at(1).toString());
            QCOMPARE(e.value, row.at(2).toInt());
            QCOMPARE(tokenOf(e.type, e.value), token);
        }
        QCOMPARE(eventOf(-1).type, Type::Invalid);
        QCOMPARE(eventOf(kVocab).type, Type::Invalid);
        QCOMPARE(tokenOf(Type::Shift, kMaxShift + 1), -1);
        QCOMPARE(tokenOf(Type::Program, 130), -1);
    }

    void instrumentTable() {
        const QJsonArray want = _golden.value(QStringLiteral("instruments")).toArray();
        const QList<Instrument> &have = instruments();
        QCOMPARE(int(have.size()), int(want.size()));
        for (int i = 0; i < have.size(); ++i) {
            const QJsonObject w = want.at(i).toObject();
            QCOMPARE(have[i].id, w.value(QStringLiteral("name")).toString());
            QCOMPARE(have[i].group, w.value(QStringLiteral("group")).toInt());
            QCOMPARE(have[i].program, w.value(QStringLiteral("program")).toInt());
            QCOMPARE(have[i].programs, ints(w.value(QStringLiteral("programs"))));
        }
        QCOMPARE(instrumentLabel(QStringLiteral("soprano_and_alto_sax")), QStringLiteral("Soprano and alto sax"));
        QCOMPARE(instrumentIdForProgram(24, false), QStringLiteral("acoustic_guitar"));
        QCOMPARE(instrumentIdForProgram(0, true), QStringLiteral("drums"));
        QCOMPARE(instrumentIdForProgram(25, false), QString());  // not a group's own program
    }

    void forbiddenTokensOfAList() {
        const QJsonArray cases = _golden.value(QStringLiteral("forbidden")).toArray();
        QVERIFY(cases.size() >= 5);
        for (const QJsonValue &c : cases) {
            QStringList names;
            for (const QJsonValue &n : c.toObject().value(QStringLiteral("names")).toArray()) names << n.toString();
            QCOMPARE(forbiddenTokens(names), ints(c.toObject().value(QStringLiteral("tokens"))));
            QCOMPARE(groupsOf(names), ints(c.toObject().value(QStringLiteral("groups"))));
        }
        // an unknown name allows nothing more
        QCOMPARE(forbiddenTokens({QStringLiteral("kazoo")}).size(), 130 + 128);
    }

    void tiePrologues() {
        const QJsonArray cases = _golden.value(QStringLiteral("tie_sections")).toArray();
        QVERIFY(cases.size() >= 10);
        for (const QJsonValue &c : cases)
            QCOMPARE(tieSection(keys(c.toObject().value(QStringLiteral("keys")))),
                     ints(c.toObject().value(QStringLiteral("tokens"))));
        QCOMPARE(tieSection({}), QList<int>{kTie});
    }

    void streams_data() {
        QTest::addColumn<QJsonObject>("stream");
        for (const QJsonValue &s : _golden.value(QStringLiteral("streams")).toArray())
            QTest::newRow(qPrintable(s.toObject().value(QStringLiteral("name")).toString())) << s.toObject();
    }

    void streams() {
        QFETCH(QJsonObject, stream);
        const QJsonArray chunks = stream.value(QStringLiteral("chunks")).toArray();
        const QJsonArray wantOpen = stream.value(QStringLiteral("open_before")).toArray();
        const QJsonArray wantPrompts = stream.value(QStringLiteral("prompts")).toArray();
        OpenNoteTracker tracker;
        NoteAssembler assembler;
        QList<Action> all;
        for (int i = 0; i < chunks.size(); ++i) {
            const QJsonObject chunk = chunks.at(i).toObject();
            const QJsonValue next = chunk.value(QStringLiteral("next"));
            QList<Action> actions;
            tracker.beginChunk(chunk.value(QStringLiteral("seek")).toDouble(), next.isNull() ? -1.0 : next.toDouble(),
                               &actions);
            QCOMPARE(tracker.openKeys(), keys(wantOpen.at(i)));
            // the forced start of every chunk but the first
            if (i > 0) QCOMPARE(tieSection(tracker.openKeys()), ints(wantPrompts.at(i)));
            for (int token : ints(chunk.value(QStringLiteral("tokens")))) tracker.feed(token, &actions);
            assembler.take(actions);
            all += actions;
        }
        QList<Action> tail;
        tracker.finish(&tail);
        assembler.take(tail);
        all += tail;
        QVERIFY(tracker.openKeys().isEmpty());

        const QJsonArray wantActions = stream.value(QStringLiteral("actions")).toArray();
        QCOMPARE(int(all.size()), int(wantActions.size()));
        for (int i = 0; i < all.size(); ++i) {
            const QJsonArray w = wantActions.at(i).toArray();
            const QString kind = all[i].kind == Action::Start ? QStringLiteral("start")
                                 : all[i].kind == Action::End ? QStringLiteral("end") : QStringLiteral("drum");
            QCOMPARE(kind, w.at(0).toString());
            QCOMPARE(all[i].program, w.at(1).toInt());
            QCOMPARE(all[i].pitch, w.at(2).toInt());
            QCOMPARE(all[i].time, w.at(3).toDouble());  // exact: ticks / 100
        }

        const QJsonArray wantNotes = stream.value(QStringLiteral("notes")).toArray();
        const QList<Note> notes = assembler.notes();
        QCOMPARE(int(notes.size()), int(wantNotes.size()));
        for (int i = 0; i < notes.size(); ++i) {
            const QJsonArray w = wantNotes.at(i).toArray();
            QCOMPARE(int(notes[i].drum), w.at(0).toInt());
            QCOMPARE(notes[i].program, w.at(1).toInt());
            QCOMPARE(notes[i].pitch, w.at(2).toInt());
            QCOMPARE(notes[i].onset, w.at(3).toDouble());
            QCOMPARE(notes[i].offset, w.at(4).toDouble());
        }
    }

    void resampler() {
        const QJsonArray cases = load(QStringLiteral("resample.json")).value(QStringLiteral("cases")).toArray();
        QVERIFY(cases.size() >= 7);
        for (const QJsonValue &c : cases) {
            const int rate = c.toObject().value(QStringLiteral("rate")).toInt();
            std::vector<float> in, want;
            for (const QJsonValue &v : c.toObject().value(QStringLiteral("input")).toArray()) in.push_back(float(v.toDouble()));
            for (const QJsonValue &v : c.toObject().value(QStringLiteral("output")).toArray())
                want.push_back(float(v.toDouble()));
            const std::vector<float> got = AudioResample::resample(in, rate, 16000);
            QCOMPARE(int(got.size()), int(want.size()));
            double worst = 0.0;
            for (size_t i = 0; i < got.size(); ++i) worst = std::max(worst, double(std::fabs(got[i] - want[i])));
            QVERIFY2(worst < 2e-5, qPrintable(QStringLiteral("%1 Hz: off by %2").arg(rate).arg(worst)));
        }
        // the same rate is a copy; a cancelled run returns nothing
        const std::vector<float> same{0.1f, -0.2f, 0.3f};
        QCOMPARE(AudioResample::resample(same, 16000, 16000) == same, true);
        const std::vector<float> longer(48000, 0.25f);
        QVERIFY(AudioResample::resample(longer, 48000, 16000, [](double) { return false; }).empty());
        // a constant stays a constant (the kernels are normalised), the edges included
        const std::vector<float> flat = AudioResample::resample(longer, 48000, 16000);
        QCOMPARE(int(flat.size()), 16000);
        for (float v : flat) QVERIFY(std::fabs(v - 0.25f) < 1e-6f);
    }

    void generatorHelpers() {
        // the class table: the data-set's "none" row, then row offset + group + 2 per
        // instrument (the original's class conditioner), or the instruments' "none" row
        QCOMPARE(MuScriptorGenerator::conditioningRows({}, 1, 5, 6), (std::vector<qint64>{1, 6}));
        QCOMPARE(MuScriptorGenerator::conditioningRows({9, 11, 36}, 1, 5, 6), (std::vector<qint64>{1, 16, 18, 43}));
        const float logits[5] = {0.1f, 2.0f, 5.0f, 5.0f, -1.0f};
        QCOMPARE(MuScriptorGenerator::pick(logits, 5, {}), 2);  // the first of equals
        QCOMPARE(MuScriptorGenerator::pick(logits, 5, {0, 0, 1, 0, 0}), 3);
        QCOMPARE(MuScriptorGenerator::pick(logits, 5, {0, 0, 1, 1, 0}), 1);
        QCOMPARE(MuScriptorGenerator::pick(logits, 5, {1, 1, 1, 1, 1}), kEos);  // nothing allowed: the chunk ends
        bool invalid = true;
        QCOMPARE(MuScriptorGenerator::pick(logits, 5, {1, 1, 1, 1, 1}, &invalid), kEos);
        QVERIFY(!invalid);   // forbidden, not broken
        // a logit that is not a number is passed over; with none left the chunk ends and
        // says why - padding picked again and again would run to the token limit
        const float someNaN[5] = {std::nanf(""), 2.0f, std::nanf(""), 3.0f, -1.0f};
        QCOMPARE(MuScriptorGenerator::pick(someNaN, 5, {}, &invalid), 3);
        QVERIFY(!invalid);
        const float allNaN[5] = {std::nanf(""), std::nanf(""), std::nanf(""), std::nanf(""), std::nanf("")};
        QCOMPARE(MuScriptorGenerator::pick(allNaN, 5, {}), kEos);
        QCOMPARE(MuScriptorGenerator::pick(allNaN, 5, {}, &invalid), kEos);
        QVERIFY(invalid);
        // the numbers of a muscriptor.json the loop divides by and sizes its buffers with
        QVERIFY(MuScriptorGenerator::configError(80000, 501, 2000, 2560).isEmpty());
        QVERIFY(!MuScriptorGenerator::configError(0, 501, 2000, 2560).isEmpty());
        QVERIFY(!MuScriptorGenerator::configError(80000, 0, 2000, 2560).isEmpty());
        QVERIFY(!MuScriptorGenerator::configError(80000, 501, 0, 2560).isEmpty());
        QVERIFY(!MuScriptorGenerator::configError(80000, 501, 2000, 2400).isEmpty());   // no room for both
        QCOMPARE(MuScriptorGenerator::chunkCount(0, 80000), 0);
        QCOMPARE(MuScriptorGenerator::chunkCount(1, 80000), 1);
        QCOMPARE(MuScriptorGenerator::chunkCount(80000, 80000), 1);
        QCOMPARE(MuScriptorGenerator::chunkCount(80001, 80000), 2);
        QVERIFY(!MuScriptorGenerator::isModelFolder(QString()));
        QVERIFY(!MuScriptorGenerator::isModelFolder(QStringLiteral(MUSCRIPTOR_GOLDEN_DIR)));
        // (what load() and transcribe() refuse is tested where ONNX Runtime is
        // linked: test_muscriptor_native)
    }

    void notesStillSoundingEndWithTheAudio() {
        // a chord held from the first chunk into the last, the audio ending while it sounds
        const auto read = [](double endSeconds) {
            OpenNoteTracker tracker;
            NoteAssembler assembler;
            QList<Action> actions;
            tracker.beginChunk(0.0, 5.0, &actions);
            for (int t : {kTie, tokenOf(Type::Shift, 50), tokenOf(Type::Program, 0), tokenOf(Type::Velocity, 1),
                          tokenOf(Type::Pitch, 60), tokenOf(Type::Pitch, 64)})
                tracker.feed(t, &actions);
            tracker.beginChunk(5.0, -1.0, &actions);
            for (int t : tieSection(tracker.openKeys())) tracker.feed(t, &actions);   // still sounding
            // and a note that begins 10 ms before the end
            for (int t : {tokenOf(Type::Shift, 249), tokenOf(Type::Velocity, 1), tokenOf(Type::Pitch, 67)})
                tracker.feed(t, &actions);
            QList<Action> tail;
            tracker.finish(&tail, endSeconds);
            actions += tail;
            assembler.take(actions);
            return assembler.notes();
        };
        // where the audio ends - the late one still gets the shortest length
        QList<Note> notes = read(7.5);
        QCOMPARE(int(notes.size()), 3);
        QCOMPARE(notes[0].onset, 0.5);
        QCOMPARE(notes[0].offset, 7.5);
        QCOMPARE(notes[1].offset, 7.5);
        QCOMPARE(notes[2].onset, 7.49);
        QCOMPARE(notes[2].offset, 7.5);
        QVERIFY(qAbs(read(7.495)[2].offset - (7.49 + kMinNoteSeconds)) < 1e-9);
        // without an end: the original's 10 ms after the start (the golden streams)
        notes = read(-1.0);
        QVERIFY(qAbs(notes[0].offset - 0.51) < 1e-9);
    }

    void drumProgramNotesAreDrumNotes() {
        // a pitched note the model wrote on the drum "program" joins the drums: no
        // minimum length is forced on it and it is trimmed against real hits of that drum
        NoteAssembler assembler;
        assembler.take({{Action::Start, kDrumProgram, 38, 1.0}, {Action::End, kDrumProgram, 38, 1.0},
                        {Action::Start, kDrumProgram, 36, 2.0}, {Action::Drum, kDrumProgram, 36, 2.5},
                        {Action::End, kDrumProgram, 36, 3.0},   {Action::Start, 96, 60, 4.0},
                        {Action::End, 96, 60, 4.0}});
        const QList<Note> notes = assembler.notes();
        QCOMPARE(int(notes.size()), 3);
        QVERIFY(notes[0].drum);          // the long one, cut where the hit comes
        QCOMPARE(notes[0].pitch, 36);
        QCOMPARE(notes[0].offset, 2.5);
        QVERIFY(notes[1].drum);          // the hit
        QCOMPARE(notes[1].onset, 2.5);
        QVERIFY(!notes[2].drum);         // program 96 stays pitched and gets its 10 ms
        QCOMPARE(notes[2].program, 96);
        QCOMPARE(notes[2].offset, 4.0 + kMinNoteSeconds);
        // (the zero-length drum-program note at 1.0 s is gone, as in the original)
    }

    void midiWriter() {
        // guitar first, then drums, then piano; a repeated guitar note; two hits of one
        // drum closer than a drum's written length
        const QList<Note> notes = {
            {false, 24, 40, 0.5, 1.0}, {true, kDrumProgram, 36, 0.5, 0.51}, {true, kDrumProgram, 36, 0.52, 0.53},
            {false, 0, 60, 1.0, 2.25},  {false, 24, 40, 1.0, 1.5},          {false, 25, 41, 3.0, 3.004},
        };
        TranscribeMidi::Options options;
        options.title = QStringLiteral("Song ä");
        const QList<TranscribeMidi::Track> layout = TranscribeMidi::layout(notes);
        QCOMPARE(int(layout.size()), 4);
        QCOMPARE(layout[0].name, QStringLiteral("Acoustic guitar"));
        QCOMPARE(layout[0].channel, 0);
        QCOMPARE(layout[0].notes, 2);
        QCOMPARE(layout[1].name, QStringLiteral("Drums"));
        QCOMPARE(layout[1].channel, 9);
        QVERIFY(layout[1].drums);
        QCOMPARE(layout[2].name, QStringLiteral("Acoustic piano"));
        QCOMPARE(layout[2].channel, 1);
        QCOMPARE(layout[3].name, QStringLiteral("Program 25"));  // not a group's own program
        QCOMPARE(layout[3].program, 25);

        int division = 0, format = 0;
        const QList<QList<ParsedEvent>> tracks = parse(TranscribeMidi::write(notes, options), &division, &format);
        QCOMPARE(format, 1);
        QCOMPARE(division, 480);
        QCOMPARE(int(tracks.size()), 5);
        // the conductor: name, 4/4, 120 BPM, end
        QCOMPARE(tracks[0][0].a, 0x03);
        QCOMPARE(QString::fromUtf8(tracks[0][0].data), options.title);
        QCOMPARE(tracks[0][1].a, 0x58);
        QCOMPARE(tracks[0][1].data, QByteArray::fromHex("04021808"));
        QCOMPARE(tracks[0][2].a, 0x51);
        QCOMPARE(int(be(tracks[0][2].data, 0, 3)), 500000);
        QCOMPARE(tracks[0].last().a, 0x2F);
        // the guitar: name, program 24 on channel 1, a second at 120 BPM = 960 ticks
        const QList<ParsedEvent> &guitar = tracks[1];
        QCOMPARE(QString::fromUtf8(guitar[0].data), QStringLiteral("Acoustic guitar"));
        QCOMPARE(guitar[1].status, 0xC0);
        QCOMPARE(guitar[1].a, 24);
        QCOMPARE(guitar[2].status, 0x90);
        QCOMPARE(guitar[2].tick, 480);
        QCOMPARE(guitar[2].a, 40);
        QCOMPARE(guitar[2].b, 100);
        // the first note ends on the tick the second starts: the note-off comes first
        QCOMPARE(guitar[3].status, 0x80);
        QCOMPARE(guitar[3].tick, 960);
        QCOMPARE(guitar[4].status, 0x90);
        QCOMPARE(guitar[4].tick, 960);
        QCOMPARE(guitar[5].tick, 1440);
        // the drums: channel 10, no program change, the first hit cut by the second
        const QList<ParsedEvent> &drums = tracks[2];
        QCOMPARE(drums[1].status, 0x99);
        QCOMPARE(drums[1].tick, 480);
        QCOMPARE(drums[2].status, 0x89);
        QCOMPARE(drums[2].tick, 499);
        QCOMPARE(drums[3].status, 0x99);
        QCOMPARE(drums[3].tick, 499);
        QCOMPARE(drums[4].tick, 499 + 60);  // a 32nd note
        // a note shorter than a tick still gets one
        const QList<ParsedEvent> &other = tracks[4];
        QCOMPARE(other[2].tick, 2880);
        QCOMPARE(other[3].tick, 2884);
        QCOMPARE(TranscribeMidi::tickOf(1.0, options), 960);
        // a time signature given for a file without a beat grid: its bars get that length
        TranscribeMidi::Options waltz = options;
        waltz.beatsPerBar = 3;
        const QList<QList<ParsedEvent>> threeFour = parse(TranscribeMidi::write(notes, waltz), &division, &format);
        QCOMPARE(threeFour[0][1].a, 0x58);
        QCOMPARE(threeFour[0][1].data, QByteArray::fromHex("03021808"));
        options.bpm = 90.0;
        QCOMPARE(TranscribeMidi::tickOf(1.0, options), 720);

        // more pitched instruments than channels: the fourteen with the most notes keep their
        // own, the others share one track - one program on one channel, no clashing program
        // changes of several tracks on the last channel
        QList<Note> many;
        for (const Instrument &i : instruments())
            many.append({i.program == kDrumProgram, i.program, 60, 0.0, 1.0});
        const int lastPitched = instruments()[instruments().size() - 2].program;
        many.append({false, lastPitched, 62, 1.0, 2.0});   // the last one to play has the most notes
        const QList<TranscribeMidi::Track> wide = TranscribeMidi::layout(many);
        QCOMPARE(int(wide.size()), 16);   // 14 of their own + the shared one + the drums
        QCOMPARE(wide[8].channel, 8);
        QCOMPARE(wide[9].channel, 10);  // 9 is the drums'
        QCOMPARE(wide[12].channel, 13);
        QVERIFY(wide[12].programs.isEmpty());
        // the 14th to play is the first of the twenty with the fewest notes: the shared track
        QCOMPARE(wide[13].name, TranscribeMidi::sharedTrackName());
        QCOMPARE(wide[13].channel, 14);
        QCOMPARE(int(wide[13].programs.size()), 20);
        QCOMPARE(wide[13].notes, 20);
        QCOMPARE(wide[13].program, wide[13].programs.first());
        // the one with the most notes keeps a track of its own, though it plays last
        QCOMPARE(wide[14].program, lastPitched);
        QCOMPARE(wide[14].channel, 15);
        QCOMPARE(wide[14].notes, 2);
        QVERIFY(wide[14].programs.isEmpty());
        QCOMPARE(wide.last().channel, 9);
        // the file: one program change per channel - none that another track overrides
        int wideDivision = 0, wideFormat = 0;
        const QList<QList<ParsedEvent>> wideTracks = parse(TranscribeMidi::write(many, options), &wideDivision, &wideFormat);
        QCOMPARE(int(wideTracks.size()), 17);
        QList<int> changes(16, 0);
        for (const QList<ParsedEvent> &track : wideTracks)
            for (const ParsedEvent &e : track)
                if ((e.status & 0xF0) == 0xC0) ++changes[e.status & 0x0F];
        for (int channel = 0; channel < 16; ++channel) QVERIFY2(changes[channel] <= 1, qPrintable(QString::number(channel)));
        QVERIFY(TranscribeMidi::write({}, options).startsWith("MThd"));
    }

    void unsureNotesAreQuieter() {
        TranscribeMidi::Options options;
        // nothing merged: one velocity, whatever a note says
        QCOMPARE(TranscribeMidi::velocityFor(0, options), 100);
        QCOMPARE(TranscribeMidi::velocityFor(1, options), 100);
        options.readings = 3;
        QCOMPARE(TranscribeMidi::velocityFor(3, options), 100);
        QCOMPARE(TranscribeMidi::velocityFor(2, options), 70);
        QCOMPARE(TranscribeMidi::velocityFor(1, options), 40);
        QCOMPARE(TranscribeMidi::velocityFor(0, options), 100);   // a note that was not counted
        QCOMPARE(TranscribeMidi::velocityFor(5, options), 100);
        options.readings = 4;
        QCOMPARE(TranscribeMidi::velocityFor(3, options), 80);
        QCOMPARE(TranscribeMidi::velocityFor(2, options), 60);
        options.readings = 2;
        options.velocity = 90;
        QCOMPARE(TranscribeMidi::velocityFor(1, options), 36);
        QCOMPARE(TranscribeMidi::velocityFor(2, options), 90);

        // both writers carry it into the file
        options.readings = 3;
        options.velocity = 100;
        Note sure{false, 0, 60, 0.0, 0.5};
        sure.votes = 3;
        Note unsure{false, 0, 64, 1.0, 1.5};
        unsure.votes = 2;
        int division = 0, format = 0;
        QList<QList<ParsedEvent>> tracks = parse(TranscribeMidi::write({sure, unsure}, options), &division, &format);
        QCOMPARE(int(tracks.size()), 2);
        QCOMPARE(tracks[1][2].status, 0x90);
        QCOMPARE(tracks[1][2].b, 100);
        QCOMPARE(tracks[1][4].status, 0x90);
        QCOMPARE(tracks[1][4].a, 64);
        QCOMPARE(tracks[1][4].b, 70);
        const TranscribeMidi::Timed timed = TranscribeMidi::layoutTimed({sure, unsure}, nullptr, BeatGrid::Options());
        QCOMPARE(timed.notes[0].votes, 3);
        QCOMPARE(timed.notes[1].votes, 2);
        tracks = parse(TranscribeMidi::writeTimed(timed, options), &division, &format);
        QCOMPARE(tracks[1][2].b, 100);
        QCOMPARE(tracks[1][4].b, 70);
    }

    void instrumentsOfAFreeReading() {
        // four of the model's groups by their own programs (whatever those are)
        QList<Instrument> groups;
        for (const Instrument &i : instruments())
            if (i.program != kDrumProgram && groups.size() < 4) groups << i;
        QCOMPARE(int(groups.size()), 4);
        // 100 pitched notes: 60 of the first, 30 of the second, 9 of the third, 1 of the fourth
        // (a stray), and 12 drum hits
        QList<Note> notes;
        for (int i = 0; i < 60; ++i) notes.append({false, groups[0].program, 60, double(i), i + 0.5});
        for (int i = 0; i < 30; ++i) notes.append({false, groups[1].program, 40, double(i), i + 0.5});
        for (int i = 0; i < 9; ++i) notes.append({false, groups[2].program, 72, double(i), i + 0.5});
        notes.append({false, groups[3].program, 80, 1.0, 1.5});
        for (int i = 0; i < 12; ++i) notes.append({true, kDrumProgram, 36, double(i), double(i)});
        // most notes first, drums last; the single stray note is under 2 %
        QCOMPARE(foundInstruments(notes), (QStringList{groups[0].id, groups[1].id, groups[2].id, QStringLiteral("drums")}));
        // the share decides: at 10 % the third (9 of 100) goes, at 0.5 % the stray stays
        QCOMPARE(foundInstruments(notes, 0.10), (QStringList{groups[0].id, groups[1].id, QStringLiteral("drums")}));
        QVERIFY(foundInstruments(notes, 0.005).contains(groups[3].id));
        // drums count against all notes: 12 of 112 stays at 10 %, not at 11 %
        QVERIFY(!foundInstruments(notes, 0.11).contains(QStringLiteral("drums")));
        // the list can be given to the model as it is
        QCOMPARE(int(groupsOf(foundInstruments(notes)).size()), 4);
        // what a reading limited to the found ones could have written: the stray is gone, the rest stays
        const QList<Note> kept = onlyInstruments(notes, foundInstruments(notes));
        QCOMPARE(int(kept.size()), 111);
        for (const Note &n : kept) QVERIFY(n.drum || n.program != groups[3].program);
        // no drums listed: no drum hit; drums alone: only the hits; an empty list keeps everything
        QCOMPARE(int(onlyInstruments(notes, {groups[0].id}).size()), 60);
        QCOMPARE(int(onlyInstruments(notes, {QStringLiteral("drums")}).size()), 12);
        QCOMPARE(int(onlyInstruments(notes, {}).size()), int(notes.size()));
        // a program that is no group's own is nobody's
        int nobody = -1;
        for (int program = 0; program < 128 && nobody < 0; ++program)
            if (instrumentIdForProgram(program, false).isEmpty()) nobody = program;
        if (nobody >= 0) {
            QList<Note> odd;
            for (int i = 0; i < 10; ++i) odd.append({false, nobody, 60, double(i), i + 0.5});
            QVERIFY(foundInstruments(odd).isEmpty());
        }
        QVERIFY(foundInstruments({}).isEmpty());
        // drums alone
        QCOMPARE(foundInstruments({{true, kDrumProgram, 36, 0.0, 0.0}}), QStringList{QStringLiteral("drums")});
        // an instrument's share is of the pitched notes: one note among 99 drum hits is all of them
        QList<Note> mostlyDrums = {{false, groups[0].program, 60, 0.0, 0.5}};
        for (int i = 0; i < 99; ++i) mostlyDrums.append({true, kDrumProgram, 36, double(i), double(i)});
        QCOMPARE(foundInstruments(mostlyDrums), (QStringList{groups[0].id, QStringLiteral("drums")}));
    }

    void shiftedReadingsComeBack() {
        // 2.5 s of silence went in front: a note at 3.0 s there is at 0.5 s of the recording
        const QList<Note> back = shiftedBack({{false, 0, 60, 3.0, 3.5},    // plain
                                              {false, 0, 62, 2.0, 2.4},    // all of it in the silence: gone
                                              {false, 0, 64, 2.25, 2.75},  // begins in the silence: from 0
                                              {true, kDrumProgram, 36, 2.5, 2.5}},  // a hit at the very start: ends at 0, gone
                                             2.5);
        QCOMPARE(int(back.size()), 2);
        QCOMPARE(back[0].pitch, 60);
        QCOMPARE(back[0].onset, 0.5);
        QCOMPARE(back[0].offset, 1.0);
        QCOMPARE(back[1].pitch, 64);
        QCOMPARE(back[1].onset, 0.0);
        QCOMPARE(back[1].offset, 0.25);
    }

    void readingsMerged() {
        const auto note = [](int program, int pitch, double on, double off) { return Note{false, program, pitch, on, off}; };
        const auto hit = [](int pitch, double at) { return Note{true, kDrumProgram, pitch, at, at + 0.05}; };

        // one reading: as it is, nothing counted
        const QList<Note> alone = mergeReadings({{note(0, 60, 1.0, 2.0)}}, 3);
        QCOMPARE(int(alone.size()), 1);
        QCOMPARE(alone[0].votes, 0);
        QVERIFY(mergeReadings({}, 1).isEmpty());

        // three readings of one note: the median start and end, three votes
        const QList<QList<Note>> three = {{note(0, 60, 1.00, 2.00), note(0, 72, 5.0, 6.0)},
                                          {note(0, 60, 1.04, 2.30)},
                                          {note(0, 60, 1.01, 2.10)}};
        for (int need : {1, 2, 3}) {
            const QList<Note> m = mergeReadings(three, need);
            QCOMPARE(int(m.size()), need == 1 ? 2 : 1);   // the note only one reading has stays at "1 of 3" alone
            QCOMPARE(m[0].pitch, 60);
            QCOMPARE(m[0].onset, 1.01);
            QCOMPARE(m[0].offset, 2.10);
            QCOMPARE(m[0].votes, 3);
            if (need == 1) QCOMPARE(m[1].votes, 1);
        }

        // two readings: the middle between them
        const QList<Note> two = mergeReadings({{note(0, 60, 1.00, 2.00)}, {note(0, 60, 1.04, 2.02)}}, 2);
        QCOMPARE(int(two.size()), 1);
        QCOMPARE(two[0].onset, 1.02);
        QCOMPARE(two[0].offset, 2.01);

        // further apart than the window: two notes, each heard once
        QVERIFY(mergeReadings({{note(0, 60, 1.00, 1.5)}, {note(0, 60, 1.06, 1.5)}}, 2).isEmpty());
        QCOMPARE(int(mergeReadings({{note(0, 60, 1.00, 1.5)}, {note(0, 60, 1.06, 1.5)}}, 1).size()), 2);
        QCOMPARE(int(mergeReadings({{note(0, 60, 1.00, 1.5)}, {note(0, 60, 1.06, 1.5)}}, 2, 0.1).size()), 1);

        // a reading counts once per note: its quick repeat is a note of its own
        const QList<Note> repeat = mergeReadings({{note(0, 60, 1.00, 1.02), note(0, 60, 1.03, 1.5)},
                                                  {note(0, 60, 1.01, 1.5)}}, 1);
        QCOMPARE(int(repeat.size()), 2);
        QCOMPARE(repeat[0].votes, 2);
        QCOMPARE(repeat[1].votes, 1);
        QCOMPARE(repeat[1].onset, 1.03);

        // the readings disagree about the instrument: one note, the majority's instrument
        const QList<Note> majority = mergeReadings({{note(40, 72, 1.0, 2.0)}, {note(73, 72, 1.0, 2.0)},
                                                    {note(73, 72, 1.02, 2.0)}}, 3);
        QCOMPARE(int(majority.size()), 1);
        QCOMPARE(majority[0].program, 73);
        QCOMPARE(majority[0].votes, 3);
        // even: the earliest reading's
        const QList<Note> even = mergeReadings({{note(73, 72, 1.0, 2.0)}, {note(40, 72, 1.0, 2.0)}}, 2);
        QCOMPARE(int(even.size()), 1);
        QCOMPARE(even[0].program, 73);

        // two instruments in unison stay two notes when the readings agree on both
        const QList<Note> unison = mergeReadings({{note(40, 72, 1.0, 2.0), note(73, 72, 1.0, 2.0)},
                                                  {note(40, 72, 1.01, 2.0), note(73, 72, 1.01, 2.0)}}, 2);
        QCOMPARE(int(unison.size()), 2);
        QVERIFY(unison[0].program != unison[1].program);
        QCOMPARE(unison[0].votes, 2);
        QCOMPARE(unison[1].votes, 2);
        // ... also when a third reading heard neither: no reading is counted twice for one note
        const QList<Note> unisonOfTwo = mergeReadings({{note(40, 72, 1.0, 2.0), note(73, 72, 1.0, 2.0)},
                                                       {note(40, 72, 1.01, 2.0), note(73, 72, 1.01, 2.0)},
                                                       {note(0, 50, 9.0, 9.5)}}, 2);
        QCOMPARE(int(unisonOfTwo.size()), 2);
        QCOMPARE(unisonOfTwo[0].votes, 2);
        QCOMPARE(unisonOfTwo[1].votes, 2);

        // a drum and a pitched note of the same number have nothing to do with each other;
        // other pitches neither
        const QList<Note> kinds = mergeReadings({{hit(38, 1.0), note(0, 60, 3.0, 4.0)},
                                                 {note(0, 38, 1.0, 1.5), note(0, 61, 3.0, 4.0)}}, 2);
        QVERIFY(kinds.isEmpty());
        const QList<Note> drums = mergeReadings({{hit(38, 1.0)}, {hit(38, 1.03)}}, 2);
        QCOMPARE(int(drums.size()), 1);
        QVERIFY(drums[0].drum);
        QCOMPARE(drums[0].votes, 2);

        // drum hits can be asked less than notes: the hit one reading heard stays, the note does not
        const QList<QList<Note>> mixed = {{hit(36, 1.0), note(0, 60, 1.0, 2.0), hit(38, 2.0)}, {hit(38, 2.01)}, {}};
        QCOMPARE(int(mergeReadings(mixed, 2).size()), 1);            // the snare two readings have
        const QList<Note> split = mergeReadings(mixed, 2, 0.05, 1);
        QCOMPARE(int(split.size()), 2);
        QVERIFY(split[0].drum && split[0].pitch == 36 && split[0].votes == 1);
        QVERIFY(split[1].drum && split[1].pitch == 38 && split[1].votes == 2);
        QCOMPARE(int(mergeReadings(mixed, 1, 0.05, 2).size()), 2);   // the other way round: the note and the snare
        QVERIFY(!mergeReadings(mixed, 1, 0.05, 2)[0].drum);

        // sorted by onset, and a pitch never overlaps itself afterwards
        const QList<Note> sorted = mergeReadings({{note(0, 60, 2.0, 3.0), note(0, 60, 1.0, 2.2)},
                                                  {note(0, 60, 2.0, 3.0), note(0, 60, 1.0, 2.2)}}, 2);
        QCOMPARE(int(sorted.size()), 2);
        QCOMPARE(sorted[0].onset, 1.0);
        QCOMPARE(sorted[0].offset, 2.0);
        QCOMPARE(sorted[1].onset, 2.0);
    }

    void documentAgainstReadings() {
        using TranscribeCompare::DocumentNote;
        const auto note = [](int pitch, double on) { return Note{false, 0, pitch, on, on + 0.4}; };
        const auto hit = [](int pitch, double at) { return Note{true, kDrumProgram, pitch, at, at + 0.05}; };
        const QList<DocumentNote> document = {{false, 60, 1.0},    // every reading has it
                                              {false, 62, 2.0},    // one reading has it
                                              {false, 64, 3.0},    // none
                                              {true, 36, 1.0}};    // a drum hit one reading has
        const QList<QList<Note>> readings = {{note(60, 1.02), note(62, 2.05), note(67, 5.0), hit(36, 1.0)},
                                             {note(60, 1.0), note(67, 5.01)},
                                             {note(60, 0.98), note(62, 2.2), note(69, 7.0)}};
        TranscribeCompare::Options options;
        TranscribeCompare::Result r = TranscribeCompare::compare(document, readings, options);
        QCOMPARE(r.readings, 3);
        QCOMPARE(r.heardBy, (QList<int>{3, 1, 0, 1}));
        // what the readings heard and the document lacks, by onset, with their votes
        QCOMPARE(int(r.missing.size()), 3);
        QCOMPARE(r.missing[0].pitch, 62);     // the D a reading heard 200 ms late: too far to be the document's
        QCOMPARE(r.missing[0].votes, 1);
        QCOMPARE(r.missing[1].pitch, 67);
        QCOMPARE(r.missing[1].votes, 2);
        QCOMPARE(r.missing[2].pitch, 69);
        QCOMPARE(r.missing[2].votes, 1);

        // the tolerance decides: with 250 ms the late D is the document's (two readings then)
        options.tolerance = 0.25;
        r = TranscribeCompare::compare(document, readings, options);
        QCOMPARE(r.heardBy[1], 2);            // both readings that have a D near count, 150 ms apart as they are
        QCOMPARE(int(r.missing.size()), 2);
        options.tolerance = 0.01;
        r = TranscribeCompare::compare(document, readings, options);
        QCOMPARE(r.heardBy[1], 0);            // 50 ms off is too far now
        QCOMPARE(r.heardBy[0], 1);            // ... and so are 20 ms: only the reading that has the C on the spot

        // another octave counts only when asked for, and never between drums and pitches
        const QList<DocumentNote> low = {{false, 48, 1.0}, {true, 60, 1.0}, {false, 36, 1.0}, {true, 48, 1.0}};
        options = TranscribeCompare::Options();
        r = TranscribeCompare::compare(low, readings, options);
        QCOMPARE(r.heardBy, (QList<int>{0, 0, 0, 0}));
        options.anyOctave = true;
        r = TranscribeCompare::compare(low, readings, options);
        QCOMPARE(r.heardBy, (QList<int>{3, 0, 3, 0}));   // C3 and C2 are the readings' C4; drum 60 and 48 are not drum 36
        // ... and a C in the document covers the C the readings heard
        QVERIFY(std::none_of(r.missing.begin(), r.missing.end(), [](const Note &n) { return !n.drum && n.pitch == 60; }));
        QVERIFY(std::any_of(r.missing.begin(), r.missing.end(), [](const Note &n) { return n.drum && n.pitch == 36; }));

        // two heard notes in reach of one written note: the better attested one counts,
        // whichever comes first - and a heard note is not "there" because the document
        // has that pitch somewhere later
        const QList<QList<Note>> twice = {{note(60, 9.95), note(60, 10.06), note(67, 5.0)},
                                          {note(60, 9.95), note(67, 5.0)},
                                          {note(60, 9.96)}};
        r = TranscribeCompare::compare({{false, 60, 10.0}, {false, 67, 9.0}}, twice, TranscribeCompare::Options());
        QCOMPARE(r.heardBy, (QList<int>{3, 0}));
        // paired one to one, the written C stands for one C of the first reading (the
        // nearer, 9.95): its second C at 10.06 is a hit the document has no note for
        QCOMPARE(int(r.missing.size()), 2);
        QCOMPARE(r.missing[0].pitch, 67);
        QCOMPARE(r.missing[0].onset, 5.0);
        QCOMPARE(r.missing[0].votes, 2);
        QCOMPARE(r.missing[1].pitch, 60);
        QCOMPARE(r.missing[1].onset, 10.06);
        QCOMPARE(r.missing[1].votes, 1);
        const QList<QList<Note>> twiceLater = {{note(60, 9.94), note(60, 10.05)}, {note(60, 10.05)}, {note(60, 10.06)}};
        r = TranscribeCompare::compare({{false, 60, 10.0}}, twiceLater, TranscribeCompare::Options());
        QCOMPARE(r.heardBy, (QList<int>{3}));
        // every reading is asked by itself: three starts spread over 110 ms are three readings
        // (merged, they would be a note of one reading and a note of two)
        const QList<QList<Note>> spread = {{note(60, 9.95)}, {note(60, 10.02)}, {note(60, 10.06)}};
        r = TranscribeCompare::compare({{false, 60, 10.0}}, spread, TranscribeCompare::Options());
        QCOMPARE(r.heardBy, (QList<int>{3}));
        QVERIFY(r.missing.isEmpty());
        // a reading counts once, however often it has the pitch nearby
        r = TranscribeCompare::compare({{false, 60, 10.0}}, {{note(60, 9.95), note(60, 10.06)}, {}}, TranscribeCompare::Options());
        QCOMPARE(r.heardBy, (QList<int>{1}));

        // one reading: has it or has it not
        r = TranscribeCompare::compare(document, {readings[0]}, TranscribeCompare::Options());
        QCOMPARE(r.heardBy, (QList<int>{1, 1, 0, 1}));
        QCOMPARE(int(r.missing.size()), 1);
        QCOMPARE(r.missing[0].votes, 1);
        // none: nothing to say
        r = TranscribeCompare::compare(document, {}, TranscribeCompare::Options());
        QCOMPARE(r.readings, 0);
        QCOMPARE(r.heardBy, (QList<int>{0, 0, 0, 0}));
        QVERIFY(r.missing.isEmpty());
    }

    void shiftBetweenDocumentAndReadings() {
        using TranscribeCompare::DocumentNote;
        QList<Note> heard;
        QList<DocumentNote> document, late;
        for (int i = 0; i < 40; ++i) {
            const int pitch = 48 + (i * 7) % 24;
            const double at = 0.37 * i + (i % 3) * 0.004;
            heard << Note{false, 0, pitch, at, at + 0.2};
            document << DocumentNote{false, pitch, at};
            late << DocumentNote{false, pitch, at + 0.95};   // written with the music 0.95 s later
        }
        TranscribeCompare::Offset offset = TranscribeCompare::likelyOffset(document, {heard, heard});
        QCOMPARE(offset.seconds, 0.0);
        QCOMPARE(offset.pairs, 40);
        QCOMPARE(offset.pairsAtZero, 40);
        offset = TranscribeCompare::likelyOffset(late, {heard, heard});
        QVERIFY(qAbs(offset.seconds - 0.95) < 0.011);
        QCOMPARE(offset.pairs, 40);
        QVERIFY(offset.pairsAtZero < 10);
        // outside the range searched: not found there
        offset = TranscribeCompare::likelyOffset(late, {heard}, 0.5);
        QVERIFY(qAbs(offset.seconds - 0.95) > 0.2);
        QVERIFY(TranscribeCompare::likelyOffset({}, {heard}).pairs == 0);
        QVERIFY(TranscribeCompare::likelyOffset(late, {}).pairs == 0);
    }

    void writerStrikesAKeyOnceATick() {
        // two hits of one drum on the same tick: one note - not a hit of a single tick
        // followed by a second one
        const QList<Note> twice = {{true, kDrumProgram, 36, 0.5, 0.51}, {true, kDrumProgram, 36, 0.5, 0.51}};
        TranscribeMidi::Options options;
        int division = 0, format = 0;
        const QList<QList<ParsedEvent>> tracks = parse(TranscribeMidi::write(twice, options), &division, &format);
        QCOMPARE(int(tracks.size()), 2);
        QList<ParsedEvent> struck;
        for (const ParsedEvent &e : tracks[1])
            if ((e.status & 0xE0) == 0x80) struck << e;   // note-ons and note-offs
        QCOMPARE(int(struck.size()), 2);
        QCOMPARE(struck[0].status, 0x99);
        QCOMPARE(struck[0].tick, 480);
        QCOMPARE(struck[1].status, 0x89);
        QCOMPARE(struck[1].tick, 480 + 60);   // a 32nd note
        // a later hit still cuts the one before
        const QList<Note> close = {{true, kDrumProgram, 36, 0.5, 0.51}, {true, kDrumProgram, 36, 0.52, 0.53}};
        int ons = 0;
        const QList<QList<ParsedEvent>> closeTracks = parse(TranscribeMidi::write(close, options), &division, &format);
        QCOMPARE(int(closeTracks.size()), 2);
        for (const ParsedEvent &e : closeTracks[1])
            if (e.status == 0x99) ++ons;
        QCOMPARE(ons, 2);
    }

    void programPastTheDrumsIsPitched() {
        // the model's program after the drum "program" (129): its notes are pitched (as
        // the notes have them), so they get a track of their own - not the drums - and,
        // having no General MIDI program, the sound of a piano
        const QList<Note> beyond = {{false, 129, 60, 0.5, 1.0}};
        const QList<TranscribeMidi::Track> layout = TranscribeMidi::layout(beyond);
        QCOMPARE(int(layout.size()), 1);
        QVERIFY(!layout[0].drums);
        QCOMPARE(layout[0].channel, 0);
        QCOMPARE(layout[0].name, QStringLiteral("Program 129"));
        TranscribeMidi::Options options;
        int division = 0, format = 0;
        const QList<QList<ParsedEvent>> tracks = parse(TranscribeMidi::write(beyond, options), &division, &format);
        QCOMPARE(int(tracks.size()), 2);
        bool programChange = false;
        for (const ParsedEvent &e : tracks[1]) {
            if (e.status == 0xC0) {
                programChange = true;
                QCOMPARE(e.a, 0);
            }
            QVERIFY(e.status == 0xFF || (e.status & 0x0F) != 9);   // nothing on the drum channel
        }
        QVERIFY(programChange);
    }

    void resamplerStopsWhileItBuildsItsFilters() {
        // rates with no large common divisor need thousands of long filters: seconds of
        // work before the first sample, which a cancel ends as well
        const std::vector<float> input(1000, 0.25f);
        QElapsedTimer timer;
        timer.start();
        QVERIFY(AudioResample::resample(input, 44101, 16000, [](double) { return false; }).empty());
        QVERIFY2(timer.elapsed() < 1000, qPrintable(QString::number(timer.elapsed())));
    }
};

QTEST_APPLESS_MAIN(TestMuScriptorTokens)
#include "test_muscriptor_tokens.moc"
