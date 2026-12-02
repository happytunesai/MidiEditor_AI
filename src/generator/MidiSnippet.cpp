#include "MidiSnippet.h"

#include "../midi/MidiChannel.h"
#include "../midi/MidiFile.h"
#include "../midi/MidiTrack.h"
#include "../MidiEvent/KeySignatureEvent.h"
#include "../MidiEvent/NoteOnEvent.h"
#include "../MidiEvent/OffEvent.h"
#include "../MidiEvent/ProgChangeEvent.h"
#include "../MidiEvent/TempoChangeEvent.h"
#include "../MidiEvent/TimeSignatureEvent.h"

#include <QCoreApplication>
#include <QHash>
#include <QMap>
#include <QSet>
#include <QVector>

#include <algorithm>
#include <cmath>

namespace {

struct Note {
    int tick;
    int offTick;
    int channel;
    int pitch;
    int velocity;
    MidiTrack *track;
};

// The translation context of this unit's texts (a namespace has no tr() of its
// own; Q_DECLARE_TR_FUNCTIONS also tells lupdate the context).
struct Tr {
    Q_DECLARE_TR_FUNCTIONS(MidiSnippet)
};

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

// The program a channel is announced with: the one in effect at its first
// note in the window (an announced channel without notes: at the window's
// end, where it comes in); without any program change up to there, the
// first one inside the window. A file that sets its programs a few ticks
// after a reset at tick 0 would otherwise be announced as all pianos.
int announcedProgram(MidiFile *file, int channel, int firstNote, int windowEnd) {
    MidiChannel *ch = file->channel(channel);
    QMultiMap<int, MidiEvent *> *map = ch ? ch->eventMap() : nullptr;
    if (!map) {
        return 0;
    }
    const int at = firstNote >= 0 ? firstNote : windowEnd;
    for (auto it = map->cbegin(); it != map->cend() && it.key() <= at; ++it) {
        if (dynamic_cast<ProgChangeEvent *>(it.value())) {
            return ch->progAtTick(at);
        }
    }
    for (auto it = map->lowerBound(at); it != map->end() && it.key() < windowEnd; ++it) {
        if (auto *pc = dynamic_cast<ProgChangeEvent *>(it.value())) {
            return pc->program();
        }
    }
    return 0;
}

// The ticks of every event of type T, ascending.
template <typename T>
QVector<int> ticksOf(QMultiMap<int, MidiEvent *> *map) {
    QVector<int> ticks;
    if (!map) {
        return ticks;
    }
    for (auto it = map->cbegin(); it != map->cend(); ++it) {
        if (dynamic_cast<T *>(it.value())) {
            ticks.append(it.key());
        }
    }
    return ticks;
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
        r.error = Tr::tr("No document is open.");
        return r;
    }
    if (options.endTick <= options.startTick) {
        r.error = Tr::tr("The prompt range is empty.");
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
        r.error = Tr::tr("The selection contains no notes.");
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
        r.error = Tr::tr("There are no audible notes in the prompt range.");
        r.nothingAudible = true;
        return r;
    }

    QMultiMap<int, MidiEvent *> *keyMap = file->channel(16) ? file->channel(16)->eventMap() : nullptr;
    // Count what the model will see; drop whole bars from the front until it
    // fits the budget (the model reads the FIRST n events only): the notes,
    // one program per channel (announced ones too) and the conductor - a
    // tempo curve puts many tempo events there. Sorted once: a long range
    // drops many bars.
    QVector<int> noteTicks;
    QHash<int, int> lastTickOf; // channel -> its last note
    for (const Note &note : notes) {
        noteTicks.append(note.tick);
        lastTickOf[note.channel] = qMax(lastTickOf.value(note.channel, -1), note.tick);
    }
    std::sort(noteTicks.begin(), noteTicks.end());
    const QVector<int> metaTicks[] = {ticksOf<TempoChangeEvent>(file->tempoEvents()),
                                      ticksOf<TimeSignatureEvent>(file->timeSignatureEvents()),
                                      ticksOf<KeySignatureEvent>(keyMap)};
    // The model times every event from the one before and reads no end of
    // track: an event at the window's end lets its time reach the cursor.
    // The meter restated on the bar line is one that changes nothing.
    int endBarStart = 0, endBarEnd = 0;
    file->measure(options.endTick, &endBarStart, &endBarEnd);
    const bool anchor = endBarStart == options.endTick;
    auto countFrom = [&](int from) {
        int n = int(noteTicks.cend() - std::lower_bound(noteTicks.cbegin(), noteTicks.cend(), from));
        n += anchor ? 1 : 0;
        QSet<int> chans;
        for (auto it = lastTickOf.cbegin(); it != lastTickOf.cend(); ++it) {
            if (it.value() >= from) chans.insert(it.key());
        }
        for (int ch : options.seedChannels) {
            if (ch >= 0 && ch < 16) chans.insert(ch);
        }
        n += int(chans.size());
        // like metaEvents(): the one in effect at `from` + the changes inside
        for (const QVector<int> &ticks : metaTicks) {
            const auto after = std::upper_bound(ticks.cbegin(), ticks.cend(), from);
            n += (after != ticks.cbegin() ? 1 : 0)
                 + int(std::lower_bound(after, ticks.cend(), options.endTick) - after);
        }
        return n;
    };
    while (countFrom(start) > options.maxEvents) {
        int s = 0, e = 0;
        file->measure(start, &s, &e);
        if (e <= start || e >= options.endTick) {
            r.error = Tr::tr("The prompt is too dense: the last bar alone has more than %1 events.")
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
    if (notes.isEmpty()) {
        // dense bars followed by empty ones: what fits holds no note, and a
        // prompt of empty bars would let the model start from nothing
        r.error = Tr::tr("The prompt is too dense: its bars with notes have more than %1 events, "
                     "and the bars after them are empty.")
                      .arg(options.maxEvents);
        return r;
    }

    // Conductor: tempo, meter and key in effect at the start + changes inside.
    QList<QList<RawEvent>> tracks;
    QList<RawEvent> conductor;
    metaEvents<TempoChangeEvent>(file->tempoEvents(), start, options.endTick, conductor);
    metaEvents<TimeSignatureEvent>(file->timeSignatureEvents(), start, options.endTick, conductor);
    metaEvents<KeySignatureEvent>(keyMap, start, options.endTick, conductor);
    if (anchor) {
        // the meter in effect at the end (the newest at its tick), else 4/4
        QByteArray meter("\xFF\x58\x04\x04\x02\x18\x08", 7);
        int meterTick = -1;
        if (QMultiMap<int, MidiEvent *> *map = file->timeSignatureEvents()) {
            for (auto it = map->begin(); it != map->end() && it.key() <= options.endTick; ++it) {
                if (dynamic_cast<TimeSignatureEvent *>(it.value()) && it.key() > meterTick) {
                    meter = it.value()->save();
                    meterTick = it.key();
                }
            }
        }
        conductor.append({options.endTick - start, 0, meter});
        r.endAnchored = true;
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
        int firstNote = -1;
        for (const Note &n : it.value()) {
            firstNote = firstNote < 0 ? n.tick : qMin(firstNote, n.tick);
        }
        const int program = announcedProgram(file, ch, firstNote, options.endTick);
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

QHash<int, int> MidiSnippet::modelChannels(const QList<int> &channels) {
    // MidiTokenizer::tokenize, remapTrackChannel: 9 stays 9; the others count
    // up in the order they come, skipping 9
    QHash<int, int> out;
    int next = 0;
    for (int ch : channels) {
        if (out.contains(ch)) {
            continue;
        }
        if (ch == 9) {
            out.insert(9, 9);
            continue;
        }
        out.insert(ch, next);
        next = next == 8 ? 10 : next + 1;
    }
    return out;
}

QList<int> MidiSnippet::modelTrackOrder(const QList<int> &channels) {
    const QHash<int, int> mapped = modelChannels(channels);
    QList<int> order;
    for (int ch : channels) {
        if (!order.contains(ch)) order << ch;
    }
    // the tracks follow the new numbers (a stable sort, like the tokenizer's)
    std::stable_sort(order.begin(), order.end(),
                     [&mapped](int a, int b) { return mapped.value(a) < mapped.value(b); });
    return order;
}

bool MidiSnippet::drumsOnly(const Result &prompt) {
    if (prompt.notes.isEmpty()) {
        return false;
    }
    return std::all_of(prompt.notes.cbegin(), prompt.notes.cend(),
                       [](const PromptNote &note) { return note.channel == 9; });
}

// ---- the rhythmic grid ----------------------------------------------------------

namespace {
bool onGrid(int tick, double step, double slack) {
    const double nearest = std::round(double(tick) / step) * step;
    return std::fabs(double(tick) - nearest) <= slack;
}
} // namespace

int MidiSnippet::gridOf(const QList<int> &onsets, int ticksPerQuarter, double share) {
    if (onsets.isEmpty() || ticksPerQuarter <= 0) {
        return 0;
    }
    const double slack = double(ticksPerQuarter) / 48.0;
    for (int grid : {4, 8}) {
        const double step = double(ticksPerQuarter) / grid;
        int on = 0;
        for (int t : onsets) {
            if (onGrid(t, step, slack)) ++on;
        }
        if (double(on) / double(onsets.size()) >= share) {
            return grid;
        }
    }
    return 0;
}

double MidiSnippet::offGrid(const QList<int> &onsets, int ticksPerQuarter, int gridPerQuarter) {
    if (onsets.isEmpty() || ticksPerQuarter <= 0) {
        return 0.0;
    }
    const double q = double(ticksPerQuarter);
    const double slack = q / 48.0;
    int off = 0;
    for (int t : onsets) {
        const bool on = gridPerQuarter > 0 ? onGrid(t, q / gridPerQuarter, slack)
                                           : (onGrid(t, q / 4.0, slack) || onGrid(t, q / 6.0, slack));
        if (!on) ++off;
    }
    return double(off) / double(onsets.size());
}
