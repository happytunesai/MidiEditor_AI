#include "OrpheusConvert.h"

#include <QMap>
#include <QSet>

#include <algorithm>
#include <cmath>

using MidiSnippet::RawEvent;

namespace {

constexpr int kOutTpq = 480;

quint32 readVlq(const unsigned char *b, int end, int &i) {
    quint32 v = 0;
    for (int k = 0; k < 4 && i < end; ++k) {
        const unsigned char c = b[i++];
        v = (v << 7) | (c & 0x7F);
        if (!(c & 0x80)) {
            break;
        }
    }
    return v;
}

QByteArray meta(int type, const QByteArray &data) {
    QByteArray b;
    b.append(char(0xFF)).append(char(type)).append(MidiSnippet::vlq(quint32(data.size()))).append(data);
    return b;
}

QByteArray noteOn(int channel, int pitch, int velocity) {
    QByteArray b;
    b.append(char(0x90 | channel)).append(char(pitch & 0x7F)).append(char(qBound(1, velocity, 127)));
    return b;
}

QByteArray noteOff(int channel, int pitch) {
    QByteArray b;
    b.append(char(0x80 | channel)).append(char(pitch & 0x7F)).append(char(0));
    return b;
}

QByteArray programChange(int channel, int program) {
    QByteArray b;
    b.append(char(0xC0 | channel)).append(char(program & 0x7F));
    return b;
}

// The pitch of pitch class \a pc at or above \a base.
int placeAbove(int pc, int base) {
    return base + ((pc - base % 12) % 12 + 12) % 12;
}

// Sharps (negative = flats) of the key on \a tonic, spelled the way it was
// typed: \a accidental < 0 for a flat ("Ebm" has 6 flats, not D#m's 6 sharps),
// > 0 for a sharp ("C#" has 7 sharps, not Db's 5 flats) - as long as such a key
// signature exists (at most 7); otherwise, and without an accidental, the
// common spelling.
int sharpsOf(int tonic, bool minor, int accidental = 0) {
    static const int major[12] = {0, -5, 2, -3, 4, -1, 6, 1, -4, 3, -2, 5};
    const int common = major[((minor ? tonic + 3 : tonic) % 12 + 12) % 12];
    if (accidental < 0 && common > 0 && common - 12 >= -7) return common - 12;
    if (accidental > 0 && common < 0 && common + 12 <= 7) return common + 12;
    return common;
}

// The tokens hold at most 255 steps of 16 ms between two chords: a longer
// gap reaches the model shorter by the rest, and the notes it writes after
// such a gap follow the shorter time.
constexpr double kLongestGapMs = 255.0 * 16.0;

struct Cut {
    double atMs = 0.0;  ///< where it is on the model's timeline: the onset after the gap
    double byMs = 0.0;  ///< how much of the gap the model does not hear
};

// \a notes (sorted by start) on the timeline the model hears them on; \a cuts
// gets every shortened gap.
QList<OrpheusConvert::Note> asTheModelHearsIt(const QList<OrpheusConvert::Note> &notes, QList<Cut> *cuts) {
    QList<OrpheusConvert::Note> heard = notes;
    double removed = 0.0;
    double previous = 0.0;
    bool any = false;
    for (OrpheusConvert::Note &n : heard) {
        const double real = n.ms;
        if (any && real - previous > kLongestGapMs + 0.5) {
            const double by = real - previous - kLongestGapMs;
            removed += by;
            cuts->append({real - removed, by});
        }
        if (!any || real > previous) previous = real;
        any = true;
        n.ms = real - removed;
    }
    return heard;
}

// A time on the model's timeline back on the song's.
double songMs(double heardMs, const QList<Cut> &cuts) {
    double added = 0.0;
    for (const Cut &c : cuts) {
        if (heardMs >= c.atMs - 0.5) added += c.byMs;
    }
    return heardMs + added;
}

// A new note on the result's grid, \a order: its place among the output's notes.
struct Placed {
    qint64 at = 0;
    qint64 end = 0;
    int pitch = 0;
    int velocity = 0;
    int order = 0;
};

// The new notes of one channel without stacks. Snapping to the grid can put
// two hits of one pitch that were a few milliseconds apart (a roll, a flam, a
// repeated note) on one tick, and the end of a note can reach past the next
// hit of its pitch: on one channel that is a doubled note that plays louder
// or phases, and the first note-off cuts both. One note per pitch and onset
// stays - the louder, then the longer - and a note ends at the latest where
// the next one of its pitch begins. The output's order is kept.
QList<Placed> unstacked(QList<Placed> notes) {
    std::stable_sort(notes.begin(), notes.end(), [](const Placed &a, const Placed &b) {
        return a.pitch != b.pitch ? a.pitch < b.pitch : a.at < b.at;
    });
    QList<Placed> kept;
    for (const Placed &n : notes) {
        if (!kept.isEmpty() && kept.last().pitch == n.pitch && kept.last().at == n.at) {
            Placed &same = kept.last();
            if (n.velocity > same.velocity || (n.velocity == same.velocity && n.end > same.end)) {
                const int order = qMin(same.order, n.order);
                same = n;
                same.order = order;
            }
            continue;
        }
        kept << n;
    }
    for (int i = 0; i + 1 < kept.size(); ++i) {
        if (kept[i].pitch == kept[i + 1].pitch && kept[i].end > kept[i + 1].at) kept[i].end = kept[i + 1].at;
    }
    std::stable_sort(kept.begin(), kept.end(), [](const Placed &a, const Placed &b) { return a.order < b.order; });
    return kept;
}

// Writes \a notesByChannel in \a order (one track per channel with its
// program first) behind \a conductor.
QByteArray writeTracks(const QList<RawEvent> &conductor, const QList<int> &order,
                       const QHash<int, int> &programs, const QMap<int, QList<RawEvent>> &notesByChannel) {
    QList<QList<RawEvent>> tracks;
    tracks.append(conductor);
    for (int ch : order) {
        QList<RawEvent> events;
        events.append({0, 0, programChange(ch, programs.value(ch, 0))});
        events.append(notesByChannel.value(ch));
        tracks.append(events);
    }
    return MidiSnippet::writeSmf(kOutTpq, tracks);
}

// Orpheus counts time in 16 ms steps, which do not divide our beat (an
// eighth at 140 BPM is 13.4 steps: it writes 13 and 14 by turns). Onsets
// snap to the coarsest musical grid within reach - sixteenths, then
// sixteenth triplets, then thirty-seconds - else to 1/fine of a quarter.
qint64 snapMusical(double ticks, int fine) {
    auto nearest = [ticks](double grid) { return std::round(ticks / grid) * grid; };
    const double q = double(kOutTpq);
    const double sixteenth = nearest(q / 4.0);
    if (std::fabs(ticks - sixteenth) <= q * 0.055) {
        return qint64(std::llround(sixteenth));
    }
    const double triplet = nearest(q / 6.0);
    if (std::fabs(ticks - triplet) <= q * 0.03) {
        return qint64(std::llround(triplet));
    }
    const double thirtySecond = nearest(q / 8.0);
    if (std::fabs(ticks - thirtySecond) <= q * 0.03) {
        return qint64(std::llround(thirtySecond));
    }
    return qint64(std::llround(nearest(q / double(qMax(1, fine)))));
}

int requiredMatches(int promptNotes, int considered) {
    return qMax(qMin(3, promptNotes), int(0.25 * double(qMin(considered, promptNotes))));
}

} // namespace

// ---- reading ---------------------------------------------------------------

OrpheusConvert::Song OrpheusConvert::read(const QByteArray &smf) {
    Song s;
    const auto *b = reinterpret_cast<const unsigned char *>(smf.constData());
    const int n = int(smf.size());
    if (n < 14 || smf.left(4) != "MThd") {
        s.error = UiText::translate("OrpheusConvert", "Not a MIDI file.");
        return s;
    }
    // Chunk lengths are unsigned 32 bit: a corrupt download must not move the
    // read position outside the buffer.
    const auto chunkLength = [b](int at) {
        return (quint32(b[at]) << 24) | (quint32(b[at + 1]) << 16) | (quint32(b[at + 2]) << 8) | quint32(b[at + 3]);
    };
    const quint32 headerLength = chunkLength(4);
    if (headerLength > quint32(n - 8)) {
        s.error = UiText::translate("OrpheusConvert", "Not a MIDI file.");
        return s;
    }
    const int division = (b[12] << 8) | b[13];
    if (division <= 0 || (division & 0x8000)) {
        s.error = UiText::translate("OrpheusConvert", "SMPTE timing is not supported.");
        return s;
    }
    s.tpq = division;

    struct Open {
        qint64 tick;
        int velocity;
    };
    struct RawNote {
        qint64 tick, endTick;
        int channel, pitch, velocity;
    };
    QHash<int, QList<Open>> open; // channel * 128 + pitch
    QList<RawNote> raw;
    QSet<int> noteChannels;
    QHash<int, QList<QPair<qint64, int>>> programChanges; // channel -> (tick, program), in reading order
    bool meterSeen = false;
    int pos = 8 + int(headerLength);
    while (pos + 8 <= n) {
        const QByteArray id = smf.mid(pos, 4);
        const int end = pos + 8 + int(qMin<quint32>(chunkLength(pos + 4), quint32(n - pos - 8)));
        int i = pos + 8;
        pos = end;
        if (id != "MTrk") {
            continue;
        }
        qint64 tick = 0;
        unsigned char status = 0;
        while (i < end) {
            tick += readVlq(b, end, i);
            if (i >= end) {
                break;
            }
            if (b[i] & 0x80) {
                status = b[i++];
            } else if (!status) {
                break; // data byte without any status
            }
            if (status == 0xFF) {
                if (i >= end) {
                    break;
                }
                const int type = b[i++];
                const int len = int(readVlq(b, end, i));
                const QByteArray data = smf.mid(i, qMax(0, qMin(len, end - i)));
                i += len;
                status = 0;
                if (type == 0x2F) {
                    break;
                }
                if (type == 0x51 && data.size() == 3) {
                    const int us = (uchar(data[0]) << 16) | (uchar(data[1]) << 8) | uchar(data[2]);
                    // a tempo of 0 has no time per tick (tickAt() divides by it):
                    // read as 120 BPM, as the editor reads it
                    s.tempos.append({tick, us > 0 ? us : 500000});
                    s.conductor.append({int(tick), 0, meta(type, data)});
                } else if (type == 0x58 && data.size() >= 2) {
                    if (!meterSeen) {
                        s.numerator = qMax(1, int(uchar(data[0])));
                        s.denominator = 1 << qMin(6, int(uchar(data[1])));
                        meterSeen = true;
                    }
                    s.conductor.append({int(tick), 0, meta(type, data)});
                } else if (type == 0x59 && data.size() >= 2) {
                    s.conductor.append({int(tick), 0, meta(type, data)});
                }
                continue;
            }
            if (status == 0xF0 || status == 0xF7) {
                i += int(readVlq(b, end, i));
                status = 0;
                continue;
            }
            const int hi = status & 0xF0;
            const int ch = status & 0x0F;
            const int count = (hi == 0xC0 || hi == 0xD0) ? 1 : 2;
            if (i + count > end) {
                break;
            }
            const int d1 = b[i];
            const int d2 = count == 2 ? b[i + 1] : 0;
            i += count;
            if (hi == 0xC0 || hi == 0x90 || hi == 0x80) {
                if (!s.channels.contains(ch)) {
                    s.channels.append(ch);
                }
            }
            if (hi == 0xC0) {
                if (!s.programs.contains(ch)) {
                    s.programs.insert(ch, d1);
                }
                programChanges[ch].append({tick, d1});
            } else if (hi == 0x90 && d2 > 0) {
                open[ch * 128 + d1].append({tick, d2});
                noteChannels.insert(ch);
            } else if (hi == 0x80 || hi == 0x90) {
                QList<Open> &list = open[ch * 128 + d1];
                if (!list.isEmpty()) {
                    const Open o = list.takeFirst();
                    raw.append({o.tick, qMax(tick, o.tick + 1), ch, d1, o.velocity});
                }
            }
        }
    }
    std::sort(s.tempos.begin(), s.tempos.end(),
              [](const QPair<qint64, int> &a, const QPair<qint64, int> &c) { return a.first < c.first; });
    if (s.tempos.isEmpty() || s.tempos.first().first > 0) {
        s.tempos.prepend({0, 500000});
    }
    for (int ch : s.channels) {
        if (!noteChannels.contains(ch) && s.programs.contains(ch)) {
            s.silentChannels.append(ch);
        }
    }
    for (auto it = programChanges.begin(); it != programChanges.end(); ++it) {
        std::stable_sort(it.value().begin(), it.value().end(),
                         [](const QPair<qint64, int> &a, const QPair<qint64, int> &c) { return a.first < c.first; });
    }
    // A note has the program in effect on its channel when it starts, as the
    // tokenizer gives it to the model: one channel can carry two instruments
    // one after the other (in a variant with more pitched instruments than
    // channels the last ones share channel 15, with program changes in
    // between). Before the first change: the first program.
    const auto programAt = [&](int channel, qint64 tick) {
        int program = s.programs.value(channel, 0);
        for (const QPair<qint64, int> &change : programChanges.value(channel)) {
            if (change.first > tick) break;
            program = change.second;
        }
        return program;
    };
    for (const RawNote &r : raw) {
        Note note;
        note.tick = r.tick;
        note.endTick = r.endTick;
        note.channel = r.channel;
        note.program = r.channel == 9 ? kDrums : programAt(r.channel, r.tick);
        note.pitch = r.pitch;
        note.velocity = r.velocity;
        note.ms = msAt(s, double(r.tick));
        note.durMs = msAt(s, double(r.endTick)) - note.ms;
        s.notes.append(note);
        s.endTick = qMax(s.endTick, r.endTick);
    }
    std::sort(s.notes.begin(), s.notes.end(), [](const Note &a, const Note &c) {
        return a.tick != c.tick ? a.tick < c.tick : (a.channel != c.channel ? a.channel < c.channel : a.pitch < c.pitch);
    });
    s.ok = true;
    return s;
}

double OrpheusConvert::msAt(const Song &song, double tick) {
    const QList<QPair<qint64, int>> &t = song.tempos;
    const double tpq = double(qMax(1, song.tpq));
    if (t.isEmpty()) {
        return tick * 500.0 / tpq;
    }
    if (tick <= 0.0) {
        return tick * double(t.first().second) / 1000.0 / tpq;
    }
    double ms = 0.0;
    for (int i = 0; i < t.size(); ++i) {
        const double from = double(t[i].first);
        const double to = i + 1 < t.size() ? double(t[i + 1].first) : tick;
        const double until = qMin(tick, qMax(from, to));
        if (until > from) {
            ms += (until - from) * double(t[i].second) / 1000.0 / tpq;
        }
        if (tick <= to) {
            break;
        }
    }
    return ms;
}

double OrpheusConvert::tickAt(const Song &song, double ms) {
    const QList<QPair<qint64, int>> &t = song.tempos;
    const double tpq = double(qMax(1, song.tpq));
    if (t.isEmpty()) {
        return ms * tpq / 500.0;
    }
    if (ms <= 0.0) {
        return ms * 1000.0 * tpq / double(t.first().second);
    }
    double acc = 0.0;
    for (int i = 0; i < t.size(); ++i) {
        const double from = double(t[i].first);
        const double perTick = double(t[i].second) / 1000.0 / tpq;
        if (i + 1 < t.size()) {
            const double segMs = (double(t[i + 1].first) - from) * perTick;
            if (ms <= acc + segMs) {
                return from + (ms - acc) / perTick;
            }
            acc += segMs;
        } else {
            return from + (ms - acc) / perTick;
        }
    }
    return 0.0;
}

// ---- alignment -------------------------------------------------------------

OrpheusConvert::Alignment OrpheusConvert::align(const QList<Note> &prompt, const QList<Note> &output,
                                                double tolerance) {
    Alignment a;
    a.isPrompt = QList<bool>(output.size(), false);
    if (prompt.isEmpty() || output.isEmpty()) {
        return a;
    }
    QHash<int, QList<double>> byKey; // instrument * 128 + pitch -> starts (ms)
    for (const Note &p : prompt) {
        byKey[p.program * 128 + p.pitch].append(p.ms);
    }
    for (auto it = byKey.begin(); it != byKey.end(); ++it) {
        std::sort(it.value().begin(), it.value().end());
    }
    double lastPromptMs = prompt.first().ms;
    for (const Note &p : prompt) {
        lastPromptMs = qMax(lastPromptMs, p.ms);
    }
    auto repeats = [&](const Note &o, double offset) {
        const auto it = byKey.constFind(o.program * 128 + o.pitch);
        if (it == byKey.constEnd()) {
            return false;
        }
        const double t = o.ms + offset;
        const auto lb = std::lower_bound(it->begin(), it->end(), t - tolerance);
        return lb != it->end() && *lb <= t + tolerance;
    };
    // A repeat lies inside the prompt: the preview is its end, so nothing
    // behind its last onset (plus one 16 ms step of rounding) is one - a new
    // note just after the join chord with a pitch of it stays new.
    auto inPreview = [&](const Note &o, double offset) {
        return o.ms + offset <= lastPromptMs + 20.0 && repeats(o, offset);
    };
    const int lead = qMin(80, int(output.size()));
    // The offset is judged on notes that surely belong to the preview (the
    // prompt's last 120 tokens: a time token per onset plus two per note, so
    // at least its last 40 notes, a few spare for the stray): on loop material
    // an offset a loop earlier would also "match" new notes that repeat the
    // loop - within the preview both match alike and the later offset wins.
    const int judged = qMin(lead, qMin(36, int(prompt.size())));
    a.considered = judged;
    QSet<qint64> candidates;
    for (int i = 0; i < qMin(24, judged); ++i) {
        const auto it = byKey.constFind(output[i].program * 128 + output[i].pitch);
        if (it == byKey.constEnd()) {
            continue;
        }
        for (double t : *it) {
            candidates.insert(qRound64(t - output[i].ms));
        }
    }
    int best = -1;
    qint64 bestOffset = 0;
    for (qint64 offset : candidates) {
        // (the limit to the prompt's end is for flagging only: here it would
        // favour an offset a step early, whose window still reaches a new note)
        int matched = 0;
        for (int i = 0; i < judged; ++i) {
            if (repeats(output[i], double(offset))) {
                ++matched;
            }
        }
        if (matched > best || (matched == best && offset > bestOffset)) {
            best = matched;
            bestOffset = offset;
        }
    }
    if (best < requiredMatches(int(prompt.size()), judged)) {
        return a;
    }
    a.ok = true;
    a.offsetMs = double(bestOffset);
    for (int i = 0; i < lead; ++i) {
        if (inPreview(output[i], a.offsetMs)) {
            a.previewEndMs = qMax(a.previewEndMs, output[i].ms);
        }
    }
    // Only the preview can repeat the prompt - the continuation lies behind it.
    for (int i = 0; i < output.size(); ++i) {
        if (output[i].ms <= a.previewEndMs + 0.5 && inPreview(output[i], a.offsetMs)) {
            a.isPrompt[i] = true;
            ++a.matched;
        }
    }
    return a;
}

// ---- conversion ------------------------------------------------------------

OrpheusConvert::Converted OrpheusConvert::continuation(const Song &sent, const Song &original,
                                                       const QByteArray &output, int gridPerQuarter) {
    Converted c;
    const Song out = read(output);
    if (!out.ok) {
        c.error = out.error;
        return c;
    }
    // The output's times follow the prompt as the model heard it: a gap of
    // more than 4.08 s between two chords (a long final chord before the join
    // notes, a long rest) reached it shorter. Aligned on that timeline, the
    // preview and the join notes are found as what they are; the new notes
    // are then put back on the song's timeline.
    QList<Cut> cuts;
    const Alignment al = align(asTheModelHearsIt(sent.notes, &cuts), out.notes);
    if (!al.ok) {
        c.error = UiText::translate("OrpheusConvert", "The variant does not repeat the end of the prompt - it cannot be placed.");
        return c;
    }
    c.matched = al.matched;
    // the song's own grid: a song in straight sixteenths (or thirty-seconds) gets
    // its new notes exactly on it - Orpheus' 16 ms steps and its own feel would
    // otherwise land notes between them; a song with triplets keeps the finer snap
    QList<int> promptOnsets;
    for (const Note &p : original.notes) promptOnsets << int(p.tick);
    const int songGrid = MidiSnippet::gridOf(promptOnsets, original.tpq);
    const double step = double(kOutTpq) / double(qMax(1, songGrid > 0 ? songGrid : gridPerQuarter));
    auto snap = [gridPerQuarter, songGrid, step](double t) {
        return songGrid > 0 ? qint64(std::llround(std::round(t / step) * step)) : snapMusical(t, gridPerQuarter);
    };
    const double scale = double(kOutTpq) / double(qMax(1, original.tpq));

    QHash<int, int> channelOfProgram;
    for (int ch : original.channels) {
        if (ch != 9 && !channelOfProgram.contains(original.programs.value(ch, 0))) {
            channelOfProgram.insert(original.programs.value(ch, 0), ch);
        }
    }
    QList<int> order = original.channels;
    QHash<int, int> programs = original.programs;
    QSet<int> used(original.channels.begin(), original.channels.end());
    QMap<int, QList<RawEvent>> notes;
    QMap<int, QList<Placed>> fresh;  // the new notes per channel, before stacks are taken out

    for (const Note &p : original.notes) {
        const int at = int(std::llround(double(p.tick) * scale));
        const int end = qMax(at + 1, int(std::llround(double(p.endTick) * scale)));
        notes[p.channel].append({at, 2, noteOn(p.channel, p.pitch, p.velocity)});
        notes[p.channel].append({end, 1, noteOff(p.channel, p.pitch)});
    }
    for (int i = 0; i < out.notes.size(); ++i) {
        const Note &o = out.notes[i];
        if (al.isPrompt[i]) {
            continue;
        }
        if (o.ms < al.previewEndMs - 0.5) {
            ++c.droppedLeadIn; // the stray lead-in of the preview
            continue;
        }
        int ch = -1;
        if (o.program == kDrums) {
            ch = 9;
            if (!used.contains(9)) {
                used.insert(9);
                order.append(9);
            }
        } else if (channelOfProgram.contains(o.program)) {
            ch = channelOfProgram.value(o.program);
        } else {
            for (int free = 0; free < 16 && ch < 0; ++free) {
                if (free != 9 && !used.contains(free)) {
                    ch = free;
                }
            }
            if (ch < 0) {
                continue; // sixteen channels in use
            }
            used.insert(ch);
            order.append(ch);
            programs.insert(ch, o.program);
            channelOfProgram.insert(o.program, ch);
        }
        const qint64 at = snap(tickAt(original, songMs(o.ms + al.offsetMs, cuts)) * scale);
        qint64 end = snap(tickAt(original, songMs(o.ms + o.durMs + al.offsetMs, cuts)) * scale);
        if (end <= at) {
            end = at + qint64(std::llround(step));
        }
        if (at < 0) {
            continue;
        }
        fresh[ch].append({at, end, o.pitch, o.velocity, i});
    }
    for (auto it = fresh.constBegin(); it != fresh.constEnd(); ++it) {
        const int ch = it.key();
        for (const Placed &p : unstacked(it.value())) {
            notes[ch].append({int(p.at), 2, noteOn(ch, p.pitch, p.velocity)});
            notes[ch].append({int(p.end), 1, noteOff(ch, p.pitch)});
            ++c.newNotes;
        }
    }
    QList<RawEvent> conductor;
    for (const RawEvent &e : original.conductor) {
        conductor.append({int(std::llround(double(e.tick) * scale)), 0, e.bytes});
    }
    if (conductor.isEmpty()) {
        const int us = original.tempos.isEmpty() ? 500000 : original.tempos.first().second;
        QByteArray tempo;
        tempo.append(char((us >> 16) & 0xFF)).append(char((us >> 8) & 0xFF)).append(char(us & 0xFF));
        conductor.append({0, 0, meta(0x51, tempo)});
    }
    c.smf = writeTracks(conductor, order, programs, notes);
    c.ok = true;
    return c;
}

OrpheusConvert::Seed OrpheusConvert::composeSeed(const QList<int> &programsIn, bool drums, int bpm,
                                                int numerator, int denominator, const QString &key) {
    Seed s;
    s.tpq = kOutTpq;
    s.bpm = qBound(30, bpm > 0 ? bpm : 120, 240);
    s.numerator = numerator > 0 ? qMin(numerator, 16) : 4;
    s.denominator = (denominator == 2 || denominator == 4 || denominator == 8 || denominator == 16) ? denominator : 4;
    const int beat = kOutTpq * 4 / s.denominator;
    const qint64 bar = qint64(beat) * s.numerator;
    s.downbeatTick = bar;

    bool minor = false;
    int accidental = 0;
    int tonic = tonicOf(key, &minor, &accidental);
    if (tonic < 0) {
        tonic = 0;
        minor = false;
        accidental = 0;
    }
    const QList<int> chord = {tonic, (tonic + 7) % 12, (tonic + (minor ? 3 : 4)) % 12};

    QList<RawEvent> conductor;
    const int us = int(std::lround(60000000.0 / double(s.bpm)));
    QByteArray tempo;
    tempo.append(char((us >> 16) & 0xFF)).append(char((us >> 8) & 0xFF)).append(char(us & 0xFF));
    conductor.append({0, 0, meta(0x51, tempo)});
    int log2 = 0;
    while ((1 << log2) < s.denominator) ++log2;
    QByteArray meter;
    meter.append(char(s.numerator)).append(char(log2)).append(char(24)).append(char(8));
    conductor.append({0, 0, meta(0x58, meter)});
    QByteArray keySig;
    keySig.append(char(sharpsOf(tonic, minor, accidental))).append(char(minor ? 1 : 0));
    conductor.append({0, 0, meta(0x59, keySig)});

    QList<int> programs;
    for (int p : programsIn) {
        if (p >= 0 && p < 128 && !programs.contains(p) && programs.size() < 15) {
            programs.append(p);
        }
    }
    QList<int> order;
    QHash<int, int> programOf;
    QMap<int, QList<RawEvent>> notes;
    int ch = 0;
    for (int i = 0; i < programs.size(); ++i) {
        if (ch == 9) ++ch;
        const int p = programs.at(i);
        order.append(ch);
        programOf.insert(ch, p);
        const int pitch = placeAbove(chord.at(i % chord.size()), registerBase(p));
        notes[ch].append({int(bar), 2, noteOn(ch, pitch, 80)});
        notes[ch].append({int(bar + 2 * beat), 1, noteOff(ch, pitch)});
        ++s.notes;
        ++ch;
    }
    // The count-in moves in eighths: four equal quarters made Orpheus go on
    // in stiff quarters with every instrument in unison.
    const int eighth = kOutTpq / 2;
    const int eighths = int(bar / eighth);
    if (drums) {
        order.append(9);
        programOf.insert(9, 0);
        for (int e = 0; e < eighths; ++e) {
            notes[9].append({e * eighth, 2, noteOn(9, 42, e % 2 ? 60 : 75)});
            notes[9].append({e * eighth + eighth / 2, 1, noteOff(9, 42)});
            ++s.notes;
        }
        // kick on the one, snare in the middle of the bar
        notes[9].append({0, 2, noteOn(9, 36, 90)});
        notes[9].append({beat / 2, 1, noteOff(9, 36)});
        const int middle = int(bar / 2 / beat) * beat;
        notes[9].append({middle, 2, noteOn(9, 38, 85)});
        notes[9].append({middle + beat / 2, 1, noteOff(9, 38)});
        notes[9].append({int(bar), 2, noteOn(9, 36, 90)});
        notes[9].append({int(bar) + beat / 2, 1, noteOff(9, 36)});
        s.notes += 3;
    } else if (!order.isEmpty()) {
        // no drums wanted: the first instrument arpeggiates the tonic chord in eighths
        const int first = order.first();
        const int base = registerBase(programOf.value(first));
        const QList<int> arpeggio = {placeAbove(tonic, base), placeAbove(chord.at(2), base),
                                     placeAbove(chord.at(1), base), placeAbove(tonic, base) + 12};
        QList<RawEvent> pulse;
        for (int e = 0; e < eighths; ++e) {
            const int pitch = arpeggio.at(e % arpeggio.size());
            pulse.append({e * eighth, 2, noteOn(first, pitch, e % 2 ? 58 : 68)});
            pulse.append({e * eighth + eighth - 20, 1, noteOff(first, pitch)});
            ++s.notes;
        }
        notes[first] = pulse + notes[first];
    }
    s.smf = writeTracks(conductor, order, programOf, notes);
    return s;
}

OrpheusConvert::Converted OrpheusConvert::composition(const Seed &seed, const QByteArray &output,
                                                      int gridPerQuarter) {
    Converted c;
    const Song seedSong = read(seed.smf);
    const Song out = read(output);
    if (!seedSong.ok || !out.ok) {
        c.error = out.ok ? seedSong.error : out.error;
        return c;
    }
    const Alignment al = align(seedSong.notes, out.notes);
    if (!al.ok) {
        c.error = UiText::translate("OrpheusConvert", "The variant does not repeat the seed - it cannot be placed.");
        return c;
    }
    c.matched = al.matched;
    const double step = double(kOutTpq) / double(qMax(1, gridPerQuarter));
    auto snap = [gridPerQuarter](double t) { return snapMusical(t, gridPerQuarter); };
    const double scale = double(kOutTpq) / double(qMax(1, seedSong.tpq));
    const double downbeat = double(seed.downbeatTick);

    QHash<int, int> channelOfProgram;
    QHash<int, int> programs;
    QList<int> order;
    QMap<int, QList<RawEvent>> notes;
    QMap<int, QList<Placed>> fresh;  // the new notes per channel, before stacks are taken out
    int nextChannel = 0;
    for (int i = 0; i < out.notes.size(); ++i) {
        const Note &o = out.notes[i];
        if (al.isPrompt[i]) {
            continue;
        }
        if (o.ms < al.previewEndMs - 0.5) {
            ++c.droppedLeadIn;
            continue;
        }
        const qint64 at = snap((tickAt(seedSong, o.ms + al.offsetMs) - downbeat) * scale);
        qint64 end = snap((tickAt(seedSong, o.ms + o.durMs + al.offsetMs) - downbeat) * scale);
        if (at < 0) {
            continue; // before the downbeat: part of the seed bar
        }
        if (end <= at) {
            end = at + qint64(std::llround(step));
        }
        int ch = 9;
        if (o.program != kDrums) {
            if (!channelOfProgram.contains(o.program)) {
                if (nextChannel == 9) ++nextChannel;
                if (nextChannel > 15) {
                    continue;
                }
                channelOfProgram.insert(o.program, nextChannel);
                programs.insert(nextChannel, o.program);
                order.append(nextChannel);
                ++nextChannel;
            }
            ch = channelOfProgram.value(o.program);
        } else if (!order.contains(9)) {
            order.append(9);
            programs.insert(9, 0);
        }
        fresh[ch].append({at, end, o.pitch, o.velocity, i});
    }
    for (auto it = fresh.constBegin(); it != fresh.constEnd(); ++it) {
        const int ch = it.key();
        for (const Placed &p : unstacked(it.value())) {
            notes[ch].append({int(p.at), 2, noteOn(ch, p.pitch, p.velocity)});
            notes[ch].append({int(p.end), 1, noteOff(ch, p.pitch)});
            ++c.newNotes;
        }
    }
    QList<RawEvent> conductor;
    for (const RawEvent &e : seedSong.conductor) {
        if (e.tick == 0) {
            conductor.append(e);
        }
    }
    c.smf = writeTracks(conductor, order, programs, notes);
    c.ok = true;
    return c;
}

QByteArray OrpheusConvert::withJoinNotes(const QByteArray &prompt, int *added) {
    if (added) {
        *added = 0;
    }
    const Song s = read(prompt);
    if (!s.ok || s.silentChannels.isEmpty() || s.notes.isEmpty()) {
        return prompt;
    }
    // the bar grid of the meter in effect at the end: a change inside the
    // prompt moves the bar lines (its tick is one)
    int numerator = s.numerator;
    int denominator = s.denominator;
    qint64 meterTick = 0;
    for (const RawEvent &e : s.conductor) {
        if (e.tick <= s.endTick && e.tick >= meterTick && e.bytes.size() >= 5 && uchar(e.bytes[1]) == 0x58) {
            numerator = qMax(1, int(uchar(e.bytes[3])));
            denominator = 1 << qMin(6, int(uchar(e.bytes[4])));
            meterTick = e.tick;
        }
    }
    // (a coarse division under a fine meter - 12 ticks a quarter in 3/64 - has
    // less than a tick per beat: at least one, the bar is no division by zero)
    const int beat = qMax(1, s.tpq * 4 / qMax(1, denominator));
    const qint64 bar = qint64(beat) * qMax(1, numerator);
    // the bar line after the last note
    const qint64 join = meterTick + ((s.endTick - meterTick + bar - 1) / bar) * bar;
    // the last bar's harmony: pitch classes by sounding time
    QHash<int, double> weight;
    for (const Note &n : s.notes) {
        if (n.channel == 9) continue;
        const qint64 overlap = qMin(n.endTick, join) - qMax(n.tick, join - bar);
        if (overlap > 0) {
            weight[n.pitch % 12] += double(overlap);
        }
    }
    QList<int> pcs = weight.keys();
    std::sort(pcs.begin(), pcs.end(), [&weight](int a, int b) {
        return weight.value(a) != weight.value(b) ? weight.value(a) > weight.value(b) : a < b;
    });
    if (pcs.isEmpty()) {
        pcs.append(0);
    }
    // EVERY instrument of the prompt joins, not only the announced ones:
    // with the new ones alone on the downbeat Orpheus took them for the new
    // band and dropped the instruments that were playing (all 10 variants).
    // The lowest instrument gets the strongest pitch class (the root).
    QList<int> pitched;
    for (int ch : s.channels) {
        if (ch != 9) pitched.append(ch);
    }
    std::stable_sort(pitched.begin(), pitched.end(), [&s](int a, int b) {
        return registerBase(s.programs.value(a)) < registerBase(s.programs.value(b));
    });
    QHash<int, int> joinPitch;
    for (int i = 0; i < pitched.size(); ++i) {
        const int ch = pitched.at(i);
        joinPitch.insert(ch, placeAbove(pcs.at(i % pcs.size()), registerBase(s.programs.value(ch))));
    }
    joinPitch.insert(9, 36);
    QList<QList<RawEvent>> tracks;
    tracks.append(s.conductor);
    for (int ch : s.channels) {
        QList<RawEvent> events;
        events.append({0, 0, programChange(ch, s.programs.value(ch, 0))});
        for (const Note &n : s.notes) {
            if (n.channel == ch) {
                events.append({int(n.tick), 2, noteOn(ch, n.pitch, n.velocity)});
                events.append({int(n.endTick), 1, noteOff(ch, n.pitch)});
            }
        }
        const int pitch = joinPitch.value(ch, 60);
        events.append({int(join), 2, noteOn(ch, pitch, ch == 9 ? 90 : 72)});
        events.append({int(join + qMax(1, beat / 2)), 1, noteOff(ch, pitch)});
        if (added) ++*added;
        tracks.append(events);
    }
    return MidiSnippet::writeSmf(s.tpq, tracks);
}

int OrpheusConvert::registerBase(int p) {
    if (p == kDrums) return 36;
    if ((p >= 32 && p <= 39) || p == 43 || p == 58) return 36;   // basses, contrabass, tuba
    if (p == 42 || p == 57 || p == 67 || p == 70 || p == 47) return 48; // cello, trombone, bari sax, bassoon, timpani
    if (p >= 24 && p <= 31) return 52;                            // guitars
    if (p == 40 || p == 110 || p == 68 || p == 109 || p == 56) return 67; // violin, fiddle, oboe, bagpipe, trumpet
    if ((p >= 72 && p <= 79) || (p >= 8 && p <= 15)) return 72;   // pipes, chromatic percussion
    if (p >= 80 && p <= 87) return 64;                            // synth leads
    return 60;
}

int OrpheusConvert::tonicOf(const QString &keyIn, bool *minor) {
    return tonicOf(keyIn, minor, nullptr);
}

int OrpheusConvert::tonicOf(const QString &keyIn, bool *minor, int *accidental) {
    if (minor) *minor = false;
    if (accidental) *accidental = 0;
    const QString key = keyIn.trimmed();
    if (key.isEmpty() || key.compare(QLatin1String("auto"), Qt::CaseInsensitive) == 0) {
        return -1;
    }
    static const QHash<QChar, int> letters = {{'C', 0}, {'D', 2}, {'E', 4}, {'F', 5},
                                              {'G', 7}, {'A', 9}, {'B', 11}};
    const QChar letter = key.at(0).toUpper();
    if (!letters.contains(letter)) {
        return -1;
    }
    int pc = letters.value(letter);
    int rest = 1;
    if (key.size() > 1) {
        const QChar a = key.at(1);
        if (a == QLatin1Char('#') || a == QChar(0x266F)) {
            ++pc;
            rest = 2;
            if (accidental) *accidental = 1;
        } else if (a == QLatin1Char('b') || a == QChar(0x266D)) {
            --pc;
            rest = 2;
            if (accidental) *accidental = -1;
        }
    }
    const QString tail = key.mid(rest).trimmed().toLower();
    if (minor) {
        *minor = (tail.startsWith(QLatin1Char('m')) && !tail.startsWith(QLatin1String("maj")))
                 || tail.contains(QLatin1String("minor"));
    }
    return (pc % 12 + 12) % 12;
}
