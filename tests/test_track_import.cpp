/*
 * test_track_import
 *
 * The shared track import engine (src/midi/TrackImport) - the apply half of
 * the import_tracks_from_document tool, also used by the
 * MidiCreator:
 *
 *  1. Every entry becomes one new track at the end, named and assigned as
 *     given; the return value is the first new track's index.
 *  2. Note-ons arrive with their note-offs re-paired, both moved through
 *     tickMap (scale + offset); a program change comes along on its channel.
 *  3. channelMap re-homes events; the note-off follows its note-on.
 *  4. The whole import is ONE undo step; undo removes tracks and events.
 *  5. Nothing to import (no entries, no document) -> -1 and no undo step;
 *     an entry without events still creates its track.
 *  6. Generated notes (Options::oneNotePerOnset): one note per channel, pitch
 *     and onset; a held note of the document ends at a new onset of its
 *     pitch, a new note at the next one - inside the one undo step.
 *
 * Harness: the REAL MidiFile/MidiChannel/MidiTrack/Protocol/MidiEvent stack;
 * only the GUI periphery is ODR-shimmed, same approach as test_track_order.
 */

#include <QtTest/QtTest>
#include <QObject>
#include <QColor>

#include "../src/midi/MidiChannel.h"
#include "../src/midi/MidiFile.h"
#include "../src/midi/MidiTrack.h"
#include "../src/midi/TrackImport.h"
#include "../src/protocol/Protocol.h"
#include "../src/protocol/ProtocolStep.h"
#include "../src/MidiEvent/MidiEvent.h"
#include "../src/MidiEvent/NoteOnEvent.h"
#include "../src/MidiEvent/OffEvent.h"
#include "../src/MidiEvent/ProgChangeEvent.h"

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

class TestTrackImport : public QObject {
    Q_OBJECT

private:
    struct Source {
        MidiFile *f = nullptr;
        MidiTrack *lead = nullptr;
        QList<MidiEvent *> events; // note-ons + program change
    };

    // Source: track 1 "Lead" on channel 2, program 40 at 0, notes 60 @0-96
    // and 64 @192-288.
    static Source makeSource() {
        Source s;
        s.f = new MidiFile();
        s.lead = s.f->track(1);
        s.lead->setName(QStringLiteral("Lead"));
        s.lead->assignChannel(2);
        auto *program = new ProgChangeEvent(2, 40, s.lead);
        program->setFile(s.f);
        s.f->channel(2)->insertEvent(program, 0, false);
        s.events << program;
        s.events << s.f->channel(2)->insertNote(60, 0, 96, 100, s.lead, false);
        s.events << s.f->channel(2)->insertNote(64, 192, 288, 90, s.lead, false);
        return s;
    }

    static QList<NoteOnEvent *> notesOn(MidiFile *f, int ch) {
        QList<NoteOnEvent *> out;
        QMultiMap<int, MidiEvent *> *map = f->channel(ch)->eventMap();
        for (auto it = map->begin(); it != map->end(); ++it) {
            if (auto *on = dynamic_cast<NoteOnEvent *>(it.value())) out << on;
        }
        return out;
    }

private slots:

    void apply_createsTracksAndMapsTicks() {
        Source src = makeSource();
        MidiFile *dst = new MidiFile();
        const int tracksBefore = dst->numTracks();
        const int stepsBefore = dst->protocol()->stepsBack();

        TrackImport::Track t;
        t.name = QStringLiteral("Lead copy");
        t.assignedChannel = 2;
        t.events = src.events;
        const int first = TrackImport::apply(dst, {t}, QStringLiteral("import"),
                                             [](int tick) { return tick * 2 + 960; });

        QCOMPARE(first, tracksBefore);
        QCOMPARE(dst->numTracks(), tracksBefore + 1);
        MidiTrack *added = dst->track(first);
        QCOMPARE(added->name(), QStringLiteral("Lead copy"));
        QCOMPARE(added->assignedChannel(), 2);
        QCOMPARE(dst->protocol()->stepsBack(), stepsBefore + 1);

        const QList<NoteOnEvent *> notes = notesOn(dst, 2);
        QCOMPARE(notes.size(), 2);
        QCOMPARE(notes[0]->midiTime(), 960);
        QCOMPARE(notes[0]->note(), 60);
        QVERIFY(notes[0]->offEvent());
        QCOMPARE(notes[0]->offEvent()->midiTime(), 960 + 192);
        QCOMPARE(notes[1]->midiTime(), 960 + 384);
        QCOMPARE(notes[1]->offEvent()->midiTime(), 960 + 576);
        for (NoteOnEvent *on : notes) {
            QCOMPARE(on->track(), added);
            QCOMPARE(on->offEvent()->track(), added);
            QVERIFY(on != src.events[1] && on != src.events[2]); // clones, not the originals
        }
        // the program change came along, on its channel, at the mapped tick
        bool programFound = false;
        QMultiMap<int, MidiEvent *> *map = dst->channel(2)->eventMap();
        for (auto it = map->begin(); it != map->end(); ++it) {
            if (auto *pc = dynamic_cast<ProgChangeEvent *>(it.value())) {
                programFound = true;
                QCOMPARE(it.key(), 960);
                QCOMPARE(pc->program(), 40);
            }
        }
        QVERIFY(programFound);
        // the source is untouched
        QCOMPARE(notesOn(src.f, 2).size(), 2);
        QCOMPARE(notesOn(src.f, 2)[0]->midiTime(), 0);
    }

    void apply_isOneUndoStep() {
        Source src = makeSource();
        MidiFile *dst = new MidiFile();
        const int tracksBefore = dst->numTracks();
        TrackImport::Track a;
        a.name = QStringLiteral("A");
        a.assignedChannel = 2;
        a.events = src.events;
        TrackImport::Track b;
        b.name = QStringLiteral("B");
        b.assignedChannel = 7; // empty entry: still a track
        TrackImport::apply(dst, {a, b}, QStringLiteral("import"), [](int tick) { return tick; });
        QCOMPARE(dst->numTracks(), tracksBefore + 2);
        QCOMPARE(dst->track(tracksBefore + 1)->name(), QStringLiteral("B"));
        QCOMPARE(notesOn(dst, 2).size(), 2);

        dst->protocol()->undo(false);
        QCOMPARE(dst->numTracks(), tracksBefore);
        QCOMPARE(notesOn(dst, 2).size(), 0);
        QVERIFY(dst->channel(2)->eventMap()->isEmpty());

        dst->protocol()->redo(false);
        QCOMPARE(dst->numTracks(), tracksBefore + 2);
        QCOMPARE(notesOn(dst, 2).size(), 2);
    }

    void apply_channelMapRehomesNotesWithTheirOffs() {
        Source src = makeSource();
        MidiFile *dst = new MidiFile();
        TrackImport::Track t;
        t.assignedChannel = 5;
        t.events = src.events;
        TrackImport::apply(dst, {t}, QStringLiteral("import"), [](int tick) { return tick; },
                           [](MidiEvent *) { return 5; });
        QVERIFY(dst->channel(2)->eventMap()->isEmpty());
        const QList<NoteOnEvent *> notes = notesOn(dst, 5);
        QCOMPARE(notes.size(), 2);
        for (NoteOnEvent *on : notes) {
            QCOMPARE(on->channel(), 5);
            QVERIFY(on->offEvent());
            QCOMPARE(on->offEvent()->channel(), 5);
        }
    }

    void apply_negativeTicksClampToZero() {
        Source src = makeSource();
        MidiFile *dst = new MidiFile();
        TrackImport::Track t;
        t.assignedChannel = 2;
        t.events = src.events;
        TrackImport::apply(dst, {t}, QStringLiteral("import"), [](int tick) { return tick - 100; });
        const QList<NoteOnEvent *> notes = notesOn(dst, 2);
        QCOMPARE(notes.size(), 2);
        QCOMPARE(notes[0]->midiTime(), 0);
        QCOMPARE(notes[1]->midiTime(), 92);
    }

    void apply_nothingToDo() {
        Source src = makeSource();
        MidiFile *dst = new MidiFile();
        const int tracksBefore = dst->numTracks();
        const int stepsBefore = dst->protocol()->stepsBack();
        QCOMPARE(TrackImport::apply(dst, {}, QStringLiteral("import"), {}), -1);
        TrackImport::Track t;
        t.events = src.events;
        QCOMPARE(TrackImport::apply(nullptr, {t}, QStringLiteral("import"), {}), -1);
        QCOMPARE(dst->numTracks(), tracksBefore);
        QCOMPARE(dst->protocol()->stepsBack(), stepsBefore);
    }

    // An import past the document's end moves the end ONCE, to its last tick:
    // an event inserted past the end moves it by itself, and every such move
    // records a snapshot of the file in the undo step (and lays the editor
    // out anew) - once per note of a continuation at the end of a song.
    // Undo takes the length back with the notes.
    void apply_extendsTheEndOnce() {
        struct Outcome {
            int items = 0;
            int endBefore = 0;
            int endAfter = 0;
            int lastOff = 0;
            int endAfterUndo = 0;
        };
        auto importAtTheEnd = [](int noteCount) {
            Outcome o;
            MidiFile *src = new MidiFile();
            MidiTrack *lead = src->track(1);
            lead->assignChannel(2);
            QList<MidiEvent *> events;
            for (int i = 0; i < noteCount; ++i) {
                events << src->channel(2)->insertNote(60 + i % 12, i * 192, i * 192 + 180, 100, lead, false);
            }
            MidiFile *dst = new MidiFile();
            o.endBefore = dst->endTick();
            const int offset = o.endBefore + 7680; // well past the end
            TrackImport::Track t;
            t.assignedChannel = 2;
            t.events = events;
            TrackImport::apply(dst, {t}, QStringLiteral("import"), [offset](int tick) { return tick + offset; });
            ProtocolStep *step = dst->protocol()->undoStep(dst->protocol()->stepsBack() - 1);
            o.items = step->items();
            o.endAfter = dst->endTick();
            o.lastOff = offset + (noteCount - 1) * 192 + 180;
            dst->protocol()->undo(false);
            o.endAfterUndo = dst->endTick();
            return o;
        };
        const Outcome one = importAtTheEnd(1);
        const Outcome many = importAtTheEnd(24);
        // the same undo records for one note and for 24: no snapshot per note
        QCOMPARE(many.items, one.items);
        QVERIFY(many.endAfter >= many.lastOff);
        QVERIFY(one.endAfter >= one.lastOff);
        QCOMPARE(many.endAfterUndo, many.endBefore);
    }

    // Generated notes (Options::oneNotePerOnset): never two notes of one pitch
    // on one channel at one onset, and never a pitch still sounding when it
    // starts again - the first note-off would cut both.
    void apply_oneNotePerOnset() {
        MidiFile *src = new MidiFile();
        MidiTrack *lead = src->track(1);
        lead->assignChannel(3);
        QList<MidiEvent *> events;
        events << src->channel(3)->insertNote(60, 960, 1100, 90, lead, false);  // the document has a 60 here
        events << src->channel(3)->insertNote(64, 1000, 1100, 90, lead, false); // 64 twice at one onset:
        events << src->channel(3)->insertNote(64, 1000, 1400, 80, lead, false); //   the longer one stays
        events << src->channel(3)->insertNote(67, 1200, 2000, 90, lead, false); // sounds into the next 67
        events << src->channel(3)->insertNote(67, 1500, 1700, 90, lead, false);
        events << src->channel(3)->insertNote(72, 1000, 1300, 90, lead, false); // starts inside a held 72
        events << src->channel(3)->insertNote(74, 1000, 1500, 90, lead, false); // runs over a 74 that starts
        MidiFile *dst = new MidiFile();
        MidiTrack *home = dst->track(1);
        home->assignChannel(3);
        dst->channel(3)->insertNote(60, 960, 1500, 90, home, false);
        dst->channel(3)->insertNote(72, 0, 2000, 90, home, false);
        dst->channel(3)->insertNote(74, 1200, 1600, 90, home, false);
        const int stepsBefore = dst->protocol()->stepsBack();
        TrackImport::Track t;
        t.existing = home;
        t.events = events;
        int skipped = -1;
        TrackImport::Options options;
        options.oneNotePerOnset = true;
        options.skippedNotes = &skipped;
        TrackImport::apply(dst, {t}, QStringLiteral("insert"), [](int tick) { return tick; }, {}, {}, options);
        QCOMPARE(skipped, 2); // the 60 the document has, the shorter 64
        QCOMPARE(dst->protocol()->stepsBack(), stepsBefore + 1);
        QMap<int, QList<QPair<int, int>>> byPitch; // pitch -> (on, off)
        for (NoteOnEvent *on : notesOn(dst, 3)) {
            byPitch[on->note()].append({on->midiTime(), on->offEvent()->midiTime()});
        }
        QCOMPARE(byPitch.value(60), (QList<QPair<int, int>>{{960, 1500}})); // the document's note, untouched
        QCOMPARE(byPitch.value(64), (QList<QPair<int, int>>{{1000, 1400}}));
        QCOMPARE(byPitch.value(67), (QList<QPair<int, int>>{{1200, 1500}, {1500, 1700}}));
        QCOMPARE(byPitch.value(72), (QList<QPair<int, int>>{{0, 1000}, {1000, 1300}})); // the held one ends
        QCOMPARE(byPitch.value(74), (QList<QPair<int, int>>{{1000, 1200}, {1200, 1600}}));
        // one undo: the inserted notes go, the held note sounds to its end again
        dst->protocol()->undo(false);
        QMap<int, QList<QPair<int, int>>> after;
        for (NoteOnEvent *on : notesOn(dst, 3)) {
            after[on->note()].append({on->midiTime(), on->offEvent()->midiTime()});
        }
        QCOMPARE(after.value(72), (QList<QPair<int, int>>{{0, 2000}}));
        QCOMPARE(after.value(74), (QList<QPair<int, int>>{{1200, 1600}}));
        QCOMPARE(notesOn(dst, 3).size(), 3);
        // without the option an import copies as it is
        TrackImport::apply(dst, {t}, QStringLiteral("import"), [](int tick) { return tick; });
        QCOMPARE(notesOn(dst, 3).size(), 3 + 7);
    }

    // Every new note left out by oneNotePerOnset: nothing is recorded - no
    // undo step that changes nothing, and the end does not move for a note
    // that never went in.
    void apply_allNotesLeftOutRecordsNothing() {
        MidiFile *src = new MidiFile();
        MidiTrack *lead = src->track(1);
        lead->assignChannel(3);
        const QList<MidiEvent *> events{src->channel(3)->insertNote(60, 960, 200000, 90, lead, false)};
        MidiFile *dst = new MidiFile();
        MidiTrack *home = dst->track(1);
        home->assignChannel(3);
        dst->channel(3)->insertNote(60, 960, 1100, 90, home, false); // the same onset and key
        const int stepsBefore = dst->protocol()->stepsBack();
        const int endBefore = dst->endTick();
        TrackImport::Track t;
        t.existing = home;
        t.events = events;
        int skipped = -1;
        TrackImport::Options options;
        options.oneNotePerOnset = true;
        options.skippedNotes = &skipped;
        TrackImport::apply(dst, {t}, QStringLiteral("insert"), [](int tick) { return tick; }, {}, {}, options);
        QCOMPARE(skipped, 1);
        QCOMPARE(dst->protocol()->stepsBack(), stepsBefore);
        QCOMPARE(dst->endTick(), endBefore);
        QCOMPARE(notesOn(dst, 3).size(), 1);
    }
};

QTEST_GUILESS_MAIN(TestTrackImport)
#include "test_track_import.moc"
