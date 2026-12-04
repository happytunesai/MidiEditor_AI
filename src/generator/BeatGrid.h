#ifndef BEATGRID_H
#define BEATGRID_H

/*
 * Audio transcription: tempo and bars for a
 * transcription - the arithmetic of MuScriptor's utils/beats.py and
 * utils/midi.py (MIT) and of beat-this' chunking and peak picking (MIT) in
 * C++. The beat tracker (BeatTracker) gives beat and downbeat times; from them:
 *
 *   detect()   - the grid: missed beats put back and extra ones dropped, the
 *                tempo of a straight line through the beats and whether that
 *                line is a fair summary ("steady"), the beats per bar when the
 *                bars agree, the first bar line;
 *   resolve()  - the grid to write: the transcription's lag against the beats
 *                measured (the notes are moved onto them), a tempo map that
 *                follows the beats when they do not fit one tempo, or one
 *                tempo; the user's corrections;
 *   timelineFor() - where seconds of the recording fall in the score. A MIDI
 *                file has no pickup bar, so the music is delayed by a part of a
 *                bar until a bar line sits on the first downbeat.
 *
 * Checked against golden files made with the Python originals
 * (tests/golden/muscriptor/beats.json). Pure (QtCore only).
 *
 * The editor's own, on purpose unlike the originals (the expectations of the
 * golden cases this changes are in tests/golden/muscriptor/beats_editor.json):
 *
 *   - the bar lines follow the tracked downbeats through the whole piece, not
 *     only the first one: where several downbeats in a row settle on another
 *     beat of the bar, one bar of another length brings the bar lines back
 *     onto them (Timeline::meters, Timeline::barShifts);
 *   - without a meter the beat lines of one tempo still sit on the tracked
 *     beats (bars of one beat);
 *   - one tempo for a steady piece takes its place from the line through all
 *     the beats, not from the one tracked beat the first downbeat sits on;
 *   - Options::barShift moves every bar line by whole beats;
 *   - a meter is also named when six in ten bars agree (kLikelyMeterAgreement).
 */

#include "../UiText.h"

#include <QString>

#include <functional>
#include <utility>
#include <vector>

namespace BeatGrid {

struct Grid {
    double bpm = 120.0;
    int beatsPerBar = 0;          ///< 0 = the meter is not known: no time signature
    double firstDownbeat = 0.0;   ///< a bar line, in seconds of the recording
    std::vector<double> beats;    ///< the tracked beats; empty for a grid given by hand
    /** The tracked downbeats, in seconds of the recording; of a resolved grid
     *  the bar lines to follow. Empty: every bar is counted from firstDownbeat. */
    std::vector<double> downbeats;
    bool hasOnsetDelay = false;   ///< onsetDelay has been measured (or set to 0)
    double onsetDelay = 0.0;      ///< seconds the transcribed onsets are late against the beats
    int subdivision = 0;          ///< steps per beat the onsets sit on; 0 = none found
    bool steady = true;           ///< the beats fit one tempo

    /** Seconds to delay every note so bar lines land on downbeats, at least
     *  \a minShift. Without a meter a bar is one beat: the beat lines land on
     *  the beats. */
    double barOffset(double minShift = 0.0) const;
};

// ---- beat-this ------------------------------------------------------------------

struct Chunk {
    int start = 0;    ///< first frame of the piece the chunk covers (may be negative: padded)
    int from = 0;     ///< frames [from, to) of the piece go in ...
    int to = 0;
    int left = 0;     ///< ... behind this many zero frames ...
    int right = 0;    ///< ... and before this many
};

/** The tracker reads a piece in chunks of \a chunk frames that overlap by a
 *  border on each side (the first and the last padded instead); the last
 *  chunk is moved back to end with the piece. */
std::vector<Chunk> splitPiece(int frames, int chunk = 1500, int border = 6);

/** Beat and downbeat times from the frame logits: local maxima within +-3
 *  frames above 0, neighbouring peaks merged, every downbeat moved onto the
 *  nearest beat. */
void pickPeaks(const std::vector<float> &beatLogits, const std::vector<float> &downbeatLogits, int fps,
               std::vector<double> *beats, std::vector<double> *downbeats);

// ---- the grid -------------------------------------------------------------------

std::vector<double> regularizedBeats(const std::vector<double> &beats);
/** Least-squares tempo over the beats and the residual (RMS, seconds). */
void fitTempo(const std::vector<double> &beats, double *bpm, double *residual);
/** The most common number of beats between two downbeats and the share of the
     bars that have it (0 and 0 when there are too few downbeats to say). */
struct Meter {
    int beatsPerBar = 0;
    double agreement = 0.0;
};
Meter likelyMeter(const std::vector<double> &beats, const std::vector<double> &downbeats);
/** Beats per bar from the downbeats' spacing, 0 when fewer than nine in ten
 *  bars agree - the original's rule: a wrong time signature is worse than none. */
int inferBeatsPerBar(const std::vector<double> &beats, const std::vector<double> &downbeats);

/** The editor's own, softer rule on top: below the original's nine in ten but
 *  with this share of the bars agreeing, the most common bar length is still
 *  used (bar lines on most downbeats beat bar lines on none) and reported as
 *  likely, not sure. On a set of 13 recordings the original's rule named a
 *  meter for 4; the bars of 6 more agreed to 67-88 %. */
constexpr double kLikelyMeterAgreement = 0.6;

/** The grid of tracked \a beats and \a downbeats; false with \a error when
 *  there are too few beats to speak of a tempo. */
bool detect(const std::vector<double> &beats, const std::vector<double> &downbeats, Grid *grid, UiText *error);

struct OnsetDelay {
    bool found = false;
    double seconds = 0.0;        ///< positive: the onsets are late
    double concentration = 0.0;  ///< 0..1: how tightly they sit on the subdivision
    int subdivision = 0;
    int onsets = 0;
};
OnsetDelay estimateOnsetDelay(const std::vector<double> &onsets, const Grid &grid);
/** \a grid with the onsets' lag measured and filled in (0 when it cannot be). */
Grid withOnsetDelay(const Grid &grid, const std::vector<double> &onsets);

struct Options {
    double bpm = 0.0;             ///< > 0: this constant tempo instead of the detected one
    int beatsPerBar = 0;          ///< > 0: this meter
    bool hasFirstDownbeat = false;
    double firstDownbeat = 0.0;   ///< a bar line in seconds, when hasFirstDownbeat
    int tempoMap = -1;            ///< 1 follow the beats, 0 one tempo, -1 follow them when they are not steady
    double beatScale = 1.0;       ///< 2: the tracker counted half notes; 0.5: eighths (a power of two)
    /** Every bar line this many beats later (negative: earlier) than the
     *  tracked downbeats - for bars that start on the wrong beat. Nothing
     *  without a meter. */
    int barShift = 0;
    bool quantize = false;        ///< snap note starts and ends onto the subdivision
    int subdivision = 0;          ///< > 0: steps per beat to snap to instead of the measured one
    double strength = 1.0;        ///< how far towards the grid (1 = all the way)
};

/** The grid to write: \a detected (nullptr = none: a placeholder 120 BPM)
 *  with the corrections of \a options. Not idempotent. */
Grid resolve(const Grid *detected, const Options &options, const std::vector<double> &onsets);

/** One bar of another length, written where the downbeats moved to another
 *  beat of the bar: it brings the bar lines back onto them. (Not
 *  Options::barShift, which moves every bar line of the piece.) */
struct BarShift {
    int bar = 0;           ///< the bar's number in the file, from 1
    int beats = 0;         ///< its length
    double seconds = 0.0;  ///< where it starts, in seconds from the start of the file
};

struct Timeline {
    std::vector<double> times;      ///< seconds of the recording, increasing
    std::vector<double> positions;  ///< beats from the start of the file at those times
    /** (beat from the start of the file, beats in a bar) from where on the bars
     *  have that length, the first at beat 0. Filled by timelineFor() for a
     *  grid with a meter; shifted() and simplified() do not carry them. */
    std::vector<std::pair<int, int>> meters;
    std::vector<BarShift> barShifts;   ///< the bars of another length among them, in order

    double beatsAt(double seconds) const;
    double secondsAt(double beats) const;
    Timeline shifted(double beats) const;
    /** (tick, microseconds per beat) wherever the tempo changes, from tick 0. */
    std::vector<std::pair<int, int>> tempoChanges(int ticksPerBeat) const;
    /** With as few tempo changes (on bar lines) as keep every beat within \a tolerance seconds. */
    Timeline simplified(double tolerance, int bar) const;
    /** The same with the bar lines wherever \a barLine says a position is one. */
    Timeline simplified(double tolerance, const std::function<bool(double)> &barLine) const;
};

/** The timeline \a grid is written with: bar 1 at tick 0, the music delayed by
 *  whole bars until \a earliest (seconds) is not before it. With a meter and
 *  Grid::downbeats the bar lines follow the downbeats (Timeline::barShifts). */
Timeline timelineFor(const Grid &grid, double earliest);

constexpr int kMinBeats = 8;
constexpr double kTempoMapTolerance = 0.025;
/** The furthest Options::barShift is worth: every beat of a bar of up to seven
 *  beats is at most this many beats before or after a bar line. */
constexpr int kMaxBarShift = 3;

} // namespace BeatGrid

#endif // BEATGRID_H
