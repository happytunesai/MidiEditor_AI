#include "MidiSnippet.h"

#include "../midi/MidiChannel.h"
#include "../midi/MidiFile.h"
#include "../midi/MidiTrack.h"
#include "../MidiEvent/KeySignatureEvent.h"
#include "../MidiEvent/NoteOnEvent.h"
#include "../MidiEvent/OffEvent.h"
#include "../MidiEvent/TempoChangeEvent.h"
#include "../MidiEvent/TimeSignatureEvent.h"

#include <QCoreApplication>
#include <QMap>
#include <QSet>

#include <algorithm>

namespace {

struct Note {
    int tick;
    int offTick;
    int channel;
    int pitch;
    int velocity;
    MidiTrack *track;
};

QString tr(const char *text) {
    return QCoreApplication::translate("MidiSnippet", text);
}

// The event of type T in effect at \a tick (last one at or before it) plus
// every one inside (tick, endTick), from one channel's event map.
template <typename T>
void metaEvents(QMultiMap<int, MidiEvent *> *map, int tick, int endTick,
                QList<MidiSnippet::RawEvent> &out) {
    if (!map) {
        return;
    }
    MidiEvent *inEffect = nullptr;
    int inEffectTick = -1;
    for (auto it = map->begin(); it != map->end(); ++it) {
        if (!dynamic_cast<T *>(it.value())) {
            continue;
        }
        if (it.key() <= tick) {
            // Several at one tick: the most recently inserted is in effect,
            // and QMultiMap lists it FIRST among equal keys (see
            // MidiChannel::progAtTick).
            if (it.key() > inEffectTick) {
                inEffect = it.value();
                inEffectTick = it.key();
            }
        } else if (it.key() < endTick) {
            out.append({it.key() - tick, 0, it.value()->save()});
        }
    }
    if (inEffect) {
        out.append({0, 0, inEffect->save()});
    }
}

} // namespace

QByteArray MidiSnippet::vlq(quint32 value) {
    QByteArray out;
    out.prepend(char(value & 0x7F));
    value >>= 7;
    while (value) {
        out.prepend(char((value & 0x7F) | 0x80));
        value >>= 7;
    }
    return out;
}

QByteArray MidiSnippet::writeSmf(int ticksPerQuarter, const QList<QList<RawEvent>> &tracks) {
    auto be16 = [](QByteArray &a, int v) {
        a.append(char((v >> 8) & 0xFF));
        a.append(char(v & 0xFF));
    };
    auto be32 = [](QByteArray &a, quint32 v) {
        for (int i = 3; i >= 0; --i) {
            a.append(char((v >> (8 * i)) & 0xFF));
        }
    };
    QByteArray out("MThd");
    be32(out, 6);
    be16(out, 1);
    be16(out, int(tracks.size()));
    be16(out, ticksPerQuarter & 0x7FFF);
    for (QList<RawEvent> events : tracks) {
        std::stable_sort(events.begin(), events.end(), [](const RawEvent &a, const RawEvent &b) {
            return a.tick != b.tick ? a.tick < b.tick : a.order < b.order;
        });
        QByteArray data;
        int last = 0;
        for (const RawEvent &ev : events) {
            const int tick = qMax(last, ev.tick);
            data += vlq(quint32(tick - last));
            data += ev.bytes;
            last = tick;
        }
        data += vlq(0);
        data += QByteArray("\xFF\x2F\x00", 3);
        out += "MTrk";
        be32(out, quint32(data.size()));
        out += data;
    }
    return out;
}

MidiSnippet::Result MidiSnippet::build(MidiFile *file, const Options &options) {
    Result r;
    if (!file) {
        r.error = tr("No document is open.");
        return r;
    }
    if (options.endTick <= options.startTick) {
        r.error = tr("The prompt range is empty.");
        return r;
    }
    r.ticksPerQuarter = file->ticksPerQuarter();
    r.endTick = options.endTick;
    int barStart = 0, barEnd = 0;
    file->measure(qMax(0, options.startTick), &barStart, &barEnd);
    int start = qMax(0, barStart);

    QSet<MidiEvent *> only;
    for (MidiEvent *ev : options.onlyEvents) {
        if (dynamic_cast<NoteOnEvent *>(ev)) {
            only.insert(ev);
        }
    }
    const bool selectionOnly = !options.onlyEvents.isEmpty();
    if (selectionOnly && only.isEmpty()) {
        r.error = tr("The selection contains no notes.");
        return r;
    }

    QList<Note> notes;
    for (int ch = 0; ch < 16; ++ch) {
        if (options.skipMuted && file->channelMuted(ch)) {
            continue;
        }
        MidiChannel *channel = file->channel(ch);
        QMultiMap<int, MidiEvent *> *map = channel ? channel->eventMap() : nullptr;
        if (!map) {
            continue;
        }
        for (auto it = map->lowerBound(start); it != map->end() && it.key() < options.endTick; ++it) {
            NoteOnEvent *on = dynamic_cast<NoteOnEvent *>(it.value());
            if (!on || !on->offEvent() || on->velocity() <= 0) {
                continue;
            }
            if (selectionOnly && !only.contains(on)) {
                continue;
            }
            MidiTrack *track = on->track();
            if (options.skipMuted && track && track->muted()) {
                continue;
            }
            if (!options.onlyTracks.isEmpty() && !options.onlyTracks.contains(track)) {
                continue;
            }
            const int offTick = qMin(on->offEvent()->midiTime(), options.endTick);
            notes.append({it.key(), qMax(offTick, it.key() + 1), ch, on->note(), on->velocity(), track});
        }
    }
    if (notes.isEmpty()) {
        r.error = tr("There are no audible notes in the prompt range.");
        return r;
    }

    // Count what the model will see; drop whole bars from the front until it
    // fits the budget (the model reads the FIRST n events only).
    auto countFrom = [&](int from) {
        int n = 0;
        QSet<int> chans;
        for (const Note &note : notes) {
            if (note.tick >= from) {
                ++n;
                chans.insert(note.channel);
            }
        }
        return n + int(chans.size()) + 3; // + one program per channel + tempo/meter/key
    };
    while (countFrom(start) > options.maxEvents) {
        int s = 0, e = 0;
        file->measure(start, &s, &e);
        if (e <= start || e >= options.endTick) {
            r.error = tr("The prompt is too dense: the last bar alone has more than %1 events.")
                          .arg(options.maxEvents);
            return r;
        }
        start = e;
        ++r.barsDropped;
    }
    r.startTick = start;
    notes.erase(std::remove_if(notes.begin(), notes.end(),
                               [start](const Note &n) { return n.tick < start; }),
                notes.end());

    // Conductor: tempo, meter and key in effect at the start + changes inside.
    QList<QList<RawEvent>> tracks;
    QList<RawEvent> conductor;
    metaEvents<TempoChangeEvent>(file->tempoEvents(), start, options.endTick, conductor);
    metaEvents<TimeSignatureEvent>(file->timeSignatureEvents(), start, options.endTick, conductor);
    if (MidiChannel *meta = file->channel(16)) {
        metaEvents<KeySignatureEvent>(meta->eventMap(), start, options.endTick, conductor);
    }
    tracks.append(conductor);
    int eventCount = conductor.size();

    QMap<int, QList<Note>> byChannel;
    for (const Note &n : notes) {
        byChannel[n.channel].append(n);
    }
    // Announced channels: a track with the program change only, in channel
    // order like the others (the Space's remap keeps the track order).
    for (int ch : options.seedChannels) {
        if (ch >= 0 && ch < 16 && !byChannel.contains(ch)) {
            byChannel.insert(ch, QList<Note>());
            r.seeded.append(ch);
        }
    }
    for (auto it = byChannel.constBegin(); it != byChannel.constEnd(); ++it) {
        const int ch = it.key();
        QHash<MidiTrack *, int> owners;
        for (const Note &n : it.value()) {
            owners[n.track]++;
        }
        MidiTrack *main = nullptr;
        int best = -1;
        for (auto o = owners.constBegin(); o != owners.constEnd(); ++o) {
            if (o.value() > best) {
                best = o.value();
                main = o.key();
            }
        }
        r.channels.append(ch);
        r.trackNames.insert(ch, main ? main->name() : QString());

        QList<RawEvent> events;
        const int program = file->channel(ch)->progAtTick(start);
        r.programs.insert(ch, program);
        events.append({0, 0, QByteArray(1, char(0xC0 | ch)) + char(program & 0x7F)});
        ++eventCount;
        for (const Note &n : it.value()) {
            QByteArray on;
            on.append(char(0x90 | ch)).append(char(n.pitch & 0x7F)).append(char(qBound(1, n.velocity, 127)));
            QByteArray off;
            off.append(char(0x80 | ch)).append(char(n.pitch & 0x7F)).append(char(0));
            events.append({n.tick - start, 2, on});
            events.append({n.offTick - start, 1, off});
            r.notes.append({n.tick - start, ch, n.pitch});
            ++eventCount;
        }
        tracks.append(events);
    }
    r.eventCount = eventCount;
    r.smf = writeSmf(r.ticksPerQuarter, tracks);
    r.ok = true;
    return r;
}
