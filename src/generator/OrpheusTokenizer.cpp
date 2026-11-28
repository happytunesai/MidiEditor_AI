#include "OrpheusTokenizer.h"

#include <QHash>

#include <algorithm>
#include <cmath>
#include <limits>
#include <map>
#include <tuple>
#include <utility>
#include <vector>

namespace OrpheusTokenizer {

namespace {

// A Python list element that is bytes (a text, sysex data): equal to no number.
constexpr qint64 kBytes = std::numeric_limits<qint64>::min();
constexpr qint64 kMaxDur = 4000;  // fix_escore_notes_durations' max_allowed_dur

// TMIDIX event names that matter here; the rest is Other.
enum Kind { NoteOff, NoteOn, ControlChange, PatchChange, SetTempo, Other, NoteEv };

// One event as TMIDIX keeps it: [name, time, *f]. time is a delta in an
// "opus", absolute in a "score". A score note is [note, start, dur, ch,
// pitch, vel] (+ patch once advanced_score_processor adds it).
struct Ev {
    Kind kind = Other;
    qint64 time = 0;
    QVector<qint64> f;
    int src = -1;  // note-on / note: index into the sources
};
using Track = QVector<Ev>;

long long pyRound(double x) {
    return static_cast<long long>(std::nearbyint(x));  // half to even, like Python's round()
}

int pyMod(qint64 v, int m) {
    return int(((v % m) + m) % m);
}

// _unshift_ber_int: an unfinished number reads as 0
qint64 ber(const unsigned char *b, int &i, int end) {
    if (i >= end) return 0;
    qint64 value = 0;
    while (true) {
        const unsigned char c = b[i++];
        value += c & 0x7F;
        if (!(c & 0x80)) return value;
        if (i >= end) return 0;
        if (value > (qint64(1) << 48)) value = qint64(1) << 48;  // garbage stays finite
        value <<= 7;
    }
}

// _decode(): one track chunk -> opus events. Where Python would raise on a
// truncated event, the track simply ends.
Track decodeTrack(const unsigned char *b, int i, int end, int trackIndex, QVector<Source> &sources) {
    Track events;
    int running = -1;
    qint64 tick = 0;
    while (i < end) {
        const qint64 delta = ber(b, i, end);
        tick += delta;
        if (i >= end) break;
        const int first = b[i++];
        Ev e;
        e.time = delta;
        bool eot = false;
        if (first < 0xF0) {  // a MIDI event
            if (first & 0x80) {
                running = first;
            } else {
                --i;  // running status: the byte is data
                if (running == -1) return {};  // "Running status not set; Aborting track."
            }
            const int command = running & 0xF0, ch = running & 0x0F;
            if (command == 0xC0 || command == 0xD0) {
                if (i >= end) break;
                const int p = b[i++];
                e.kind = command == 0xC0 ? PatchChange : Other;
                e.f = {ch, p};
            } else {
                if (i + 2 > end) break;
                const int p0 = b[i], p1 = b[i + 1];
                i += 2;
                switch (command) {
                case 0x80: e.kind = NoteOff; e.f = {ch, p0, p1}; break;
                case 0x90:
                    e.kind = NoteOn;
                    e.f = {ch, p0, p1};
                    if (p1 > 0) {
                        e.src = int(sources.size());
                        sources.append({trackIndex, tick, ch, p0, p1});
                    }
                    break;
                case 0xA0: e.kind = Other; e.f = {ch, p0, p1}; break;       // key_after_touch
                case 0xB0: e.kind = ControlChange; e.f = {ch, p0, p1}; break;
                default: e.kind = Other; e.f = {ch, (p0 | (p1 << 7)) - 0x2000}; break;  // pitch_wheel_change
                }
            }
        } else if (first == 0xFF) {  // a meta event
            if (i >= end) break;
            const int command = b[i++];
            const qint64 length = ber(b, i, end);
            const int avail = end - i;
            const int len = int(std::min<qint64>(length, avail));
            const unsigned char *d = b + i;
            if (command == 0x00) {
                e.f = {length == 2 && avail >= 2 ? qint64((d[0] << 8) | d[1]) : 0};
            } else if (command >= 0x01 && command <= 0x0F) {
                e.f = {kBytes};
            } else if (command == 0x2F) {
                eot = true;
            } else if (command == 0x51) {
                if (avail < 3) break;
                e.kind = SetTempo;
                e.f = {qint64((d[0] << 16) | (d[1] << 8) | d[2])};
            } else if (command == 0x54) {
                if (avail < 5) break;
                e.f = {d[0], d[1], d[2], d[3], d[4]};
            } else if (command == 0x58) {
                for (int k = 0; k < 4 && k < avail; ++k) e.f << d[k];  // trackdata[0:4]
            } else if (command == 0x59) {
                if (avail < 2) break;
                e.f = {qint64(static_cast<signed char>(d[0])), d[1]};
            } else if (command == 0x7F) {
                e.f = {kBytes};
            } else {
                e.f = {command, kBytes};  // raw_meta_event
            }
            i += len;
        } else if (first == 0xF0 || first == 0xF7) {
            const qint64 length = ber(b, i, end);
            e.f = {kBytes};
            i += int(std::min<qint64>(length, end - i));
        } else if (first == 0xF2) {  // song_position
            if (i + 2 > end) break;
            e.f = {qint64(b[i] | (b[i + 1] << 7))};
            i += 2;
        } else if (first == 0xF3) {  // song_select
            if (i >= end) break;
            e.f = {b[i++]};
        } else if (first == 0xF6) {  // tune_request
        } else {                     // raw_data: F1, F4, F5, F8-FE
            if (i >= end) break;
            e.f = {b[i++]};
        }
        if (eot) {
            if (delta > 0) {  // a null text event carries the delta
                Ev text;
                text.time = delta;
                text.f = {kBytes};
                events << text;
            }
            break;
        }
        events << e;
    }
    return events;
}

// opus2score() of one track: absolute times; a note is listed where it ends,
// notes still open at the end follow in the order their keys first appeared.
Track toScore(const Track &opus) {
    Track score;
    qint64 ticks = 0;
    std::vector<std::pair<qint64, QVector<Ev>>> open;
    auto openOf = [&open](qint64 key) -> QVector<Ev> * {
        for (auto &o : open)
            if (o.first == key) return &o.second;
        return nullptr;
    };
    for (const Ev &e : opus) {
        ticks += e.time;
        if (e.kind == NoteOff || (e.kind == NoteOn && e.f[2] == 0)) {
            QVector<Ev> *o = openOf(e.f[0] * 128 + e.f[1]);
            if (o && !o->isEmpty()) {
                Ev n = o->takeFirst();
                n.f[0] = ticks - n.time;
                score << n;
            }
        } else if (e.kind == NoteOn) {
            Ev n;
            n.kind = NoteEv;
            n.time = ticks;
            n.f = {0, e.f[0], e.f[1], e.f[2]};
            n.src = e.src;
            const qint64 key = e.f[0] * 128 + e.f[1];
            if (QVector<Ev> *o = openOf(key)) o->append(n);
            else open.push_back({key, {n}});
        } else {
            Ev x = e;
            x.time = ticks;
            score << x;
        }
    }
    for (auto &o : open) {
        for (Ev n : o.second) {
            n.f[0] = ticks - n.time;
            score << n;
        }
    }
    return score;
}

// score2opus() of one track: events bucketed by time (in list order within a
// time), a note split into its on at the start and its off at the end.
Track toOpus(const Track &score) {
    std::map<qint64, QVector<Ev>> buckets;
    for (const Ev &e : score) {
        if (e.kind == NoteEv) {
            Ev on, off;
            on.kind = NoteOn;
            off.kind = NoteOff;
            on.f = off.f = {e.f[1], e.f[2], e.f[3]};
            on.src = off.src = e.src;
            buckets[e.time] << on;
            buckets[e.time + e.f[0]] << off;
        } else {
            buckets[e.time] << e;
        }
    }
    Track out;
    qint64 abs = 0;
    for (auto &bucket : buckets) {
        for (Ev e : bucket.second) {
            e.time = bucket.first - abs;
            abs = bucket.first;
            out << e;
        }
    }
    return out;
}

// to_millisecs(): one beat per second, one tick per millisecond. Each delta
// is rounded on its own; until the first tempo a quarter lasts 400 ms; set_tempo
// events go, a single ['set_tempo', 0, 1000000] leads.
Track toMilliseconds(const Track &opus, int tpq) {
    std::map<qint64, qint64> tempoAt;
    qint64 t = 0;
    for (const Ev &e : opus) {
        t += e.time;
        if (e.kind == SetTempo) tempoAt[t] = e.f[0];
    }
    std::vector<qint64> tempoTicks;
    for (const auto &kv : tempoAt) tempoTicks.push_back(kv.first);
    Track out;
    Ev lead;
    lead.kind = SetTempo;
    lead.f = {1000000};
    out << lead;
    double msPerTick = 400.0 / double(tpq);
    size_t ti = 0;
    qint64 ticksSoFar = 0;
    double ms = 0.0, previous = 0.0;
    for (const Ev &e : opus) {
        qint64 eventDelta = e.time;
        if (ti < tempoTicks.size() && tempoTicks[ti] < ticksSoFar + e.time) {
            const qint64 deltaTicks = tempoTicks[ti] - ticksSoFar;
            ms += msPerTick * double(deltaTicks);
            ticksSoFar = tempoTicks[ti];
            msPerTick = double(tempoAt[ticksSoFar]) / (1000.0 * double(tpq));
            ++ti;
            eventDelta -= deltaTicks;
        }
        ms += msPerTick * double(e.time);
        if (e.kind != SetTempo) {
            Ev n = e;
            n.time = pyRound(ms - previous);
            previous = ms;
            out << n;
        }
        ticksSoFar += eventDelta;
    }
    return out;
}

// midi2single_track_ms_score(): every track's score in one list, back to an
// opus, into milliseconds, and a score again.
bool msScore(const QByteArray &smf, Track *score, QVector<Source> *sources) {
    const auto *b = reinterpret_cast<const unsigned char *>(smf.constData());
    const int n = int(smf.size());
    if (n < 14 || smf.left(4) != "MThd") return false;
    auto u32 = [b](int at) {
        return (quint32(b[at]) << 24) | (quint32(b[at + 1]) << 16) | (quint32(b[at + 2]) << 8) | quint32(b[at + 3]);
    };
    if (u32(4) != 6) return false;
    const int tpq = (b[12] << 8) | b[13];
    if (tpq <= 0 || (tpq & 0x8000)) return false;  // SMPTE timing has no quarter note to count in
    Track merged;
    int pos = 14;
    int trackIndex = 0;
    while (n - pos >= 8) {  // midi2opus: any chunk is a track
        const quint32 length = u32(pos + 4);
        pos += 8;
        if (length > quint32(n - pos)) break;
        merged += toScore(decodeTrack(b, pos, pos + int(length), trackIndex, *sources));
        pos += int(length);
        ++trackIndex;
    }
    *score = toScore(toMilliseconds(toOpus(merged), tpq));
    return true;
}

// list[3:5] == [channel, pitch] for a TMIDIX event list [name, time, *f]
bool sameAt34(const Ev &e, qint64 channel, qint64 pitch) {
    return e.f.size() >= 3 && e.f[1] == channel && e.f[2] == pitch;
}

// apply_sustain_to_ms_score(): a note that ends while the pedal is down (on at
// >= 64) lasts until it is released (an unreleased pedal: the song's last note-off).
void applySustain(Track &events) {
    std::map<qint64, std::vector<std::pair<qint64, qint64>>> pedal;  // channel -> (time, value)
    for (const Ev &e : events)
        if (e.kind == ControlChange && e.f[1] == 64) pedal[e.f[0]].push_back({e.time, e.f[2]});
    if (pedal.empty()) return;
    qint64 maxOff = 0;
    for (const Ev &e : events)
        if (e.kind == NoteEv) maxOff = std::max(maxOff, e.time + e.f[0]);
    std::map<qint64, std::vector<std::pair<qint64, qint64>>> intervals;
    for (auto &kv : pedal) {
        auto &ev = kv.second;
        std::stable_sort(ev.begin(), ev.end(), [](const auto &a, const auto &c) { return a.first < c.first; });
        std::vector<std::pair<qint64, qint64>> raw;  // end -1 = still down
        bool down = false;
        qint64 start = 0;
        for (const auto &tv : ev) {
            if (!down && tv.second >= 64) {
                down = true;
                start = tv.first;
            } else if (down && tv.second < 64) {
                down = false;
                raw.push_back({start, tv.first});
            }
        }
        if (down) raw.push_back({start, -1});
        std::vector<std::pair<qint64, qint64>> merged;  // -1 compares as infinity
        auto endOf = [](qint64 e) { return e < 0 ? std::numeric_limits<qint64>::max() : e; };
        for (const auto &iv : raw) {
            if (!merged.empty() && iv.first <= endOf(merged.back().second)) {
                const qint64 a = endOf(merged.back().second), c = endOf(iv.second);
                merged.back().second = std::max(a, c) == std::numeric_limits<qint64>::max() ? -1 : std::max(a, c);
            } else {
                merged.push_back(iv);
            }
        }
        for (auto &iv : merged)
            if (iv.second < 0) iv.second = maxOff;
        intervals[kv.first] = merged;
    }
    for (Ev &e : events) {
        if (e.kind != NoteEv) continue;
        const auto it = intervals.find(e.f[1]);
        if (it == intervals.end()) continue;
        const qint64 off = e.time + e.f[0];
        for (const auto &iv : it->second) {
            if (iv.first < off && off < iv.second) {
                e.f[0] = iv.second - e.time;
                break;
            }
        }
    }
}

// advanced_score_processor(return_enhanced_score_notes, apply_sustain): the
// notes with their patches, duplicates on one tick dropped, sorted.
QVector<Note> enhancedNotes(Track basic) {
    for (Ev &e : basic) {
        if (e.kind == NoteEv) {
            e.f[1] = pyMod(e.f[1], 16);
            e.f[2] = pyMod(e.f[2], 128);
            e.f[3] = pyMod(e.f[3], 128);
        } else if (e.kind == PatchChange) {
            e.f[0] = pyMod(e.f[0], 16);
            e.f[1] = pyMod(e.f[1], 128);
        }
    }
    applySustain(basic);
    auto pitchKey = [](const Ev &e) { return e.kind == NoteEv ? e.f[2] : 128; };
    std::stable_sort(basic.begin(), basic.end(), [&](const Ev &a, const Ev &c) { return pitchKey(a) > pitchKey(c); });
    std::stable_sort(basic.begin(), basic.end(), [](const Ev &a, const Ev &c) { return a.time < c.time; });

    int patches[16] = {0};
    Track enhanced;
    for (Ev e : basic) {
        if (e.kind == PatchChange) {
            patches[e.f[0]] = int(e.f[1]);
            enhanced << e;
        } else if (e.kind == NoteEv) {
            e.f << (e.f[1] != 9 ? patches[e.f[1]] : kDrums);
            if (enhanced.isEmpty() || e.time != enhanced.last().time || !sameAt34(enhanced.last(), e.f[1], e.f[2]))
                enhanced << e;
        } else {
            enhanced << e;
        }
    }
    auto patchKey = [](const Ev &e) { return e.kind == NoteEv ? e.f[4] : -1; };
    std::stable_sort(enhanced.begin(), enhanced.end(), [&](const Ev &a, const Ev &c) { return patchKey(a) < patchKey(c); });
    std::stable_sort(enhanced.begin(), enhanced.end(), [&](const Ev &a, const Ev &c) { return pitchKey(a) > pitchKey(c); });
    std::stable_sort(enhanced.begin(), enhanced.end(), [](const Ev &a, const Ev &c) { return a.time < c.time; });

    QVector<Note> notes;
    for (const Ev &e : enhanced) {
        if (e.kind != NoteEv) continue;
        Note n;
        n.time = e.time;
        n.dur = e.f[0];
        n.channel = int(e.f[1]);
        n.pitch = int(e.f[2]);
        n.velocity = int(e.f[3]);
        n.patch = int(e.f[4]);
        n.source = e.src;
        notes << n;
    }
    return notes;
}

// augment_enhanced_score_notes(sort_drums_last): 16 ms steps (legacy
// timings: truncated), pitches 1-127, sorted by time, pitch down, patch; drums
// last on a tick.
void augment(QVector<Note> &notes) {
    for (Note &n : notes) {
        n.time = std::max<qint64>(0, n.time / 16);
        n.dur = std::max<qint64>(1, n.dur / 16);
        n.pitch = std::clamp(n.pitch, 1, 127);
    }
    std::stable_sort(notes.begin(), notes.end(), [](const Note &a, const Note &c) { return a.patch < c.patch; });
    std::stable_sort(notes.begin(), notes.end(), [](const Note &a, const Note &c) { return a.pitch > c.pitch; });
    std::stable_sort(notes.begin(), notes.end(), [](const Note &a, const Note &c) { return a.time < c.time; });
    auto key = [](const Note &n) {
        return n.patch != kDrums ? std::make_tuple(n.time, -n.pitch, n.patch) : std::make_tuple(n.time, kDrums, -n.pitch);
    };
    std::stable_sort(notes.begin(), notes.end(), [&](const Note &a, const Note &c) { return key(a) < key(c); });
}

// remove_duplicate_pitches_from_escore_notes(): per tick each (pitch, patch) once
QVector<Note> removeDuplicatePitches(QVector<Note> notes) {
    std::stable_sort(notes.begin(), notes.end(), [](const Note &a, const Note &c) { return a.time < c.time; });
    QVector<Note> out;
    int chordStart = 0;
    for (int i = 0; i < notes.size(); ++i) {
        if (i > 0 && notes[i].time != notes[i - 1].time) chordStart = out.size();
        bool seen = false;
        for (int k = chordStart; k < out.size() && !seen; ++k)
            seen = out[k].pitch == notes[i].pitch && out[k].patch == notes[i].patch;
        if (!seen) out << notes[i];
    }
    return out;
}

// fix_escore_notes_durations(min_notes_gap=0): pitched notes longer than
// kMaxDur dropped (with \a keepLong cut to kMaxDur instead); per (pitch, patch) -
// in the order they first appear - a note ends where the next one starts; drums
// untouched; sorted by time.
QVector<Note> fixDurations(const QVector<Note> &notes, bool keepLong = false) {
    QVector<Note> drums;
    std::vector<std::pair<std::pair<int, int>, QVector<Note>>> groups;
    for (Note n : notes) {
        if (n.channel == 9) {
            drums << n;
            continue;
        }
        if (n.dur > kMaxDur) {
            if (!keepLong) continue;
            n.dur = kMaxDur;
        }
        const auto key = std::make_pair(n.pitch, n.patch);
        auto it = std::find_if(groups.begin(), groups.end(), [&key](const auto &g) { return g.first == key; });
        if (it == groups.end()) groups.push_back({key, {n}});
        else it->second << n;
    }
    QVector<Note> merged;
    for (auto &g : groups) {
        QVector<Note> &v = g.second;
        for (int i = 0; i + 1 < v.size(); ++i)
            if (v[i].time + v[i].dur >= v[i + 1].time) v[i].dur = std::max<qint64>(1, v[i + 1].time - v[i].time);
        merged += v;
    }
    merged += drums;
    std::stable_sort(merged.begin(), merged.end(), [](const Note &a, const Note &c) { return a.time < c.time; });
    return merged;
}

} // namespace

Tokenized tokenize(const QByteArray &smf) {
    Tokenized t;
    t.tokens << kStart;
    t.noteOfToken << -1;
    Track score;
    if (!msScore(smf, &score, &t.sources)) return t;
    QVector<Note> notes = enhancedNotes(score);
    if (notes.isEmpty()) return t;
    augment(notes);
    notes = fixDurations(removeDuplicatePitches(notes));

    // delta_score_notes + chordify_score on [dtime, dur, ch, pitch, vel, patch]
    QVector<qint64> deltas, durs;
    for (int i = 0; i < notes.size(); ++i) {
        deltas << std::clamp<qint64>(notes[i].time - notes[i ? i - 1 : 0].time, 0, 255);
        durs << std::clamp<qint64>(notes[i].dur, 0, 255);
    }
    // chordify_score sees custom rows: non-decreasing deltas count as absolute
    // times (a chord = equal neighbours), else a chord starts at every delta > 0
    const bool absolute = std::is_sorted(deltas.begin(), deltas.end());
    for (int i = 0; i < notes.size(); ++i) {
        const bool newChord = i == 0 || (absolute ? deltas[i] != deltas[i - 1] : deltas[i] != 0);
        if (newChord) {
            t.tokens << int(deltas[i]);
            t.noteOfToken << -1;
        }
        const Note &n = notes[i];
        const int dur = int(std::clamp<qint64>(durs[i], 1, 255));
        const int pat = std::clamp(n.patch, 0, 128);
        const int ptc = std::clamp(n.pitch, 1, 127);
        const int vel = std::clamp(n.velocity, 8, 127);
        const int velocity = int(pyRound(double(vel) / 15.0)) - 1;
        Note kept = n;
        kept.dur = dur;
        t.notes << kept;
        t.tokens << noteToken(pat, ptc) << (8 * dur + velocity + kDurVelFirst);
        t.noteOfToken << t.notes.size() - 1 << t.notes.size() - 1;
    }
    t.ok = true;
    return t;
}

QVector<Note> notesOf(const QVector<int> &tokens, bool keepLong) {
    qint64 time = 0, dur = 1;
    int vel = 90, pitch = 60, channel = 0, patch = 0;
    int patches[16];
    bool used[16] = {false};
    std::fill(std::begin(patches), std::end(patches), -1);
    used[9] = true;
    QVector<Note> song;
    for (int ss : tokens) {
        if (isTime(ss)) time += qint64(ss) * 16;
        if (isNote(ss)) {
            patch = patchOf(ss);
            if (patch < 128) {
                int *found = std::find(std::begin(patches), std::end(patches), patch);
                if (found == std::end(patches)) {
                    bool *freeCh = std::find(std::begin(used), std::end(used), false);
                    int cha = 15;
                    if (freeCh != std::end(used)) {
                        cha = int(freeCh - std::begin(used));
                        *freeCh = true;
                    }
                    patches[cha] = patch;
                }
                channel = int(std::find(std::begin(patches), std::end(patches), patch) - std::begin(patches));
            }
            if (patch == 128) channel = 9;
            pitch = pitchOf(ss);
        }
        if (isDurVel(ss)) {
            dur = qint64((ss - kDurVelFirst) / 8) * 16;
            vel = ((ss - kDurVelFirst) % 8 + 1) * 15;
            Note n;
            n.time = time;
            n.dur = dur;
            n.channel = channel;
            n.pitch = pitch;
            n.velocity = vel;
            n.patch = patch;
            song << n;
        }
    }
    if (song.isEmpty()) return song;
    return fixDurations(removeDuplicatePitches(song), keepLong);
}

QByteArray writeMidi(const QVector<int> &tokens) {
    // A note held for about 4 s or longer (a pad, an organ chord) is kept at
    // 4 s: the Space's writer drops it, which leaves holes in a variant - and a
    // preview made only of such notes leaves nothing to find the prompt's end
    // by. Nothing here needs the drop: placing a variant looks at onsets only.
    const QVector<Note> notes = notesOf(tokens, true);
    struct Raw {
        qint64 tick;
        int order;  // program change, note-off, note-on
        QByteArray bytes;
    };
    std::vector<Raw> raw;
    int program[16];
    std::fill(std::begin(program), std::end(program), -1);
    // Every instrument on a channel of its own, as the Space's writer
    // (patch_enhanced_score_notes) leaves it: save_midi's channels can put two
    // instruments on one (a preview that starts with a stray duration token
    // makes a default note on channel 0, then the real instrument joins it),
    // and a reader that takes a channel's first program would mistake them.
    QHash<int, int> channelOfPatch;
    int nextChannel = 0;
    auto channelFor = [&](int patch) {
        if (patch >= kDrums) return 9;
        const auto it = channelOfPatch.constFind(patch);
        if (it != channelOfPatch.constEnd()) return it.value();
        if (nextChannel == 9) ++nextChannel;
        const int ch = nextChannel <= 15 ? nextChannel++ : 15;  // more than 15: the last channel, program changes inline
        channelOfPatch.insert(patch, ch);
        return ch;
    };
    for (const Note &n : notes) {
        const int ch = channelFor(n.patch);
        if (ch != 9 && n.patch < 128 && program[ch] != n.patch) {
            raw.push_back({program[ch] < 0 ? 0 : n.time, 0, QByteArray(1, char(0xC0 | ch)) + char(n.patch)});
            program[ch] = n.patch;
        }
        const char vel = char(std::clamp(n.velocity, 1, 127));
        raw.push_back({n.time, 2, QByteArray(1, char(0x90 | ch)) + char(n.pitch & 0x7F) + vel});
        raw.push_back({n.time + std::max<qint64>(1, n.dur), 1, QByteArray(1, char(0x80 | ch)) + char(n.pitch & 0x7F) + char(0)});
    }
    std::stable_sort(raw.begin(), raw.end(), [](const Raw &a, const Raw &c) {
        return a.tick != c.tick ? a.tick < c.tick : a.order < c.order;
    });
    QByteArray track;
    auto vlq = [&track](qint64 v) {
        QByteArray out(1, char(v & 0x7F));
        while (v >>= 7) out.prepend(char((v & 0x7F) | 0x80));
        track += out;
    };
    vlq(0);
    track += QByteArray::fromHex("ff51030f4240");  // 1000000 us per quarter = 60 BPM
    qint64 last = 0;
    for (const Raw &r : raw) {
        vlq(r.tick - last);
        last = r.tick;
        track += r.bytes;
    }
    vlq(0);
    track += QByteArray::fromHex("ff2f00");
    QByteArray smf("MThd");
    auto u32 = [](quint32 v) {
        QByteArray o;
        for (int s = 24; s >= 0; s -= 8) o += char((v >> s) & 0xFF);
        return o;
    };
    smf += u32(6);
    smf += QByteArray::fromHex("000000010" "3e8");  // format 0, one track, 1000 tpq
    smf += "MTrk" + u32(quint32(track.size())) + track;
    return smf;
}

QVector<int> sanitize(const QVector<int> &tokens) {
    QVector<QVector<int>> chords;
    QVector<int> cho;
    for (int t : tokens) {
        if (t < kNoteFirst) {
            if (!cho.isEmpty()) chords << cho;
            cho = {t};
        } else {
            cho << t;
        }
    }
    if (!cho.isEmpty()) chords << cho;
    QVector<int> out;
    for (const QVector<int> &c : chords) {
        // extract_pairs_and_prefix(): everything before the first
        // instrument-and-pitch token, then (pitch, duration) pairs and specials
        for (int x : c) {
            if (isNote(x)) break;
            out << x;
        }
        QVector<int> seen;
        int pending = -1;
        for (int x : c) {
            if (isNote(x)) {
                pending = x;
            } else if (isDurVel(x)) {
                if (pending >= 0) {
                    if (!seen.contains(pending)) {
                        out << pending << x;
                        seen << pending;
                    }
                    pending = -1;
                }
            } else if (x >= kStart && x <= kPad) {
                out << x;
            }
        }
    }
    return out;
}

} // namespace OrpheusTokenizer
