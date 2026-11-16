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

} // namespace

Result compare(const QList<DocumentNote> &document, const QList<QList<Note>> &readings, const Options &options) {
    Result result;
    result.readings = int(readings.size());
    result.heardBy = QList<int>(document.size(), 0);
    if (readings.isEmpty()) return result;
    const double tolerance = std::max(0.0, options.tolerance);

    // a written note: every reading is asked by itself whether it has that pitch starting
    // there - the readings' own starts may be further apart than what merges them
    std::vector<Starts> heardIn(size_t(readings.size()));
    for (int r = 0; r < readings.size(); ++r) {
        for (const Note &n : readings[r]) heardIn[size_t(r)][keyOf(n.drum, n.pitch, options.anyOctave)].push_back(n.onset);
        sortAll(&heardIn[size_t(r)]);
    }
    Starts writtenAt;
    for (int i = 0; i < document.size(); ++i) {
        const DocumentNote &d = document[i];
        const int key = keyOf(d.drum, d.pitch, options.anyOctave);
        writtenAt[key].push_back(d.onset);
        int count = 0;
        for (const Starts &starts : heardIn)
            if (hasOneWithin(starts, key, d.onset, tolerance)) ++count;
        result.heardBy[i] = count;
    }
    sortAll(&writtenAt);

    // a heard note (the readings merged as a transcription merges them) nothing written is near
    for (const Note &n : heardNotes(readings)) {
        if (hasOneWithin(writtenAt, keyOf(n.drum, n.pitch, options.anyOctave), n.onset, tolerance)) continue;
        result.missing << n;
    }
    std::stable_sort(result.missing.begin(), result.missing.end(),
                     [](const Note &a, const Note &b) { return a.onset < b.onset; });
    return result;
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
    result.seconds = (best - half) * kStep;
    if (result.seconds == 0.0) result.seconds = 0.0;   // no negative zero
    result.pairs = around(best);
    result.pairsAtZero = around(half);
    return result;
}

} // namespace TranscribeCompare
