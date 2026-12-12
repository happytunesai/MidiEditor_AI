/*
 * test_ffxiv_fixer_resync
 *
 * Hard-gate tests for the v2.0 Tier-3 opt-in "re-sync non-guitar channel
 * instruments from track names" (FFXIVChannelFixer::fixChannels, param
 * resyncNonGuitar). These encode the pre-build verification findings:
 *
 *   1. OFF by default: plain Tier 3 leaves non-guitar channel PCs
 *      byte-identical (the daily "Tier 2 once, Tier 3 repeatedly" contract).
 *   2. Stale program is rewritten (Trumpet->Trombone => channel PC 56->57).
 *   3. IDEMPOTENT: a second consecutive resync run changes nothing and
 *      reports zero resynced channels.
 *   4. "No PC at all" is detected as needs-fix even for Piano (program 0) -
 *      the progAtTick(0)==0 ambiguity from the verification.
 *   5. Stacked tick-0 PCs (old Tier-2 fan-out) collapse to exactly ONE.
 *   6. Mid-song program changes survive (tick-0-only removal).
 *   7. Percussion names are skipped (CH9 untouched); Timpani (tonal) IS
 *      resynced.
 *   8. Shared channel: the track with the earliest first NoteOn on that
 *      channel owns the program.
 *   9. Non-FFXIV track names leave their channel untouched.
 *
 * v2.4.0 (review F066) - eligibility gate, FFXIVChannelFixer::checkEligibility
 * as embedded in analyzeFile() and run first by fixChannels():
 *  10. A 12-track General MIDI file with ONE track renamed "Flute" is refused
 *      and the reason lists the other note-carrying tracks.
 *  11. All note tracks FFXIV-named (10 tracks incl. drum-split percussion
 *      names) -> eligible, Rebuild runs.
 *  12. 17 note-carrying tracks, all named -> Rebuild refused, Preserve allowed.
 *  13. A GM drum track parked on channel 9 is tolerated (Tier 2 keeps it
 *      there by design); the same track on another channel is refused with
 *      the single-track wording.
 *  14. analyzeFile()'s pre-existing fields are pinned for an eligible file.
 *
 * v2.4.0 (review F065) - Preserve and a guitar track whose channel carries no
 * guitar program at tick 0:
 *  15. A Viola track renamed to ElectricGuitarOverdriven keeps its channel and
 *      the channel takes program 29 from the track name (reported, no rename,
 *      the second run changes nothing).
 *  16. An idle guitar track parked on the Viola's channel leaves that
 *      channel's program alone.
 *
 * 2.5.0 fixer review (CF-01 .. CF-10, the scenarios the review ran on the real
 * fixer):
 *  17. Preserve keeps the octave suffix when it renames a guitar track, and one
 *      undo step restores the old name (CF-01).
 *  18. Guitar switch program changes on reserved guitar channels are written
 *      anew on every Preserve run instead of piling up - also when the track
 *      was re-pointed by the toolbar channel box - and follow a reserved
 *      channel that got another variant (CF-02, CF-04).
 *  19. One rule for several program changes at one tick - the most recently
 *      inserted wins - in the channel view, the player's start program, the
 *      instrument dialog (every tick-0 program changes), the saved file and
 *      the next Preserve run (CF-03).
 *  20. The loader assigns a track the channel of its notes; program changes
 *      no longer decide (CF-04).
 *  21. Rebuild keeps channel 9 for percussion (CF-05).
 *  22. Preserve leaves a channel another instrument plays on to that
 *      instrument and reports the guitar notes there, like any guitar notes
 *      on a non-guitar channel (CF-06, CF-09).
 *  23. The dialog's pre-selected mode is the mode fixChannels() picks (CF-07).
 *  24. Program changes are written and played before the notes of their
 *      channel at the same tick (CF-08).
 *  25. Preserve keeps a percussion track's channel (CF-10).
 *
 * Harness: compiles the REAL FFXIVChannelFixer + MidiFile/MidiChannel/
 * MidiTrack/Protocol/MidiEvent stack and InstrumentChooser (its applyProgram()
 * only - no dialog is shown); only the GUI periphery is ODR-shimmed
 * (Appearance colors, EventWidget), same approach as test_midi_event.
 */

#include <QtTest/QtTest>

#include "support/ScramblingTranslator.h"
#include <QObject>
#include <QColor>
#include <QDir>
#include <QFile>
#include <QJsonObject>
#include <QJsonArray>
#include <QTemporaryFile>

#include "../src/ai/FFXIVChannelFixer.h"
#include "../src/converter/Score/MidiToScore.h"
#include "../src/gui/InstrumentChooser.h"
#include "../src/midi/MidiFile.h"
#include "../src/midi/MidiChannel.h"
#include "../src/midi/MidiTrack.h"
#include "../src/protocol/Protocol.h"
#include "../src/MidiEvent/ControlChangeEvent.h"
#include "../src/MidiEvent/MidiEvent.h"
#include "../src/MidiEvent/NoteOnEvent.h"
#include "../src/MidiEvent/OffEvent.h"
#include "../src/MidiEvent/PitchBendEvent.h"
#include "../src/MidiEvent/ProgChangeEvent.h"
#include "../src/MidiEvent/SysExEvent.h"
#include "../src/MidiEvent/TempoChangeEvent.h"
#include "../src/MidiEvent/TextEvent.h"

// ---- ODR shims: Appearance colors (statics used by midi core / events) ---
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

// ---- ODR shims: EventWidget ----------------------------------------------
#include "../src/gui/EventWidget.h"
void EventWidget::setEvents(QList<MidiEvent *>) {}
void EventWidget::reload() {}
QList<MidiEvent *> EventWidget::events() { return {}; }

// ==========================================================================

class TestFfxivFixerResync : public QObject {
    Q_OBJECT

private:
    // --- helpers ----------------------------------------------------------

    // What the real loader made of a hand-written SMF (see loadShape below).
    // Declared here: moc rejects type declarations inside "private slots".
    struct LoadedShape {
        int notes = 0;
        bool notesPaired = true;
        QList<int> noteTicks;
        QList<QByteArray> sysex;
        QStringList texts;
    };

    // New empty file (2 tracks: "Tempo Track", "New Instrument").
    // Renames track 1 and pins it to a channel.
    static MidiFile *makeFile(const QString &track1Name, int track1Channel) {
        MidiFile *f = new MidiFile();
        f->track(1)->setName(track1Name);
        f->track(1)->assignChannel(track1Channel);
        return f;
    }

    static void addNote(MidiFile *f, int ch, MidiTrack *track, int note,
                        int startTick, int endTick) {
        f->protocol()->startNewAction("setup-note");
        f->channel(ch)->insertNote(note, startTick, endTick, 127, track);
        f->protocol()->endAction();
    }

    static void addPc(MidiFile *f, int ch, int program, MidiTrack *track,
                      int tick) {
        auto *pc = new ProgChangeEvent(ch, program, track);
        pc->setFile(f);
        f->channel(ch)->insertEvent(pc, tick, false);
    }

    static QJsonObject runTier3(MidiFile *f, bool resync) {
        f->protocol()->startNewAction("fix");
        QJsonObject r = FFXIVChannelFixer::fixChannels(f, 3, nullptr, resync);
        f->protocol()->endAction();
        return r;
    }

    static QList<int> tickZeroPrograms(MidiFile *f, int ch) {
        QList<int> out;
        const QList<MidiEvent *> atZero = f->channel(ch)->eventMap()->values(0);
        for (MidiEvent *ev : atZero) {
            if (auto *pc = dynamic_cast<ProgChangeEvent *>(ev))
                out.append(pc->program());
        }
        return out;
    }

    // Full PC snapshot of a channel: list of (tick, program), map order.
    static QList<QPair<int, int>> allPcs(MidiFile *f, int ch) {
        QList<QPair<int, int>> out;
        QMultiMap<int, MidiEvent *> *map = f->channel(ch)->eventMap();
        for (auto it = map->begin(); it != map->end(); ++it) {
            if (auto *pc = dynamic_cast<ProgChangeEvent *>(it.value()))
                out.append({it.key(), pc->program()});
        }
        return out;
    }

    // Whole-file state fingerprint used by the idempotency gate: per channel
    // the event count + every PC (tick, program).
    static QList<QList<QPair<int, int>>> pcFingerprint(MidiFile *f) {
        QList<QList<QPair<int, int>>> out;
        for (int ch = 0; ch < 16; ++ch) {
            QList<QPair<int, int>> chState = allPcs(f, ch);
            chState.prepend({-1, f->channel(ch)->eventMap()->size()});
            out.append(chState);
        }
        return out;
    }

    // ---- 2.5.0 fixer review helpers --------------------------------------

    static int pcCountAt(MidiFile *f, int ch, int tick) {
        int n = 0;
        const QList<MidiEvent *> atTick = f->channel(ch)->eventMap()->values(tick);
        for (MidiEvent *ev : atTick) {
            if (dynamic_cast<ProgChangeEvent *>(ev)) ++n;
        }
        return n;
    }

    // First channel other than 9 whose program at tick 0 is `program` - the
    // reserved guitar channel of a variant after a Rebuild.
    static int channelWithProgram(MidiFile *f, int program) {
        for (int ch = 0; ch < 16; ++ch) {
            if (ch != 9 && f->channel(ch)->progAtTick(0) == program) return ch;
        }
        return -1;
    }

    static int notesOf(MidiFile *f, int track, int ch) {
        int n = 0;
        QMultiMap<int, MidiEvent *> *map = f->channel(ch)->eventMap();
        for (auto it = map->begin(); it != map->end(); ++it) {
            if (it.value()->track() == f->track(track) && dynamic_cast<NoteOnEvent *>(it.value())) ++n;
        }
        return n;
    }

    static void setInstrument(MidiFile *f, int ch, int program, bool removeOthers) {
        f->protocol()->startNewAction("instrument");
        InstrumentChooser::applyProgram(f, ch, program, removeOthers);
        f->protocol()->endAction();
    }

    // The program the player sends ahead of playback started at `tick`.
    static int prerollProgram(MidiFile *f, int ch, int tick) {
        f->preparePlayerData(tick);
        const QList<MidiEvent *> pre = f->playerData()->values(f->msOfTick(tick) - 1);
        for (MidiEvent *ev : pre) {
            auto *pc = dynamic_cast<ProgChangeEvent *>(ev);
            if (pc && pc->channel() == ch) return pc->program();
        }
        return -1;
    }

    static MidiFile *saveReload(MidiFile *f, QString *pathOut = nullptr) {
        QTemporaryFile tmp(QDir::tempPath() + QStringLiteral("/fixer_XXXXXX.mid"));
        tmp.setAutoRemove(false);
        if (!tmp.open()) return nullptr;
        const QString path = tmp.fileName();
        tmp.close();
        if (!f->save(path)) return nullptr;
        bool ok = false;
        MidiFile *g = new MidiFile(path, &ok);
        if (pathOut) *pathOut = path;
        else QFile::remove(path);
        if (!ok) {
            delete g;
            return nullptr;
        }
        return g;
    }

    // Channel messages of one track of a saved SMF at one tick, in file
    // order: "PC(ch1,p27)", "NoteOn(ch1)", "NoteOff(ch1)", "CC(ch1)".
    static QStringList rawChannelMessages(const QString &path, int trackIndex, int atTick) {
        QStringList out;
        QFile file(path);
        if (!file.open(QIODevice::ReadOnly)) return out;
        const QByteArray b = file.readAll();
        auto u8 = [&](int i) { return static_cast<int>(static_cast<unsigned char>(b.at(i))); };
        int p = 14;
        for (int t = 0; p + 8 <= b.size(); ++t) {
            const int len = (u8(p + 4) << 24) | (u8(p + 5) << 16) | (u8(p + 6) << 8) | u8(p + 7);
            int q = p + 8;
            const int end = q + len;
            if (t == trackIndex) {
                int tick = 0;
                int running = 0;
                auto varlen = [&]() {
                    int v = 0;
                    while (true) {
                        const int c = u8(q++);
                        v = (v << 7) | (c & 0x7F);
                        if (!(c & 0x80)) break;
                    }
                    return v;
                };
                while (q < end) {
                    tick += varlen();
                    int st = u8(q);
                    if (st < 0x80) st = running; else ++q;
                    if (st == 0xFF) { ++q; q += varlen(); continue; }
                    if (st == 0xF0 || st == 0xF7) { q += varlen(); continue; }
                    running = st;
                    const int hi = st & 0xF0, ch = st & 0x0F;
                    const int d1 = u8(q++);
                    int d2 = 0;
                    if (hi != 0xC0 && hi != 0xD0) d2 = u8(q++);
                    if (tick != atTick) continue;
                    if (hi == 0xC0) out << QStringLiteral("PC(ch%1,p%2)").arg(ch).arg(d1);
                    else if (hi == 0x90 && d2 > 0) out << QStringLiteral("NoteOn(ch%1)").arg(ch);
                    else if (hi == 0x80 || hi == 0x90) out << QStringLiteral("NoteOff(ch%1)").arg(ch);
                    else if (hi == 0xB0) out << QStringLiteral("CC(ch%1)").arg(ch);
                }
                return out;
            }
            p = end;
        }
        return out;
    }

private slots:

    void resyncOff_leavesNonGuitarPcsUntouched() {
        MidiFile *f = makeFile("Trombone", 2);
        addNote(f, 2, f->track(1), 60, 0, 100);
        addPc(f, 2, 56, f->track(1), 0); // stale Trumpet PC

        QJsonObject r = runTier3(f, false);
        QVERIFY(r["success"].toBool());
        QCOMPARE(tickZeroPrograms(f, 2), QList<int>{56}); // untouched
        QCOMPARE(r["resyncedNonGuitarChannels"].toInt(), 0);
        delete f;
    }

    void resync_rewritesStaleProgram() {
        MidiFile *f = makeFile("Trombone", 2);
        addNote(f, 2, f->track(1), 60, 0, 100);
        addPc(f, 2, 56, f->track(1), 0); // stale Trumpet PC (56)

        QJsonObject r = runTier3(f, true);
        QVERIFY(r["success"].toBool());
        QCOMPARE(tickZeroPrograms(f, 2), QList<int>{57}); // Trombone = 57
        QCOMPARE(r["resyncedNonGuitarChannels"].toInt(), 1);
        delete f;
    }

    void resync_idempotent_secondRunNoOp() {
        MidiFile *f = makeFile("Trombone", 2);
        addNote(f, 2, f->track(1), 60, 0, 100);
        addPc(f, 2, 56, f->track(1), 0);

        runTier3(f, true);
        const auto after1 = pcFingerprint(f);

        QJsonObject r2 = runTier3(f, true);
        const auto after2 = pcFingerprint(f);

        QCOMPARE(after2, after1);                          // zero net change
        QCOMPARE(r2["resyncedNonGuitarChannels"].toInt(), 0);
        QCOMPARE(tickZeroPrograms(f, 2), QList<int>{57});  // still exactly one
        delete f;
    }

    void resync_insertsWhenNoPcAtAll_evenPiano() {
        // Piano = program 0: progAtTick(0) can't tell "no PC" from "Piano".
        // The explicit tick-0 scan must treat the bare channel as needs-fix.
        MidiFile *f = makeFile("Piano", 3);
        addNote(f, 3, f->track(1), 60, 0, 100);
        // no PC at all

        QJsonObject r = runTier3(f, true);
        QVERIFY(r["success"].toBool());
        QCOMPARE(tickZeroPrograms(f, 3), QList<int>{0}); // exactly one Piano PC
        QCOMPARE(r["resyncedNonGuitarChannels"].toInt(), 1);

        // And the second run is a no-op even though program == 0.
        QJsonObject r2 = runTier3(f, true);
        QCOMPARE(r2["resyncedNonGuitarChannels"].toInt(), 0);
        QCOMPARE(tickZeroPrograms(f, 3), QList<int>{0});
        delete f;
    }

    void resync_collapsesStackedPcsToOne() {
        // Old Tier-2 runs stacked one PC per track at tick 0. Even when the
        // program already matches, the duplicates collapse to exactly one.
        MidiFile *f = makeFile("Trombone", 2);
        addNote(f, 2, f->track(1), 60, 0, 100);
        addPc(f, 2, 57, f->track(1), 0);
        addPc(f, 2, 57, f->track(0), 0); // duplicate from another track

        QCOMPARE(tickZeroPrograms(f, 2).size(), 2);
        runTier3(f, true);
        QCOMPARE(tickZeroPrograms(f, 2), QList<int>{57});
        delete f;
    }

    void resync_preservesMidSongPc() {
        MidiFile *f = makeFile("Trombone", 2);
        addNote(f, 2, f->track(1), 60, 0, 100);
        addPc(f, 2, 56, f->track(1), 0);    // stale tick-0 PC
        addPc(f, 2, 58, f->track(1), 1000); // deliberate mid-song switch

        runTier3(f, true);
        QCOMPARE(tickZeroPrograms(f, 2), QList<int>{57});
        const auto pcs = allPcs(f, 2);
        QCOMPARE(pcs.size(), 2);
        QCOMPARE(pcs.last(), qMakePair(1000, 58)); // mid-song PC survives
        delete f;
    }

    void resync_skipsPercussionNames_butResyncsTimpani() {
        MidiFile *f = makeFile("Snare Drum", 9);
        addNote(f, 9, f->track(1), 38, 0, 100);
        addPc(f, 9, 56, f->track(1), 0); // odd PC on the drum channel

        f->protocol()->startNewAction("setup-track");
        f->addTrack();
        f->protocol()->endAction();
        MidiTrack *timpani = f->track(2);
        timpani->setName("Timpani");
        timpani->assignChannel(4);
        addNote(f, 4, timpani, 50, 0, 100);
        // Timpani channel has no PC -> needs one (program 47)

        QJsonObject r = runTier3(f, true);
        QVERIFY(r["success"].toBool());
        QCOMPARE(tickZeroPrograms(f, 9), QList<int>{56}); // percussion untouched
        QCOMPARE(tickZeroPrograms(f, 4), QList<int>{47}); // Timpani resynced
        delete f;
    }

    void resync_sharedChannel_earliestNoteOwns() {
        MidiFile *f = makeFile("Trumpet", 5);
        addNote(f, 5, f->track(1), 60, 100, 200); // Trumpet starts at tick 100

        f->protocol()->startNewAction("setup-track");
        f->addTrack();
        f->protocol()->endAction();
        MidiTrack *trombone = f->track(2);
        trombone->setName("Trombone");
        trombone->assignChannel(5);
        addNote(f, 5, trombone, 48, 0, 80); // Trombone starts at tick 0

        runTier3(f, true);
        // Trombone (57) owns the channel - its first note is earliest.
        QCOMPARE(tickZeroPrograms(f, 5), QList<int>{57});

        // Deterministic across a repeat run.
        QJsonObject r2 = runTier3(f, true);
        QCOMPARE(r2["resyncedNonGuitarChannels"].toInt(), 0);
        QCOMPARE(tickZeroPrograms(f, 5), QList<int>{57});
        delete f;
    }

    void resync_neverTargetsDrumChannel9() {
        // A melodic FFXIV-named track ASSIGNED to CH9 (Tier 2 puts track
        // index 9 there on 10+-track files) must not strip the percussion
        // PCs stacked on the drum channel nor stamp a melodic program there.
        MidiFile *f = makeFile("Violin", 9);
        addNote(f, 9, f->track(1), 60, 0, 100);
        addPc(f, 9, 117, f->track(1), 0); // Bass Drum PC from a Tier-2 run
        addPc(f, 9, 118, f->track(0), 0); // Snare PC (stacked, count > 1)

        QJsonObject r = runTier3(f, true);
        QVERIFY(r["success"].toBool());
        QCOMPARE(r["resyncedNonGuitarChannels"].toInt(), 0);
        QCOMPARE(tickZeroPrograms(f, 9).size(), 2); // both drum PCs survive
        delete f;
    }

    void resync_idleTrackDoesNotClobberForeignChannel() {
        // An FFXIV-named track with NO notes on its assigned channel must not
        // claim it: the channel may belong to a non-FFXIV track whose
        // deliberate tick-0 program change would otherwise be replaced.
        MidiFile *f = makeFile("Trombone", 2); // needed so Tier 1 doesn't abort
        addNote(f, 2, f->track(1), 60, 0, 100);

        f->protocol()->startNewAction("setup-track");
        f->addTrack();
        f->addTrack();
        f->protocol()->endAction();
        MidiTrack *synth = f->track(2);
        synth->setName("MySynth"); // not an FFXIV instrument
        synth->assignChannel(6);
        addNote(f, 6, synth, 60, 0, 100);
        addPc(f, 6, 20, synth, 0); // the user's deliberate program

        MidiTrack *idle = f->track(3);
        idle->setName("Trumpet");  // FFXIV name, but NO notes anywhere
        idle->assignChannel(6);    // stale/foreign assignment

        runTier3(f, true);
        QCOMPARE(tickZeroPrograms(f, 6), QList<int>{20}); // untouched
        delete f;
    }

    void resync_skipsNonFfxivNames() {
        MidiFile *f = makeFile("Trombone", 2); // needed so Tier 1 doesn't abort
        addNote(f, 2, f->track(1), 60, 0, 100);

        f->protocol()->startNewAction("setup-track");
        f->addTrack();
        f->protocol()->endAction();
        MidiTrack *synth = f->track(2);
        synth->setName("MySynth"); // not an FFXIV instrument
        synth->assignChannel(6);
        addNote(f, 6, synth, 60, 0, 100);
        addPc(f, 6, 20, synth, 0); // whatever the user configured

        runTier3(f, true);
        QCOMPARE(tickZeroPrograms(f, 6), QList<int>{20}); // untouched
        delete f;
    }

    // ---- v2.4.0 eligibility gate (review F066) --------------------------

    // Appends a track named `name`, pins it to `ch` and gives it one note
    // there. Returns the new track's index.
    static int addNoteTrack(MidiFile *f, const QString &name, int ch) {
        f->protocol()->startNewAction("setup-track");
        f->addTrack();
        f->protocol()->endAction();
        const int idx = f->numTracks() - 1;
        MidiTrack *track = f->track(idx);
        track->setName(name);
        track->assignChannel(ch);
        addNote(f, ch, track, 60, idx * 10, idx * 10 + 5);
        return idx;
    }

    static QJsonObject runTier(MidiFile *f, int tier) {
        f->protocol()->startNewAction("fix");
        QJsonObject r = FFXIVChannelFixer::fixChannels(f, tier);
        f->protocol()->endAction();
        return r;
    }

    static QStringList trackNames(MidiFile *f) {
        QStringList out;
        for (int t = 0; t < f->numTracks(); ++t) out << f->track(t)->name();
        return out;
    }

    // Raw SMF (format 1, one track, 480 tpq) around a hand-written track body.
    static QByteArray smfWithOneTrack(const QByteArray &trackBody) {
        QByteArray out;
        out.append("MThd");
        out.append(QByteArray::fromHex("00000006" "0001" "0001" "01E0"));
        out.append("MTrk");
        const QByteArray body = trackBody + QByteArray::fromHex("00FF2F00");
        const quint32 len = static_cast<quint32>(body.size());
        out.append(char((len >> 24) & 0xFF)).append(char((len >> 16) & 0xFF))
           .append(char((len >> 8) & 0xFF)).append(char(len & 0xFF));
        out.append(body);
        return out;
    }

    // Writes the bytes to a temp file, loads them through the REAL loader and
    // reports what channel 0 (notes) and channel 16 (sysex) ended up holding.
    static LoadedShape loadShape(const QByteArray &smf) {
        LoadedShape shape;
        QTemporaryFile tmp(QDir::tempPath() + QStringLiteral("/sysex_XXXXXX.mid"));
        if (!tmp.open()) return shape;
        tmp.write(smf);
        const QString path = tmp.fileName();
        tmp.close();
        bool ok = false;
        MidiFile *loaded = new MidiFile(path, &ok);
        if (ok) {
            QMultiMap<int, MidiEvent *> *notesMap = loaded->channel(0)->eventMap();
            for (auto it = notesMap->begin(); it != notesMap->end(); ++it) {
                if (auto *n = dynamic_cast<NoteOnEvent *>(it.value())) {
                    ++shape.notes;
                    shape.noteTicks << n->midiTime();
                    if (!n->offEvent()) shape.notesPaired = false;
                }
            }
            QMultiMap<int, MidiEvent *> *sysMap = loaded->channel(16)->eventMap();
            for (auto it = sysMap->begin(); it != sysMap->end(); ++it) {
                if (auto *sx = dynamic_cast<SysExEvent *>(it.value()))
                    shape.sysex << sx->data();
                if (auto *text = dynamic_cast<TextEvent *>(it.value())) {
                    if (text->type() == TextEvent::TEXT)
                        shape.texts << text->text();
                }
            }
        }
        delete loaded;
        QFile::remove(path);
        return shape;
    }

    void gate_gmFileWithOneFlute_refusedListingOthers() {
        // Track 0 = idle tempo track, track 1 = the one renamed "Flute",
        // tracks 2..11 keep their General MIDI names: 12 tracks, 11 with notes.
        MidiFile *f = makeFile("Flute", 1);
        addNote(f, 1, f->track(1), 60, 0, 100);
        const QStringList gmNames = {
            "SHEHNAI", "FRENCH HORN", "Acoustic Grand Piano", "Strings",
            "Choir Aahs", "Synth Lead", "Brass Section", "Fretless Bass",
            "Church Organ", "Vibraphone"};
        for (int i = 0; i < gmNames.size(); ++i) {
            const int t = 2 + i;
            addNoteTrack(f, gmNames.at(i), t == 9 ? 13 : t); // never on CH9
        }
        QCOMPARE(f->numTracks(), 12);

        const QJsonObject analysis = FFXIVChannelFixer::analyzeFile(f);
        QVERIFY(analysis["valid"].toBool());          // one name matched...
        QCOMPARE(analysis["ffxivTrackCount"].toInt(), 1);
        QCOMPARE(analysis["noteTrackCount"].toInt(), 11);
        QCOMPARE(analysis["ffxivNamedNoteTrackCount"].toInt(), 1);
        QCOMPARE(analysis["nonFfxivNoteTracks"].toArray().size(), 10);

        const QJsonObject gate = analysis["eligibility"].toObject();
        QVERIFY(!gate["eligible"].toBool());          // ...but the gate refuses
        QVERIFY(gate["tier2Eligible"].toBool());      // (c) is not the problem
        const QString reason = gate["reason"].toString();
        QVERIFY2(reason.startsWith("Tracks 2 SHEHNAI, 3 FRENCH HORN, 4 Acoustic Grand Piano, "),
                 qPrintable(reason));
        QVERIFY2(reason.endsWith("11 Vibraphone are not FFXIV instruments - rename them first."),
                 qPrintable(reason));
        QVERIFY(!reason.contains("1 Flute"));
        const QJsonObject first = analysis["nonFfxivNoteTracks"].toArray().first().toObject();
        QCOMPARE(first["index"].toInt(), 2);
        QCOMPARE(first["name"].toString(), QString("SHEHNAI"));

        // Every tier is refused with the SAME reason text, before any edit.
        const auto before = pcFingerprint(f);
        const QStringList namesBefore = trackNames(f);
        for (int tier : {0, 2, 3}) {
            QJsonObject r = runTier(f, tier);
            QVERIFY(!r["success"].toBool());
            QCOMPARE(r["error"].toString(), reason);
            QCOMPARE(r["tier"].toInt(), 1);
        }
        QCOMPARE(pcFingerprint(f), before);
        QCOMPARE(trackNames(f), namesBefore);
        QCOMPARE(f->track(11)->assignedChannel(), 11); // no clamping happened
        delete f;
    }

    void gate_allNoteTracksNamed_withDrumSplitNames_eligible() {
        // 10 tracks: idle tempo track + 9 note tracks, four of them carrying
        // the FFXIV drum-split names on channel 9.
        MidiFile *f = makeFile("Piano", 1);
        addNote(f, 1, f->track(1), 60, 0, 100);
        addNoteTrack(f, "Flute", 2);
        addNoteTrack(f, "Trumpet+1", 3);   // octave suffix is stripped
        addNoteTrack(f, "Violin", 4);
        addNoteTrack(f, "Harp", 5);
        addNoteTrack(f, "Bass Drum", 9);
        addNoteTrack(f, "Snare Drum", 9);
        addNoteTrack(f, "Cymbal", 9);
        addNoteTrack(f, "Bongo", 9);
        QCOMPARE(f->numTracks(), 10);

        const QJsonObject analysis = FFXIVChannelFixer::analyzeFile(f);
        const QJsonObject gate = analysis["eligibility"].toObject();
        QVERIFY2(gate["eligible"].toBool(), qPrintable(gate["reason"].toString()));
        QVERIFY(gate["tier2Eligible"].toBool());
        QVERIFY(gate["reason"].toString().isEmpty());
        QCOMPARE(gate["noteTrackCount"].toInt(), 9);
        QCOMPARE(gate["ffxivNamedNoteTrackCount"].toInt(), 9);
        QCOMPARE(gate["nonFfxivNoteTracks"].toArray().size(), 0);

        QJsonObject r = runTier(f, 2);
        QVERIFY2(r["success"].toBool(), qPrintable(r["error"].toString()));
        QCOMPARE(r["trackCount"].toInt(), 10);
        delete f;
    }

    void gate_seventeenNoteTracks_tier2Refused() {
        const QStringList names = {
            "Piano", "Harp", "Fiddle", "Lute", "Fife", "Flute", "Oboe",
            "Panpipes", "Clarinet", "Trumpet", "Saxophone", "Trombone",
            "Horn", "Tuba", "Violin", "Viola", "Cello"};
        MidiFile *f = makeFile(names.first(), 1);
        addNote(f, 1, f->track(1), 60, 0, 100);
        for (int i = 1; i < names.size(); ++i)
            addNoteTrack(f, names.at(i), (i + 1) % 16);
        QCOMPARE(f->numTracks(), 18); // idle tempo track + 17 note tracks

        const QJsonObject analysis = FFXIVChannelFixer::analyzeFile(f);
        const QJsonObject gate = analysis["eligibility"].toObject();
        QVERIFY(gate["eligible"].toBool());       // it IS an FFXIV file...
        QVERIFY(!gate["tier2Eligible"].toBool()); // ...but Rebuild is refused
        QCOMPARE(gate["noteTrackCount"].toInt(), 17);
        const QString tier2Reason = gate["tier2Reason"].toString();
        QVERIFY2(tier2Reason.contains("17 tracks with notes"), qPrintable(tier2Reason));
        QVERIFY2(tier2Reason.contains("only 16 channels"), qPrintable(tier2Reason));

        const auto before = pcFingerprint(f);
        QJsonObject r2 = runTier(f, 2);
        QVERIFY(!r2["success"].toBool());
        QCOMPARE(r2["error"].toString(), tier2Reason);
        QCOMPARE(r2["tier"].toInt(), 2);
        QCOMPARE(pcFingerprint(f), before);       // nothing was touched

        QJsonObject r3 = runTier(f, 3);           // Preserve is still allowed
        QVERIFY2(r3["success"].toBool(), qPrintable(r3["error"].toString()));
        delete f;
    }

    void gate_gmDrumTrackOnChannel9_tolerated_elsewhereRefused() {
        MidiFile *f = makeFile("Flute", 1);
        addNote(f, 1, f->track(1), 60, 0, 100);
        const int drums = addNoteTrack(f, "Drums", 9); // drum-split leftover
        QCOMPARE(drums, 2);

        QJsonObject gate = FFXIVChannelFixer::checkEligibility(f);
        QVERIFY2(gate["eligible"].toBool(), qPrintable(gate["reason"].toString()));
        QCOMPARE(gate["noteTrackCount"].toInt(), 2);
        QCOMPARE(gate["nonFfxivNoteTracks"].toArray().size(), 0);

        // The same unmatched name off channel 9 is a real offender.
        MidiFile *g = makeFile("Flute", 1);
        addNote(g, 1, g->track(1), 60, 0, 100);
        addNoteTrack(g, "Drums", 5);
        gate = FFXIVChannelFixer::checkEligibility(g);
        QVERIFY(!gate["eligible"].toBool());
        QCOMPARE(gate["reason"].toString(),
                 QString("Track 2 Drums is not an FFXIV instrument - rename it first."));

        // Zero FFXIV names anywhere keeps the long-standing message.
        MidiFile *h = makeFile("Lead", 1);
        addNote(h, 1, h->track(1), 60, 0, 100);
        gate = FFXIVChannelFixer::checkEligibility(h);
        QVERIFY(!gate["eligible"].toBool());
        QVERIFY(gate["reason"].toString().startsWith("No FFXIV instrument names detected."));
        delete f;
        delete g;
        delete h;
    }

    // Phase 54: under a translator the gate's JSON - the AI tool's answer -
    // stays English, the renderers give the dialog and MainWindow the same
    // sentence translated (built from the gate's codes and numbers), and the
    // decisions do not change.
    void gate_textsEnglishForTheToolShownTranslated() {
        ScopedScrambling scrambling;
        MidiFile *g = makeFile("Flute", 1);
        addNote(g, 1, g->track(1), 60, 0, 100);
        addNoteTrack(g, "Drums", 5);
        const QJsonObject gate = FFXIVChannelFixer::checkEligibility(g);
        QVERIFY(!gate["eligible"].toBool());
        QCOMPARE(gate["reasonCode"].toString(), QString("not_ffxiv_tracks"));
        QCOMPARE(gate["reason"].toString(),
                 QString("Track 2 Drums is not an FFXIV instrument - rename it first."));
        const UiText reason = FFXIVChannelFixer::eligibilityReason(gate);
        QCOMPARE(reason.english(), gate["reason"].toString());
        QCOMPARE(reason.display(),
                 ScramblingTranslator::scramble(
                     QString("Track %1 is not an FFXIV instrument - rename it first."))
                     .arg(QString("2 Drums")));
        const QJsonObject refused = runTier(g, 2);
        QVERIFY(!refused["success"].toBool());
        QCOMPARE(refused["error"].toString(), gate["reason"].toString());
        QCOMPARE(FFXIVChannelFixer::errorText(refused).display(), reason.display());

        // The placeholder of an unnamed track: English in the JSON, shown translated.
        QJsonObject unnamed;
        unnamed["index"] = 3;
        unnamed["name"] = QString("(unnamed)");
        QCOMPARE(FFXIVChannelFixer::trackLabel(unnamed).english(), QString("3 (unnamed)"));
        QCOMPARE(FFXIVChannelFixer::trackLabel(unnamed).display(),
                 QString("3 ") + ScramblingTranslator::scramble(QString("(unnamed)")));

        // Zero FFXIV names.
        MidiFile *h = makeFile("Lead", 1);
        addNote(h, 1, h->track(1), 60, 0, 100);
        const QJsonObject noNames = FFXIVChannelFixer::checkEligibility(h);
        QVERIFY(noNames["reason"].toString().startsWith("No FFXIV instrument names detected."));
        QCOMPARE(FFXIVChannelFixer::eligibilityReason(noNames).display(),
                 ScramblingTranslator::scramble(noNames["reason"].toString()));

        // Rule (c): the mode names inside the refusal are the dialog's labels.
        const QStringList names = {
            "Piano", "Harp", "Fiddle", "Lute", "Fife", "Flute", "Oboe",
            "Panpipes", "Clarinet", "Trumpet", "Saxophone", "Trombone",
            "Horn", "Tuba", "Violin", "Viola", "Cello"};
        MidiFile *f = makeFile(names.first(), 1);
        addNote(f, 1, f->track(1), 60, 0, 100);
        for (int i = 1; i < names.size(); ++i)
            addNoteTrack(f, names.at(i), (i + 1) % 16);
        const QJsonObject wide = FFXIVChannelFixer::checkEligibility(f);
        QVERIFY(wide["eligible"].toBool());
        QVERIFY(!wide["tier2Eligible"].toBool());
        const UiText rebuild = FFXIVChannelFixer::tier2Reason(wide);
        QCOMPARE(rebuild.english(), wide["tier2Reason"].toString());
        QVERIFY(rebuild.english().contains("- Rebuild (Full Reassignment) would merge them"));
        QVERIFY(rebuild.english().contains("Use Preserve (Minimal Changes) instead"));
        QVERIFY2(rebuild.display().contains(
                     ScramblingTranslator::scramble(QString("Rebuild (Full Reassignment)"))),
                 qPrintable(rebuild.display()));
        const QJsonObject preserved = runTier(f, 3);
        QVERIFY2(preserved["success"].toBool(), qPrintable(preserved["error"].toString()));
        QCOMPARE(preserved["tierDescription"].toString(), QString("Preserve (Minimal Changes)"));
        QCOMPARE(FFXIVChannelFixer::tierName(preserved["tier"].toInt()).display(),
                 ScramblingTranslator::scramble(QString("Preserve (Minimal Changes)")));
        delete f;
        delete g;
        delete h;
    }

    void analyzeFile_existingFieldsPinnedForEligibleFile() {
        // Pre-gate contract of analyzeFile(): every field the dialog read
        // before v2.4.0 keeps its value and semantics (ffxivTrackCount counts
        // by NAME, idle tracks included; autoDetectedTier 3 = guitar + PC).
        MidiFile *f = makeFile("ElectricGuitarOverdriven", 1);
        addNote(f, 1, f->track(1), 60, 0, 100);
        addPc(f, 1, 29, f->track(1), 0);
        addNoteTrack(f, "Trumpet", 2);
        addNoteTrack(f, "Snare Drum", 9);
        f->protocol()->startNewAction("setup-track");
        f->addTrack();
        f->protocol()->endAction();
        f->track(4)->setName("Piano"); // FFXIV name, no notes

        const QJsonObject a = FFXIVChannelFixer::analyzeFile(f);
        QVERIFY(a["valid"].toBool());
        QCOMPARE(a["trackCount"].toInt(), 5);
        QCOMPARE(a["ffxivTrackCount"].toInt(), 4);
        QCOMPARE(a["hasGuitar"].toBool(), true);
        QCOMPARE(a["totalProgramChanges"].toInt(), 1);
        QCOMPARE(a["autoDetectedTier"].toInt(), 3);
        QCOMPARE(a["guitarVariants"].toArray(), QJsonArray{"ElectricGuitarOverdriven"});
        QCOMPARE(a["percussionTracks"].toArray(), QJsonArray{"Snare Drum"});
        QCOMPARE(a["melodicTracks"].toArray(), (QJsonArray{"Trumpet", "Piano"}));

        // ...and the new fields sit beside them.
        QCOMPARE(a["noteTrackCount"].toInt(), 3);
        QCOMPARE(a["ffxivNamedNoteTrackCount"].toInt(), 3);
        QVERIFY(a["eligibility"].toObject()["eligible"].toBool());
        delete f;
    }

    // ---- v2.4.0 review F065: guitar track on a channel without a guitar PC ----

    void tier3_renamedGuitarTrackGetsProgramFromTrackName() {
        // Track 1 was a Viola on CH1 (PC 41) and got renamed to
        // ElectricGuitarOverdriven; track 2 is a configured Overdriven on CH4
        // (PC 29), so auto-detection lands on Preserve. Before the fix CLEAN
        // stripped the Viola PC from CH1 and nothing came back: program 0.
        MidiFile *f = makeFile("ElectricGuitarOverdriven", 1);
        addNote(f, 1, f->track(1), 60, 0, 100);
        addPc(f, 1, 41, f->track(1), 0);
        const int g = addNoteTrack(f, "ElectricGuitarOverdriven", 4);
        addPc(f, 4, 29, f->track(g), 0);

        const QJsonObject a = FFXIVChannelFixer::analyzeFile(f);
        QCOMPARE(a["autoDetectedTier"].toInt(), 3);
        const QJsonArray noProg = a["guitarTracksWithoutProgram"].toArray();
        QCOMPARE(noProg.size(), 1);
        QCOMPARE(noProg.first().toObject()["index"].toInt(), 1);
        QCOMPARE(noProg.first().toObject()["channel"].toInt(), 1);

        QJsonObject r = runTier(f, 0); // auto -> Preserve
        QVERIFY2(r["success"].toBool(), qPrintable(r["error"].toString()));
        QCOMPARE(r["tier"].toInt(), 3);
        QCOMPARE(r["guitarProgramFallbacks"].toInt(), 1);
        QCOMPARE(f->channel(1)->progAtTick(0), 29);
        QVERIFY(!tickZeroPrograms(f, 1).contains(41));
        QCOMPARE(f->channel(4)->progAtTick(0), 29);
        QCOMPARE(f->track(1)->name(), QString("ElectricGuitarOverdriven")); // no rename
        QCOMPARE(f->track(1)->assignedChannel(), 1);                       // no migration

        // Second run: CH1 now carries a guitar program, the fallback is not
        // needed any more and the file does not change any further.
        const auto after1 = pcFingerprint(f);
        QJsonObject r2 = runTier(f, 3);
        QCOMPARE(r2["guitarProgramFallbacks"].toInt(), 0);
        QCOMPARE(pcFingerprint(f), after1);
        QCOMPARE(FFXIVChannelFixer::analyzeFile(f)["guitarTracksWithoutProgram"].toArray().size(), 0);
        delete f;
    }

    void tier3_idleGuitarTrackLeavesForeignChannelAlone() {
        // An empty ElectricGuitarClean track parked on the Viola's channel must
        // neither strip the Viola's program nor turn CH1 into a guitar channel.
        MidiFile *f = makeFile("Viola", 1);
        addNote(f, 1, f->track(1), 60, 0, 100);
        addPc(f, 1, 41, f->track(1), 0);
        const int g = addNoteTrack(f, "ElectricGuitarOverdriven", 4);
        addPc(f, 4, 29, f->track(g), 0);
        f->protocol()->startNewAction("setup-track");
        f->addTrack();
        f->protocol()->endAction();
        const int idle = f->numTracks() - 1;
        f->track(idle)->setName("ElectricGuitarClean");
        f->track(idle)->assignChannel(1);

        QJsonObject r = runTier(f, 3);
        QVERIFY2(r["success"].toBool(), qPrintable(r["error"].toString()));
        QCOMPARE(r["guitarProgramFallbacks"].toInt(), 0);
        QCOMPARE(tickZeroPrograms(f, 1), QList<int>{41}); // Viola untouched
        QCOMPARE(f->channel(4)->progAtTick(0), 29);
        QCOMPARE(f->track(idle)->assignedChannel(), 1);
        delete f;
    }

    // ---- review R231-21: gate rule (c) mirrors Tier-2 routing --------------

    void gate_ruleC_followsTier2Routing() {
        // Track 0 idle, tracks 1..15 melodic FFXIV names with notes; index 16 is
        // the track Tier 2 would clamp onto channel 15 - unless its NAME routes
        // it to channel 9 the way Tier 2 routes percussion names.
        const QStringList names = {
            "Piano", "Harp", "Fiddle", "Lute", "Fife", "Flute", "Oboe",
            "Panpipes", "Clarinet", "Trumpet", "Saxophone", "Trombone",
            "Horn", "Tuba", "Violin"};
        auto build = [&](const QString &name16, int ch16) {
            MidiFile *f = makeFile(names.first(), 1);
            addNote(f, 1, f->track(1), 60, 0, 100);
            for (int i = 1; i < names.size(); ++i)
                addNoteTrack(f, names.at(i), i + 1);   // indices 2..15
            addNoteTrack(f, name16, ch16);             // index 16
            return f;
        };
        // Timpani is tonal and renumbered by Tier 2: notes on channel 9 do not
        // save it from the clamp -> Rebuild refused.
        MidiFile *timpani = build("Timpani", 9);
        QCOMPARE(timpani->numTracks(), 17);
        QVERIFY(!FFXIVChannelFixer::checkEligibility(timpani)["tier2Eligible"].toBool());
        // A percussion NAME goes to channel 9 whatever channel its notes are on
        // -> no clamp, Rebuild allowed (the old rule refused this file).
        MidiFile *snare = build("Snare Drum", 5);
        QVERIFY(FFXIVChannelFixer::checkEligibility(snare)["tier2Eligible"].toBool());
        // The unmatched drum-split leftover parked on channel 9 stays there.
        MidiFile *drums = build("Drums", 9);
        QVERIFY(FFXIVChannelFixer::checkEligibility(drums)["tier2Eligible"].toBool());
        // A guitar variant at index 16 is clamped - unless the same variant
        // already sits within the first 16 tracks (Tier 2 reuses its channel).
        MidiFile *dup = build("ElectricGuitarClean", 6);
        QVERIFY(!FFXIVChannelFixer::checkEligibility(dup)["tier2Eligible"].toBool());
        dup->track(3)->setName("ElectricGuitarClean");
        QVERIFY(FFXIVChannelFixer::checkEligibility(dup)["tier2Eligible"].toBool());
        delete timpani;
        delete snare;
        delete drums;
        delete dup;
    }

    // ---- review R231-17: read-only tier detection for the AI tool -----------

    void autoTier_matchesFixChannelsDetection() {
        // Rule (A): a guitar program at tick 0 decides Preserve.
        MidiFile *f = makeFile("ElectricGuitarOverdriven", 1);
        addNote(f, 1, f->track(1), 60, 0, 100);
        QCOMPARE(FFXIVChannelFixer::autoTier(f), 2);   // no guitar program yet -> Rebuild
        QCOMPARE(runTier(f, 0)["tier"].toInt(), 2);    // ...and that is what fixChannels does
        // The run inserted PC 29 on channel 1: now configured -> Preserve.
        QCOMPARE(f->channel(1)->progAtTick(0), 29);
        QCOMPARE(FFXIVChannelFixer::autoTier(f), 3);
        QCOMPARE(runTier(f, 0)["tier"].toInt(), 3);

        // No guitar at all -> Rebuild.
        MidiFile *g = makeFile("Viola", 1);
        addNote(g, 1, g->track(1), 60, 0, 100);
        QCOMPARE(FFXIVChannelFixer::autoTier(g), 2);
        QCOMPARE(runTier(g, 0)["tier"].toInt(), 2);

        // Rule (B): no guitar program anywhere, but a guitar track plays on two
        // guitar channels (its own and the other guitar track's) -> Preserve.
        MidiFile *h = makeFile("ElectricGuitarClean", 2);
        addNote(h, 2, h->track(1), 60, 0, 100);
        const int other = addNoteTrack(h, "ElectricGuitarOverdriven", 3);
        addNote(h, 3, h->track(1), 64, 200, 300);      // track 1 also plays on channel 3
        Q_UNUSED(other);
        QCOMPARE(FFXIVChannelFixer::autoTier(h), 3);
        QCOMPARE(runTier(h, 0)["tier"].toInt(), 3);
        delete f;
        delete g;
        delete h;
    }

    // ---- review R231-10 (cross-track case): Note-Off before its Note-On ------

    void loader_pairsNoteOffFromEarlierTrackWithNoteOnFromLaterTrack() {
        // Files written by 2.3.0's move-to-track: the Note-Off stayed in the
        // source track, the Note-On went into the appended target track, which
        // is parsed LATER. The pairing must happen after the last track.
        MidiFile *f = makeFile("Piano", 1);
        f->protocol()->startNewAction("setup-track");
        f->addTrack();
        f->protocol()->endAction();
        MidiTrack *src = f->track(1);
        MidiTrack *dst = f->track(2);
        NoteOnEvent *on = new NoteOnEvent(60, 100, 1, dst);
        OffEvent *off = new OffEvent(1, 127 - 60, src);
        QCOMPARE(off->onEvent(), static_cast<OnEvent *>(on)); // in-memory pairing (pass 2)
        on->setFile(f);
        off->setFile(f);
        on->setMidiTime(480, false);
        off->setMidiTime(960, false);

        QTemporaryFile tmp(QDir::tempPath() + QStringLiteral("/crosstrack_XXXXXX.mid"));
        QVERIFY(tmp.open());
        const QString path = tmp.fileName();
        tmp.close();
        QVERIFY(f->save(path));

        bool ok = false;
        MidiFile *loaded = new MidiFile(path, &ok);
        QVERIFY(ok);
        int notes = 0;
        QMultiMap<int, MidiEvent *> *map = loaded->channel(1)->eventMap();
        for (auto it = map->begin(); it != map->end(); ++it) {
            if (auto *n = dynamic_cast<NoteOnEvent *>(it.value())) {
                ++notes;
                QVERIFY(n->offEvent());
                QCOMPARE(n->midiTime(), 480);
                QCOMPARE(n->offEvent()->midiTime(), 960);
            }
        }
        QCOMPARE(notes, 1);
        delete loaded;
        delete f;
        QFile::remove(path);
    }

    // ---- review R231-13: sysex framing compatibility in the real loader --------
    // (helpers smfWithOneTrack / loadShape live in the private section above -
    // moc rejects non-slot declarations inside "private slots")

    void loader_oldFramedSysexKeepsFollowingNotes() {
        // MidiEditor <= 2.3.0 wrote "F0 <data> F7" without a length. Manufacturer
        // id 01 with a longer payload: read as a length it would swallow one byte
        // and leave the parser inside the message, losing the note behind it.
        const QByteArray note = QByteArray::fromHex("60 903C64 60 803C00");
        LoadedShape s = loadShape(smfWithOneTrack(QByteArray::fromHex("00 F0 01 02 03 F7") + note));
        QCOMPARE(s.notes, 1);
        QVERIFY(s.notesPaired);
        QCOMPARE(s.sysex, QList<QByteArray>{QByteArray::fromHex("010203")});

        // The GM reset most files carry (id 7E) and an extended id (00 20 33).
        s = loadShape(smfWithOneTrack(QByteArray::fromHex("00 F0 7E 7F 09 01 F7") + note));
        QCOMPARE(s.notes, 1);
        QCOMPARE(s.sysex, QList<QByteArray>{QByteArray::fromHex("7E7F0901")});
        s = loadShape(smfWithOneTrack(QByteArray::fromHex("00 F0 00 20 33 01 02 F7") + note));
        QCOMPARE(s.notes, 1);
        QCOMPARE(s.sysex, QList<QByteArray>{QByteArray::fromHex("0020330102")});

        // 2.3.0 saved an empty sysex event as the bare "F0 F7".
        s = loadShape(smfWithOneTrack(QByteArray::fromHex("00 F0 F7") + note));
        QCOMPARE(s.notes, 1);
        QCOMPARE(s.sysex, QList<QByteArray>{QByteArray()});

        // Old framing directly followed by a text meta event: the look-ahead
        // reads the real terminator as a continuation status, but the length
        // that follows is the meta event's delta 0 - rejected, old framing.
        s = loadShape(smfWithOneTrack(QByteArray::fromHex("00 F0 01 02 03 F7  00 FF 01 03 616263") + note));
        QCOMPARE(s.notes, 1);
        QVERIFY(s.notesPaired);
        QCOMPARE(s.sysex, QList<QByteArray>{QByteArray::fromHex("010203")});

        // Old framing whose misread length ends one byte before the terminator:
        // the varlen swallows "F7 00", the meta event is skipped by the new loop
        // and the note's status byte then settles it - old framing.
        s = loadShape(smfWithOneTrack(QByteArray::fromHex("00 F0 03 01 02 03 F7  00 FF 01 03 616263") + note));
        QCOMPARE(s.notes, 1);
        QVERIFY(s.notesPaired);
        QCOMPARE(s.sysex, QList<QByteArray>{QByteArray::fromHex("03010203")});

        // Old framing whose first byte counts the payload bytes after it but not
        // the terminator: the misread chunk stops right before F7, the varlen of
        // the look-ahead swallows F7 plus the delta, the note's status settles
        // it - old framing, full payload.
        s = loadShape(smfWithOneTrack(QByteArray::fromHex("00 F0 02 0A 0B F7") + note));
        QCOMPARE(s.notes, 1);
        QVERIFY(s.notesPaired);
        QCOMPARE(s.sysex, QList<QByteArray>{QByteArray::fromHex("020A0B")});

        // Documented ambiguity: an old-framed message whose first byte equals
        // the count of the bytes that follow it INCLUDING the terminator is
        // byte-identical to a standard terminated packet and is read as one
        // (payload without that first byte).
        s = loadShape(smfWithOneTrack(QByteArray::fromHex("00 F0 03 0A 0B F7") + note));
        QCOMPARE(s.notes, 1);
        QCOMPARE(s.sysex, QList<QByteArray>{QByteArray::fromHex("0A0B")});
    }

    void loader_standardSysexFramingStillLoads() {
        const QByteArray note = QByteArray::fromHex("60 903C64 60 803C00");
        // Length-framed, terminated (what 2.4.0 writes).
        LoadedShape s = loadShape(smfWithOneTrack(QByteArray::fromHex("00 F0 05 7E 7F 09 01 F7") + note));
        QCOMPARE(s.notes, 1);
        QCOMPARE(s.sysex, QList<QByteArray>{QByteArray::fromHex("7E7F0901")});
        // Multi-packet dump: first packet without F7, continuation as F7 escape.
        s = loadShape(smfWithOneTrack(QByteArray::fromHex("00 F0 03 41 10 42  0A F7 04 12 40 00 F7") + note));
        QCOMPARE(s.notes, 1);
        QVERIFY(s.notesPaired);
        QCOMPARE(s.sysex, QList<QByteArray>{QByteArray::fromHex("411042")});
        // The same dump with a text meta event between the packets (allowed by
        // the SMF spec - meta events are not MIDI data) must read identically.
        s = loadShape(smfWithOneTrack(QByteArray::fromHex("00 F0 03 41 10 42  00 FF 01 01 58  0A F7 04 12 40 00 F7") + note));
        QCOMPARE(s.notes, 1);
        QVERIFY(s.notesPaired);
        QCOMPARE(s.sysex, QList<QByteArray>{QByteArray::fromHex("411042")});
    }

    void loader_sysexLookaheadLimitPreservesStandardFraming_data() {
        QTest::addColumn<int>("metaCount");
        QTest::newRow("at-lookahead-limit") << 16;
        QTest::newRow("past-lookahead-limit") << 17;
        QTest::newRow("well-past-lookahead-limit") << 64;
    }

    void loader_sysexLookaheadLimitPreservesStandardFraming() {
        QFETCH(int, metaCount);
        QByteArray track = QByteArray::fromHex("00 F0 03 41 10 42");
        QStringList expectedTexts;
        for (int i = 0; i < metaCount; ++i) {
            // Distinct texts and nonzero deltas detect lost events and timing
            // changes when the look-ahead rewinds to the first packet's end.
            const QByteArray text = QByteArray::number(i);
            track += QByteArray::fromHex("01 FF 01");
            track += MidiFile::writeVariableLengthValue(text.size());
            track += text;
            expectedTexts << QString::fromLatin1(text);
        }
        track += QByteArray::fromHex("0A F7 04 12 40 00 F7 60 903C64 60 803C00");

        const LoadedShape s = loadShape(smfWithOneTrack(track));
        QCOMPARE(s.sysex, QList<QByteArray>{QByteArray::fromHex("411042")});
        QCOMPARE(s.texts, expectedTexts);
        QCOMPARE(s.notes, 1);
        QVERIFY(s.notesPaired);
        QCOMPARE(s.noteTicks, QList<int>{metaCount + 10 + 96});
    }

    // ---- review R231-11 core rule: snapshot + later per-event item ----------

    void undo_channelSnapshotThenPerEventShift_redoLeavesNoDuplicates() {
        // A protocolled removeEvent snapshots the channel; a later protocolled
        // setMidiTime on another note of the same channel must survive
        // undo -> redo with that note exactly once at its new position.
        MidiFile *f = makeFile("Piano", 1);
        MidiTrack *t = f->track(1);
        auto makeNote = [&](int pitch, int start, int end) {
            NoteOnEvent *n = new NoteOnEvent(pitch, 100, 1, t);
            OffEvent *o = new OffEvent(1, 127 - pitch, t);
            n->setFile(f);
            o->setFile(f);
            n->setMidiTime(start, false);
            o->setMidiTime(end, false);
            return n;
        };
        NoteOnEvent *a = makeNote(60, 0, 100);
        NoteOnEvent *n = makeNote(62, 200, 400);
        auto occurrences = [&](MidiEvent *ev) {
            int c = 0;
            QMultiMap<int, MidiEvent *> *map = f->channel(1)->eventMap();
            for (auto it = map->begin(); it != map->end(); ++it)
                if (it.value() == ev) ++c;
            return c;
        };
        auto keyOf = [&](MidiEvent *ev) {
            QMultiMap<int, MidiEvent *> *map = f->channel(1)->eventMap();
            for (auto it = map->begin(); it != map->end(); ++it)
                if (it.value() == ev) return it.key();
            return -1;
        };

        f->protocol()->startNewAction("mixed");
        QVERIFY(f->channel(1)->removeEvent(a, true));  // channel snapshot
        n->setMidiTime(300, true);                       // per-event item after it
        f->protocol()->endAction();
        QCOMPARE(occurrences(a), 0);
        QCOMPARE(keyOf(n), 300);

        f->protocol()->undo();
        QCOMPARE(occurrences(a), 1);
        QCOMPARE(occurrences(n), 1);
        QCOMPARE(keyOf(n), 200);
        QCOMPARE(n->midiTime(), 200);

        f->protocol()->redo();
        QCOMPARE(occurrences(a), 0);
        QCOMPARE(occurrences(n), 1);
        QCOMPARE(keyOf(n), 300);
        QCOMPARE(n->midiTime(), 300);
        delete f;
    }

    // ---- 2.5.0 fixer review CF-01: octave suffix on a Preserve rename --------

    void tier3_renameKeepsOctaveSuffix_undoRestoresName() {
        MidiFile *f = makeFile("ElectricGuitarClean+1", 1);
        addNote(f, 1, f->track(1), 60, 480, 900);
        QCOMPARE(runTier(f, 2)["tier"].toInt(), 2);
        const int od = channelWithProgram(f, 29); // reserved Overdriven channel
        QVERIFY(od >= 0);
        addNote(f, od, f->track(1), 55, 100, 400); // the track now starts there

        QJsonObject r = runTier(f, 3);
        QCOMPARE(f->track(1)->name(), QString("ElectricGuitarOverdriven+1"));
        const QJsonArray renames = r["trackRenames"].toArray();
        QCOMPARE(renames.size(), 1);
        QCOMPARE(renames.first().toObject()["oldName"].toString(), QString("ElectricGuitarClean+1"));
        QCOMPARE(renames.first().toObject()["newName"].toString(), QString("ElectricGuitarOverdriven+1"));

        // The next run finds the name right and changes nothing.
        const auto after1 = pcFingerprint(f);
        QJsonObject r2 = runTier(f, 3);
        QVERIFY(!r2.contains("trackRenames"));
        QCOMPARE(pcFingerprint(f), after1);

        f->protocol()->undo(); // the second, empty-handed run
        f->protocol()->undo(); // the renaming run
        QCOMPARE(f->track(1)->name(), QString("ElectricGuitarClean+1"));
        delete f;
    }

    // ---- CF-02 / CF-04: switch program changes on reserved guitar channels ----

    void tier3_reservedChannelSwitches_doNotPileUp() {
        // The daily workflow: Rebuild once, draw a switch onto the reserved
        // Overdriven channel and back, then Preserve again and again.
        MidiFile *f = makeFile("ElectricGuitarClean", 1);
        addNote(f, 1, f->track(1), 60, 0, 400);
        addNote(f, 1, f->track(1), 62, 480, 900);
        addNoteTrack(f, "Flute", 2);
        addNoteTrack(f, "Snare Drum", 9);
        QCOMPARE(runTier(f, 0)["tier"].toInt(), 2);
        const int od = channelWithProgram(f, 29);
        QVERIFY(od >= 0);
        addNote(f, od, f->track(1), 64, 960, 1400); // switch to Overdriven
        addNote(f, 1, f->track(1), 65, 1440, 1800); // and back

        QList<QList<QPair<int, int>>> after2;
        for (int run = 1; run <= 3; ++run) {
            QJsonObject r = runTier(f, 0);
            QCOMPARE(r["tier"].toInt(), 3);
            QCOMPARE(r["guitarSwitchProgramChanges"].toInt(), 2);
            QVERIFY(!r.contains("guitarNotesOnOtherChannels"));
            QCOMPARE(pcCountAt(f, od, 960), 1);
            QCOMPARE(pcCountAt(f, 1, 1440), 1);
            QCOMPARE(f->channel(od)->progAtTick(1000), 29);
            QCOMPARE(f->channel(1)->progAtTick(1500), 27);
            if (run == 2) after2 = pcFingerprint(f);
            if (run == 3) QCOMPARE(pcFingerprint(f), after2);
        }
        delete f;
    }

    void tier3_trackRepointedByChannelBox_switchesDoNotPileUp() {
        // Choosing the reserved channel in the toolbar's channel box to draw
        // the switch re-assigns the edit track to it (MainWindow::editChannel).
        MidiFile *f = makeFile("ElectricGuitarClean", 1);
        addNote(f, 1, f->track(1), 60, 0, 400);
        runTier(f, 2);
        const int od = channelWithProgram(f, 29);
        QVERIFY(od >= 0);
        addNote(f, od, f->track(1), 64, 960, 1400);
        addNote(f, 1, f->track(1), 65, 1440, 1800);
        f->track(1)->assignChannel(od);

        QList<QList<QPair<int, int>>> after1;
        for (int run = 1; run <= 2; ++run) {
            runTier(f, 3);
            QCOMPARE(pcCountAt(f, 1, 1440), 1);
            QCOMPARE(pcCountAt(f, od, 960), 1);
            QCOMPARE(f->channel(1)->progAtTick(0), 27);
            QCOMPARE(f->channel(od)->progAtTick(0), 29);
            QCOMPARE(f->track(1)->assignedChannel(), od); // Preserve re-points nothing
            QCOMPARE(f->track(1)->name(), QString("ElectricGuitarClean"));
            if (run == 1) after1 = pcFingerprint(f);
            else QCOMPARE(pcFingerprint(f), after1);
        }
        delete f;
    }

    void tier3_reprogrammedReservedChannel_switchesFollow() {
        MidiFile *f = makeFile("ElectricGuitarClean", 1);
        addNote(f, 1, f->track(1), 60, 0, 400);
        runTier(f, 2);
        const int od = channelWithProgram(f, 29);
        QVERIFY(od >= 0);
        addNote(f, od, f->track(1), 64, 960, 1400);
        addNote(f, 1, f->track(1), 65, 1440, 1800);
        addNote(f, od, f->track(1), 66, 2000, 2400);
        runTier(f, 3);
        QCOMPARE(f->channel(od)->progAtTick(2100), 29);

        // The user turns the reserved channel into Special with the dialog.
        setInstrument(f, od, 31, false);
        QCOMPARE(f->channel(od)->progAtTick(0), 31);

        runTier(f, 3);
        QCOMPARE(f->channel(od)->progAtTick(1000), 31);
        QCOMPARE(f->channel(od)->progAtTick(2100), 31);
        for (const auto &pc : allPcs(f, od)) QCOMPARE(pc.second, 31); // no stale 29 left
        delete f;
    }

    // ---- CF-03: one "which program change wins" rule ------------------------

    void sameTickPrograms_mostRecentlyInsertedWinsEverywhere() {
        MidiFile *f = makeFile("Violin", 2);
        addNote(f, 2, f->track(1), 60, 0, 100);
        addPc(f, 2, 40, f->track(1), 0);
        addPc(f, 2, 41, f->track(0), 0); // inserted later: the one in effect
        QCOMPARE(f->channel(2)->progAtTick(0), 41);
        QCOMPARE(f->channel(2)->progAtTick(5000), 41);
        QCOMPARE(prerollProgram(f, 2, 480), 41); // playback from the middle

        // Program changes at a later tick still take over from there on.
        addPc(f, 2, 42, f->track(1), 1000);
        QCOMPARE(f->channel(2)->progAtTick(999), 41);
        QCOMPARE(f->channel(2)->progAtTick(1000), 42);
        QCOMPARE(prerollProgram(f, 2, 1200), 42);
        delete f;
    }

    void sameTickPrograms_undoOfAValueChangeKeepsTheOneInEffect() {
        // Undo/redo restored an edited event by re-inserting it, which put it
        // first among the events of its tick - the older program change won.
        MidiFile *f = makeFile("Violin", 2);
        addNote(f, 2, f->track(1), 60, 0, 100);
        addPc(f, 2, 40, f->track(1), 0);
        addPc(f, 2, 41, f->track(0), 0); // inserted later: the one in effect
        ProgChangeEvent *older = nullptr;
        for (MidiEvent *ev : f->channel(2)->eventMap()->values(0)) {
            auto *pc = dynamic_cast<ProgChangeEvent *>(ev);
            if (pc && pc->program() == 40) older = pc;
        }
        QVERIFY(older);

        f->protocol()->startNewAction("edit program");
        older->setProgram(44); // the event list edits a program like this
        f->protocol()->endAction();
        QCOMPARE(f->channel(2)->progAtTick(0), 41);

        f->protocol()->undo();
        QCOMPARE(older->program(), 40);
        QCOMPARE(f->channel(2)->progAtTick(0), 41);
        QCOMPARE(f->channel(2)->eventMap()->count(0, older), 1);

        f->protocol()->redo();
        QCOMPARE(older->program(), 44);
        QCOMPARE(f->channel(2)->progAtTick(0), 41);
        QCOMPARE(prerollProgram(f, 2, 480), 41);
        delete f;
    }

    void musicXmlExport_partTakesTheInstrumentOfItsChannel() {
        // After Rebuild every track owns a program change for every channel.
        // The exported part must take the instrument of the channel its notes
        // play on - not the first program change the track owns, which made
        // every part of a fixed file the same instrument.
        MidiFile *f = makeFile("Harp", 1);
        addNote(f, 1, f->track(1), 60, 0, 400);
        const int fluteIdx = addNoteTrack(f, "Flute", 2);
        runTier(f, 2);
        const score::ScoreInput in = score::extractInput(f);
        QCOMPARE(in.parts.size(), 2);
        for (const score::RawPart &p : in.parts) {
            const bool flute = (p.name == QStringLiteral("Flute"));
            QCOMPARE(p.program, flute ? 73 : 46);
            MidiTrack *track = f->track(flute ? fluteIdx : 1);
            QCOMPARE(p.channel, track->assignedChannel());
        }
        delete f;
    }

    void instrumentDialog_setsEveryTickZeroProgram() {
        // After Rebuild every track carries the channel's program change.
        MidiFile *f = makeFile("ElectricGuitarClean", 1);
        addNote(f, 1, f->track(1), 60, 0, 400);
        addNote(f, 1, f->track(1), 62, 480, 900);
        addNoteTrack(f, "Violin", 2);
        runTier(f, 2);
        QCOMPARE(tickZeroPrograms(f, 2), (QList<int>{40, 40, 40}));

        setInstrument(f, 2, 41, false); // Violin channel -> Viola
        QCOMPARE(tickZeroPrograms(f, 2), (QList<int>{41, 41, 41}));
        QCOMPARE(f->channel(2)->progAtTick(0), 41);
        QCOMPARE(prerollProgram(f, 2, 480), 41);
        MidiFile *g = saveReload(f);
        QVERIFY(g);
        QCOMPARE(g->channel(2)->progAtTick(0), 41);
        delete g;

        // "Remove other Program Change Events" leaves exactly one.
        setInstrument(f, 1, 29, true);
        QCOMPARE(allPcs(f, 1), (QList<QPair<int, int>>{qMakePair(0, 29)}));

        f->protocol()->undo();
        QCOMPARE(tickZeroPrograms(f, 1), (QList<int>{27, 27, 27}));
        f->protocol()->undo();
        QCOMPARE(tickZeroPrograms(f, 2), (QList<int>{40, 40, 40}));
        delete f;
    }

    void tier3_keepsGuitarProgramChosenInTheDialog() {
        // Rebuild, then the user makes the guitar channel Overdriven: Preserve
        // takes the channel's program as the truth instead of reverting it,
        // and names the track after it.
        MidiFile *f = makeFile("ElectricGuitarClean", 1);
        addNote(f, 1, f->track(1), 60, 0, 400);
        runTier(f, 2);
        setInstrument(f, 1, 29, false);

        runTier(f, 3);
        QCOMPARE(f->channel(1)->progAtTick(0), 29);
        QCOMPARE(prerollProgram(f, 1, 200), 29);
        QCOMPARE(f->track(1)->name(), QString("ElectricGuitarOverdriven"));
        delete f;
    }

    // ---- CF-04: the loader assigns a track the channel of its notes ---------

    void loader_assignsTrackToItsNoteChannel() {
        // A guitar track with one note next to four drum tracks: after Rebuild
        // every track carries four program changes on channel 9 and one on its
        // own channel, which used to decide the assignment on the next load.
        MidiFile *f = makeFile("ElectricGuitarClean", 1);
        addNote(f, 1, f->track(1), 60, 480, 900);
        for (const QString &drum : {QStringLiteral("Bass Drum"), QStringLiteral("Snare Drum"),
                                    QStringLiteral("Cymbal"), QStringLiteral("Bongo")})
            addNoteTrack(f, drum, 9);
        runTier(f, 2);

        MidiFile *g = saveReload(f);
        QVERIFY(g);
        QCOMPARE(g->track(1)->assignedChannel(), 1);
        for (int t = 2; t <= 5; ++t) QCOMPARE(g->track(t)->assignedChannel(), 9);

        QJsonObject r = runTier(g, 0);
        QCOMPARE(r["tier"].toInt(), 3);
        QCOMPARE(g->track(1)->assignedChannel(), 1);
        QCOMPARE(g->channel(1)->progAtTick(0), 27);
        delete g;
        delete f;
    }

    // ---- CF-05: Rebuild keeps channel 9 for percussion ----------------------

    void tier2_neverPutsAReservedGuitarVariantOnChannel9() {
        const QStringList octet = {"Piano", "Harp", "Flute", "Oboe", "Clarinet", "Trumpet", "Violin"};
        MidiFile *f = makeFile(octet.first(), 1);
        addNote(f, 1, f->track(1), 60, 0, 100);
        for (int i = 1; i < octet.size(); ++i) addNoteTrack(f, octet.at(i), i + 1);
        addNoteTrack(f, "ElectricGuitarClean", 8); // tracks 0..8 use channels 0..8

        QJsonObject r = runTier(f, 2);
        QVERIFY2(r["success"].toBool(), qPrintable(r["error"].toString()));
        QList<int> reserved;
        for (const auto &v : r["reservedGuitarChannels"].toArray())
            reserved << v.toObject()["channel"].toInt();
        QCOMPARE(reserved, (QList<int>{10, 11, 12, 13}));
        QVERIFY(allPcs(f, 9).isEmpty());
        delete f;
    }

    void tier2_movesAMelodicTrackAtIndex9OffTheDrumChannel() {
        MidiFile *f = makeFile("Piano", 1);
        addNote(f, 1, f->track(1), 60, 0, 100);
        const QStringList more = {"Harp", "Flute", "Oboe", "Clarinet", "Trumpet",
                                  "Violin", "Viola", "Timpani", "Bass Drum"};
        for (int i = 0; i < more.size(); ++i)
            addNoteTrack(f, more.at(i), more.at(i) == QLatin1String("Bass Drum") ? 9 : i + 2);
        QCOMPARE(f->track(9)->name(), QString("Timpani"));
        QCOMPARE(f->track(10)->name(), QString("Bass Drum"));

        QJsonObject r = runTier(f, 2);
        QVERIFY2(r["success"].toBool(), qPrintable(r["error"].toString()));
        QCOMPARE(f->track(9)->assignedChannel(), 10);  // first free channel
        QCOMPARE(f->track(10)->assignedChannel(), 9);
        QCOMPARE(notesOf(f, 9, 10), 1);                // the Timpani notes moved along
        QCOMPARE(notesOf(f, 9, 9), 0);
        QCOMPARE(f->channel(10)->progAtTick(0), 47);
        for (int prog : tickZeroPrograms(f, 9)) QCOMPARE(prog, 117); // drums only
        QCOMPARE(r["channelMap"].toArray().at(9).toObject()["channel"].toInt(), 10);
        delete f;
    }

    // ---- CF-06 / CF-09: guitar notes on another instrument's channel --------

    void tier3_guitarTrackOnAnotherInstrumentsChannel_leavesItAlone() {
        MidiFile *f = makeFile("ElectricGuitarClean", 1);
        addNote(f, 1, f->track(1), 60, 0, 100);
        const int flute = addNoteTrack(f, "Flute", 2);
        addNote(f, 2, f->track(flute), 74, 5000, 5100);
        runTier(f, 2);
        addPc(f, 2, 75, f->track(flute), 3000); // the user's mid-song Flute -> Panpipes
        // A new guitar track created while the Flute's channel was the edit channel.
        const int muted = addNoteTrack(f, "ElectricGuitarMuted", 2);
        addNote(f, 2, f->track(muted), 50, 1000, 1100);
        const auto flutePcs = allPcs(f, 2);

        const QJsonObject a = FFXIVChannelFixer::analyzeFile(f);
        QCOMPARE(a["guitarTracksWithoutProgram"].toArray().size(), 0);
        const QJsonArray shared = a["guitarTracksOnSharedChannel"].toArray();
        QCOMPARE(shared.size(), 1);
        QCOMPARE(shared.first().toObject()["index"].toInt(), muted);
        QCOMPARE(shared.first().toObject()["channel"].toInt(), 2);
        QCOMPARE(shared.first().toObject()["sharedWith"].toString(), QString("Flute"));

        QJsonObject r = runTier(f, 0);
        QCOMPARE(r["tier"].toInt(), 3);
        QCOMPARE(r["guitarProgramFallbacks"].toInt(), 0);
        QCOMPARE(allPcs(f, 2), flutePcs); // the Flute keeps its channel as it was
        const QJsonArray off = r["guitarNotesOnOtherChannels"].toArray();
        QCOMPARE(off.size(), 1);
        QCOMPARE(off.first().toObject()["track"].toInt(), muted);
        QCOMPARE(off.first().toObject()["channel"].toInt(), 2);
        QCOMPARE(off.first().toObject()["notes"].toInt(), 2);
        QCOMPARE(off.first().toObject()["sharedWith"].toString(), QString("Flute"));
        delete f;
    }

    void tier3_reportsGuitarNotesOnANonGuitarChannel() {
        MidiFile *f = makeFile("ElectricGuitarClean", 1);
        addNote(f, 1, f->track(1), 60, 0, 100);
        addNoteTrack(f, "Flute", 2);
        runTier(f, 2);
        addNote(f, 2, f->track(1), 61, 2000, 2100); // one guitar note on the Flute's channel

        QJsonObject r = runTier(f, 3);
        QCOMPARE(pcCountAt(f, 2, 2000), 0); // no switch into the Flute's channel
        const QJsonArray off = r["guitarNotesOnOtherChannels"].toArray();
        QCOMPARE(off.size(), 1);
        const QJsonObject e = off.first().toObject();
        QCOMPARE(e["track"].toInt(), 1);
        QCOMPARE(e["trackName"].toString(), QString("ElectricGuitarClean"));
        QCOMPARE(e["channel"].toInt(), 2);
        QCOMPARE(e["notes"].toInt(), 1);
        QCOMPARE(e["sharedWith"].toString(), QString("Flute"));
        delete f;
    }

    // ---- CF-07: the dialog pre-selects the mode fixChannels() runs ----------

    void analyzeFile_autoDetectedTierIsTheFixersTier() {
        // A guitar program only in the middle of the song: not set up yet.
        MidiFile *f = makeFile("ElectricGuitarClean", 1);
        addNote(f, 1, f->track(1), 60, 480, 900);
        addPc(f, 1, 27, f->track(1), 480);
        QCOMPARE(FFXIVChannelFixer::analyzeFile(f)["autoDetectedTier"].toInt(), 2);
        QCOMPARE(FFXIVChannelFixer::autoTier(f), 2);
        QCOMPARE(runTier(f, 0)["tier"].toInt(), 2);

        // Guitar notes switching between two guitar channels, no programs yet.
        MidiFile *g = makeFile("ElectricGuitarClean", 2);
        addNote(g, 2, g->track(1), 60, 0, 100);
        addNoteTrack(g, "ElectricGuitarOverdriven", 3);
        addNote(g, 3, g->track(1), 64, 200, 300);
        QCOMPARE(FFXIVChannelFixer::analyzeFile(g)["autoDetectedTier"].toInt(), 3);
        QCOMPARE(FFXIVChannelFixer::autoTier(g), 3);
        QCOMPARE(runTier(g, 0)["tier"].toInt(), 3);
        delete f;
        delete g;
    }

    // ---- CF-08: program changes before the notes of their tick --------------

    void save_writesProgramChangesBeforeTheirNotes() {
        // Notes first, program changes added afterwards - the order the fixer
        // produces for the tick-0 programs and the guitar switches.
        MidiFile *f = makeFile("ElectricGuitarClean", 1);
        addNote(f, 1, f->track(1), 60, 0, 400);
        addPc(f, 1, 27, f->track(1), 0);
        addNote(f, 3, f->track(1), 64, 960, 1400);
        addPc(f, 3, 29, f->track(1), 960);

        QString path;
        MidiFile *g = saveReload(f, &path);
        QVERIFY(g);
        QCOMPARE(rawChannelMessages(path, 1, 0), (QStringList{"PC(ch1,p27)", "NoteOn(ch1)"}));
        QCOMPARE(rawChannelMessages(path, 1, 960), (QStringList{"PC(ch3,p29)", "NoteOn(ch3)"}));

        // Loaded and saved again the order holds.
        QString path2;
        MidiFile *h = saveReload(g, &path2);
        QVERIFY(h);
        QCOMPARE(rawChannelMessages(path2, 1, 0), (QStringList{"PC(ch1,p27)", "NoteOn(ch1)"}));
        QCOMPARE(rawChannelMessages(path2, 1, 960), (QStringList{"PC(ch3,p29)", "NoteOn(ch3)"}));
        QFile::remove(path);
        QFile::remove(path2);
        delete h;
        delete g;
        delete f;
    }

    void programChangesBeforeNotes_keepsEverythingElseInOrder() {
        MidiFile *f = makeFile("Piano", 1);
        MidiTrack *t = f->track(1);
        auto place = [&](MidiEvent *ev, int tick) {
            ev->setFile(f);
            ev->setMidiTime(tick, false);
            return ev;
        };
        MidiEvent *on = place(new NoteOnEvent(60, 100, 1, t), 0);
        MidiEvent *off = place(new OffEvent(1, 127 - 60, t), 0);   // zero-length note
        MidiEvent *bank = place(new ControlChangeEvent(1, 0, 5, t), 0);
        MidiEvent *prg = place(new ProgChangeEvent(1, 29, t), 0);
        MidiEvent *other = place(new NoteOnEvent(62, 100, 2, t), 0); // other channel
        MidiEvent *later = place(new NoteOnEvent(64, 100, 1, t), 5); // other tick
        QCOMPARE(static_cast<OffEvent *>(off)->onEvent(), static_cast<OnEvent *>(on));

        QList<MidiEvent *> events{on, off, bank, prg, other, later};
        MidiFile::programChangesBeforeNotes(events);
        QCOMPARE(events, (QList<MidiEvent *>{bank, prg, on, off, other, later}));

        // Nothing to do without a program change behind a note of its channel.
        QList<MidiEvent *> untouched{prg, on, off, later};
        MidiFile::programChangesBeforeNotes(untouched);
        QCOMPARE(untouched, (QList<MidiEvent *>{prg, on, off, later}));
        delete f;
    }

    // ---- CF-10: Preserve keeps a percussion track's channel -----------------

    void tier3_keepsPercussionTracksChannel() {
        MidiFile *f = makeFile("ElectricGuitarClean", 1);
        addNote(f, 1, f->track(1), 60, 0, 100);
        runTier(f, 2);
        const int cymbal = addNoteTrack(f, "Cymbal", 7); // drawn on channel 7

        QJsonObject r = runTier(f, 3);
        QCOMPARE(f->track(cymbal)->assignedChannel(), 7);
        QCOMPARE(notesOf(f, cymbal, 7), 1);
        QCOMPARE(r["channelMap"].toArray().at(cymbal).toObject()["channel"].toInt(), 7);
        delete f;
    }

    // ---- 2.5.1: a non-guitar track on a guitar channel (resync) -------------

    void tier3Resync_guitarTrackRenamedToCello_getsAChannelOfItsOwn() {
        // An Overdriven guitar with a switch to Clean next to a PowerChords
        // guitar, set up by Rebuild and Preserve. Then the user renames the
        // Overdriven track to Cello.
        MidiFile *f = makeFile("ElectricGuitarOverdriven", 1);
        addNote(f, 1, f->track(1), 60, 0, 400);
        const int power = addNoteTrack(f, "ElectricGuitarPowerChords", 2);
        addNote(f, 2, f->track(power), 55, 480, 900);
        QCOMPARE(runTier(f, 0)["tier"].toInt(), 2);
        const int od = f->track(1)->assignedChannel();
        const int pcCh = f->track(power)->assignedChannel();
        const int clean = channelWithProgram(f, 27);
        QVERIFY(od >= 0 && pcCh >= 0 && clean >= 0);
        addNote(f, clean, f->track(1), 62, 960, 1400); // switch to Clean
        addNote(f, od, f->track(1), 64, 1440, 1800);    // and back
        runTier(f, 3);

        // What the guitars own before the rename.
        QHash<int, QList<int>> guitarPrograms;
        for (int ch = 0; ch < 16; ++ch) {
            const int p = f->channel(ch)->progAtTick(0);
            if (p >= 27 && p <= 31) guitarPrograms.insert(ch, tickZeroPrograms(f, ch));
        }
        QCOMPARE(guitarPrograms.size(), 5);
        QHash<int, int> powerNotes;
        for (int ch = 0; ch < 16; ++ch) powerNotes.insert(ch, notesOf(f, power, ch));

        f->track(1)->setName(QStringLiteral("Cello"));
        QJsonObject r = runTier3(f, true);
        QVERIFY(r["success"].toBool());
        QCOMPARE(r["tier"].toInt(), 3);

        const QJsonArray moved = r["nonGuitarNotesMoved"].toArray();
        QCOMPARE(moved.size(), 1);
        const QJsonObject m = moved.first().toObject();
        const int cello = m["channel"].toInt();
        QCOMPARE(m["track"].toInt(), 1);
        QCOMPARE(m["fromChannel"].toInt(), od);
        QCOMPARE(m["notes"].toInt(), 3);
        QVERIFY(cello != 9);
        QVERIFY(!guitarPrograms.contains(cello));

        // The Cello plays on its own channel with its own program ...
        QCOMPARE(f->track(1)->assignedChannel(), cello);
        QCOMPARE(notesOf(f, 1, cello), 3);
        QCOMPARE(notesOf(f, 1, od), 0);
        QCOMPARE(notesOf(f, 1, clean), 0);
        QCOMPARE(tickZeroPrograms(f, cello), QList<int>{42});
        QCOMPARE(f->channel(cello)->progAtTick(1500), 42);

        // ... and the guitars keep every channel and program they had.
        for (auto it = guitarPrograms.constBegin(); it != guitarPrograms.constEnd(); ++it)
            QCOMPARE(tickZeroPrograms(f, it.key()), it.value());
        for (int ch = 0; ch < 16; ++ch) QCOMPARE(notesOf(f, power, ch), powerNotes.value(ch));
        QCOMPARE(f->track(power)->assignedChannel(), pcCh);
        QCOMPARE(f->track(power)->name(), QString("ElectricGuitarPowerChords"));
        QCOMPARE(f->channel(od)->progAtTick(1500), 29); // no Cello switch left behind
        QCOMPARE(f->channel(clean)->progAtTick(1000), 27);

        // A second run changes nothing.
        const auto after1 = pcFingerprint(f);
        QJsonObject r2 = runTier3(f, true);
        QVERIFY(!r2.contains("nonGuitarNotesMoved"));
        QCOMPARE(r2["resyncedNonGuitarChannels"].toInt(), 0);
        QCOMPARE(pcFingerprint(f), after1);

        // One undo step restores the guitar channel layout of the rename.
        f->protocol()->undo(); // the empty second run
        f->protocol()->undo(); // the move
        QCOMPARE(f->track(1)->assignedChannel(), od);
        QCOMPARE(notesOf(f, 1, od), 2);
        QCOMPARE(notesOf(f, 1, clean), 1);
        QCOMPARE(notesOf(f, 1, cello), 0);
        QVERIFY(tickZeroPrograms(f, cello).isEmpty());
        delete f;
    }

    // A guitar track that has no notes on its channel yet (just added and
    // pinned there) still owns it: the Cello must not take that channel, or
    // the notes drawn on the guitar next would sound like the Cello.
    void tier3Resync_idleGuitarTracksChannelIsNotFree() {
        MidiFile *f = makeFile("ElectricGuitarOverdriven", 1);
        addNote(f, 1, f->track(1), 60, 0, 400);
        const int power = addNoteTrack(f, "ElectricGuitarPowerChords", 2);
        addNote(f, 2, f->track(power), 55, 480, 900);
        runTier(f, 2);
        runTier(f, 3);
        const int od = f->track(1)->assignedChannel();

        // The channel the resync would pick: the first one that no track is
        // pinned to, that is no guitar channel and not 9, and holds no notes.
        QSet<int> taken;
        for (int t = 0; t < f->numTracks(); ++t) taken.insert(f->track(t)->assignedChannel());
        int idleCh = -1;
        for (int ch = 0; ch < 16 && idleCh < 0; ++ch) {
            const int p = f->channel(ch)->progAtTick(0);
            if (ch == 9 || taken.contains(ch) || (p >= 27 && p <= 31)) continue;
            bool notes = false;
            for (MidiEvent *ev : f->channel(ch)->eventMap()->values())
                if (dynamic_cast<NoteOnEvent *>(ev)) notes = true;
            if (!notes) idleCh = ch;
        }
        QVERIFY(idleCh >= 0);
        f->protocol()->startNewAction("setup-track");
        f->addTrack();
        f->protocol()->endAction();
        const int idle = f->numTracks() - 1;
        f->track(idle)->setName(QStringLiteral("ElectricGuitarClean"));
        f->track(idle)->assignChannel(idleCh);

        f->track(1)->setName(QStringLiteral("Cello"));
        QJsonObject r = runTier3(f, true);
        QVERIFY(r["success"].toBool());
        const QJsonArray moved = r["nonGuitarNotesMoved"].toArray();
        QCOMPARE(moved.size(), 1);
        const int cello = moved.first().toObject()["channel"].toInt();
        QVERIFY(cello != idleCh);
        QCOMPARE(f->track(1)->assignedChannel(), cello);
        QCOMPARE(notesOf(f, 1, od), 0);
        QCOMPARE(f->track(idle)->assignedChannel(), idleCh);
        QVERIFY(!tickZeroPrograms(f, idleCh).contains(42));
        delete f;
    }

    void tier3WithoutResync_nonGuitarTrackOnGuitarChannelStays() {
        MidiFile *f = makeFile("ElectricGuitarOverdriven", 1);
        addNote(f, 1, f->track(1), 60, 0, 400);
        addNoteTrack(f, "ElectricGuitarPowerChords", 2);
        runTier(f, 2);
        const int od = f->track(1)->assignedChannel();
        f->track(1)->setName(QStringLiteral("Cello"));

        QJsonObject r = runTier3(f, false);
        QVERIFY(!r.contains("nonGuitarNotesMoved"));
        QCOMPARE(f->track(1)->assignedChannel(), od);
        QCOMPARE(notesOf(f, 1, od), 1);
        delete f;
    }

    void tier3Resync_noFreeChannel_reportsAndMovesNothing() {
        MidiFile *f = makeFile("ElectricGuitarOverdriven", 1);
        addNote(f, 1, f->track(1), 60, 0, 400);
        addNoteTrack(f, "ElectricGuitarPowerChords", 2);
        runTier(f, 2);
        const int od = f->track(1)->assignedChannel();
        // Every channel that is no guitar channel and not 9 gets a performer.
        QSet<int> taken;
        for (int t = 0; t < f->numTracks(); ++t) taken.insert(f->track(t)->assignedChannel());
        for (int ch = 0; ch < 16; ++ch) {
            const int p = f->channel(ch)->progAtTick(0);
            if (ch == 9 || taken.contains(ch) || (p >= 27 && p <= 31)) continue;
            addNoteTrack(f, QStringLiteral("Flute"), ch);
        }
        f->track(1)->setName(QStringLiteral("Cello"));

        QJsonObject r = runTier3(f, true);
        QVERIFY(r["success"].toBool());
        QVERIFY(!r.contains("nonGuitarNotesMoved"));
        const QJsonArray none = r["nonGuitarTracksWithoutFreeChannel"].toArray();
        QCOMPARE(none.size(), 1);
        QCOMPARE(none.first().toObject()["track"].toInt(), 1);
        QCOMPARE(none.first().toObject()["channel"].toInt(), od);
        QCOMPARE(f->track(1)->assignedChannel(), od);
        QCOMPARE(notesOf(f, 1, od), 1);
        QCOMPARE(f->channel(od)->progAtTick(0), 29); // the guitar channel stays
        delete f;
    }

    void tier3Resync_strayNotesOnAGuitarChannel_returnToTheTracksChannel() {
        MidiFile *f = makeFile("ElectricGuitarClean", 1);
        addNote(f, 1, f->track(1), 60, 0, 400);
        const int flute = addNoteTrack(f, "Flute", 2);
        runTier(f, 2);
        const int fluteCh = f->track(flute)->assignedChannel();
        const int muted = channelWithProgram(f, 28);
        QVERIFY(muted >= 0);
        addNote(f, muted, f->track(flute), 72, 2000, 2100); // drawn on the wrong channel

        QJsonObject r = runTier3(f, true);
        const QJsonArray moved = r["nonGuitarNotesMoved"].toArray();
        QCOMPARE(moved.size(), 1);
        QCOMPARE(moved.first().toObject()["fromChannel"].toInt(), fluteCh);
        QCOMPARE(moved.first().toObject()["channel"].toInt(), fluteCh);
        QCOMPARE(moved.first().toObject()["notes"].toInt(), 1);
        QCOMPARE(f->track(flute)->assignedChannel(), fluteCh);
        QCOMPARE(notesOf(f, flute, fluteCh), 2);
        QCOMPARE(notesOf(f, flute, muted), 0);
        QCOMPARE(f->channel(muted)->progAtTick(0), 28);
        delete f;
    }

    // ---- 2.5.2: moving a track's events to another channel ------------------

    // A file set up by Rebuild holds the guitar channels' programs in every
    // track, and after a Preserve re-sync a non-guitar channel's one program
    // change sits in its own track. Moving a whole track to the Distortion
    // channel (Select All + "Move events to channel", or "Move Track Events to
    // Channel") took them all along: the target got every program at tick 0 -
    // Harmonics ended up in effect - and the track's own channel fell back to
    // piano, so the next Fix X|V Channels run made the guitar a Harmonics.
    // Program changes stay on their channel now; notes and their off events
    // move.
    void moveEventsToChannel_programChangesStayOnTheirChannel() {
        MidiFile *f = makeFile("Oboe", 1);
        addNote(f, 1, f->track(1), 72, 0, 400);
        const int power = addNoteTrack(f, "ElectricGuitarPowerChords", 2);
        addNote(f, 2, f->track(power), 55, 480, 900);
        const int bass = addNoteTrack(f, "Double Bass", 3);
        addNote(f, 3, f->track(bass), 40, 960, 1400);
        QCOMPARE(runTier(f, 2)["tier"].toInt(), 2);
        QVERIFY(runTier3(f, true)["success"].toBool());
        const int bassCh = f->track(bass)->assignedChannel();
        const int powerCh = f->track(power)->assignedChannel();
        QCOMPARE(pcCountAt(f, bassCh, 0), 1); // the Contrabass, in the bass track
        QCOMPARE(f->channel(bassCh)->progAtTick(0), 43);
        QCOMPARE(f->channel(powerCh)->progAtTick(0), 30);
        int harmonicsChannels = 0;
        for (int ch = 0; ch < 16; ++ch)
            if (ch != 9 && f->channel(ch)->progAtTick(0) == 31) ++harmonicsChannels;

        // What Select All picks up with only the bass track visible: every
        // event of the track, the program copies of all channels included.
        QList<MidiEvent *> events;
        int bassPcsElsewhere = 0;
        NoteOnEvent *bassNote = nullptr;
        for (int ch = 0; ch < 16; ++ch) {
            for (MidiEvent *ev : f->channel(ch)->eventMap()->values()) {
                if (ev->track() != f->track(bass) || dynamic_cast<OffEvent *>(ev)) continue;
                events.append(ev);
                if (dynamic_cast<ProgChangeEvent *>(ev) && ch != powerCh) ++bassPcsElsewhere;
                if (auto *on = dynamic_cast<NoteOnEvent *>(ev)) bassNote = on;
            }
        }
        QVERIFY(bassPcsElsewhere >= 3);
        const int bassNotes = notesOf(f, bass, bassCh);
        QCOMPARE(bassNotes, 2);
        QVERIFY(bassNote && bassNote->offEvent());
        QList<QList<QPair<int, int>>> pcsBefore;
        for (int ch = 0; ch < 16; ++ch) pcsBefore.append(allPcs(f, ch));

        f->protocol()->startNewAction("move");
        QCOMPARE(f->moveEventsToChannel(events, powerCh), bassPcsElsewhere);
        f->protocol()->endAction();

        QCOMPARE(notesOf(f, bass, powerCh), bassNotes);
        QCOMPARE(notesOf(f, bass, bassCh), 0);
        QCOMPARE(bassNote->channel(), powerCh);
        QCOMPARE(bassNote->offEvent()->channel(), powerCh);
        QVERIFY(f->channel(powerCh)->eventMap()->values(1400).contains(bassNote->offEvent()));
        for (int ch = 0; ch < 16; ++ch) QCOMPARE(allPcs(f, ch), pcsBefore.at(ch));
        QCOMPARE(f->channel(bassCh)->progAtTick(0), 43);
        QCOMPARE(f->channel(powerCh)->progAtTick(0), 30);

        // One undo puts the note back.
        f->protocol()->undo();
        QCOMPARE(notesOf(f, bass, bassCh), bassNotes);
        QCOMPARE(notesOf(f, bass, powerCh), 0);
        QCOMPARE(bassNote->channel(), bassCh);
        QCOMPARE(bassNote->offEvent()->channel(), bassCh);
        for (int ch = 0; ch < 16; ++ch) QCOMPARE(allPcs(f, ch), pcsBefore.at(ch));

        // Moved again and renamed, Preserve keeps the Distortion guitar.
        f->protocol()->redo();
        f->track(bass)->setName(QStringLiteral("ElectricGuitarPowerChords"));
        QVERIFY(runTier3(f, false)["success"].toBool());
        QCOMPARE(f->track(bass)->name(), QString("ElectricGuitarPowerChords"));
        QCOMPARE(f->channel(powerCh)->progAtTick(0), 30);
        QCOMPARE(notesOf(f, bass, powerCh), bassNotes);
        int harmonicsAfter = 0;
        for (int ch = 0; ch < 16; ++ch)
            if (ch != 9 && f->channel(ch)->progAtTick(0) == 31) ++harmonicsAfter;
        QCOMPARE(harmonicsAfter, harmonicsChannels);
        delete f;
    }

    // Everything Select All picks up of one track: its events on 0-15 without
    // the off events (they travel with their notes).
    static QList<MidiEvent *> trackEvents(MidiFile *f, int track) {
        QList<MidiEvent *> out;
        for (int ch = 0; ch < 16; ++ch) {
            for (MidiEvent *ev : f->channel(ch)->eventMap()->values()) {
                if (ev->track() == f->track(track) && !dynamic_cast<OffEvent *>(ev)) out.append(ev);
            }
        }
        return out;
    }

    // Where a pasted event goes (Paste options): -1 keeps its channel, -2
    // ("Same as selected") is the edit channel, 0-15 that channel - and a meta
    // event never leaves 16-18, where the tempo map and the meter look.
    void pasteTargetChannel_routesMidiChannelsOnly() {
        QCOMPARE(MidiFile::pasteTargetChannel(5, -1, 3), 5);
        QCOMPARE(MidiFile::pasteTargetChannel(5, 8, 3), 8);
        QCOMPARE(MidiFile::pasteTargetChannel(5, -2, 3), 3);
        QCOMPARE(MidiFile::pasteTargetChannel(16, 4, 3), 16);
        QCOMPARE(MidiFile::pasteTargetChannel(17, 8, 3), 17);
        QCOMPARE(MidiFile::pasteTargetChannel(18, -2, 3), 18);
    }

    // Copy to Channel, Paste to channel N, "Same as selected" and Paste
    // Special's current edit target all ask isForeignProgramChange about every
    // event (pinned in test_shutdown_guards). Of a Select All on a track after
    // Rebuild and a re-sync, every note comes along and only a program change
    // of the target channel itself - with "Keep channel" every program change.
    void copyAndPasteOntoAChannel_leaveTheOtherChannelsProgramsOut() {
        MidiFile *f = makeFile("Oboe", 1);
        addNote(f, 1, f->track(1), 72, 0, 400);
        const int power = addNoteTrack(f, "ElectricGuitarPowerChords", 2);
        addNote(f, 2, f->track(power), 55, 480, 900);
        const int bass = addNoteTrack(f, "Double Bass", 3);
        addNote(f, 3, f->track(bass), 40, 960, 1400);
        QCOMPARE(runTier(f, 2)["tier"].toInt(), 2);
        QVERIFY(runTier3(f, true)["success"].toBool());
        const int powerCh = f->track(power)->assignedChannel();
        const QList<MidiEvent *> events = trackEvents(f, bass);
        int notes = 0, programs = 0, programsOnTarget = 0;
        for (MidiEvent *ev : events) {
            if (dynamic_cast<NoteOnEvent *>(ev)) ++notes;
            if (dynamic_cast<ProgChangeEvent *>(ev)) {
                ++programs;
                if (ev->channel() == powerCh) ++programsOnTarget;
            }
        }
        QCOMPARE(notes, 2);
        QVERIFY(programs - programsOnTarget >= 3);

        struct Mode { const char *name; int pasteChannel; bool copy; };
        const Mode modes[] = {
            {"Copy to Channel", -1, true},
            {"Paste to channel N", powerCh, false},
            {"Same as selected / current edit target", -2, false},
            {"Keep channel", -1, false},
        };
        for (const Mode &mode : modes) {
            int keptNotes = 0, keptPrograms = 0;
            for (MidiEvent *ev : events) {
                const int target = mode.copy
                    ? powerCh
                    : MidiFile::pasteTargetChannel(ev->channel(), mode.pasteChannel, powerCh);
                if (MidiFile::isForeignProgramChange(ev, target)) {
                    QVERIFY2(target != ev->channel(), mode.name);
                    continue;
                }
                if (dynamic_cast<NoteOnEvent *>(ev)) ++keptNotes;
                if (dynamic_cast<ProgChangeEvent *>(ev)) {
                    ++keptPrograms;
                    QVERIFY2(target == ev->channel(), mode.name); // never re-channelled
                }
            }
            QVERIFY2(keptNotes == notes, mode.name);
            const bool keep = !mode.copy && mode.pasteChannel == -1;
            QVERIFY2(keptPrograms == (keep ? programs : programsOnTarget), mode.name);
        }

        // Notes and meta events are never "foreign program changes".
        auto *tempo = new TempoChangeEvent(17, 500000, f->track(0));
        QVERIFY(!MidiFile::isForeignProgramChange(tempo, powerCh));
        delete tempo;
        delete f;
    }

    // import_tracks_from_document: a track imported from a Rebuild file brings
    // the program change of a channel only when it plays notes there - a
    // guitar that switches keeps both its channels' programs.
    void importKeepsOnlyTheProgramsOfThePlayedChannels() {
        MidiFile *f = makeFile("ElectricGuitarOverdriven", 1);
        addNote(f, 1, f->track(1), 60, 0, 400);
        const int bass = addNoteTrack(f, "Double Bass", 2);
        addNote(f, 2, f->track(bass), 40, 960, 1400);
        QCOMPARE(runTier(f, 2)["tier"].toInt(), 2);
        const int od = f->track(1)->assignedChannel();
        const int clean = channelWithProgram(f, 27);
        const int bassCh = f->track(bass)->assignedChannel();
        QVERIFY(od >= 0 && clean >= 0 && clean != od);
        addNote(f, clean, f->track(1), 62, 1440, 1800); // a switch to Clean

        auto check = [&](int track, const QSet<int> &played) {
            const QList<MidiEvent *> events = trackEvents(f, track);
            int programs = 0, programsPlayed = 0, notes = 0;
            for (MidiEvent *ev : events) {
                if (dynamic_cast<NoteOnEvent *>(ev)) ++notes;
                if (dynamic_cast<ProgChangeEvent *>(ev)) {
                    ++programs;
                    if (played.contains(ev->channel())) ++programsPlayed;
                }
            }
            QVERIFY(programs > programsPlayed);
            int leftOut = -1;
            const QList<MidiEvent *> kept =
                MidiFile::withoutProgramsOfUnplayedChannels(events, &leftOut);
            QCOMPARE(leftOut, programs - programsPlayed);
            int keptNotes = 0, keptPrograms = 0;
            for (MidiEvent *ev : kept) {
                if (dynamic_cast<NoteOnEvent *>(ev)) ++keptNotes;
                if (dynamic_cast<ProgChangeEvent *>(ev)) {
                    ++keptPrograms;
                    QVERIFY(played.contains(ev->channel()));
                }
            }
            QCOMPARE(keptNotes, notes);
            QCOMPARE(keptPrograms, programsPlayed);
        };
        check(bass, {bassCh});
        check(1, {od, clean});
        delete f;
    }

    // ---- 2.5.1: events FFXIV ignores are removed in both modes ---------------

    void systemResetSysEx_recognised() {
        auto hex = [](const char *h) { return QByteArray::fromHex(h); };
        QVERIFY(FFXIVChannelFixer::isSystemResetSysEx(hex("7e7f0901")));      // GM On
        QVERIFY(FFXIVChannelFixer::isSystemResetSysEx(hex("7e100903")));      // GM2 On
        QVERIFY(FFXIVChannelFixer::isSystemResetSysEx(hex("4110421240007f0041"))); // GS Reset
        QVERIFY(FFXIVChannelFixer::isSystemResetSysEx(hex("43104c00007e00")));      // XG On
        QVERIFY(FFXIVChannelFixer::isSystemResetSysEx(hex("43104c00007f00")));      // XG reset
        QVERIFY(!FFXIVChannelFixer::isSystemResetSysEx(hex("41104212400133503c"))); // GS reverb
        QVERIFY(!FFXIVChannelFixer::isSystemResetSysEx(hex("7e7f0902")));     // GM Off
        QVERIFY(!FFXIVChannelFixer::isSystemResetSysEx(QByteArray()));
    }

    void bothModes_removeSysEx_undoBringsItBack() {
        for (int tier : {2, 3}) {
            MidiFile *f = makeFile("ElectricGuitarClean", 1);
            addNote(f, 1, f->track(1), 60, 768, 900);
            addNoteTrack(f, "Flute", 2);
            if (tier == 3) runTier(f, 2);
            auto addSysEx = [&](const char *hex, int tick) {
                auto *sx = new SysExEvent(16, QByteArray::fromHex(hex), f->track(1));
                sx->setFile(f);
                f->channel(16)->insertEvent(sx, tick, false);
            };
            addSysEx("7e7f0901", 1);             // GM System On
            addSysEx("4110421240007f0041", 24);  // GS Reset
            addSysEx("41104212400133503c", 68);  // GS reverb level
            auto sysExCount = [&]() {
                int n = 0;
                QMultiMap<int, MidiEvent *> *map = f->channel(16)->eventMap();
                for (auto it = map->begin(); it != map->end(); ++it)
                    if (dynamic_cast<SysExEvent *>(it.value())) ++n;
                return n;
            };
            const int otherMeta = f->channel(16)->eventMap()->size() - 3;

            const QJsonObject a = FFXIVChannelFixer::analyzeFile(f);
            QCOMPARE(a["sysExCount"].toInt(), 3);
            QCOMPARE(a["systemResetCount"].toInt(), 2);

            QJsonObject r = runTier(f, tier);
            QCOMPARE(r["tier"].toInt(), tier);
            QCOMPARE(r["removedSysEx"].toInt(), 3);
            QCOMPARE(r["removedSystemResets"].toInt(), 2);
            QCOMPARE(sysExCount(), 0);
            QCOMPARE(f->channel(16)->eventMap()->size(), otherMeta); // names stay
            QCOMPARE(f->track(1)->name(), QString("ElectricGuitarClean"));

            f->protocol()->undo();
            QCOMPARE(sysExCount(), 3);
            delete f;
        }
    }

    void preserve_removesControllersAndPitchBend_keepsNotesAndPrograms() {
        MidiFile *f = makeFile("ElectricGuitarClean", 1);
        addNote(f, 1, f->track(1), 60, 0, 400);
        const int flute = addNoteTrack(f, "Flute", 2);
        runTier(f, 2);
        const int fluteCh = f->track(flute)->assignedChannel();
        addPc(f, fluteCh, 75, f->track(flute), 3000); // a deliberate mid-song change stays
        auto add = [&](MidiEvent *ev, int tick) {
            ev->setFile(f);
            f->channel(fluteCh)->insertEvent(ev, tick, false);
        };
        add(new ControlChangeEvent(fluteCh, 0, 1, f->track(flute)), 0);    // bank select
        add(new ControlChangeEvent(fluteCh, 7, 20, f->track(flute)), 100);  // volume
        add(new PitchBendEvent(fluteCh, 9000, f->track(flute)), 200);
        QCOMPARE(FFXIVChannelFixer::analyzeFile(f)["editorOnlyChannelEvents"].toInt(), 3);
        const auto pcsBefore = allPcs(f, fluteCh);

        QJsonObject r = runTier(f, 3);
        QCOMPARE(r["tier"].toInt(), 3);
        QCOMPARE(r["removedExtraEvents"].toInt(), 3);
        int left = 0;
        QMultiMap<int, MidiEvent *> *map = f->channel(fluteCh)->eventMap();
        for (auto it = map->begin(); it != map->end(); ++it)
            if (FFXIVChannelFixer::isEditorOnlyChannelEvent(it.value())) ++left;
        QCOMPARE(left, 0);
        QCOMPARE(notesOf(f, flute, fluteCh), 1);
        QCOMPARE(allPcs(f, fluteCh), pcsBefore);
        QCOMPARE(f->channel(fluteCh)->progAtTick(3100), 75);
        delete f;
    }
};

QTEST_GUILESS_MAIN(TestFfxivFixerResync)
#include "test_ffxiv_fixer_resync.moc"
