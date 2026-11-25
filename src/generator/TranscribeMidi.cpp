#include "TranscribeMidi.h"

#include <QMap>
#include <QStringList>

#include <algorithm>
#include <cmath>

using MuScriptorTokens::Note;

namespace TranscribeMidi {

namespace {

constexpr double kDrumHitBeats = 1.0 / 32.0;   // the original's length of a drum hit

/** The key a note's track is made for: its program, drums as their own. A
 *  pitched note on the drum "program" belongs to the drums as well; one on the
 *  model's program past it (129) stays a pitched note, as the notes have it. */
int trackKey(bool drum, int program) {
    return drum || program == MuScriptorTokens::kDrumProgram ? MuScriptorTokens::kDrumProgram : program;
}

void appendVarLen(QByteArray &out, quint32 value) {
    char bytes[5];
    int n = 0;
    bytes[n++] = char(value & 0x7F);
    while ((value >>= 7) != 0) bytes[n++] = char((value & 0x7F) | 0x80);
    while (n > 0) out.append(bytes[--n]);
}

void appendBE(QByteArray &out, quint32 value, int bytes) {
    for (int i = bytes - 1; i >= 0; --i) out.append(char((value >> (8 * i)) & 0xFF));
}

void appendMeta(QByteArray &track, quint32 delta, int type, const QByteArray &data) {
    appendVarLen(track, delta);
    track.append(char(0xFF));
    track.append(char(type));
    appendVarLen(track, quint32(data.size()));
    track.append(data);
}

void appendChunk(QByteArray &file, QByteArray track) {
    appendMeta(track, 0, 0x2F, QByteArray());  // end of track
    file.append("MTrk");
    appendBE(file, quint32(track.size()), 4);
    file.append(track);
}

struct Message {
    int tick = 0;
    bool on = false;
    int pitch = 0;
    int velocity = 0;
};

/** A tempo or a time signature of the conductor track. */
struct ConductorChange {
    int tick = 0;
    bool meter = false;
    int value = 0;   ///< beats in a bar, or microseconds per quarter
};

QByteArray timeSignature(int beatsPerBar) {
    QByteArray meter;
    meter.append(char(qBound(1, beatsPerBar, 255)));
    meter.append(QByteArray::fromHex("021808"));   // quarters, the usual clock values
    return meter;
}

struct Layout {
    QList<Track> tracks;
    QMap<int, int> trackOf;  ///< track key -> index in tracks
};

Layout layoutOf(const QList<TimedNote> &notes) {
    // the instruments in the order they first play, with their note counts
    QList<int> keys;
    QMap<int, int> count;
    for (const TimedNote &n : notes) {
        const int key = trackKey(n.drum, n.program);
        if (!count.contains(key)) keys << key;
        ++count[key];
    }
    // One channel sounds one program at a time: past the fifteen channels the
    // instruments with the fewest notes share one track (and its program) rather
    // than tracks of their own whose program changes clash on a shared channel.
    QList<int> ranked;
    for (int key : keys)
        if (key != MuScriptorTokens::kDrumProgram) ranked << key;
    QList<int> shared;
    if (ranked.size() > kPitchedChannels) {
        std::stable_sort(ranked.begin(), ranked.end(), [&count](int a, int b) { return count.value(a) > count.value(b); });
        shared = ranked.mid(kPitchedChannels - 1);
    }
    Layout layout;
    QList<int> free{0, 1, 2, 3, 4, 5, 6, 7, 8, 10, 11, 12, 13, 14, 15};
    int sharedIndex = -1;
    for (int key : keys) {
        const bool inShared = shared.contains(key);
        if (inShared && sharedIndex >= 0) {
            layout.trackOf.insert(key, sharedIndex);
            continue;
        }
        Track t;
        t.drums = key == MuScriptorTokens::kDrumProgram;
        t.channel = t.drums ? 9 : (free.isEmpty() ? 15 : free.takeFirst());
        if (inShared) {
            t.program = shared.first();   // the one with the most notes sounds
            t.programs = shared;
            t.name = sharedTrackName();
            sharedIndex = int(layout.tracks.size());
        } else {
            t.program = t.drums ? 0 : key;
            const QString id = MuScriptorTokens::instrumentIdForProgram(key, t.drums);
            t.name = id.isEmpty() ? QStringLiteral("Program %1").arg(key) : MuScriptorTokens::instrumentLabel(id);
        }
        layout.trackOf.insert(key, int(layout.tracks.size()));
        layout.tracks << t;
    }
    for (auto it = count.constBegin(); it != count.constEnd(); ++it) layout.tracks[layout.trackOf.value(it.key())].notes += it.value();
    return layout;
}

/** The file of notes in ticks; drum hits are written as 32nd notes, cut where
 *  the same drum hits again. \a meters: (tick, beats in a bar), the first at
 *  tick 0; empty = no time signature. */
QByteArray writeTicks(const QList<TimedNote> &notes, const std::vector<std::pair<int, int>> &tempoChanges,
                      const std::vector<std::pair<int, int>> &meters, const QStringList &markers,
                      const Options &options) {
    const Layout layout = layoutOf(notes);
    const QList<Track> &tracks = layout.tracks;
    const QMap<int, int> &indexOf = layout.trackOf;

    QByteArray file("MThd");
    appendBE(file, 6, 4);
    appendBE(file, 1, 2);
    appendBE(file, quint32(tracks.size() + 1), 2);
    appendBE(file, quint32(options.ticksPerQuarter), 2);

    QByteArray conductor;
    if (!options.title.isEmpty()) appendMeta(conductor, 0, 0x03, options.title.toUtf8());
    // the time signature the file starts with comes before the markers, as the original
    // writes it; the later ones go between the tempo changes, at their ticks
    std::vector<ConductorChange> changes;
    for (const auto &meter : meters) {
        if (meter.first <= 0 && changes.empty()) appendMeta(conductor, 0, 0x58, timeSignature(meter.second));
        else changes.push_back({meter.first, true, meter.second});
    }
    for (const QString &marker : markers) appendMeta(conductor, 0, 0x06, marker.toUtf8());
    for (const auto &change : tempoChanges) changes.push_back({change.first, false, change.second});
    // a bar's new length before its tempo on a shared tick
    std::stable_sort(changes.begin(), changes.end(), [](const ConductorChange &a, const ConductorChange &b) {
        if (a.tick != b.tick) return a.tick < b.tick;
        return a.meter && !b.meter;
    });
    int tick = 0;
    for (const ConductorChange &change : changes) {
        const quint32 delta = quint32(std::max(0, change.tick - tick));
        if (change.meter) {
            appendMeta(conductor, delta, 0x58, timeSignature(change.value));
        } else {
            QByteArray tempo;
            appendBE(tempo, quint32(qBound(1, change.value, 0xFFFFFF)), 3);
            appendMeta(conductor, delta, 0x51, tempo);
        }
        tick = std::max(tick, change.tick);
    }
    appendChunk(file, conductor);

    const int drumTicks = std::max(1, options.ticksPerQuarter / 8);
    for (int t = 0; t < tracks.size(); ++t) {
        const Track &info = tracks[t];
        QList<Message> messages;
        QMap<int, int> lastDrumOff;  // pitch -> index of its last note-off in messages
        for (const TimedNote &n : notes) {
            if (indexOf.value(trackKey(n.drum, n.program)) != t) continue;
            const int pitch = qBound(0, n.pitch, 127);
            const int on = std::max(0, n.on);
            const int off = info.drums ? on + drumTicks : std::max(on + 1, n.off);
            // a drum hit, or in the shared track another instrument's note of the same
            // pitch: one channel cannot hold the key twice, the earlier note ends
            if (info.drums || !info.programs.isEmpty()) {
                const auto prev = lastDrumOff.constFind(pitch);
                if (prev != lastDrumOff.constEnd() && messages[prev.value()].tick > on) {
                    const int prevOn = messages[prev.value() - 1].tick;
                    if (prevOn == on) {
                        // struck twice at once: one note on the key, as long and as loud as
                        // the longer and the louder of the two (a cut would leave one tick)
                        messages[prev.value()].tick = std::max(messages[prev.value()].tick, off);
                        messages[prev.value() - 1].velocity =
                            std::max(messages[prev.value() - 1].velocity, velocityFor(n.votes, options));
                        continue;
                    }
                    messages[prev.value()].tick = std::max(prevOn + 1, on);
                }
                lastDrumOff[pitch] = int(messages.size()) + 1;
            }
            messages.append({on, true, pitch, velocityFor(n.votes, options)});
            messages.append({off, false, pitch, 0});
        }
        // note-offs first on a shared tick: a repeated note ends before it starts again
        std::stable_sort(messages.begin(), messages.end(), [](const Message &a, const Message &b) {
            if (a.tick != b.tick) return a.tick < b.tick;
            return !a.on && b.on;
        });

        QByteArray track;
        appendMeta(track, 0, 0x03, info.name.toUtf8());
        if (!info.drums) {
            appendVarLen(track, 0);
            track.append(char(0xC0 | info.channel));
            // a program past General MIDI's (the model's 129) sounds as a piano, not as the last one
            track.append(char(info.program >= 0 && info.program <= 127 ? info.program : 0));
        }
        int at = 0;
        for (const Message &m : messages) {
            appendVarLen(track, quint32(m.tick - at));
            at = m.tick;
            track.append(char((m.on ? 0x90 : 0x80) | info.channel));
            track.append(char(m.pitch));
            track.append(char(m.on ? m.velocity : 0));
        }
        appendChunk(file, track);
    }
    return file;
}

QList<TimedNote> fixedTicks(const QList<Note> &notes, const Options &options) {
    QList<TimedNote> out;
    out.reserve(notes.size());
    for (const Note &n : notes)
        out.append({n.drum, n.program, n.pitch, tickOf(n.onset, options), tickOf(n.offset, options), n.votes});
    return out;
}

/** midi.py's quantized_notes: onto a grid of \a step beats, \a strength of the way. */
QList<Note> quantized(const QList<Note> &notes, double step, double strength) {
    const auto snap = [step](double t) { return std::nearbyint(t / step) * step; };
    QList<Note> out;
    out.reserve(notes.size());
    for (Note n : notes) {
        const double onset = snap(n.onset);
        // a note shorter than half a step would round to nothing: the grid's shortest length
        const double offset = std::max(snap(n.offset), onset + step);
        n.onset += strength * (onset - n.onset);
        n.offset += strength * (offset - n.offset);
        out << n;
    }
    return MuScriptorTokens::trimOverlaps(out);   // the bumped short ones may overlap now
}

} // namespace

int velocityFor(int votes, const Options &options) {
    const int full = qBound(1, options.velocity, 127);
    if (options.readings <= 1 || votes <= 0 || votes >= options.readings) return full;
    const double share = 0.4 + 0.6 * double(votes - 1) / double(options.readings - 1);
    return qBound(1, int(std::nearbyint(full * share)), 127);
}

int tickOf(double seconds, const Options &options) {
    const double quarters = seconds * options.bpm / 60.0;
    return int(std::max(0.0, std::nearbyint(quarters * options.ticksPerQuarter)));
}

QList<Track> layout(const QList<Note> &notes) {
    QList<TimedNote> timed;
    timed.reserve(notes.size());
    for (const Note &n : notes) timed.append({n.drum, n.program, n.pitch, 0, 0, 0});
    return layoutOf(timed).tracks;
}

QList<Track> layout(const Timed &timed) {
    return layoutOf(timed.notes).tracks;
}

QByteArray write(const QList<Note> &notes, const Options &options) {
    const int tempo = int(std::nearbyint(60000000.0 / std::max(1.0, options.bpm)));
    const int beatsPerBar = options.beatsPerBar > 0 ? options.beatsPerBar : 4;
    return writeTicks(fixedTicks(notes, options), {{0, tempo}}, {{0, beatsPerBar}}, QStringList(), options);
}

Timed layoutTimed(const QList<Note> &notesIn, const BeatGrid::Grid *detected, const BeatGrid::Options &gridOptions,
                  int ticksPerQuarter) {
    Timed timed;
    std::vector<double> onsets;
    onsets.reserve(size_t(notesIn.size()));
    for (const Note &n : notesIn) onsets.push_back(n.onset);
    timed.grid = BeatGrid::resolve(detected, gridOptions, onsets);
    const BeatGrid::Grid &grid = timed.grid;

    // the notes onto the beats: back by their measured lag (may go negative - the bar
    // offset covers that), then from seconds to beats of the score
    const double delay = grid.onsetDelay;
    QList<Note> notes = notesIn;
    double earliest = -delay;
    for (Note &n : notes) {
        if (delay != 0.0) {
            n.onset -= delay;
            n.offset -= delay;
        }
        earliest = std::min(earliest, n.onset);
    }
    const BeatGrid::Timeline timeline = BeatGrid::timelineFor(grid, earliest);
    for (Note &n : notes) {
        n.onset = timeline.beatsAt(n.onset);
        n.offset = timeline.beatsAt(n.offset);
    }
    if (gridOptions.quantize && grid.subdivision > 0) {
        notes = quantized(notes, 1.0 / grid.subdivision, gridOptions.strength);
        // the file says so: a check against the recording must allow for the moved starts
        if (gridOptions.strength > 0.0) {
            timed.snapSubdivision = grid.subdivision;
            timed.snapStrength = gridOptions.strength;
        }
    }

    timed.tempoChanges = timeline.tempoChanges(ticksPerQuarter);
    timed.beatsPerBar = grid.beatsPerBar;
    // the bars of another length that keep the bar lines on the downbeats (bar lines
    // sit on whole beats: the ticks are exact)
    for (const std::pair<int, int> &meter : timeline.meters)
        if (meter.first > 0 || meter.second != grid.beatsPerBar)
            timed.meterChanges.push_back({meter.first * ticksPerQuarter, meter.second});
    timed.barShifts = timeline.barShifts;
    // where the recording's 0 s plays in the file
    timed.barOffset = -timeline.secondsAt(0.0);
    if (timed.barOffset == 0.0) timed.barOffset = 0.0;   // no negative zero
    timed.notes.reserve(notes.size());
    for (const Note &n : notes) {
        const int on = int(std::nearbyint(n.onset * ticksPerQuarter));
        const int off = int(std::nearbyint((n.drum ? n.onset + kDrumHitBeats : n.offset) * ticksPerQuarter));
        timed.notes.append({n.drum, n.program, n.pitch, on, off, n.votes});
    }
    return timed;
}

QByteArray writeTimed(const Timed &timed, const Options &options) {
    QStringList markers;
    if (timed.barOffset != 0.0) markers << QStringLiteral("muscriptor:bar_offset=%1").arg(timed.barOffset, 0, 'f', 4);
    if (timed.grid.onsetDelay != 0.0)
        markers << QStringLiteral("muscriptor:onset_delay=%1").arg(timed.grid.onsetDelay, 0, 'f', 4);
    if (timed.snapSubdivision > 0 && timed.snapStrength > 0.0)
        markers << snapMarker(timed.snapSubdivision, timed.snapStrength);
    std::vector<std::pair<int, int>> meters;
    if (timed.beatsPerBar > 0) {
        meters.push_back({0, timed.beatsPerBar});
        for (const std::pair<int, int> &change : timed.meterChanges) {
            if (change.second <= 0) continue;
            if (change.first <= 0) meters.front().second = change.second;   // the very first bar is the odd one
            else meters.push_back(change);
        }
    }
    return writeTicks(timed.notes, timed.tempoChanges, meters, markers, options);
}

namespace {
const QLatin1String kSnapMarker("muscriptor:snap=1/");
} // namespace

QString snapMarker(int subdivision, double strength) {
    return kSnapMarker + QString::number(qMax(1, subdivision)) + QLatin1Char(',')
           + QString::number(qBound(0.0, strength, 1.0), 'f', 2);
}

bool parseSnapMarker(const QString &text, int *subdivision, double *strength) {
    if (!text.startsWith(kSnapMarker)) return false;
    const QStringList parts = text.mid(kSnapMarker.size()).trimmed().split(QLatin1Char(','));
    if (parts.size() != 2) return false;
    bool okSteps = false, okStrength = false;
    const int steps = parts.at(0).trimmed().toInt(&okSteps);
    const double share = parts.at(1).trimmed().toDouble(&okStrength);
    // a hand-edited marker must not widen the check without bound
    if (!okSteps || !okStrength || steps < 1 || steps > 64 || share <= 0.0 || share > 1.0) return false;
    if (subdivision) *subdivision = steps;
    if (strength) *strength = share;
    return true;
}

} // namespace TranscribeMidi
