#include "GeneratedSplice.h"

#include "../midi/MidiChannel.h"
#include "../midi/MidiFile.h"
#include "../midi/MidiTrack.h"
#include "../MidiEvent/NoteOnEvent.h"
#include "../MidiEvent/OffEvent.h"

#include <QCoreApplication>
#include <QMap>

#include <algorithm>
#include <cmath>

namespace {

struct OutNote {
    int tick;
    int channel;
    int pitch;
    int trackIndex;
    NoteOnEvent *event;
    bool isPrompt = false;
};

QString tr(const char *text) {
    return QCoreApplication::translate("GeneratedSplice", text);
}

} // namespace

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
        p.error = tr("The variant could not be read.");
        return p;
    }
    p.generatedTpq = generated->ticksPerQuarter();
    const int srcTpq = prompt.ticksPerQuarter > 0 ? prompt.ticksPerQuarter : 192;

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
            const int trackIndex = on->track() ? generated->tracks()->indexOf(on->track()) : -1;
            out.append({it.key(), ch, on->note(), trackIndex, on});
        }
    }
    std::sort(out.begin(), out.end(), [](const OutNote &a, const OutNote &b) {
        return a.tick != b.tick ? a.tick < b.tick : a.pitch < b.pitch;
    });

    // Prompt notes back in the output: same pitch, start within 1/16 beat
    // (the model's grid), nearest unmatched candidate wins. Each match is a
    // vote for "output channel X is document channel Y".
    const double tolerance = double(p.generatedTpq) / 16.0 + 0.5;
    QHash<int, QHash<int, int>> votes; // output channel -> document channel -> count
    QList<MidiSnippet::PromptNote> promptNotes = prompt.notes;
    std::sort(promptNotes.begin(), promptNotes.end(),
              [](const MidiSnippet::PromptNote &a, const MidiSnippet::PromptNote &b) {
                  return a.tick < b.tick;
              });
    for (const MidiSnippet::PromptNote &pn : promptNotes) {
        const double expected = double(pn.tick) * double(p.generatedTpq) / double(srcTpq);
        int best = -1;
        double bestDistance = tolerance;
        for (int i = 0; i < out.size(); ++i) {
            const OutNote &o = out[i];
            if (double(o.tick) > expected + tolerance) {
                break; // sorted by tick
            }
            if (o.isPrompt || o.pitch != pn.pitch) {
                continue;
            }
            const double d = std::fabs(double(o.tick) - expected);
            if (d <= bestDistance) {
                bestDistance = d;
                best = i;
            }
        }
        if (best < 0) {
            ++p.promptNotesMissing;
            continue;
        }
        out[best].isPrompt = true;
        ++p.promptNotesFound;
        votes[out[best].channel][pn.channel]++;
    }

    // Output channel -> document channel.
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

    QMap<int, QList<MidiEvent *>> byTarget;
    for (const OutNote &o : out) {
        if (o.isPrompt) {
            continue;
        }
        int target = channelMap.value(o.channel, -1);
        if (target < 0 && o.trackIndex >= 1 && o.trackIndex <= prompt.channels.size()) {
            // No prompt note on this output channel: snippet track k plays
            // prompt.channels[k-1], and the remap keeps the track order.
            target = prompt.channels.at(o.trackIndex - 1);
        }
        if (target < 0) {
            ++p.droppedNotes;
            continue;
        }
        byTarget[target].append(o.event);
        p.channelOf.insert(o.event, target);
        ++p.newNotes;
        if (p.firstNewTick < 0 || o.tick < p.firstNewTick) {
            p.firstNewTick = o.tick;
        }
        p.lastNewTick = qMax(p.lastNewTick, o.tick);
    }

    for (auto it = byTarget.constBegin(); it != byTarget.constEnd(); ++it) {
        TrackImport::Track t;
        QString base = prompt.trackNames.value(it.key());
        if (base.isEmpty()) {
            base = tr("Channel %1").arg(it.key());
        }
        t.name = base + QStringLiteral(" - gen ") + variantLabel;
        t.assignedChannel = it.key();
        t.events = it.value();
        p.tracks.append(t);
    }
    if (p.tracks.isEmpty()) {
        p.error = p.droppedNotes > 0
            ? tr("The variant only added notes on instruments the prompt does not have.")
            : tr("The variant contains no new notes.");
        return p;
    }
    p.ok = true;
    return p;
}

GeneratedSplice::Summary GeneratedSplice::summarize(const QByteArray &smf) {
    Summary s;
    const auto *b = reinterpret_cast<const unsigned char *>(smf.constData());
    const int n = smf.size();
    if (n < 14 || smf.left(4) != "MThd") {
        return s;
    }
    const int headerLength = (b[4] << 24) | (b[5] << 16) | (b[6] << 8) | b[7];
    s.ticksPerQuarter = (b[12] << 8) | b[13];
    int pos = 8 + headerLength;
    while (pos + 8 <= n) {
        const QByteArray id = smf.mid(pos, 4);
        const int length = (b[pos + 4] << 24) | (b[pos + 5] << 16) | (b[pos + 6] << 8) | b[pos + 7];
        const int end = qMin(n, pos + 8 + qMax(0, length));
        int i = pos + 8;
        pos = end;
        if (id != "MTrk") {
            continue;
        }
        int tick = 0;
        int running = 0;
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
            tick += delta;
            if (i >= end) {
                break;
            }
            int status = b[i];
            if (status == 0xFF) {
                i += 2;
                int len = 0;
                if (!readVlq(len)) {
                    break;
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
            const int dataBytes = (type == 0xC0 || type == 0xD0) ? 1 : 2;
            if (i + dataBytes > end) {
                break;
            }
            if (type == 0x90 && b[i + 1] > 0) {
                ++s.notes;
                s.lastNoteTick = qMax(s.lastNoteTick, tick);
            }
            i += dataBytes;
        }
    }
    s.ok = s.ticksPerQuarter > 0;
    return s;
}
