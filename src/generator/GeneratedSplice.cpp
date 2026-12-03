#include "GeneratedSplice.h"

#include "../midi/MidiChannel.h"
#include "../midi/MidiFile.h"
#include "../midi/MidiTrack.h"
#include "../midi/TrackNames.h"
#include "../MidiEvent/NoteOnEvent.h"
#include "../MidiEvent/OffEvent.h"
#include "../MidiEvent/ProgChangeEvent.h"

#include <QCoreApplication>
#include <QMap>
#include <QPair>
#include <QRegularExpression>
#include <QSet>

#include <algorithm>
#include <cmath>
#include <limits>

namespace {

struct OutNote {
    int tick = 0;
    int channel = 0;
    int pitch = 0;
    int velocity = 0;
    int duration = 0;
    int trackIndex = -1;
    NoteOnEvent *event = nullptr; // plan() only
    bool isPrompt = false;
    int target = -1;              // document channel, -1 = cannot be mapped back
};

struct MatchStats {
    int found = 0;
    int missing = 0;
};

// The translation context of this unit's texts (a namespace has no tr() of its
// own; Q_DECLARE_TR_FUNCTIONS also tells lupdate the context).
struct Tr {
    Q_DECLARE_TR_FUNCTIONS(GeneratedSplice)
};

// The splice decision shared by plan() and analyze(): prompt notes found in
// the output (same pitch, start within 1/16 beat - the model's grid, nearest
// unmatched candidate wins; drums only with drums) are flagged isPrompt;
// every other note gets the document channel it belongs to. Each prompt match
// votes "output channel X is document channel Y"; an output channel without a
// prompt note is mapped by its program (an instrument announced in the prompt
// - a seeded channel - has no notes to vote with), else by the track order -
// never across the drum channel. midi-composer numbers the prompt's channels
// anew and orders its tracks by those numbers (MidiSnippet::modelTrackOrder:
// the drums behind up to nine pitched channels); an output in the document's
// own channels (Orpheus, rewritten by OrpheusConvert) keeps the snippet's
// order. `out` must be sorted by tick; \a outPrograms = output channel -> its
// first program change.
MatchStats matchAndMap(QList<OutNote> &out, const MidiSnippet::Result &prompt, int generatedTpq,
                       const QHash<int, int> &outPrograms) {
    MatchStats stats;
    const int srcTpq = prompt.ticksPerQuarter > 0 ? prompt.ticksPerQuarter : 192;
    const double tolerance = double(generatedTpq) / 16.0 + 0.5;
    // Which track order the output has: midi-composer's renumbering shows as
    // notes on a channel the prompt does not have but the remap gives out.
    QSet<int> outChannels;
    for (const OutNote &o : out) {
        outChannels.insert(o.channel);
    }
    const QHash<int, int> remap = MidiSnippet::modelChannels(prompt.channels);
    QSet<int> remapValues;
    for (int value : remap) {
        remapValues.insert(value);
    }
    bool renumbered = false;
    for (int ch : outChannels) {
        renumbered = renumbered || (!prompt.channels.contains(ch) && remapValues.contains(ch));
    }
    const QList<int> trackOrder = renumbered ? MidiSnippet::modelTrackOrder(prompt.channels) : prompt.channels;
    QHash<int, QHash<int, int>> votes; // output channel -> document channel -> count
    QList<MidiSnippet::PromptNote> promptNotes = prompt.notes;
    std::sort(promptNotes.begin(), promptNotes.end(),
              [](const MidiSnippet::PromptNote &a, const MidiSnippet::PromptNote &b) {
                  return a.tick < b.tick;
              });
    for (const MidiSnippet::PromptNote &pn : promptNotes) {
        const double expected = double(pn.tick) * double(generatedTpq) / double(srcTpq);
        // Instruments in unison share pitch and tick: among equally close
        // candidates the one on this channel's own output track wins, so the
        // votes do not swap the doubled instruments.
        const int promptTrack = int(trackOrder.indexOf(pn.channel)) + 1;
        const bool drumNote = pn.channel == 9;
        int best = -1;
        double bestDistance = tolerance;
        bool bestOnTrack = false;
        // Only notes within the tolerance can match and `out` is sorted by
        // tick, so the search begins at the first of them. A continuation
        // repeats the whole prompt before its new part: scanned from the
        // file's start for every prompt note, a long prompt costs the square
        // of its length - for every variant, on the UI thread.
        const auto first = std::lower_bound(out.cbegin(), out.cend(), expected - tolerance,
                                            [](const OutNote &o, double tick) { return double(o.tick) < tick; });
        for (int i = int(first - out.cbegin()); i < out.size(); ++i) {
            const OutNote &o = out.at(i);
            if (double(o.tick) > expected + tolerance) {
                break; // sorted by tick
            }
            if (o.isPrompt || o.pitch != pn.pitch || (o.channel == 9) != drumNote) {
                continue; // a drum key is no pitch: drums match drums only
            }
            const double d = std::fabs(double(o.tick) - expected);
            const bool onTrack = promptTrack > 0 && o.trackIndex == promptTrack;
            if (d < bestDistance || (d == bestDistance && (onTrack || !bestOnTrack))) {
                bestDistance = d;
                best = i;
                bestOnTrack = onTrack;
            }
        }
        if (best < 0) {
            ++stats.missing;
            continue;
        }
        out[best].isPrompt = true;
        ++stats.found;
        votes[out[best].channel][pn.channel]++;
    }

    QHash<int, int> channelMap;
    for (auto it = votes.constBegin(); it != votes.constEnd(); ++it) {
        int bestChannel = -1, bestCount = 0;
        for (auto v = it.value().constBegin(); v != it.value().constEnd(); ++v) {
            if (v.value() > bestCount || (v.value() == bestCount && v.key() < bestChannel)) {
                bestCount = v.value();
                bestChannel = v.key();
            }
        }
        if (bestChannel >= 0) {
            channelMap.insert(it.key(), bestChannel);
        }
    }
    // By program: drums to drums; a pitched channel to the prompt channel with
    // the same program that no vote claimed yet.
    QSet<int> claimed;
    for (int ch : channelMap) {
        claimed.insert(ch);
    }
    // In channel order on both sides: of two channels with the same program,
    // which one gets which must not follow the hash order (it differs from
    // run to run, and two variants would split the same parts differently).
    QList<int> outOrder(outChannels.cbegin(), outChannels.cend());
    std::sort(outOrder.begin(), outOrder.end());
    QList<int> promptOrder = prompt.programs.keys();
    std::sort(promptOrder.begin(), promptOrder.end());
    for (int outCh : outOrder) {
        if (channelMap.contains(outCh)) {
            continue;
        }
        int target = -1;
        if (outCh == 9) {
            if (prompt.channels.contains(9) && !claimed.contains(9)) target = 9;
        } else if (outPrograms.contains(outCh)) {
            for (int ch : promptOrder) {
                if (ch != 9 && prompt.programs.value(ch) == outPrograms.value(outCh) && !claimed.contains(ch)) {
                    target = ch;
                    break;
                }
            }
        }
        if (target >= 0) {
            channelMap.insert(outCh, target);
            claimed.insert(target);
        }
    }
    for (OutNote &o : out) {
        if (o.isPrompt) {
            continue;
        }
        int target = channelMap.value(o.channel, -1);
        if (target < 0 && o.trackIndex >= 1 && o.trackIndex <= trackOrder.size()) {
            target = trackOrder.at(o.trackIndex - 1);
            if ((target == 9) != (o.channel == 9)) {
                // drums never become a pitched part, nor a pitched part drums
                target = o.channel == 9 && prompt.channels.contains(9) ? 9 : -1;
            }
        }
        o.target = target;
    }
    return stats;
}

void sortByTick(QList<OutNote> &out) {
    std::sort(out.begin(), out.end(), [](const OutNote &a, const OutNote &b) {
        return a.tick != b.tick ? a.tick < b.tick : a.pitch < b.pitch;
    });
}

// Minimal SMF reader (no MidiFile, no global state).
struct ParsedSmf {
    bool ok = false;
    int tpq = 0;
    int meterNumerator = 4;
    int meterDenominator = 4;
    QList<OutNote> notes;
    QHash<int, int> programs; // channel -> first program change
};

ParsedSmf parseSmf(const QByteArray &smf) {
    ParsedSmf p;
    const auto *b = reinterpret_cast<const unsigned char *>(smf.constData());
    const int n = smf.size();
    if (n < 14 || smf.left(4) != "MThd") {
        return p;
    }
    // Chunk lengths are unsigned 32 bit: a corrupt reply must not move the
    // read position outside the buffer.
    const auto chunkLength = [b](int at) {
        return (quint32(b[at]) << 24) | (quint32(b[at + 1]) << 16) | (quint32(b[at + 2]) << 8) | quint32(b[at + 3]);
    };
    const quint32 headerLength = chunkLength(4);
    if (headerLength > quint32(n - 8)) {
        return p;
    }
    p.tpq = (b[12] << 8) | b[13];
    if (p.tpq <= 0 || (p.tpq & 0x8000)) {
        return p; // SMPTE timing is not something the model writes
    }
    bool meterSeen = false;
    int pos = 8 + int(headerLength);
    int trackIndex = -1;
    while (pos + 8 <= n) {
        const QByteArray id = smf.mid(pos, 4);
        const int end = pos + 8 + int(qMin<quint32>(chunkLength(pos + 4), quint32(n - pos - 8)));
        int i = pos + 8;
        pos = end;
        if (id != "MTrk") {
            continue;
        }
        ++trackIndex;
        int tick = 0;
        int running = 0;
        QHash<int, QList<QPair<int, int>>> open; // (channel << 8 | pitch) -> [(tick, velocity)]
        auto readVlq = [&](int &value) {
            value = 0;
            for (int k = 0; k < 4 && i < end; ++k) {
                const int c = b[i++];
                value = (value << 7) | (c & 0x7F);
                if (!(c & 0x80)) {
                    return true;
                }
            }
            return false;
        };
        while (i < end) {
            int delta = 0;
            if (!readVlq(delta)) {
                break;
            }
            if (delta > std::numeric_limits<int>::max() - tick) {
                break; // a broken file's ticks would run past int
            }
            tick += delta;
            if (i >= end) {
                break;
            }
            const int status = b[i];
            if (status == 0xFF) {
                if (i + 1 >= end) {
                    break;
                }
                const int type = b[i + 1];
                i += 2;
                int len = 0;
                if (!readVlq(len) || i + len > end) {
                    break;
                }
                if (type == 0x58 && len >= 2 && !meterSeen) {
                    p.meterNumerator = qMax(1, int(b[i]));
                    p.meterDenominator = 1 << qMin(6, int(b[i + 1]));
                    meterSeen = true;
                }
                i += len;
                continue;
            }
            if (status == 0xF0 || status == 0xF7) {
                ++i;
                int len = 0;
                if (!readVlq(len)) {
                    break;
                }
                i += len;
                continue;
            }
            if (status & 0x80) {
                running = status;
                ++i;
            } else if (!running) {
                break;
            }
            const int type = running & 0xF0;
            const int channel = running & 0x0F;
            const int dataBytes = (type == 0xC0 || type == 0xD0) ? 1 : 2;
            if (i + dataBytes > end) {
                break;
            }
            const int d1 = b[i];
            const int d2 = dataBytes > 1 ? b[i + 1] : 0;
            i += dataBytes;
            const int key = (channel << 8) | d1;
            if (type == 0x90 && d2 > 0) {
                open[key].append(qMakePair(tick, d2));
            } else if (type == 0x80 || (type == 0x90 && d2 == 0)) {
                QList<QPair<int, int>> &list = open[key];
                if (!list.isEmpty()) {
                    const QPair<int, int> on = list.takeFirst();
                    OutNote note;
                    note.tick = on.first;
                    note.channel = channel;
                    note.pitch = d1;
                    note.velocity = on.second;
                    note.duration = qMax(1, tick - on.first);
                    note.trackIndex = trackIndex;
                    p.notes.append(note);
                }
            } else if (type == 0xC0 && !p.programs.contains(channel)) {
                p.programs.insert(channel, d1);
            }
        }
    }
    sortByTick(p.notes);
    p.ok = true;
    return p;
}

} // namespace

QString GeneratedSplice::baseTrackName(const QString &name) {
    static const QRegularExpression marks(QStringLiteral("(\\s+-\\s+gen\\s+v\\d+)+\\s*$"));
    return QString(name).remove(marks).trimmed();
}

int GeneratedSplice::targetTick(int tick, int generatedTpq, int targetTpq, int windowStart) {
    if (generatedTpq <= 0) {
        return windowStart + tick;
    }
    return windowStart
        + int(std::lround(double(tick) * double(targetTpq) / double(generatedTpq)));
}

GeneratedSplice::Plan GeneratedSplice::plan(MidiFile *generated, const MidiSnippet::Result &prompt,
                                            const QString &variantLabel) {
    Plan p;
    if (!generated) {
        p.error = Tr::tr("The variant could not be read.");
        return p;
    }
    p.generatedTpq = generated->ticksPerQuarter();

    QList<OutNote> out;
    for (int ch = 0; ch < 16; ++ch) {
        MidiChannel *channel = generated->channel(ch);
        QMultiMap<int, MidiEvent *> *map = channel ? channel->eventMap() : nullptr;
        if (!map) {
            continue;
        }
        for (auto it = map->begin(); it != map->end(); ++it) {
            NoteOnEvent *on = dynamic_cast<NoteOnEvent *>(it.value());
            if (!on || !on->offEvent()) {
                continue;
            }
            OutNote note;
            note.tick = it.key();
            note.channel = ch;
            note.pitch = on->note();
            note.trackIndex = on->track() ? generated->tracks()->indexOf(on->track()) : -1;
            note.event = on;
            out.append(note);
        }
    }
    sortByTick(out);
    QHash<int, int> outPrograms;
    for (int ch = 0; ch < 16; ++ch) {
        if (MidiChannel *channel = generated->channel(ch)) {
            for (MidiEvent *ev : channel->eventMap()->values()) {
                if (auto *pc = dynamic_cast<ProgChangeEvent *>(ev)) {
                    outPrograms.insert(ch, pc->program());
                    break;
                }
            }
        }
    }
    const MatchStats stats = matchAndMap(out, prompt, p.generatedTpq, outPrograms);
    p.promptNotesFound = stats.found;
    p.promptNotesMissing = stats.missing;

    QMap<int, QList<MidiEvent *>> byTarget;
    for (const OutNote &o : out) {
        if (o.isPrompt) {
            continue;
        }
        if (o.target < 0) {
            ++p.droppedNotes;
            continue;
        }
        byTarget[o.target].append(o.event);
        p.channelOf.insert(o.event, o.target);
        ++p.newNotes;
        if (p.firstNewTick < 0 || o.tick < p.firstNewTick) {
            p.firstNewTick = o.tick;
        }
        p.lastNewTick = qMax(p.lastNewTick, o.tick);
    }

    for (auto it = byTarget.constBegin(); it != byTarget.constEnd(); ++it) {
        TrackImport::Track t;
        // A track inserted by an earlier continuation is often the one the
        // prompt's window found: its name loses the old marks instead of
        // growing "Flute - gen v3 - gen v5 - gen v2".
        QString base = baseTrackName(prompt.trackNames.value(it.key()));
        if (base.isEmpty()) {
            base = TrackNames::channel(it.key()); // document content: English (Phase 54)
        }
        t.name = base + QStringLiteral(" - gen ") + variantLabel;
        t.assignedChannel = it.key();
        t.events = it.value();
        p.tracks.append(t);
    }
    if (p.tracks.isEmpty()) {
        p.error = p.droppedNotes > 0
            ? Tr::tr("The variant only added notes on instruments the prompt does not have.")
            : Tr::tr("The variant contains no new notes.");
        return p;
    }
    p.ok = true;
    return p;
}

GeneratedSplice::Analysis GeneratedSplice::analyze(const QByteArray &smf,
                                                   const MidiSnippet::Result *prompt) {
    Analysis a;
    ParsedSmf parsed = parseSmf(smf);
    if (!parsed.ok) {
        return a;
    }
    a.ticksPerQuarter = parsed.tpq;
    a.meterNumerator = parsed.meterNumerator;
    a.meterDenominator = parsed.meterDenominator;
    if (prompt) {
        const MatchStats stats = matchAndMap(parsed.notes, *prompt, parsed.tpq, parsed.programs);
        a.promptNotesFound = stats.found;
        a.promptNotesMissing = stats.missing;
        // The notes below carry document channels, so the instruments must be
        // keyed by them too: the output's own channel numbers (remapped by the
        // model: track n plays channel n-1) would name another instrument.
        a.programs = prompt->programs;
    } else {
        a.programs = parsed.programs;
    }
    for (const OutNote &o : parsed.notes) {
        if (o.isPrompt) {
            continue;
        }
        const int channel = prompt ? o.target : o.channel;
        if (channel < 0) {
            ++a.droppedNotes;
            continue;
        }
        if (prompt && !a.programs.contains(channel) && parsed.programs.contains(o.channel)) {
            a.programs.insert(channel, parsed.programs.value(o.channel)); // a prompt without programs
        }
        NoteInfo info;
        info.tick = o.tick;
        info.channel = channel;
        info.pitch = o.pitch;
        info.velocity = o.velocity;
        info.duration = o.duration;
        a.notes.append(info);
    }
    a.ok = true;
    return a;
}

GeneratedSplice::Summary GeneratedSplice::summarize(const QByteArray &smf) {
    Summary s;
    const ParsedSmf parsed = parseSmf(smf);
    if (!parsed.ok) {
        return s;
    }
    s.ticksPerQuarter = parsed.tpq;
    s.notes = parsed.notes.size();
    for (const OutNote &o : parsed.notes) {
        s.lastNoteTick = qMax(s.lastNoteTick, o.tick);
    }
    s.ok = true;
    return s;
}

// ---- what a voice does --------------------------------------------------------------

QList<int> GeneratedSplice::melodyLine(const QList<NoteInfo> &notes) {
    QMap<int, int> top; // onset -> highest pitch there
    for (const NoteInfo &n : notes) {
        auto it = top.find(n.tick);
        if (it == top.end()) top.insert(n.tick, n.pitch);
        else if (n.pitch > it.value()) it.value() = n.pitch;
    }
    return top.values();
}

int GeneratedSplice::loopPeriod(const QList<int> &line, int maxPeriod, double share) {
    const int n = int(line.size());
    for (int p = 1; p <= maxPeriod; ++p) {
        if (n < 2 * p || n - p < 4) {
            break; // too short to call it a loop
        }
        int same = 0;
        for (int i = 0; i + p < n; ++i) {
            if (line.at(i) == line.at(i + p)) ++same;
        }
        if (double(same) / double(n - p) >= share) {
            return p;
        }
    }
    return 0;
}

GeneratedSplice::DrumParts GeneratedSplice::drumParts(const QList<NoteInfo> &drums) {
    DrumParts d;
    for (const NoteInfo &n : drums) {
        switch (n.pitch) {
        case 35: case 36: ++d.kick; break;
        case 37: case 38: case 39: case 40: ++d.snare; break;
        case 42: case 44: case 46: ++d.hats; break;
        case 49: case 51: case 52: case 53: case 55: case 57: case 59: ++d.cymbals; break;
        case 41: case 43: case 45: case 47: case 48: case 50: ++d.toms; break;
        default: ++d.other; break;
        }
    }
    return d;
}

double GeneratedSplice::doubling(const QList<NoteInfo> &a, const QList<NoteInfo> &b, int tolerance) {
    if (a.isEmpty() || b.isEmpty()) return 0.0;
    // onset -> the pitch classes that start there, as bits
    QMap<int, int> aAt, bAt;
    for (const NoteInfo &n : a) aAt[n.tick] |= 1 << (((n.pitch % 12) + 12) % 12);
    for (const NoteInfo &n : b) bAt[n.tick] |= 1 << (((n.pitch % 12) + 12) % 12);
    const QMap<int, int> &others = bAt;
    int doubled = 0;
    for (auto it = aAt.constBegin(); it != aAt.constEnd(); ++it) {
        const int mine = it.value();
        if (mine & (mine - 1)) {
            continue; // a chord: harmony of its own, whatever the other voice plays
        }
        int theirs = 0;
        for (auto o = others.lowerBound(it.key() - tolerance); o != others.constEnd() && o.key() <= it.key() + tolerance;
             ++o) {
            theirs |= o.value();
        }
        // the same single pitch class, nothing added: a root under a chord
        // (theirs has more bits) is the bass doing its job, not a copy
        if (theirs == mine) {
            ++doubled;
        }
    }
    return double(doubled) / double(aAt.size());
}

GeneratedSplice::Metrics GeneratedSplice::metrics(const Analysis &a, const MetricsScope &scope) {
    Metrics m;
    m.ticksPerQuarter = a.ticksPerQuarter;
    m.meterNumerator = a.meterNumerator;
    m.meterDenominator = a.meterDenominator;
    m.programs = a.programs;
    m.promptNotesMissing = a.promptNotesMissing;
    m.droppedNotes = a.droppedNotes;
    const bool bounded = scope.endTick > scope.startTick;
    for (const NoteInfo &n : a.notes) {
        if (n.tick < scope.startTick || (bounded && n.tick >= scope.endTick)) {
            continue;
        }
        if (scope.placedOnly && !scope.channels.contains(n.channel)) {
            continue;
        }
        m.voices[n.channel].append(n);
        ++m.notes;
        m.firstTick = m.firstTick < 0 ? n.tick : qMin(m.firstTick, n.tick);
        m.lastTick = qMax(m.lastTick, n.tick);
    }
    m.drums = drumParts(m.voices.value(9));

    const int tolerance = qMax(1, a.ticksPerQuarter / 16);
    auto meanPitch = [](const QList<NoteInfo> &notes) {
        double sum = 0.0;
        for (const NoteInfo &n : notes) sum += n.pitch;
        return notes.isEmpty() ? 0.0 : sum / double(notes.size());
    };
    const QList<int> channels = m.voices.keys();
    for (int i = 0; i < channels.size(); ++i) {
        for (int j = i + 1; j < channels.size(); ++j) {
            const int x = channels.at(i), y = channels.at(j);
            if (x == 9 || y == 9) continue;
            const QList<NoteInfo> xs = m.voices.value(x);
            const QList<NoteInfo> ys = m.voices.value(y);
            if (xs.size() < 8 || ys.size() < 8) continue;
            // the upper voice doubles the lower one (an accompaniment the bass)
            const bool xUpper = meanPitch(xs) >= meanPitch(ys);
            VoicePair pair;
            pair.upper = xUpper ? x : y;
            pair.lower = xUpper ? y : x;
            pair.share = qMax(doubling(xs, ys, tolerance), doubling(ys, xs, tolerance));
            if (pair.share > m.strongestDoubling.share) {
                m.strongestDoubling = pair;
            }
            if (pair.share >= 0.5) {
                m.doublings.append(pair);
                continue;
            }
            pair.share = qMin(sameRhythm(xs, ys, tolerance), sameRhythm(ys, xs, tolerance));
            if (pair.share >= 0.8) {
                m.lockstep.append(pair);
            }
        }
    }
    return m;
}

double GeneratedSplice::sameRhythm(const QList<NoteInfo> &a, const QList<NoteInfo> &b, int tolerance) {
    if (a.isEmpty() || b.isEmpty()) return 0.0;
    QList<int> onsets;
    for (const NoteInfo &n : b) onsets << n.tick;
    std::sort(onsets.begin(), onsets.end());
    QSet<int> aOnsets;
    for (const NoteInfo &n : a) aOnsets.insert(n.tick);
    int shared = 0;
    for (int t : aOnsets) {
        const auto it = std::lower_bound(onsets.cbegin(), onsets.cend(), t - tolerance);
        if (it != onsets.cend() && *it <= t + tolerance) ++shared;
    }
    return aOnsets.isEmpty() ? 0.0 : double(shared) / double(aOnsets.size());
}
