/*
 * test_song_builder
 *
 * MidiCreator: the Song Builder's pure parts.
 *
 *  1. SongPlan::parse(): a full plan; the corrections it makes (clamped bpm,
 *     unknown meter/key/kit, band duplicates and range, instruments outside
 *     the band, repeat of an unknown section, a first section that cannot
 *     continue, numbers as text or with a fraction, every clamp said, the
 *     sections past the bar limit dropped) and the hard errors (no band, no
 *     sections); code fences and prose with braces around the JSON (the
 *     first balanced object); toJson() round trip; describe().
 *     "vary" sections (an earlier section's first bars, then new material)
 *     and the band each section plays (a variation keeps its original's;
 *     its own instruments survive toJson()). The planner's header line only
 *     from fields that were read. A continue turns into new material only
 *     when nothing sounds before it (SongBuilder::promptOutcome).
 *  2. Keys: key signatures and scales in the Space's spelling.
 *  3. defaultLength(), weirdness -> temperature/top-p/top-k, the planner
 *     messages.
 *  4. scoreVariant(): coverage, wanted instruments, drums, key - and that
 *     accuracy weighs instruments and key more; entryTick() skips a compose
 *     variant's count-in, coverage counts the bars pitched notes sound in;
 *     the continuity term (fits the song's pitch classes) - the red thread.
 *     Only what is placed is judged (the kept channels, the section's bars);
 *     doubling is a copied line, not shared harmony; a continuation's
 *     instruments are named by document channel; the event budget follows
 *     the prompt's voices and what one run of the model writes - and the
 *     density each model was measured to write (samples, moving average).
 *     A section's empty end: the next run writes exactly the missing bars
 *     (at most two runs), the gap read from the document. A run on this PC
 *     stops at the section's end plus half a bar (SongBuilder::stopQuarters).
 *     Rankings: which variant must beat which - the first section with and
 *     without a requested lead (missing and chord leads take the penalty, an
 *     accompaniment riff does not), a lead that plays only one bar, the lead
 *     program on two channels; the reference harmony normalised before
 *     weighting (blendProfiles).
 *  5. SongAssembly on real MidiFiles: the empty song (tracks, programs,
 *     tempo, meter, key), a compose variant placed by GM program and cut at
 *     the section end (also from its entry bar), a continuation into the
 *     existing tracks, a repeat with transposition (drums untouched),
 *     markers - each one undo step, a section's marker joined with its step.
 *  6. TentativePlacement, the variant a pick window puts into a document for
 *     listening: one undo step; taken back by undo (nothing left to redo, an
 *     unmodified document unmodified again) or, after anything else happened,
 *     note by note - an edit made meanwhile stays, also one made while the
 *     model was writing, and a held note the variant ended early gets its
 *     end back; an undo by hand is noticed; a document closed
 *     meanwhile; taking back per document. And the generated variant itself:
 *     read from memory and freed with its events. GrowingUndoStep: the runs
 *     that fill a section's end join its undo step, an edit in between is
 *     never swallowed.
 */

#include <QtTest/QtTest>
#include <algorithm>
#include <functional>
#include <QColor>
#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QObject>
#include <QTranslator>

#include "../src/generator/GeneratedSplice.h"
#include "../src/generator/MidiSnippet.h"
#include "../src/generator/SongAssembly.h"
#include "../src/generator/SongBuilder.h"
#include "../src/generator/SongPlan.h"
#include "../src/generator/TentativePlacement.h"
#include "support/ScramblingTranslator.h"
#include "../src/midi/MidiChannel.h"
#include "../src/midi/MidiFile.h"
#include "../src/midi/MidiTrack.h"
#include "../src/protocol/Protocol.h"
#include "../src/protocol/ProtocolStep.h"
#include "../src/tool/Selection.h"
#include "../src/MidiEvent/KeySignatureEvent.h"
#include "../src/MidiEvent/MidiEvent.h"
#include "../src/MidiEvent/NoteOnEvent.h"
#include "../src/MidiEvent/OffEvent.h"
#include "../src/MidiEvent/TempoChangeEvent.h"
#include "../src/MidiEvent/TextEvent.h"
#include "../src/MidiEvent/TimeSignatureEvent.h"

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

using MidiSnippet::RawEvent;
using SongPlan::Source;

class TestSongBuilder : public QObject {
    Q_OBJECT

private:
    static const char *pirate() {
        return R"({"title": "Rum and Thunder", "bpm": 170, "timeSignature": "4/4", "key": "Dm",
                  "band": [21, 110, 30, 34], "drumKit": "Power", "model": null,
                  "sections": [
                    {"name": "Intro", "bars": 8, "source": "compose", "instruments": [21],
                     "drums": false, "temperature": 0.9, "intent": "lonely accordion"},
                    {"name": "Verse 1", "bars": 16, "source": "continue"},
                    {"name": "Chorus", "bars": 16, "source": "compose", "instruments": [110, 30, 34],
                     "drums": true},
                    {"name": "Chorus 2", "source": "repeat", "of": "Chorus", "transpose": 2}]})";
    }
    static QByteArray note(int ch, int pitch, bool on) {
        QByteArray b;
        b.append(char((on ? 0x90 : 0x80) | ch)).append(char(pitch)).append(char(on ? 90 : 0));
        return b;
    }
    static MidiFile *load(const QByteArray &bytes) {
        const QString path = QDir::temp().filePath(
            QStringLiteral("test_song_builder_%1.mid").arg(QDateTime::currentMSecsSinceEpoch()));
        QFile file(path);
        file.open(QIODevice::WriteOnly);
        file.write(bytes);
        file.close();
        bool ok = false;
        MidiFile *f = new MidiFile(path, &ok);
        QFile::remove(path);
        return ok ? f : nullptr;
    }
    static QList<NoteOnEvent *> notesOn(MidiFile *f, int ch) {
        QList<NoteOnEvent *> out;
        QMultiMap<int, MidiEvent *> *map = f->channel(ch)->eventMap();
        for (auto it = map->begin(); it != map->end(); ++it) {
            if (auto *on = dynamic_cast<NoteOnEvent *>(it.value())) out << on;
        }
        return out;
    }
    // ---- a variant placed for listening (TentativePlacement) ----
    static constexpr int kStart = 1920;            // the range: bars 2-3
    static constexpr int kEnd = 1920 + 2 * 1920;
    struct Band {
        MidiFile *song = nullptr;
        SongAssembly::BandLayout layout;
        QHash<int, MidiTrack *> tracks;
    };
    /** The pirate song with a fiddle line (channel 1): 62 ends where the range
     *  starts, 64 and 67 are in the range, 65 comes after it. Unmodified. */
    static Band songWithFiddle() {
        Band b;
        const SongPlan::Plan p = SongPlan::parse(QString::fromUtf8(pirate()));
        b.layout = SongAssembly::layoutFor(p);
        b.song = load(SongAssembly::emptySongSmf(p, b.layout));
        if (!b.song) return b;
        b.tracks = SongAssembly::bandTracks(b.song, b.layout);
        MidiChannel *fiddle = b.song->channel(1);
        fiddle->insertNote(62, 0, 1920, 90, b.tracks.value(1), false);
        fiddle->insertNote(64, 1920, 2400, 90, b.tracks.value(1), false);
        fiddle->insertNote(67, 3000, 3300, 80, b.tracks.value(1), false);
        fiddle->insertNote(65, kEnd, kEnd + 240, 90, b.tracks.value(1), false);
        b.song->setSaved(true);
        return b;
    }
    /** A generated variant: one instrument (its channel 0) playing \a pitches,
     *  a note per quarter from its start. Program 110 is the song's fiddle. */
    static QByteArray variantSmf(const QList<int> &pitches, int program = 110) {
        QList<QList<RawEvent>> t;
        t.append(QList<RawEvent>());
        QList<RawEvent> line;
        QByteArray patch;
        patch.append(char(0xC0)).append(char(program));
        line.append({0, 0, patch});
        for (int i = 0; i < pitches.size(); ++i) {
            line.append({i * 480, 2, note(0, pitches.at(i), true)});
            line.append({i * 480 + 400, 1, note(0, pitches.at(i), false)});
        }
        t.append(line);
        return MidiSnippet::writeSmf(480, t);
    }
    /** What a picker hands to TentativePlacement::place(): the variant read
     *  from memory, its notes into the range, the variant freed again. */
    static std::function<int()> fillWith(const Band &b, const QList<int> &pitches, const QString &label,
                                         int program = 110) {
        const QByteArray smf = variantSmf(pitches, program);
        return [b, smf, label]() {
            MidiFile *variant = MidiFile::fromSmf(smf);
            if (!variant) return -1;
            const int notes = SongAssembly::placeComposed(b.song, variant, b.layout, b.tracks, kStart, kEnd, label);
            MidiFile::destroyDetached(variant);
            return notes;
        };
    }
    static QList<int> pitchesOn(MidiFile *f, int ch) {
        QList<int> out;
        for (NoteOnEvent *on : notesOn(f, ch)) out << on->note();
        std::sort(out.begin(), out.end());
        return out;
    }
    static NoteOnEvent *noteWith(MidiFile *f, int ch, int pitch) {
        for (NoteOnEvent *on : notesOn(f, ch)) {
            if (on->note() == pitch) return on;
        }
        return nullptr;
    }
    /** Something the user does in between: one undo step on another channel. */
    static void userStep(const Band &b, const QString &label = QStringLiteral("Selection changed")) {
        b.song->protocol()->startNewAction(label);
        b.song->channel(2)->insertNote(40, 0, 100, 90, b.tracks.value(2), true);
        b.song->protocol()->endAction();
    }

    static GeneratedSplice::NoteInfo ni(int tick, int ch, int pitch, int dur = 200) {
        GeneratedSplice::NoteInfo n;
        n.tick = tick;
        n.channel = ch;
        n.pitch = pitch;
        n.velocity = 90;
        n.duration = dur;
        return n;
    }

    /** A band variant over \a bars bars of 4/4 (480 per quarter): bass on
     *  channel 2 (33) and held string chords on channel 1 (48) in every bar,
     *  plus \a lead on channel 0 (flute 73) and optional drums. Pitch classes
     *  of bass and lead never meet, so no doubling decides anything. */
    static GeneratedSplice::Analysis bandVariant(int bars, const QList<GeneratedSplice::NoteInfo> &lead, bool drums) {
        GeneratedSplice::Analysis a;
        a.ok = true;
        a.ticksPerQuarter = 480;
        a.programs = {{0, 73}, {1, 48}, {2, 33}};
        for (int bar = 0; bar < bars; ++bar) {
            for (int p : {55, 59, 62}) a.notes << ni(bar * 1920, 1, p, 1900);
            // sharps only: the leads below play naturals
            for (int q = 0; q < 4; ++q) a.notes << ni(bar * 1920 + q * 480, 2, QList<int>{42, 44, 46, 49}.at(q), 400);
            if (drums) {
                for (int q = 0; q < 4; ++q) {
                    a.notes << ni(bar * 1920 + q * 480, 9, q % 2 ? 38 : 36, 30);
                    a.notes << ni(bar * 1920 + q * 480 + 240, 9, 42, 30);
                }
            }
        }
        a.notes << lead;
        std::sort(a.notes.begin(), a.notes.end(),
                  [](const GeneratedSplice::NoteInfo &x, const GeneratedSplice::NoteInfo &y) { return x.tick < y.tick; });
        return a;
    }

private slots:
    void candidates_leaveOutShortVariantsWhenOthersFill() {
        QList<SongPlan::Score> s(5);
        s[0].total = 0.9; s[0].coverage = 0.4;   // the best score, but it fills 40 % of the section
        s[1].total = 0.7; s[1].coverage = 1.0;
        s[2].total = 0.8; s[2].coverage = 0.8;
        s[3].total = 0.6; s[3].coverage = 0.5;
        s[4].total = 0.5; s[4].coverage = 0.75;
        QCOMPARE(SongPlan::candidates(s, 4), QList<int>({2, 1, 4}));
        QCOMPARE(SongPlan::candidates(s, 1), QList<int>({2}));
        for (SongPlan::Score &x : s) x.coverage = 0.3;  // none fills: all, by score
        QCOMPARE(SongPlan::candidates(s, 3), QList<int>({0, 2, 1}));
        QVERIFY(SongPlan::candidates({}, 4).isEmpty());
    }


    // ---- 1. parse ---------------------------------------------------------------

    void parse_fullPlan() {
        const SongPlan::Plan p = SongPlan::parse(QString::fromUtf8(pirate()));
        QVERIFY2(p.ok, qPrintable(p.error.english()));
        QVERIFY2(p.warnings.isEmpty(), qPrintable(SongPlan::english(p.warnings).join("; ")));
        QCOMPARE(p.title, QStringLiteral("Rum and Thunder"));
        QCOMPARE(p.bpm, 170);
        QCOMPARE(p.key, QStringLiteral("Dm"));
        QCOMPARE(p.band, QList<int>({21, 110, 30, 34}));
        QCOMPARE(p.drumKit, QStringLiteral("Power"));
        QCOMPARE(p.sections.size(), 4);
        QCOMPARE(p.sections[0].source, Source::Compose);
        QCOMPARE(p.sections[0].drums, false);
        QCOMPARE(p.sections[1].source, Source::Continue);
        QCOMPARE(p.sections[2].instruments, QList<int>({110, 30, 34}));
        QCOMPARE(p.sections[3].source, Source::Repeat);
        QCOMPARE(p.sections[3].repeatOf, QStringLiteral("Chorus"));
        QCOMPARE(p.sections[3].bars, 16); // taken from the original
        QCOMPARE(p.sections[3].transpose, 2);
        QCOMPARE(p.totalBars(), 56);
        QCOMPARE(p.quartersPerBar(), 4.0);
        QVERIFY(qAbs(p.seconds() - 56 * 4 * 60.0 / 170.0) < 0.01);
    }

    void parse_toleratesFencesAndCorrects() {
        const QString text = QStringLiteral(
            "Here is your plan:\n```json\n"
            "{\"bpm\": 300, \"timeSignature\": \"5/4\", \"key\": \"H-moll\", \"band\": [73, 73, 200, 46],"
            " \"drumKit\": \"Metal\", \"sections\": ["
            "  {\"name\": \"Verse\", \"source\": \"continue\", \"bars\": 99},"
            "  {\"name\": \"Verse\", \"source\": \"compose\", \"instruments\": [73, 0]},"
            "  {\"name\": \"Hook\", \"source\": \"repeat\", \"of\": \"Bridge\"}]}\n```\nEnjoy!");
        const SongPlan::Plan p = SongPlan::parse(text);
        QVERIFY2(p.ok, qPrintable(p.error.english()));
        QCOMPARE(p.title, QStringLiteral("Untitled song"));
        QCOMPARE(p.bpm, 240);
        QCOMPARE(p.timeSignature, QStringLiteral("4/4"));
        QCOMPARE(p.key, QStringLiteral("auto"));
        QCOMPARE(p.band, QList<int>({73, 46}));
        QCOMPARE(p.drumKit, QStringLiteral("Standard"));
        QCOMPARE(p.sections[0].source, Source::Compose); // the first section cannot continue
        QCOMPARE(p.sections[0].bars, 64);
        QCOMPARE(p.sections[1].name, QStringLiteral("Verse (2)"));
        QCOMPARE(p.sections[1].instruments, QList<int>({73}));
        QCOMPARE(p.sections[2].source, Source::Continue); // repeat of an unknown section
        QVERIFY(p.warnings.size() >= 7);
    }

    void parse_errors() {
        QVERIFY(!SongPlan::parse(QStringLiteral("no json here")).ok);
        QVERIFY(!SongPlan::parse(QStringLiteral("{\"band\": [], \"sections\": [{}]}")).ok);
        QVERIFY(!SongPlan::parse(QStringLiteral("{\"band\": [0], \"sections\": []}")).ok);
        QString many = QStringLiteral("{\"band\": [0], \"sections\": [");
        for (int i = 0; i < 8; ++i) {
            many += QStringLiteral("{\"name\": \"S%1\", \"bars\": 64},").arg(i);
        }
        many.chop(1);
        many += QStringLiteral("]}");
        // Over the bar limit: the sections after it are dropped and that is
        // said - a plan that streamed in for minutes is not thrown away.
        const SongPlan::Plan tooLong = SongPlan::parse(many);
        QVERIFY2(tooLong.ok, qPrintable(tooLong.error.english()));
        QCOMPARE(tooLong.sections.size(), 6);
        QVERIFY(tooLong.totalBars() <= SongPlan::kMaxTotalBars);
        QVERIFY2(SongPlan::english(tooLong.warnings).join(";").contains("the plan has 512 bars - at most 400: the last 2 sections dropped"),
                 qPrintable(SongPlan::english(tooLong.warnings).join("; ")));
        // and the planner is told the limit, in the rules and with the length
        QVERIFY(SongPlan::plannerSystemPrompt().contains("At most 400 bars in total"));
        SongPlan::Brief b;
        b.style = QStringLiteral("jig");
        b.minutes = 8.0;
        QVERIFY(SongPlan::plannerUserMessage(b).contains("at most 400 bars in total"));
    }

    // The plan is the first balanced object with a band or sections: prose
    // around it - braces in a remark after it, an aside in braces before it,
    // a brace that never closes - does not lose the plan the stream showed.
    void parse_proseWithBracesAroundThePlan() {
        const QString plan = QString::fromUtf8(pirate());
        const QStringList texts = {QStringLiteral("```json\n") + plan + QStringLiteral("\n```\nI kept {Chorus} as a repeat."),
                                   QStringLiteral("I kept {Chorus} as a repeat. Here it is:\n") + plan,
                                   QStringLiteral("{ a remark that never closes\n") + plan,
                                   plan + QStringLiteral(" and a stray } after it")};
        for (const QString &text : texts) {
            const SongPlan::Plan p = SongPlan::parse(text);
            QVERIFY2(p.ok, qPrintable(p.error.english() + QStringLiteral(" in: ") + text.left(60)));
            QCOMPARE(p.title, QStringLiteral("Rum and Thunder"));
            QCOMPARE(p.sections.size(), 4);
        }
        // a plan that is no valid JSON as a whole is named as such - not as
        // the section inside it that parses on its own
        const SongPlan::Plan broken = SongPlan::parse(QStringLiteral(
            "{\"band\": [0], \"sections\": [{\"name\": \"A\", \"bars\": 4},]}"));
        QVERIFY(!broken.ok);
        QVERIFY2(broken.error.english().startsWith("The plan is not valid JSON"), qPrintable(broken.error.english()));
        QVERIFY(SongPlan::parse(QStringLiteral("no json here")).error.english().contains("No JSON object"));
        // the language model's pick: the object with a "variant", prose around it
        const QJsonObject pick = SongPlan::firstJsonObject(
            QStringLiteral("I compared {v2} and {v3}: {\"variant\": 3, \"reason\": \"full beat\"} - done {ok}"),
            {QStringLiteral("variant")});
        QCOMPARE(pick.value("variant").toInt(), 3);
        QVERIFY(SongPlan::firstJsonObject(QStringLiteral("nothing"), {QStringLiteral("variant")}).isEmpty());
    }

    // Numbers as the planner (or a hand) writes them: a fraction is rounded,
    // The plan's corrections and errors are the tool result of plan_song /
    // build_song (english()) and the Song Plan tab's lines (display()): under
    // another language the tool result stays English, the tab is translated.
    void parse_correctionsAndErrors_englishForTheToolResult() {
        ScopedScrambling scrambling;
        QVERIFY(scrambling.installed());
        const SongPlan::Plan p = SongPlan::parse(QStringLiteral(
            "{\"bpm\": 300, \"band\": [0], \"sections\": [{\"name\": \"A\", \"bars\": 2},"
            "{\"name\": \"B\", \"source\": \"repeat\", \"of\": \"Nowhere\"}]}"));
        QVERIFY2(p.ok, qPrintable(p.error.english()));
        const QStringList english = SongPlan::english(p.warnings);
        QVERIFY2(english.contains(QStringLiteral("bpm 300 clamped to 240")), qPrintable(english.join("; ")));
        QVERIFY2(english.contains(QStringLiteral("B repeats \"Nowhere\", which is no earlier section - continue")),
                 qPrintable(english.join("; ")));
        const QStringList shown = SongPlan::display(p.warnings);
        QCOMPARE(shown.size(), english.size());
        QVERIFY2(shown.contains(ScramblingTranslator::scramble(QStringLiteral("%1 %2 clamped to %3"))
                                    .replace(QStringLiteral("%1"), QStringLiteral("bpm"))
                                    .replace(QStringLiteral("%2"), QStringLiteral("300"))
                                    .replace(QStringLiteral("%3"), QStringLiteral("240"))),
                 qPrintable(shown.join("; ")));
        const SongPlan::Plan none = SongPlan::parse(QStringLiteral("{\"sections\": [{\"name\": \"A\"}]}"));
        QVERIFY(!none.ok);
        QCOMPARE(none.error.english(), QStringLiteral("The plan needs a band: \"band\": [GM program numbers]."));
        QCOMPARE(none.error.display(),
                 ScramblingTranslator::scramble(QStringLiteral("The plan needs a band: \"band\": [GM program numbers].")));
    }

    // a number in quotes is taken - each said in the warnings; a value that
    // is no number takes the default and says so; every clamp is said.
    void parse_numbersAndClampsAreSaid() {
        const SongPlan::Plan p = SongPlan::parse(QStringLiteral(
            "{\"bpm\": 92.5, \"band\": [\"48\", 33], \"lead\": \"48\", \"drumKit\": \"Standard\", \"sections\": ["
            "{\"name\": \"Intro\", \"bars\": \"8\", \"drums\": \"true\", \"temperature\": \"0.9\"},"
            "{\"name\": \"Verse\", \"bars\": 99, \"source\": \"continue\", \"temperature\": 3},"
            "{\"name\": \"Hook\", \"source\": \"repeat\", \"of\": \"Intro\", \"transpose\": 20},"
            "{\"name\": \"Odd\", \"bars\": true, \"source\": \"continue\"}]}"));
        QVERIFY2(p.ok, qPrintable(p.error.english()));
        const QString w = SongPlan::english(p.warnings).join(QStringLiteral("; "));
        QCOMPARE(p.bpm, 93);
        QVERIFY2(w.contains("bpm 92.5 read as 93"), qPrintable(w));
        QCOMPARE(p.band, QList<int>({48, 33}));
        QVERIFY2(w.contains("band entry \"48\" read as 48"), qPrintable(w));
        QCOMPARE(p.lead, 48);                    // a lead in quotes is no lost lead
        QVERIFY2(w.contains("lead \"48\" read as 48"), qPrintable(w));
        QCOMPARE(p.sections[0].bars, 8);
        QVERIFY(p.sections[0].drums);
        QVERIFY2(w.contains("Intro: drums \"true\" read as true"), qPrintable(w));
        QVERIFY(qAbs(p.sections[0].temperature - 0.9) < 1e-9);
        QCOMPARE(p.sections[1].bars, 64);
        QVERIFY2(w.contains("Verse: bars 99 clamped to 64"), qPrintable(w));
        QVERIFY(qAbs(p.sections[1].temperature - 1.2) < 1e-9);
        QVERIFY2(w.contains("Verse: temperature 3 clamped to 1.2"), qPrintable(w));
        QCOMPARE(p.sections[2].transpose, 12);
        QVERIFY2(w.contains("Hook: transpose 20 clamped to 12"), qPrintable(w));
        QCOMPARE(p.sections[3].bars, 8);
        QVERIFY2(w.contains("Odd: bars true is not a number - 8"), qPrintable(w));
        // a plan written back by toJson() reads without a single warning: the
        // corrections of the planner's answer travel separately with it
        const SongPlan::Plan again = SongPlan::parse(SongPlan::toJson(p));
        QVERIFY2(again.ok, qPrintable(again.error.english()));
        QVERIFY2(again.warnings.isEmpty(), qPrintable(SongPlan::english(again.warnings).join("; ")));
        // a missing field takes its default silently
        QVERIFY(SongPlan::parse(QStringLiteral("{\"band\": [0], \"sections\": [{\"name\": \"A\"}]}")).warnings.isEmpty());
    }

    void toJson_roundTripAndDescribe() {
        const SongPlan::Plan p = SongPlan::parse(QString::fromUtf8(pirate()));
        const SongPlan::Plan again = SongPlan::parse(SongPlan::toJson(p));
        QVERIFY2(again.ok, qPrintable(again.error.english()));
        QCOMPARE(again.title, p.title);
        QCOMPARE(again.bpm, p.bpm);
        QCOMPARE(again.band, p.band);
        QCOMPARE(again.sections.size(), p.sections.size());
        for (int i = 0; i < p.sections.size(); ++i) {
            QCOMPARE(again.sections[i].name, p.sections[i].name);
            QCOMPARE(again.sections[i].source, p.sections[i].source);
            QCOMPARE(again.sections[i].bars, p.sections[i].bars);
        }
        const QString d = SongPlan::describe(p);
        QVERIFY(d.contains("Rum and Thunder: 170 BPM"));
        QVERIFY(d.contains("4. Chorus 2 - 16 bars - repeat of Chorus (+2)"));
        QVERIFY(d.contains("2. Verse 1 - 16 bars - continue"));
    }

    void parsePartial_whileThePlanIsWritten() {
        const QString full = QString::fromUtf8(pirate());
        // done: the same as parse()
        const SongPlan::Plan whole = SongPlan::parsePartial(QStringLiteral("```json\n") + full + QStringLiteral("\n```"));
        QVERIFY(whole.ok);
        QCOMPARE(whole.sections.size(), 4);
        // cut inside the third section ("Chorus", in its instrument list): two sections
        const int chorus = full.indexOf(QStringLiteral("{\"name\": \"Chorus\""));
        QVERIFY(chorus > 0);
        const int inList = full.indexOf(QStringLiteral("[110, 30"), chorus) + 4;
        SongPlan::Plan two = SongPlan::parsePartial(full.left(inList));
        QVERIFY2(two.ok, qPrintable(two.error.english()));
        QCOMPARE(two.title, QStringLiteral("Rum and Thunder"));
        QCOMPARE(two.bpm, 170);
        QCOMPARE(two.sections.size(), 2);
        QCOMPARE(two.sections.at(1).name, QStringLiteral("Verse 1"));
        // the third one's instrument list closed, the section not: still two
        const int listClosed = full.indexOf(QStringLiteral("34]"), chorus) + 3;
        QCOMPARE(SongPlan::parsePartial(full.left(listClosed)).sections.size(), 2);
        // and once it is closed: three
        const int sectionClosed = full.indexOf(QLatin1Char('}'), chorus) + 1;
        QCOMPARE(SongPlan::parsePartial(full.left(sectionClosed)).sections.size(), 3);
        // inside the first section: the band is there, no section yet
        const int intro = full.indexOf(QStringLiteral("\"intent\": \"lonely"));
        const SongPlan::Plan none = SongPlan::parsePartial(full.left(intro + 12));
        QVERIFY(!none.ok);
        QCOMPARE(none.band, QList<int>({21, 110, 30, 34}));
        QCOMPARE(none.title, QStringLiteral("Rum and Thunder"));
        // before the band: nothing yet
        QVERIFY(SongPlan::parsePartial(full.left(full.indexOf(QStringLiteral("\"band\"")) + 10)).band.isEmpty());
        QVERIFY(!SongPlan::parsePartial(QString()).ok);
        // braces and escaped quotes inside strings do not count
        // (no raw string here: moc stops reading the file at an escaped quote in one)
        const QString tricky = QStringLiteral(
            "{\"title\": \"A {curly} \\\"song\\\"\", \"bpm\": 100, \"band\": [0], \"sections\": ["
            "{\"name\": \"Intro\", \"bars\": 4, \"intent\": \"a } and a ] here\"}, {\"name\": \"Ver");
        const SongPlan::Plan one = SongPlan::parsePartial(tricky);
        QVERIFY2(one.ok, qPrintable(one.error.english()));
        QCOMPARE(one.sections.size(), 1);
        QCOMPARE(one.title, QStringLiteral("A {curly} \"song\""));
        QCOMPARE(one.sections.at(0).intent, QStringLiteral("a } and a ] here"));
    }

    void parse_vary() {
        const SongPlan::Plan p = SongPlan::parse(QStringLiteral(R"({"title": "T", "bpm": 150,
            "key": "Dm", "band": [21, 30, 34], "drumKit": "Power", "sections": [
              {"name": "Verse 1", "bars": 8, "source": "compose"},
              {"name": "Verse 2", "source": "vary", "of": "verse 1"},
              {"name": "Outro", "bars": 4, "source": "vary", "of": "Verse 1", "keep": 9},
              {"name": "Lost", "bars": 4, "source": "vary", "of": "Nowhere"}]})"));
        QVERIFY2(p.ok, qPrintable(p.error.english()));
        QCOMPARE(p.sections[1].source, Source::Vary);
        QCOMPARE(p.sections[1].repeatOf, QStringLiteral("Verse 1")); // the original's spelling
        QCOMPARE(p.sections[1].bars, 8);                            // the original's length
        QCOMPARE(p.sections[1].keep, 2);                            // default
        QCOMPARE(p.sections[2].bars, 4);                            // its own length
        QCOMPARE(p.sections[2].keep, 3);                            // at least one new bar
        QCOMPARE(p.sections[3].source, Source::Continue);           // unknown original
        QVERIFY(SongPlan::english(p.warnings).join(";").contains("Lost varies \"Nowhere\""));
        const SongPlan::Plan again = SongPlan::parse(SongPlan::toJson(p));
        QCOMPARE(again.sections[2].source, Source::Vary);
        QCOMPARE(again.sections[2].repeatOf, QStringLiteral("Verse 1"));
        QCOMPARE(again.sections[2].keep, 3);
        QCOMPARE(again.sections[2].bars, 4);
        QVERIFY(SongPlan::describe(p).contains("3. Outro - 4 bars - variation of Verse 1 (its first 3 bars"));
        // only the new bars are generated: (8 - 2 + 1) bars x 4 x (3 + 2 drums) x 3.2
        QCOMPARE(SongPlan::defaultLength(p, p.sections[1]), 448);
        // continue with its own band: written back, described
        const SongPlan::Plan band = SongPlan::parse(QStringLiteral(R"({"band": [21, 30, 34],
            "drumKit": "Power", "sections": [
              {"name": "Intro", "bars": 4, "source": "compose", "instruments": [21], "drums": false},
              {"name": "Verse", "bars": 4, "source": "continue", "instruments": [21, 30, 34], "drums": true},
              {"name": "Bridge", "bars": 4, "source": "continue"}]})"));
        QVERIFY2(band.ok, qPrintable(band.error.english()));
        QCOMPARE(band.sections[1].instruments, QList<int>({21, 30, 34}));
        const SongPlan::Plan bandAgain = SongPlan::parse(SongPlan::toJson(band));
        QCOMPARE(bandAgain.sections[1].instruments, QList<int>({21, 30, 34}));
        QVERIFY(bandAgain.sections[1].drums);
        QVERIFY(bandAgain.sections[2].instruments.isEmpty()); // everybody goes on
        const QJsonArray written = QJsonDocument::fromJson(SongPlan::toJson(band).toUtf8())
                                       .object().value("sections").toArray();
        QVERIFY(written.at(1).toObject().contains("instruments"));
        QVERIFY(!written.at(2).toObject().contains("instruments")); // none written for it
        QVERIFY(SongPlan::describe(band).contains("2. Verse - 4 bars - continue with Accordion"));
        QVERIFY(SongPlan::describe(band).endsWith("3. Bridge - 4 bars - continue")); // no band of its own
        // a first section cannot vary
        const SongPlan::Plan first = SongPlan::parse(QStringLiteral(
            R"({"band": [0], "sections": [{"name": "A", "source": "vary", "of": "B"}]})"));
        QCOMPARE(first.sections[0].source, Source::Compose);
        QVERIFY(SongPlan::plannerSystemPrompt().contains("vary"));
        QVERIFY(SongPlan::plannerSystemPrompt().contains("red thread"));
    }

    // The band a section plays (announced, scored and placed): a variation
    // keeps its original's band - its prompt reaches back before the
    // original, and an instrument that played only there must not be carried
    // into it. A variation's own instruments survive toJson(), which every
    // plan from the planner, the tab and change_song_plan goes through.
    void sectionBand_varyKeepsTheOriginalsBand() {
        const SongPlan::Plan p = SongPlan::parse(QStringLiteral(
            "{\"band\": [21, 73, 46, 30, 34], \"drumKit\": \"Power\", \"sections\": ["
            "{\"name\": \"Chorus\", \"bars\": 8, \"source\": \"compose\"},"
            "{\"name\": \"Bridge\", \"bars\": 8, \"source\": \"continue\", \"instruments\": [73, 46], \"drums\": false},"
            "{\"name\": \"Verse\", \"bars\": 8, \"source\": \"continue\"},"
            "{\"name\": \"Bridge 2\", \"bars\": 8, \"source\": \"vary\", \"of\": \"Bridge\"},"
            "{\"name\": \"Chorus 2\", \"bars\": 8, \"source\": \"vary\", \"of\": \"Verse\"},"
            "{\"name\": \"Outro\", \"bars\": 8, \"source\": \"vary\", \"of\": \"Chorus\", \"instruments\": [21, 34],"
            " \"drums\": true},"
            "{\"name\": \"Chorus 3\", \"source\": \"repeat\", \"of\": \"Bridge\"}]}"));
        QVERIFY2(p.ok, qPrintable(p.error.english()));
        // compose: the whole band, and only it is placed
        SongPlan::SectionBand band = SongPlan::sectionBand(p, 0);
        QCOMPARE(band.programs, QList<int>({21, 73, 46, 30, 34}));
        QVERIFY(band.drums);
        QVERIFY(band.keepsOnly);
        // continue with instruments: those
        band = SongPlan::sectionBand(p, 1);
        QCOMPARE(band.programs, QList<int>({73, 46}));
        QVERIFY(!band.drums);
        QVERIFY(band.keepsOnly);
        // continue without: whoever plays goes on
        QVERIFY(!SongPlan::sectionBand(p, 2).keepsOnly);
        // a variation of the bridge: flute and harp only, not the chorus before it
        band = SongPlan::sectionBand(p, 3);
        QCOMPARE(band.programs, QList<int>({73, 46}));
        QVERIFY(!band.drums);
        QVERIFY(band.keepsOnly);
        // of a section that let everybody go on: the whole band
        band = SongPlan::sectionBand(p, 4);
        QCOMPARE(band.programs, QList<int>({21, 73, 46, 30, 34}));
        QVERIFY(band.drums);
        QVERIFY(band.keepsOnly);
        // with instruments of its own: those
        band = SongPlan::sectionBand(p, 5);
        QCOMPARE(band.programs, QList<int>({21, 34}));
        QVERIFY(band.drums);
        // a repeat: its original's
        QCOMPARE(SongPlan::sectionBand(p, 6).programs, QList<int>({73, 46}));
        QVERIFY(SongPlan::sectionBand(p, 99).programs.isEmpty());
        // written back and read again: the variation's own band is still there
        const SongPlan::Plan again = SongPlan::parse(SongPlan::toJson(p));
        QVERIFY2(again.ok, qPrintable(again.error.english()));
        QCOMPARE(again.sections[5].instruments, QList<int>({21, 34}));
        QVERIFY(again.sections[5].drums);
        QCOMPARE(SongPlan::sectionBand(again, 5).programs, QList<int>({21, 34}));
        QVERIFY(again.sections[3].instruments.isEmpty()); // none of its own: none written
        QCOMPARE(SongPlan::sectionBand(again, 3).programs, QList<int>({73, 46}));
        QVERIFY(SongPlan::describe(p).contains("6. Outro - 8 bars - variation of Chorus (its first 2 bars, then new) "
                                               "with Accordion"));
    }

    // The planner's chat bubble shows a plan's header line only once its fields
    // were all read: a cut before then holds parse()'s defaults - the planner
    // writes drumKit and lead after the band, and a plan written back by
    // toJson() (a change) has its title and meter after the sections.
    void plannerHeader_onlyFromTheFieldsRead() {
        const QString text = QStringLiteral(
            "{\"title\": \"Storm Tide\", \"bpm\": 160, \"timeSignature\": \"6/8\", \"key\": \"Dm\","
            " \"band\": [21, 110, 30, 34], \"drumKit\": \"Power\", \"lead\": 110, \"model\": null,"
            " \"sections\": [{\"name\": \"Intro\", \"bars\": 8, \"source\": \"compose\"},"
            " {\"name\": \"Verse\", \"bars\": 8, \"source\": \"continue\"}]}");
        // cut after the band, the drum kit half written: no drums, no lead yet
        QStringList read;
        const int afterBand = text.indexOf(QStringLiteral("34]")) + 3;
        SongPlan::Plan partial = SongPlan::parsePartial(text.left(afterBand + 16), &read);
        QCOMPARE(partial.band, QList<int>({21, 110, 30, 34}));
        QVERIFY(read.contains(QStringLiteral("title")));
        QVERIFY(!read.contains(QStringLiteral("drumKit")));
        QCOMPARE(partial.drumKit, QStringLiteral("None")); // a default, not what is being written
        QCOMPARE(partial.lead, -1);
        QVERIFY(!SongPlan::headerReadable(read, false));
        // the first section closed: drum kit and lead are read
        const int afterIntro = text.indexOf(QLatin1Char('}'), text.indexOf(QStringLiteral("Intro"))) + 1;
        partial = SongPlan::parsePartial(text.left(afterIntro), &read);
        QVERIFY(SongPlan::headerReadable(read, false));
        QCOMPARE(partial.drumKit, QStringLiteral("Power"));
        QCOMPARE(partial.lead, 110);
        // nothing to cut yet: nothing read
        SongPlan::parsePartial(QStringLiteral("{\"title\": \"Sto"), &read);
        QVERIFY(read.isEmpty());

        // a change: the plan as toJson() writes it, title and meter last
        const SongPlan::Plan whole = SongPlan::parse(text);
        QVERIFY2(whole.ok, qPrintable(whole.error.english()));
        const QString echoed = SongPlan::toJson(whole);
        const int firstSection = echoed.indexOf(QLatin1Char('}'), echoed.indexOf(QStringLiteral("Intro"))) + 1;
        partial = SongPlan::parsePartial(echoed.left(firstSection), &read);
        QCOMPARE(partial.title, QStringLiteral("Untitled song")); // a default
        QCOMPARE(partial.timeSignature, QStringLiteral("4/4"));   // a default
        QVERIFY(!SongPlan::headerReadable(read, false));
        QVERIFY(SongPlan::headerReadable(read, true)); // complete: what is missing keeps its default
        partial = SongPlan::parsePartial(echoed, &read);
        QVERIFY(SongPlan::headerReadable(read, false));
        // the same plan sent back: no header change ("Nothing changed.")
        QVERIFY(!SongPlan::headerDiffers(partial, whole));
        SongPlan::Plan faster = whole;
        faster.bpm = 170;
        QVERIFY(SongPlan::headerDiffers(faster, whole));
        SongPlan::Plan noLead = whole;
        noLead.lead = -1;
        QVERIFY(SongPlan::headerDiffers(noLead, whole));
    }

    // A continue or vary section turns into new material only when nothing
    // sounds before it - and only after the whole song before it was heard
    // (a rest before a section does not end the song); any other prompt
    // failure stops the build with its error.
    void promptOutcome_composeOnlyWhenNothingSounds() {
        MidiSnippet::Result usable;
        usable.ok = true;
        QVERIFY(SongBuilder::promptOutcome(usable, false) == SongBuilder::PromptOutcome::Continue);
        MidiSnippet::Result rest;
        rest.error = UiText::verbatim(QStringLiteral("There are no audible notes in the prompt range."));
        rest.nothingAudible = true;
        QVERIFY(SongBuilder::promptOutcome(rest, false) == SongBuilder::PromptOutcome::LookFurtherBack);
        QVERIFY(SongBuilder::promptOutcome(rest, true) == SongBuilder::PromptOutcome::Compose);
        MidiSnippet::Result dense;
        dense.error = UiText::verbatim(QStringLiteral("The prompt is too dense: the last bar alone has more than 480 events."));
        QVERIFY(SongBuilder::promptOutcome(dense, false) == SongBuilder::PromptOutcome::Fail);
        QVERIFY(SongBuilder::promptOutcome(dense, true) == SongBuilder::PromptOutcome::Fail);
    }

    // ---- 2. keys -----------------------------------------------------------------

    void keys() {
        int sharps = 99;
        bool minor = false;
        QVERIFY(SongPlan::keySignature("Dm", &sharps, &minor));
        QCOMPARE(sharps, -1);
        QVERIFY(minor);
        QVERIFY(SongPlan::keySignature("F#m", &sharps, &minor));
        QCOMPARE(sharps, 3);
        QVERIFY(SongPlan::keySignature("Bb", &sharps, &minor));
        QCOMPARE(sharps, -2);
        QVERIFY(!minor);
        QVERIFY(!SongPlan::keySignature("auto", &sharps, &minor));
        QVERIFY(!SongPlan::keySignature("Q", &sharps, &minor));
        QCOMPARE(SongPlan::scalePitchClasses("Dm"), QSet<int>({2, 4, 5, 7, 9, 10, 0}));
        QCOMPARE(SongPlan::scalePitchClasses("E"), QSet<int>({4, 6, 8, 9, 11, 1, 3}));
        QVERIFY(SongPlan::scalePitchClasses("auto").isEmpty());
    }

    // ---- 3. budgets, weirdness, messages -----------------------------------------

    void lengthsWeirdnessMessages() {
        const SongPlan::Plan p = SongPlan::parse(QString::fromUtf8(pirate()));
        QCOMPARE(SongPlan::defaultLength(p, p.sections[2], 0, 2048), 1088); // (16 + 1) bars x 4 x (3 + 2 drums) x 3.2
        QCOMPARE(SongPlan::defaultLength(p, p.sections[1], 0, 2048), 1306); // 17 x 4 x (4 + 2) x 3.2
        QCOMPARE(SongPlan::defaultLength(p, p.sections[1]), 1024);          // within the Space's maximum
        QCOMPARE(SongPlan::defaultLength(p, p.sections[0]), 128);           // 9 x 4 x 1 x 3.2 -> minimum
        SongPlan::Section big = p.sections[1];
        big.bars = 32;
        QCOMPARE(SongPlan::defaultLength(p, big), 1024);           // the Space's maximum
        SongPlan::Section fixed = p.sections[0];
        fixed.length = 300;
        QCOMPARE(SongPlan::defaultLength(p, fixed), 300);

        QVERIFY(qAbs(SongPlan::effectiveTemperature(0.95, 0.5) - 0.95) < 1e-9);
        QVERIFY(qAbs(SongPlan::effectiveTemperature(0.95, 0.0) - 0.75) < 1e-9);
        QVERIFY(qAbs(SongPlan::effectiveTemperature(0.95, 1.0) - 1.15) < 1e-9);
        QVERIFY(SongPlan::effectiveTopP(1.0) > SongPlan::effectiveTopP(0.0));
        QVERIFY(SongPlan::effectiveTopK(1.0) > SongPlan::effectiveTopK(0.0));

        SongPlan::Brief b;
        b.style = QStringLiteral("pirate metal");
        b.description = QStringLiteral("a storm at sea");
        b.exclude = QStringLiteral("no synths");
        b.minutes = 4.0;
        const QString m = SongPlan::plannerUserMessage(b);
        QVERIFY(m.contains("Style: pirate metal"));
        QVERIFY(m.contains("Exclude (never use"));
        QVERIFY(m.contains("at least 4.0 minutes"));
        QVERIFY(SongPlan::refineUserMessage("{}", "longer chorus").contains("Change request: longer chorus"));
        QVERIFY(SongPlan::plannerSystemPrompt().contains("\"sections\""));
    }

    // ---- 4. scoring ----------------------------------------------------------------

    void scoreVariant() {
        // 4 bars of 4/4 at 480 tpq; wanted: flute (73) + drums
        SongPlan::ScoreInput in;
        in.ticksPerBar = 1920;
        in.sectionBars = 4;
        in.wantedPrograms = {73};
        in.wantDrums = true;
        in.scale = SongPlan::scalePitchClasses("C");

        GeneratedSplice::Analysis good;
        good.ok = true;
        good.ticksPerQuarter = 480;
        good.programs = {{0, 73}};
        const int melody[] = {60, 62, 64, 65, 67, 69, 71, 72};
        for (int i = 0; i < 8; ++i) good.notes << ni(i * 960, 0, melody[i], 400);
        for (int i = 0; i < 16; ++i) good.notes << ni(i * 480, 9, i % 2 ? 38 : 36, 30); // kick, snare
        for (int i = 0; i < 16; ++i) good.notes << ni(i * 480 + 240, 9, 42, 30);        // hats

        GeneratedSplice::Analysis drumsOnly;
        drumsOnly.ok = true;
        drumsOnly.ticksPerQuarter = 480;
        for (int i = 0; i < 16; ++i) drumsOnly.notes << ni(i * 480, 9, 36, 30);

        GeneratedSplice::Analysis outOfKey = good;
        for (GeneratedSplice::NoteInfo &n : outOfKey.notes) {
            if (n.channel == 0) n.pitch += 1; // C# major-ish: mostly outside C
        }

        const SongPlan::Score sGood = SongPlan::scoreVariant(good, in);
        const SongPlan::Score sDrums = SongPlan::scoreVariant(drumsOnly, in);
        QVERIFY2(sGood.total > 0.9, qPrintable(sGood.reason.english()));
        QVERIFY(sDrums.total < sGood.total - 0.2);
        QVERIFY(sGood.reason.english().contains("covers 4/4 bars"));
        QVERIFY(sGood.reason.english().contains("1/1 instruments"));

        in.accuracy = 0.0;
        const double looseGap = SongPlan::scoreVariant(good, in).total - SongPlan::scoreVariant(outOfKey, in).total;
        in.accuracy = 1.0;
        const double strictGap = SongPlan::scoreVariant(good, in).total - SongPlan::scoreVariant(outOfKey, in).total;
        QVERIFY2(strictGap > looseGap, qPrintable(QStringLiteral("%1 vs %2").arg(strictGap).arg(looseGap)));
        QCOMPARE(SongPlan::scoreVariant(GeneratedSplice::Analysis(), in).total, 0.0);

        // a thin beat: hats only, or kick and snare only, scores below the full one
        in.accuracy = 0.5;
        GeneratedSplice::Analysis hatsOnly = good, noHats = good;
        hatsOnly.notes.erase(std::remove_if(hatsOnly.notes.begin(), hatsOnly.notes.end(),
                                            [](const GeneratedSplice::NoteInfo &n) {
                                                return n.channel == 9 && n.pitch != 42;
                                            }),
                             hatsOnly.notes.end());
        noHats.notes.erase(std::remove_if(noHats.notes.begin(), noHats.notes.end(),
                                          [](const GeneratedSplice::NoteInfo &n) {
                                              return n.channel == 9 && n.pitch == 42;
                                          }),
                           noHats.notes.end());
        const SongPlan::Score full = SongPlan::scoreVariant(good, in);
        const SongPlan::Score sHats = SongPlan::scoreVariant(hatsOnly, in);
        const SongPlan::Score sNoHats = SongPlan::scoreVariant(noHats, in);
        QVERIFY2(sHats.total < sNoHats.total && sNoHats.total < full.total,
                 qPrintable(QStringLiteral("%1 / %2 / %3").arg(sHats.total).arg(sNoHats.total).arg(full.total)));
        QVERIFY2(sHats.reason.english().contains("no kick, no snare"), qPrintable(sHats.reason.english()));
        QVERIFY2(sNoHats.reason.english().contains("no hats/cymbals"), qPrintable(sNoHats.reason.english()));
        QVERIFY2(full.reason.english().contains("drums yes"), qPrintable(full.reason.english()));

        // an accompaniment doubling the bass in octaves costs its share
        GeneratedSplice::Analysis band = good, doubled = good;
        band.programs = {{0, 73}, {1, 33}, {2, 12}};   // flute, bass, marimba
        doubled.programs = band.programs;
        for (int i = 0; i < 16; ++i) {
            const int bass = QList<int>{36, 41, 43, 38}.at(i % 4);
            band.notes << ni(i * 480, 1, bass, 400);
            band.notes << ni(i * 480 + 240, 2, QList<int>{64, 65, 67, 69, 71}.at(i % 5), 200); // its own line
            doubled.notes << ni(i * 480, 1, bass, 400);
            doubled.notes << ni(i * 480, 2, bass + 24, 400);                                // the bass, two octaves up
        }
        const SongPlan::Score sBand = SongPlan::scoreVariant(band, in);
        const SongPlan::Score sDoubled = SongPlan::scoreVariant(doubled, in);
        QVERIFY2(sDoubled.total < sBand.total - 0.05,
                 qPrintable(QStringLiteral("%1 vs %2: %3").arg(sDoubled.total).arg(sBand.total).arg(sDoubled.reason.english())));
        QVERIFY2(sDoubled.reason.english().contains("Marimba doubles"), qPrintable(sDoubled.reason.english()));
        QVERIFY2(!sBand.reason.english().contains("doubles"), qPrintable(sBand.reason.english()));
    }

    void entryTick_skipsTheCountIn() {
        // Full-band compose output: a drum count-in in bar 1, the band from bar 2.
        GeneratedSplice::Analysis band;
        band.ok = true;
        band.ticksPerQuarter = 480;
        band.notes << ni(480, 9, 38) << ni(1440, 9, 38) << ni(1920, 0, 62, 1900) << ni(1920, 9, 36);
        QCOMPARE(SongPlan::entryTick(band, 1920), 1920);
        // a pickup in bar 3 (beat 4): the section starts with that bar
        GeneratedSplice::Analysis pickup;
        pickup.ok = true;
        pickup.notes << ni(0, 9, 36) << ni(5280, 1, 69);
        QCOMPARE(SongPlan::entryTick(pickup, 1920), 3840);
        // a melody from tick 0, drums only, nothing at all: no shift
        GeneratedSplice::Analysis solo;
        solo.notes << ni(0, 0, 74);
        QCOMPARE(SongPlan::entryTick(solo, 1920), 0);
        GeneratedSplice::Analysis drums;
        drums.notes << ni(960, 9, 36);
        QCOMPARE(SongPlan::entryTick(drums, 1920), 0);
        QCOMPARE(SongPlan::entryTick(GeneratedSplice::Analysis(), 1920), 0);

        // Coverage counts the bars pitched notes SOUND in: from tick 0 the
        // count-in bar is empty (3 of 4), from the entry all 4 bars are
        // covered - a note held over two bars covers both.
        GeneratedSplice::Analysis held;
        held.ok = true;
        held.ticksPerQuarter = 480;
        held.programs = {{0, 73}};
        held.notes << ni(480, 9, 38) << ni(1920, 0, 60, 960) << ni(3840, 0, 64, 3840)
                   << ni(7680, 0, 67, 960) << ni(9600, 0, 65, 960);
        SongPlan::ScoreInput in;
        in.ticksPerBar = 1920;
        in.sectionBars = 4;
        in.wantedPrograms = {73};
        in.sectionStartTick = 0;
        QVERIFY2(SongPlan::scoreVariant(held, in).reason.english().contains("covers 3/4 bars"),
                 qPrintable(SongPlan::scoreVariant(held, in).reason.english()));
        in.sectionStartTick = SongPlan::entryTick(held, 1920);
        QCOMPARE(in.sectionStartTick, 1920);
        QVERIFY2(SongPlan::scoreVariant(held, in).reason.english().contains("covers 4/4 bars"),
                 qPrintable(SongPlan::scoreVariant(held, in).reason.english()));
    }

    // The plan's lead carries the tune: it is part of the band, goes first to
    // the model, and the pick demands a melody from it - a "flute" that plays
    // chord pads (a backing track without a tune) loses.
    void lead_isTheTune() {
        const SongPlan::Plan p = SongPlan::parse(QStringLiteral(R"({"band": [30, 34, 48], "lead": 73,
            "sections": [{"name": "Verse", "bars": 4, "source": "compose", "instruments": [30, 73, 34]}]})"));
        QVERIFY2(p.ok, qPrintable(p.error.english()));
        QCOMPARE(p.lead, 73);
        QCOMPARE(p.band, QList<int>({30, 34, 48, 73})); // added to the band
        QVERIFY(SongPlan::english(p.warnings).join(";").contains("lead 73 was not in the band - added"));
        QCOMPARE(p.sections[0].instruments, QList<int>({30, 73, 34})); // valid now
        QCOMPARE(SongPlan::composeInstruments(p, p.sections[0]), QList<int>({73, 30, 34}));
        QCOMPARE(SongPlan::parse(SongPlan::toJson(p)).lead, 73);
        QVERIFY(SongPlan::describe(p).contains("; lead: Flute"));
        QCOMPARE(SongPlan::parse(QStringLiteral(R"({"band": [0], "sections": [{"name": "A"}]})")).lead, -1);

        auto variant = [](bool chords) {
            GeneratedSplice::Analysis a;
            a.ok = true;
            a.ticksPerQuarter = 480;
            a.programs = {{0, 73}, {1, 48}};
            const int tune[] = {74, 76, 77, 79, 81, 79, 77, 76};
            for (int i = 0; i < 16; ++i) {
                if (chords) {
                    for (int p : {69, 72, 76}) a.notes << ni(i * 480, 0, p, 460);
                } else {
                    a.notes << ni(i * 480, 0, tune[i % 8], 400);
                }
                a.notes << ni(i * 480, 1, 50 + i % 5, 460); // strings underneath
            }
            std::sort(a.notes.begin(), a.notes.end(), [](const GeneratedSplice::NoteInfo &x,
                                                         const GeneratedSplice::NoteInfo &y) {
                return x.tick < y.tick;
            });
            return a;
        };
        SongPlan::ScoreInput in;
        in.ticksPerBar = 1920;
        in.sectionBars = 4;
        in.wantedPrograms = {73, 48};
        in.leadProgram = 73;
        const SongPlan::Score tune = SongPlan::scoreVariant(variant(false), in);
        const SongPlan::Score pads = SongPlan::scoreVariant(variant(true), in);
        QVERIFY2(tune.reason.english().contains("lead tune"), qPrintable(tune.reason.english()));
        QVERIFY2(pads.reason.english().contains("lead plays chords"), qPrintable(pads.reason.english()));
        QVERIFY2(tune.total > pads.total + 0.15, qPrintable(QStringLiteral("%1 vs %2").arg(tune.total).arg(pads.total)));
        // a variant without the lead instrument
        GeneratedSplice::Analysis none = variant(false);
        none.programs = {{0, 30}, {1, 48}};
        QVERIFY(SongPlan::scoreVariant(none, in).reason.english().contains("lead missing"));
        // by document channel (continuations)
        SongPlan::ScoreInput byChannel = in;
        byChannel.leadProgram = -1;
        byChannel.leadChannel = 0;
        QCOMPARE(SongPlan::scoreVariant(variant(false), byChannel).total, tune.total);
    }

    void continuity_fitsTheSongSoFar() {
        QCOMPARE(SongPlan::profileSimilarity({1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                                             {2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}), 1.0);
        QCOMPARE(SongPlan::profileSimilarity({1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
                                             {0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}), 0.0);
        QCOMPARE(SongPlan::profileSimilarity({}, {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}), 0.0);

        // the song so far: D minor (D, F, A weighted, some E, G, C, Bb)
        const QVector<double> song = {1, 0, 6, 0, 2, 4, 0, 2, 0, 5, 2, 0};
        auto variant = [](const QList<int> &pitches) {
            GeneratedSplice::Analysis a;
            a.ok = true;
            a.ticksPerQuarter = 480;
            a.programs = {{0, 73}};
            for (int i = 0; i < 16; ++i) a.notes << ni(i * 480, 0, pitches[i % pitches.size()], 400);
            return a;
        };
        const GeneratedSplice::Analysis inD = variant({62, 65, 69, 64, 62, 60, 65, 67});
        const GeneratedSplice::Analysis inE = variant({64, 68, 71, 66, 64, 61, 68, 73}); // E major
        SongPlan::ScoreInput in;
        in.ticksPerBar = 1920;
        in.sectionBars = 4;
        in.wantedPrograms = {73};
        // first section: no song yet - no continuity term, both score the same
        QCOMPARE(SongPlan::scoreVariant(inD, in).total, SongPlan::scoreVariant(inE, in).total);
        QVERIFY(!SongPlan::scoreVariant(inD, in).reason.english().contains("fits the song"));
        in.songProfile = song;
        const SongPlan::Score d = SongPlan::scoreVariant(inD, in);
        const SongPlan::Score e = SongPlan::scoreVariant(inE, in);
        QVERIFY2(d.total > e.total + 0.1, qPrintable(QStringLiteral("%1 vs %2").arg(d.total).arg(e.total)));
        QVERIFY2(d.reason.english().contains("fits the song"), qPrintable(d.reason.english()));
    }

    // A continuation carries every instrument the model heard; the placement
    // keeps the written ones. The score must rank by what is kept: strings
    // that fill the range beat strings that stop after one bar, however busy
    // the vocal line and the drums are that get thrown away.
    void score_judgesOnlyWhatIsPlaced() {
        // 8 bars; document channels: 0 a vocal line and 9 the drums (continued,
        // not written), 5 the new strings (written)
        auto variant = [](int stringBars, int vocalBars, bool drums) {
            GeneratedSplice::Analysis a;
            a.ok = true;
            a.ticksPerQuarter = 480;
            a.programs = {{0, 52}, {5, 48}};
            const QList<int> line = {55, 59, 62, 64, 67, 66, 62, 59};
            for (int i = 0; i < stringBars * 4; ++i) a.notes << ni(i * 480, 5, line.at(i % 8), 400);
            const QList<int> tune = {60, 62, 64, 65, 67, 69, 71, 72};
            for (int i = 0; i < vocalBars * 4; ++i) a.notes << ni(i * 480 + 240, 0, tune.at(i % 8), 200);
            if (drums) {
                for (int i = 0; i < 32; ++i) {
                    a.notes << ni(i * 480, 9, i % 2 ? 38 : 36, 30) << ni(i * 480 + 240, 9, 42, 30);
                }
            }
            return a;
        };
        SongPlan::ScoreInput in;
        in.ticksPerBar = 1920;
        in.sectionBars = 8;
        in.wantedChannels = {5};
        in.placedOnly = true;
        in.placedChannels = {5};
        const SongPlan::Score filled = SongPlan::scoreVariant(variant(8, 2, false), in);
        const SongPlan::Score stops = SongPlan::scoreVariant(variant(1, 8, true), in);
        QCOMPARE(filled.coverage, 1.0);
        QCOMPARE(filled.emptyTailBars, 0);
        QCOMPARE(stops.coverage, 0.125);
        QCOMPARE(stops.coveredBars, 1);
        QCOMPARE(stops.emptyTailBars, 7);
        QVERIFY2(stops.reason.english().contains("covers 1/8 bars"), qPrintable(stops.reason.english()));
        QVERIFY2(filled.total > stops.total + 0.2,
                 qPrintable(QStringLiteral("%1 vs %2").arg(filled.total).arg(stops.total)));
        // the one that leaves seven bars silent is not even a candidate
        QCOMPARE(SongPlan::candidates({stops, filled}, 4), QList<int>({1}));
        // drums that are neither wanted nor written are no topic
        QVERIFY2(!filled.reason.english().contains("drums"), qPrintable(filled.reason.english()));
        QVERIFY2(!stops.reason.english().contains("drums"), qPrintable(stops.reason.english()));
        // the numbers behind the score hold the kept channel only
        QCOMPARE(stops.metrics.voices.keys(), QList<int>({5}));
        QCOMPARE(stops.metrics.notes, 4);

        // drums that ARE written are judged again
        SongPlan::ScoreInput withDrums = in;
        withDrums.placedChannels = {5, 9};
        QVERIFY2(SongPlan::scoreVariant(variant(1, 8, true), withDrums).reason.english().contains("drums yes"),
                 qPrintable(SongPlan::scoreVariant(variant(1, 8, true), withDrums).reason.english()));
        // every channel placed (a continue without a band of its own): the vocal fills the bars
        SongPlan::ScoreInput all = in;
        all.placedOnly = false;
        all.placedChannels.clear();
        QCOMPARE(SongPlan::scoreVariant(variant(1, 8, true), all).coverage, 1.0);
        // nothing for the written channel at all
        const SongPlan::Score nothing = SongPlan::scoreVariant(variant(0, 8, true), in);
        QCOMPARE(nothing.total, 0.0);
        QCOMPARE(nothing.emptyTailBars, 8);
        QVERIFY2(nothing.reason.english().contains("no notes"), qPrintable(nothing.reason.english()));
    }

    // The channels of a composed variant that reach the song: by instrument,
    // like placeComposed() - a variant's extra instrument fills no bar.
    void composedChannels_whatPlaceComposedKeeps() {
        const SongPlan::Plan p = SongPlan::parse(QString::fromUtf8(pirate()));
        const SongAssembly::BandLayout layout = SongAssembly::layoutFor(p); // 21, 110, 30, 34 on 0-3, drums
        GeneratedSplice::Analysis a;
        a.ok = true;
        a.ticksPerQuarter = 480;
        a.programs = {{0, 30}, {1, 73}, {2, 21}}; // guitar, a flute the band does not have, accordion
        for (int i = 0; i < 16; ++i) {
            a.notes << ni(i * 480, 1, 72 + i % 7, 400);                     // the flute: all 4 bars
            if (i < 4) a.notes << ni(i * 480, 2, 60 + i, 400);               // the accordion: bar 1
        }
        a.notes << ni(0, 0, 50, 400);
        QCOMPARE(SongAssembly::composedChannels(a, layout), QSet<int>({0, 2, 9}));
        QCOMPARE(SongAssembly::composedChannels(a, layout, {0}), QSet<int>({2}));      // the accordion's track only
        QCOMPARE(SongAssembly::composedChannels(a, layout, {2, 9}), QSet<int>({0, 9})); // the guitar's and the drums
        SongAssembly::BandLayout noDrums = layout;
        noDrums.drums = false;
        QVERIFY(!SongAssembly::composedChannels(a, noDrums).contains(9));

        // scored on the intro's band (the accordion): one bar of four, not the flute's four
        SongPlan::ScoreInput in;
        in.ticksPerBar = 1920;
        in.sectionBars = 4;
        in.wantedPrograms = {21};
        in.placedOnly = true;
        in.placedChannels = SongAssembly::composedChannels(a, layout, {0});
        const SongPlan::Score s = SongPlan::scoreVariant(a, in);
        QVERIFY2(s.reason.english().contains("covers 1/4 bars"), qPrintable(s.reason.english()));
        QCOMPARE(s.emptyTailBars, 3);
    }

    // Doubling is a line copied note for note (unison or octaves). Instruments
    // that share the harmony - the bass on the roots under chords - are a
    // normal texture: counted as doubling, the variant WITHOUT its bass won.
    void doubling_isACopiedLineNotSharedHarmony() {
        QList<GeneratedSplice::NoteInfo> bass, piano, power, octaves, copy;
        const int roots[] = {36, 41, 43, 36}; // C, F, G, C - a bar each
        for (int i = 0; i < 16; ++i) {
            const int root = roots[(i / 4) % 4];
            bass << ni(i * 480, 2, root, 400);
            for (int step : {0, 4, 7}) piano << ni(i * 480, 4, root + 24 + step, 400);       // block chords
            power << ni(i * 480, 1, root + 12, 400) << ni(i * 480, 1, root + 19, 400);         // root and fifth
            octaves << ni(i * 480, 5, root + 12, 400) << ni(i * 480, 5, root + 24, 400);       // the bass, in octaves
            copy << ni(i * 480, 6, root + 24, 400);                                            // the bass, higher
        }
        QCOMPARE(GeneratedSplice::doubling(bass, piano, 30), 0.0);
        QCOMPARE(GeneratedSplice::doubling(piano, bass, 30), 0.0);
        QCOMPARE(GeneratedSplice::doubling(bass, power, 30), 0.0);
        QCOMPARE(GeneratedSplice::doubling(power, bass, 30), 0.0);
        QCOMPARE(GeneratedSplice::doubling(piano, power, 30), 0.0); // two chord instruments, one harmony
        QCOMPARE(GeneratedSplice::doubling(bass, copy, 30), 1.0);
        QCOMPARE(GeneratedSplice::doubling(bass, octaves, 30), 1.0); // an octave is still only the bass's note
        QCOMPARE(GeneratedSplice::doubling(octaves, bass, 30), 1.0);

        // accordion (its own off-beat line), guitar power chords locked with the bass
        GeneratedSplice::Analysis full;
        full.ok = true;
        full.ticksPerQuarter = 480;
        full.programs = {{0, 21}, {1, 30}, {2, 34}};
        const QList<int> line = {69, 72, 74, 76, 77, 76, 74, 72};
        for (int i = 0; i < 16; ++i) full.notes << ni(i * 480 + 240, 0, line.at(i % 8), 200);
        full.notes << power << bass;
        GeneratedSplice::Analysis thin = full; // the same without its bass (three notes are no part)
        int bassNotes = 0;
        thin.notes.erase(std::remove_if(thin.notes.begin(), thin.notes.end(),
                                        [&bassNotes](const GeneratedSplice::NoteInfo &n) {
                                            return n.channel == 2 && ++bassNotes > 3;
                                        }),
                         thin.notes.end());
        SongPlan::ScoreInput in;
        in.ticksPerBar = 1920;
        in.sectionBars = 4;
        in.wantedPrograms = {21, 30, 34};
        const SongPlan::Score sFull = SongPlan::scoreVariant(full, in);
        const SongPlan::Score sThin = SongPlan::scoreVariant(thin, in);
        QVERIFY2(sFull.reason.english().contains("3/3 instruments"), qPrintable(sFull.reason.english()));
        QVERIFY2(sThin.reason.english().contains("2/3 instruments"), qPrintable(sThin.reason.english()));
        QVERIFY2(!sFull.reason.english().contains("doubles"), qPrintable(sFull.reason.english()));
        QVERIFY2(sFull.total > sThin.total,
                 qPrintable(QStringLiteral("%1 vs %2").arg(sFull.total).arg(sThin.total)));

        // the same pairs for the score and the summaries: none doubles, bass
        // and guitar move together
        const GeneratedSplice::Metrics m = GeneratedSplice::metrics(full);
        QCOMPARE(m.notes, 64);
        QVERIFY(m.doublings.isEmpty());
        QCOMPARE(m.strongestDoubling.share, 0.0);
        QCOMPARE(m.lockstep.size(), 1);
        QCOMPARE(m.lockstep.first().upper, 1);
        QCOMPARE(m.lockstep.first().lower, 2);
        GeneratedSplice::MetricsScope scope;
        scope.startTick = 1920;       // from bar 2 ...
        scope.endTick = 2 * 1920;     // ... one bar
        scope.placedOnly = true;
        scope.channels = {0, 2};
        const GeneratedSplice::Metrics part = GeneratedSplice::metrics(full, scope);
        QCOMPARE(part.voices.keys(), QList<int>({0, 2}));
        QCOMPARE(part.notes, 8);
        QCOMPARE(part.firstTick, 1920);
        QCOMPARE(part.lastTick, 3 * 480 + 240 + 1920);
    }

    // A continuation's instruments are named by DOCUMENT channel: the model
    // numbers its channels anew, and its own numbers named another instrument
    // (or none) in "X doubles Y".
    void analyze_programsByDocumentChannel() {
        MidiSnippet::Result prompt;
        prompt.ok = true;
        prompt.ticksPerQuarter = 480;
        prompt.channels = {1, 2};
        prompt.programs = {{1, 73}, {2, 48}};
        prompt.notes = {{0, 1, 84}, {0, 2, 40}};
        // document channels 1 (flute) and 2 (strings) come back as channels 0 and 1
        QList<RawEvent> flute = {{0, 0, QByteArray("\xC0\x49", 2)},
                                 {0, 2, note(0, 84, true)}, {400, 1, note(0, 84, false)}};
        QList<RawEvent> strings = {{0, 0, QByteArray("\xC1\x30", 2)},
                                   {0, 2, note(1, 40, true)}, {400, 1, note(1, 40, false)}};
        for (int i = 0; i < 8; ++i) {
            const int at = 1920 + i * 480;
            flute.append({at, 2, note(0, 72 + i, true)});
            flute.append({at + 400, 1, note(0, 72 + i, false)});
            strings.append({at, 2, note(1, 48 + i, true)}); // the flute's line, two octaves down
            strings.append({at + 400, 1, note(1, 48 + i, false)});
        }
        QList<QList<RawEvent>> tracks;
        tracks.append(QList<RawEvent>());
        tracks.append(flute);
        tracks.append(strings);
        const GeneratedSplice::Analysis a = GeneratedSplice::analyze(MidiSnippet::writeSmf(480, tracks), &prompt);
        QVERIFY(a.ok);
        QCOMPARE(a.notes.size(), 16);
        QCOMPARE(a.programs.value(1, -1), 73);
        QCOMPARE(a.programs.value(2, -1), 48);
        QVERIFY(!a.programs.contains(0));

        SongPlan::ScoreInput in;
        in.ticksPerBar = 1920;
        in.sectionBars = 2;
        in.sectionStartTick = 1920;
        in.wantedChannels = {1, 2};
        const SongPlan::Score s = SongPlan::scoreVariant(a, in);
        const QString expected = QStringLiteral("%1 doubles %2 100%")
                                     .arg(MidiFile::gmInstrumentNameEnglish(73), MidiFile::gmInstrumentNameEnglish(48));
        QVERIFY2(s.reason.english().contains(expected), qPrintable(s.reason.english()));
    }

    // The event budget follows what a run writes: the voices of the PROMPT a
    // continuation hears (not the plan's band), within what one run of the
    // model writes at most - and how many bars that fills.
    void budgets_followThePromptAndTheRun() {
        const SongPlan::Plan p = SongPlan::parse(QString::fromUtf8(pirate()));
        QCOMPARE(SongPlan::continuedVoices({0}), 2);          // one voice alone counts as two
        QCOMPARE(SongPlan::continuedVoices({0, 1, 2, 9}), 5); // the drums as two
        // Verse 1 continues an intro of the accordion alone
        QCOMPARE(SongPlan::defaultLength(p, p.sections[1], SongPlan::continuedVoices({0})), 435); // 17 x 4 x 2 x 3.2
        QCOMPARE(SongPlan::defaultLength(p, p.sections[1], 0, 2048), 1306);  // prompt unknown: the whole band
        QCOMPARE(SongPlan::defaultLength(p, p.sections[2], 9, 2048), 1088);  // a compose section has no prompt
        // the most one run writes: twice the Space's on this PC, less on the Orpheus Space
        SongPlan::Section big = p.sections[1];
        big.bars = 32;
        QCOMPARE(SongPlan::defaultLength(p, big, 0, 4096), 2534);     // 33 x 4 x 6 x 3.2
        QCOMPARE(SongPlan::defaultLength(p, big, 0, 2048), 2048);
        QCOMPARE(SongPlan::defaultLength(p, big, 0, 465), 465);
        SongPlan::Section fixed = p.sections[1];
        fixed.length = 900;
        QCOMPARE(SongPlan::defaultLength(p, fixed, 0, 465), 465);
        QCOMPARE(SongPlan::eventsFor(8, 4.0, 6, 1024), 691);
        QCOMPARE(SongPlan::eventsFor(1, 4.0, 1, 1024), 128);
        // the bars one run fills: nine voices on the Space, a band of six on the Orpheus Space
        QCOMPARE(SongPlan::barsFor(1024, 4.0, 9), 12);
        QCOMPARE(SongPlan::barsFor(2048, 4.0, 9), 25);
        QCOMPARE(SongPlan::barsFor(465, 4.0, 6), 8);
        QCOMPARE(SongPlan::barsFor(10, 4.0, 9), 1);
    }

    // A model that writes denser than the default (tv2o-large: about 5 notes
    // per voice and quarter) gets a budget that fits it, and the estimate of
    // what one run writes follows it; a sparse model keeps the defaults. The
    // samples it is learned from are plausible runs only.
    void budgets_followTheLearnedDensity() {
        QCOMPARE(SongPlan::budgetDensity(0.0), SongPlan::kBudgetPerVoiceQuarter); // nothing learned yet
        QCOMPARE(SongPlan::budgetDensity(-1.0), 3.2);
        QCOMPARE(SongPlan::budgetDensity(2.0), 3.2);   // sparser than the default: the default
        QCOMPARE(SongPlan::budgetDensity(5.0), 6.0);   // 20 % slack
        QCOMPARE(SongPlan::writtenDensity(0.0), SongPlan::kEventsPerVoiceQuarter);
        QCOMPARE(SongPlan::writtenDensity(1.5), 2.2);
        QCOMPARE(SongPlan::writtenDensity(5.0), 5.0);
        // "Metal Mozart": 8 bars of 4/4, 5 voices
        QCOMPARE(SongPlan::eventsFor(8, 4.0, 5, 2048), 576);                                // 9 x 4 x 5 x 3.2
        QCOMPARE(SongPlan::eventsFor(8, 4.0, 5, 2048, SongPlan::budgetDensity(5.0)), 1080); // 9 x 4 x 5 x 6
        QCOMPARE(SongPlan::eventsFor(8, 4.0, 5, 1024, SongPlan::budgetDensity(5.0)), 1024); // never past the run
        QCOMPARE(SongPlan::barsFor(2048, 4.0, 5), 46);                                      // 2048 / 44
        QCOMPARE(SongPlan::barsFor(2048, 4.0, 5, SongPlan::writtenDensity(5.0)), 20);       // 2048 / 100
        QCOMPARE(SongPlan::barsFor(465, 4.0, 5, SongPlan::writtenDensity(5.0)), 4);         // the Orpheus Space
        const SongPlan::Plan p = SongPlan::parse(QString::fromUtf8(pirate()));
        QCOMPARE(SongPlan::defaultLength(p, p.sections[2], 0, 2048, SongPlan::budgetDensity(5.0)), 2040); // 17x4x5x6
        QCOMPARE(SongPlan::defaultLength(p, p.sections[2], 0, 2048, SongPlan::budgetDensity(0.0)), 1088);

        // one run's density: notes per voice and quarter over the bars it covered
        QCOMPARE(SongPlan::densitySample(560, 7, 8, 4.0, 5), 4.0);           // 560 / (7 x 4 x 5)
        QCOMPARE(SongPlan::densitySample(40, 8, 8, 4.0, 1), -1.0);           // too few notes to say anything
        QCOMPARE(SongPlan::densitySample(200, 3, 8, 4.0, 5), -1.0);          // stopped early on its own
        QCOMPARE(SongPlan::densitySample(200, 3, 8, 4.0, 5, 256), 200.0 / 60.0); // ... unless its budget ran out
        QCOMPARE(SongPlan::densitySample(200, 4, 8, 4.0, 0), -1.0);          // no voices
        QCOMPARE(SongPlan::densitySample(100, 1, 1, 4.0, 1), -1.0);          // 25 per voice and quarter: an error
        // the moving average per model
        QCOMPARE(SongPlan::nextDensity(0.0, 5.0), 5.0);   // the first sample is the value
        QCOMPARE(SongPlan::nextDensity(5.0, 3.0), 4.4);   // 5 + 0.3 x (3 - 5)
        QCOMPARE(SongPlan::nextDensity(4.4, -1.0), 4.4);  // an implausible sample changes nothing
    }

    // A section whose kept variant stops early: the next run continues from
    // the first empty bar and writes exactly the missing bars - at most two
    // runs, and none after one that added nothing.
    void fill_nextRunWritesTheMissingBars() {
        const int tpb = 1920, start = 2 * tpb, end = start + 8 * tpb;
        SongPlan::FillStep f = SongPlan::nextFill(start, end, tpb, 2, 0);
        QVERIFY(f.ok());
        QCOMPARE(f.fromTick, start + 6 * tpb);
        QCOMPARE(f.bars, 2);
        // the second run, for the bar the first one did not reach
        f = SongPlan::nextFill(start, end, tpb, 1, 1, 40);
        QVERIFY(f.ok());
        QCOMPARE(f.fromTick, start + 7 * tpb);
        QCOMPARE(f.bars, 1);
        QVERIFY(!SongPlan::nextFill(start, end, tpb, 0, 0).ok());     // the section is full
        QVERIFY(!SongPlan::nextFill(start, end, tpb, 1, 2, 40).ok()); // two runs are the most
        QVERIFY(!SongPlan::nextFill(start, end, tpb, 2, 1, 0).ok());  // the run before gained nothing
        QVERIFY(!SongPlan::nextFill(start, end, tpb, 8, 0).ok());     // nothing of it to continue from
        QVERIFY(!SongPlan::nextFill(start, end, tpb, 12, 0).ok());
        QVERIFY(!SongPlan::nextFill(start, end, 0, 2, 0).ok());
        QCOMPARE(SongPlan::kMaxFillRuns, 2);
    }

    // A run on this PC stops each variant once it has passed the music asked
    // for: the section's quarter notes and half a bar more (at least one
    // quarter), counted from where the prompt's window ends.
    void stop_sectionLengthWithAMargin() {
        // 8 bars of 4/4 at 480 tpq: 32 quarters, 2 more
        QCOMPARE(SongBuilder::stopQuarters(8 * 1920, 480, 4.0), 34.0);
        // 3/4: half a bar is a quarter and a half
        QCOMPARE(SongBuilder::stopQuarters(4 * 1440, 480, 3.0), 13.5);
        // 2/4 and smaller: never less than a quarter
        QCOMPARE(SongBuilder::stopQuarters(2 * 960, 480, 2.0), 5.0);
        QCOMPARE(SongBuilder::stopQuarters(3 * 720, 480, 1.5), 5.5);
        // the song's own resolution
        QCOMPARE(SongBuilder::stopQuarters(4 * 768, 192, 4.0), 18.0);
        // nothing to write: no stop
        QCOMPARE(SongBuilder::stopQuarters(0, 480, 4.0), 0.0);
        QCOMPARE(SongBuilder::stopQuarters(-480, 480, 4.0), 0.0);
        // the prompt's window: from its first bar to where the section begins
        MidiSnippet::Result prompt;
        prompt.startTick = 4 * 1920;
        prompt.endTick = 12 * 1920;
        prompt.ticksPerQuarter = 480;
        QCOMPARE(SongBuilder::promptEndQuarters(prompt), 32.0);
        prompt.startTick = prompt.endTick;
        QCOMPARE(SongBuilder::promptEndQuarters(prompt), 0.0);
    }

    // The gap is read from the document, as the score counts it: pitched notes
    // cover the bars they sound in, drums count only when nothing pitched
    // plays, and only notes that start in the section are its own.
    void emptyBarsAtEnd_readsTheDocument() {
        SongPlan::Plan p = SongPlan::parse(QString::fromUtf8(pirate()));
        const SongAssembly::BandLayout layout = SongAssembly::layoutFor(p);
        MidiFile *song = load(SongAssembly::emptySongSmf(p, layout));
        QVERIFY(song);
        const QHash<int, MidiTrack *> tracks = SongAssembly::bandTracks(song, layout);
        const int tpb = 1920, start = tpb, end = start + 4 * tpb; // a section of bars 2-5
        QCOMPARE(SongAssembly::emptyBarsAtEnd(song, start, end, tpb), 4); // nothing there
        song->channel(9)->insertNote(36, start + 3 * tpb, start + 3 * tpb + 30, 100, tracks.value(9), false);
        QCOMPARE(SongAssembly::emptyBarsAtEnd(song, start, end, tpb), 0); // drums alone count
        // the fiddle from the section's first bar, held into its second: the pitched notes decide
        song->channel(1)->insertNote(64, start, start + tpb + 960, 90, tracks.value(1), false);
        QCOMPARE(SongAssembly::emptyBarsAtEnd(song, start, end, tpb), 2);
        // a note that ends where a bar begins does not sound in it
        song->channel(2)->insertNote(50, start + tpb, start + 2 * tpb, 90, tracks.value(2), false);
        QCOMPARE(SongAssembly::emptyBarsAtEnd(song, start, end, tpb), 2);
        // only some channels: the guitar's, a silent one, the drums alone
        QCOMPARE(SongAssembly::emptyBarsAtEnd(song, start, end, tpb, {2}), 2);
        QCOMPARE(SongAssembly::emptyBarsAtEnd(song, start, end, tpb, {3}), 4);
        QCOMPARE(SongAssembly::emptyBarsAtEnd(song, start, end, tpb, {9}), 0);
        // a note of the bars before that sounds into the section is not the section's
        song->channel(0)->insertNote(60, 0, start + 3 * tpb, 90, tracks.value(0), false);
        QCOMPARE(SongAssembly::emptyBarsAtEnd(song, start, end, tpb), 2);
    }

    // The section's variant and the runs that fill its end are one undo step;
    // an edit made in between is never swallowed into it.
    void growingUndoStep_theFillsJoinTheSection() {
        const Band b = songWithFiddle();
        QVERIFY(b.song);
        MidiFile *song = b.song;
        Protocol *protocol = song->protocol();
        const int steps = protocol->stepsBack();
        const QString label = QStringLiteral("Song: Chorus (v3)");
        // a part that writes the fiddle (channel 1) from \a from to the range's end
        auto part = [&b](const QList<int> &pitches, int from) {
            const QByteArray smf = variantSmf(pitches);
            return [&b, smf, from]() {
                MidiFile *variant = MidiFile::fromSmf(smf);
                if (!variant) return -1;
                const int notes = SongAssembly::placeComposed(b.song, variant, b.layout, b.tracks, from, kEnd,
                                                              QStringLiteral("Song: Chorus (end, v1)"));
                MidiFile::destroyDetached(variant);
                return notes;
            };
        };
        GrowingUndoStep none;
        QCOMPARE(none.add(part({79}, kStart)), -1); // nothing started
        QCOMPARE(protocol->stepsBack(), steps);

        QCOMPARE(fillWith(b, {74, 76}, label)(), 2); // the section's variant: one step
        QCOMPARE(protocol->stepsBack(), steps + 1);
        GrowingUndoStep section;
        section.start(song, label);
        QVERIFY(section.isLast());
        bool joined = false;
        QCOMPARE(section.add(part({79}, kStart + 1920), &joined), 1);
        QVERIFY(joined);
        QCOMPARE(protocol->stepsBack(), steps + 1); // still one step, named as the section's
        QCOMPARE(protocol->undoStep(steps)->description(), label);
        // undone and redone by hand: still the section's step
        protocol->undo(false);
        protocol->redo(false);
        QVERIFY(section.isLast());
        QCOMPARE(section.add(part({81}, kStart + 2880), &joined), 1);
        QVERIFY(joined);
        QCOMPARE(protocol->stepsBack(), steps + 1);
        // a part that writes nothing records nothing
        QCOMPARE(section.add([]() { return 0; }, &joined), 0);
        QVERIFY(!joined);
        QCOMPARE(protocol->stepsBack(), steps + 1);
        // one undo takes the whole section back
        protocol->undo(false);
        QCOMPARE(pitchesOn(song, 1), QList<int>({62, 64, 65, 67}));
        QCOMPARE(protocol->stepsBack(), steps);

        // an edit in between: the fill becomes a step of its own, the next part joins that one
        QCOMPARE(fillWith(b, {74}, label)(), 1);
        section.start(song, label);
        userStep(b);
        QVERIFY(!section.isLast());
        const int before = protocol->stepsBack();
        QCOMPARE(section.add(part({79}, kStart + 1920), &joined), 1);
        QVERIFY(!joined);
        QCOMPARE(protocol->stepsBack(), before + 1);
        QVERIFY(section.isLast());
        QCOMPARE(section.add(part({81}, kStart + 2880), &joined), 1);
        QVERIFY(joined);
        QCOMPARE(protocol->stepsBack(), before + 1);
        protocol->undo(false); // the two fills - the variant and the edit stay
        QVERIFY(!noteWith(song, 1, 79));
        QVERIFY(!noteWith(song, 1, 81));
        QVERIFY(noteWith(song, 1, 74));
        QCOMPARE(pitchesOn(song, 2), QList<int>({40}));

        // started with a step that is not the last one: the first part stays apart
        GrowingUndoStep late;
        late.start(song, label, false);
        QVERIFY(!late.isLast());
        section.clear();
        QVERIFY(!section.isLast());
    }

    // Asked before a picked variant is kept: is its step still the last one?
    void tentative_stepIsLast_beforeKeep() {
        const Band b = songWithFiddle();
        QVERIFY(b.song);
        const QString label = QStringLiteral("Creator: bars 2-3 (v1)");
        TentativePlacement placement;
        QVERIFY(!placement.stepIsLast());
        QCOMPARE(placement.place(b.song, 0, label, kStart, kEnd, {1}, fillWith(b, {74, 76}, label)), 2);
        QVERIFY(placement.stepIsLast());
        userStep(b);
        QVERIFY(!placement.stepIsLast());
        placement.keep();
        QVERIFY(!placement.stepIsLast());
    }

    // ---- 5. assembly -----------------------------------------------------------------

    // Phase 54, the display bridge: with a translation of the GM names
    // installed, the song file still gets the English track names, and the
    // English accessors stay English while the display ones are translated.
    void emptySong_trackNamesStayEnglishUnderATranslation() {
        class GermanGmNames : public QTranslator {
        public:
            QString translate(const char *context, const char *source, const char *, int) const override {
                if (qstrcmp(context, "MidiFile") != 0) return QString();
                if (qstrcmp(source, "Accordion") == 0) return QStringLiteral("Akkordeon");
                if (qstrcmp(source, "Channel Volume (MSB)") == 0) return QStringLiteral("Kanallautstärke (MSB)");
                return QString();
            }
            bool isEmpty() const override { return false; }
        };
        GermanGmNames german;
        QVERIFY(QCoreApplication::installTranslator(&german));
        QCOMPARE(MidiFile::gmInstrumentName(21), QStringLiteral("Akkordeon"));
        QCOMPARE(MidiFile::instrumentName(21), QStringLiteral("Akkordeon"));
        QCOMPARE(MidiFile::gmInstrumentNameEnglish(21), QStringLiteral("Accordion"));
        QCOMPARE(MidiFile::instrumentNameEnglish(21), QStringLiteral("Accordion"));
        QCOMPARE(MidiFile::controlChangeName(7), QStringLiteral("Kanallautstärke (MSB)"));
        QCOMPARE(MidiFile::controlChangeNameEnglish(7), QStringLiteral("Channel Volume (MSB)"));

        const SongPlan::Plan p = SongPlan::parse(QString::fromUtf8(pirate()));
        const SongAssembly::BandLayout layout = SongAssembly::layoutFor(p);
        const QByteArray smf = SongAssembly::emptySongSmf(p, layout);
        // the plan summary the AI reads names the band in English too (D4)
        const QString described = SongPlan::describe(p);
        QCoreApplication::removeTranslator(&german);
        QVERIFY2(described.contains(QStringLiteral("Accordion")), qPrintable(described));
        QVERIFY2(!described.contains(QStringLiteral("Akkordeon")), qPrintable(described));
        QVERIFY(smf.contains("Accordion"));
        QVERIFY(!smf.contains("Akkordeon"));
    }

    void emptySong_layoutTracksAndConductor() {
        SongPlan::Plan p = SongPlan::parse(QString::fromUtf8(pirate()));
        QList<int> band;
        for (int i = 0; i < 10; ++i) band << i * 8; // 10 instruments: channels skip 9
        SongPlan::Plan big = p;
        big.band = band;
        const SongAssembly::BandLayout bigLayout = SongAssembly::layoutFor(big);
        QCOMPARE(bigLayout.channels, QList<int>({0, 1, 2, 3, 4, 5, 6, 7, 8, 10}));
        QCOMPARE(bigLayout.channelForProgram(9), 1);     // same family as 8
        QCOMPARE(bigLayout.channelForProgram(127), -1);  // family 15 not in the band

        const SongAssembly::BandLayout layout = SongAssembly::layoutFor(p);
        QCOMPARE(layout.channels, QList<int>({0, 1, 2, 3}));
        QVERIFY(layout.drums);
        QCOMPARE(layout.drumProgram, 16); // Power
        MidiFile *song = load(SongAssembly::emptySongSmf(p, layout));
        QVERIFY(song);
        QCOMPARE(song->ticksPerQuarter(), 480);
        QCOMPARE(song->numTracks(), 6); // conductor + 4 + drums
        // Document content: the English name (Phase 54).
        QCOMPARE(song->track(1)->name(), MidiFile::gmInstrumentNameEnglish(21));
        QCOMPARE(song->track(5)->name(), QStringLiteral("Drums"));
        QCOMPARE(song->channel(1)->progAtTick(0), 110);
        QCOMPARE(song->channel(9)->progAtTick(0), 16);
        int bpm = 0;
        for (MidiEvent *ev : song->channel(17)->eventMap()->values()) {
            if (auto *t = dynamic_cast<TempoChangeEvent *>(ev)) bpm = t->beatsPerQuarter();
        }
        QCOMPARE(bpm, 170);
        int num = 0, denum = 0;
        song->meterAt(0, &num, &denum);
        QCOMPARE(num, 4);
        bool keyFound = false;
        for (MidiEvent *ev : song->channel(16)->eventMap()->values()) {
            if (auto *k = dynamic_cast<KeySignatureEvent *>(ev)) keyFound = k->tonality() == -1 && k->minor();
        }
        QVERIFY(keyFound);
        const QHash<int, MidiTrack *> tracks = SongAssembly::bandTracks(song, layout);
        QCOMPARE(tracks.size(), 5);
        QCOMPARE(tracks.value(2), song->track(3));
        QCOMPARE(tracks.value(9), song->track(5));
        QCOMPARE(SongAssembly::ticksPerBar(song, p), 1920);
    }

    void placeComposed_byProgramCutAtTheEnd() {
        SongPlan::Plan p = SongPlan::parse(QString::fromUtf8(pirate()));
        const SongAssembly::BandLayout layout = SongAssembly::layoutFor(p); // 21 ch0, 110 ch1, 30 ch2, 34 ch3
        MidiFile *song = load(SongAssembly::emptySongSmf(p, layout));
        const QHash<int, MidiTrack *> tracks = SongAssembly::bandTracks(song, layout);
        // The variant: fiddle (110) on ITS ch 0, overdriven guitar (29 ~ family of 30) on ch 1,
        // a choir (52 - no family in the band) on ch 2, drums on 9.
        QList<QList<RawEvent>> t;
        t.append(QList<RawEvent>());
        t.append({{0, 0, QByteArray("\xC0\x6E", 2)}, {0, 2, note(0, 74, true)}, {400, 1, note(0, 74, false)},
                  {3840, 2, note(0, 76, true)}, {4400, 1, note(0, 76, false)}}); // 2nd note past 2 bars
        t.append({{0, 0, QByteArray("\xC1\x1D", 2)}, {1900, 2, note(1, 50, true)}, {2500, 1, note(1, 50, false)}});
        t.append({{0, 0, QByteArray("\xC2\x34", 2)}, {0, 2, note(2, 60, true)}, {100, 1, note(2, 60, false)}});
        t.append({{0, 2, note(9, 36, true)}, {30, 1, note(9, 36, false)}});
        MidiFile *variant = load(MidiSnippet::writeSmf(480, t));
        QVERIFY(variant);
        const int start = 1920, end = 1920 + 2 * 1920; // bars 2-3
        const int steps = song->protocol()->stepsBack();
        const int placed = SongAssembly::placeComposed(song, variant, layout, tracks, start, end,
                                                       QStringLiteral("Song: Chorus (v1)"));
        QCOMPARE(placed, 3); // fiddle 74, guitar 50, drum; the choir and the late fiddle note dropped
        QCOMPARE(song->protocol()->stepsBack(), steps + 1);
        const QList<NoteOnEvent *> fiddle = notesOn(song, 1);
        QCOMPARE(fiddle.size(), 1);
        QCOMPARE(fiddle[0]->midiTime(), 1920);
        QCOMPARE(fiddle[0]->track(), tracks.value(1));
        const QList<NoteOnEvent *> guitar = notesOn(song, 2);
        QCOMPARE(guitar.size(), 1);
        QCOMPARE(guitar[0]->midiTime(), 1920 + 1900);
        QCOMPARE(guitar[0]->offEvent()->midiTime(), 1920 + 2500);
        QCOMPARE(notesOn(song, 9).size(), 1);
        QVERIFY(notesOn(song, 0).isEmpty());
        QVERIFY(notesOn(song, 3).isEmpty());
    }

    void placeComposed_fromTheEntryBar() {
        SongPlan::Plan p = SongPlan::parse(QString::fromUtf8(pirate()));
        const SongAssembly::BandLayout layout = SongAssembly::layoutFor(p);
        MidiFile *song = load(SongAssembly::emptySongSmf(p, layout));
        const QHash<int, MidiTrack *> tracks = SongAssembly::bandTracks(song, layout);
        // count-in: a snare in bar 1; the fiddle from bar 2 (to bar 4), a kick in bar 2
        QList<QList<RawEvent>> t;
        t.append(QList<RawEvent>());
        t.append({{0, 0, QByteArray("\xC0\x6E", 2)}, {1920, 2, note(0, 74, true)}, {2400, 1, note(0, 74, false)},
                  {5760, 2, note(0, 76, true)}, {6000, 1, note(0, 76, false)}});
        t.append({{480, 2, note(9, 38, true)}, {500, 1, note(9, 38, false)},
                  {1920, 2, note(9, 36, true)}, {1950, 1, note(9, 36, false)}});
        MidiFile *variant = load(MidiSnippet::writeSmf(480, t));
        QVERIFY(variant);
        const int start = 7680, end = 7680 + 2 * 1920; // a 2-bar section at bar 5
        const int placed = SongAssembly::placeComposed(song, variant, layout, tracks, start, end,
                                                       QStringLiteral("Song: Chorus (v1)"), 1920);
        QCOMPARE(placed, 2); // fiddle 74 + kick; the count-in snare and the note past 2 bars left out
        const QList<NoteOnEvent *> fiddle = notesOn(song, 1);
        QCOMPARE(fiddle.size(), 1);
        QCOMPARE(fiddle[0]->midiTime(), start);
        QCOMPARE(fiddle[0]->offEvent()->midiTime(), start + 480);
        const QList<NoteOnEvent *> drums = notesOn(song, 9);
        QCOMPARE(drums.size(), 1);
        QCOMPARE(drums[0]->note(), 36);
        QCOMPARE(drums[0]->midiTime(), start);
    }

    // One band track per variant part: an extra instrument of the band's
    // family is left out (and said), not merged into the band instrument's
    // track; two band channels of one program each take a part of their own.
    void placeComposed_onePartPerTrack() {
        SongAssembly::BandLayout duet;
        duet.programs = {40, 40, 30};
        duet.channels = {0, 1, 2};
        const QHash<int, int> parts = duet.assign({{0, 40}, {1, 40}, {3, 30}, {4, 29}});
        QCOMPARE(parts.value(0, -1), 0);
        QCOMPARE(parts.value(1, -1), 1); // the second violin's own channel, not the first one's
        QCOMPARE(parts.value(3, -1), 2);
        QVERIFY(!parts.contains(4));     // the overdriven guitar: the distortion track is taken
        // the family fallback only without an exact match
        QCOMPARE(duet.assign({{5, 29}}).value(5, -1), 2);

        SongPlan::Plan p = SongPlan::parse(QString::fromUtf8(pirate()));
        const SongAssembly::BandLayout layout = SongAssembly::layoutFor(p); // 21 ch0, 110 ch1, 30 ch2, 34 ch3
        MidiFile *song = load(SongAssembly::emptySongSmf(p, layout));
        const QHash<int, MidiTrack *> tracks = SongAssembly::bandTracks(song, layout);
        // the variant: distortion guitar (30) on its ch 0 and an overdriven one (29) on its ch 3
        QList<QList<RawEvent>> t;
        t.append(QList<RawEvent>());
        t.append({{0, 0, QByteArray("\xC0\x1E", 2)}, {0, 2, note(0, 52, true)}, {400, 1, note(0, 52, false)}});
        t.append({{0, 0, QByteArray("\xC3\x1D", 2)}, {0, 2, note(3, 64, true)}, {400, 1, note(3, 64, false)}});
        MidiFile *variant = load(MidiSnippet::writeSmf(480, t));
        QVERIFY(variant);
        QList<int> leftOut;
        const int placed = SongAssembly::placeComposed(song, variant, layout, tracks, 0, 1920,
                                                       QStringLiteral("Song: Intro (v1)"), 0, {}, &leftOut);
        QCOMPARE(placed, 1);
        QCOMPARE(pitchesOn(song, 2), QList<int>({52}));
        QCOMPARE(leftOut, QList<int>({29}));
        GeneratedSplice::Analysis a;
        a.ok = true;
        a.ticksPerQuarter = 480;
        a.programs = {{0, 30}, {3, 29}};
        a.notes << ni(0, 0, 52) << ni(0, 3, 64);
        QCOMPARE(SongAssembly::composedChannels(a, layout), QSet<int>({0, 9})); // the score leaves it out too
    }

    // A held note of an earlier section that the new section strikes again
    // ends there: two notes of one pitch on one channel would cut each other.
    void placeComposed_endsAHeldNoteAtItsRestrike() {
        SongPlan::Plan p = SongPlan::parse(QString::fromUtf8(pirate()));
        const SongAssembly::BandLayout layout = SongAssembly::layoutFor(p);
        MidiFile *song = load(SongAssembly::emptySongSmf(p, layout));
        const QHash<int, MidiTrack *> tracks = SongAssembly::bandTracks(song, layout);
        song->channel(1)->insertNote(74, 0, 2400, 90, tracks.value(1), false); // into the next section
        song->channel(1)->insertNote(76, 1920, 2000, 90, tracks.value(1), false); // in the range: replaced
        QList<QList<RawEvent>> t;
        t.append(QList<RawEvent>());
        t.append({{0, 0, QByteArray("\xC0\x6E", 2)}, {0, 2, note(0, 74, true)}, {300, 1, note(0, 74, false)},
                  {0, 2, note(0, 76, true)}, {100, 1, note(0, 76, false)}});
        MidiFile *variant = load(MidiSnippet::writeSmf(480, t));
        QVERIFY(variant);
        // (as a Creator pick places it: the range's own notes are taken out right after)
        const int placed = SongAssembly::placeComposed(song, variant, layout, tracks, 1920, 3840,
                                                       QStringLiteral("Song: Verse (v1)"), 0, {}, nullptr, true);
        QCOMPARE(placed, 2); // the 76 the range held does not keep the new one out: the caller replaces it
        QList<QPair<int, int>> fiddle74;
        for (NoteOnEvent *on : notesOn(song, 1)) {
            if (on->note() == 74) fiddle74.append({on->midiTime(), on->offEvent()->midiTime()});
        }
        QCOMPARE(fiddle74, (QList<QPair<int, int>>{{0, 1920}, {1920, 2220}}));
        song->protocol()->undo(false);
        QCOMPARE(noteWith(song, 1, 74)->offEvent()->midiTime(), 2400);
    }

    void emptySong_titleInUtf8CutOnACharacter() {
        SongPlan::Plan p = SongPlan::parse(QString::fromUtf8(pirate()));
        // 5 + 50 * 3 bytes: cut at 120 bytes, before the character that would not fit whole
        p.title = QStringLiteral("Song ") + QString(50, QChar(0x66F2));
        const SongAssembly::BandLayout layout = SongAssembly::layoutFor(p);
        MidiFile *song = load(SongAssembly::emptySongSmf(p, layout));
        QVERIFY(song);
        QCOMPARE(song->track(0)->name(), QStringLiteral("Song ") + QString(38, QChar(0x66F2)));
    }

    void placeContinuation_intoExistingTracks() {
        SongPlan::Plan p = SongPlan::parse(QString::fromUtf8(pirate()));
        const SongAssembly::BandLayout layout = SongAssembly::layoutFor(p);
        MidiFile *song = load(SongAssembly::emptySongSmf(p, layout));
        const QHash<int, MidiTrack *> tracks = SongAssembly::bandTracks(song, layout);
        // prompt: one note on the song's ch 1 in bar 1; window at 0, 480 tpq
        MidiSnippet::Result prompt;
        prompt.ok = true;
        prompt.ticksPerQuarter = 480;
        prompt.startTick = 0;
        prompt.endTick = 1920;
        prompt.channels = {1};
        prompt.trackNames = {{1, QStringLiteral("Fiddle")}};
        prompt.notes = {{0, 1, 62}};
        QList<QList<RawEvent>> t;
        t.append(QList<RawEvent>());
        t.append({{0, 2, note(0, 62, true)}, {400, 1, note(0, 62, false)},       // the prompt note
                  {1500, 2, note(0, 63, true)}, {1700, 1, note(0, 63, false)},   // before the section
                  {1920, 2, note(0, 64, true)}, {2300, 1, note(0, 64, false)},   // in it
                  {3800, 2, note(0, 65, true)}, {4200, 1, note(0, 65, false)}}); // cut at the end
        MidiFile *variant = load(MidiSnippet::writeSmf(480, t));
        QVERIFY(variant);
        const GeneratedSplice::Plan plan = GeneratedSplice::plan(variant, prompt, QStringLiteral("v1"));
        QVERIFY2(plan.ok, qPrintable(plan.error.english()));
        const int tracksBefore = song->numTracks();
        const int placed = SongAssembly::placeContinuation(song, plan, prompt, tracks, 1920, 3840,
                                                           QStringLiteral("Song: Verse (v1)"));
        QCOMPARE(placed, 2);
        QCOMPARE(song->numTracks(), tracksBefore); // no new tracks
        const QList<NoteOnEvent *> fiddle = notesOn(song, 1);
        QCOMPARE(fiddle.size(), 2);
        QCOMPARE(fiddle[0]->midiTime(), 1920);
        QCOMPARE(fiddle[0]->track(), tracks.value(1));
        QCOMPARE(fiddle[1]->midiTime(), 3800);
        QCOMPARE(fiddle[1]->offEvent()->midiTime(), 3840); // cut at the section end

        // a variation: the same continuation lands 4 bars later (shift)
        const int moved = SongAssembly::placeContinuation(song, plan, prompt, tracks, 1920 + 7680, 3840 + 7680,
                                                          QStringLiteral("Song: Verse 2 (v1)"), 7680);
        QCOMPARE(moved, 2);
        const QList<NoteOnEvent *> after = notesOn(song, 1);
        QCOMPARE(after.size(), 4);
        QCOMPARE(after[2]->midiTime(), 1920 + 7680);
        QCOMPARE(after[3]->offEvent()->midiTime(), 3840 + 7680);

        // the section's own band: channel 1 is not in it - nothing placed
        const int none = SongAssembly::placeContinuation(song, plan, prompt, tracks, 1920 + 15360, 3840 + 15360,
                                                         QStringLiteral("Song: Bridge (v1)"), 15360, {0, 9});
        QCOMPARE(none, 0);
        QCOMPARE(notesOn(song, 1).size(), 4);
    }

    // The Song Builder does not clear a section's bars: a note written there
    // by hand stays, and a new note on its key and onset is left out. Only a
    // caller that takes the range's notes out right after (a Creator pick)
    // passes rangeReplaced.
    void placeContinuation_keepsWhatTheRangeHolds() {
        SongPlan::Plan p = SongPlan::parse(QString::fromUtf8(pirate()));
        const SongAssembly::BandLayout layout = SongAssembly::layoutFor(p);
        MidiFile *song = load(SongAssembly::emptySongSmf(p, layout));
        const QHash<int, MidiTrack *> tracks = SongAssembly::bandTracks(song, layout);
        song->channel(1)->insertNote(64, 1920, 2100, 90, tracks.value(1), false); // written by hand
        MidiSnippet::Result prompt;
        prompt.ok = true;
        prompt.ticksPerQuarter = 480;
        prompt.startTick = 0;
        prompt.endTick = 1920;
        prompt.channels = {1};
        prompt.trackNames = {{1, QStringLiteral("Fiddle")}};
        prompt.notes = {{0, 1, 62}};
        QList<QList<RawEvent>> t;
        t.append(QList<RawEvent>());
        t.append({{0, 2, note(0, 62, true)}, {400, 1, note(0, 62, false)},       // the prompt note
                  {1920, 2, note(0, 64, true)}, {2300, 1, note(0, 64, false)},   // the hand-written key
                  {2880, 2, note(0, 67, true)}, {3200, 1, note(0, 67, false)}});
        MidiFile *variant = load(MidiSnippet::writeSmf(480, t));
        QVERIFY(variant);
        const GeneratedSplice::Plan plan = GeneratedSplice::plan(variant, prompt, QStringLiteral("v1"));
        QVERIFY2(plan.ok, qPrintable(plan.error.english()));
        const int placed = SongAssembly::placeContinuation(song, plan, prompt, tracks, 1920, 3840,
                                                           QStringLiteral("Song: Verse (v1)"));
        QCOMPARE(placed, 1);
        int sixtyFours = 0;
        for (NoteOnEvent *on : notesOn(song, 1)) {
            if (on->midiTime() == 1920 && on->note() == 64) ++sixtyFours;
        }
        QCOMPARE(sixtyFours, 1); // never two notes on one key at one onset
        song->protocol()->undo(false);
        // the range is replaced right after: its own notes are no reason to leave one out
        const int replacing = SongAssembly::placeContinuation(song, plan, prompt, tracks, 1920, 3840,
                                                              QStringLiteral("Creator (v1)"), 0, {}, true);
        QCOMPARE(replacing, 2);
    }

    // A variation's first bars play its own band: repeatSection() copies only
    // the channels asked for.
    void repeatSection_onlyTheChannelsAskedFor() {
        SongPlan::Plan p = SongPlan::parse(QString::fromUtf8(pirate()));
        const SongAssembly::BandLayout layout = SongAssembly::layoutFor(p);
        MidiFile *song = load(SongAssembly::emptySongSmf(p, layout));
        const QHash<int, MidiTrack *> tracks = SongAssembly::bandTracks(song, layout);
        song->channel(1)->insertNote(62, 0, 400, 90, tracks.value(1), false);
        song->channel(9)->insertNote(36, 0, 30, 100, tracks.value(9), false);
        const int copied = SongAssembly::repeatSection(song, 0, 1920, 3840, 0, QStringLiteral("Song: Verse 2"), {1});
        QCOMPARE(copied, 1);
        QCOMPARE(notesOn(song, 1).size(), 2);
        QCOMPARE(notesOn(song, 9).size(), 1);
    }

    // A channel without a program change plays program 0: a wanted Acoustic
    // Grand Piano is there. Drums alone have no pitch classes - the song's
    // harmony is not judged on them ("fits the song 0%").
    void scoreVariant_defaultProgramAndDrumsOnly() {
        GeneratedSplice::Analysis piano;
        piano.ok = true;
        piano.ticksPerQuarter = 480;
        for (int i = 0; i < 16; ++i) piano.notes << ni(i * 480, 0, 60 + (i % 5) * 2, 400); // no program change
        SongPlan::ScoreInput in;
        in.ticksPerBar = 1920;
        in.sectionBars = 4;
        in.wantedPrograms = {0};
        const SongPlan::Score s = SongPlan::scoreVariant(piano, in);
        QVERIFY2(s.reason.english().contains("1/1 instruments"), qPrintable(s.reason.english()));

        GeneratedSplice::Analysis beat;
        beat.ok = true;
        beat.ticksPerQuarter = 480;
        for (int i = 0; i < 16; ++i) {
            beat.notes << ni(i * 480, 9, i % 2 ? 38 : 36, 30);
            beat.notes << ni(i * 480 + 240, 9, 42, 30);
        }
        SongPlan::ScoreInput drums;
        drums.ticksPerBar = 1920;
        drums.sectionBars = 4;
        drums.wantDrums = true;
        drums.placedOnly = true;
        drums.placedChannels = {9};
        drums.wantedChannels = {9};
        drums.songProfile = {1, 0, 6, 0, 2, 4, 0, 2, 0, 5, 2, 0};
        const SongPlan::Score d = SongPlan::scoreVariant(beat, drums);
        QVERIFY2(!d.reason.english().contains("fits the song"), qPrintable(d.reason.english()));
        drums.songProfile.clear();
        QCOMPARE(SongPlan::scoreVariant(beat, drums).total, d.total); // the same with or without a song so far
    }

    // A variation with "bars": null has the original's length, as one without bars.
    void parse_varyWithNullBarsTakesTheOriginalsLength() {
        const SongPlan::Plan p = SongPlan::parse(QStringLiteral(
            "{\"title\": \"T\", \"bpm\": 120, \"key\": \"C\", \"band\": [0], \"sections\": ["
            "{\"name\": \"A\", \"bars\": 12, \"source\": \"compose\"},"
            "{\"name\": \"B\", \"bars\": null, \"source\": \"vary\", \"of\": \"A\"}]}"));
        QVERIFY2(p.ok, qPrintable(p.error.english()));
        QCOMPARE(p.sections[1].source, Source::Vary);
        QCOMPARE(p.sections[1].bars, 12);
    }

    void pitchClassProfile_ofTheSongSoFar() {
        SongPlan::Plan p = SongPlan::parse(QString::fromUtf8(pirate()));
        const SongAssembly::BandLayout layout = SongAssembly::layoutFor(p);
        MidiFile *song = load(SongAssembly::emptySongSmf(p, layout));
        QVERIFY(SongAssembly::pitchClassProfile(song, 0, 1920).isEmpty()); // nothing pitched yet
        song->channel(0)->insertNote(62, 0, 960, 90, song->track(1), false);     // D, 960 ticks
        song->channel(1)->insertNote(65, 480, 960, 90, song->track(2), false);   // F, 480
        song->channel(9)->insertNote(36, 0, 480, 90, song->track(5), false);     // drums: ignored
        song->channel(0)->insertNote(69, 1800, 2400, 90, song->track(1), false); // A, 120 inside
        const QVector<double> pc = SongAssembly::pitchClassProfile(song, 0, 1920);
        QCOMPARE(pc.size(), 12);
        QCOMPARE(pc[2], 960.0);
        QCOMPARE(pc[5], 480.0);
        QCOMPARE(pc[9], 120.0);
        QCOMPARE(pc[0], 0.0);
        // from 1000 on only the A sounds (the D ended at 960)
        const QVector<double> late = SongAssembly::pitchClassProfile(song, 1000, 3000);
        QCOMPARE(late[2], 0.0);
        QCOMPARE(late[9], 600.0);
        // a note held for 20 bars still sounds in bar 12, however long ago it started
        song->channel(2)->insertNote(64, 0, 20 * 1920, 90, song->track(3), false);
        const QVector<double> held = SongAssembly::pitchClassProfile(song, 11 * 1920, 12 * 1920);
        QCOMPARE(held.size(), 12);
        QCOMPARE(held[4], 1920.0);
    }

    void repeatSection_transposesPitchedNotesOnly() {
        SongPlan::Plan p = SongPlan::parse(QString::fromUtf8(pirate()));
        const SongAssembly::BandLayout layout = SongAssembly::layoutFor(p);
        MidiFile *song = load(SongAssembly::emptySongSmf(p, layout));
        const QHash<int, MidiTrack *> tracks = SongAssembly::bandTracks(song, layout);
        song->channel(1)->insertNote(62, 0, 400, 90, tracks.value(1), false);
        song->channel(1)->insertNote(65, 1000, 1900, 90, tracks.value(1), false);
        song->channel(9)->insertNote(36, 0, 30, 100, tracks.value(9), false);
        const int steps = song->protocol()->stepsBack();
        const int copied = SongAssembly::repeatSection(song, 0, 1920, 3840, 2,
                                                       QStringLiteral("Song: Chorus 2 (repeat)"));
        QCOMPARE(copied, 3);
        QCOMPARE(song->protocol()->stepsBack(), steps + 1);
        const QList<NoteOnEvent *> fiddle = notesOn(song, 1);
        QCOMPARE(fiddle.size(), 4);
        QCOMPARE(fiddle[2]->midiTime(), 3840);
        QCOMPARE(fiddle[2]->note(), 64);
        QCOMPARE(fiddle[3]->midiTime(), 3840 + 1000);
        QCOMPARE(fiddle[3]->note(), 67);
        QCOMPARE(fiddle[3]->offEvent()->midiTime(), 3840 + 1900);
        QCOMPARE(fiddle[3]->track(), tracks.value(1));
        const QList<NoteOnEvent *> drums = notesOn(song, 9);
        QCOMPARE(drums.size(), 2);
        QCOMPARE(drums[1]->note(), 36); // drums are not transposed
        // the originals are untouched, one undo removes the copies
        QCOMPARE(fiddle[0]->note(), 62);
        song->protocol()->undo(false);
        QCOMPARE(notesOn(song, 1).size(), 2);
        QCOMPARE(notesOn(song, 9).size(), 1);
    }

    void removeNotes_takesASectionBack() {
        // a range cleared as one undo step (a variant placed for listening is
        // NOT taken back this way: see the tentative_ tests - by identity)
        SongPlan::Plan p = SongPlan::parse(QString::fromUtf8(pirate()));
        const SongAssembly::BandLayout layout = SongAssembly::layoutFor(p);
        MidiFile *song = load(SongAssembly::emptySongSmf(p, layout));
        const QHash<int, MidiTrack *> tracks = SongAssembly::bandTracks(song, layout);
        song->channel(1)->insertNote(62, 0, 1920, 90, tracks.value(1), false);    // ends where the section starts
        song->channel(1)->insertNote(64, 1920, 2400, 90, tracks.value(1), false); // the section
        song->channel(9)->insertNote(36, 3000, 3030, 100, tracks.value(9), false);
        song->channel(1)->insertNote(65, 3840, 4000, 90, tracks.value(1), false); // the next bar: stays
        QCOMPARE(SongAssembly::notesStartingIn(song, 1920, 3840), 2);
        const int steps = song->protocol()->stepsBack();
        QList<MidiEvent *> seen;
        const int removed = SongAssembly::removeNotes(song, 1920, 3840, QStringLiteral("Song: Verse (v2 taken back)"),
                                                      [&seen](const QList<MidiEvent *> &notes) { seen = notes; });
        QCOMPARE(removed, 2);
        QCOMPARE(seen.size(), 2);
        QCOMPARE(song->protocol()->stepsBack(), steps + 1);
        const QList<NoteOnEvent *> left = notesOn(song, 1);
        QCOMPARE(left.size(), 2);
        QCOMPARE(left[0]->note(), 62);
        QCOMPARE(left[0]->offEvent()->midiTime(), 1920);
        QCOMPARE(left[1]->note(), 65);
        int offs = 0; // the note-off at the section's first tick belongs to the note before: it stays
        QMultiMap<int, MidiEvent *> *map = song->channel(1)->eventMap();
        for (auto it = map->begin(); it != map->end(); ++it) {
            if (dynamic_cast<OffEvent *>(it.value())) ++offs;
        }
        QCOMPARE(offs, 2);
        QVERIFY(notesOn(song, 9).isEmpty());
        QCOMPARE(SongAssembly::notesStartingIn(song, 1920, 3840), 0);
        // nothing left there: no step
        QCOMPARE(SongAssembly::removeNotes(song, 1920, 3840, QStringLiteral("again")), 0);
        QCOMPARE(song->protocol()->stepsBack(), steps + 1);
        // one undo brings them back
        song->protocol()->undo(false);
        QCOMPARE(notesOn(song, 1).size(), 3);
        QCOMPARE(notesOn(song, 9).size(), 1);
    }

    void creatorHelpers_tracksChannelsBars() {
        // MidiPilot's Creator writes into an existing document
        SongPlan::Plan p = SongPlan::parse(QString::fromUtf8(pirate()));
        const SongAssembly::BandLayout layout = SongAssembly::layoutFor(p); // ch 0-3 + drums
        MidiFile *song = load(SongAssembly::emptySongSmf(p, layout));
        const QHash<int, MidiTrack *> band = SongAssembly::bandTracks(song, layout);
        // channel 1 notes mostly on its band track, one stray on track 1 (channel 0's)
        song->channel(1)->insertNote(62, 0, 400, 90, band.value(1), false);
        song->channel(1)->insertNote(64, 480, 900, 90, band.value(1), false);
        song->channel(1)->insertNote(65, 960, 1200, 90, band.value(0), false);
        song->channel(0)->insertNote(50, 1920, 2400, 90, band.value(0), false);
        const QHash<int, MidiTrack *> tracks = SongAssembly::tracksByChannel(song, 0, 1920);
        QCOMPARE(tracks.value(1), band.value(1));          // the most notes
        QCOMPARE(tracks.value(0), band.value(0));          // none in the window: where it plays later
        QCOMPARE(tracks.value(2), band.value(2));          // nowhere: the track assigned it (not the first track)
        QVERIFY(!tracks.contains(5));                       // nobody plays channel 5
        // counting and removing per channel
        QCOMPARE(SongAssembly::notesStartingIn(song, 0, 3840), 4);
        QCOMPARE(SongAssembly::notesStartingIn(song, 0, 3840, {1}), 3);
        const int removed = SongAssembly::removeNotes(song, 0, 3840, QStringLiteral("cleared"), {}, {1});
        QCOMPARE(removed, 3);
        QCOMPARE(notesOn(song, 1).size(), 0);
        QCOMPARE(notesOn(song, 0).size(), 1); // another channel stays
        // bars to ticks (4/4, 480 per quarter)
        QCOMPARE(SongAssembly::tickOfBar(song, 1), 0);
        QCOMPARE(SongAssembly::tickOfBar(song, 3), 2 * 1920);
        // a new track's channel: the band has 0-3 and the drums 9
        QCOMPARE(SongAssembly::freeChannel(song, false), 4);
        QCOMPARE(SongAssembly::freeChannel(song, true), -1);
        // the harmony of what stays: the written channel left out
        song->channel(0)->insertNote(60, 0, 480, 90, band.value(0), false);  // C, channel 0 (written)
        song->channel(2)->insertNote(67, 0, 960, 90, band.value(2), false);  // G, channel 2 (stays)
        const QVector<double> all = SongAssembly::pitchClassProfile(song, 0, 1920);
        QCOMPARE(all[0], 480.0);
        QCOMPARE(all[7], 960.0);
        const QVector<double> staying = SongAssembly::pitchClassProfile(song, 0, 1920, {0});
        QCOMPARE(staying[0], 0.0);
        QCOMPARE(staying[7], 960.0);
        // a tie: the lower track index, every time
        song->channel(5)->insertNote(70, 0, 100, 90, band.value(3), false);   // track 4
        song->channel(5)->insertNote(71, 200, 300, 90, band.value(1), false); // track 2
        QCOMPARE(SongAssembly::tracksByChannel(song, 0, 1920).value(5), band.value(1));
    }

    // add_instrument_track's channel in a song without drums: 9 is free for a
    // drum track, and once every other channel is taken a pitched track gets
    // none (never the drum channel). Bars to ticks follow a meter change.
    void freeChannelAndBarsAcrossAMeterChange() {
        MidiFile *f = new MidiFile(); // 192 per quarter, 4/4
        QCOMPARE(SongAssembly::freeChannel(f, true), 9);
        for (int ch = 0; ch < 16; ++ch) {
            if (ch == 9) continue;
            f->addTrack();
            f->tracks()->last()->assignChannel(ch);
        }
        QCOMPARE(SongAssembly::freeChannel(f, false), -1);
        QCOMPARE(SongAssembly::freeChannel(f, true), 9);
        f->addTrack();
        f->tracks()->last()->assignChannel(9);
        QCOMPARE(SongAssembly::freeChannel(f, true), -1);

        // 3/4 from bar 3: a bar is 576 ticks from there on
        f->protocol()->startNewAction(QStringLiteral("meter"));
        f->channel(18)->insertEvent(new TimeSignatureEvent(18, 3, 2, 24, 8, f->track(0)), 2 * 768);
        f->protocol()->endAction();
        QCOMPARE(SongAssembly::tickOfBar(f, 2), 768);
        QCOMPARE(SongAssembly::tickOfBar(f, 3), 2 * 768);
        QCOMPARE(SongAssembly::tickOfBar(f, 4), 2 * 768 + 576);
        QCOMPARE(SongAssembly::tickOfBar(f, 6), 2 * 768 + 3 * 576);
    }

    void voiceMetrics_loopsDrumsDoublings() {
        // a 4-note harp loop, a 2-note bass, one repeated note, a real tune
        QList<GeneratedSplice::NoteInfo> harp, bass, tune, octave, drums;
        for (int i = 0; i < 16; ++i) {
            harp << ni(i * 240, 0, QList<int>{60, 64, 67, 72}.at(i % 4));
            bass << ni(i * 240, 1, i % 2 ? 43 : 36);
            octave << ni(i * 240, 2, QList<int>{60, 64, 67, 72}.at(i % 4) + 12); // the harp an octave up
        }
        const QList<int> melody = {62, 64, 65, 67, 69, 67, 65, 64, 62, 60, 59, 60, 62, 64, 62, 60};
        for (int i = 0; i < melody.size(); ++i) tune << ni(i * 240 + (i % 3) * 120, 3, melody.at(i));
        QCOMPARE(GeneratedSplice::loopPeriod(GeneratedSplice::melodyLine(harp)), 4);
        QCOMPARE(GeneratedSplice::loopPeriod(GeneratedSplice::melodyLine(bass)), 2);
        QCOMPARE(GeneratedSplice::loopPeriod({50, 50, 50, 50, 50, 50}), 1);
        QCOMPARE(GeneratedSplice::loopPeriod(GeneratedSplice::melodyLine(tune)), 0);
        QCOMPARE(GeneratedSplice::loopPeriod({60, 62, 60}), 0); // too short to call it a loop
        // a chord counts once (its top note)
        QList<GeneratedSplice::NoteInfo> chords = {ni(0, 0, 60), ni(0, 0, 64), ni(480, 0, 62)};
        QCOMPARE(GeneratedSplice::melodyLine(chords), QList<int>({64, 62}));
        // doubling and lockstep
        QCOMPARE(GeneratedSplice::doubling(octave, harp, 30), 1.0);
        QCOMPARE(GeneratedSplice::doubling(tune, harp, 30) < 0.5, true);
        QCOMPARE(GeneratedSplice::sameRhythm(bass, harp, 30), 1.0);
        QVERIFY(GeneratedSplice::sameRhythm(tune, harp, 30) < 0.8);
        // drum parts: kick and snare only
        for (int i = 0; i < 8; ++i) drums << ni(i * 480, 9, i % 2 ? 38 : 36, 30);
        GeneratedSplice::DrumParts d = GeneratedSplice::drumParts(drums);
        QCOMPARE(d.kick, 4);
        QCOMPARE(d.snare, 4);
        QCOMPARE(d.hats + d.cymbals, 0);
        drums << ni(0, 9, 42, 30) << ni(240, 9, 46, 30) << ni(480, 9, 51, 30) << ni(960, 9, 45, 30);
        d = GeneratedSplice::drumParts(drums);
        QCOMPARE(d.hats, 2);
        QCOMPARE(d.cymbals, 1);
        QCOMPARE(d.toms, 1);
    }

    void grid_offGridAndTheFirstSection() {
        // the song's grid from its onsets (480 per quarter)
        QList<int> straight, thirtySeconds, triplets;
        for (int i = 0; i < 32; ++i) straight << i * 120;
        for (int i = 0; i < 32; ++i) thirtySeconds << i * 60;
        for (int i = 0; i < 24; ++i) triplets << i * 160;
        QCOMPARE(MidiSnippet::gridOf(straight, 480), 4);
        QCOMPARE(MidiSnippet::gridOf(thirtySeconds, 480), 8);
        QCOMPARE(MidiSnippet::gridOf(triplets, 480), 0);
        QCOMPARE(MidiSnippet::offGrid(straight, 480, 4), 0.0);
        QList<int> sloppy = straight;
        sloppy[1] += 40;
        sloppy[5] += 55;
        QCOMPARE(MidiSnippet::offGrid(sloppy, 480, 4), 2.0 / 32.0);
        QCOMPARE(MidiSnippet::offGrid(triplets, 480, 0), 0.0); // no grid known: triplets are fine
        QVERIFY(MidiSnippet::offGrid(triplets, 480, 4) > 0.5);  // in a sixteenth song they are not

        // the score: a flute lead over 4 bars
        SongPlan::ScoreInput in;
        in.ticksPerBar = 1920;
        in.sectionBars = 4;
        in.wantedPrograms = {73};
        in.leadProgram = 73;
        in.gridPerQuarter = 4;
        auto lead = [this](const QList<int> &pitches, int shiftEveryOther) {
            GeneratedSplice::Analysis a;
            a.ok = true;
            a.ticksPerQuarter = 480;
            a.programs = {{0, 73}};
            for (int i = 0; i < pitches.size(); ++i) {
                a.notes << ni(i * 480 + (i % 2 ? shiftEveryOther : 0), 0, pitches.at(i), 300);
            }
            return a;
        };
        const QList<int> eight = {72, 74, 76, 77, 79, 81, 83, 84, 83, 81, 79, 77, 76, 74, 72, 74};
        const QList<int> four = {72, 76, 74, 77, 76, 72, 77, 74, 72, 74, 76, 77, 74, 72, 77, 76}; // no loop
        const SongPlan::Score tight = SongPlan::scoreVariant(lead(eight, 0), in);
        const SongPlan::Score loose = SongPlan::scoreVariant(lead(eight, 50), in);
        QVERIFY2(loose.total < tight.total, qPrintable(QStringLiteral("%1 vs %2").arg(loose.total).arg(tight.total)));
        QVERIFY2(loose.reason.english().contains("50% off the grid"), qPrintable(loose.reason.english()));
        QVERIFY2(!tight.reason.english().contains("off the grid"), qPrintable(tight.reason.english()));
        // later sections: four pitches are allowed; the first section: they lose clearly
        const double laterGap = SongPlan::scoreVariant(lead(eight, 0), in).total
                                - SongPlan::scoreVariant(lead(four, 0), in).total;
        in.foundation = true;
        const SongPlan::Score firstEight = SongPlan::scoreVariant(lead(eight, 0), in);
        const SongPlan::Score firstFour = SongPlan::scoreVariant(lead(four, 0), in);
        QVERIFY2(firstEight.total - firstFour.total > laterGap + 0.15,
                 qPrintable(QStringLiteral("%1 - %2 vs %3").arg(firstEight.total).arg(firstFour.total).arg(laterGap)));
        QVERIFY2(firstFour.reason.english().contains("first section: the lead has only 4 pitches"), qPrintable(firstFour.reason.english()));
        QVERIFY2(!firstEight.reason.english().contains("first section"), qPrintable(firstEight.reason.english()));
    }

    // Swing (a long-short pair of eighths, 2:1) is a triplet feel: no straight
    // grid is found, and its off-beats sit on the triplet grid - only a song
    // on sixteenths counts them off the grid. Compound and odd meters keep the
    // sixteenth grid (480 per quarter).
    void grid_swingAndCompoundOrOddMeters() {
        QList<int> swing;
        for (int beat = 0; beat < 16; ++beat) swing << beat * 480 << beat * 480 + 320;
        QCOMPARE(MidiSnippet::gridOf(swing, 480), 0);
        QCOMPARE(MidiSnippet::offGrid(swing, 480, 0), 0.0);
        QCOMPARE(MidiSnippet::offGrid(swing, 480, 4), 0.5);
        // 6/8: two dotted quarters of eighths per bar
        QList<int> sixEight;
        for (int bar = 0; bar < 4; ++bar) {
            for (int eighth = 0; eighth < 6; ++eighth) sixEight << bar * 1440 + eighth * 240;
        }
        QCOMPARE(MidiSnippet::gridOf(sixEight, 480), 4);
        QCOMPARE(MidiSnippet::offGrid(sixEight, 480, 4), 0.0);
        // 7/8 with a sixteenth pick-up into every bar
        QList<int> sevenEight;
        for (int bar = 0; bar < 4; ++bar) {
            for (int eighth = 0; eighth < 7; ++eighth) sevenEight << bar * 1680 + eighth * 240;
            sevenEight << bar * 1680 + 1560;
        }
        QCOMPARE(MidiSnippet::gridOf(sevenEight, 480), 4);
        QCOMPARE(MidiSnippet::offGrid(sevenEight, 480, 4), 0.0);
    }

    // ---- ranking: which variant must beat which --------------------------------------------

    // The first section with a requested lead: a monophonic tune of four
    // pitches is thin and loses against a real tune - but it must still beat
    // a variant without the lead at all and one whose "lead" plays block
    // chords: those are exactly the backing track without a tune the rule is
    // there to keep out, so they take the same penalty.
    void ranking_foundationWithARequestedLead() {
        SongPlan::ScoreInput in;
        in.ticksPerBar = 1920;
        in.sectionBars = 4;
        in.wantedPrograms = {73, 48, 33};
        in.leadProgram = 73;
        in.foundation = true;
        auto line = [](const QList<int> &pitches) {
            QList<GeneratedSplice::NoteInfo> out;
            for (int i = 0; i < 16; ++i) out << ni(i * 480, 0, pitches.at(i % pitches.size()), 300);
            return out;
        };
        const QList<int> four = {72, 76, 74, 77, 76, 72, 77, 74, 72, 74, 76, 77, 74, 72, 77, 76}; // no loop
        const QList<int> eight = {72, 74, 76, 77, 79, 81, 83, 84, 83, 81, 79, 77, 76, 74, 72, 74};
        // block chords of six different tones in all - counted one by one they
        // looked like a varied lead and escaped the first-section rule
        QList<GeneratedSplice::NoteInfo> chords;
        for (int i = 0; i < 16; ++i) {
            for (int p : (i % 2 ? QList<int>{67, 71, 74} : QList<int>{69, 72, 76})) chords << ni(i * 480, 0, p, 460);
        }
        const SongPlan::Score thin = SongPlan::scoreVariant(bandVariant(4, line(four), false), in);
        const SongPlan::Score tune = SongPlan::scoreVariant(bandVariant(4, line(eight), false), in);
        const SongPlan::Score none = SongPlan::scoreVariant(bandVariant(4, {}, false), in);
        const SongPlan::Score blocks = SongPlan::scoreVariant(bandVariant(4, chords, false), in);
        const QString all = QStringLiteral("thin %1 (%2) / tune %3 / none %4 (%5) / chords %6 (%7)")
                                .arg(thin.total).arg(thin.reason.english()).arg(tune.total).arg(none.total).arg(none.reason.english())
                                .arg(blocks.total).arg(blocks.reason.english());
        QVERIFY2(tune.total > thin.total, qPrintable(all));
        QVERIFY2(thin.total > none.total, qPrintable(all));
        QVERIFY2(thin.total > blocks.total, qPrintable(all));
        QVERIFY2(none.reason.english().contains("first section: the lead is missing"), qPrintable(none.reason.english()));
        QVERIFY2(blocks.reason.english().contains("first section: the lead plays chords"), qPrintable(blocks.reason.english()));
        // chord tones are not a tune's pitches: the line of block chords has one
        QVERIFY2(!blocks.reason.english().contains("pitches"), qPrintable(blocks.reason.english()));
        // after the first section none of this applies
        in.foundation = false;
        QVERIFY(!SongPlan::scoreVariant(bandVariant(4, {}, false), in).reason.english().contains("first section"));
    }

    // The first section without a requested lead: the busiest channel is
    // judged leniently - a complete variant whose busiest part is a 3-pitch
    // guitar riff must beat a half variant (3 of 4 bars, half the
    // instruments, no drums although wanted).
    void ranking_foundationWithoutALead() {
        SongPlan::ScoreInput in;
        in.ticksPerBar = 1920;
        in.sectionBars = 4;
        in.wantedPrograms = {30, 33};
        in.wantDrums = true;
        in.foundation = true;
        GeneratedSplice::Analysis complete;
        complete.ok = true;
        complete.ticksPerQuarter = 480;
        complete.programs = {{0, 30}, {1, 33}};
        const QList<int> riff = {52, 55, 57, 55, 52, 57, 55, 52, 57, 52, 55, 57, 57, 55, 52, 55}; // 3 pitches
        for (int i = 0; i < 32; ++i) complete.notes << ni(i * 240, 0, riff.at(i % riff.size()), 200);
        for (int i = 0; i < 16; ++i) {
            complete.notes << ni(i * 480, 1, QList<int>{38, 41, 36, 47}.at(i % 4), 400); // never the riff's notes
            complete.notes << ni(i * 480, 9, i % 2 ? 38 : 36, 30);
            complete.notes << ni(i * 480 + 240, 9, 42, 30);
        }
        GeneratedSplice::Analysis half;
        half.ok = true;
        half.ticksPerQuarter = 480;
        half.programs = {{1, 33}};
        const QList<int> bass = {40, 43, 45, 47, 38, 40, 45, 43, 38, 47, 40, 45};    // 5 pitches, 3 bars
        for (int i = 0; i < 12; ++i) half.notes << ni(i * 480, 1, bass.at(i), 400);
        for (GeneratedSplice::Analysis *a : {&complete, &half}) {
            std::sort(a->notes.begin(), a->notes.end(),
                      [](const GeneratedSplice::NoteInfo &x, const GeneratedSplice::NoteInfo &y) { return x.tick < y.tick; });
        }
        const SongPlan::Score sComplete = SongPlan::scoreVariant(complete, in);
        const SongPlan::Score sHalf = SongPlan::scoreVariant(half, in);
        QVERIFY2(sHalf.coverage >= 0.75, qPrintable(sHalf.reason.english()));   // it passes candidates()' filter
        QVERIFY2(sComplete.total > sHalf.total,
                 qPrintable(QStringLiteral("%1 (%2) vs %3 (%4)").arg(sComplete.total).arg(sComplete.reason.english())
                                .arg(sHalf.total).arg(sHalf.reason.english())));
        QVERIFY2(!sComplete.reason.english().contains("first section"), qPrintable(sComplete.reason.english()));
    }

    // A lead that plays a few notes in the first bar and then rests is no tune
    // for the section: a lead that carries all bars must beat it clearly, not
    // by a rounding difference.
    void ranking_leadCoverage() {
        SongPlan::ScoreInput in;
        in.ticksPerBar = 1920;
        in.sectionBars = 8;
        in.wantedPrograms = {73, 48, 33};
        in.leadProgram = 73;
        QList<GeneratedSplice::NoteInfo> fragment;
        const QList<int> six = {72, 74, 76, 77, 79, 81};
        for (int i = 0; i < 6; ++i) fragment << ni(i * 240, 0, six.at(i), 200);   // bar 1 only
        QList<GeneratedSplice::NoteInfo> carried;
        const QList<int> steps = {0, 1, 2, 3, 4, 5, 6, 7, 8, 7, 6, 5, 4, 3, 2, 1};  // 9 pitches, no short loop
        const QList<int> scale = {72, 74, 76, 77, 79, 81, 83, 84, 86};
        for (int i = 0; i < 32; ++i) carried << ni(i * 480, 0, scale.at(steps.at(i % 16)), 400);
        const SongPlan::Score sFragment = SongPlan::scoreVariant(bandVariant(8, fragment, false), in);
        const SongPlan::Score sCarried = SongPlan::scoreVariant(bandVariant(8, carried, false), in);
        QVERIFY2(sCarried.total - sFragment.total > 0.1,
                 qPrintable(QStringLiteral("%1 (%2) vs %3 (%4)").arg(sCarried.total).arg(sCarried.reason.english())
                                .arg(sFragment.total).arg(sFragment.reason.english())));
        QVERIFY2(sFragment.reason.english().contains("in 1/8 bars"), qPrintable(sFragment.reason.english()));
        QVERIFY2(!sCarried.reason.english().contains("bars)"), qPrintable(sCarried.reason.english()));
    }

    // The lead program on two channels: the busier one carries the tune -
    // not whichever the hash happens to visit first in this run.
    void ranking_leadOnTwoChannelsIsTheBusier() {
        SongPlan::ScoreInput in;
        in.ticksPerBar = 1920;
        in.sectionBars = 4;
        in.wantedPrograms = {73};
        in.leadProgram = 73;
        GeneratedSplice::Analysis a;
        a.ok = true;
        a.ticksPerQuarter = 480;
        a.programs = {{0, 73}, {3, 73}};
        for (int i = 0; i < 4; ++i) a.notes << ni(i * 1920, 0, 60, 400);                  // 4 notes, one pitch
        const QList<int> tune = {72, 74, 76, 77, 79, 81, 83, 84, 83, 81, 79, 77, 76, 74, 72, 74};
        for (int i = 0; i < 16; ++i) a.notes << ni(i * 480 + 120, 3, tune.at(i), 300);     // the tune
        std::sort(a.notes.begin(), a.notes.end(),
                  [](const GeneratedSplice::NoteInfo &x, const GeneratedSplice::NoteInfo &y) { return x.tick < y.tick; });
        const SongPlan::Score s = SongPlan::scoreVariant(a, in);
        QVERIFY2(s.reason.english().contains("(8 pitches"), qPrintable(s.reason.english()));
    }

    // The harmony a range is judged against: the notes that stay count twice
    // as much as the bars around it - whatever the lengths of the two.
    void blendProfiles_normalisedBeforeWeighting() {
        const QVector<double> staying = {2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};     // a 2-bar range: small sums
        const QVector<double> around = {0, 0, 0, 0, 0, 0, 0, 120, 0, 0, 0, 0};   // 12 bars of context
        const QVector<double> blend = SongPlan::blendProfiles(staying, around);
        QCOMPARE(blend.size(), 12);
        QCOMPARE(blend[0], 2.0);
        QCOMPARE(blend[7], 1.0);
        // the same proportions, whatever the length of the range
        QVector<double> longer = staying;
        longer[0] = 5000;
        QCOMPARE(SongPlan::blendProfiles(longer, around), blend);
        // one side empty: the other alone; both empty: none
        QCOMPARE(SongPlan::blendProfiles({}, around)[7], 1.0);
        QCOMPARE(SongPlan::blendProfiles(staying, {})[0], 2.0);
        QVERIFY(SongPlan::blendProfiles({}, {}).isEmpty());
    }

    // ---- a variant placed for listening --------------------------------------------------

    void tentative_placedVariantIsOneUndoStep() {
        const Band b = songWithFiddle();
        QVERIFY(b.song);
        MidiFile *song = b.song;
        QCOMPARE(pitchesOn(song, 1), QList<int>({62, 64, 65, 67}));
        const int steps = song->protocol()->stepsBack();
        const QString label = QStringLiteral("Creator: bars 2-3 (v1)");
        TentativePlacement placement;
        QVERIFY(!placement.isPlaced());
        QCOMPARE(placement.variant(), -1);

        const int notes = placement.place(song, 0, label, kStart, kEnd, {1}, fillWith(b, {74, 76}, label));
        QCOMPARE(notes, 2);
        // the variant in, the range's old notes out; the notes around it stay
        QCOMPARE(pitchesOn(song, 1), QList<int>({62, 65, 74, 76}));
        QCOMPARE(noteWith(song, 1, 74)->midiTime(), kStart);
        // ONE step, although clearing and placing each record their own
        QCOMPARE(song->protocol()->stepsBack(), steps + 1);
        QCOMPARE(song->protocol()->undoStep(steps)->description(), label);
        QVERIFY(placement.isPlaced());
        QVERIFY(placement.isInDocument());
        QCOMPARE(placement.variant(), 0);
        QCOMPARE(placement.file(), song);
        QCOMPARE(placement.notesInDocument(), 2);
        QVERIFY(!song->saved());

        // kept: it is the user's from here on - and one Ctrl+Z brings the old bars back
        placement.keep();
        QVERIFY(!placement.isPlaced());
        QVERIFY(!placement.takeBack()); // nothing of it is taken back any more
        QCOMPARE(pitchesOn(song, 1), QList<int>({62, 65, 74, 76}));
        song->protocol()->undo(false);
        QCOMPARE(pitchesOn(song, 1), QList<int>({62, 64, 65, 67}));
        QCOMPARE(song->protocol()->stepsBack(), steps);
    }

    void tentative_takeBackByUndo_restoresSavedAndLeavesNothingToRedo() {
        const Band b = songWithFiddle();
        QVERIFY(b.song);
        MidiFile *song = b.song;
        const QList<NoteOnEvent *> before = notesOn(song, 1);
        const int steps = song->protocol()->stepsBack();
        const QString label = QStringLiteral("Creator: bars 2-3 (v1)");
        TentativePlacement placement;
        QVERIFY(song->saved());
        QCOMPARE(placement.place(song, 0, label, kStart, kEnd, {1}, fillWith(b, {74, 76}, label)), 2);
        QVERIFY(!song->saved());

        QVERIFY(placement.takeBack());
        QVERIFY(!placement.isPlaced());
        QVERIFY(notesOn(song, 1) == before); // the very notes, not copies
        QCOMPARE(song->protocol()->stepsBack(), steps);
        // only listened: the document is not modified because of that
        QVERIFY(song->saved());
        // Redo must not bring the variant back (underneath the next one)
        QCOMPARE(song->protocol()->stepsForward(), 0);
        song->protocol()->redo(false);
        QCOMPARE(pitchesOn(song, 1), QList<int>({62, 64, 65, 67}));

        // the next variant holds its own notes only
        const QString second = QStringLiteral("Creator: bars 2-3 (v2)");
        QCOMPARE(placement.place(song, 1, second, kStart, kEnd, {1}, fillWith(b, {81, 83, 84}, second)), 3);
        QCOMPARE(pitchesOn(song, 1), QList<int>({62, 65, 81, 83, 84}));
        QCOMPARE(placement.variant(), 1);
        // placing another one takes the one before back first
        QCOMPARE(placement.place(song, 0, label, kStart, kEnd, {1}, fillWith(b, {74, 76}, label)), 2);
        QCOMPARE(pitchesOn(song, 1), QList<int>({62, 65, 74, 76}));
        QCOMPARE(song->protocol()->stepsBack(), steps + 1);
        QVERIFY(placement.takeBack());
        QVERIFY(song->saved());

        // modified before the variant went in: it stays modified
        song->setSaved(false);
        QCOMPARE(placement.place(song, 0, label, kStart, kEnd, {1}, fillWith(b, {74, 76}, label)), 2);
        QVERIFY(placement.takeBack());
        QVERIFY(!song->saved());

        // saved while the variant was in: the file on disk holds it, the
        // document no longer does - that is a modified document
        song->setSaved(true);
        QCOMPARE(placement.place(song, 0, label, kStart, kEnd, {1}, fillWith(b, {74, 76}, label)), 2);
        song->setSaved(true); // (what a save does)
        QVERIFY(placement.takeBack());
        QCOMPARE(pitchesOn(song, 1), QList<int>({62, 64, 65, 67}));
        QVERIFY(!song->saved());
    }

    void tentative_takeBackAfterAnEdit_keepsTheEdit() {
        const Band b = songWithFiddle();
        QVERIFY(b.song);
        MidiFile *song = b.song;
        const int steps = song->protocol()->stepsBack();
        const QString label = QStringLiteral("Creator: bars 2-3 (v1)");
        TentativePlacement placement;
        QCOMPARE(placement.place(song, 0, label, kStart, kEnd, {1}, fillWith(b, {74, 76}, label)), 2);

        // The user writes a note of their own into the same bars on the same
        // channel, and deletes one of the variant's notes.
        song->protocol()->startNewAction(QStringLiteral("user"));
        NoteOnEvent *own = song->channel(1)->insertNote(70, 2000, 2200, 90, b.tracks.value(1), true);
        song->channel(1)->removeEvent(noteWith(song, 1, 76), true);
        song->protocol()->endAction();
        QCOMPARE(pitchesOn(song, 1), QList<int>({62, 65, 70, 74}));
        QVERIFY(placement.isInDocument()); // edited, but there
        QCOMPARE(placement.notesInDocument(), 1);

        QVERIFY(placement.takeBack());
        // only what the variant put in is gone, only what it took out is back
        QCOMPARE(pitchesOn(song, 1), QList<int>({62, 64, 65, 67, 70}));
        QVERIFY(notesOn(song, 1).contains(own)); // the very note, untouched
        NoteOnEvent *back = noteWith(song, 1, 67);
        QVERIFY(back);
        QCOMPARE(back->midiTime(), 3000);
        QCOMPARE(back->offEvent()->midiTime(), 3300);
        QCOMPARE(back->velocity(), 80);
        QCOMPARE(back->track(), b.tracks.value(1));
        // one undo step of its own: the variant, the user's step, the take-back
        QCOMPARE(song->protocol()->stepsBack(), steps + 3);
        QVERIFY(!song->saved()); // the user's edit is in it
        song->protocol()->undo(false);
        QCOMPARE(pitchesOn(song, 1), QList<int>({62, 65, 70, 74}));
    }

    // A note of the document that still sounds where the variant strikes its
    // pitch again ends there. Taken back note by note (something was recorded
    // in between), its end comes back as an undo would bring it - unless the
    // user changed that end meanwhile.
    void tentative_takeBackAfterAnEdit_restoresAHeldNotesEnd() {
        const Band b = songWithFiddle();
        QVERIFY(b.song);
        MidiFile *song = b.song;
        NoteOnEvent *held = song->channel(1)->insertNote(74, 960, 2400, 90, b.tracks.value(1), false);
        const QString label = QStringLiteral("Creator: bars 2-3 (v1)");
        TentativePlacement placement;
        QCOMPARE(placement.place(song, 0, label, kStart, kEnd, {1}, fillWith(b, {74, 76}, label)), 2);
        QCOMPARE(held->offEvent()->midiTime(), kStart); // ended where the variant strikes 74 again
        userStep(b);
        QVERIFY(placement.takeBack());
        QCOMPARE(pitchesOn(song, 1), QList<int>({62, 64, 65, 67, 74}));
        QVERIFY(notesOn(song, 1).contains(held));
        QCOMPARE(held->offEvent()->midiTime(), 2400);
        // the take-back is one undo step: undone, the variant and the shortened end are back
        song->protocol()->undo(false);
        QCOMPARE(held->offEvent()->midiTime(), kStart);
        QCOMPARE(pitchesOn(song, 1), QList<int>({62, 65, 74, 74, 76}));

        // an end the user changed meanwhile is the user's: it stays
        const Band c = songWithFiddle();
        QVERIFY(c.song);
        NoteOnEvent *cut = c.song->channel(1)->insertNote(74, 960, 2400, 90, c.tracks.value(1), false);
        TentativePlacement other;
        QCOMPARE(other.place(c.song, 0, label, kStart, kEnd, {1}, fillWith(c, {74, 76}, label)), 2);
        QCOMPARE(cut->offEvent()->midiTime(), kStart);
        c.song->protocol()->startNewAction(QStringLiteral("user"));
        cut->offEvent()->setMidiTime(kStart - 240, true);
        c.song->protocol()->endAction();
        QVERIFY(other.takeBack());
        QCOMPARE(cut->offEvent()->midiTime(), kStart - 240);
        QCOMPARE(pitchesOn(c.song, 1), QList<int>({62, 64, 65, 67, 74}));
    }

    void tentative_editsMadeWhileTheModelWrote_survive() {
        // The range's old notes are read when a variant is placed - not when
        // the generation started, which may be minutes earlier.
        const Band b = songWithFiddle();
        QVERIFY(b.song);
        MidiFile *song = b.song;
        TentativePlacement placement; // (the session exists, the model writes)
        song->protocol()->startNewAction(QStringLiteral("fix a wrong note"));
        song->channel(1)->removeEvent(noteWith(song, 1, 64), true);
        song->channel(1)->insertNote(69, 1920, 2400, 90, b.tracks.value(1), true);
        song->protocol()->endAction();
        QCOMPARE(pitchesOn(song, 1), QList<int>({62, 65, 67, 69}));

        const QString label = QStringLiteral("Creator: bars 2-3 (v1)");
        QCOMPARE(placement.place(song, 0, label, kStart, kEnd, {1}, fillWith(b, {74, 76}, label)), 2);
        QCOMPARE(pitchesOn(song, 1), QList<int>({62, 65, 74, 76}));
        userStep(b); // a click that selects: the take-back cannot simply undo
        QVERIFY(placement.takeBack());
        // the corrected note, not the one from before the correction
        QCOMPARE(pitchesOn(song, 1), QList<int>({62, 65, 67, 69}));
    }

    void tentative_undoByHand_isNoticed() {
        const Band b = songWithFiddle();
        QVERIFY(b.song);
        MidiFile *song = b.song;
        const int steps = song->protocol()->stepsBack();
        const QString label = QStringLiteral("Creator: bars 2-3 (v3)");
        TentativePlacement placement;
        QCOMPARE(placement.place(song, 2, label, kStart, kEnd, {1}, fillWith(b, {74, 76}, label)), 2);

        song->protocol()->undo(true); // Ctrl+Z in the editor
        QCOMPARE(pitchesOn(song, 1), QList<int>({62, 64, 65, 67}));
        // it was placed, but it is not there: nothing may be called "v3" now
        QVERIFY(placement.isPlaced());
        QVERIFY(!placement.isInDocument());
        QCOMPARE(placement.notesInDocument(), 0);

        // placing it again: once, not on top of a redone copy
        QCOMPARE(placement.place(song, 2, label, kStart, kEnd, {1}, fillWith(b, {74, 76}, label)), 2);
        QVERIFY(placement.isInDocument());
        QCOMPARE(pitchesOn(song, 1), QList<int>({62, 65, 74, 76}));
        QCOMPARE(song->protocol()->stepsBack(), steps + 1);
        QCOMPARE(song->protocol()->stepsForward(), 0);

        // undone by hand and then taken back: nothing changes, nothing is left
        // to redo, and the document that was only listened to is unmodified
        song->protocol()->undo(true);
        QVERIFY(!placement.takeBack());
        QVERIFY(!placement.isPlaced());
        QCOMPARE(song->protocol()->stepsForward(), 0);
        QCOMPARE(song->protocol()->stepsBack(), steps);
        QCOMPARE(pitchesOn(song, 1), QList<int>({62, 64, 65, 67}));
        QVERIFY(song->saved());

        // undone and redone by hand: it is there, and it still goes by undo
        QCOMPARE(placement.place(song, 2, label, kStart, kEnd, {1}, fillWith(b, {74, 76}, label)), 2);
        song->protocol()->undo(true);
        song->protocol()->redo(true);
        QVERIFY(placement.isInDocument());
        QVERIFY(placement.takeBack());
        QCOMPARE(song->protocol()->stepsBack(), steps);
        QCOMPARE(song->protocol()->stepsForward(), 0);
        QCOMPARE(pitchesOn(song, 1), QList<int>({62, 64, 65, 67}));
        QVERIFY(song->saved());

        // the user went back further than the variant: only the variant's
        // step leaves the redo stack, the user's own stays redoable
        userStep(b, QStringLiteral("user"));
        QCOMPARE(placement.place(song, 2, label, kStart, kEnd, {1}, fillWith(b, {74, 76}, label)), 2);
        song->protocol()->undo(true);
        song->protocol()->undo(true);
        QCOMPARE(song->protocol()->stepsForward(), 2);
        QVERIFY(!placement.takeBack());
        QCOMPARE(song->protocol()->stepsForward(), 1);
        QCOMPARE(song->protocol()->redoStep(0)->description(), QStringLiteral("user"));
    }

    void tentative_nothingToPlace_leavesTheDocumentAlone() {
        const Band b = songWithFiddle();
        QVERIFY(b.song);
        MidiFile *song = b.song;
        // the user's own redo entry must survive a variant that places nothing
        userStep(b, QStringLiteral("user"));
        song->protocol()->undo(true);
        QCOMPARE(song->protocol()->stepsForward(), 1);
        song->setSaved(true);
        const QList<NoteOnEvent *> before = notesOn(song, 1);
        const int steps = song->protocol()->stepsBack();
        const QString label = QStringLiteral("Creator: bars 2-3 (v5)");
        TentativePlacement placement;
        // a choir (52): no instrument of the band takes it
        QCOMPARE(placement.place(song, 4, label, kStart, kEnd, {1}, fillWith(b, {60, 62}, label, 52)), 0);
        QVERIFY(!placement.isPlaced());
        QVERIFY(notesOn(song, 1) == before); // the old notes were never out
        QCOMPARE(song->protocol()->stepsBack(), steps);
        QCOMPARE(song->protocol()->stepsForward(), 1);
        QVERIFY(song->saved());
        // an error in the fill: the same
        QCOMPARE(placement.place(song, 4, label, kStart, kEnd, {1}, []() { return -1; }), -1);
        QVERIFY(!placement.isPlaced());
        QCOMPARE(song->protocol()->stepsBack(), steps);
    }

    void tentative_takenBackNotesLeaveTheSelection() {
        const Band b = songWithFiddle();
        QVERIFY(b.song);
        MidiFile *song = b.song;
        Selection::setFile(song);
        Selection *selection = Selection::forFile(song);
        QVERIFY(selection);
        NoteOnEvent *outside = noteWith(song, 1, 62);
        QList<MidiEvent *> onlyOutside;
        onlyOutside << outside;
        QList<MidiEvent *> picked;
        picked << outside << noteWith(song, 1, 64);
        song->protocol()->startNewAction(QStringLiteral("Selection changed"));
        selection->setSelection(picked);
        song->protocol()->endAction();

        const QString label = QStringLiteral("Creator: bars 2-3 (v1)");
        TentativePlacement placement;
        QCOMPARE(placement.place(song, 0, label, kStart, kEnd, {1}, fillWith(b, {74, 76}, label)), 2);
        // the note the variant replaced is no longer selected
        QVERIFY(selection->selectedEvents() == onlyOutside);

        picked.clear();
        picked << outside << noteWith(song, 1, 74);
        song->protocol()->startNewAction(QStringLiteral("Selection changed"));
        selection->setSelection(picked);
        song->protocol()->endAction();
        QVERIFY(placement.takeBack()); // note by note: the selection step lies on top
        QVERIFY(selection->selectedEvents() == onlyOutside);
        QCOMPARE(pitchesOn(song, 1), QList<int>({62, 64, 65, 67}));
        Selection::setFile(nullptr);
        Selection::forgetFile(song);
    }

    void tentative_documentClosedWhileAVariantIsIn() {
        Band b = songWithFiddle();
        QVERIFY(b.song);
        const QString label = QStringLiteral("Creator: bars 2-3 (v1)");
        TentativePlacement placement;
        int stops = 0;
        placement.setBeforeEdit([&stops]() { ++stops; });
        QCOMPARE(placement.place(b.song, 0, label, kStart, kEnd, {1}, fillWith(b, {74, 76}, label)), 2);
        QCOMPARE(stops, 1); // whatever plays the document stops before the edit
        QVERIFY(TentativePlacement::anyInDocument(b.song));
        QVERIFY(TentativePlacement::anyInDocument(nullptr));

        delete b.song; // the tab is closed
        b.song = nullptr;
        QVERIFY(!placement.isPlaced());
        QVERIFY(!placement.isInDocument());
        QCOMPARE(placement.file(), static_cast<MidiFile *>(nullptr));
        QCOMPARE(placement.variant(), -1);
        QCOMPARE(placement.notesInDocument(), 0);
        QVERIFY(!TentativePlacement::anyInDocument(nullptr));
        TentativePlacement::takeBackAll(); // nothing left to touch
        QVERIFY(!placement.takeBack());
        QCOMPARE(stops, 1); // no edit, so nothing was stopped for one
    }

    void tentative_takeBackAll_onlyThatDocument() {
        const Band a = songWithFiddle();
        const Band b = songWithFiddle();
        QVERIFY(a.song && b.song);
        QList<MidiFile *> changed;
        TentativePlacement::setChangeNotifier([&changed](MidiFile *file) { changed << file; });
        const QString label = QStringLiteral("Creator: bars 2-3 (v1)");
        {
            TentativePlacement inA, inB;
            QCOMPARE(inA.place(a.song, 0, label, kStart, kEnd, {1}, fillWith(a, {74, 76}, label)), 2);
            QCOMPARE(inB.place(b.song, 0, label, kStart, kEnd, {1}, fillWith(b, {74, 76}, label)), 2);
            QVERIFY(changed.size() == 2 && changed.at(0) == a.song && changed.at(1) == b.song);
            QVERIFY(TentativePlacement::anyInDocument(a.song));
            QVERIFY(TentativePlacement::anyInDocument(b.song));

            // before a.song is saved: its variant goes, the other tab's stays
            TentativePlacement::takeBackAll(a.song);
            QVERIFY(!TentativePlacement::anyInDocument(a.song));
            QVERIFY(TentativePlacement::anyInDocument(b.song));
            QCOMPARE(pitchesOn(a.song, 1), QList<int>({62, 64, 65, 67}));
            QCOMPARE(pitchesOn(b.song, 1), QList<int>({62, 65, 74, 76}));
            QVERIFY(a.song->saved());
            QVERIFY(!b.song->saved());
            QCOMPARE(changed.size(), 3);
            QCOMPARE(changed.last(), a.song);

            TentativePlacement::takeBackAll(); // every document
            QVERIFY(!TentativePlacement::anyInDocument(nullptr));
            QVERIFY(b.song->saved());
        }
        TentativePlacement::setChangeNotifier({});
        TentativePlacement::takeBackAll(); // the placements are gone: nothing is reached
    }

    void transientFile_leavesNoEventsBehind() {
        // A variant is read from memory (no temporary file) and freed with its
        // events. A NoteOnEvent takes itself out of the pending note-on map
        // when it is destroyed - so the map shows whether they were.
        const QByteArray smf = variantSmf({60, 62, 64, 65});
        MidiFile *variant = MidiFile::fromSmf(smf);
        QVERIFY(variant);
        QVERIFY(variant->path().isEmpty());
        QCOMPARE(variant->ticksPerQuarter(), 480);
        const QList<NoteOnEvent *> notes = notesOn(variant, 0);
        QCOMPARE(notes.size(), 4);
        QCOMPARE(notes.at(1)->midiTime(), 480);
        QCOMPARE(variant->channel(0)->progAtTick(0), 110);
        OffEvent::clearOnEvents();
        for (NoteOnEvent *on : notes) OffEvent::enterOnEvent(on);
        QCOMPARE(OffEvent::corruptedOnEvents().size(), 4);
        MidiFile::destroyDetached(variant);
        QCOMPARE(OffEvent::corruptedOnEvents().size(), 0);
        OffEvent::clearOnEvents();

        // not a MIDI file: no file, and nothing to give back
        QVERIFY(!MidiFile::fromSmf(QByteArray("not a midi file")));
        QVERIFY(!MidiFile::fromSmf(QByteArray()));
        MidiFile::destroyDetached(nullptr);
    }

    void addMarkers_oneUndoStep() {
        SongPlan::Plan p = SongPlan::parse(QString::fromUtf8(pirate()));
        const SongAssembly::BandLayout layout = SongAssembly::layoutFor(p);
        MidiFile *song = load(SongAssembly::emptySongSmf(p, layout));
        const int steps = song->protocol()->stepsBack();
        SongAssembly::addMarkers(song, {{0, QStringLiteral("Intro")}, {15360, QStringLiteral("Verse 1")}},
                                 QStringLiteral("Song: section markers"));
        QCOMPARE(song->protocol()->stepsBack(), steps + 1);
        QStringList markers;
        QMultiMap<int, MidiEvent *> *meta = song->channel(16)->eventMap();
        for (auto it = meta->begin(); it != meta->end(); ++it) {
            auto *t = dynamic_cast<TextEvent *>(it.value());
            if (t && t->type() == TextEvent::MARKER) markers << QStringLiteral("%1@%2").arg(t->text()).arg(it.key());
        }
        QCOMPARE(markers, QStringList({"Intro@0", "Verse 1@15360"}));
        song->protocol()->undo(false);
        // undo adopts the snapshot's map and frees the old one - fetch it again
        meta = song->channel(16)->eventMap();
        int left = 0;
        for (auto it = meta->begin(); it != meta->end(); ++it) {
            auto *t = dynamic_cast<TextEvent *>(it.value());
            if (t && t->type() == TextEvent::MARKER) ++left;
        }
        QCOMPARE(left, 0);
    }

    // The Song Builder adds each section's marker into that section's undo
    // step (GrowingUndoStep), as soon as the section is in the song: a stopped
    // build keeps the markers of the sections it built, and one undo takes
    // back the last section with its marker - not every marker at once.
    void addMarkers_joinTheSectionsUndoStep() {
        const Band b = songWithFiddle();
        QVERIFY(b.song);
        MidiFile *song = b.song;
        Protocol *protocol = song->protocol();
        auto markers = [song]() {
            QStringList out;
            QMultiMap<int, MidiEvent *> *meta = song->channel(16)->eventMap(); // fetched anew: undo swaps the map
            for (auto it = meta->begin(); it != meta->end(); ++it) {
                auto *t = dynamic_cast<TextEvent *>(it.value());
                if (t && t->type() == TextEvent::MARKER) out << QStringLiteral("%1@%2").arg(t->text()).arg(it.key());
            }
            return out;
        };
        auto marker = [song](int tick, const QString &name) {
            return [song, tick, name]() {
                return SongAssembly::addMarkers(song, {qMakePair(tick, name)},
                                                QStringLiteral("Song: %1 (marker)").arg(name));
            };
        };
        const int steps = protocol->stepsBack();
        // the first section: its variant, then its marker joins its step
        const QString verse = QStringLiteral("Song: Verse (v2)");
        QCOMPARE(fillWith(b, {74, 76}, verse)(), 2);
        GrowingUndoStep section;
        section.start(song, verse);
        bool joined = false;
        QCOMPARE(section.add(marker(kStart, QStringLiteral("Verse")), &joined), 1);
        QVERIFY(joined);
        QCOMPARE(protocol->stepsBack(), steps + 1);
        QCOMPARE(protocol->undoStep(steps)->description(), verse);
        section.clear();
        // the second section the same way
        const QString chorus = QStringLiteral("Song: Chorus (v5)");
        QCOMPARE(fillWith(b, {79}, chorus)(), 1);
        section.start(song, chorus);
        QCOMPARE(section.add(marker(kEnd, QStringLiteral("Chorus")), &joined), 1);
        QVERIFY(joined);
        QCOMPARE(protocol->stepsBack(), steps + 2);
        QCOMPARE(markers(), QStringList({QStringLiteral("Verse@%1").arg(kStart), QStringLiteral("Chorus@%1").arg(kEnd)}));
        // one undo: the chorus and its marker go, the verse keeps its own
        protocol->undo(false);
        QCOMPARE(markers(), QStringList({QStringLiteral("Verse@%1").arg(kStart)}));
        QVERIFY(!noteWith(song, 1, 79));
        QVERIFY(noteWith(song, 1, 74));
        protocol->undo(false);
        QVERIFY(markers().isEmpty());
        QVERIFY(!noteWith(song, 1, 74));
        QCOMPARE(protocol->stepsBack(), steps);

        // edited in between: the marker becomes a step of its own, the edit stays apart
        QCOMPARE(fillWith(b, {74}, verse)(), 1);
        section.start(song, verse);
        userStep(b);
        QCOMPARE(section.add(marker(kStart, QStringLiteral("Verse")), &joined), 1);
        QVERIFY(!joined);
        protocol->undo(false); // the marker alone
        QVERIFY(markers().isEmpty());
        QVERIFY(noteWith(song, 1, 74));
        QCOMPARE(pitchesOn(song, 2), QList<int>({40}));
    }
};

QTEST_GUILESS_MAIN(TestSongBuilder)
#include "test_song_builder.moc"
