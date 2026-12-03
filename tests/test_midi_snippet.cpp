/*
 * test_midi_snippet
 *
 * MidiCreator: the prompt export (MidiSnippet) and
 * the splice of a generated continuation (GeneratedSplice).
 *
 *  1. vlq() / writeSmf(): the bytes of a minimal format-1 file.
 *  2. build(): the window starts on a bar line, notes sounding past the end
 *     are cut there, one track per channel in channel order with the program
 *     in effect at its first note, tempo/meter/key at tick 0, the meter
 *     restated at an end on a bar line; the SMF loads back into MidiFile.
 *  3. build(): whole bars are dropped from the front to fit the event budget.
 *  4. build(): selection-only and muted tracks; "nothing audible" told apart
 *     from the other failures; skipMuted off hears muted and solo-silenced
 *     channels too.
 *  5. plan(): prompt notes found and left out, output channels mapped back by
 *     prompt-note votes and by track order (midi-composer's remap order, never
 *     onto the drums), an unmappable channel dropped, no stacked " - gen vN",
 *     notes only; targetTick() rescales and offsets; TrackImport::apply puts
 *     the notes at the right ticks/channels.
 *  6. summarize(): note count and length without a MidiFile.
 *
 * Harness: the REAL MidiFile/MidiChannel/MidiTrack/Protocol/MidiEvent stack;
 * only the GUI periphery is ODR-shimmed, same approach as test_track_order.
 */

#include <QtTest/QtTest>
#include <QObject>
#include <QColor>
#include <QDir>
#include <QFile>

#include "support/ScramblingTranslator.h"

#include "../src/generator/GeneratedSplice.h"
#include "../src/generator/MidiSnippet.h"
#include "../src/midi/MidiChannel.h"
#include "../src/midi/MidiFile.h"
#include "../src/midi/MidiTrack.h"
#include "../src/midi/TrackImport.h"
#include "../src/protocol/Protocol.h"
#include "../src/MidiEvent/KeySignatureEvent.h"
#include "../src/MidiEvent/MidiEvent.h"
#include "../src/MidiEvent/NoteOnEvent.h"
#include "../src/MidiEvent/OffEvent.h"
#include "../src/MidiEvent/ProgChangeEvent.h"
#include "../src/MidiEvent/TempoChangeEvent.h"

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

class TestMidiSnippet : public QObject {
    Q_OBJECT

private:
    // 192 tpq, 4/4 (a bar = 768 ticks). Track 1 "Melody" on ch 0 (program 0),
    // a new track "Strings" on ch 3 (program 48), key D major at 0.
    struct Song {
        MidiFile *f = nullptr;
        MidiTrack *melody = nullptr;
        MidiTrack *strings = nullptr;
        QList<NoteOnEvent *> melodyNotes;
    };

    static Song makeSong() {
        Song s;
        s.f = new MidiFile();
        s.melody = s.f->track(1);
        s.melody->setName(QStringLiteral("Melody"));
        s.melody->assignChannel(0);
        s.f->addTrack();
        s.strings = s.f->tracks()->last();
        s.strings->setName(QStringLiteral("Strings"));
        s.strings->assignChannel(3);
        place(s.f, new ProgChangeEvent(3, 48, s.strings), 3, 0);
        place(s.f, new KeySignatureEvent(16, 2, false, s.melody), 16, 0);
        // melody: a quarter note on every beat of bars 1-4
        for (int beat = 0; beat < 16; ++beat) {
            s.melodyNotes << s.f->channel(0)->insertNote(60 + beat % 12, beat * 192, beat * 192 + 180,
                                                         90, s.melody, false);
        }
        // strings: one whole note per bar, the last one sounds into bar 5
        for (int bar = 0; bar < 4; ++bar) {
            s.f->channel(3)->insertNote(48 + bar, bar * 768, bar * 768 + 1000, 70, s.strings, false);
        }
        return s;
    }

    static void place(MidiFile *f, MidiEvent *ev, int ch, int tick) {
        ev->setFile(f);
        f->channel(ch)->insertEvent(ev, tick, false);
    }

    static MidiFile *load(const QByteArray &bytes) {
        const QString path = QDir::temp().filePath(
            QStringLiteral("test_midi_snippet_%1.mid").arg(QDateTime::currentMSecsSinceEpoch()));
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

    static QByteArray note(int ch, int pitch, bool on) {
        QByteArray b;
        b.append(char((on ? 0x90 : 0x80) | ch)).append(char(pitch)).append(char(on ? 80 : 0));
        return b;
    }

private slots:

    void vlq_encodesLikeTheSpec() {
        QCOMPARE(MidiSnippet::vlq(0), QByteArray("\x00", 1));
        QCOMPARE(MidiSnippet::vlq(0x7F), QByteArray("\x7F"));
        QCOMPARE(MidiSnippet::vlq(0x80), QByteArray("\x81\x00", 2));
        QCOMPARE(MidiSnippet::vlq(0x3FFF), QByteArray("\xFF\x7F"));
        QCOMPARE(MidiSnippet::vlq(0x200000), QByteArray("\x81\x80\x80\x00", 4));
    }

    void writeSmf_minimalFile() {
        QList<QList<RawEvent>> tracks;
        tracks.append(QList<RawEvent>());
        // same tick: note-off (order 1) before note-on (order 2)
        tracks.append({{96, 2, note(0, 60, true)}, {96, 1, note(0, 62, false)},
                       {0, 2, note(0, 62, true)}, {200, 1, note(0, 60, false)}});
        const QByteArray smf = MidiSnippet::writeSmf(96, tracks);
        QCOMPARE(smf.left(4), QByteArray("MThd"));
        QCOMPARE(smf.mid(8, 6), QByteArray("\x00\x01\x00\x02\x00\x60", 6));
        // conductor: empty track = delta 0 + end of track
        QCOMPARE(smf.mid(14, 12), QByteArray("MTrk\x00\x00\x00\x04\x00\xFF\x2F\x00", 12));
        const QByteArray expected = QByteArray("\x00\x90\x3E\x50", 4)   // 0: on 62
                                    + QByteArray("\x60\x80\x3E\x00", 4) // 96: off 62
                                    + QByteArray("\x00\x90\x3C\x50", 4) // 96: on 60
                                    + QByteArray("\x68\x80\x3C\x00", 4) // 200: off 60
                                    + QByteArray("\x00\xFF\x2F\x00", 4);
        QCOMPARE(smf.mid(26, 8), QByteArray("MTrk\x00\x00\x00\x14", 8));
        QCOMPARE(smf.mid(34), expected);
    }

    void build_windowOnBarLinesCutAtTheEnd() {
        Song s = makeSong();
        MidiSnippet::Options o;
        o.startTick = 768 + 100; // inside bar 2 -> back to its bar line
        o.endTick = 4 * 768;     // the end of bar 4
        const MidiSnippet::Result r = MidiSnippet::build(s.f, o);
        QVERIFY2(r.ok, qPrintable(r.error.english()));
        QCOMPARE(r.startTick, 768);
        QCOMPARE(r.endTick, 4 * 768);
        QCOMPARE(r.ticksPerQuarter, 192);
        QCOMPARE(r.channels, QList<int>({0, 3}));
        QCOMPARE(r.trackNames.value(0), QStringLiteral("Melody"));
        QCOMPARE(r.trackNames.value(3), QStringLiteral("Strings"));
        QCOMPARE(r.barsDropped, 0);
        // bars 2-4: 12 melody notes + 3 string notes, relative ticks
        QCOMPARE(r.notes.size(), 15);
        QCOMPARE(r.notes.first().tick, 0);
        QCOMPARE(r.notes.first().channel, 0);
        QCOMPARE(r.notes.first().pitch, 64); // beat 4 of the song

        MidiFile *back = load(r.smf);
        QVERIFY(back);
        QCOMPARE(back->ticksPerQuarter(), 192);
        const QList<NoteOnEvent *> strings = notesOn(back, 3);
        QCOMPARE(strings.size(), 3);
        QCOMPARE(strings[0]->midiTime(), 0);
        QCOMPARE(strings[0]->note(), 49);
        // the last string note sounded to 3304; cut at the window end
        QCOMPARE(strings[2]->offEvent()->midiTime(), 3 * 768);
        QCOMPARE(back->channel(3)->progAtTick(0), 48);
        QCOMPARE(notesOn(back, 0).size(), 12);
        // key signature in effect at the start went to tick 0 (track 0)
        bool keyFound = false;
        QMultiMap<int, MidiEvent *> *meta = back->channel(16)->eventMap();
        for (auto it = meta->begin(); it != meta->end(); ++it) {
            if (auto *k = dynamic_cast<KeySignatureEvent *>(it.value())) {
                keyFound = it.key() == 0 && k->tonality() == 2;
            }
        }
        QVERIFY(keyFound);
    }

    // A channel that plays nothing in the window can be announced: a track
    // with its program change only, in channel order with the others.
    void build_announcesSeededChannels() {
        Song s = makeSong();
        s.f->addTrack();
        MidiTrack *bass = s.f->tracks()->last();
        bass->assignChannel(5);
        place(s.f, new ProgChangeEvent(5, 33, bass), 5, 0);
        MidiSnippet::Options o;
        o.startTick = 768;
        o.endTick = 4 * 768;
        o.seedChannels = {5, 3}; // 3 plays anyway - not doubled
        const MidiSnippet::Result r = MidiSnippet::build(s.f, o);
        QVERIFY2(r.ok, qPrintable(r.error.english()));
        QCOMPARE(r.channels, QList<int>({0, 3, 5}));
        QCOMPARE(r.seeded, QList<int>({5}));
        QCOMPARE(r.programs.value(0), 0);
        QCOMPARE(r.programs.value(3), 48);
        QCOMPARE(r.programs.value(5), 33);
        MidiFile *back = load(r.smf);
        QVERIFY(back);
        QCOMPARE(back->numTracks(), 4); // conductor + melody + strings + the announced bass
        QCOMPARE(back->channel(5)->progAtTick(0), 33);
        QVERIFY(notesOn(back, 5).isEmpty());
        QCOMPARE(notesOn(back, 3).size(), 3);
    }

    // Orpheus needs a pitched note to go on from. Drums plus an announced
    // (seeded) instrument are still drums only: the announced channel is in
    // the prompt's channels but has no notes.
    void drumsOnly_announcedChannelsDoNotCount() {
        MidiSnippet::Result r;
        r.ok = true;
        r.channels = {5, 9};
        r.seeded = {5};
        r.notes = {{0, 9, 36}, {96, 9, 42}, {192, 9, 38}};
        QVERIFY(MidiSnippet::drumsOnly(r));
        r.notes.append(MidiSnippet::PromptNote{288, 5, 40}); // a pitched note
        QVERIFY(!MidiSnippet::drumsOnly(r));
        QVERIFY(!MidiSnippet::drumsOnly(MidiSnippet::Result())); // nothing is not "drums only"
    }

    void build_dropsWholeBarsToFitTheBudget() {
        Song s = makeSong();
        MidiSnippet::Options o;
        o.startTick = 0;
        o.endTick = 4 * 768;
        // full window: 16 + 4 notes + 2 programs + 3 meta = 25 events
        o.maxEvents = 16;
        const MidiSnippet::Result r = MidiSnippet::build(s.f, o);
        QVERIFY2(r.ok, qPrintable(r.error.english()));
        // bar 3 on: 8 + 2 notes + 2 + 3 = 15 <= 16 (bar 2 on would be 20)
        QCOMPARE(r.barsDropped, 2);
        QCOMPARE(r.startTick, 2 * 768);
        QCOMPARE(r.notes.size(), 10);
        QVERIFY(r.eventCount <= 16);

        o.maxEvents = 3; // not even the last bar fits
        const MidiSnippet::Result tooDense = MidiSnippet::build(s.f, o);
        QVERIFY(!tooDense.ok);
        QVERIFY(!tooDense.error.isEmpty());
    }

    // A first bar denser than the budget followed by empty bars: dropping the
    // dense bar leaves no note in the window. That is no prompt to continue -
    // sent as one, the model gets an empty song and "continues" nothing.
    void build_noNoteLeftAfterDroppingBarsIsNoPrompt() {
        MidiFile *f = new MidiFile(); // 192 per quarter, 4/4
        MidiTrack *melody = f->track(1);
        melody->assignChannel(0);
        for (int i = 0; i < 12; ++i) {
            f->channel(0)->insertNote(60 + i, i * 64, i * 64 + 60, 90, melody, false); // bar 1 only
        }
        MidiSnippet::Options o;
        o.startTick = 0;
        o.endTick = 4 * 768;
        o.maxEvents = 8; // bar 1 alone has 12 notes
        const MidiSnippet::Result r = MidiSnippet::build(f, o);
        QVERIFY2(!r.ok, qPrintable(QStringLiteral("ok with %1 notes, %2 bars dropped")
                                       .arg(r.notes.size()).arg(r.barsDropped)));
        QVERIFY(r.error.english().contains(QStringLiteral("too dense")));

        // Phase 54: the refusal is the AI's tool error (English) and the tab's
        // status line (translated) - the decision is the same under a
        // translator that alters every sentence
        ScopedScrambling scrambling;
        QVERIFY(scrambling.installed());
        const MidiSnippet::Result again = MidiSnippet::build(f, o);
        QVERIFY(!again.ok);
        QVERIFY(again.nothingAudible == r.nothingAudible);
        QCOMPARE(again.error.english(), r.error.english());
        QVERIFY2(!again.error.display().contains(QStringLiteral("too dense")), qPrintable(again.error.display()));
        QVERIFY2(again.error.display().contains(ScramblingTranslator::scramble(QStringLiteral("too dense"))),
                 qPrintable(again.error.display()));
    }

    // A tempo curve puts its tempo events into the prompt's conductor: they
    // count against the budget like notes (the model reads the first n events).
    void build_tempoCurveCountsAgainstTheBudget() {
        Song s = makeSong();
        for (int tick = 96; tick < 4 * 768; tick += 96) { // an eighth-note ramp, 31 events
            place(s.f, new TempoChangeEvent(17, 500000 - tick * 10, s.f->track(0)), 17, tick);
        }
        MidiSnippet::Options o;
        o.startTick = 0;
        o.endTick = 4 * 768;
        // full window: 20 notes + 2 programs + tempo 1 + 31 + meter + key = 56
        // (counting the conductor as 3 events said 25 and kept every bar)
        o.maxEvents = 40;
        const MidiSnippet::Result r = MidiSnippet::build(s.f, o);
        QVERIFY2(r.ok, qPrintable(r.error.english()));
        // bar 2 on: 15 + 2 + (1 + 23) + 2 + 1 = 44; bar 3 on: 10 + 2 + (1 + 15) + 2 + 1 = 31
        // (the last 1: the meter restated at the window's end, a bar line)
        QCOMPARE(r.barsDropped, 2);
        QCOMPARE(r.startTick, 2 * 768);
        QCOMPARE(r.eventCount, 31);
        QVERIFY(r.eventCount <= o.maxEvents);

        // announced channels count too: one program change each
        o.maxEvents = 30;
        o.seedChannels = {5};
        const MidiSnippet::Result seeded = MidiSnippet::build(s.f, o);
        QVERIFY2(seeded.ok, qPrintable(seeded.error.english()));
        QCOMPARE(seeded.barsDropped, 3);
        QVERIFY(seeded.eventCount <= o.maxEvents);
    }

    void build_selectionOnlyAndMutedTracks() {
        Song s = makeSong();
        MidiSnippet::Options o;
        o.startTick = 0;
        o.endTick = 4 * 768;
        o.onlyEvents = {s.melodyNotes[5], s.melodyNotes[6]};
        const MidiSnippet::Result sel = MidiSnippet::build(s.f, o);
        QVERIFY2(sel.ok, qPrintable(sel.error.english()));
        QCOMPARE(sel.notes.size(), 2);
        QCOMPARE(sel.channels, QList<int>({0}));

        MidiSnippet::Options all;
        all.startTick = 0;
        all.endTick = 4 * 768;
        s.strings->setMuted(true);
        const MidiSnippet::Result unmuted = MidiSnippet::build(s.f, all);
        QVERIFY2(unmuted.ok, qPrintable(unmuted.error.english()));
        QCOMPARE(unmuted.channels, QList<int>({0}));
        QCOMPARE(unmuted.notes.size(), 16);
    }

    // Only "no note in the window" is nothingAudible - the one failure after
    // which a caller may look further back or write new material; a prompt
    // too dense for the model is a failure of its own. With skipMuted off (the
    // Song Builder: a build hears the song it wrote) muted tracks and a
    // channel a solo silences still play in the prompt.
    void build_nothingAudibleAndSkipMuted() {
        Song s = makeSong();
        MidiSnippet::Options rest;
        rest.startTick = 4 * 768; // bars 5-6: no note starts there
        rest.endTick = 6 * 768;
        const MidiSnippet::Result silent = MidiSnippet::build(s.f, rest);
        QVERIFY(!silent.ok);
        QVERIFY(silent.nothingAudible);

        MidiSnippet::Options all;
        all.startTick = 0;
        all.endTick = 4 * 768;
        all.maxEvents = 3; // not even the last bar fits
        const MidiSnippet::Result tooDense = MidiSnippet::build(s.f, all);
        QVERIFY(!tooDense.ok);
        QVERIFY(!tooDense.nothingAudible);
        all.maxEvents = 480;

        // every track muted: nothing audible - unless muting is not asked for
        s.melody->setMuted(true);
        s.strings->setMuted(true);
        const MidiSnippet::Result muted = MidiSnippet::build(s.f, all);
        QVERIFY(!muted.ok);
        QVERIFY(muted.nothingAudible);
        all.skipMuted = false;
        const MidiSnippet::Result heard = MidiSnippet::build(s.f, all);
        QVERIFY2(heard.ok, qPrintable(heard.error.english()));
        QCOMPARE(heard.channels, QList<int>({0, 3}));
        QCOMPARE(heard.notes.size(), 20);
        s.melody->setMuted(false);
        s.strings->setMuted(false);

        // a solo on the strings mutes the melody's channel
        s.f->protocol()->startNewAction(QStringLiteral("Solo"));
        s.f->channel(3)->setSolo(true);
        s.f->protocol()->endAction();
        all.skipMuted = true;
        const MidiSnippet::Result soloed = MidiSnippet::build(s.f, all);
        QVERIFY2(soloed.ok, qPrintable(soloed.error.english()));
        QCOMPARE(soloed.channels, QList<int>({3}));
        all.skipMuted = false;
        const MidiSnippet::Result whole = MidiSnippet::build(s.f, all);
        QVERIFY2(whole.ok, qPrintable(whole.error.english()));
        QCOMPARE(whole.channels, QList<int>({0, 3}));
        QCOMPARE(whole.notes.size(), 20);
    }

    void plan_mapsChannelsBackAndKeepsNewNotesOnly() {
        // The prompt: two notes on document channel 3 (192 tpq), window at
        // tick 1536; channels [3, 5] -> snippet tracks 1 and 2.
        MidiSnippet::Result prompt;
        prompt.ok = true;
        prompt.ticksPerQuarter = 192;
        prompt.startTick = 1536;
        prompt.channels = {3, 5};
        prompt.trackNames = {{3, QStringLiteral("Strings")}, {5, QStringLiteral("Flute")}};
        prompt.notes = {{0, 3, 60}, {192, 3, 64}};

        // The model's answer (480 tpq, remapped channels): track 1 / ch 0 =
        // the prompt notes + two new ones; track 2 / ch 1 = one new note and
        // no prompt note (mapped by track order); track 3 / ch 2 = a new
        // instrument the prompt does not have.
        QList<QList<RawEvent>> tracks;
        tracks.append(QList<RawEvent>());
        tracks.append({{0, 2, note(0, 60, true)}, {400, 1, note(0, 60, false)},
                       {480, 2, note(0, 64, true)}, {900, 1, note(0, 64, false)},
                       {960, 2, note(0, 67, true)}, {1400, 1, note(0, 67, false)},
                       {1440, 2, note(0, 72, true)}, {1900, 1, note(0, 72, false)}});
        tracks.append({{960, 2, note(1, 79, true)}, {1400, 1, note(1, 79, false)}});
        tracks.append({{960, 2, note(2, 40, true)}, {1400, 1, note(2, 40, false)}});
        MidiFile *generated = load(MidiSnippet::writeSmf(480, tracks));
        QVERIFY(generated);

        const GeneratedSplice::Plan p = GeneratedSplice::plan(generated, prompt, QStringLiteral("v1"));
        QVERIFY2(p.ok, qPrintable(p.error.english()));
        QCOMPARE(p.generatedTpq, 480);
        QCOMPARE(p.promptNotesFound, 2);
        QCOMPARE(p.promptNotesMissing, 0);
        QCOMPARE(p.newNotes, 3);
        QCOMPARE(p.droppedNotes, 1);
        QCOMPARE(p.firstNewTick, 960);
        QCOMPARE(p.lastNewTick, 1440);
        QCOMPARE(p.tracks.size(), 2);
        QCOMPARE(p.tracks[0].assignedChannel, 3);
        QCOMPARE(p.tracks[0].name, QStringLiteral("Strings - gen v1"));
        QCOMPARE(p.tracks[0].events.size(), 2);
        QCOMPARE(p.tracks[1].assignedChannel, 5);
        QCOMPARE(p.tracks[1].name, QStringLiteral("Flute - gen v1"));
        QCOMPARE(p.tracks[1].events.size(), 1);

        QCOMPARE(GeneratedSplice::targetTick(960, 480, 192, 1536), 1536 + 384);
        QCOMPARE(GeneratedSplice::targetTick(1440, 480, 192, 1536), 1536 + 576);

        // ... and the import lands there.
        MidiFile *dst = new MidiFile();
        const QHash<MidiEvent *, int> channelOf = p.channelOf;
        TrackImport::apply(
            dst, p.tracks, QStringLiteral("MidiCreator: insert v1"),
            [](int tick) { return GeneratedSplice::targetTick(tick, 480, 192, 1536); },
            [channelOf](MidiEvent *ev) { return channelOf.value(ev, ev->channel()); });
        const QList<NoteOnEvent *> strings = notesOn(dst, 3);
        QCOMPARE(strings.size(), 2);
        QCOMPARE(strings[0]->midiTime(), 1920);
        QCOMPARE(strings[0]->note(), 67);
        QCOMPARE(strings[0]->offEvent()->midiTime(), 1536 + 560);
        QCOMPARE(strings[1]->midiTime(), 2112);
        const QList<NoteOnEvent *> flute = notesOn(dst, 5);
        QCOMPARE(flute.size(), 1);
        QCOMPARE(flute[0]->note(), 79);
        QVERIFY(notesOn(dst, 0).isEmpty());
        QVERIFY(notesOn(dst, 1).isEmpty());
        QVERIFY(notesOn(dst, 2).isEmpty());
    }

    // An announced instrument has no prompt notes to vote with: its output
    // channel is mapped by program - even when the output track order would
    // say otherwise - and drums go to drums.
    void plan_mapsAnnouncedInstrumentsByProgram() {
        MidiSnippet::Result prompt;
        prompt.ok = true;
        prompt.ticksPerQuarter = 480;
        prompt.startTick = 0;
        prompt.channels = {0, 2, 9};
        prompt.programs = {{0, 21}, {2, 33}, {9, 16}};
        prompt.seeded = {2, 9};
        prompt.trackNames = {{0, QStringLiteral("Accordion")}, {2, QStringLiteral("Bass")},
                             {9, QStringLiteral("Drums")}};
        prompt.notes = {{0, 0, 62}};
        QList<QList<RawEvent>> tracks;
        tracks.append(QList<RawEvent>());
        // output track 1 = the bass on ch 1 (track order would say channel 0)
        tracks.append({{0, 0, QByteArray("\xC1\x21", 2)}, {1920, 2, note(1, 38, true)},
                       {2300, 1, note(1, 38, false)}});
        tracks.append({{0, 0, QByteArray("\xC0\x15", 2)}, {0, 2, note(0, 62, true)}, {400, 1, note(0, 62, false)},
                       {1920, 2, note(0, 65, true)}, {2300, 1, note(0, 65, false)}});
        tracks.append({{1920, 2, note(9, 36, true)}, {1950, 1, note(9, 36, false)}});
        MidiFile *generated = load(MidiSnippet::writeSmf(480, tracks));
        QVERIFY(generated);
        const GeneratedSplice::Plan p = GeneratedSplice::plan(generated, prompt, QStringLiteral("v1"));
        QVERIFY2(p.ok, qPrintable(p.error.english()));
        QCOMPARE(p.newNotes, 3);
        QCOMPARE(p.droppedNotes, 0);
        QHash<int, int> perChannel;
        for (const TrackImport::Track &t : p.tracks) perChannel[t.assignedChannel] += t.events.size();
        QCOMPARE(perChannel.value(0), 1);
        QCOMPARE(perChannel.value(2), 1);
        QCOMPARE(perChannel.value(9), 1);
        // analyze() takes the same decision on the raw bytes
        const GeneratedSplice::Analysis a = GeneratedSplice::analyze(MidiSnippet::writeSmf(480, tracks), &prompt);
        QHash<int, int> analysed;
        for (const GeneratedSplice::NoteInfo &n : a.notes) analysed[n.channel]++;
        QCOMPARE(analysed, perChannel);
    }

    // midi-composer numbers the prompt's channels anew (drums keep 9) and
    // orders its tracks by the new numbers: with drums and a pitched channel
    // above 9 the drum track comes last, not in the snippet's place.
    void modelTrackOrder_followsTheRemap() {
        const QHash<int, int> mapped = MidiSnippet::modelChannels({0, 9, 10});
        QCOMPARE(mapped.value(0), 0);
        QCOMPARE(mapped.value(9), 9);
        QCOMPARE(mapped.value(10), 1);
        QCOMPARE(MidiSnippet::modelTrackOrder({0, 9, 10}), QList<int>({0, 10, 9}));
        QCOMPARE(MidiSnippet::modelTrackOrder({0, 3, 5}), QList<int>({0, 3, 5}));
        // ten pitched channels: the tenth gets 10, behind the drums
        const QList<int> many = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
        QCOMPARE(MidiSnippet::modelChannels(many).value(10), 10);
        QCOMPARE(MidiSnippet::modelTrackOrder(many), many);
        QCOMPARE(MidiSnippet::modelTrackOrder({2, 9, 12, 14}), QList<int>({2, 12, 14, 9}));
    }

    // An output channel without votes and without a program match falls back
    // to the track order - midi-composer's, and never onto the drum channel.
    void plan_trackOrderFallbackFollowsTheRemap() {
        MidiSnippet::Result prompt;
        prompt.ok = true;
        prompt.ticksPerQuarter = 480;
        prompt.startTick = 0;
        prompt.channels = {0, 9, 10};
        prompt.programs = {{0, 0}, {9, 0}, {10, 73}};
        prompt.seeded = {9, 10};
        prompt.notes = {{0, 0, 60}};
        // the answer: track 1 = ch 0 (the prompt note + one new), track 2 =
        // channel 10's part on its new number 1 (no program change), track 3 = drums
        QList<QList<RawEvent>> tracks;
        tracks.append(QList<RawEvent>());
        tracks.append({{0, 2, note(0, 60, true)}, {400, 1, note(0, 60, false)},
                       {1920, 2, note(0, 62, true)}, {2300, 1, note(0, 62, false)}});
        tracks.append({{1920, 2, note(1, 79, true)}, {2300, 1, note(1, 79, false)}});
        tracks.append({{1920, 2, note(9, 36, true)}, {1950, 1, note(9, 36, false)}});
        MidiFile *generated = load(MidiSnippet::writeSmf(480, tracks));
        QVERIFY(generated);
        const GeneratedSplice::Plan p = GeneratedSplice::plan(generated, prompt, QStringLiteral("v1"));
        QVERIFY2(p.ok, qPrintable(p.error.english()));
        QHash<int, QList<int>> pitches; // document channel -> new pitches
        for (const TrackImport::Track &t : p.tracks) {
            for (MidiEvent *ev : t.events) pitches[t.assignedChannel] << dynamic_cast<NoteOnEvent *>(ev)->note();
        }
        QCOMPARE(pitches.value(10), QList<int>({79})); // not onto the drums
        QCOMPARE(pitches.value(9), QList<int>({36}));
        QCOMPARE(pitches.value(0), QList<int>({62}));
        const GeneratedSplice::Analysis a = GeneratedSplice::analyze(MidiSnippet::writeSmf(480, tracks), &prompt);
        QHash<int, int> analysed;
        for (const GeneratedSplice::NoteInfo &n : a.notes) analysed[n.channel]++;
        QCOMPARE(analysed.value(10), 1);
        QCOMPARE(analysed.value(9), 1);
    }

    // Two instruments in unison (the same pitches at the same ticks): each
    // prompt note is found on its own channel's output track, so the votes
    // never swap the instruments - also when midi-composer's renumbering
    // (drums and a channel above 9) puts the drum track last.
    void plan_unisonKeepsEachInstrumentOnItsOwnTrack() {
        MidiSnippet::Result prompt;
        prompt.ok = true;
        prompt.ticksPerQuarter = 480;
        prompt.startTick = 0;
        prompt.channels = {2, 9, 12};
        prompt.programs = {{2, 40}, {9, 0}, {12, 41}};
        for (int i = 0; i < 4; ++i) {
            prompt.notes.append({i * 480, 12, 60 + i});
            prompt.notes.append({i * 480, 2, 60 + i});
            prompt.notes.append({i * 480, 9, 36});
        }
        // the answer in the model's order: violin (2 -> 0), viola (12 -> 1), drums;
        // after the prompt each plays a note of its own
        QList<RawEvent> violin, viola, drums;
        for (int i = 0; i < 4; ++i) {
            violin.append({i * 480, 2, note(0, 60 + i, true)});
            violin.append({i * 480 + 400, 1, note(0, 60 + i, false)});
            viola.append({i * 480, 2, note(1, 60 + i, true)});
            viola.append({i * 480 + 400, 1, note(1, 60 + i, false)});
            drums.append({i * 480, 2, note(9, 36, true)});
            drums.append({i * 480 + 30, 1, note(9, 36, false)});
        }
        violin.append({1920, 2, note(0, 76, true)});
        violin.append({2300, 1, note(0, 76, false)});
        viola.append({1920, 2, note(1, 52, true)});
        viola.append({2300, 1, note(1, 52, false)});
        QList<QList<RawEvent>> tracks;
        tracks.append(QList<RawEvent>());
        tracks << violin << viola << drums;
        const QByteArray smf = MidiSnippet::writeSmf(480, tracks);
        MidiFile *generated = load(smf);
        QVERIFY(generated);
        const GeneratedSplice::Plan p = GeneratedSplice::plan(generated, prompt, QStringLiteral("v1"));
        QVERIFY2(p.ok, qPrintable(p.error.english()));
        QCOMPARE(p.promptNotesMissing, 0);
        QHash<int, QList<int>> pitches; // document channel -> new pitches
        for (const TrackImport::Track &t : p.tracks) {
            for (MidiEvent *ev : t.events) pitches[t.assignedChannel] << dynamic_cast<NoteOnEvent *>(ev)->note();
        }
        QCOMPARE(pitches.value(2), QList<int>({76}));
        QCOMPARE(pitches.value(12), QList<int>({52}));
        // the summaries read the same mapping
        const GeneratedSplice::Analysis a = GeneratedSplice::analyze(smf, &prompt);
        QHash<int, QList<int>> analysed;
        for (const GeneratedSplice::NoteInfo &n : a.notes) analysed[n.channel] << n.pitch;
        QCOMPARE(analysed.value(2), QList<int>({76}));
        QCOMPARE(analysed.value(12), QList<int>({52}));
    }

    // A continuation's track names never stack the marks of the ones before.
    void plan_trackNameWithoutOldMarks() {
        QCOMPARE(GeneratedSplice::baseTrackName(QStringLiteral("Flute - gen v3 - gen v5")), QStringLiteral("Flute"));
        QCOMPARE(GeneratedSplice::baseTrackName(QStringLiteral("Lead - gen v12")), QStringLiteral("Lead"));
        QCOMPARE(GeneratedSplice::baseTrackName(QStringLiteral("Strings")), QStringLiteral("Strings"));
        QCOMPARE(GeneratedSplice::baseTrackName(QStringLiteral("gen v2 lead")), QStringLiteral("gen v2 lead"));
        MidiSnippet::Result prompt;
        prompt.ok = true;
        prompt.ticksPerQuarter = 480;
        prompt.channels = {3};
        prompt.trackNames = {{3, QStringLiteral("Strings - gen v2")}};
        prompt.notes = {{0, 3, 60}};
        QList<QList<RawEvent>> tracks;
        tracks.append(QList<RawEvent>());
        tracks.append({{0, 2, note(0, 60, true)}, {400, 1, note(0, 60, false)},
                       {960, 2, note(0, 64, true)}, {1400, 1, note(0, 64, false)}});
        MidiFile *generated = load(MidiSnippet::writeSmf(480, tracks));
        QVERIFY(generated);
        const GeneratedSplice::Plan p = GeneratedSplice::plan(generated, prompt, QStringLiteral("v5"));
        QVERIFY2(p.ok, qPrintable(p.error.english()));
        QCOMPARE(p.tracks.value(0).name, QStringLiteral("Strings - gen v5"));
    }

    // The program a channel is announced with: the one at its first note in
    // the window, not the one at the window's start (a file setting its
    // programs a few ticks after a reset would be all pianos); an announced
    // channel gets the one at the window's end, where it comes in.
    void build_programAtTheFirstNote() {
        Song s = makeSong();
        s.f->addTrack();
        MidiTrack *bass = s.f->tracks()->last();
        bass->assignChannel(2);
        place(s.f, new ProgChangeEvent(2, 33, bass), 2, 5);
        s.f->channel(2)->insertNote(40, 10, 180, 90, bass, false);
        s.f->addTrack();
        MidiTrack *choir = s.f->tracks()->last();
        choir->assignChannel(6);
        place(s.f, new ProgChangeEvent(6, 52, choir), 6, 4 * 768);
        MidiSnippet::Options o;
        o.startTick = 0;
        o.endTick = 4 * 768;
        o.seedChannels = {6};
        const MidiSnippet::Result r = MidiSnippet::build(s.f, o);
        QVERIFY2(r.ok, qPrintable(r.error.english()));
        QCOMPARE(r.programs.value(2), 33);
        QCOMPARE(r.programs.value(6), 52);
        QCOMPARE(r.programs.value(3), 48);
    }

    // The window's end reaches the model: on a bar line the meter is restated
    // there (the model times events from the one before and reads no end of
    // track); a window ending inside a bar gets nothing invented.
    void build_endAnchoredOnABarLine() {
        Song s = makeSong();
        MidiSnippet::Options o;
        o.startTick = 0;
        o.endTick = 6 * 768; // two empty bars before the end
        const MidiSnippet::Result r = MidiSnippet::build(s.f, o);
        QVERIFY2(r.ok, qPrintable(r.error.english()));
        QVERIFY(r.endAnchored);
        MidiFile *back = load(r.smf);
        QVERIFY(back);
        QVERIFY(back->timeSignatureEvents()->contains(6 * 768));
        o.endTick = 6 * 768 - 100;
        const MidiSnippet::Result inside = MidiSnippet::build(s.f, o);
        QVERIFY2(inside.ok, qPrintable(inside.error.english()));
        QVERIFY(!inside.endAnchored);
        QCOMPARE(inside.eventCount, r.eventCount - 1);
    }

    void plan_nothingNew() {
        MidiSnippet::Result prompt;
        prompt.ok = true;
        prompt.ticksPerQuarter = 480;
        prompt.channels = {0};
        prompt.notes = {{0, 0, 60}};
        QList<QList<RawEvent>> tracks;
        tracks.append(QList<RawEvent>());
        tracks.append({{10, 2, note(0, 60, true)}, {400, 1, note(0, 60, false)}});
        MidiFile *generated = load(MidiSnippet::writeSmf(480, tracks));
        QVERIFY(generated);
        const GeneratedSplice::Plan p = GeneratedSplice::plan(generated, prompt, QStringLiteral("v2"));
        QVERIFY(!p.ok);
        QCOMPARE(p.promptNotesFound, 1); // 10 ticks off is within 1/16 beat
        QCOMPARE(p.newNotes, 0);
    }

    void summarize_countsNotes() {
        QList<QList<RawEvent>> tracks;
        tracks.append({{0, 0, QByteArray("\xFF\x51\x03\x07\xA1\x20", 6)}});
        tracks.append({{0, 2, note(0, 60, true)}, {100, 1, note(0, 60, false)},
                       {960, 2, note(0, 62, true)}, {1000, 1, note(0, 62, false)}});
        tracks.append({{480, 2, note(9, 36, true)}, {500, 1, note(9, 36, false)}});
        const GeneratedSplice::Summary s = GeneratedSplice::summarize(MidiSnippet::writeSmf(480, tracks));
        QVERIFY(s.ok);
        QCOMPARE(s.ticksPerQuarter, 480);
        QCOMPARE(s.notes, 3);
        QCOMPARE(s.lastNoteTick, 960);
        QVERIFY(!GeneratedSplice::summarize(QByteArray("garbage")).ok);
    }
};

QTEST_GUILESS_MAIN(TestMidiSnippet)
#include "test_midi_snippet.moc"
