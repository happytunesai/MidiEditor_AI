#include "MidiTokenizer.h"

#include <QHash>
#include <QMap>
#include <QString>

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <map>
#include <memory>
#include <optional>
#include <tuple>
#include <vector>

namespace MidiTokenizer {

namespace {

// The vocabulary (MIDITokenizerV2.__init__): pad, bos, eos, the six events,
// then the parameter ranges in this order.
enum Param { Time1, Time2, Duration, Track, Channel, Pitch, Velocity, Patch, Controller, Value, Bpm, Nn, Dd, Sf, Mi };
constexpr int kParamSize[] = {128, 16, 2048, 128, 16, 128, 128, 128, 128, 128, 384, 16, 4, 15, 2};

int paramFirst(Param p) {
    int first = 9;  // 3 specials + 6 events
    for (int i = 0; i < int(p); ++i) first += kParamSize[i];
    return first;
}

const QVector<Param> &paramList(Type t) {
    static const QVector<Param> note{Time1, Time2, Track, Channel, Pitch, Velocity, Duration};
    static const QVector<Param> patch{Time1, Time2, Track, Channel, Patch};
    static const QVector<Param> control{Time1, Time2, Track, Channel, Controller, Value};
    static const QVector<Param> tempo{Time1, Time2, Track, Bpm};
    static const QVector<Param> meter{Time1, Time2, Track, Nn, Dd};
    static const QVector<Param> key{Time1, Time2, Track, Sf, Mi};
    switch (t) {
    case Type::Note: return note;
    case Type::PatchChange: return patch;
    case Type::ControlChange: return control;
    case Type::SetTempo: return tempo;
    case Type::TimeSignature: return meter;
    case Type::KeySignature: return key;
    }
    return note;
}

// events_name_order of tokenize()
int sortOrder(Type t) {
    switch (t) {
    case Type::TimeSignature: return 0;
    case Type::KeySignature: return 1;
    case Type::SetTempo: return 2;
    case Type::PatchChange: return 3;
    case Type::ControlChange: return 4;
    case Type::Note: return 5;
    }
    return 5;
}

// Python's round(): half to even (the default rounding mode).
long long pyRound(double x) {
    return static_cast<long long>(std::nearbyint(x));
}

// ---- midi2score ------------------------------------------------------------

quint32 readVlq(const unsigned char *b, int end, int &i) {
    quint32 value = 0;
    for (int k = 0; k < 4 && i < end; ++k) {
        const unsigned char c = b[i++];
        value = (value << 7) | (c & 0x7F);
        if (!(c & 0x80)) break;
    }
    return value;
}

// A tokenizer event: [type, t1, t2, track, params...] as in tokenize().
struct Ev {
    Type type = Type::Note;
    QVector<int> p;  // t1, t2, track, then the event's own parameters
    bool operator==(const Ev &o) const { return type == o.type && p == o.p; }
};
using EvPtr = std::shared_ptr<Ev>;

// Python dict with insertion order: a key keeps its place when its value is
// replaced; pop() frees the key (a later insert goes to the end).
struct OrderedEvents {
    std::vector<std::pair<QVector<int>, EvPtr>> entries;  // empty value = popped
    std::map<QVector<int>, size_t> index;
    void set(const QVector<int> &key, const EvPtr &ev) {
        const auto it = index.find(key);
        if (it != index.end()) {
            entries[it->second].second = ev;
        } else {
            index[key] = entries.size();
            entries.push_back({key, ev});
        }
    }
    void pop(const QVector<int> &key) {
        const auto it = index.find(key);
        if (it == index.end()) return;
        entries[it->second].second.reset();
        index.erase(it);
    }
    QVector<EvPtr> values() const {
        QVector<EvPtr> out;
        for (const auto &e : entries)
            if (e.second) out << e.second;
        return out;
    }
};

QVector<int> keyOf(const Ev &e, int dropLast) {
    QVector<int> key{int(e.type)};
    for (int i = 0; i < e.p.size() - dropLast; ++i) key << e.p[i];
    return key;
}

// detect_key_signature(): the root of a major key whose 7 notes cover >= 70 %
std::optional<int> detectKey(const int hist[12]) {
    int sum = 0;
    for (int i = 0; i < 12; ++i) sum += hist[i];
    if (sum == 0) return std::nullopt;
    std::vector<std::pair<int, int>> byCount;  // count, pitch class
    for (int i = 0; i < 12; ++i) byCount.push_back({hist[i], i});
    std::stable_sort(byCount.begin(), byCount.end(), [](const auto &a, const auto &b) { return a.first > b.first; });
    int top = 0;
    for (int i = 0; i < 7; ++i) top += byCount[i].first;
    if (double(top) / double(sum) < 0.7) return std::nullopt;
    std::vector<int> keys;
    for (int i = 0; i < 7; ++i) keys.push_back(byCount[i].second);
    std::sort(keys.begin(), keys.end());
    std::vector<int> semitones;
    for (size_t i = 0; i < keys.size(); ++i) {
        const int dis = keys[i] - keys[(i + keys.size() - 1) % keys.size()];
        if (dis == 1 || dis == -11) semitones.push_back(keys[i]);
    }
    if (semitones.size() != 2) return std::nullopt;
    const int d = semitones[1] - semitones[0];
    if (d == 5) return semitones[0];
    if (d == 7) return semitones[1];
    return std::nullopt;
}

int keyToSf(int k, int mi) {
    int sf = (k * 7) % 12;
    if (sf > 6 || (mi == 1 && sf >= 5)) sf -= 12;
    return sf;
}

} // namespace

int eventId(Type type) {
    return 3 + int(type);
}

bool typeOfId(int id, Type *type) {
    if (id < 3 || id >= 3 + kTypes) return false;
    if (type) *type = Type(id - 3);
    return true;
}

const QVector<ParamRange> &paramsOf(Type type) {
    // Built once, all at a time: the GUI thread and a generation's worker thread
    // both read these, and a local static is only initialised safely as a whole.
    struct Table {
        QVector<ParamRange> ranges[kTypes];
    };
    static const Table table = []() {
        Table t;
        for (int i = 0; i < kTypes; ++i)
            for (Param p : paramList(Type(i))) t.ranges[i].append({paramFirst(p), kParamSize[p]});
        return t;
    }();
    return table.ranges[int(type)];
}

bool eventRow(Type type, const QVector<int> &params, Row *row) {
    const QVector<Param> &list = paramList(type);
    if (params.size() < list.size()) return false;
    Row out;
    out.fill(kPad);
    out[0] = eventId(type);
    for (int i = 0; i < list.size(); ++i) {
        if (params[i] < 0 || params[i] >= kParamSize[list[i]]) return false;
        out[1 + i] = paramFirst(list[i]) + params[i];
    }
    if (row) *row = out;
    return true;
}

Score readScore(const QByteArray &smf) {
    Score score;
    const auto *b = reinterpret_cast<const unsigned char *>(smf.constData());
    const int n = int(smf.size());
    if (n < 14 || smf.left(4) != "MThd") return score;
    auto chunkLength = [b](int at) {
        return (quint32(b[at]) << 24) | (quint32(b[at + 1]) << 16) | (quint32(b[at + 2]) << 8) | quint32(b[at + 3]);
    };
    const quint32 headerLength = chunkLength(4);
    if (headerLength > quint32(n - 8)) return score;
    score.ticks = (b[12] << 8) | b[13];
    if (score.ticks <= 0 || (score.ticks & 0x8000)) return score;
    int pos = 8 + int(headerLength);
    while (pos + 8 <= n) {
        const QByteArray id = smf.mid(pos, 4);
        const int end = pos + 8 + int(std::min<quint32>(chunkLength(pos + 4), quint32(n - pos - 8)));
        int i = pos + 8;
        pos = end;
        if (id != "MTrk") continue;
        // opus2score: a note goes into the track when it ends; open notes
        // first-in-first-out per channel*128+pitch (insertion-ordered keys)
        QVector<ScoreEvent> track;
        std::vector<std::pair<int, QVector<ScoreEvent>>> open;  // key, open notes
        auto openOf = [&open](int key) -> QVector<ScoreEvent> * {
            for (auto &o : open)
                if (o.first == key) return &o.second;
            return nullptr;
        };
        qint64 tick = 0;
        int running = 0;
        while (i < end) {
            tick += readVlq(b, end, i);
            if (i >= end) break;
            int status = b[i];
            if (status & 0x80) {
                ++i;
                if (status < 0xF0) running = status;
            } else if (running) {
                status = running;
            } else {
                break;
            }
            if (status == 0xFF) {
                if (i >= end) break;
                const int type = b[i++];
                const int len = int(readVlq(b, end, i));
                if (len < 0 || i + len > end) break;
                const unsigned char *d = b + i;
                i += len;
                if (type == 0x2F) break;
                ScoreEvent e;
                e.time = tick;
                if (type == 0x51 && len == 3) {
                    e.type = Type::SetTempo;
                    e.v[0] = (d[0] << 16) | (d[1] << 8) | d[2];
                    track << e;
                } else if (type == 0x58 && len == 4) {
                    e.type = Type::TimeSignature;
                    e.v[0] = d[0];
                    e.v[1] = d[1];
                    e.v[2] = d[2];
                    e.v[3] = d[3];
                    track << e;
                } else if (type == 0x59 && len == 2) {
                    e.type = Type::KeySignature;
                    e.v[0] = int(static_cast<signed char>(d[0]));
                    e.v[1] = d[1];
                    track << e;
                }
                continue;
            }
            if (status == 0xF0 || status == 0xF7) {
                const int len = int(readVlq(b, end, i));
                i += len;
                continue;
            }
            const int kind = status & 0xF0;
            const int ch = status & 0x0F;
            const int dataBytes = (kind == 0xC0 || kind == 0xD0) ? 1 : 2;
            if (i + dataBytes > end) break;
            const int d1 = b[i];
            const int d2 = dataBytes > 1 ? b[i + 1] : 0;
            i += dataBytes;
            if (kind == 0x80 || (kind == 0x90 && d2 == 0)) {
                QVector<ScoreEvent> *o = openOf(ch * 128 + d1);
                if (o && !o->isEmpty()) {
                    ScoreEvent e = o->takeFirst();
                    e.v[0] = int(tick - e.time);
                    track << e;
                }
            } else if (kind == 0x90) {
                ScoreEvent e;
                e.type = Type::Note;
                e.time = tick;
                e.v[1] = ch;
                e.v[2] = d1;
                e.v[3] = d2;
                if (QVector<ScoreEvent> *o = openOf(ch * 128 + d1)) {
                    o->append(e);
                } else {
                    open.push_back({ch * 128 + d1, {e}});
                }
            } else if (kind == 0xC0) {
                ScoreEvent e;
                e.type = Type::PatchChange;
                e.time = tick;
                e.v[0] = ch;
                e.v[1] = d1;
                track << e;
            } else if (kind == 0xB0) {
                ScoreEvent e;
                e.type = Type::ControlChange;
                e.time = tick;
                e.v[0] = ch;
                e.v[1] = d1;
                e.v[2] = d2;
                track << e;
            }
        }
        for (auto &o : open) {
            for (ScoreEvent e : o.second) {
                e.v[0] = int(tick - e.time);
                track << e;
            }
        }
        score.tracks << track;
    }
    score.ok = true;
    return score;
}

QByteArray writeScore(const Score &score) {
    struct RawEvent {
        int tick;
        int order;  // same tick: meta/program 0, note-off 1, note-on 2
        QByteArray bytes;
    };
    auto vlq = [](quint32 value) {
        QByteArray out(1, char(value & 0x7F));
        while (value >>= 7) out.prepend(char((value & 0x7F) | 0x80));
        return out;
    };
    auto be32 = [](QByteArray &a, quint32 v) {
        for (int i = 3; i >= 0; --i) a.append(char((v >> (8 * i)) & 0xFF));
    };
    QByteArray out("MThd");
    be32(out, 6);
    out.append(char(0)).append(char(1));
    out.append(char((score.tracks.size() >> 8) & 0xFF)).append(char(score.tracks.size() & 0xFF));
    out.append(char((score.ticks >> 8) & 0x7F)).append(char(score.ticks & 0xFF));
    for (const QVector<ScoreEvent> &track : score.tracks) {
        QList<RawEvent> events;
        for (const ScoreEvent &e : track) {
            const int t = int(e.time);
            QByteArray bytes;
            switch (e.type) {
            case Type::Note: {
                const int ch = e.v[1] & 0x0F;
                events.append({t, 2, QByteArray(1, char(0x90 | ch)) + char(e.v[2] & 0x7F) + char(e.v[3] & 0x7F)});
                events.append({t + e.v[0], 1, QByteArray(1, char(0x80 | ch)) + char(e.v[2] & 0x7F) + char(0)});
                continue;
            }
            case Type::PatchChange:
                bytes = QByteArray(1, char(0xC0 | (e.v[0] & 0x0F))) + char(e.v[1] & 0x7F);
                break;
            case Type::ControlChange:
                bytes = QByteArray(1, char(0xB0 | (e.v[0] & 0x0F))) + char(e.v[1] & 0x7F) + char(e.v[2] & 0x7F);
                break;
            case Type::SetTempo:
                bytes = QByteArray("\xFF\x51\x03", 3) + char((e.v[0] >> 16) & 0xFF) + char((e.v[0] >> 8) & 0xFF)
                        + char(e.v[0] & 0xFF);
                break;
            case Type::TimeSignature:
                bytes = QByteArray("\xFF\x58\x04", 3) + char(e.v[0]) + char(e.v[1]) + char(e.v[2]) + char(e.v[3]);
                break;
            case Type::KeySignature:
                bytes = QByteArray("\xFF\x59\x02", 3) + char(static_cast<signed char>(e.v[0])) + char(e.v[1]);
                break;
            }
            events.append({t, 0, bytes});
        }
        std::stable_sort(events.begin(), events.end(), [](const RawEvent &a, const RawEvent &b) {
            return a.tick != b.tick ? a.tick < b.tick : a.order < b.order;
        });
        QByteArray data;
        int last = 0;
        for (const RawEvent &e : events) {
            const int tick = std::max(last, e.tick);
            data += vlq(quint32(tick - last)) + e.bytes;
            last = tick;
        }
        data += QByteArray("\x00\xFF\x2F\x00", 4);
        out += "MTrk";
        be32(out, quint32(data.size()));
        out += data;
    }
    return out;
}

Rows tokenize(const Score &score, const Options &options) {
    const double tpb = double(score.ticks);
    OrderedEvents eventList;
    // insertion-ordered "dicts" as vectors of pairs
    std::vector<std::vector<std::pair<int, int>>> trackIdxMap(16);  // channel -> [(track, new track)]
    auto trMapFind = [&trackIdxMap](int c, int track) -> std::pair<int, int> * {
        for (auto &kv : trackIdxMap[c])
            if (kv.first == track) return &kv;
        return nullptr;
    };
    std::vector<std::pair<int, int>> trackIdxDict;  // channel -> first track
    auto dictGet = [](std::vector<std::pair<int, int>> &d, int k) -> std::pair<int, int> * {
        for (auto &kv : d)
            if (kv.first == k) return &kv;
        return nullptr;
    };
    QVector<int> channels, patchChannels;
    bool emptyChannel[16];
    std::fill(std::begin(emptyChannel), std::end(emptyChannel), true);
    QVector<int> channelNoteTracks[16];
    int noteKeyHist[12] = {};
    QVector<EvPtr> keySigs;
    std::vector<std::pair<int, QVector<int>>> trackToChannels;

    const int trackCount = std::min<int>(128, int(score.tracks.size()));
    for (int trackIdx = 0; trackIdx < trackCount; ++trackIdx) {
        std::map<std::pair<int, int>, std::pair<QVector<int>, EvPtr>> lastNotes;
        std::map<int, int> patchDict;
        std::map<std::pair<int, int>, int> controlDict;
        int lastBpm = 0;
        QVector<int> trackChannels;
        for (const ScoreEvent &event : score.tracks[trackIdx]) {
            int c = -1;
            const long long t = pyRound(16.0 * double(event.time) / tpb);
            auto ev = std::make_shared<Ev>();
            ev->type = event.type;
            ev->p = {int(t / 16), int(t % 16), trackIdx};
            switch (event.type) {
            case Type::Note: {
                c = event.v[1];
                const int p = event.v[2], v = event.v[3];
                if (c < 0 || c > 15) continue;
                const int d = int(std::max<long long>(1, pyRound(16.0 * double(event.v[0]) / tpb)));
                ev->p << c << p << v << d;
                emptyChannel[c] = false;
                if (!dictGet(trackIdxDict, c)) trackIdxDict.push_back({c, trackIdx});
                if (!channelNoteTracks[c].contains(trackIdx)) channelNoteTracks[c] << trackIdx;
                if (c != 9) noteKeyHist[p % 12] += 1;
                if (!trackChannels.contains(c)) trackChannels << c;
                break;
            }
            case Type::PatchChange: {
                c = event.v[0];
                const int p = event.v[1];
                if (c < 0 || c > 15) continue;
                ev->p << c << p;
                const auto it = patchDict.find(c);
                if (it != patchDict.end() && it->second == p) continue;
                patchDict[c] = p;
                if (!patchChannels.contains(c)) patchChannels << c;
                break;
            }
            case Type::ControlChange: {
                c = event.v[0];
                const int cc = event.v[1], v = event.v[2];
                if (c < 0 || c > 15) continue;
                ev->p << c << cc << v;
                const auto key = std::make_pair(c, cc);
                const int lastV = controlDict.count(key) ? controlDict[key] : (controlDict[key] = 0);
                if (std::abs(lastV - v) < options.ccEps) continue;
                controlDict[key] = v;
                break;
            }
            case Type::SetTempo: {
                const int tempo = event.v[0];
                if (tempo == 0) continue;
                const int bpm = std::min(int(60.0 / (double(tempo) / 1e6)), 383);
                ev->p << bpm;
                if (std::abs(lastBpm - bpm) < options.tempoEps) continue;
                lastBpm = bpm;
                break;
            }
            case Type::TimeSignature: {
                const int nn = event.v[0], dd = event.v[1];
                if (!(1 <= nn && nn <= 16 && 1 <= dd && dd <= 4)) continue;
                ev->p << nn - 1 << dd - 1;
                break;
            }
            case Type::KeySignature: {
                const int sf = event.v[0], mi = event.v[1];
                if (!(-7 <= sf && sf <= 7 && 0 <= mi && mi <= 1)) continue;
                ev->p << sf + 7 << mi;
                keySigs << ev;
                break;
            }
            }
            const bool dropTwo = event.type == Type::Note || event.type == Type::TimeSignature
                                 || event.type == Type::KeySignature;
            const QVector<int> key = keyOf(*ev, dropTwo ? 2 : 1);
            if (c != -1) {
                if (!channels.contains(c)) channels << c;
                if (!trMapFind(c, trackIdx)) trackIdxMap[c].push_back({trackIdx, 0});
            }
            if (event.type == Type::Note) {  // note overlap after quantisation
                const auto cp = std::make_pair(ev->p[3], ev->p[4]);
                const auto last = lastNotes.find(cp);
                if (last != lastNotes.end()) {
                    Ev &lastNote = *last->second.second;
                    const int lastT = lastNote.p[0] * 16 + lastNote.p[1];
                    lastNote.p.last() = std::max(0, std::min<int>(lastNote.p.last(), int(t - lastT)));
                    if (lastNote.p.last() == 0) eventList.pop(last->second.first);
                }
                lastNotes[cp] = {key, ev};
            }
            eventList.set(key, ev);
        }
        trackToChannels.push_back({trackIdx, trackChannels});
    }
    QVector<EvPtr> events = eventList.values();

    QVector<int> emptyChannels;
    for (int c : channels)
        if (emptyChannel[c]) emptyChannels << c;

    if (options.remapTrackChannel) {
        patchChannels.clear();
        int channelsCount = 0;
        std::vector<std::pair<int, int>> channelsMap;  // insertion-ordered
        if (channels.contains(9)) channelsMap.push_back({9, 9});
        if (options.removeEmptyChannels) {
            std::stable_sort(channels.begin(), channels.end(), [&emptyChannels](int a, int b) {
                return (emptyChannels.contains(a) ? 1 : 0) < (emptyChannels.contains(b) ? 1 : 0);
            });
        }
        for (int c : channels) {
            if (c == 9) continue;
            if (auto *kv = dictGet(channelsMap, c)) {
                kv->second = channelsCount;
            } else {
                channelsMap.push_back({c, channelsCount});
            }
            channelsCount += 1;
            if (channelsCount == 9) channelsCount = 10;
        }
        auto mapped = [&](int c) { return dictGet(channelsMap, c)->second; };
        channels.clear();
        for (const auto &kv : channelsMap) channels << kv.second;

        int trackCountNew = 0;
        std::vector<std::pair<int, int>> order = channelsMap;
        std::stable_sort(order.begin(), order.end(), [](const auto &a, const auto &b) { return a.second < b.second; });
        for (const auto &kv : order) {  // tracks to keep
            const int c = kv.first;
            if (options.removeEmptyChannels && emptyChannels.contains(c)) continue;
            for (auto &tr : trackIdxMap[c]) {
                const QVector<int> &noteTracks = channelNoteTracks[c];
                if (!noteTracks.isEmpty() && !noteTracks.contains(tr.first)) continue;
                tr.second = ++trackCountNew;
            }
        }
        for (const auto &kv : order) {  // tracks to remove
            const int c = kv.first;
            if (!(options.removeEmptyChannels && emptyChannels.contains(c))) continue;
            for (auto &tr : trackIdxMap[c]) {
                const QVector<int> &noteTracks = channelNoteTracks[c];
                if (!(!noteTracks.isEmpty() && !noteTracks.contains(tr.first))) continue;
                tr.second = ++trackCountNew;
            }
        }
        for (int &c : emptyChannels) c = mapped(c);
        trackIdxDict.clear();
        keySigs.clear();
        QVector<EvPtr> keySigToAdd, keySigToRemove;
        for (const EvPtr &ev : events) {
            const int trackIdx = ev->p[2];
            switch (ev->type) {
            case Type::Note: {
                const int c = ev->p[3];
                ev->p[3] = mapped(c);
                ev->p[2] = trMapFind(c, trackIdx)->second;
                if (!dictGet(trackIdxDict, ev->p[3])) trackIdxDict.push_back({ev->p[3], ev->p[2]});
                break;
            }
            case Type::SetTempo:
            case Type::TimeSignature:
                ev->p[2] = 0;
                break;
            case Type::KeySignature: {
                std::vector<std::pair<int, int>> newChannelTracks;
                for (int c = 0; c < 16; ++c) {
                    const auto *tr = trMapFind(c, trackIdx);
                    if (!tr) continue;
                    const int newTrack = tr->second;
                    const std::pair<int, int> ct{mapped(c), newTrack};
                    if (newTrack == 0) continue;
                    if (std::find(newChannelTracks.begin(), newChannelTracks.end(), ct) == newChannelTracks.end())
                        newChannelTracks.push_back(ct);
                }
                if (newChannelTracks.empty()) {
                    if (ev->p[2] == 0) {
                        keySigs << ev;
                        continue;
                    }
                    ev->p[2] = -1;
                    keySigToRemove << ev;
                    continue;
                }
                ev->p[2] = newChannelTracks[0].second;
                keySigs << ev;
                if (newChannelTracks[0].first == 9) ev->p[3] = 7;
                for (size_t k = 1; k < newChannelTracks.size(); ++k) {
                    auto copy = std::make_shared<Ev>(*ev);
                    copy->p[2] = newChannelTracks[k].second;
                    if (newChannelTracks[k].first == 9) copy->p[3] = 7;
                    keySigs << copy;
                    keySigToAdd << copy;
                }
                break;
            }
            case Type::ControlChange:
            case Type::PatchChange: {
                const int c = ev->p[3];
                ev->p[3] = mapped(c);
                int track = trackIdx;
                const QVector<int> &noteTracks = channelNoteTracks[c];
                if (!noteTracks.isEmpty() && !noteTracks.contains(track)) track = noteTracks.first();
                ev->p[2] = trMapFind(c, track)->second;
                if (ev->type == Type::PatchChange && !patchChannels.contains(ev->p[3])) patchChannels << ev->p[3];
                break;
            }
            }
        }
        for (const EvPtr &k : keySigToRemove) {  // list.remove(): the first equal one
            for (int i = 0; i < events.size(); ++i) {
                if (*events[i] == *k) {
                    events.removeAt(i);
                    break;
                }
            }
        }
        events << keySigToAdd;
        trackToChannels.clear();
        for (int c = 0; c < 16; ++c) {
            if (!dictGet(channelsMap, c)) continue;
            const int m = mapped(c);
            for (const auto &tr : trackIdxMap[c]) {
                auto it = std::find_if(trackToChannels.begin(), trackToChannels.end(),
                                       [&tr](const auto &kv) { return kv.first == tr.second; });
                if (it == trackToChannels.end()) {
                    trackToChannels.push_back({tr.second, {}});
                    it = trackToChannels.end() - 1;
                }
                if (!it->second.contains(m)) it->second << m;
            }
        }
    }

    if (options.addDefaultInstrument) {
        for (int c : channels) {
            const auto *first = dictGet(trackIdxDict, c);
            if (!patchChannels.contains(c) && first) {
                auto ev = std::make_shared<Ev>();
                ev->type = Type::PatchChange;
                ev->p = {0, 0, first->second, c, 0};
                events << ev;
            }
        }
    }

    const bool allDefault = std::all_of(keySigs.begin(), keySigs.end(), [](const EvPtr &k) { return k->p[3] == 7; });
    if (keySigs.isEmpty() || allDefault) {
        const std::optional<int> root = detectKey(noteKeyHist);
        if (root) {
            const int sf = keyToSf(*root, 0);
            if (keySigs.isEmpty()) {
                for (const auto &kv : trackToChannels) {
                    if (options.remapTrackChannel && kv.first == 0) continue;
                    const bool drumsOnly = kv.second.size() == 1 && kv.second[0] == 9;
                    auto ev = std::make_shared<Ev>();
                    ev->type = Type::KeySignature;
                    ev->p = {0, 0, kv.first, (drumsOnly ? 0 : sf) + 7, 0};
                    events << ev;
                }
            } else {
                for (const EvPtr &k : keySigs) {
                    const int tr = k->p[2];
                    const auto it = std::find_if(trackToChannels.begin(), trackToChannels.end(),
                                                 [tr](const auto &kv) { return kv.first == tr; });
                    if (it != trackToChannels.end() && it->second.size() == 1 && it->second[0] == 9) continue;
                    k->p[3] = sf + 7;
                    k->p[4] = 0;
                }
            }
        } else {
            for (const EvPtr &k : keySigs) {
                for (int i = 0; i < events.size(); ++i) {
                    if (*events[i] == *k) {
                        events.removeAt(i);
                        break;
                    }
                }
            }
        }
    }

    auto orderKey = [](const Ev &e) {
        return std::make_tuple(e.p[0], e.p[1], e.p[2], sortOrder(e.type));
    };
    std::stable_sort(events.begin(), events.end(),
                     [&orderKey](const EvPtr &a, const EvPtr &b) { return orderKey(*a) < orderKey(*b); });

    // the setup at the start: everything up to the first note's chord at time 0
    {
        OrderedEvents setup;
        bool notesInSetup = false;
        for (int i = 0; i < events.size(); ++i) {
            const Ev &event = *events[i];
            auto copy = std::make_shared<Ev>(event);
            if (event.type != Type::Note && event.type != Type::TimeSignature) {
                copy->p[0] = 0;
                copy->p[1] = 0;
            }
            bool hasNext = false, hasPre = false;
            if (i < events.size() - 1) {
                const Ev &next = *events[i + 1];
                hasNext = event.p[0] + event.p[1] == next.p[0] + next.p[1];
            }
            if (notesInSetup && i > 0) {
                const Ev &pre = *events[i - 1];
                hasPre = event.p[0] + event.p[1] == pre.p[0] + pre.p[1];
            }
            if ((event.type == Type::Note && !hasNext) || (notesInSetup && !hasPre)) {
                QVector<EvPtr> head = setup.values();
                std::stable_sort(head.begin(), head.end(),
                                 [&orderKey](const EvPtr &a, const EvPtr &b) { return orderKey(*a) < orderKey(*b); });
                events = head + events.mid(i);
                break;
            }
            if (event.type == Type::Note) notesInSetup = true;
            QVector<int> key{int(event.type)};
            const bool dropTwo = event.type == Type::Note || event.type == Type::TimeSignature
                                 || event.type == Type::KeySignature;
            for (int k = 2; k < event.p.size() - (dropTwo ? 2 : 1); ++k) key << event.p[k];
            setup.set(key, copy);
        }
    }

    Rows rows;
    Row special;
    if (options.addBosEos) {
        special.fill(kPad);
        special[0] = kBos;
        rows << special;
    }
    int lastT1 = 0;
    for (const EvPtr &evp : events) {
        Ev event = *evp;
        if (options.removeEmptyChannels
            && (event.type == Type::ControlChange || event.type == Type::PatchChange)
            && emptyChannels.contains(event.p[3])) {
            continue;
        }
        const int curT1 = event.p[0];
        event.p[0] = event.p[0] - lastT1;
        Row row;
        if (!eventRow(event.type, event.p, &row)) continue;
        rows << row;
        lastT1 = curT1;
    }
    if (options.addBosEos) {
        special.fill(kPad);
        special[0] = kEos;
        rows << special;
    }
    return rows;
}

Score detokenize(const Rows &rows) {
    Score score;
    score.ticks = 480;
    QMap<int, QVector<ScoreEvent>> tracks;
    long long t1 = 0;
    for (const Row &row : rows) {
        Type type;
        if (!typeOfId(row[0], &type)) continue;
        const QVector<ParamRange> &params = paramsOf(type);
        QVector<int> v;
        bool ok = true;
        for (int i = 0; i < params.size(); ++i) {
            const int value = row[1 + i] - params[i].first;
            if (value < 0 || value >= params[i].count) ok = false;
            v << value;
        }
        if (!ok) continue;
        t1 += v[0];
        const long long t = (t1 * 16 + v[1]) * 480 / 16;
        ScoreEvent e;
        e.type = type;
        e.time = t;
        switch (type) {
        case Type::Note:  // channel, pitch, velocity, duration
            e.v[0] = v[6] * 480 / 16;
            e.v[1] = v[3];
            e.v[2] = v[4];
            e.v[3] = v[5];
            break;
        case Type::PatchChange:
            e.v[0] = v[3];
            e.v[1] = v[4];
            break;
        case Type::ControlChange:
            e.v[0] = v[3];
            e.v[1] = v[4];
            e.v[2] = v[5];
            break;
        case Type::SetTempo:
            e.v[0] = int((60.0 / double(v[3] == 0 ? 1 : v[3])) * 1e6);
            break;
        case Type::TimeSignature:
            e.v[0] = v[3] + 1;
            e.v[1] = v[4] + 1;
            e.v[2] = 24;
            e.v[3] = 8;
            break;
        case Type::KeySignature:
            e.v[0] = v[3] - 7;
            e.v[1] = v[4];
            break;
        }
        tracks[v[2]] << e;
    }
    for (auto it = tracks.begin(); it != tracks.end(); ++it) {
        QVector<ScoreEvent> track = it.value();
        std::stable_sort(track.begin(), track.end(), [](const ScoreEvent &a, const ScoreEvent &b) { return a.time < b.time; });
        // overlapping notes: a note ends where the next one of its pitch starts
        std::map<std::pair<int, int>, qint64> lastNoteT;
        QVector<int> zeroLength;
        for (int i = int(track.size()) - 1; i >= 0; --i) {
            ScoreEvent &e = track[i];
            if (e.type != Type::Note) continue;
            const auto key = std::make_pair(e.v[1], e.v[2]);
            qint64 d = e.v[0];
            const auto last = lastNoteT.find(key);
            if (last != lastNoteT.end()) d = std::min<qint64>(d, std::max<qint64>(last->second - e.time, 0));
            lastNoteT[key] = e.time;
            e.v[0] = int(d);
            if (d == 0) zeroLength << i;
        }
        // list.remove() drops the first equal note; equal ones are interchangeable
        std::sort(zeroLength.begin(), zeroLength.end());
        for (int k = int(zeroLength.size()) - 1; k >= 0; --k) track.removeAt(zeroLength[k]);
        score.tracks << track;
    }
    score.ok = true;
    return score;
}

int composeKey(const QString &keyIn) {
    // app_onnx.py's key list: the index gives sf and major/minor
    static const char *const keys[] = {"Cb", "Abm", "Gb", "Ebm", "Db", "Bbm", "Ab", "Fm", "Eb", "Cm",
                                       "Bb", "Gm", "F", "Dm", "C", "Am", "G", "Em", "D", "Bm",
                                       "A", "F#m", "E", "C#m", "B", "G#m", "F#", "D#m", "C#", "A#m"};
    QString k = keyIn.trimmed();
    k.replace(QChar(0x266D), QLatin1Char('b')).replace(QChar(0x266F), QLatin1Char('#'));
    k.remove(QLatin1Char(' '));
    for (int i = 0; i < 30; ++i)
        if (k == QLatin1String(keys[i])) return i;
    // Another spelling of a key the list has ("G#" for Ab, "Dbm" for C#m,
    // "F# minor"): the Space refuses it by name, but the key itself can be told.
    if (k.isEmpty()) return -1;
    static const int letters[7] = {9, 11, 0, 2, 4, 5, 7};  // A..G
    const QChar letter = k.at(0).toUpper();
    if (letter < QLatin1Char('A') || letter > QLatin1Char('G')) return -1;
    int pc = letters[letter.unicode() - 'A'];
    int rest = 1, accidental = 0;
    if (k.size() > 1 && (k.at(1) == QLatin1Char('#') || k.at(1) == QLatin1Char('b'))) {
        accidental = k.at(1) == QLatin1Char('#') ? 1 : -1;
        pc += accidental;
        rest = 2;
    }
    const QString mode = k.mid(rest).toLower();
    bool minor = false;
    if (mode == QLatin1String("m") || mode == QLatin1String("min") || mode == QLatin1String("minor")) minor = true;
    else if (!mode.isEmpty() && mode != QLatin1String("maj") && mode != QLatin1String("major")) return -1;
    pc = ((pc % 12) + 12) % 12;
    // the major key with the same signature (a minor key's relative major);
    // its tonic is 7 x sf semitones above C
    const int majorPc = minor ? (pc + 3) % 12 : pc;
    int best = 0;
    bool found = false;
    for (int sf = -7; sf <= 7; ++sf) {
        if (((sf * 7) % 12 + 12) % 12 != majorPc) continue;
        if (!found || std::abs(sf) < std::abs(best) || (std::abs(sf) == std::abs(best) && (accidental < 0) == (sf < 0))) {
            best = sf;
            found = true;
        }
    }
    if (!found) return -1;
    return (best + 7) * 2 + (minor ? 1 : 0);
}

Rows composePrompt(const QVector<int> &programs, int drumKit, int bpm, const QString &meter,
                   const QString &key, QVector<int> *channels, QStringList *unexpressed) {
    Rows rows;
    Row row;
    row.fill(kPad);
    row[0] = kBos;
    rows << row;
    if (unexpressed) unexpressed->clear();
    const QString m = meter.trimmed();
    if (!m.isEmpty()) {
        const int nn = m.section(QLatin1Char('/'), 0, 0).toInt();
        const int den = m.section(QLatin1Char('/'), 1, 1).toInt();
        const int dd = den == 2 ? 1 : den == 4 ? 2 : den == 8 ? 3 : 0;
        if (m.contains(QLatin1Char('/')) && dd > 0 && eventRow(Type::TimeSignature, {0, 0, 0, nn - 1, dd - 1}, &row))
            rows << row;
        else if (unexpressed)
            *unexpressed << QStringLiteral("the meter \"%1\"").arg(m);
    }
    if (!key.trimmed().isEmpty()) {
        const int i = composeKey(key);
        if (i >= 0 && eventRow(Type::KeySignature, {0, 0, 0, i / 2 - 7 + 7, i % 2}, &row)) rows << row;
        else if (unexpressed)
            *unexpressed << QStringLiteral("the key \"%1\"").arg(key.trimmed());
    }
    if (bpm != 0 && eventRow(Type::SetTempo, {0, 0, 0, bpm}, &row)) rows << row;
    QVector<QPair<int, int>> patches;  // channel, program (insertion order)
    int ch = 0;
    for (int program : programs) {
        // 15 instruments fill every channel but the drums': one more has no
        // channel to go to (and would be listed as using one that does not exist)
        if (ch > 15) break;
        patches.append({ch, program});
        ch = ch != 8 ? ch + 1 : 10;
    }
    if (drumKit >= 0) patches.append({9, drumKit});
    for (int i = 0; i < patches.size(); ++i) {
        if (eventRow(Type::PatchChange, {0, 0, i + 1, patches[i].first, patches[i].second}, &row)) rows << row;
    }
    if (channels) {
        channels->clear();
        for (const auto &p : patches) *channels << p.first;
    }
    return rows;
}

} // namespace MidiTokenizer
