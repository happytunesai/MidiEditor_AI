#include "TrackImport.h"

#include "MidiChannel.h"
#include "MidiFile.h"
#include "MidiTrack.h"
#include "../MidiEvent/MidiEvent.h"
#include "../MidiEvent/NoteOnEvent.h"
#include "../MidiEvent/OffEvent.h"
#include "../MidiEvent/OnEvent.h"
#include "../protocol/Protocol.h"
#include "../protocol/ProtocolEntry.h"

#include <QHash>
#include <QMap>
#include <QPair>
#include <QSet>

#include <algorithm>
#include <climits>

namespace {

struct NewNote {
    MidiEvent *orig = nullptr;
    int on = 0;   // target ticks
    int off = 0;
};

struct OldNote {
    OffEvent *off = nullptr;
    int on = 0;
    int end = 0;
};

// Options::oneNotePerOnset for the notes going into one channel: which new
// notes stay out, where new notes end earlier, and which notes of the
// document end at a new onset.
void resolveSamePitch(MidiChannel *channel, const QList<QPair<MidiEvent *, MidiTrack *>> &events,
                      const std::function<int(int)> &targetTick, const TrackImport::Options &options,
                      QSet<MidiEvent *> *skip, QHash<MidiEvent *, int> *offAt, QHash<OffEvent *, int> *shorten) {
    QHash<int, QList<NewNote>> byPitch;
    int lo = INT_MAX, hi = INT_MIN;
    for (const auto &pair : events) {
        NoteOnEvent *on = dynamic_cast<NoteOnEvent *>(pair.first);
        if (!on || !on->offEvent()) {
            continue;
        }
        NewNote n;
        n.orig = pair.first;
        n.on = targetTick(on->midiTime());
        n.off = targetTick(on->offEvent()->midiTime());
        byPitch[on->note()].append(n);
        lo = qMin(lo, n.on);
        hi = qMax(hi, qMax(n.on + 1, n.off));
    }
    if (byPitch.isEmpty()) {
        return;
    }
    // the document's notes of those pitches that sound somewhere in [lo, hi)
    QHash<int, QList<OldNote>> old;
    QMultiMap<int, MidiEvent *> *map = channel->eventMap();
    for (auto e = map->constBegin(); e != map->constEnd() && e.key() < hi; ++e) {
        NoteOnEvent *on = dynamic_cast<NoteOnEvent *>(e.value());
        if (!on || !on->offEvent() || !byPitch.contains(on->note())) {
            continue;
        }
        if (e.key() >= options.ignoreFrom && e.key() < options.ignoreTo) {
            continue; // replaced by the caller right after
        }
        const int end = on->offEvent()->midiTime();
        if (end > lo) {
            old[on->note()].append({on->offEvent(), e.key(), end});
        }
    }
    for (auto p = byPitch.begin(); p != byPitch.end(); ++p) {
        QList<NewNote> &notes = p.value();
        // by onset, the longest first among notes that start together
        std::stable_sort(notes.begin(), notes.end(), [](const NewNote &a, const NewNote &b) {
            return a.on != b.on ? a.on < b.on : (a.off - a.on) > (b.off - b.on);
        });
        const QList<OldNote> olds = old.value(p.key());
        QList<NewNote> kept;
        for (const NewNote &n : std::as_const(notes)) {
            bool taken = !kept.isEmpty() && kept.last().on == n.on;
            for (const OldNote &x : olds) {
                taken = taken || x.on == n.on;
            }
            if (taken) {
                skip->insert(n.orig);
            } else {
                kept.append(n);
            }
        }
        QList<int> onsets;
        for (const NewNote &n : std::as_const(kept)) onsets << n.on;
        for (const OldNote &x : olds) onsets << x.on;
        std::sort(onsets.begin(), onsets.end());
        for (const NewNote &n : std::as_const(kept)) {
            const auto next = std::upper_bound(onsets.cbegin(), onsets.cend(), n.on);
            if (next != onsets.cend() && *next < n.off) {
                offAt->insert(n.orig, *next);
            }
        }
        for (const OldNote &x : olds) {
            int cut = x.end;
            for (const NewNote &n : std::as_const(kept)) {
                if (n.on > x.on && n.on < cut) cut = n.on;
            }
            if (cut < x.end) {
                shorten->insert(x.off, cut);
            }
        }
    }
}

} // namespace

int TrackImport::apply(MidiFile *dst, const QVector<Track> &tracks, const QString &label,
                       const std::function<int(int)> &tickMap,
                       const std::function<int(MidiEvent *)> &channelMap,
                       const std::function<void(MidiEvent *)> &adjust, const Options &options) {
    if (!dst || tracks.isEmpty()) {
        return -1;
    }
    auto targetTick = [&](int tick) {
        return qMax(0, tickMap ? tickMap(tick) : tick);
    };
    auto targetChannel = [&](MidiEvent *ev) {
        return qBound(0, channelMap ? channelMap(ev) : ev->channel(), 15);
    };

    const int firstNewIndex = dst->numTracks();
    dst->protocol()->startNewAction(label);

    QVector<MidiTrack *> dstTracks;
    dstTracks.reserve(tracks.size());
    for (const Track &t : tracks) {
        if (t.existing) {
            dstTracks.append(t.existing);
            continue;
        }
        dst->addTrack();
        MidiTrack *track = dst->tracks()->last();
        if (!t.name.isNull()) {
            track->setName(t.name);
        }
        track->assignChannel(qBound(0, t.assignedChannel, 15));
        dstTracks.append(track);
    }

    // Group by target channel so each channel is snapshotted exactly once.
    QMap<int, QList<QPair<MidiEvent *, MidiTrack *>>> byChannel;
    for (int i = 0; i < tracks.size(); ++i) {
        for (MidiEvent *ev : tracks[i].events) {
            if (!ev || dynamic_cast<OffEvent *>(ev)) {
                continue; // note-offs travel with their note-ons
            }
            byChannel[targetChannel(ev)].append(qMakePair(ev, dstTracks[i]));
        }
    }
    // What goes into each channel is decided first (Options::oneNotePerOnset
    // reads only that channel's map), so the end and the undo records below
    // follow the notes that are really inserted.
    struct ChannelPlan {
        QSet<MidiEvent *> skip;
        QHash<MidiEvent *, int> offAt;
        QHash<OffEvent *, int> shorten;
    };
    QMap<int, ChannelPlan> plans;
    int skipped = 0;
    // The document's end moves ONCE, to the last tick the import reaches. An
    // event inserted past the end otherwise moves it by itself
    // (MidiEvent::setMidiTime): a continuation at the end of a song then
    // records one snapshot of the file and lays the editor out anew for
    // nearly every note. Inside the action, so undo takes the length back.
    int lastTick = 0;
    for (auto it = byChannel.constBegin(); it != byChannel.constEnd(); ++it) {
        ChannelPlan &plan = plans[it.key()];
        if (options.oneNotePerOnset) {
            resolveSamePitch(dst->channel(it.key()), it.value(), targetTick, options, &plan.skip, &plan.offAt,
                             &plan.shorten);
            skipped += int(plan.skip.size());
        }
        for (const auto &pair : it.value()) {
            if (plan.skip.contains(pair.first)) {
                continue; // left out: it must not make the document longer
            }
            lastTick = qMax(lastTick, targetTick(pair.first->midiTime()));
            OnEvent *on = dynamic_cast<OnEvent *>(pair.first);
            if (on && on->offEvent()) {
                lastTick = qMax(lastTick, plan.offAt.value(pair.first, targetTick(on->offEvent()->midiTime())));
            }
        }
    }
    if (lastTick > dst->endTick()) {
        dst->setMaxLengthMs(dst->msOfTick(lastTick) + 100);
    }

    for (auto it = byChannel.begin(); it != byChannel.end(); ++it) {
        MidiChannel *channel = dst->channel(it.key());
        const ChannelPlan &plan = plans[it.key()];
        const QSet<MidiEvent *> &skip = plan.skip;
        const QHash<MidiEvent *, int> &offAt = plan.offAt;
        const QHash<OffEvent *, int> &shorten = plan.shorten;
        // A channel whose every new note was left out records nothing: an
        // undo step that changes nothing would stay behind otherwise.
        bool writes = !shorten.isEmpty();
        for (const auto &pair : it.value()) {
            writes = writes || !skip.contains(pair.first);
        }
        if (!writes) {
            continue;
        }
        ProtocolEntry *snapshot = channel->copy();
        for (const auto &pair : it.value()) {
            MidiEvent *orig = pair.first;
            MidiTrack *track = pair.second;
            if (skip.contains(orig)) {
                continue;
            }
            // Clone-and-insert idiom from EventTool::copyAction/pasteAction:
            // clone the event, pair a cloned note-off to a cloned note-on,
            // re-home both (file/channel/track), insert at the mapped tick.
            MidiEvent *ev = dynamic_cast<MidiEvent *>(orig->copy());
            if (!ev) {
                continue;
            }
            OffEvent *offClone = nullptr;
            int offTick = 0;
            OnEvent *onOrig = dynamic_cast<OnEvent *>(orig);
            OnEvent *onClone = dynamic_cast<OnEvent *>(ev);
            if (onOrig && onClone && onOrig->offEvent()) {
                offClone = dynamic_cast<OffEvent *>(onOrig->offEvent()->copy());
                if (offClone) {
                    offClone->setOnEvent(onClone); // links both directions
                    offTick = offAt.value(orig, targetTick(onOrig->offEvent()->midiTime()));
                }
            }
            if (adjust) {
                ev->setFile(nullptr); // a setter's undo record must not reach any file
                adjust(ev);
            }
            ev->setFile(dst);
            ev->setChannel(it.key(), false);
            ev->setTrack(track, false);
            channel->insertEvent(ev, targetTick(orig->midiTime()), false);
            if (offClone) {
                offClone->setFile(dst);
                offClone->setChannel(it.key(), false);
                offClone->setTrack(track, false);
                channel->insertEvent(offClone, offTick, false);
            }
        }
        // A note of the document that still sounds where a new one of its
        // pitch starts ends there. Each moved note-off records its own undo
        // item: the channel snapshot restores the map, the item the event's
        // tick (MidiEvent::reloadState handles both in one step).
        for (auto s = shorten.constBegin(); s != shorten.constEnd(); ++s) {
            s.key()->setMidiTime(s.value(), true);
        }
        channel->protocol(snapshot, channel);
    }
    if (options.skippedNotes) {
        *options.skippedNotes = skipped;
    }
    dst->calcMaxTime();
    dst->protocol()->endAction();
    return firstNewIndex;
}
