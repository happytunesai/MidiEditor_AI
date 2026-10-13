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
