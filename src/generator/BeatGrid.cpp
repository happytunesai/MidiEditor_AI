#include "BeatGrid.h"

#include <algorithm>
#include <cmath>
#include <limits>

namespace BeatGrid {

namespace {

// beats.py's constants
constexpr double kMaxTempoResidual = 0.05;   // of a beat: beyond it the tempo is not steady
constexpr double kMinMeterAgreement = 0.9;
constexpr double kExtraBeatSpacing = 0.7;
constexpr int kOnsetSubdivisions[] = {1, 2, 3, 4, 6, 8, 12, 16, 24};
constexpr double kMinOnsetConcentration = 0.5;
constexpr int kMinOnsets = 40;
constexpr double kMaxOnsetDelay = 0.04;
constexpr int kSmoothingWindow = 9;
constexpr double kPi = 3.14159265358979323846;

// the editor's own: following the downbeats
// this many downbeats in a row, whole bars apart, on another beat of the bar: the
// bars have moved. Fewer would follow a slip of the tracker: where it loses the beat
// for a few bars, three downbeats in a row can agree by chance.
constexpr size_t kSettledDownbeats = 4;
// of a beat: a downbeat further than this from the nearest beat sits between two
// beats and names neither
constexpr double kDownbeatOnBeat = 0.3;

/** Python's float %: the result has the divisor's sign. */
double pyMod(double a, double b) {
    double r = std::fmod(a, b);
    if (r != 0.0 && ((r < 0.0) != (b < 0.0))) r += b;
    return r;
}

/** Python's round(): halves go to the even neighbour. */
double pyRound(double x) {
    return std::nearbyint(x);
}

/** np.interp: linear between the knots, the end values beyond them. */
double interp(double x, const double *xp, const double *fp, size_t n) {
    if (n == 0) return 0.0;
    // (written so that a NaN takes the first end: it fails every comparison and would
    // otherwise send the search past the last knot)
    if (!(x > xp[0])) return fp[0];
    if (x >= xp[n - 1]) return fp[n - 1];
    // xp[j] <= x < xp[j + 1]; kept inside the knots for knots that are not in order
    const size_t found = size_t(std::upper_bound(xp, xp + n, x) - xp);
    const size_t j = std::min(std::max<size_t>(found, 1), n - 1) - 1;
    const double slope = (fp[j + 1] - fp[j]) / (xp[j + 1] - xp[j]);
    return slope * (x - xp[j]) + fp[j];
}

/** midi.py's _extrapolated: np.interp, but the end segments' slopes continue. */
double extrapolated(double x, const std::vector<double> &xp, const std::vector<double> &fp) {
    const size_t n = xp.size();
    if (n < 2) return n == 1 ? fp[0] : 0.0;
    if (x < xp[0]) return fp[0] + (x - xp[0]) * (fp[1] - fp[0]) / (xp[1] - xp[0]);
    if (x > xp[n - 1]) return fp[n - 1] + (x - xp[n - 1]) * (fp[n - 1] - fp[n - 2]) / (xp[n - 1] - xp[n - 2]);
    return interp(x, xp.data(), fp.data(), n);
}

/** Index of the beat closest to \a time (the first of equals). */
int nearest(const std::vector<double> &beats, double time) {
    int best = 0;
    double bestDistance = std::numeric_limits<double>::infinity();
    for (size_t i = 0; i < beats.size(); ++i) {
        const double d = std::fabs(beats[i] - time);
        if (d < bestDistance) {
            bestDistance = d;
            best = int(i);
        }
    }
    return best;
}

double median(std::vector<double> v) {
    if (v.empty()) return 0.0;
    std::sort(v.begin(), v.end());
    const size_t n = v.size();
    return n % 2 ? v[n / 2] : 0.5 * (v[n / 2 - 1] + v[n / 2]);
}

/** The value at x = 0 of the parabola fitted through (x[i], y[i]) by least squares. */
double parabolaAtZero(const std::vector<double> &x, const std::vector<double> &y) {
    // normal equations of y = a + b x + c x^2, solved for a (Cramer's rule)
    double s0 = double(x.size()), s1 = 0, s2 = 0, s3 = 0, s4 = 0, t0 = 0, t1 = 0, t2 = 0;
    for (size_t i = 0; i < x.size(); ++i) {
        const double xi = x[i], x2 = xi * xi;
        s1 += xi;
        s2 += x2;
        s3 += x2 * xi;
        s4 += x2 * x2;
        t0 += y[i];
        t1 += y[i] * xi;
        t2 += y[i] * x2;
    }
    const double det = s0 * (s2 * s4 - s3 * s3) - s1 * (s1 * s4 - s3 * s2) + s2 * (s1 * s3 - s2 * s2);
    const double detA = t0 * (s2 * s4 - s3 * s3) - s1 * (t1 * s4 - s3 * t2) + s2 * (t1 * s3 - s2 * t2);
    return det != 0.0 ? detA / det : (x.empty() ? 0.0 : t0 / s0);
}

/** midi.py's smoothed_beats: every beat moved onto a parabola through its neighbours. */
std::vector<double> smoothedBeats(const std::vector<double> &beats) {
    const int n = int(beats.size());
    if (n < 4) return beats;
    const int width = std::min(kSmoothingWindow, n);
    std::vector<double> out(static_cast<size_t>(n));
    std::vector<double> x(static_cast<size_t>(width)), y(static_cast<size_t>(width));
    for (int i = 0; i < n; ++i) {
        const int lo = std::min(std::max(0, i - width / 2), n - width);
        for (int k = 0; k < width; ++k) {
            x[size_t(k)] = double(lo + k - i);
            y[size_t(k)] = beats[size_t(lo + k)];
        }
        out[size_t(i)] = parabolaAtZero(x, y);
    }
    return out;
}

/** midi.py's rescaled_beats. */
std::vector<double> rescaledBeats(std::vector<double> beats, double scale, double downbeat) {
    while (scale > 1.0) {
        if (beats.empty()) break;
        std::vector<double> doubled(2 * beats.size() - 1);
        for (size_t i = 0; i < beats.size(); ++i) doubled[2 * i] = beats[i];
        for (size_t i = 0; i + 1 < beats.size(); ++i) doubled[2 * i + 1] = (beats[i] + beats[i + 1]) / 2.0;
        beats = doubled;
        scale /= 2.0;
    }
    while (scale < 1.0 && beats.size() >= 4) {
        std::vector<double> half;
        for (size_t i = size_t(nearest(beats, downbeat) % 2); i < beats.size(); i += 2) half.push_back(beats[i]);
        beats = half;
        scale *= 2.0;
    }
    return beats;
}

int scaledMeter(int beatsPerBar, double scale) {
    if (beatsPerBar <= 0) return 0;
    const double scaled = beatsPerBar * scale;
    return scaled >= 1.0 && scaled == std::floor(scaled) ? int(scaled) : beatsPerBar;
}

/** midi.py's measure_subdivision. */
int measureSubdivision(const std::vector<double> &onsets, Grid grid) {
    if (onsets.empty()) return 0;
    if (grid.steady) {
        const double period = 60.0 / grid.bpm;
        const auto [lo, hi] = std::minmax_element(onsets.begin(), onsets.end());
        const double first = std::floor((*lo - grid.firstDownbeat) / period);
        const double last = std::ceil((*hi - grid.firstDownbeat) / period);
        grid.beats.clear();
        for (double k = first; k <= last; k += 1.0) grid.beats.push_back(grid.firstDownbeat + period * k);
    }
    const OnsetDelay measured = estimateOnsetDelay(onsets, grid);
    return measured.found ? measured.subdivision : 0;
}

/** The least-squares line through the beats over their index. */
void lineThrough(const std::vector<double> &beats, double *slope, double *intercept) {
    const size_t n = beats.size();
    double meanIndex = double(n - 1) / 2.0, meanBeat = 0.0;
    for (double b : beats) meanBeat += b;
    meanBeat /= double(n);
    double num = 0.0, den = 0.0;
    for (size_t i = 0; i < n; ++i) {
        num += (double(i) - meanIndex) * (beats[i] - meanBeat);
        den += (double(i) - meanIndex) * (double(i) - meanIndex);
    }
    *slope = num / den;
    *intercept = meanBeat - *slope * meanIndex;
}

/** The beats the \a downbeats sit on, each moved by \a shift beats: the bar
 *  lines to follow, increasing. A downbeat between two beats names neither. */
std::vector<double> downbeatsOnBeats(const std::vector<double> &beats, const std::vector<double> &downbeats, int shift) {
    std::vector<double> out;
    const int count = int(beats.size());
    if (count < 2) return out;
    int last = -1;
    for (double d : downbeats) {
        const int i = nearest(beats, d);
        const double gap = i + 1 < count ? beats[size_t(i + 1)] - beats[size_t(i)] : beats[size_t(i)] - beats[size_t(i - 1)];
        if (std::fabs(d - beats[size_t(i)]) > kDownbeatOnBeat * gap) continue;
        const int moved = i + shift;
        if (moved < 0 || moved >= count || moved <= last) continue;
        last = moved;
        out.push_back(beats[size_t(moved)]);
    }
    return out;
}

struct OddBar {
    int start = 0;   ///< in beats from the first bar line on a downbeat
    int beats = 0;
};

/** The downbeats from \a first on: kSettledDownbeats of them, whole bars apart? */
bool settled(const std::vector<int> &downbeats, size_t first, int bar) {
    if (first + kSettledDownbeats > downbeats.size()) return false;
    for (size_t k = 1; k < kSettledDownbeats; ++k) {
        const int apart = downbeats[first + k] - downbeats[first + k - 1];
        if (apart <= 0 || apart % bar != 0) return false;
    }
    return true;
}

/** The bars of another length that keep bar lines on the downbeats.
 *  \a downbeats: whole beats after a bar line that sits on a downbeat (beat 0),
 *  increasing; the bars before it have \a bar beats. A single downbeat off the
 *  bar lines is a slip of the tracker and changes nothing; where
 *  kSettledDownbeats in a row agree on another beat of the bar, the bar before
 *  them ends there. */
std::vector<OddBar> oddBars(const std::vector<int> &downbeats, int bar) {
    std::vector<OddBar> odd;
    if (bar <= 0) return odd;
    int origin = 0;   // a bar line of the bars that hold so far
    size_t i = 0;
    while (i < downbeats.size()) {
        const int off = downbeats[i] > origin ? (downbeats[i] - origin) % bar : 0;
        if (off == 0 || !settled(downbeats, i, bar)) {
            ++i;
            continue;
        }
        const int line = downbeats[i] - off;   // the last bar line before the downbeat
        // one beat too many goes into the bar before: a bar of a single beat reads worse
        if (off == 1 && line - bar >= origin) odd.push_back({line - bar, bar + 1});
        else odd.push_back({line, off});
        origin = downbeats[i];
        i += kSettledDownbeats;
    }
    return odd;
}

/** Is \a position (beats from the same bar line as \a odd) a bar line? */
bool isBarLine(double position, const std::vector<OddBar> &odd, int bar) {
    double from = 0.0;   // a bar line of the bars of \a bar beats the position sits in
    for (const OddBar &o : odd) {
        if (position < double(o.start)) break;
        if (position < double(o.start + o.beats)) return position == double(o.start);
        from = double(o.start + o.beats);
    }
    return pyMod(position - from, double(bar)) == 0.0;
}

/** The meters and the report of \a odd in \a timeline, whose beat \a first is
 *  the bar line the odd bars are counted from. */
void setBars(Timeline *timeline, const std::vector<OddBar> &odd, int first, int bar) {
    timeline->meters = {{0, bar}};
    timeline->barShifts.clear();
    int number = 1;   // of the bar that starts at `at`
    int at = 0;
    for (const OddBar &o : odd) {
        const int start = o.start + first;
        if (start < at) continue;   // before the file starts: it has no place in it
        number += (start - at) / bar;
        if (timeline->meters.back().first == start) timeline->meters.back().second = o.beats;
        else timeline->meters.push_back({start, o.beats});
        timeline->meters.push_back({start + o.beats, bar});
        timeline->barShifts.push_back(
            {number, o.beats, timeline->secondsAt(double(start)) - timeline->secondsAt(0.0)});
        ++number;
        at = start + o.beats;
    }
    // a change to the length the bars have already says nothing
    std::vector<std::pair<int, int>> changes;
    for (const std::pair<int, int> &m : timeline->meters)
        if (changes.empty() || changes.back().second != m.second) changes.push_back(m);
    timeline->meters = changes;
}

} // namespace

double Grid::barOffset(double minShift) const {
    // no meter: bars of one beat, so that the beat lines sit on the beats
    const double step = (beatsPerBar > 0 ? beatsPerBar : 1) * 60.0 / bpm;
    double offset = pyMod(step - pyMod(firstDownbeat, step), step);
    if (offset < minShift) offset += step * std::ceil((minShift - offset) / step);
    return offset;
}

// ---- beat-this ------------------------------------------------------------------

std::vector<Chunk> splitPiece(int frames, int chunk, int border) {
    // a chunk no longer than its two borders would never move on through the piece
    if (frames <= 0 || border < 0 || chunk - 2 * border <= 0) return {};
    std::vector<int> starts;
    for (int s = -border; s < frames - border; s += chunk - 2 * border) starts.push_back(s);
    if (!starts.empty() && frames > chunk - 2 * border) starts.back() = frames - (chunk - border);
    std::vector<Chunk> out;
    for (int start : starts) {
        Chunk c;
        c.start = start;
        c.from = std::max(start, 0);
        c.to = std::min(start + chunk, frames);
        c.left = std::max(0, -start);
        c.right = std::max(0, std::min(border, start + chunk - frames));
        out.push_back(c);
    }
    return out;
}

namespace {

/** Frames that are the maximum of their +-3 neighbourhood and above 0, with
 *  neighbouring ones merged into their mean (beat-this' deduplicate_peaks). */
std::vector<double> peakFrames(const std::vector<float> &logits) {
    const int n = int(logits.size());
    std::vector<double> out;
    bool open = false;
    double mean = 0.0;
    int count = 0;
    for (int i = 0; i < n; ++i) {
        float best = logits[size_t(i)];
        for (int k = std::max(0, i - 3); k <= std::min(n - 1, i + 3); ++k) best = std::max(best, logits[size_t(k)]);
        if (logits[size_t(i)] != best || !(logits[size_t(i)] > 0.0f)) continue;
        if (open && double(i) - mean <= 1.0) {
            ++count;
            mean += (double(i) - mean) / count;
        } else {
            if (open) out.push_back(mean);
            open = true;
            mean = double(i);
            count = 1;
        }
    }
    if (open) out.push_back(mean);
    return out;
}

} // namespace

void pickPeaks(const std::vector<float> &beatLogits, const std::vector<float> &downbeatLogits, int fps,
               std::vector<double> *beats, std::vector<double> *downbeats) {
    beats->clear();
    downbeats->clear();
    for (double f : peakFrames(beatLogits)) beats->push_back(f / fps);
    std::vector<double> down;
    for (double f : peakFrames(downbeatLogits)) down.push_back(f / fps);
    if (!beats->empty())
        for (double &d : down) d = (*beats)[size_t(nearest(*beats, d))];   // onto the nearest beat
    std::sort(down.begin(), down.end());
    down.erase(std::unique(down.begin(), down.end()), down.end());
    *downbeats = down;
}

// ---- the grid -------------------------------------------------------------------

std::vector<double> regularizedBeats(const std::vector<double> &beats) {
    if (beats.size() < 3) return beats;
    std::vector<double> gaps;
    for (size_t i = 1; i < beats.size(); ++i) gaps.push_back(beats[i] - beats[i - 1]);
    const double period = median(gaps);
    std::vector<double> kept{beats[0]};
    for (size_t i = 1; i < beats.size(); ++i) {
        const double beat = beats[i];
        const double last = kept.back();
        const double apart = (beat - last) / period;
        if (apart < kExtraBeatSpacing) continue;   // an extra beat
        const int missing = std::max(1, int(pyRound(apart)));
        for (int k = 1; k < missing; ++k) kept.push_back(last + (beat - last) * double(k) / double(missing));
        kept.push_back(beat);
    }
    return kept;
}

void fitTempo(const std::vector<double> &beats, double *bpm, double *residual) {
    const size_t n = beats.size();
    *bpm = 120.0;
    *residual = 0.0;
    if (n < 2) return;
    double slope, intercept;
    lineThrough(beats, &slope, &intercept);
    double sum = 0.0, sumSq = 0.0;
    for (size_t i = 0; i < n; ++i) {
        const double r = beats[i] - (intercept + slope * double(i));
        sum += r;
        sumSq += r * r;
    }
    const double mean = sum / double(n);
    *bpm = 60.0 / slope;
    *residual = std::sqrt(std::max(0.0, sumSq / double(n) - mean * mean));
}

int inferBeatsPerBar(const std::vector<double> &beats, const std::vector<double> &downbeats) {
    const Meter meter = likelyMeter(beats, downbeats);
    return meter.agreement < kMinMeterAgreement ? 0 : meter.beatsPerBar;
}

Meter likelyMeter(const std::vector<double> &beats, const std::vector<double> &downbeats) {
    if (downbeats.size() < 3 || beats.size() < 2) return {};
    std::vector<int> counts;
    int previous = nearest(beats, downbeats[0]);
    for (size_t i = 1; i < downbeats.size(); ++i) {
        const int index = nearest(beats, downbeats[i]);
        if (index - previous >= 2) counts.push_back(index - previous);
        previous = index;
    }
    if (counts.empty()) return {};
    std::vector<int> values = counts;
    std::sort(values.begin(), values.end());
    values.erase(std::unique(values.begin(), values.end()), values.end());
    int best = values[0], bestTally = 0;
    for (int v : values) {   // the smallest of equals, as np.unique + argmax
        const int tally = int(std::count(counts.begin(), counts.end(), v));
        if (tally > bestTally) {
            bestTally = tally;
            best = v;
        }
    }
    return {best, double(bestTally) / double(counts.size())};
}

bool detect(const std::vector<double> &beatsIn, const std::vector<double> &downbeats, Grid *grid, UiText *error) {
    const std::vector<double> beats = regularizedBeats(beatsIn);
    if (int(beats.size()) < kMinBeats) {
        *error = UiText::translate("BeatGrid", "Only %n beat(s) were found - too few to tell a tempo.", nullptr,
                                   int(beats.size()));
        return false;
    }
    double bpm, residual;
    fitTempo(beats, &bpm, &residual);
    Grid g;
    g.bpm = bpm;
    g.steady = residual <= kMaxTempoResidual * 60.0 / bpm;
    g.beatsPerBar = inferBeatsPerBar(beats, downbeats);
    g.firstDownbeat = downbeats.empty() ? beats[0] : downbeats[0];
    g.beats = beats;
    g.downbeats = downbeats;
    *grid = g;
    return true;
}

OnsetDelay estimateOnsetDelay(const std::vector<double> &onsets, const Grid &grid) {
    OnsetDelay none;
    const std::vector<double> &beats = grid.beats;
    if (beats.size() < 2) return none;
    const double period = 60.0 / grid.bpm;

    // one entry per distinct onset time (to the millisecond), inside the tracked span,
    // as a position in continuous beats
    std::vector<double> times;
    times.reserve(onsets.size());
    for (double t : onsets) times.push_back(std::nearbyint(t * 1000.0) / 1000.0);
    std::sort(times.begin(), times.end());
    times.erase(std::unique(times.begin(), times.end()), times.end());
    std::vector<double> index(beats.size());
    for (size_t i = 0; i < index.size(); ++i) index[i] = double(i);
    std::vector<double> phase;
    for (double t : times)
        if (t >= beats.front() && t <= beats.back()) phase.push_back(interp(t, beats.data(), index.data(), beats.size()));
    if (int(phase.size()) < kMinOnsets) return none;

    OnsetDelay best;
    double bestDelayBeats = 0.0;
    bool any = false;
    for (int s : kOnsetSubdivisions) {
        if (period / (2.0 * s) < kMaxOnsetDelay) continue;   // too fine a grid to tell late from early
        double re = 0.0, im = 0.0;
        for (double p : phase) {
            const double angle = 2.0 * kPi * pyMod(p * s, 1.0);
            re += std::cos(angle);
            im += std::sin(angle);
        }
        re /= double(phase.size());
        im /= double(phase.size());
        const double concentration = std::hypot(re, im);
        if (!any || concentration > best.concentration) {
            any = true;
            best.concentration = concentration;
            best.subdivision = s;
            bestDelayBeats = std::atan2(im, re) / (2.0 * kPi * s);
        }
    }
    if (!any || best.concentration < kMinOnsetConcentration) return none;
    const double delay = bestDelayBeats * period;
    if (std::fabs(delay) > kMaxOnsetDelay) return none;
    best.found = true;
    best.seconds = delay;
    best.onsets = int(phase.size());
    return best;
}

Grid withOnsetDelay(const Grid &grid, const std::vector<double> &onsets) {
    Grid g = grid;
    const OnsetDelay measured = grid.beats.empty() ? OnsetDelay() : estimateOnsetDelay(onsets, grid);
    g.hasOnsetDelay = true;
    g.onsetDelay = measured.found ? measured.seconds : 0.0;
    g.subdivision = measured.found ? measured.subdivision : 0;
    return g;
}

Grid resolve(const Grid *detected, const Options &options, const std::vector<double> &onsets) {
    const bool tempoKnown = detected != nullptr || options.bpm > 0.0;
    Grid grid = detected ? *detected : Grid();   // the placeholder: 120 BPM, no meter
    if (!grid.hasOnsetDelay) grid = withOnsetDelay(grid, onsets);

    const bool follow = !(options.bpm > 0.0) && grid.beats.size() >= 2
                        && (options.tempoMap >= 0 ? options.tempoMap != 0 : !grid.steady);
    const double scale = options.beatScale;
    const int beatsPerBar = options.beatsPerBar > 0 ? options.beatsPerBar : scaledMeter(grid.beatsPerBar, scale);
    const double firstDownbeat = options.hasFirstDownbeat ? options.firstDownbeat : grid.firstDownbeat;
    // without a meter there are no bars to move
    const int shift = beatsPerBar > 0 ? options.barShift : 0;
    // the bar lines follow the tracked downbeats - unless a bar line or a tempo was given
    // by hand: the downbeats were tracked for neither
    const bool followDownbeats = beatsPerBar > 0 && !options.hasFirstDownbeat && !(options.bpm > 0.0);

    if (follow) {
        const std::vector<double> beats = rescaledBeats(smoothedBeats(grid.beats), scale, firstDownbeat);
        double bpm, residual;
        fitTempo(beats, &bpm, &residual);
        grid.bpm = bpm;
        grid.beatsPerBar = beatsPerBar;
        // bar lines go on beats: on the tracked beat nearest the one asked for
        const int count = int(beats.size());
        int first = nearest(beats, firstDownbeat) + shift;
        if (shift != 0) {
            // moved out of the tracked beats: the same beat of a bar inside them
            while (first < 0) first += beatsPerBar;
            while (first >= count) first -= beatsPerBar;
            first = std::max(0, first);
        }
        grid.firstDownbeat = beats[size_t(first)];
        grid.downbeats = followDownbeats ? downbeatsOnBeats(beats, grid.downbeats, shift) : std::vector<double>();
        grid.beats = beats;
        if (scale != 1.0) grid.subdivision = 0;
        grid.steady = false;
    } else {
        const double bpm = options.bpm > 0.0 ? options.bpm : grid.bpm * scale;
        const bool retimed = std::fabs(bpm - grid.bpm) > 1e-9 * std::max(std::fabs(bpm), std::fabs(grid.bpm));
        double first = firstDownbeat;
        if (!options.hasFirstDownbeat && grid.steady && grid.beats.size() >= 2) {
            // One tempo is the line through all the beats (that it fits them is what
            // "steady" says), so the grid takes its place from that line too: a single
            // tracked beat - a pickup taken for the first beat - would put every beat
            // line of the piece off by as much as that one beat is.
            double slope, intercept;
            lineThrough(grid.beats, &slope, &intercept);
            const double fitted = intercept + slope * double(nearest(grid.beats, firstDownbeat));
            // Beats that sit on the line exactly: the tracked time stays. The line's
            // rounding noise would only be able to put the downbeat a hair behind a bar
            // line - and the music a whole bar later for it.
            if (std::fabs(fitted - firstDownbeat) > 1e-9) first = fitted;
        }
        const double moved = double(shift) * 60.0 / bpm;
        grid.bpm = bpm;
        grid.beatsPerBar = beatsPerBar;
        grid.firstDownbeat = first + moved;
        if (!followDownbeats) grid.downbeats.clear();
        for (double &d : grid.downbeats) d += moved;
        if (retimed) {   // both belong to the detected tempo and say nothing about another
            grid.beats.clear();
            grid.subdivision = 0;
        }
        grid.steady = true;
    }

    if (!tempoKnown) {
        grid.subdivision = 0;
        return grid;
    }
    if (options.subdivision > 0) {
        grid.subdivision = options.subdivision;
        return grid;
    }
    if (options.quantize && grid.subdivision == 0) {
        std::vector<double> moved = onsets;
        for (double &t : moved) t -= grid.onsetDelay;
        grid.subdivision = measureSubdivision(moved, grid);
    }
    return grid;
}

// ---- the timeline ---------------------------------------------------------------

double Timeline::beatsAt(double seconds) const {
    return extrapolated(seconds, times, positions);
}

double Timeline::secondsAt(double beats) const {
    return extrapolated(beats, positions, times);
}

Timeline Timeline::shifted(double beats) const {
    Timeline t;
    t.times = times;
    t.positions = positions;
    for (double &p : t.positions) p += beats;
    return t;
}

std::vector<std::pair<int, int>> Timeline::tempoChanges(int ticksPerBeat) const {
    std::vector<std::pair<int, int>> changes;
    if (times.size() < 2) return {{0, 500000}};
    std::vector<int> tempi;
    for (size_t i = 0; i + 1 < times.size(); ++i)
        tempi.push_back(int(pyRound((times[i + 1] - times[i]) / (positions[i + 1] - positions[i]) * 1e6)));
    changes.push_back({0, tempi[0]});   // the first interval's tempo also holds before it
    for (size_t i = 0; i < tempi.size(); ++i) {
        const int tick = std::max(0, int(pyRound(positions[i] * ticksPerBeat)));
        if (tempi[i] == changes.back().second) continue;
        if (tick == changes.back().first) changes.back() = {tick, tempi[i]};
        else changes.push_back({tick, tempi[i]});
    }
    return changes;
}

Timeline Timeline::simplified(double tolerance, int bar) const {
    return simplified(tolerance, [bar](double position) { return pyMod(position, double(bar)) == 0.0; });
}

Timeline Timeline::simplified(double tolerance, const std::function<bool(double)> &barLine) const {
    const int last = int(times.size()) - 1;
    Timeline t;
    if (last < 1) {
        t.times = times;
        t.positions = positions;
        return t;
    }
    std::vector<int> candidates;   // tempo changes go on bar lines, or at the end
    for (int i = 1; i < last; ++i)
        if (barLine(positions[size_t(i)])) candidates.push_back(i);
    candidates.push_back(last);

    const auto fits = [&](int a, int b) {
        const double xp[2] = {positions[size_t(a)], positions[size_t(b)]};
        const double fp[2] = {times[size_t(a)], times[size_t(b)]};
        double worst = 0.0;
        for (int i = a; i <= b; ++i)
            worst = std::max(worst, std::fabs(times[size_t(i)] - interp(positions[size_t(i)], xp, fp, 2)));
        return worst <= tolerance;
    };

    std::vector<int> kept{0};
    for (size_t i = 0; i < candidates.size(); ++i) {
        const int b = candidates[i];
        // extend the stretch until the next bar line would bend it too far
        if (b == last || !fits(kept.back(), candidates[i + 1])) kept.push_back(b);
    }
    for (int i : kept) {
        t.times.push_back(times[size_t(i)]);
        t.positions.push_back(positions[size_t(i)]);
    }
    return t;
}

Timeline timelineFor(const Grid &grid, double earliest) {
    Timeline t;
    if (grid.steady || grid.beats.size() < 2) {
        const double period = 60.0 / grid.bpm;
        const double start = -grid.barOffset(-earliest);
        t.times = {start, start + period};
        t.positions = {0.0, 1.0};
        if (grid.beatsPerBar > 0) {
            // the downbeats in whole beats after the bar line on the first one
            std::vector<int> after;
            for (double d : grid.downbeats) {
                const double beat = (d - grid.firstDownbeat) / period;
                const double whole = pyRound(beat);
                if (std::fabs(beat - whole) > kDownbeatOnBeat) continue;   // between two beats
                if (whole > 0.0 && (after.empty() || int(whole) > after.back())) after.push_back(int(whole));
            }
            setBars(&t, oddBars(after, grid.beatsPerBar), int(pyRound((grid.firstDownbeat - start) / period)),
                    grid.beatsPerBar);
        }
        return t;
    }
    // positions with the downbeat at 0, then whole bars added to fit `earliest`
    const int downbeat = nearest(grid.beats, grid.firstDownbeat);
    t.times = grid.beats;
    for (size_t i = 0; i < grid.beats.size(); ++i) t.positions.push_back(double(int(i) - downbeat));
    const int bar = grid.beatsPerBar > 0 ? grid.beatsPerBar : 1;
    std::vector<OddBar> odd;
    if (grid.beatsPerBar > 0) {
        std::vector<int> after;
        for (double d : grid.downbeats) {
            const int beat = nearest(grid.beats, d) - downbeat;
            if (beat > 0 && (after.empty() || beat > after.back())) after.push_back(beat);
        }
        odd = oddBars(after, bar);
    }
    // tempo changes go on the bar lines as they are written
    t = odd.empty() ? t.simplified(kTempoMapTolerance, bar)
                    : t.simplified(kTempoMapTolerance,
                                   [&odd, bar](double position) { return isBarLine(position, odd, bar); });
    const double shift = double(bar) * std::ceil(-t.beatsAt(earliest) / double(bar));
    t = t.shifted(shift);
    if (grid.beatsPerBar > 0) setBars(&t, odd, int(shift), bar);
    return t;
}

} // namespace BeatGrid
