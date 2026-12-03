#include "SongAssembly.h"

#include "../midi/MidiChannel.h"
#include "../midi/MidiFile.h"
#include "../midi/MidiTrack.h"
#include "../midi/TrackImport.h"
#include "../MidiEvent/NoteOnEvent.h"
#include "../MidiEvent/OffEvent.h"
#include "../MidiEvent/ProgChangeEvent.h"
#include "../MidiEvent/TextEvent.h"
#include "../protocol/Protocol.h"
#include "../protocol/ProtocolEntry.h"

#include <QMap>
#include <functional>

#include <climits>
#include <cmath>

using MidiSnippet::RawEvent;

namespace {

QByteArray metaText(int type, const QString &text) {
    // UTF-8 (the reader tries it first; Latin-1 turned every other script
    // into question marks), cut before a character that would not fit whole:
    // a broken sequence makes the reader fall back to Latin-1 for all of it.
    QByteArray bytes = text.toUtf8();
    if (bytes.size() > 120) {
        int cut = 120;
        while (cut > 0 && (uchar(bytes.at(cut)) & 0xC0) == 0x80) {
            --cut;
        }
        bytes.truncate(cut);
    }
    QByteArray out;
    out.append(char(0xFF)).append(char(type));
    out += MidiSnippet::vlq(quint32(bytes.size()));
    out += bytes;
    return out;
}

int drumKitProgram(const QString &kit) {
    static const QHash<QString, int> programs = {
        {"Standard", 0}, {"Room", 8}, {"Power", 16}, {"Electric", 24},
        {"TR-808", 25}, {"Jazz", 32}, {"Blush", 40}, {"Orchestra", 48}};
    return programs.value(kit, 0);
}

// The note-ons of a channel starting in [from, to).
QList<NoteOnEvent *> notesIn(MidiFile *file, int channel, int from, int to) {
    QList<NoteOnEvent *> out;
    MidiChannel *ch = file->channel(channel);
    QMultiMap<int, MidiEvent *> *map = ch ? ch->eventMap() : nullptr;
    if (!map) {
        return out;
    }
    for (auto it = map->lowerBound(from); it != map->end() && it.key() < to; ++it) {
        NoteOnEvent *on = dynamic_cast<NoteOnEvent *>(it.value());
        if (on && on->offEvent()) {
            out.append(on);
        }
    }
    return out;
}

// The program a variant's channel plays: its first program change (0
// without one) - what GeneratedSplice::analyze() reads too.
int firstProgram(MidiFile *file, int channel) {
    MidiChannel *ch = file->channel(channel);
    QMultiMap<int, MidiEvent *> *map = ch ? ch->eventMap() : nullptr;
    if (map) {
        for (auto it = map->constBegin(); it != map->constEnd(); ++it) {
            if (auto *pc = dynamic_cast<ProgChangeEvent *>(it.value())) {
                return pc->program();
            }
        }
    }
    return 0;
}

bool hasNotes(MidiFile *file, int channel) {
    MidiChannel *ch = file->channel(channel);
    QMultiMap<int, MidiEvent *> *map = ch ? ch->eventMap() : nullptr;
    if (map) {
        for (auto it = map->constBegin(); it != map->constEnd(); ++it) {
            auto *on = dynamic_cast<NoteOnEvent *>(it.value());
            if (on && on->offEvent()) {
                return true;
            }
        }
    }
    return false;
}

} // namespace

QHash<int, int> SongAssembly::BandLayout::assign(const QMap<int, int> &variantPrograms) const {
    QHash<int, int> out;
    QSet<int> taken; // band entries
    for (auto it = variantPrograms.constBegin(); it != variantPrograms.constEnd(); ++it) {
        for (int i = 0; i < programs.size() && i < channels.size(); ++i) {
            if (!taken.contains(i) && programs.at(i) == it.value()) {
                out.insert(it.key(), channels.at(i));
                taken.insert(i);
                break;
            }
        }
    }
    for (auto it = variantPrograms.constBegin(); it != variantPrograms.constEnd(); ++it) {
        if (out.contains(it.key())) {
            continue;
        }
        for (int i = 0; i < programs.size() && i < channels.size(); ++i) {
            if (!taken.contains(i) && programs.at(i) / 8 == it.value() / 8) {
                out.insert(it.key(), channels.at(i));
                taken.insert(i);
                break;
            }
        }
    }
    return out;
}

int SongAssembly::BandLayout::channelForProgram(int program) const {
    if (program < 0) {
        return -1; // (-1 / 8 is 0: no program would match the piano family)
    }
    const int exact = programs.indexOf(program);
    if (exact >= 0) {
        return channels.at(exact);
    }
    for (int i = 0; i < programs.size(); ++i) {
        if (programs.at(i) / 8 == program / 8) {
            return channels.at(i);
        }
    }
    return -1;
}

SongAssembly::BandLayout SongAssembly::layoutFor(const SongPlan::Plan &plan) {
    BandLayout layout;
    int channel = 0;
    for (int program : plan.band) {
        if (channel == 9) {
            ++channel;
        }
        if (channel > 15) {
            break;
        }
        layout.programs.append(program);
        layout.channels.append(channel++);
    }
    layout.drums = plan.hasDrums();
    layout.drumProgram = drumKitProgram(plan.drumKit);
    return layout;
}

QByteArray SongAssembly::emptySongSmf(const SongPlan::Plan &plan, const BandLayout &layout) {
    constexpr int tpq = 480;
    QList<QList<RawEvent>> tracks;
    QList<RawEvent> conductor;
    conductor.append({0, 0, metaText(0x03, plan.title)});
    const quint32 micros = quint32(60000000 / qMax(1, plan.bpm));
    QByteArray tempo("\xFF\x51\x03", 3);
    tempo.append(char((micros >> 16) & 0xFF)).append(char((micros >> 8) & 0xFF)).append(char(micros & 0xFF));
    conductor.append({0, 0, tempo});
    int denominatorPower = 0;
    for (int d = qMax(1, plan.denominator()); d > 1; d >>= 1) {
        ++denominatorPower;
    }
    QByteArray meter("\xFF\x58\x04", 3);
    meter.append(char(qMax(1, plan.numerator()))).append(char(denominatorPower)).append(char(24)).append(char(8));
    conductor.append({0, 0, meter});
    int sharps = 0;
    bool minor = false;
    if (SongPlan::keySignature(plan.key, &sharps, &minor)) {
        QByteArray key("\xFF\x59\x02", 3);
        key.append(char(qint8(sharps))).append(char(minor ? 1 : 0));
        conductor.append({0, 0, key});
    }
    tracks.append(conductor);
    for (int i = 0; i < layout.programs.size(); ++i) {
        QList<RawEvent> t;
        // Document content stays English (in FFXIV use the track name also
        // selects the in-game instrument).
        t.append({0, 0, metaText(0x03, MidiFile::gmInstrumentNameEnglish(layout.programs.at(i)))});
        t.append({0, 0, QByteArray(1, char(0xC0 | layout.channels.at(i))) + char(layout.programs.at(i) & 0x7F)});
        tracks.append(t);
    }
    if (layout.drums) {
        QList<RawEvent> t;
        t.append({0, 0, metaText(0x03, QStringLiteral("Drums"))});
        t.append({0, 0, QByteArray(1, char(0xC9)) + char(layout.drumProgram & 0x7F)});
        tracks.append(t);
    }
    return MidiSnippet::writeSmf(tpq, tracks);
}

QHash<int, MidiTrack *> SongAssembly::bandTracks(MidiFile *song, const BandLayout &layout) {
    QHash<int, MidiTrack *> out;
    if (!song) {
        return out;
    }
    for (int i = 0; i < layout.channels.size(); ++i) {
        if (MidiTrack *t = song->track(i + 1)) {
            t->assignChannel(layout.channels.at(i));
            out.insert(layout.channels.at(i), t);
        }
    }
    if (layout.drums) {
        if (MidiTrack *t = song->track(int(layout.channels.size()) + 1)) {
            t->assignChannel(9);
            out.insert(9, t);
        }
    }
    return out;
}

int SongAssembly::ticksPerBar(MidiFile *song, const SongPlan::Plan &plan) {
    return int(std::lround(double(song->ticksPerQuarter()) * plan.quartersPerBar()));
}

int SongAssembly::placeComposed(MidiFile *song, MidiFile *variant, const BandLayout &layout,
                                const QHash<int, MidiTrack *> &tracks, int start, int end,
                                const QString &label, int entryTick, const QSet<int> &onlyChannels,
                                QList<int> *leftOutPrograms, bool rangeReplaced) {
    if (leftOutPrograms) {
        leftOutPrograms->clear();
    }
    if (!song || !variant || end <= start) {
        return 0;
    }
    const int entry = qMax(0, entryTick);
    const int variantTpq = variant->ticksPerQuarter();
    const int songTpq = song->ticksPerQuarter();
    // the section's length in the variant's ticks
    const int span = int(std::lround(double(end - start) * double(variantTpq) / double(songTpq)));
    // one band track per variant part (assign()): an extra instrument of the
    // same family never lands on another part's track
    QMap<int, int> variantPrograms;
    for (int ch = 0; ch < 16; ++ch) {
        if (ch != 9 && hasNotes(variant, ch)) {
            variantPrograms.insert(ch, firstProgram(variant, ch));
        }
    }
    const QHash<int, int> assigned = layout.assign(variantPrograms);
    QMap<int, TrackImport::Track> byTarget;
    QHash<MidiEvent *, int> channelOf;
    int placed = 0;
    for (int ch = 0; ch < 16; ++ch) {
        const int target = ch == 9 ? (layout.drums ? 9 : -1) : assigned.value(ch, -1);
        if (target < 0 && ch != 9 && leftOutPrograms && variantPrograms.contains(ch)
            && !notesIn(variant, ch, entry, entry + span).isEmpty()) {
            leftOutPrograms->append(variantPrograms.value(ch)); // a part the band has no track for
        }
        if (target < 0 || !tracks.contains(target)
            || (!onlyChannels.isEmpty() && !onlyChannels.contains(target))) {
            continue;
        }
        for (NoteOnEvent *on : notesIn(variant, ch, entry, entry + span)) {
            // with another resolution a note at the very end can round onto
            // the next section's first tick
            if (GeneratedSplice::targetTick(on->midiTime() - entry, variantTpq, songTpq, start) >= end) {
                continue;
            }
            TrackImport::Track &t = byTarget[target];
            t.existing = tracks.value(target);
            t.events.append(on);
            channelOf.insert(on, target);
            ++placed;
        }
    }
    if (byTarget.isEmpty()) {
        return 0;
    }
    const QVector<TrackImport::Track> entries = byTarget.values();
    int skipped = 0;
    TrackImport::Options options;
    options.oneNotePerOnset = true;
    if (rangeReplaced) {
        options.ignoreFrom = start; // what the range held is replaced, not doubled
        options.ignoreTo = end;
    }
    options.skippedNotes = &skipped;
    TrackImport::apply(
        song, entries, label,
        [=](int tick) {
            return qMin(end, GeneratedSplice::targetTick(tick - entry, variantTpq, songTpq, start));
        },
        [channelOf](MidiEvent *ev) { return channelOf.value(ev, ev->channel()); }, {}, options);
    return placed - skipped;
}

QSet<int> SongAssembly::composedChannels(const GeneratedSplice::Analysis &variant, const BandLayout &layout,
                                         const QSet<int> &onlyChannels) {
    // the same decision as placeComposed(), on the analysis instead of the file
    auto placed = [&onlyChannels](int target) {
        return target >= 0 && (onlyChannels.isEmpty() || onlyChannels.contains(target));
    };
    QSet<int> out;
    if (layout.drums && placed(9)) {
        out.insert(9);
    }
    QMap<int, int> variantPrograms;
    for (const GeneratedSplice::NoteInfo &n : variant.notes) {
        if (n.channel != 9 && n.channel >= 0 && n.channel < 16) {
            variantPrograms.insert(n.channel, variant.programs.value(n.channel, 0));
        }
    }
    const QHash<int, int> assigned = layout.assign(variantPrograms);
    for (auto it = assigned.constBegin(); it != assigned.constEnd(); ++it) {
        if (placed(it.value())) {
            out.insert(it.key());
        }
    }
    return out;
}

int SongAssembly::placeContinuation(MidiFile *song, const GeneratedSplice::Plan &plan,
                                    const MidiSnippet::Result &prompt,
                                    const QHash<int, MidiTrack *> &tracks, int start, int end,
                                    const QString &label, int shift, const QSet<int> &onlyChannels,
                                    bool rangeReplaced) {
    if (!song || !plan.ok || end <= start) {
        return 0;
    }
    const int songTpq = song->ticksPerQuarter();
    const int generatedTpq = plan.generatedTpq;
    const int windowStart = prompt.startTick;
    auto toSong = [=](int tick) {
        return GeneratedSplice::targetTick(tick, generatedTpq, songTpq, windowStart) + shift;
    };
    QVector<TrackImport::Track> entries;
    int placed = 0;
    for (const TrackImport::Track &t : plan.tracks) {
        MidiTrack *track = tracks.value(t.assignedChannel, nullptr);
        if (!track || (!onlyChannels.isEmpty() && !onlyChannels.contains(t.assignedChannel))) {
            continue;
        }
        TrackImport::Track entry;
        entry.existing = track;
        for (MidiEvent *ev : t.events) {
            const int at = toSong(ev->midiTime());
            if (at >= start && at < end) {
                entry.events.append(ev);
            }
        }
        if (!entry.events.isEmpty()) {
            placed += entry.events.size();
            entries.append(entry);
        }
    }
    if (entries.isEmpty()) {
        return 0;
    }
    const QHash<MidiEvent *, int> channelOf = plan.channelOf;
    int skipped = 0;
    TrackImport::Options options;
    options.oneNotePerOnset = true;
    if (rangeReplaced) {
        options.ignoreFrom = start; // what the range held is replaced, not doubled
        options.ignoreTo = end;
    }
    options.skippedNotes = &skipped;
    TrackImport::apply(
        song, entries, label, [=](int tick) { return qMin(end, toSong(tick)); },
        [channelOf](MidiEvent *ev) { return channelOf.value(ev, ev->channel()); }, {}, options);
    return placed - skipped;
}

int SongAssembly::repeatSection(MidiFile *song, int from, int to, int at, int transpose,
                                const QString &label, const QSet<int> &onlyChannels) {
    if (!song || to <= from) {
        return 0;
    }
    QMap<MidiTrack *, TrackImport::Track> byTrack;
    int copied = 0;
    for (int ch = 0; ch < 16; ++ch) {
        if (!onlyChannels.isEmpty() && !onlyChannels.contains(ch)) {
            continue;
        }
        for (NoteOnEvent *on : notesIn(song, ch, from, to)) {
            TrackImport::Track &t = byTrack[on->track()];
            t.existing = on->track();
            t.events.append(on);
            ++copied;
        }
    }
    if (byTrack.isEmpty()) {
        return 0;
    }
    const int end = at + (to - from);
    const QVector<TrackImport::Track> entries = byTrack.values();
    TrackImport::apply(
        song, entries, label,
        [=](int tick) { return qMin(end, tick - from + at); }, {},
        [transpose](MidiEvent *ev) {
            NoteOnEvent *on = dynamic_cast<NoteOnEvent *>(ev);
            if (on && transpose != 0 && on->channel() != 9) {
                on->setNote(qBound(0, on->note() + transpose, 127));
            }
        });
    return copied;
}

QVector<double> SongAssembly::pitchClassProfile(MidiFile *song, int from, int to, const QSet<int> &exceptChannels) {
    QVector<double> profile(12, 0.0);
    if (!song || to <= from) {
        return {};
    }
    bool any = false;
    for (int ch = 0; ch < 16; ++ch) {
        if (ch == 9 || exceptChannels.contains(ch)) {
            continue;
        }
        // A note held from any earlier bar still sounds in the range (a pad or
        // an organ point can last longer than any fixed look-back): every note
        // that starts before the range's end counts with the part inside it.
        for (NoteOnEvent *on : notesIn(song, ch, 0, to)) {
            const int s = qMax(from, on->midiTime());
            const int e = qMin(to, on->offEvent()->midiTime());
            if (e > s) {
                profile[on->note() % 12] += double(e - s);
                any = true;
            }
        }
    }
    return any ? profile : QVector<double>();
}

int SongAssembly::addMarkers(MidiFile *song, const QList<QPair<int, QString>> &markers,
                             const QString &label) {
    if (!song || markers.isEmpty() || !song->track(0)) {
        return 0;
    }
    MidiChannel *meta = song->channel(16);
    song->protocol()->startNewAction(label);
    ProtocolEntry *snapshot = meta->copy();
    for (const QPair<int, QString> &m : markers) {
        auto *marker = new TextEvent(16, song->track(0));
        marker->setFile(nullptr); // the setters' undo records go nowhere - the snapshot covers it
        marker->setType(TextEvent::MARKER);
        marker->setText(m.second);
        marker->setFile(song);
        meta->insertEvent(marker, m.first, false);
    }
    meta->protocol(snapshot, meta);
    song->protocol()->endAction();
    return int(markers.size());
}

int SongAssembly::notesStartingIn(MidiFile *song, int from, int to, const QSet<int> &onlyChannels) {
    int count = 0;
    if (!song || to <= from) {
        return 0;
    }
    for (int ch = 0; ch < 16; ++ch) {
        if (!onlyChannels.isEmpty() && !onlyChannels.contains(ch)) continue;
        count += int(notesIn(song, ch, from, to).size());
    }
    return count;
}

int SongAssembly::emptyBarsAtEnd(MidiFile *song, int from, int to, int ticksPerBar, const QSet<int> &onlyChannels) {
    if (!song || to <= from || ticksPerBar <= 0) {
        return 0;
    }
    const int bars = qMax(1, int(std::lround(double(to - from) / double(ticksPerBar))));
    int lastPitched = -1, lastDrum = -1;
    for (int ch = 0; ch < 16; ++ch) {
        if (!onlyChannels.isEmpty() && !onlyChannels.contains(ch)) continue;
        for (NoteOnEvent *on : notesIn(song, ch, from, to)) {
            if (ch == 9) {
                lastDrum = qMax(lastDrum, (on->midiTime() - from) / ticksPerBar);
                continue;
            }
            // a held note covers the bars it sounds in (as the score counts it)
            const int last = qMax(on->midiTime(), qMin(to, on->offEvent()->midiTime()) - 1);
            lastPitched = qMax(lastPitched, (last - from) / ticksPerBar);
        }
    }
    const int lastBar = qMin(bars - 1, lastPitched >= 0 ? lastPitched : lastDrum);
    return qBound(0, bars - 1 - lastBar, bars);
}

QHash<int, MidiTrack *> SongAssembly::tracksByChannel(MidiFile *file, int from, int to) {
    QHash<int, MidiTrack *> out;
    if (!file) {
        return out;
    }
    const QList<MidiTrack *> trackList = *file->tracks();
    auto mostNotes = [file, &trackList](int ch, int a, int b) {
        QHash<MidiTrack *, int> count;
        for (NoteOnEvent *on : notesIn(file, ch, a, b)) {
            if (on->track()) ++count[on->track()];
        }
        // a tie goes to the lower track index - the same track every time,
        // not whichever the hash happens to list first
        MidiTrack *best = nullptr;
        int bestIndex = INT_MAX;
        for (auto it = count.constBegin(); it != count.constEnd(); ++it) {
            const int index = int(trackList.indexOf(it.key()));
            const int at = index < 0 ? INT_MAX - 1 : index;
            if (!best || it.value() > count.value(best) || (it.value() == count.value(best) && at < bestIndex)) {
                best = it.key();
                bestIndex = at;
            }
        }
        return best;
    };
    for (int ch = 0; ch < 16; ++ch) {
        MidiTrack *best = mostNotes(ch, from, to);
        if (!best) {
            best = mostNotes(ch, 0, INT_MAX); // plays elsewhere in the document
        }
        if (!best) {
            // a track assigned the channel - the first track (song-wide data) last
            for (int i = 1; i <= trackList.size() && !best; ++i) {
                MidiTrack *t = trackList.at(i % trackList.size());
                if (t->assignedChannel() == ch) best = t;
            }
        }
        if (best) out.insert(ch, best);
    }
    return out;
}

int SongAssembly::tickOfBar(MidiFile *file, int bar) {
    return file ? file->startTickOfMeasure(qMax(1, bar)) : 0;
}

int SongAssembly::freeChannel(MidiFile *file, bool drums) {
    if (!file) {
        return -1;
    }
    auto used = [file](int ch) {
        for (MidiTrack *t : *file->tracks()) {
            if (t->assignedChannel() == ch) return true;
        }
        return !file->channel(ch)->eventMap()->isEmpty();
    };
    if (drums) {
        return used(9) ? -1 : 9;
    }
    for (int ch = 0; ch < 16; ++ch) {
        if (ch != 9 && !used(ch)) return ch;
    }
    return -1;
}

int SongAssembly::removeNotes(MidiFile *song, int from, int to, const QString &label,
                              const std::function<void(const QList<MidiEvent *> &)> &beforeRemoval,
                              const QSet<int> &onlyChannels) {
    if (!song || to <= from) {
        return 0;
    }
    QMap<int, QList<NoteOnEvent *>> byChannel;
    QList<MidiEvent *> all;
    for (int ch = 0; ch < 16; ++ch) {
        if (!onlyChannels.isEmpty() && !onlyChannels.contains(ch)) continue;
        const QList<NoteOnEvent *> notes = notesIn(song, ch, from, to);
        if (!notes.isEmpty()) {
            byChannel.insert(ch, notes);
            for (NoteOnEvent *on : notes) all.append(on);
        }
    }
    if (all.isEmpty()) {
        return 0;
    }
    song->protocol()->startNewAction(label);
    if (beforeRemoval) {
        beforeRemoval(all);
    }
    // one snapshot per channel, not one per note
    for (auto it = byChannel.constBegin(); it != byChannel.constEnd(); ++it) {
        MidiChannel *channel = song->channel(it.key());
        ProtocolEntry *snapshot = channel->copy();
        for (NoteOnEvent *on : it.value()) {
            channel->removeEvent(on, false); // its note-off goes with it
        }
        channel->protocol(snapshot, channel);
    }
    song->protocol()->endAction();
    return int(all.size());
}
