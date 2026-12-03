#include "TentativePlacement.h"

#include "../MidiEvent/MidiEvent.h"
#include "../MidiEvent/NoteOnEvent.h"
#include "../MidiEvent/OffEvent.h"
#include "../midi/MidiChannel.h"
#include "../midi/MidiFile.h"
#include "../midi/MidiTrack.h"
#include "../protocol/Protocol.h"
#include "../protocol/ProtocolEntry.h"
#include "../protocol/ProtocolStep.h"
#include "../tool/Selection.h"

#include <QHash>
#include <QMap>
#include <QMultiMap>
#include <QPair>

namespace {

QList<TentativePlacement *> &registry() {
    static QList<TentativePlacement *> list;
    return list;
}

std::function<void(MidiFile *)> &changeNotifier() {
    static std::function<void(MidiFile *)> notifier;
    return notifier;
}

void notifyChanged(MidiFile *file) {
    if (file && changeNotifier()) {
        changeNotifier()(file);
    }
}

/** Every event in the maps of the note channels (0-15), and in \a noteEnds
 *  where each whole note ends (its note-on -> its note-off's tick). */
QSet<MidiEvent *> eventsOf(MidiFile *file, QHash<MidiEvent *, int> *noteEnds) {
    QSet<MidiEvent *> out;
    for (int ch = 0; ch < 16; ++ch) {
        MidiChannel *channel = file->channel(ch);
        const QMultiMap<int, MidiEvent *> *map = channel ? channel->eventMap() : nullptr;
        if (!map) {
            continue;
        }
        for (auto it = map->constBegin(); it != map->constEnd(); ++it) {
            out.insert(it.value());
            NoteOnEvent *on = dynamic_cast<NoteOnEvent *>(it.value());
            if (on && on->offEvent()) {
                noteEnds->insert(on, on->offEvent()->midiTime());
            }
        }
    }
    return out;
}

/** Which of \a wanted sit in the map of a note channel right now, with that
 *  channel. Only addresses are compared: an event that is not found is not
 *  touched (it may be gone for good). */
QHash<MidiEvent *, int> findInDocument(MidiFile *file, const QSet<MidiEvent *> &wanted) {
    QHash<MidiEvent *, int> found;
    if (wanted.isEmpty()) {
        return found;
    }
    for (int ch = 0; ch < 16; ++ch) {
        MidiChannel *channel = file->channel(ch);
        const QMultiMap<int, MidiEvent *> *map = channel ? channel->eventMap() : nullptr;
        if (!map) {
            continue;
        }
        for (auto it = map->constBegin(); it != map->constEnd(); ++it) {
            if (wanted.contains(it.value())) {
                found.insert(it.value(), ch);
            }
        }
    }
    return found;
}

/** Notes about to leave the document must not stay in its selection. */
void dropFromSelection(MidiFile *file, const QList<MidiEvent *> &removed) {
    Selection *selection = file ? Selection::forFile(file) : nullptr;
    if (!selection || removed.isEmpty()) {
        return;
    }
    const QSet<MidiEvent *> gone(removed.begin(), removed.end());
    const QList<MidiEvent *> selected = selection->selectedEvents();
    QList<MidiEvent *> kept;
    kept.reserve(selected.size());
    for (MidiEvent *event : selected) {
        if (!gone.contains(event)) {
            kept.append(event);
        }
    }
    if (kept.size() != selected.size()) {
        selection->setSelection(kept);
    }
}

} // namespace

TentativePlacement::TentativePlacement() {
    registry().append(this);
}

TentativePlacement::~TentativePlacement() {
    registry().removeAll(this);
}

void TentativePlacement::setBeforeEdit(std::function<void()> stop) {
    _beforeEdit = std::move(stop);
}

void TentativePlacement::setChangeNotifier(std::function<void(MidiFile *)> notifier) {
    changeNotifier() = std::move(notifier);
}

void TentativePlacement::clearRecord() {
    _file = nullptr;
    _placed = false;
    _variant = -1;
    _label = UiText();
    _inserted.clear();
    _removed.clear();
    _shortened.clear();
    _step = nullptr;
    _stepId = 0;
    _depth = 0;
    _savedBefore = false;
    _marks = 0;
}

void TentativePlacement::keep() {
    clearRecord();
}

bool TentativePlacement::isPlaced() const {
    return _placed && _file;
}

int TentativePlacement::variant() const {
    return isPlaced() ? _variant : -1;
}

MidiFile *TentativePlacement::file() const {
    return isPlaced() ? _file.data() : nullptr;
}

bool TentativePlacement::stepIsLast() const {
    return isPlaced() && stepOnTop();
}

int TentativePlacement::notesInDocument() const {
    if (!isPlaced() || _inserted.isEmpty()) {
        return 0;
    }
    const QSet<MidiEvent *> mine(_inserted.begin(), _inserted.end());
    return int(findInDocument(_file, mine).size());
}

bool TentativePlacement::isInDocument() const {
    if (!isPlaced() || _inserted.isEmpty()) {
        return false;
    }
    // Nothing was recorded or marked since and the undo stack is as deep as it
    // was: the step is where it was put (undo and redo by hand cancel out).
    if (_file->changeMarks() == _marks && _file->protocol()->stepsBack() == _depth) {
        return true;
    }
    return notesInDocument() > 0;
}

bool TentativePlacement::stepOnTop() const {
    Protocol *protocol = _file->protocol();
    const int depth = protocol->stepsBack();
    if (!_step || depth < 1) {
        return false;
    }
    ProtocolStep *top = protocol->undoStep(depth - 1);
    // the id too: a freed step's address may come back for a new one (the
    // id, unlike the name, does not change with the interface language and
    // no other step has it)
    if (!top || top->id() != _stepId) {
        return false;
    }
    if (top == _step) {
        return true;
    }
    // Undone and redone by hand: Redo builds a new object for the same step.
    // With nothing recorded since and the same depth it can only be this one.
    return _file->changeMarks() == _marks && depth == _depth;
}

int TentativePlacement::place(MidiFile *file, int variant, const QString &label, int clearFrom, int clearTo,
                              const QSet<int> &clearChannels, const std::function<int()> &fill) {
    takeBack(); // one variant at a time
    if (!file || !fill) {
        return -1;
    }
    if (_beforeEdit) {
        _beforeEdit();
    }
    Protocol *protocol = file->protocol();
    const bool savedBefore = file->saved();
    const int depthBefore = protocol->stepsBack();
    // where the document's notes end now: a note the fill ends early (one of
    // its pitch starts while it still sounds) is found by its end
    QHash<MidiEvent *, int> endsBefore;
    const QSet<MidiEvent *> before = eventsOf(file, &endsBefore);

    const int notes = fill();
    if (notes <= 0) {
        // Nothing of it for this place (or an error half-way): whatever was
        // recorded goes again, and so does the redo entry it would leave.
        const int recorded = protocol->stepsBack() - depthBefore;
        if (recorded > 0) {
            for (int i = 0; i < recorded; ++i) {
                protocol->undo(false);
            }
            protocol->clearRedoSteps();
        }
        if (savedBefore && !file->saved()) {
            file->setSaved(true); // an action that came to nothing marked it
        }
        notifyChanged(file);
        return notes;
    }

    // What came in: every event of the note channels that was not there
    // before (a note-off travels with its note-on). And the document's notes
    // the fill ended early at a new onset of their pitch: undo gives them
    // their end back, so a take-back note by note must do the same.
    QList<MidiEvent *> inserted;
    QList<Shortened> shortened;
    for (int ch = 0; ch < 16; ++ch) {
        const QMultiMap<int, MidiEvent *> *map = file->channel(ch)->eventMap();
        for (auto it = map->constBegin(); it != map->constEnd(); ++it) {
            if (!before.contains(it.value())) {
                if (!dynamic_cast<OffEvent *>(it.value())) {
                    inserted.append(it.value());
                }
                continue;
            }
            NoteOnEvent *on = dynamic_cast<NoteOnEvent *>(it.value());
            if (!on || !on->offEvent()) {
                continue;
            }
            const int endBefore = endsBefore.value(on, -1);
            const int endAfter = on->offEvent()->midiTime();
            if (endBefore > endAfter) {
                Shortened s;
                s.event = on;
                s.channel = ch;
                s.tick = on->midiTime();
                s.note = on->note();
                s.endBefore = endBefore;
                s.endAfter = endAfter;
                shortened.append(s);
            }
        }
    }

    // The variant takes the place of what the range held on the written
    // channels: those notes go out, remembered one by one. Read now, not when
    // the generation started - what was edited meanwhile is what comes back.
    QList<Original> removed;
    if (clearTo > clearFrom) {
        QMap<int, QList<NoteOnEvent *>> byChannel;
        QList<MidiEvent *> all;
        for (int ch = 0; ch < 16; ++ch) {
            if (!clearChannels.isEmpty() && !clearChannels.contains(ch)) {
                continue;
            }
            QMultiMap<int, MidiEvent *> *map = file->channel(ch)->eventMap();
            for (auto it = map->lowerBound(clearFrom); it != map->end() && it.key() < clearTo; ++it) {
                NoteOnEvent *on = dynamic_cast<NoteOnEvent *>(it.value());
                if (!on || !on->offEvent() || !before.contains(on)) {
                    continue; // not a whole note, or one of the variant's
                }
                Original o;
                o.event = on;
                o.channel = ch;
                o.track = on->track();
                o.tick = on->midiTime();
                // the end it had before the fill: a take-back puts the note back as it was
                o.endTick = endsBefore.value(on, on->offEvent()->midiTime());
                o.note = on->note();
                o.velocity = on->velocity();
                removed.append(o);
                byChannel[ch].append(on);
                all.append(on);
            }
        }
        if (!all.isEmpty()) {
            // a note that goes out comes back whole: it is no shortened one any more
            const QSet<MidiEvent *> out(all.begin(), all.end());
            for (int i = int(shortened.size()) - 1; i >= 0; --i) {
                if (out.contains(shortened.at(i).event)) {
                    shortened.removeAt(i);
                }
            }
            protocol->startNewAction(label);
            dropFromSelection(file, all);
            // one snapshot per channel, not one per note
            for (auto it = byChannel.constBegin(); it != byChannel.constEnd(); ++it) {
                MidiChannel *channel = file->channel(it.key());
                ProtocolEntry *snapshot = channel->copy();
                for (NoteOnEvent *on : it.value()) {
                    channel->removeEvent(on, false); // its note-off goes with it
                }
                channel->protocol(snapshot, channel);
            }
            protocol->endAction();
        }
    }

    // One action for the user: one undo step, whatever the helpers recorded.
    const int recorded = protocol->stepsBack() - depthBefore;
    _step = recorded > 0 ? protocol->joinLastUndoSteps(recorded, label) : nullptr;
    _file = file;
    _placed = true;
    _variant = variant;
    _label = _step ? _step->name() : UiText::verbatim(label); // a single step keeps the name it was recorded with
    _stepId = _step ? _step->id() : 0;
    _inserted = inserted;
    _removed = removed;
    _shortened = shortened;
    _depth = protocol->stepsBack();
    _savedBefore = savedBefore;
    _marks = file->changeMarks();
    notifyChanged(file);
    return notes;
}

bool TentativePlacement::takeBack() {
    if (!_placed) {
        return false;
    }
    MidiFile *file = _file;
    if (!file) {
        clearRecord(); // the document is gone, and the variant with it
        return false;
    }
    if (_beforeEdit) {
        _beforeEdit();
    }
    Protocol *protocol = file->protocol();
    // Saved while the variant was in: the file on disk holds it.
    const bool savedWithIt = file->saved();
    // Nothing was recorded or marked since the placement (undo, redo and
    // saving are not marks).
    const bool unmarked = file->changeMarks() == _marks;
    bool changed = false;
    bool asBefore = false; // the document holds what it held before the placement

    if (stepOnTop()) {
        protocol->undo(true);
        // Whatever waits on the redo stack was recorded on top of the variant:
        // none of it may come back without it, and the variant itself must not
        // come back underneath the next one.
        protocol->clearRedoSteps();
        changed = true;
        asBefore = unmarked;
    } else {
        // Something happened since (an edit, a selection, an undo by hand):
        // exactly its own notes go, exactly the notes it took out come back.
        const QSet<MidiEvent *> mine(_inserted.begin(), _inserted.end());
        const QHash<MidiEvent *, int> present = findInDocument(file, mine);
        QSet<MidiEvent *> theirs;
        for (const Original &o : _removed) {
            theirs.insert(o.event);
        }
        const QHash<MidiEvent *, int> back = findInDocument(file, theirs);

        QMap<int, QList<MidiEvent *>> out;
        QList<MidiEvent *> outAll;
        for (MidiEvent *event : _inserted) {
            const auto it = present.constFind(event);
            if (it != present.constEnd()) {
                out[it.value()].append(event);
                outAll.append(event);
            }
        }
        QMap<int, QList<Original>> in;
        int missing = 0;
        for (const Original &o : _removed) {
            if (back.contains(o.event)) {
                continue; // it is there again (undone by hand)
            }
            if (!o.track || !file->tracks()->contains(o.track)) {
                continue; // its track was removed since
            }
            // the same note there already (drawn again, or put back by another
            // hand)? One of the variant's own does not count - it goes.
            bool there = false;
            const QMultiMap<int, MidiEvent *> *map = file->channel(o.channel)->eventMap();
            for (auto it = map->constFind(o.tick); it != map->constEnd() && it.key() == o.tick && !there; ++it) {
                NoteOnEvent *on = dynamic_cast<NoteOnEvent *>(it.value());
                there = on && !present.contains(on) && on->note() == o.note && on->offEvent()
                        && on->offEvent()->midiTime() == o.endTick;
            }
            if (!there) {
                in[o.channel].append(o);
                ++missing;
            }
        }

        // The document's notes it ended early get their end back - only while
        // they are as it left them (an end changed since is the user's), and
        // only up to the next onset of their pitch that stays.
        QSet<MidiEvent *> heldSet;
        for (const Shortened &s : _shortened) {
            heldSet.insert(s.event);
        }
        const QHash<MidiEvent *, int> held = findInDocument(file, heldSet);
        QMap<int, QList<QPair<OffEvent *, int>>> ends;
        int stretched = 0;
        for (const Shortened &s : _shortened) {
            const auto found = held.constFind(s.event);
            if (found == held.constEnd() || found.value() != s.channel) {
                continue; // deleted (or moved to another channel) since
            }
            // found in a channel's map: the note exists
            NoteOnEvent *on = dynamic_cast<NoteOnEvent *>(s.event);
            OffEvent *off = on ? on->offEvent() : nullptr;
            if (!off || on->midiTime() != s.tick || on->note() != s.note || off->midiTime() != s.endAfter) {
                continue;
            }
            int end = s.endBefore;
            const QMultiMap<int, MidiEvent *> *map = file->channel(s.channel)->eventMap();
            for (auto m = map->lowerBound(s.endAfter); m != map->constEnd() && m.key() < end; ++m) {
                NoteOnEvent *other = dynamic_cast<NoteOnEvent *>(m.value());
                if (other && other != on && other->note() == s.note && !present.contains(other)) {
                    end = m.key(); // a note of its pitch that is not the variant's starts there
                    break;
                }
            }
            if (end > s.endAfter) {
                ends[s.channel].append(qMakePair(off, end));
                ++stretched;
            }
        }

        if (outAll.isEmpty() && missing == 0 && stretched == 0) {
            // Undone by hand: its step waits on the redo stack. It goes from
            // there with everything that was recorded on top of it (undone
            // before it, in front of it in the list); what was recorded before
            // it stays redoable.
            // The front of the redo list was recorded last; the step is found
            // by its id, so an older one with the same name (a section of the
            // same name kept earlier) stays redoable.
            int waiting = -1;
            for (int i = 0; _stepId != 0 && i < protocol->stepsForward(); ++i) {
                if (protocol->redoStep(i)->id() == _stepId) {
                    waiting = i;
                    break;
                }
            }
            asBefore = unmarked && protocol->stepsBack() == _depth - 1;
            if (waiting >= 0) {
                protocol->dropRedoSteps(waiting + 1);
            }
        } else {
            protocol->startNewAction(UiText::translate("TentativePlacement", "%1 - taken back").arg(_label));
            dropFromSelection(file, outAll);
            QList<int> channels = out.keys();
            for (int ch : in.keys() + ends.keys()) {
                if (!channels.contains(ch)) {
                    channels.append(ch);
                }
            }
            for (int ch : channels) {
                MidiChannel *channel = file->channel(ch);
                ProtocolEntry *snapshot = channel->copy();
                for (MidiEvent *event : out.value(ch)) {
                    channel->removeEvent(event, false); // its note-off goes with it
                }
                for (const Original &o : in.value(ch)) {
                    channel->insertNote(o.note, o.tick, o.endTick, o.velocity, o.track, false);
                }
                // Each moved note-off records its own undo item: the channel
                // snapshot restores the map, the item the event's tick (the
                // same pairing the import that shortened it uses).
                for (const QPair<OffEvent *, int> &end : ends.value(ch)) {
                    end.first->setMidiTime(end.second, true);
                }
                channel->protocol(snapshot, channel);
            }
            protocol->endAction();
            changed = true;
        }
    }

    if (asBefore && _savedBefore && !savedWithIt) {
        // only listened: the document is not modified because of that
        file->setSaved(true);
    } else if (savedWithIt && changed) {
        // the file on disk holds the variant, the document no longer does
        file->setSaved(false);
    }
    clearRecord();
    notifyChanged(file);
    return changed;
}

void TentativePlacement::takeBackAll(MidiFile *file) {
    const QList<TentativePlacement *> all = registry(); // a take-back may reach the list
    for (TentativePlacement *placement : all) {
        if (registry().contains(placement) && placement->isPlaced()
                && (!file || placement->_file.data() == file)) {
            placement->takeBack();
        }
    }
}

bool TentativePlacement::isOnlyChange() const {
    // unmodified before, nothing recorded or marked since, the step where it was put
    return isPlaced() && _savedBefore && _file->changeMarks() == _marks
           && _file->protocol()->stepsBack() == _depth;
}

bool TentativePlacement::onlyChangeIn(const MidiFile *file) {
    bool any = false;
    for (TentativePlacement *placement : registry()) {
        if (!placement->isPlaced() || placement->_file.data() != file || !placement->isInDocument()) continue;
        if (!placement->isOnlyChange()) return false;
        any = true;
    }
    return any;
}

bool TentativePlacement::anyInDocument(const MidiFile *file) {
    for (TentativePlacement *placement : registry()) {
        if (placement->isPlaced() && (!file || placement->_file.data() == file) && placement->isInDocument()) {
            return true;
        }
    }
    return false;
}

// ---- GrowingUndoStep ------------------------------------------------------------------------

void GrowingUndoStep::start(MidiFile *file, const QString &label, bool stepIsLast) {
    clear();
    if (!file) {
        return;
    }
    Protocol *protocol = file->protocol();
    _file = file;
    _label = label;
    _depth = protocol->stepsBack();
    _marks = file->changeMarks();
    _hasStep = stepIsLast && _depth > 0;
    _stepId = _hasStep ? protocol->undoStep(_depth - 1)->id() : 0;
}

bool GrowingUndoStep::isLast() const {
    if (!_file || !_hasStep) {
        return false;
    }
    Protocol *protocol = _file->protocol();
    const int depth = protocol->stepsBack();
    // Nothing recorded (every action marks the file) and as deep as it was:
    // the step on top is the action's. Redo builds a new object for a step
    // undone by hand, so the depth and the marks decide, not the address.
    return depth == _depth && depth > 0 && _file->changeMarks() == _marks
           && protocol->undoStep(depth - 1)->id() == _stepId;
}

int GrowingUndoStep::add(const std::function<int()> &part, bool *joined) {
    if (joined) {
        *joined = false;
    }
    MidiFile *file = _file;
    if (!file || !part) {
        return -1;
    }
    Protocol *protocol = file->protocol();
    const bool last = isLast(); // asked before the part marks the file
    const int depthBefore = protocol->stepsBack();
    const int notes = part();
    const int recorded = protocol->stepsBack() - depthBefore;
    if (recorded <= 0) {
        return notes; // nothing written: the action is as it was
    }
    ProtocolStep *step = protocol->joinLastUndoSteps(last ? recorded + 1 : recorded, _label);
    if (!step) {
        _hasStep = false;
        return notes;
    }
    if (joined) {
        *joined = last;
    }
    // the grown step - or the part's own - is what the next part joins
    _hasStep = true;
    _stepId = step->id();
    _depth = protocol->stepsBack();
    _marks = file->changeMarks();
    return notes;
}

void GrowingUndoStep::clear() {
    _file = nullptr;
    _label.clear();
    _hasStep = false;
    _stepId = 0;
    _depth = 0;
    _marks = 0;
}
