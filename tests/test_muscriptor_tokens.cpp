/*
 * test_muscriptor_tokens
 *
 * Experimental audio transcription (playground): the C++ port of MuScriptor's
 * token side and of its audio resampler against golden files made with the
 * Python original (tests/golden/muscriptor, written by
 * MidiGenerators/native/tools/make_muscriptor_golden.py).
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
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QObject>

#include <cmath>
#include <vector>

#include "../src/generator/AudioResample.h"
#include "../src/generator/MuScriptorGenerator.h"
#include "../src/generator/MuScriptorTokens.h"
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
        QCOMPARE(MuScriptorGenerator::chunkCount(0, 80000), 0);
        QCOMPARE(MuScriptorGenerator::chunkCount(1, 80000), 1);
        QCOMPARE(MuScriptorGenerator::chunkCount(80000, 80000), 1);
        QCOMPARE(MuScriptorGenerator::chunkCount(80001, 80000), 2);
        QVERIFY(!MuScriptorGenerator::isModelFolder(QString()));
        QVERIFY(!MuScriptorGenerator::isModelFolder(QStringLiteral(MUSCRIPTOR_GOLDEN_DIR)));
        // (what load() and transcribe() refuse is tested where ONNX Runtime is
        // linked: test_muscriptor_native)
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
        options.bpm = 90.0;
        QCOMPARE(TranscribeMidi::tickOf(1.0, options), 720);

        // more pitched instruments than channels: the rest share the last one
        QList<Note> many;
        for (const Instrument &i : instruments())
            many.append({i.program == kDrumProgram, i.program, 60, 0.0, 1.0});
        const QList<TranscribeMidi::Track> wide = TranscribeMidi::layout(many);
        QCOMPARE(int(wide.size()), 35);
        QCOMPARE(wide[8].channel, 8);
        QCOMPARE(wide[9].channel, 10);  // 9 is the drums'
        QCOMPARE(wide[14].channel, 15);
        QCOMPARE(wide[20].channel, 15);
        QCOMPARE(wide.last().channel, 9);
        QVERIFY(TranscribeMidi::write({}, options).startsWith("MThd"));
    }

    void monoMix() {
        const std::vector<float> stereo{1.0f, 0.0f, 0.5f, -0.5f, 0.25f, 0.75f};
        const std::vector<float> mono = AudioResample::toMono(stereo, 2);
        QCOMPARE(int(mono.size()), 3);
        QCOMPARE(mono[0], 0.5f);
        QCOMPARE(mono[1], 0.0f);
        QCOMPARE(mono[2], 0.5f);
        QCOMPARE(AudioResample::toMono(stereo, 1) == stereo, true);
    }
};

QTEST_APPLESS_MAIN(TestMuScriptorTokens)
#include "test_muscriptor_tokens.moc"
