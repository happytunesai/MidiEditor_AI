/*
 * test_orpheus
 *
 * MidiCreator: the Orpheus Music Transformer
 * backend's pure parts - everything without network.
 *
 *  1. OrpheusConvert::read(): notes in milliseconds through a tempo map,
 *     programs, channel order, announced (silent) channels; msAt/tickAt.
 *  2. align(): the output's leading notes repeat the prompt's END (with a
 *     stray lead-in note), found by instrument + pitch + time.
 *  3. continuation(): the result in midi-composer's form - the prompt's own
 *     notes plus the new ones on the prompt's grid and channels (snapped),
 *     the lead-in and our join notes gone; GeneratedSplice maps it back.
 *  4. withJoinNotes(): when instruments are announced the whole band joins on
 *     the bar line after the last note, each with a pitch of the last bar's
 *     harmony (the root to the lowest instrument, a kick on drums).
 *  5. composeSeed() / composition(): count-in and tonic chord on our tempo,
 *     meter and key; the result starts on the seed's downbeat, seed dropped.
 *  6. OrpheusBackend: model names, the Space schema, the 13 inputs.
 *  7. Re-pitching (inpainting): the chosen notes' pitch tokens with their
 *     instrument's range (also behind a cut window); the file with new pitches;
 *     never a pitch the chord still has, before or after the drawn note.
 *  8. Edge cases of the conversion: no stacked same-pitch notes after the
 *     snap, a gap the time tokens cannot hold before the join notes, notes of
 *     4 s and more kept by the native writer, more instruments than channels,
 *     the compose seed's key spelled as typed, the Space's outputs checked.
 */

#include <QtTest/QtTest>
#include <QColor>
#include <QJsonArray>
#include <QJsonObject>
#include <QObject>

#include <algorithm>
#include <cmath>
#include <vector>

#include "support/ScramblingTranslator.h"

#include "../src/generator/GeneratedSplice.h"
#include "../src/generator/MidiSnippet.h"
#include "../src/generator/OrpheusBackend.h"
#include "../src/generator/OrpheusConvert.h"
#include "../src/generator/OrpheusGenerator.h"
#include "../src/generator/OrpheusTokenizer.h"
#include "../src/midi/MidiFile.h"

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
using OrpheusConvert::Note;

class TestOrpheus : public QObject {
    Q_OBJECT

private:
    static QByteArray meta(int type, const QByteArray &data) {
        QByteArray b;
        b.append(char(0xFF)).append(char(type)).append(MidiSnippet::vlq(quint32(data.size()))).append(data);
        return b;
    }
    static QByteArray tempo(int us) {
        QByteArray d;
        d.append(char((us >> 16) & 0xFF)).append(char((us >> 8) & 0xFF)).append(char(us & 0xFF));
        return meta(0x51, d);
    }
    static QByteArray meter44() { return meta(0x58, QByteArray("\x04\x02\x18\x08", 4)); }
    static QByteArray on(int ch, int pitch, int vel = 90) {
        QByteArray b;
        b.append(char(0x90 | ch)).append(char(pitch)).append(char(vel));
        return b;
    }
    static QByteArray off(int ch, int pitch) {
        QByteArray b;
        b.append(char(0x80 | ch)).append(char(pitch)).append(char(0));
        return b;
    }
    static QByteArray program(int ch, int p) {
        QByteArray b;
        b.append(char(0xC0 | ch)).append(char(p));
        return b;
    }
    static void note(QList<RawEvent> &t, int ch, int pitch, int at, int len) {
        t.append({at, 2, on(ch, pitch)});
        t.append({at + len, 1, off(ch, pitch)});
    }

    // A MidiSnippet-like prompt at 480 tpq, 150 BPM (a quarter = 400 ms), 4/4:
    // ch 0 accordion (21) plays 4 bars of eighths, ch 2 bass (34) and ch 9
    // drums are announced (program only).
    static QByteArray prompt() {
        QList<QList<RawEvent>> tracks;
        tracks.append({{0, 0, tempo(400000)}, {0, 0, meter44()}});
        QList<RawEvent> acc{{0, 0, program(0, 21)}};
        const int line[] = {62, 65, 69, 67, 65, 64, 62, 60};
        for (int i = 0; i < 32; ++i) note(acc, 0, line[i % 8], i * 240, 220);
        tracks.append(acc);
        tracks.append({{0, 0, program(2, 34)}});
        tracks.append({{0, 0, program(9, 16)}});
        return MidiSnippet::writeSmf(480, tracks);
    }

    // What Orpheus returns: 1000 tpq, 60 BPM (a tick = a millisecond), one
    // track, channels by first appearance - a stray piano note, the preview
    // (\a previewFrom..end of \a sent, starting at 0 ms) and new notes.
    static QByteArray orpheusOutput(const OrpheusConvert::Song &sent, double previewFromMs,
                                    const QList<Note> &newNotes) {
        QList<RawEvent> t{{0, 0, tempo(1000000)}};
        QHash<int, int> channelOf; // program -> output channel
        int next = 0;
        auto channelFor = [&](int prog) {
            if (prog == OrpheusConvert::kDrums) return 9;
            if (!channelOf.contains(prog)) {
                if (next == 9) ++next;
                channelOf.insert(prog, next);
                t.append({0, 0, program(next, prog)});
                ++next;
            }
            return channelOf.value(prog);
        };
        const int stray = channelFor(0);
        note(t, stray, 60, 0, 128);
        for (const Note &n : sent.notes) {
            if (n.ms + 0.5 < previewFromMs) continue;
            const int ch = channelFor(n.program);
            note(t, ch, n.pitch, int(std::lround(n.ms - previewFromMs)), qMax(16, int(std::lround(n.durMs))));
        }
        for (const Note &n : newNotes) {
            note(t, channelFor(n.program), n.pitch, int(std::lround(n.ms)), int(std::lround(n.durMs)));
        }
        return MidiSnippet::writeSmf(1000, {t});
    }

    static Note newNote(double ms, int program, int pitch, double durMs = 180) {
        Note n;
        n.ms = ms;
        n.durMs = durMs;
        n.program = program;
        n.pitch = pitch;
        return n;
    }

    static QList<Note> notesOfChannel(const OrpheusConvert::Song &s, int ch) {
        QList<Note> out;
        for (const Note &n : s.notes) if (n.channel == ch) out << n;
        return out;
    }

private slots:

    void read_msThroughTheTempoMap() {
        const OrpheusConvert::Song s = OrpheusConvert::read(prompt());
        QVERIFY2(s.ok, qPrintable(s.error.english()));
        QCOMPARE(s.tpq, 480);
        QCOMPARE(s.channels, QList<int>({0, 2, 9}));
        QCOMPARE(s.silentChannels, QList<int>({2, 9}));
        QCOMPARE(s.programs.value(0), 21);
        QCOMPARE(s.programs.value(2), 34);
        QCOMPARE(s.notes.size(), 32);
        QCOMPARE(s.notes.at(1).ms, 200.0); // an eighth at 150 BPM
        QCOMPARE(s.notes.at(1).program, 21);
        QCOMPARE(s.endTick, qint64(31 * 240 + 220));

        // two tempos: 120 BPM, from bar 2 on 60 BPM
        QList<QList<RawEvent>> tracks;
        tracks.append({{0, 0, tempo(500000)}, {1920, 0, tempo(1000000)}});
        QList<RawEvent> t{{0, 0, program(0, 0)}};
        note(t, 0, 60, 3840, 480);
        tracks.append(t);
        const OrpheusConvert::Song two = OrpheusConvert::read(MidiSnippet::writeSmf(480, tracks));
        QCOMPARE(OrpheusConvert::msAt(two, 1920), 2000.0);
        QCOMPARE(OrpheusConvert::msAt(two, 3840), 6000.0);
        QCOMPARE(two.notes.first().ms, 6000.0);
        QCOMPARE(two.notes.first().durMs, 1000.0);
        QCOMPARE(OrpheusConvert::tickAt(two, 6000.0), 3840.0);
        QCOMPARE(OrpheusConvert::tickAt(two, 1000.0), 960.0);
        QCOMPARE(OrpheusConvert::tickAt(two, 7000.0), 4320.0); // the last tempo continues
    }

    void align_findsTheEndOfThePrompt() {
        const OrpheusConvert::Song sent = OrpheusConvert::read(prompt());
        // preview: the last 2 bars (from 3200 ms), then new notes 1 bar later
        const QByteArray out = orpheusOutput(sent, 3200.0, {newNote(3300, 21, 74), newNote(3500, 34, 38)});
        const OrpheusConvert::Song o = OrpheusConvert::read(out);
        const OrpheusConvert::Alignment a = OrpheusConvert::align(sent.notes, o.notes);
        QVERIFY(a.ok);
        QCOMPARE(a.offsetMs, 3200.0);
        QCOMPARE(a.matched, 16); // the two preview bars of eighths
        QVERIFY(!a.isPrompt.first()); // the stray piano note
        QCOMPARE(a.previewEndMs, 3000.0); // the last eighth of the prompt (6200 ms in the song)
        int flagged = 0;
        for (bool b : a.isPrompt) flagged += b ? 1 : 0;
        QCOMPARE(flagged, 16);
        // nothing in common: no alignment
        QList<Note> foreign;
        for (int i = 0; i < 20; ++i) foreign << newNote(i * 100, 73, 80 + i % 3);
        QVERIFY(!OrpheusConvert::align(sent.notes, foreign).ok);
    }

    // On loop material an offset a loop earlier also "matches" the new notes
    // when the model plays the loop again - judged on the preview only, the
    // true end wins, and the new loop bars stay new.
    void align_loopMaterialKeepsTheTrueEnd() {
        QList<QList<RawEvent>> tracks;
        tracks.append({{0, 0, tempo(400000)}, {0, 0, meter44()}});
        QList<RawEvent> acc{{0, 0, program(0, 21)}};
        const int line[] = {62, 65, 69, 67, 65, 64, 62, 60};
        for (int i = 0; i < 64; ++i) note(acc, 0, line[i % 8], i * 240, 220);
        tracks.append(acc);
        const OrpheusConvert::Song sent = OrpheusConvert::read(MidiSnippet::writeSmf(480, tracks));
        QCOMPARE(sent.notes.size(), 64);
        // 64 notes = 192 tokens: the preview is the last 40 (from 4800 ms); the
        // model goes on with two more bars of the same loop
        QList<Note> again;
        for (int i = 0; i < 16; ++i) again << newNote(8000 + i * 200, 21, line[i % 8]);
        const OrpheusConvert::Song o = OrpheusConvert::read(orpheusOutput(sent, 4800.0, again));
        const OrpheusConvert::Alignment a = OrpheusConvert::align(sent.notes, o.notes);
        QVERIFY(a.ok);
        QCOMPARE(a.offsetMs, 4800.0); // judged on 80 notes it was 1600: two bars early
        QCOMPARE(a.previewEndMs, 7800.0);
        int flagged = 0;
        for (bool b : a.isPrompt) flagged += b ? 1 : 0;
        QCOMPARE(flagged, 40);
        QCOMPARE(a.matched, 40);
    }

    // A new note just after the join chord with one of its pitches (two 16 ms
    // steps later) is not part of the preview: notes at the join's onset stay.
    void align_newNoteNearTheEndIsNoRepeat() {
        const OrpheusConvert::Song sent = OrpheusConvert::read(prompt());
        // the last prompt note: accordion 60 at 6200 ms = output 3000
        const QByteArray out = orpheusOutput(sent, 3200.0, {newNote(3000, 34, 45), newNote(3032, 21, 60)});
        const OrpheusConvert::Song o = OrpheusConvert::read(out);
        const OrpheusConvert::Alignment a = OrpheusConvert::align(sent.notes, o.notes);
        QVERIFY(a.ok);
        QCOMPARE(a.offsetMs, 3200.0);
        QCOMPARE(a.previewEndMs, 3000.0); // not 3032
        int flagged = 0;
        for (bool b : a.isPrompt) flagged += b ? 1 : 0;
        QCOMPARE(flagged, 16);
    }

    void continuation_onThePromptsGrid() {
        const QByteArray original = prompt();
        int added = 0;
        const QByteArray sentBytes = OrpheusConvert::withJoinNotes(original, &added);
        QCOMPARE(added, 3); // the whole band joins: accordion, bass and drums
        const OrpheusConvert::Song sent = OrpheusConvert::read(sentBytes);
        const OrpheusConvert::Song orig = OrpheusConvert::read(original);
        // the join notes sit on the bar line after the last note: tick 7680 = 6400 ms;
        // the preview starts at 3200 ms -> output 3200 ms is the join; new notes after it
        const QByteArray out = orpheusOutput(sent, 3200.0,
                                             {newNote(3207, 21, 74, 190),    // 1 ms off the grid, 7 ms late
                                              newNote(3400, 34, 38, 400),
                                              newNote(3400, OrpheusConvert::kDrums, 36, 100),
                                              newNote(3600, 73, 81, 200)});  // a flute the prompt lacks
        const OrpheusConvert::Converted c = OrpheusConvert::continuation(sent, orig, out);
        QVERIFY2(c.ok, qPrintable(c.error.english()));
        QCOMPARE(c.newNotes, 4);
        QCOMPARE(c.droppedLeadIn, 1);
        const OrpheusConvert::Song r = OrpheusConvert::read(c.smf);
        QCOMPARE(r.tpq, 480);
        QCOMPARE(r.tempos.first().second, 400000);
        QCOMPARE(r.channels.mid(0, 3), QList<int>({0, 2, 9})); // the prompt's order first
        QCOMPARE(r.programs.value(2), 34);
        // the prompt's own 32 notes are there, exactly
        const QList<Note> acc = notesOfChannel(r, 0);
        QCOMPARE(acc.size(), 33);
        QCOMPARE(acc.at(31).tick, qint64(31 * 240));
        // new notes: 6400 ms + 7 ms -> tick 7680 + 8.4 -> snapped to 7680
        QCOMPARE(acc.at(32).tick, qint64(7680));
        QCOMPARE(acc.at(32).pitch, 74);
        const QList<Note> bass = notesOfChannel(r, 2);
        QCOMPARE(bass.size(), 1);             // the join note is gone
        QCOMPARE(bass.first().tick, qint64(7920));
        QCOMPARE(bass.first().pitch, 38);
        QCOMPARE(notesOfChannel(r, 9).size(), 1);
        QCOMPARE(notesOfChannel(r, 9).first().pitch, 36);
        QCOMPARE(notesOfChannel(r, 9).first().tick, qint64(7920));
        // the flute got a channel of its own behind the prompt's
        QCOMPARE(r.channels.size(), 4);
        QCOMPARE(r.programs.value(r.channels.at(3)), 73);

        // GeneratedSplice takes it like a midi-composer variant
        MidiSnippet::Result p;
        p.ok = true;
        p.ticksPerQuarter = 480;
        p.startTick = 0;
        p.channels = {0, 2, 9};
        p.programs = {{0, 21}, {2, 34}, {9, 16}};
        for (const Note &n : orig.notes) p.notes.append({int(n.tick), n.channel, n.pitch});
        const GeneratedSplice::Analysis an = GeneratedSplice::analyze(c.smf, &p);
        QCOMPARE(an.promptNotesFound, 32);
        QCOMPARE(an.promptNotesMissing, 0);
        QHash<int, int> perChannel;
        for (const GeneratedSplice::NoteInfo &n : an.notes) perChannel[n.channel]++;
        QCOMPARE(perChannel.value(0), 1);
        QCOMPARE(perChannel.value(2), 1);
        QCOMPARE(perChannel.value(9), 1);
    }

    // Orpheus' 16 ms steps do not divide the beat: an eighth at 150 BPM (200 ms)
    // comes back as 192 and 208 ms by turns - the result lands on the eighths
    // anyway, while a real thirty-second stays one.
    void snap_jitteredEighthsLandOnTheGrid() {
        const OrpheusConvert::Song orig = OrpheusConvert::read(prompt());
        const OrpheusConvert::Song sent = OrpheusConvert::read(OrpheusConvert::withJoinNotes(prompt()));
        // the preview starts at 3200 ms; the join chord sits at output 3200 (song 6400)
        QList<Note> fresh;
        double t = 3200.0;
        for (int i = 0; i < 5; ++i) {
            fresh << newNote(t, 21, 70 + i, 150);
            t += (i % 2) ? 208.0 : 192.0;
        }
        fresh << newNote(3200.0 + 50.0, 34, 45, 40); // a thirty-second after the downbeat
        const OrpheusConvert::Converted c =
            OrpheusConvert::continuation(sent, orig, orpheusOutput(sent, 3200.0, fresh));
        QVERIFY2(c.ok, qPrintable(c.error.english()));
        const OrpheusConvert::Song r = OrpheusConvert::read(c.smf);
        QList<qint64> acc;
        for (const Note &n : notesOfChannel(r, 0)) {
            if (n.tick >= 7680) acc << n.tick;
        }
        QCOMPARE(acc, QList<qint64>({7680, 7920, 8160, 8400, 8640}));
        // the prompt keeps to sixteenths: the thirty-second lands on the song's grid
        // (a prompt with thirty-seconds of its own would keep it at 7740)
        QCOMPARE(notesOfChannel(r, 2).first().tick, qint64(7800));
        QVERIFY(notesOfChannel(r, 2).first().tick % 120 == 0);
    }

    void joinNotes_announcedInstrumentsEnter() {
        const OrpheusConvert::Song s = OrpheusConvert::read(OrpheusConvert::withJoinNotes(prompt()));
        QCOMPARE(s.silentChannels, QList<int>());
        const QList<Note> bass = notesOfChannel(s, 2);
        QCOMPARE(bass.size(), 1);
        QCOMPARE(bass.first().tick, qint64(7680)); // the bar line after the last note
        QVERIFY(bass.first().pitch >= 36 && bass.first().pitch < 48);
        // the last bar's strongest pitch class: D (62, 65, 69, 67, 65, 64, 62, 60 -> D twice)
        QCOMPARE(bass.first().pitch % 12, 2);
        QCOMPARE(notesOfChannel(s, 9).first().pitch, 36);
        // the accordion, already playing, joins too (else Orpheus dropped it) - with the next
        // pitch class of the harmony, the root went to the lowest instrument
        const QList<Note> acc = notesOfChannel(s, 0);
        QCOMPARE(acc.size(), 33);
        QCOMPARE(acc.last().tick, qint64(7680));
        QCOMPARE(acc.last().pitch, 65);
        // nothing announced: unchanged
        QList<QList<RawEvent>> tracks;
        tracks.append({{0, 0, tempo(500000)}});
        QList<RawEvent> t{{0, 0, program(0, 0)}};
        note(t, 0, 60, 0, 240);
        tracks.append(t);
        const QByteArray plain = MidiSnippet::writeSmf(480, tracks);
        int added = -1;
        QCOMPARE(OrpheusConvert::withJoinNotes(plain, &added), plain);
        QCOMPARE(added, 0);
    }

    // A meter change inside the prompt moves the bar lines: 4 bars of 4/4,
    // then 2 bars of 3/4 - the band joins at 7680 + 2 x 1440, not on the
    // 4/4 grid (11520, beat 3 of a 3/4 bar).
    void joinNotes_followTheMeterAtTheEnd() {
        QList<QList<RawEvent>> tracks;
        tracks.append({{0, 0, tempo(400000)}, {0, 0, meter44()},
                       {7680, 0, meta(0x58, QByteArray("\x03\x02\x18\x08", 4))}});
        QList<RawEvent> acc{{0, 0, program(0, 21)}};
        for (int at = 0; at < 10560; at += 240) note(acc, 0, 62, at, 220); // last note ends at 10540
        tracks.append(acc);
        tracks.append({{0, 0, program(2, 34)}});
        const OrpheusConvert::Song s =
            OrpheusConvert::read(OrpheusConvert::withJoinNotes(MidiSnippet::writeSmf(480, tracks)));
        const QList<Note> bass = notesOfChannel(s, 2);
        QCOMPARE(bass.size(), 1);
        QCOMPARE(bass.first().tick, qint64(10560));
    }

    // A coarse division under a fine meter (12 ticks a quarter, 3/64) has less
    // than a tick per beat: the bar is still a bar, and the join note has a length.
    void joinNotes_coarseDivisionFineMeter() {
        QList<QList<RawEvent>> tracks;
        tracks.append({{0, 0, tempo(500000)}, {0, 0, meta(0x58, QByteArray("\x03\x06\x18\x08", 4))}});
        QList<RawEvent> acc{{0, 0, program(0, 21)}};
        note(acc, 0, 62, 0, 10);
        tracks.append(acc);
        tracks.append({{0, 0, program(2, 34)}});
        int added = 0;
        const OrpheusConvert::Song s =
            OrpheusConvert::read(OrpheusConvert::withJoinNotes(MidiSnippet::writeSmf(12, tracks), &added));
        QVERIFY(s.ok);
        QCOMPARE(added, 2);
        const QList<Note> bass = notesOfChannel(s, 2);
        QCOMPARE(bass.size(), 1);
        QCOMPARE(bass.first().tick, qint64(12)); // the bar line (3 ticks a bar) after the note's end at 10
        QCOMPARE(bass.first().endTick, qint64(13));
    }

    // A tempo of 0 has no time per tick: read as 120 BPM, as the editor reads it.
    void read_tempoZeroIsTheDefault() {
        QList<QList<RawEvent>> tracks;
        tracks.append({{0, 0, tempo(0)}});
        QList<RawEvent> t{{0, 0, program(0, 0)}};
        note(t, 0, 60, 480, 240);
        tracks.append(t);
        const OrpheusConvert::Song s = OrpheusConvert::read(MidiSnippet::writeSmf(480, tracks));
        QVERIFY(s.ok);
        QCOMPARE(s.tempos.first().second, 500000);
        QCOMPARE(s.notes.size(), 1);
        QCOMPARE(s.notes.first().ms, 500.0);
        QCOMPARE(OrpheusConvert::tickAt(s, 500.0), 480.0);
    }

    void composeSeed_andComposition() {
        const OrpheusConvert::Seed seed = OrpheusConvert::composeSeed({21, 34, 73}, true, 150, 4, 4, "Dm");
        QCOMPARE(seed.downbeatTick, qint64(1920));
        const OrpheusConvert::Song s = OrpheusConvert::read(seed.smf);
        QCOMPARE(s.tempos.first().second, 400000);
        QCOMPARE(s.numerator, 4);
        const QList<Note> hats = notesOfChannel(s, 9);
        QCOMPARE(hats.size(), 11); // eight hi-hat eighths, kick and snare, the kick on the downbeat
        QCOMPARE(hats.first().pitch, 36);          // the kick on the one
        QCOMPARE(hats.first().tick, qint64(0));
        int snares = 0;
        for (const Note &n : hats) snares += (n.pitch == 38 && n.tick == 960) ? 1 : 0;
        QCOMPARE(snares, 1);                       // the snare in the middle of the bar
        QCOMPARE(hats.last().pitch, 36);
        QCOMPARE(hats.last().tick, qint64(1920));
        // the D minor triad, one tone per instrument in its register
        QCOMPARE(notesOfChannel(s, 0).first().pitch, 62);  // accordion: D4
        QCOMPARE(notesOfChannel(s, 1).first().pitch, 45);  // bass: A2
        QCOMPARE(notesOfChannel(s, 2).first().pitch, 77);  // flute: F5
        QCOMPARE(s.programs.value(1), 34);
        // no drums: the first instrument gives the pulse
        const OrpheusConvert::Song quiet = OrpheusConvert::read(
            OrpheusConvert::composeSeed({73}, false, 90, 3, 4, "G").smf);
        QCOMPARE(notesOfChannel(quiet, 9).size(), 0);
        QCOMPARE(notesOfChannel(quiet, 0).size(), 7); // an arpeggio of 6 eighths + the chord tone
        QCOMPARE(notesOfChannel(quiet, 0).first().pitch % 12, 7);

        // Orpheus repeats the whole (short) seed, then composes; the downbeat
        // (1920 ticks = 1600 ms) becomes tick 0
        const QByteArray out = orpheusOutput(s, 0.0, {newNote(1700, 21, 69), newNote(1900, 34, 38, 300),
                                                      newNote(1900, OrpheusConvert::kDrums, 38, 50)});
        const OrpheusConvert::Converted c = OrpheusConvert::composition(seed, out);
        QVERIFY2(c.ok, qPrintable(c.error.english()));
        QCOMPARE(c.newNotes, 3);
        QCOMPARE(c.droppedLeadIn, 1); // the stray note
        const OrpheusConvert::Song r = OrpheusConvert::read(c.smf);
        QCOMPARE(r.tempos.first().second, 400000);
        QCOMPARE(r.numerator, 4);
        QCOMPARE(r.notes.size(), 3); // no seed note
        QCOMPARE(r.notes.at(0).tick, qint64(120)); // 100 ms after the downbeat = a sixteenth
        QCOMPARE(r.notes.at(0).program, 21);
        QCOMPARE(r.notes.at(1).tick, qint64(360));
        QCOMPARE(notesOfChannel(r, 9).size(), 1);
    }

    void composition_dropsWhatComesBeforeTheDownbeat() {
        const OrpheusConvert::Seed seed = OrpheusConvert::composeSeed({21}, true, 150, 4, 4, "C");
        const OrpheusConvert::Song s = OrpheusConvert::read(seed.smf);
        // new notes: one at 1000 ms (inside the count-in bar), two after the downbeat (1600 ms)
        const QByteArray out = orpheusOutput(s, 0.0, {newNote(1000, 21, 64), newNote(1800, 21, 67),
                                                      newNote(2000, 21, 72)});
        const OrpheusConvert::Converted c = OrpheusConvert::composition(seed, out);
        QVERIFY2(c.ok, qPrintable(c.error.english()));
        const OrpheusConvert::Song r = OrpheusConvert::read(c.smf);
        QCOMPARE(r.notes.size(), 2);
        QCOMPARE(r.notes.at(0).tick, qint64(240)); // 200 ms after the downbeat = an eighth
        QCOMPARE(r.notes.at(1).tick, qint64(480));
        QCOMPARE(r.programs.value(r.notes.at(0).channel), 21);
    }

    void keysAndRegisters() {
        bool minor = false;
        QCOMPARE(OrpheusConvert::tonicOf("Dm", &minor), 2);
        QVERIFY(minor);
        QCOMPARE(OrpheusConvert::tonicOf("F#", &minor), 6);
        QVERIFY(!minor);
        QCOMPARE(OrpheusConvert::tonicOf("Bb", &minor), 10);
        QCOMPARE(OrpheusConvert::tonicOf(QStringLiteral("E") + QChar(0x266D) + "m", &minor), 3);
        QVERIFY(minor);
        QCOMPARE(OrpheusConvert::tonicOf("Cmaj", &minor), 0);
        QVERIFY(!minor);
        QCOMPARE(OrpheusConvert::tonicOf("auto", &minor), -1);
        QCOMPARE(OrpheusConvert::tonicOf("H", &minor), -1);
        QCOMPARE(OrpheusConvert::registerBase(34), 36);
        QCOMPARE(OrpheusConvert::registerBase(30), 52);
        QCOMPARE(OrpheusConvert::registerBase(73), 72);
        QCOMPARE(OrpheusConvert::registerBase(0), 60);
    }

    void writeMidi_strayDurationKeepsTheInstrument() {
        // a preview cut inside a note starts with that note's duration token:
        // save_midi makes a default note (program 0) on channel 0 - the flute
        // that follows must still read as the flute (it went to channel 0 as
        // well, behind a program change the reader did not take)
        using namespace OrpheusTokenizer;
        const QVector<int> preview{16868, 60, noteToken(73, 60), 16868, 12, noteToken(73, 62), 16868,
                                   12, noteToken(73, 64), 16868};
        const OrpheusConvert::Song s = OrpheusConvert::read(writeMidi(preview));
        QVERIFY(s.ok);
        QCOMPARE(s.notes.size(), 4);
        QCOMPARE(s.notes[0].program, 0);  // the stray default note
        for (int i = 1; i < 4; ++i) QCOMPARE(s.notes[i].program, 73);
        QVERIFY(s.notes[1].channel != s.notes[0].channel);
    }

    void writeMidi_moreInstrumentsThanChannels() {
        // 16 pitched instruments: the last two share channel 15, with a program
        // change in between - each note still reads as its own instrument
        using namespace OrpheusTokenizer;
        QVector<int> tokens{kStart};
        for (int p = 0; p < 16; ++p) tokens << 10 << noteToken(p, 40 + p) << 16868;
        const OrpheusConvert::Song s = OrpheusConvert::read(writeMidi(tokens));
        QVERIFY(s.ok);
        QCOMPARE(s.notes.size(), 16);
        for (const OrpheusConvert::Note &n : s.notes) QCOMPARE(n.program, n.pitch - 40);
    }

    void writeMidi_keepsNotesOfFourSecondsAndMore() {
        // a string pad held for the longest duration token (255 steps, 4080 ms):
        // the Space's writer drops it, the native writer keeps it at 4 s
        using namespace OrpheusTokenizer;
        const int longest = kDurVelFirst + 8 * 255 + 4;
        const QVector<int> tokens{kStart, 0, noteToken(48, 60), longest, 20, noteToken(48, 64), 16868};
        QCOMPARE(notesOf(tokens).size(), 1);  // save_midi's own reading, as in the Space
        const QVector<OrpheusTokenizer::Note> kept = notesOf(tokens, true);
        QCOMPARE(kept.size(), 2);
        QCOMPARE(kept.first().dur, qint64(4000));
        const OrpheusConvert::Song s = OrpheusConvert::read(writeMidi(tokens));
        QVERIFY(s.ok);
        QCOMPARE(s.notes.size(), 2);
        QCOMPARE(s.notes.first().pitch, 60);
        QVERIFY(std::fabs(s.notes.first().durMs - 4000.0) < 1.0);
    }

    void composeSeed_spellsTheKeyAsTyped() {
        auto sharps = [](const QString &key) {
            const OrpheusConvert::Song s = OrpheusConvert::read(OrpheusConvert::composeSeed({0}, false, 120, 4, 4, key).smf);
            for (const RawEvent &e : s.conductor)
                if (e.bytes.size() >= 4 && uchar(e.bytes[1]) == 0x59) return int(qint8(e.bytes[3]));
            return 99;
        };
        QCOMPARE(sharps(QStringLiteral("Ebm")), -6);  // not D# minor's 6 sharps
        QCOMPARE(sharps(QStringLiteral("E") + QChar(0x266D) + QStringLiteral("m")), -6);
        QCOMPARE(sharps(QStringLiteral("Gb")), -6);   // not F#
        QCOMPARE(sharps(QStringLiteral("F#")), 6);
        QCOMPARE(sharps(QStringLiteral("C#")), 7);    // not Db's 5 flats
        QCOMPARE(sharps(QStringLiteral("Db")), -5);
        QCOMPARE(sharps(QStringLiteral("Abm")), -7);  // not G# minor's 5 sharps
        QCOMPARE(sharps(QStringLiteral("G#m")), 5);
        QCOMPARE(sharps(QStringLiteral("Cb")), -7);
        QCOMPARE(sharps(QStringLiteral("G#")), -4);   // no key signature has 8 sharps: A flat
        QCOMPARE(sharps(QStringLiteral("Dm")), -1);
        QCOMPARE(sharps(QStringLiteral("auto")), 0);
        bool minor = false;
        int accidental = 0;
        QCOMPARE(OrpheusConvert::tonicOf(QStringLiteral("Bbm"), &minor, &accidental), 10);
        QVERIFY(minor);
        QCOMPARE(accidental, -1);
        QCOMPARE(OrpheusConvert::tonicOf(QStringLiteral("F#"), &minor, &accidental), 6);
        QCOMPARE(accidental, 1);
        QCOMPARE(OrpheusConvert::tonicOf(QStringLiteral("G"), &minor, &accidental), 7);
        QCOMPARE(accidental, 0);
    }

    // Two hits of one pitch a few milliseconds apart (a roll, a flam) snap to
    // one tick: one note stays. A note that reaches past the next hit of its
    // pitch ends there.
    void continuation_noStackedNotes() {
        const OrpheusConvert::Song orig = OrpheusConvert::read(prompt());
        const OrpheusConvert::Song sent = OrpheusConvert::read(OrpheusConvert::withJoinNotes(prompt()));
        // the preview starts at 3200 ms; the join chord sits at output 3200 (song 6400 = tick 7680)
        const QByteArray out = orpheusOutput(sent, 3200.0,
                                             {newNote(3207, 21, 74, 100), newNote(3230, 21, 74, 100),
                                              newNote(3400, 21, 76, 600), newNote(3600, 21, 76, 100)});
        const OrpheusConvert::Converted c = OrpheusConvert::continuation(sent, orig, out);
        QVERIFY2(c.ok, qPrintable(c.error.english()));
        QCOMPARE(c.newNotes, 3);
        QList<Note> fresh;
        for (const Note &n : notesOfChannel(OrpheusConvert::read(c.smf), 0))
            if (n.tick >= 7680) fresh << n;
        QCOMPARE(fresh.size(), 3);
        QCOMPARE(fresh.at(0).tick, qint64(7680));
        QCOMPARE(fresh.at(0).pitch, 74);
        // The two 76s overlap on one channel of the output, and a MIDI file does not say
        // which note-off ends which note: read first in, first out, the 76 at 6600 ms
        // (tick 7920) ends at output 3700 (6900 ms) and the one at 6800 ms (tick 8160) at
        // output 4000 (7200 ms = tick 8640). The first still reaches past the second's start
        // and ends there.
        QCOMPARE(fresh.at(1).pitch, 76);
        QCOMPARE(fresh.at(1).tick, qint64(7920));
        QCOMPARE(fresh.at(1).endTick, qint64(8160));
        QCOMPARE(fresh.at(2).tick, qint64(8160));
        QCOMPARE(fresh.at(2).endTick, qint64(8640));
    }

    // A gap of more than 4.08 s between two chords reaches the model shorter
    // (the time tokens stop at 255 steps): a final chord held for two bars at
    // 100 BPM (4.8 s) puts the join notes 0.72 s early in the output. They are
    // still found as the join, and the new notes land where they belong.
    void continuation_longGapBeforeTheJoin() {
        QList<QList<RawEvent>> tracks;
        tracks.append({{0, 0, tempo(600000)}, {0, 0, meter44()}});
        QList<RawEvent> acc{{0, 0, program(0, 21)}};
        const int line[] = {62, 65, 69, 67, 65, 64, 62, 60};
        for (int i = 0; i < 16; ++i) note(acc, 0, line[i % 8], i * 240, 220);
        for (int pitch : {62, 65, 69}) note(acc, 0, pitch, 3840, 3840);  // bar 3, held for two bars
        tracks.append(acc);
        tracks.append({{0, 0, program(2, 34)}});  // the bass is announced
        const QByteArray original = MidiSnippet::writeSmf(480, tracks);
        int added = 0;
        const QByteArray sentBytes = OrpheusConvert::withJoinNotes(original, &added);
        QCOMPARE(added, 2);
        const OrpheusConvert::Song sent = OrpheusConvert::read(sentBytes);
        const OrpheusConvert::Song orig = OrpheusConvert::read(original);
        // the join sits on the bar line after the chord: tick 7680 = 9600 ms, 4800 ms after the
        // chord - the model hears 4080 ms, everything from the join on 720 ms earlier
        OrpheusConvert::Song heard = sent;
        for (Note &n : heard.notes)
            if (n.ms >= 9600.0 - 0.5) n.ms -= 720.0;
        // output time 0 = 2400 ms; the join is at output 6480; new notes 300 and 600 ms after it
        const QByteArray out =
            orpheusOutput(heard, 2400.0, {newNote(6780, 21, 74, 150), newNote(7080, 34, 38, 300)});
        const OrpheusConvert::Converted c = OrpheusConvert::continuation(sent, orig, out);
        QVERIFY2(c.ok, qPrintable(c.error.english()));
        QCOMPARE(c.newNotes, 2);  // the join notes are not among them
        const OrpheusConvert::Song r = OrpheusConvert::read(c.smf);
        const QList<Note> accordion = notesOfChannel(r, 0);
        QCOMPARE(accordion.size(), 20);              // 16 + the chord + the new note
        QCOMPARE(accordion.last().pitch, 74);
        QCOMPARE(accordion.last().tick, qint64(7920));  // 9600 + 300 ms
        const QList<Note> bass = notesOfChannel(r, 2);
        QCOMPARE(bass.size(), 1);
        QCOMPARE(bass.first().tick, qint64(8160));      // 9600 + 600 ms
    }

    // A prompt whose tempo changes before its end: the new notes come after
    // the end, so they are placed on the LAST tempo - 500 ms behind the join
    // at 60 BPM is half a quarter, not the whole quarter it would be at the
    // first tempo (120 BPM).
    void continuation_placedOnTheTempoAtThePromptsEnd() {
        QList<QList<RawEvent>> tracks;
        tracks.append({{0, 0, tempo(500000)}, {0, 0, meter44()}, {3840, 0, tempo(1000000)}});  // 60 BPM from bar 3
        QList<RawEvent> acc{{0, 0, program(0, 21)}};
        const int line[] = {62, 65, 69, 67, 65, 64, 62, 60};
        for (int i = 0; i < 32; ++i) note(acc, 0, line[i % 8], i * 240, 220);  // eighths, bars 1-4
        tracks.append(acc);
        tracks.append({{0, 0, program(2, 34)}});  // the bass is announced: the band joins on the bar line
        const QByteArray original = MidiSnippet::writeSmf(480, tracks);
        int added = 0;
        const OrpheusConvert::Song sent = OrpheusConvert::read(OrpheusConvert::withJoinNotes(original, &added));
        QCOMPARE(added, 2);
        const OrpheusConvert::Song orig = OrpheusConvert::read(original);
        // bars 1-2 take 4000 ms, bars 3-4 8000 ms: the join (tick 7680) sits at 12000 ms.
        // Output time 0 = 8000 ms (bar 3), so the join comes at output 4000.
        QCOMPARE(OrpheusConvert::msAt(sent, 7680.0), 12000.0);
        const QByteArray out =
            orpheusOutput(sent, 8000.0, {newNote(4500, 21, 74, 200), newNote(5000, 21, 76, 200)});
        const OrpheusConvert::Converted c = OrpheusConvert::continuation(sent, orig, out);
        QVERIFY2(c.ok, qPrintable(c.error.english()));
        QCOMPARE(c.newNotes, 2);
        const OrpheusConvert::Song r = OrpheusConvert::read(c.smf);
        QCOMPARE(r.tempos.size(), 2);  // the prompt's tempo map, both tempos
        QCOMPARE(r.tempos.at(1).first, qint64(3840));
        QCOMPARE(r.tempos.at(1).second, 1000000);
        QList<Note> fresh;
        for (const Note &n : notesOfChannel(r, 0))
            if (n.tick >= 7680) fresh << n;
        QCOMPARE(fresh.size(), 2);
        QCOMPARE(fresh.at(0).pitch, 74);
        QCOMPARE(fresh.at(0).tick, qint64(7920));  // 12000 + 500 ms at 60 BPM
        QCOMPARE(fresh.at(1).pitch, 76);
        QCOMPARE(fresh.at(1).tick, qint64(8160));  // 12000 + 1000 ms
    }

    void repitch_neverAPitchTheChordStillHas() {
        // one piano chord G4 - E4 - C4 (a chord's order is not by pitch alone): E4 is
        // drawn anew, so neither G4 before it nor the known C4 after it may come out
        using namespace OrpheusTokenizer;
        const QVector<int> seq{kStart, 10, noteToken(0, 67), 16868, noteToken(0, 64), 16868,
                               noteToken(0, 60), 16868, 20, noteToken(0, 62), 16868};
        const int first = noteToken(0, 55), last = noteToken(0, 72);
        auto has = [](const std::vector<int> &allowed, int token) {
            return std::find(allowed.begin(), allowed.end(), token) != allowed.end();
        };
        std::vector<char> pending(size_t(seq.size()), 0);
        const std::vector<int> allowed = OrpheusGenerator::allowedTokens(seq, 4, first, last, pending);
        QVERIFY(!has(allowed, noteToken(0, 67)));  // before it in the chord
        QVERIFY(!has(allowed, noteToken(0, 60)));  // known, after it in the chord
        QVERIFY(has(allowed, noteToken(0, 64)));   // its own pitch again
        QVERIFY(has(allowed, noteToken(0, 62)));   // the next chord's: free here
        QCOMPARE(int(allowed.size()), last - first + 1 - 2);
        // a tone after it that is drawn later is not known yet: it avoids this one in its turn
        pending[6] = 1;
        QVERIFY(has(OrpheusGenerator::allowedTokens(seq, 4, first, last, pending), noteToken(0, 60)));
    }

    void backend_checksTheOutputs() {
        auto comp = [](int id, const char *type, const QJsonObject &props = {}) {
            return QJsonObject{{"id", id}, {"type", type}, {"props", props}};
        };
        const QJsonArray components{
            comp(1, "dropdown", QJsonObject{{"value", "Medium Base Model"},
                                            {"choices", QJsonArray{QJsonArray{"Medium Base Model", "Medium Base Model"}}}}),
            comp(2, "state"), comp(10, "file"), comp(11, "dropdown"), comp(12, "slider"), comp(13, "slider"),
            comp(14, "slider"), comp(15, "slider"), comp(16, "checkbox"), comp(17, "checkbox"), comp(18, "state"),
            comp(19, "state"), comp(20, "state"), comp(21, "checkbox"), comp(30, "audio"), comp(31, "plot"),
            comp(32, "file"), comp(33, "audio"), comp(34, "plot"), comp(35, "file")};
        auto config = [&components](const QJsonArray &outputs) {
            const QJsonArray deps{
                QJsonObject{{"id", 0}, {"api_name", "js_fn"}, {"inputs", QJsonArray()}},
                QJsonObject{{"id", 3}, {"api_name", "update_state_from_dropdown"}, {"inputs", QJsonArray{1, 2}}},
                QJsonObject{{"id", 4},
                            {"api_name", "generate_music_and_state"},
                            {"inputs", QJsonArray{10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 2, 21}},
                            {"outputs", outputs}}};
            return QJsonObject{{"api_prefix", "/gradio_api"}, {"components", components}, {"dependencies", deps}};
        };
        // three States, then per variant audio, plot and the MIDI file
        const OrpheusBackend::Schema s = OrpheusBackend::parseSchema(config(QJsonArray{2, 18, 19, 30, 31, 32, 33, 34, 35}));
        QVERIFY2(s.valid, qPrintable(s.error.english()));
        QCOMPARE(s.fileOutputs, QList<int>({5, 8}));
        const QJsonArray answer{QJsonValue(), QJsonValue(), QJsonValue(),
                                QJsonObject{{"path", "a.wav"}}, QJsonObject{{"path", "a.png"}}, QJsonObject{{"path", "a.mid"}},
                                QJsonObject{{"path", "b.wav"}}, QJsonObject{{"path", "b.png"}}, QJsonObject{{"path", "b.mid"}}};
        const QList<QUrl> files =
            OrpheusBackend::resultFiles(answer, s, QUrl(QStringLiteral("https://x.hf.space")), QStringLiteral("/gradio_api"));
        QCOMPARE(files.size(), 2);
        QVERIFY(files.at(0).toString().endsWith(QStringLiteral("a.mid")));
        QVERIFY(files.at(1).toString().endsWith(QStringLiteral("b.mid")));
        // a Space that returns no MIDI file any more is refused with a reason
        const OrpheusBackend::Schema changed = OrpheusBackend::parseSchema(config(QJsonArray{2, 18, 19, 30, 31}));
        QVERIFY(!changed.valid);
        QVERIFY(changed.error.english().contains(QStringLiteral("no MIDI files")));

        // Phase 54: the reason is the AI's tool error (English) and the tab's
        // status line (translated); the schema is refused either way
        ScopedScrambling scrambling;
        QVERIFY(scrambling.installed());
        const OrpheusBackend::Schema again = OrpheusBackend::parseSchema(config(QJsonArray{2, 18, 19, 30, 31}));
        QVERIFY(!again.valid);
        QCOMPARE(again.error.english(), changed.error.english());
        QVERIFY2(!again.error.display().contains(QStringLiteral("no MIDI files")), qPrintable(again.error.display()));
    }

    void repitch_planAndFile() {
        // re-pitch notes 4..7 of the accordion line (and one the file does not have)
        const QByteArray smf = prompt();
        const int line[] = {62, 65, 69, 67, 65, 64, 62, 60};
        QList<MidiComposerBackend::NoteRef> chosen;
        for (int i = 4; i < 8; ++i) chosen.append({i * 240, 0, line[i % 8]});
        chosen.append({99999, 0, 60});
        const OrpheusTokenizer::Tokenized t = OrpheusTokenizer::tokenize(smf);
        const OrpheusBackend::RepitchPlan plan = OrpheusBackend::repitchPlan(t, chosen);
        QCOMPARE(plan.masked.size(), 4);
        QCOMPARE(plan.tokens, t.tokens);  // short: nothing cut
        for (int k = 0; k < plan.masked.size(); ++k) {
            const OrpheusGenerator::Masked &m = plan.masked[k];
            const int tok = plan.tokens[m.index];
            QVERIFY(OrpheusTokenizer::isNote(tok));
            QCOMPARE(OrpheusTokenizer::pitchOf(tok), chosen[plan.target[k]].pitch);
            QCOMPARE(OrpheusTokenizer::patchOf(tok), 21);  // the accordion's program
            QVERIFY(m.first <= tok && tok <= m.last);
            QCOMPARE(OrpheusTokenizer::patchOf(m.first), 21);
            QCOMPARE(OrpheusTokenizer::patchOf(m.last), 21);
        }
        QCOMPARE(plan.target, QVector<int>({0, 1, 2, 3}));
        // a short window: the start token, then the last tokens before the first one
        const OrpheusBackend::RepitchPlan cut = OrpheusBackend::repitchPlan(t, chosen, 6);
        QCOMPARE(cut.masked.size(), 4);
        QCOMPARE(cut.tokens.first(), OrpheusTokenizer::kStart);
        QCOMPARE(cut.masked.first().index, 6);
        for (int k = 0; k < 4; ++k)
            QCOMPARE(cut.tokens[cut.masked[k].index], plan.tokens[plan.masked[k].index]);

        // the file with new pitches: 4 and 7 change, 5 not reached, 6 the same
        const QList<int> pitches{70, -1, line[6], 50, 55};
        const QByteArray out = OrpheusBackend::repitched(smf, chosen, pitches);
        const OrpheusConvert::Song before = OrpheusConvert::read(smf), after = OrpheusConvert::read(out);
        QVERIFY(after.ok);
        QCOMPARE(after.notes.size(), before.notes.size());
        for (int i = 0; i < before.notes.size(); ++i) {
            const Note &b = before.notes[i], &a = after.notes[i];
            QCOMPARE(a.tick, b.tick);
            QCOMPARE(a.endTick, b.endTick);  // each note-off follows its note
            const int want = b.tick == 4 * 240 ? 70 : b.tick == 7 * 240 ? 50 : b.pitch;
            QCOMPARE(a.pitch, want);
        }
        // nothing to change: the file as it was
        QCOMPARE(OrpheusBackend::repitched(smf, chosen, {-1, -1, -1, -1, -1}), smf);
    }

    // Broken chunk lengths: a header length near 4 GB does not move the read
    // position before the buffer, a track length near 4 GB does not keep it
    // in place (both read as unsigned, in 64 bits).
    void repitch_brokenChunkLengths() {
        const QByteArray smf = prompt();
        const int line[] = {62, 65, 69, 67, 65, 64, 62, 60};
        QList<MidiComposerBackend::NoteRef> chosen;
        for (int i = 4; i < 8; ++i) chosen.append({i * 240, 0, line[i % 8]});
        const QList<int> pitches{70, 71, 72, 73};

        QByteArray header = smf;
        header.replace(4, 4, QByteArray("\xFF\xFF\xFF\xF0", 4));
        QCOMPARE(OrpheusBackend::repitched(header, chosen, pitches), header);

        QByteArray track = smf;
        QCOMPARE(track.mid(14, 4), QByteArray("MTrk"));
        track.replace(18, 4, QByteArray("\xFF\xFF\xFF\xF8", 4));
        const QByteArray out = OrpheusBackend::repitched(track, chosen, pitches); // returns at all
        QCOMPARE(out.size(), track.size());
    }

    // A /config whose sliders carry no usable maximum (beyond int, or below
    // what is sent anyway) keeps the Space's known limits.
    void backend_unusableSliderMaximum() {
        auto comp = [](int id, const char *type, const QJsonObject &props = {}) {
            return QJsonObject{{"id", id}, {"type", type}, {"props", props}};
        };
        auto config = [&comp](const QJsonValue &promptMax, const QJsonValue &generateMax) {
            const QJsonArray components{
                comp(1, "dropdown", QJsonObject{{"value", "Medium Base Model"},
                                                {"choices", QJsonArray{QJsonArray{"Medium Base Model", "Medium Base Model"}}}}),
                comp(2, "state"), comp(10, "file"), comp(11, "dropdown"),
                comp(12, "slider", QJsonObject{{"maximum", promptMax}}),
                comp(13, "slider", QJsonObject{{"maximum", generateMax}}),
                comp(14, "slider"), comp(15, "slider"), comp(16, "checkbox"), comp(17, "checkbox"),
                comp(18, "state"), comp(19, "state"), comp(20, "state"), comp(21, "checkbox")};
            const QJsonArray deps{
                QJsonObject{{"id", 3}, {"api_name", "update_state_from_dropdown"}, {"inputs", QJsonArray{1, 2}}},
                QJsonObject{{"id", 4}, {"api_name", "generate_music_and_state"},
                            {"inputs", QJsonArray{10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 2, 21}}}};
            return QJsonObject{{"api_prefix", "/gradio_api"}, {"components", components}, {"dependencies", deps}};
        };
        const OrpheusBackend::Schema huge = OrpheusBackend::parseSchema(config(1e30, 1e30));
        QVERIFY2(huge.valid, qPrintable(huge.error.english()));
        QCOMPARE(huge.maxPromptTokens, 6656);
        QCOMPARE(huge.maxGenerateTokens, 1024);
        const OrpheusBackend::Schema tiny = OrpheusBackend::parseSchema(config(0, 4));
        QCOMPARE(tiny.maxPromptTokens, 6656);
        QCOMPARE(tiny.maxGenerateTokens, 1024);
        QCOMPARE(OrpheusBackend::buildGenerateData("/tmp/p.mid", 5, 1.0, 1.0, tiny).at(3).toInt(), 16);
        const OrpheusBackend::Schema own = OrpheusBackend::parseSchema(config(4096, 2048));
        QCOMPARE(own.maxPromptTokens, 4096);
        QCOMPARE(own.maxGenerateTokens, 2048);
    }

    void backend_modelsSchemaData() {
        QVERIFY(OrpheusBackend::isOrpheusModel("Orpheus Large Fine-Tuned Model"));
        QVERIFY(OrpheusBackend::isOrpheusModel(" orpheus medium base model"));
        QVERIFY(!OrpheusBackend::isOrpheusModel("generic pretrain model (tv2o-medium) by skytnt"));
        QCOMPARE(OrpheusBackend::spaceModel("Orpheus Large Base Model"), QStringLiteral("Large Base Model"));
        QCOMPARE(OrpheusBackend::spaceModel("Orpheus: Medium Base Model"), QStringLiteral("Medium Base Model"));
        QCOMPARE(OrpheusBackend::knownModels().size(), 3);

        // a config shaped like the Space's (Gradio 6)
        auto comp = [](int id, const char *type, const QJsonObject &props = {}) {
            return QJsonObject{{"id", id}, {"type", type}, {"props", props}};
        };
        QJsonArray components{
            comp(1, "dropdown", QJsonObject{{"value", "Medium Base Model"},
                                            {"choices", QJsonArray{QJsonArray{"Medium Base Model", "Medium Base Model"},
                                                                   QJsonArray{"Large Base Model", "Large Base Model"},
                                                                   QJsonArray{"Large Fine-Tuned Model", "Large Fine-Tuned Model"}}}}),
            comp(2, "state"), comp(10, "file"), comp(11, "dropdown"),
            comp(12, "slider", QJsonObject{{"maximum", 6656}}), comp(13, "slider", QJsonObject{{"maximum", 1024}}),
            comp(14, "slider"), comp(15, "slider"), comp(16, "checkbox"), comp(17, "checkbox"),
            comp(18, "state"), comp(19, "state"), comp(20, "state"), comp(21, "checkbox")};
        QJsonArray deps{
            QJsonObject{{"id", 0}, {"api_name", "js_fn"}, {"inputs", QJsonArray()}},
            QJsonObject{{"id", 3}, {"api_name", "update_state_from_dropdown"}, {"inputs", QJsonArray{1, 2}}},
            QJsonObject{{"id", 4}, {"api_name", "generate_music_and_state"},
                        {"inputs", QJsonArray{10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 2, 21}}}};
        const QJsonObject config{{"api_prefix", "/gradio_api"}, {"components", components}, {"dependencies", deps}};
        const OrpheusBackend::Schema s = OrpheusBackend::parseSchema(config);
        QVERIFY2(s.valid, qPrintable(s.error.english()));
        QCOMPARE(s.fnSetModel, 3);
        QCOMPARE(s.fnGenerate, 4);
        QCOMPARE(s.models, QStringList({"Medium Base Model", "Large Base Model", "Large Fine-Tuned Model"}));
        QCOMPARE(s.defaultModel, QStringLiteral("Medium Base Model"));
        QCOMPARE(s.maxGenerateTokens, 1024);
        QCOMPARE(s.maxPromptTokens, 6656);

        const QJsonArray data = OrpheusBackend::buildGenerateData("/tmp/p.mid", 5000, 1.15, 0.96, s);
        QCOMPARE(data.size(), 13);
        QCOMPARE(data.at(0).toObject().value("path").toString(), QStringLiteral("/tmp/p.mid"));
        QCOMPARE(data.at(2).toInt(), 6656);
        QCOMPARE(data.at(3).toInt(), 1024);    // clamped to the Space's maximum
        QCOMPARE(data.at(4).toDouble(), 1.0);  // Orpheus' temperature tops out at 1.0
        QVERIFY(data.at(8).isNull() && data.at(11).isNull());
        QCOMPARE(OrpheusBackend::tokensFor(100, s), 220);
        QCOMPARE(OrpheusBackend::tokensFor(2000, s), 1024);

        // a changed Space is refused with a reason
        QJsonObject broken = config;
        QJsonArray d2 = deps;
        QJsonObject gen = d2.at(2).toObject();
        gen["inputs"] = QJsonArray{10, 11, 12};
        d2[2] = gen;
        broken["dependencies"] = d2;
        const OrpheusBackend::Schema b = OrpheusBackend::parseSchema(broken);
        QVERIFY(!b.valid);
        QVERIFY(b.error.english().contains("13"));
    }

    // What one run reads and writes. A run on this PC is limited by the
    // model's sequence, not by the Space's slider: with the Space's default of
    // 1024 tokens a 16-bar section (1020 events) got less than half its notes
    // and ended in silence.
    void budget_spaceAndThisPc() {
        const OrpheusBackend::Schema space{}; // the Space's limits as they are without its /config
        QCOMPARE(OrpheusBackend::tokensFor(1020, space), 1024);
        const int onProcessor = OrpheusBackend::nativeMaxTokens(OrpheusGenerator::kWindow);
        QCOMPARE(onProcessor, 8192 - 2048 - 1);
        QCOMPARE(OrpheusBackend::tokensFor(1020, onProcessor), 2244); // all of them
        QCOMPARE(OrpheusBackend::tokensFor(100, onProcessor), 220);
        QCOMPARE(OrpheusBackend::tokensFor(1, onProcessor), 64);
        // behind a full prompt window on the graphics card there is less room
        QCOMPARE(OrpheusBackend::nativeMaxTokens(OrpheusGenerator::kGpuWindow), 8192 - 6656 - 1);
        QCOMPARE(OrpheusBackend::nativeWindow(false), int(OrpheusGenerator::kWindow));
        QCOMPARE(OrpheusBackend::nativeWindow(true), int(OrpheusGenerator::kGpuWindow));
        QCOMPARE(OrpheusBackend::eventsFor(1024), 465);

        // the Space: its prompt window, its slider
        const OrpheusBackend::Budget onSpace = OrpheusBackend::budgetFor(false, false, space);
        QCOMPARE(onSpace.promptEvents, 2000);
        QCOMPARE(onSpace.generateEvents, 465);
        // the processor's window holds a third of that at three tokens a note:
        // the prompt is cut by whole bars before the model cuts it anywhere
        const OrpheusBackend::Budget cpu = OrpheusBackend::budgetFor(true, false, space);
        QCOMPARE(cpu.promptEvents, 650);
        QVERIFY(cpu.promptEvents * 3 < OrpheusGenerator::kWindow);
        QCOMPARE(cpu.generateEvents, 2792); // 6143 tokens
        // the graphics card reads all of it; what it writes depends on the prompt
        const OrpheusBackend::Budget gpu = OrpheusBackend::budgetFor(true, true, space);
        QCOMPARE(gpu.promptEvents, 2000);
        QCOMPARE(gpu.generateEvents, 697);  // behind a full window: 1535 tokens
        QCOMPARE(OrpheusBackend::budgetFor(true, true, space, 800).generateEvents, 2603); // behind 2464 tokens

        // more asked for than one run writes: said, with the number that fits
        QVERIFY(OrpheusBackend::shortRunNote(100, 1024).isEmpty());
        QVERIFY(OrpheusBackend::shortRunNote(465, 1024).isEmpty());
        const QString note = OrpheusBackend::shortRunNote(1000, 1024).english();
        QVERIFY2(note.contains("465") && note.contains("1000"), qPrintable(note));
    }

    void stop_timeTokensPassTheStop() {
        using namespace OrpheusTokenizer;
        // chords 10, 5 and 20 steps apart: a stop of 30 steps is passed by the third time token
        const int dv = kDurVelFirst + 8 * 10 + 3;
        const QVector<int> tokens{10, noteToken(0, 60), dv, 5, noteToken(0, 64), dv, 20, noteToken(0, 67), dv, 7};
        qint64 elapsed = 0;
        int passedAt = -1;
        for (int i = 0; i < tokens.size(); ++i) {
            if (OrpheusGenerator::passesStop(tokens[i], &elapsed, 30)) {
                QCOMPARE(passedAt, -1); // once only
                passedAt = i;
            }
        }
        QCOMPARE(passedAt, 6);
        QCOMPARE(elapsed, qint64(42));
        // exactly on the stop counts as passed; notes and their lengths add no time
        elapsed = 0;
        QVERIFY(!OrpheusGenerator::passesStop(noteToken(kDrums, 36), &elapsed, 15));
        QVERIFY(!OrpheusGenerator::passesStop(dv, &elapsed, 15));
        QVERIFY(!OrpheusGenerator::passesStop(10, &elapsed, 15));
        QVERIFY(OrpheusGenerator::passesStop(5, &elapsed, 15));
        // no stop: the time is followed, nothing is ever passed
        elapsed = 0;
        for (int tok : tokens) QVERIFY(!OrpheusGenerator::passesStop(tok, &elapsed, 0));
        QCOMPARE(elapsed, qint64(42));
    }

    void stop_quartersBecomeStepsOnThePromptsTempo() {
        // 120 BPM (a quarter = 500 ms): notes at bar 1 and bar 2; the window ends at bar 3
        QList<QList<RawEvent>> tracks;
        tracks.append({{0, 0, tempo(500000)}, {0, 0, meter44()}});
        QList<RawEvent> t{{0, 0, program(0, 0)}};
        note(t, 0, 60, 0, 240);
        note(t, 0, 64, 1920, 240);
        tracks.append(t);
        const QByteArray smf = MidiSnippet::writeSmf(480, tracks);
        const OrpheusConvert::Song song = OrpheusConvert::read(smf);
        QVERIFY2(song.ok, qPrintable(song.error.english()));
        const OrpheusTokenizer::Tokenized tokens = OrpheusTokenizer::tokenize(smf);
        QVERIFY(tokens.ok);
        const int all = int(tokens.tokens.size());
        // 4 quarters behind the window's end (tick 3840): 4000 ms after the last note = 250 steps
        QCOMPARE(OrpheusBackend::stopSteps(song, tokens, all, 3840.0, 4.0), 250);
        // the model reads only up to the first note: the time counts from there
        int firstNoteEnd = 0;
        while (firstNoteEnd < all && !OrpheusTokenizer::isDurVel(tokens.tokens[firstNoteEnd])) ++firstNoteEnd;
        QCOMPARE(OrpheusBackend::stopSteps(song, tokens, firstNoteEnd + 1, 3840.0, 4.0), 375);
        // up, never down
        QCOMPARE(OrpheusBackend::stopSteps(song, tokens, all, 3840.0, 4.01), 251);
        // no stop
        QCOMPARE(OrpheusBackend::stopSteps(song, tokens, all, 3840.0, 0.0), 0);
        QCOMPARE(OrpheusBackend::stopSteps(song, tokens, all, -1.0, 4.0), 0);
        QCOMPARE(OrpheusBackend::stopSteps(song, tokens, 1, 3840.0, 4.0), 0); // the start token only: no note

        // a slower tempo from the window's end on: the quarters behind it are longer
        QList<QList<RawEvent>> slower = tracks;
        slower[0].append({3840, 0, tempo(1000000)});
        const QByteArray smf2 = MidiSnippet::writeSmf(480, slower);
        const OrpheusConvert::Song song2 = OrpheusConvert::read(smf2);
        const OrpheusTokenizer::Tokenized tokens2 = OrpheusTokenizer::tokenize(smf2);
        // 2000 ms to the window's end, then 4 quarters of 1000 ms
        QCOMPARE(OrpheusBackend::stopSteps(song2, tokens2, int(tokens2.tokens.size()), 3840.0, 4.0), 375);
    }
};

QTEST_GUILESS_MAIN(TestOrpheus)
#include "test_orpheus.moc"
