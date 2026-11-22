#include "TrackImport.h"

#include "MidiChannel.h"
#include "MidiFile.h"
#include "MidiTrack.h"
#include "../MidiEvent/MidiEvent.h"
#include "../MidiEvent/OffEvent.h"
#include "../MidiEvent/OnEvent.h"
#include "../protocol/Protocol.h"
#include "../protocol/ProtocolEntry.h"

#include <QMap>
#include <QPair>

int TrackImport::apply(MidiFile *dst, const QVector<Track> &tracks, const QString &label,
                       const std::function<int(int)> &tickMap,
                       const std::function<int(MidiEvent *)> &channelMap,
                       const std::function<void(MidiEvent *)> &adjust) {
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
    // The document's end moves ONCE, to the last tick the import reaches. An
    // event inserted past the end otherwise moves it by itself
    // (MidiEvent::setMidiTime): a continuation at the end of a song then
    // records one snapshot of the file and lays the editor out anew for
    // nearly every note. Inside the action, so undo takes the length back.
    int lastTick = 0;
    for (auto it = byChannel.constBegin(); it != byChannel.constEnd(); ++it) {
        for (const auto &pair : it.value()) {
            lastTick = qMax(lastTick, targetTick(pair.first->midiTime()));
            OnEvent *on = dynamic_cast<OnEvent *>(pair.first);
            if (on && on->offEvent()) {
                lastTick = qMax(lastTick, targetTick(on->offEvent()->midiTime()));
            }
        }
    }
    if (lastTick > dst->endTick()) {
        dst->setMaxLengthMs(dst->msOfTick(lastTick) + 100);
    }

    for (auto it = byChannel.begin(); it != byChannel.end(); ++it) {
        MidiChannel *channel = dst->channel(it.key());
        ProtocolEntry *snapshot = channel->copy();
        for (const auto &pair : it.value()) {
            MidiEvent *orig = pair.first;
            MidiTrack *track = pair.second;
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
                    offTick = targetTick(onOrig->offEvent()->midiTime());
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
        channel->protocol(snapshot, channel);
    }
    dst->calcMaxTime();
    dst->protocol()->endAction();
    return firstNewIndex;
}
