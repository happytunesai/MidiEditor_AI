#include "MuScriptorTokens.h"

#include <QCoreApplication>
#include <QHash>

#include <algorithm>
#include <cmath>
#include <vector>

namespace MuScriptorTokens {

Event eventOf(int token) {
    if (token < 0 || token >= kVocab) return {};
    if (token == kPad) return {Type::Pad, 0};
    if (token == kEos) return {Type::Eos, 0};
    if (token == kUnk) return {Type::Unk, 0};
    if (token < kPitchBase) return {Type::Shift, token - kShiftBase};
    if (token < kVelocityBase) return {Type::Pitch, token - kPitchBase};
    if (token < kTie) return {Type::Velocity, token - kVelocityBase};
    if (token == kTie) return {Type::Tie, 0};
    if (token < kDrumBase) return {Type::Program, token - kProgramBase};
    return {Type::Drum, token - kDrumBase};
}

int tokenOf(Type type, int value) {
    switch (type) {
    case Type::Pad: return kPad;
    case Type::Eos: return kEos;
    case Type::Unk: return kUnk;
    case Type::Shift: return value >= 0 && value <= kMaxShift ? kShiftBase + value : -1;
    case Type::Pitch: return value >= 0 && value <= 127 ? kPitchBase + value : -1;
    case Type::Velocity: return value == 0 || value == 1 ? kVelocityBase + value : -1;
    case Type::Tie: return kTie;
    case Type::Program: return value >= 0 && value <= 129 ? kProgramBase + value : -1;
    case Type::Drum: return value >= 0 && value <= 127 ? kDrumBase + value : -1;
    case Type::Invalid: break;
    }
    return -1;
}

QString typeName(Type type) {
    switch (type) {
    case Type::Pad: return QStringLiteral("PAD");
    case Type::Eos: return QStringLiteral("EOS");
    case Type::Unk: return QStringLiteral("UNK");
    case Type::Shift: return QStringLiteral("shift");
    case Type::Pitch: return QStringLiteral("pitch");
    case Type::Velocity: return QStringLiteral("velocity");
    case Type::Tie: return QStringLiteral("tie");
    case Type::Program: return QStringLiteral("program");
    case Type::Drum: return QStringLiteral("drum");
    case Type::Invalid: break;
    }
    return QStringLiteral("invalid");
}

const QList<Instrument> &instruments() {
    // MT3_FULL_PLUS_GROUP_NAMES with get_group_program_map("MT3_FULL_PLUS"): the
    // group numbers index what the model learned and must not change.
    static const QList<Instrument> list = {
        {QStringLiteral("acoustic_piano"), 0, 0, {0, 1, 3, 6, 7}},
        {QStringLiteral("electric_piano"), 1, 2, {2, 4, 5}},
        {QStringLiteral("chromatic_percussion"), 2, 8, {8, 9, 10, 11, 12, 13, 14, 15}},
        {QStringLiteral("organ"), 3, 16, {16, 17, 18, 19, 20, 21, 22, 23}},
        {QStringLiteral("acoustic_guitar"), 4, 24, {24, 25}},
        {QStringLiteral("clean_electric_guitar"), 5, 26, {26, 27, 28}},
        {QStringLiteral("distorted_electric_guitar"), 6, 29, {29, 30, 31}},
        {QStringLiteral("acoustic_bass"), 7, 32, {32, 35}},
        {QStringLiteral("electric_bass"), 8, 33, {33, 34, 36, 37, 38, 39}},
        {QStringLiteral("violin"), 9, 40, {40}},
        {QStringLiteral("viola"), 10, 41, {41}},
        {QStringLiteral("cello"), 11, 42, {42}},
        {QStringLiteral("contrabass"), 12, 43, {43}},
        {QStringLiteral("orchestral_harp"), 13, 46, {46}},
        {QStringLiteral("timpani"), 14, 47, {47}},
        {QStringLiteral("string_ensemble"), 15, 48, {48, 49, 44, 45}},
        {QStringLiteral("synth_strings"), 16, 50, {50, 51}},
        {QStringLiteral("voice"), 17, 52, {52, 53, 54}},
        {QStringLiteral("orchestra_hit"), 18, 55, {55}},
        {QStringLiteral("trumpet"), 19, 56, {56, 59}},
        {QStringLiteral("trombone"), 20, 57, {57}},
        {QStringLiteral("tuba"), 21, 58, {58}},
        {QStringLiteral("french_horn"), 22, 60, {60}},
        {QStringLiteral("brass_section"), 23, 61, {61, 62, 63}},
        {QStringLiteral("soprano_and_alto_sax"), 24, 64, {64, 65}},
        {QStringLiteral("tenor_sax"), 25, 66, {66}},
        {QStringLiteral("baritone_sax"), 26, 67, {67}},
        {QStringLiteral("oboe"), 27, 68, {68}},
        {QStringLiteral("english_horn"), 28, 69, {69}},
        {QStringLiteral("bassoon"), 29, 70, {70}},
        {QStringLiteral("clarinet"), 30, 71, {71}},
        {QStringLiteral("flutes"), 31, 72, {72, 73, 74, 75, 76, 77, 78, 79}},
        {QStringLiteral("synth_lead"), 32, 80, {80, 81, 82, 83, 84, 85, 86, 87}},
        {QStringLiteral("synth_pad"), 33, 88, {88, 89, 90, 91, 92, 93, 94, 95}},
        {QStringLiteral("drums"), 36, kDrumProgram, {}},
    };
    return list;
}

QString instrumentLabel(const QString &id) {
    QString label = id;
    label.replace(QLatin1Char('_'), QLatin1Char(' '));
    if (!label.isEmpty()) label[0] = label[0].toUpper();
    return label;
}

QString instrumentDisplay(const QString &id) {
    // the same words as instrumentLabel(), extracted for translation
    static const char *const kLabels[][2] = {
        {"acoustic_piano", QT_TRANSLATE_NOOP("MuScriptorTokens", "Acoustic piano")},
        {"electric_piano", QT_TRANSLATE_NOOP("MuScriptorTokens", "Electric piano")},
        {"chromatic_percussion", QT_TRANSLATE_NOOP("MuScriptorTokens", "Chromatic percussion")},
        {"organ", QT_TRANSLATE_NOOP("MuScriptorTokens", "Organ")},
        {"acoustic_guitar", QT_TRANSLATE_NOOP("MuScriptorTokens", "Acoustic guitar")},
        {"clean_electric_guitar", QT_TRANSLATE_NOOP("MuScriptorTokens", "Clean electric guitar")},
        {"distorted_electric_guitar", QT_TRANSLATE_NOOP("MuScriptorTokens", "Distorted electric guitar")},
        {"acoustic_bass", QT_TRANSLATE_NOOP("MuScriptorTokens", "Acoustic bass")},
        {"electric_bass", QT_TRANSLATE_NOOP("MuScriptorTokens", "Electric bass")},
        {"violin", QT_TRANSLATE_NOOP("MuScriptorTokens", "Violin")},
        {"viola", QT_TRANSLATE_NOOP("MuScriptorTokens", "Viola")},
        {"cello", QT_TRANSLATE_NOOP("MuScriptorTokens", "Cello")},
        {"contrabass", QT_TRANSLATE_NOOP("MuScriptorTokens", "Contrabass")},
        {"orchestral_harp", QT_TRANSLATE_NOOP("MuScriptorTokens", "Orchestral harp")},
        {"timpani", QT_TRANSLATE_NOOP("MuScriptorTokens", "Timpani")},
        {"string_ensemble", QT_TRANSLATE_NOOP("MuScriptorTokens", "String ensemble")},
        {"synth_strings", QT_TRANSLATE_NOOP("MuScriptorTokens", "Synth strings")},
        {"voice", QT_TRANSLATE_NOOP("MuScriptorTokens", "Voice")},
        {"orchestra_hit", QT_TRANSLATE_NOOP("MuScriptorTokens", "Orchestra hit")},
        {"trumpet", QT_TRANSLATE_NOOP("MuScriptorTokens", "Trumpet")},
        {"trombone", QT_TRANSLATE_NOOP("MuScriptorTokens", "Trombone")},
        {"tuba", QT_TRANSLATE_NOOP("MuScriptorTokens", "Tuba")},
        {"french_horn", QT_TRANSLATE_NOOP("MuScriptorTokens", "French horn")},
        {"brass_section", QT_TRANSLATE_NOOP("MuScriptorTokens", "Brass section")},
        {"soprano_and_alto_sax", QT_TRANSLATE_NOOP("MuScriptorTokens", "Soprano and alto sax")},
        {"tenor_sax", QT_TRANSLATE_NOOP("MuScriptorTokens", "Tenor sax")},
        {"baritone_sax", QT_TRANSLATE_NOOP("MuScriptorTokens", "Baritone sax")},
        {"oboe", QT_TRANSLATE_NOOP("MuScriptorTokens", "Oboe")},
        {"english_horn", QT_TRANSLATE_NOOP("MuScriptorTokens", "English horn")},
        {"bassoon", QT_TRANSLATE_NOOP("MuScriptorTokens", "Bassoon")},
        {"clarinet", QT_TRANSLATE_NOOP("MuScriptorTokens", "Clarinet")},
        {"flutes", QT_TRANSLATE_NOOP("MuScriptorTokens", "Flutes")},
        {"synth_lead", QT_TRANSLATE_NOOP("MuScriptorTokens", "Synth lead")},
        {"synth_pad", QT_TRANSLATE_NOOP("MuScriptorTokens", "Synth pad")},
        {"drums", QT_TRANSLATE_NOOP("MuScriptorTokens", "Drums")},
    };
    for (const auto &row : kLabels) {
        if (id == QLatin1String(row[0])) {
            return QCoreApplication::translate("MuScriptorTokens", row[1]);
        }
    }
    return instrumentLabel(id);
}

QString instrumentIdForProgram(int program, bool drum) {
    if (drum || program == kDrumProgram) return QStringLiteral("drums");
    for (const Instrument &i : instruments())
        if (i.program == program) return i.id;
    return QString();
}

QList<int> groupsOf(const QStringList &ids) {
    QList<int> groups;
    for (const QString &id : ids)
        for (const Instrument &i : instruments())
            if (i.id == id) groups << i.group;
    return groups;
}

QList<int> forbiddenTokens(const QStringList &ids) {
    QSet<int> allowed;
    bool drums = false;
    for (const Instrument &i : instruments()) {
        if (!ids.contains(i.id)) continue;
        if (i.program == kDrumProgram) drums = true;
        else allowed.insert(i.program);
    }
    QList<int> forbidden;
    for (int program = 0; program <= 129; ++program)
        if (!allowed.contains(program)) forbidden << kProgramBase + program;
    if (!drums)
        for (int pitch = 0; pitch <= 127; ++pitch) forbidden << kDrumBase + pitch;
    return forbidden;
}

QList<int> tieSection(QList<Key> openKeys) {
    std::sort(openKeys.begin(), openKeys.end());
    QList<int> tokens;
    int program = -1;
    for (const Key &key : openKeys) {
        if (key.first != program) {
            tokens << kProgramBase + key.first;
            program = key.first;
        }
        tokens << kPitchBase + key.second;
    }
    tokens << kTie;
    return tokens;
}

// ---- OpenNoteTracker (events.py) ------------------------------------------

int OpenNoteTracker::indexOfOpen(const Key &key) const {
    for (int i = 0; i < _open.size(); ++i)
        if (_open[i].first == key) return i;
    return -1;
}

void OpenNoteTracker::endAll(double time, QList<Action> *actions) {
    for (const auto &entry : _open)
        actions->append({Action::End, entry.first.first, entry.first.second, time});
    _open.clear();
}

void OpenNoteTracker::beginChunk(double seekTime, double nextSeekTime, QList<Action> *actions) {
    // A chunk that never closed its prologue (no tie token) holds nothing: every
    // note still open ends at that chunk's start.
    if (_chunkStarted && _inPrologue) endAll(_seekTime, actions);
    _seekTime = seekTime;
    _nextSeekTime = nextSeekTime;
    _startTick = qint64(std::nearbyint(seekTime * kFrameRate));
    _tick = _startTick;
    _program = -1;
    _velocity = -1;
    _inPrologue = true;
    _skipRest = false;
    _tieSet.clear();
    _chunkStarted = true;
}

void OpenNoteTracker::feed(int token, QList<Action> *actions) {
    const Event event = eventOf(token);

    if (_inPrologue) {
        if (event.type == Type::Tie) {
            // the prologue ends: earlier notes it does not name end at the boundary
            _inPrologue = false;
            _velocity = -1;
            QList<QPair<Key, double>> kept;
            for (const auto &entry : _open) {
                if (_tieSet.contains(entry.first)) kept << entry;
                else actions->append({Action::End, entry.first.first, entry.first.second, _seekTime});
            }
            _open = kept;
        } else if (event.type == Type::Shift) {
            // no tie token: a malformed chunk - everything ends, the rest is dropped
            _inPrologue = false;
            _skipRest = true;
            endAll(_seekTime, actions);
        } else if (event.type == Type::Program) {
            _program = event.value;
        } else if (event.type == Type::Pitch && _program >= 0) {
            _tieSet.insert(Key(_program, event.value));
        }
        return;
    }
    if (_skipRest) return;

    switch (event.type) {
    case Type::Shift:
        if (event.value > 0) _tick = _startTick + event.value;
        break;
    case Type::Program:
        _program = event.value;
        break;
    case Type::Velocity:
        _velocity = event.value;
        break;
    case Type::Drum: {
        const double time = double(_tick) / kFrameRate;
        if (_nextSeekTime < 0.0 || time < _nextSeekTime)
            actions->append({Action::Drum, kDrumProgram, event.value, time});
        break;
    }
    case Type::Pitch: {
        if (_program < 0 || _velocity < 0) break;
        const double time = double(_tick) / kFrameRate;
        if (_nextSeekTime >= 0.0 && time >= _nextSeekTime) break;
        const Key key(_program, event.value);
        const int at = indexOfOpen(key);
        if (at >= 0) {
            _open.removeAt(at);
            actions->append({Action::End, key.first, key.second, time});
        }
        if (_velocity > 0) {
            _open.append({key, time});
            actions->append({Action::Start, key.first, key.second, time});
        }
        break;
    }
    default:
        break;
    }
}

void OpenNoteTracker::finish(QList<Action> *actions, double endSeconds) {
    if (_chunkStarted && _inPrologue) {
        endAll(_seekTime, actions);
        return;
    }
    for (const auto &entry : _open)
        actions->append({Action::End, entry.first.first, entry.first.second,
                         std::max(entry.second + kMinNoteSeconds, endSeconds)});
    _open.clear();
}

QList<Key> OpenNoteTracker::openKeys() const {
    QList<Key> keys;
    for (const auto &entry : _open) keys << entry.first;
    std::sort(keys.begin(), keys.end());
    return keys;
}

// ---- notes ------------------------------------------------------------------

void NoteAssembler::take(const QList<Action> &actions) {
    for (const Action &a : actions) {
        const Key key(a.program, a.pitch);
        if (a.kind == Action::Start) {
            _open.append({key, a.time});
        } else if (a.kind == Action::End) {
            for (int i = 0; i < _open.size(); ++i) {
                if (_open[i].first != key) continue;
                // A pitched note the model wrote on the drum "program" is a drum note,
                // as in the original (its instrument name is "drums").
                _notes.append({a.program == kDrumProgram, a.program, a.pitch, _open[i].second, a.time});
                _open.removeAt(i);
                break;
            }
        } else {
            _notes.append({true, kDrumProgram, a.pitch, a.time, a.time + kMinNoteSeconds});
        }
    }
}

QList<Note> NoteAssembler::notes() const {
    return cleanNotes(_notes);
}

QList<Note> cleanNotes(QList<Note> notes) {
    // validate_notes(fix=True)
    for (Note &n : notes) {
        if (n.onset > n.offset) n.offset = std::max(n.offset, n.onset + kMinNoteSeconds);
        else if (!n.drum && n.offset - n.onset < 0.01) n.offset = n.onset + kMinNoteSeconds;
    }
    return trimOverlaps(notes);
}

QList<Note> trimOverlaps(QList<Note> notes) {
    if (notes.size() <= 1) return notes;
    // trim_overlapping_notes: per (program, pitch, drum) in onset order, a note ends
    // where the next one starts; notes left without a length go
    std::stable_sort(notes.begin(), notes.end(), [](const Note &a, const Note &b) {
        if (a.program != b.program) return a.program < b.program;
        if (a.pitch != b.pitch) return a.pitch < b.pitch;
        if (a.drum != b.drum) return a.drum < b.drum;
        return a.onset < b.onset;
    });
    QList<Note> out;
    out.reserve(notes.size());
    for (int i = 0; i < notes.size(); ++i) {
        Note n = notes[i];
        if (i + 1 < notes.size()) {
            const Note &next = notes[i + 1];
            if (next.program == n.program && next.pitch == n.pitch && next.drum == n.drum && n.offset > next.onset)
                n.offset = next.onset;
        }
        if (n.onset < n.offset) out << n;
    }
    // sort_notes
    std::sort(out.begin(), out.end(), [](const Note &a, const Note &b) {
        if (a.onset != b.onset) return a.onset < b.onset;
        if (a.drum != b.drum) return a.drum < b.drum;
        if (a.program != b.program) return a.program < b.program;
        if (a.pitch != b.pitch) return a.pitch < b.pitch;
        return a.offset < b.offset;
    });
    return out;
}

QList<Note> shiftedBack(QList<Note> notes, double seconds) {
    QList<Note> out;
    out.reserve(notes.size());
    for (Note n : notes) {
        n.onset -= seconds;
        n.offset -= seconds;
        if (n.offset <= 0.0) continue;
        if (n.onset < 0.0) n.onset = 0.0;
        out << n;
    }
    return out;
}

QStringList foundInstruments(const QList<Note> &notes, double minShare) {
    QHash<QString, int> counts;
    int drums = 0;
    for (const Note &n : notes) {
        if (n.drum) ++drums;
        else ++counts[instrumentIdForProgram(n.program, false)];
    }
    const int total = int(notes.size());
    const int pitched = std::max(1, total - drums);
    QList<QPair<int, QString>> found;
    for (auto it = counts.constBegin(); it != counts.constEnd(); ++it)
        if (!it.key().isEmpty() && double(it.value()) / pitched >= minShare) found.append({it.value(), it.key()});
    std::sort(found.begin(), found.end(), [](const QPair<int, QString> &a, const QPair<int, QString> &b) {
        return a.first != b.first ? a.first > b.first : a.second < b.second;
    });
    QStringList ids;
    for (const QPair<int, QString> &f : found) ids << f.second;
    if (total > 0 && double(drums) / total >= minShare) ids << QStringLiteral("drums");
    return ids;
}

QList<Note> onlyInstruments(const QList<Note> &notes, const QStringList &ids) {
    if (ids.isEmpty()) return notes;
    const bool drums = ids.contains(QStringLiteral("drums"));
    QList<Note> out;
    out.reserve(notes.size());
    for (const Note &n : notes)
        if (n.drum ? drums : ids.contains(instrumentIdForProgram(n.program, false))) out << n;
    return out;
}

namespace {

struct Heard {
    int reading = 0;
    Note note;
};

struct Cluster {
    QList<Heard> heard;
    double first = 0.0;   ///< the earliest onset in it
    bool has(int reading) const {
        for (const Heard &h : heard)
            if (h.reading == reading) return true;
        return false;
    }
    bool sharesAReadingWith(const Cluster &other) const {
        for (const Heard &h : other.heard)
            if (has(h.reading)) return true;
        return false;
    }
};

double median(std::vector<double> values) {
    std::sort(values.begin(), values.end());
    const size_t n = values.size();
    return n % 2 ? values[n / 2] : 0.5 * (values[n / 2 - 1] + values[n / 2]);
}

} // namespace

QList<Note> mergeReadings(const QList<QList<Note>> &readings, int need, double window, int needDrums) {
    if (readings.isEmpty()) return {};
    if (readings.size() == 1) return readings.first();

    // every note with its reading, sorted so that one pitch of one instrument is a run in onset order
    QList<Heard> pool;
    for (int r = 0; r < readings.size(); ++r)
        for (const Note &n : readings[r]) pool << Heard{r, n};
    std::stable_sort(pool.begin(), pool.end(), [](const Heard &a, const Heard &b) {
        if (a.note.drum != b.note.drum) return a.note.drum < b.note.drum;
        if (a.note.pitch != b.note.pitch) return a.note.pitch < b.note.pitch;
        if (a.note.program != b.note.program) return a.note.program < b.note.program;
        if (a.note.onset != b.note.onset) return a.note.onset < b.note.onset;
        return a.reading < b.reading;
    });

    // 1. the same instrument: the earliest free note opens a cluster and takes, from every
    //    other reading, its first free note within the window
    QList<Cluster> clusters;
    QList<bool> used(pool.size(), false);
    for (int i = 0; i < pool.size(); ++i) {
        if (used[i]) continue;
        used[i] = true;
        Cluster c;
        c.first = pool[i].note.onset;
        c.heard << pool[i];
        for (int j = i + 1; j < pool.size(); ++j) {
            const Note &o = pool[j].note;
            if (o.drum != pool[i].note.drum || o.pitch != pool[i].note.pitch || o.program != pool[i].note.program) break;
            if (o.onset - c.first > window) break;
            if (used[j] || c.has(pool[j].reading)) continue;
            used[j] = true;
            c.heard << pool[j];
        }
        clusters << c;
    }

    // 2. the same pitch on different instruments: clusters that no reading is in twice
    std::stable_sort(clusters.begin(), clusters.end(), [](const Cluster &a, const Cluster &b) {
        const Note &x = a.heard.first().note, &y = b.heard.first().note;
        if (x.drum != y.drum) return x.drum < y.drum;
        if (x.pitch != y.pitch) return x.pitch < y.pitch;
        return a.first < b.first;
    });
    QList<Cluster> joined;
    QList<bool> gone(clusters.size(), false);
    for (int i = 0; i < clusters.size(); ++i) {
        if (gone[i]) continue;
        Cluster c = clusters[i];
        for (int j = i + 1; j < clusters.size() && c.heard.size() < readings.size(); ++j) {
            const Note &o = clusters[j].heard.first().note;
            if (o.drum != c.heard.first().note.drum || o.pitch != c.heard.first().note.pitch) break;
            if (clusters[j].first - c.first > window) break;
            if (gone[j] || o.drum || c.sharesAReadingWith(clusters[j])) continue;
            gone[j] = true;
            c.heard << clusters[j].heard;
        }
        joined << c;
    }

    QList<Note> out;
    for (const Cluster &c : joined) {
        if (c.heard.size() < (c.heard.first().note.drum && needDrums > 0 ? needDrums : need)) continue;
        std::vector<double> onsets, offsets;
        // the instrument most readings named; the earliest reading's when they are even
        int program = 0, best = 0, bestReading = int(readings.size());
        for (const Heard &h : c.heard) {
            onsets.push_back(h.note.onset);
            offsets.push_back(h.note.offset);
            int count = 0, firstReading = int(readings.size());
            for (const Heard &o : c.heard) {
                if (o.note.program != h.note.program) continue;
                ++count;
                firstReading = std::min(firstReading, o.reading);
            }
            if (count > best || (count == best && firstReading < bestReading)) {
                best = count;
                bestReading = firstReading;
                program = h.note.program;
            }
        }
        Note n = c.heard.first().note;
        n.program = program;
        n.onset = median(onsets);
        n.offset = median(offsets);
        n.votes = int(c.heard.size());
        out << n;
    }
    // medians of different readings can leave a pitch overlapping itself by a few milliseconds
    for (Note &n : out)
        if (!n.drum && n.offset - n.onset < kMinNoteSeconds) n.offset = n.onset + kMinNoteSeconds;
    return trimOverlaps(out);
}

} // namespace MuScriptorTokens
