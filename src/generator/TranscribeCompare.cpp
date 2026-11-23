#include "TranscribeCompare.h"

#include <QHash>

#include <algorithm>
#include <cmath>
#include <vector>

using MuScriptorTokens::Note;

namespace TranscribeCompare {

namespace {

/** What makes two notes "the same pitch": drums by their drum, pitched notes by
 *  their pitch or - any octave - by their pitch class. */
int keyOf(bool drum, int pitch, bool anyOctave) {
    if (drum) return 1000 + pitch;
    return anyOctave ? ((pitch % 12) + 12) % 12 : pitch;
}

/** The readings as one list: every note once, with the number of readings that have it. */
QList<Note> heardNotes(const QList<QList<Note>> &readings) {
    if (readings.size() == 1) {
        QList<Note> one = readings.first();
        for (Note &n : one) n.votes = 1;
        return one;
    }
    return MuScriptorTokens::mergeReadings(readings, 1);
}

using Starts = QHash<int, std::vector<double>>;   ///< per pitch, in onset order

bool hasOneWithin(const Starts &starts, int key, double onset, double tolerance) {
    const auto found = starts.constFind(key);
    if (found == starts.constEnd()) return false;
    const auto at = std::lower_bound(found->begin(), found->end(), onset - tolerance);
    return at != found->end() && *at <= onset + tolerance;
}

void sortAll(Starts *starts) {
    for (auto it = starts->begin(); it != starts->end(); ++it) std::sort(it->begin(), it->end());
}

/** A written note's start, how far off it may be, and its index in the document. */
struct WrittenAt {
    double onset = 0.0;
    double tolerance = 0.0;
    int index = 0;
};

/** A heard note's start and its index in its reading. */
struct HeardAt {
    double onset = 0.0;
    int index = 0;
};

using WrittenByKey = QHash<int, std::vector<WrittenAt>>;   ///< in onset order
using HeardByKey = QHash<int, std::vector<HeardAt>>;       ///< in onset order

/** The written and the heard starts of one key paired one to one: of every pair
 *  within the written note's tolerance, the nearer one first. Returns per written
 *  start the position of its heard start, -1 when it got none; \a heardTaken says
 *  which heard starts were used. */
std::vector<int> pairOneToOne(const std::vector<WrittenAt> &written, const std::vector<HeardAt> &heard,
                              std::vector<char> *heardTaken) {
    struct Candidate {
        double distance = 0.0;
        int written = 0;
        int heard = 0;
    };
    std::vector<Candidate> candidates;
    for (int w = 0; w < int(written.size()); ++w) {
        const WrittenAt &at = written[size_t(w)];
        auto it = std::lower_bound(heard.begin(), heard.end(), at.onset - at.tolerance,
                                   [](const HeardAt &h, double onset) { return h.onset < onset; });
        for (; it != heard.end() && it->onset <= at.onset + at.tolerance; ++it)
            candidates.push_back({std::fabs(it->onset - at.onset), w, int(it - heard.begin())});
    }
    std::stable_sort(candidates.begin(), candidates.end(),
                     [](const Candidate &a, const Candidate &b) { return a.distance < b.distance; });
    std::vector<int> writtenTo(written.size(), -1);
    heardTaken->assign(heard.size(), 0);
    for (const Candidate &c : candidates) {
        if (writtenTo[size_t(c.written)] >= 0 || (*heardTaken)[size_t(c.heard)]) continue;
        writtenTo[size_t(c.written)] = c.heard;
        (*heardTaken)[size_t(c.heard)] = 1;
    }
    return writtenTo;
}

/** Is there a written start of \a key within its own tolerance of \a onset?
 *  \a widest: the largest tolerance of any written note (where to look from). */
bool writtenNear(const WrittenByKey &written, int key, double onset, double widest) {
    const auto found = written.constFind(key);
    if (found == written.constEnd()) return false;
    auto it = std::lower_bound(found->begin(), found->end(), onset - widest,
                               [](const WrittenAt &w, double at) { return w.onset < at; });
    for (; it != found->end() && it->onset <= onset + widest; ++it)
        if (std::fabs(it->onset - onset) <= it->tolerance) return true;
    return false;
}

template <typename T>
void sortByOnset(QHash<int, std::vector<T>> *byKey) {
    for (auto it = byKey->begin(); it != byKey->end(); ++it)
        std::stable_sort(it->begin(), it->end(), [](const T &a, const T &b) { return a.onset < b.onset; });
}

} // namespace

Result compare(const QList<DocumentNote> &document, const QList<QList<Note>> &readings, const Options &options) {
    Result result;
    result.readings = int(readings.size());
    result.heardBy = QList<int>(document.size(), 0);
    if (readings.isEmpty()) return result;
    const double tolerance = std::max(0.0, options.tolerance);

    // the written notes by their exact key (and, for anyOctave, by pitch class)
    WrittenByKey writtenAt, writtenByClass;
    double widest = tolerance;
    for (int i = 0; i < document.size(); ++i) {
        const DocumentNote &d = document[i];
        const WrittenAt at{d.onset, std::max(tolerance, d.tolerance), i};
        widest = std::max(widest, at.tolerance);
        writtenAt[keyOf(d.drum, d.pitch, false)].push_back(at);
        if (options.anyOctave && !d.drum) writtenByClass[keyOf(false, d.pitch, true)].push_back(at);
    }
    sortByOnset(&writtenAt);
    sortByOnset(&writtenByClass);

    // a written note: every reading is asked by itself whether it has that pitch starting
    // there - the readings' own starts may be further apart than what merges them
    QList<QList<Note>> leftOver;   // per reading: its notes no written note stands for
    leftOver.reserve(readings.size());
    for (const QList<Note> &reading : readings) {
        HeardByKey heardAt;
        Starts byClass;
        for (int j = 0; j < reading.size(); ++j) {
            const Note &n = reading[j];
            heardAt[keyOf(n.drum, n.pitch, false)].push_back({n.onset, j});
            if (options.anyOctave && !n.drum) byClass[keyOf(false, n.pitch, true)].push_back(n.onset);
        }
        sortByOnset(&heardAt);
        sortAll(&byClass);
        std::vector<char> paired(size_t(document.size()), 0);
        std::vector<char> standsForOne(size_t(reading.size()), 0);
        for (auto it = writtenAt.constBegin(); it != writtenAt.constEnd(); ++it) {
            const auto heard = heardAt.constFind(it.key());
            if (heard == heardAt.constEnd()) continue;
            std::vector<char> taken;
            const std::vector<int> to = pairOneToOne(*it, *heard, &taken);
            for (size_t w = 0; w < to.size(); ++w)
                if (to[w] >= 0) paired[size_t((*it)[w].index)] = 1;
            for (size_t h = 0; h < taken.size(); ++h)
                if (taken[h]) standsForOne[size_t((*heard)[h].index)] = 1;
        }
        // another octave: an arrangement's doubling shares the one note the reading has
        if (options.anyOctave) {
            for (int i = 0; i < document.size(); ++i) {
                const DocumentNote &d = document[i];
                if (paired[size_t(i)] || d.drum) continue;
                if (hasOneWithin(byClass, keyOf(false, d.pitch, true), d.onset, std::max(tolerance, d.tolerance)))
                    paired[size_t(i)] = 1;
            }
        }
        for (int i = 0; i < document.size(); ++i)
            if (paired[size_t(i)]) ++result.heardBy[i];
        QList<Note> left;
        for (int j = 0; j < reading.size(); ++j) {
            if (standsForOne[size_t(j)]) continue;
            const Note &n = reading[j];
            if (options.anyOctave && !n.drum && writtenNear(writtenByClass, keyOf(false, n.pitch, true), n.onset, widest))
                continue;
            left << n;
        }
        leftOver << left;
    }

    // a heard note no written note stands for: what the readings have left over after
    // that same pairing, merged as a transcription merges them. Paired as merged notes
    // instead, one note that the readings heard further apart than the merge joins would
    // be several heard notes - all but one "missing", although each reading's note has
    // already counted for the written one above.
    result.missing = heardNotes(leftOver);
    std::stable_sort(result.missing.begin(), result.missing.end(),
                     [](const Note &a, const Note &b) { return a.onset < b.onset; });
    return result;
}

bool isClearOffset(const Offset &offset) {
    return offset.pairs > 0 && offset.pairs * 4 > offset.runnerUp * 5;
}

Offset likelyOffset(const QList<DocumentNote> &document, const QList<QList<Note>> &readings, double range) {
    Offset result;
    if (document.isEmpty() || readings.isEmpty() || range <= 0.0) return result;
    const QList<Note> heard = heardNotes(readings);
    Starts heardAt;
    for (const Note &n : heard) heardAt[keyOf(n.drum, n.pitch, false)].push_back(n.onset);
    sortAll(&heardAt);

    constexpr double kStep = 0.01;
    const int half = int(std::ceil(range / kStep));
    std::vector<int> histogram(size_t(2 * half + 1), 0);
    for (const DocumentNote &d : document) {
        const auto found = heardAt.constFind(keyOf(d.drum, d.pitch, false));
        if (found == heardAt.constEnd()) continue;
        auto at = std::lower_bound(found->begin(), found->end(), d.onset - range);
        for (; at != found->end() && *at <= d.onset + range; ++at) {
            const int bin = int(std::nearbyint((d.onset - *at) / kStep)) + half;
            if (bin >= 0 && bin < int(histogram.size())) ++histogram[size_t(bin)];
        }
    }
    // a start is rarely on the very 10 ms: three bins together; on a tie the smaller shift
    const auto around = [&](int bin) {
        int sum = 0;
        for (int b = std::max(0, bin - 1); b <= std::min(int(histogram.size()) - 1, bin + 1); ++b) sum += histogram[size_t(b)];
        return sum;
    };
    int best = half;
    for (int bin = 0; bin < int(histogram.size()); ++bin) {
        const int here = around(bin), top = around(best);
        if (here > top || (here == top && std::abs(bin - half) < std::abs(best - half))) best = bin;
    }
    // the best other shift: in repeating music one beat or one bar off fits nearly as well
    const int far = int(std::lround(kRunnerUpDistance / kStep));
    int runnerUp = 0;
    for (int bin = 0; bin < int(histogram.size()); ++bin)
        if (std::abs(bin - best) >= far) runnerUp = std::max(runnerUp, around(bin));
    result.seconds = (best - half) * kStep;
    if (result.seconds == 0.0) result.seconds = 0.0;   // no negative zero
    result.pairs = around(best);
    result.pairsAtZero = around(half);
    result.runnerUp = runnerUp;
    return result;
}

} // namespace TranscribeCompare
