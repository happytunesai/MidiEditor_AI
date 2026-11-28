#ifndef TRANSCRIBEMIDI_H
#define TRANSCRIBEMIDI_H

/*
 * Audio transcription: the transcribed notes as a
 * Standard MIDI File - one named track per instrument in the order they first
 * play, each on a channel of its own (drums on 10; past fifteen instruments the
 * ones with the fewest notes share one track - layout()).
 *
 * Two timings:
 *   write()      - the recording's own time at one fixed tempo: a note at second
 *                  s sits at s * bpm / 60 quarters. Nothing is moved.
 *   layoutTimed() + writeTimed() - tempo and bars from a beat grid (BeatGrid), as
 *                  the original's notes_to_midi() writes them: the notes moved
 *                  onto the tracked beats by their measured lag, a constant
 *                  tempo or a tempo map that follows the beats, a time
 *                  signature, the music delayed by a part of a bar so that bar
 *                  lines fall on downbeats, optionally snapped to the grid.
 *                  The editor's own: where the downbeats move to another beat
 *                  of the bar, one bar of another length (a time signature
 *                  change there and back) keeps the bar lines on them.
 *
 * The model hears no dynamics: every note gets the same velocity - unless the
 * notes come from several readings of the recording (Options::readings): then
 * a note that not every reading had is written quieter, so that the unsure
 * ones show in the velocity lane and can be picked out (velocityFor()).
 *
 * Pure (QtCore only).
 */

#include "BeatGrid.h"
#include "MuScriptorTokens.h"

#include <QByteArray>
#include <QList>
#include <QString>

#include <utility>
#include <vector>

namespace TranscribeMidi {

struct Options {
    double bpm = 120.0;           ///< write() only
    int beatsPerBar = 4;          ///< write() only: the time signature (quarters in a bar)
    int ticksPerQuarter = 480;
    int velocity = 100;
    QString title;  ///< the first track's name (e.g. the recording's file name)
    /** > 1: the notes were merged from this many readings and Note::votes says
     *  how many had each - fewer than all is written quieter. 0: one velocity. */
    int readings = 0;
};

/** The velocity of a note \a votes readings had: Options::velocity when all of
 *  them did (or nothing was merged), down to 40 % of it for a single reading. */
int velocityFor(int votes, const Options &options);

struct Track {
    QString name;
    int program = 0;     ///< General MIDI program (0 for drums)
    int channel = 0;     ///< 0-based; 9 = drums
    bool drums = false;
    int notes = 0;
    /** The shared track of the instruments beyond the channels (kSharedTrackName):
     *  every program whose notes it holds, most notes first - it plays them all
     *  with the first one. Empty for a track of one instrument. */
    QList<int> programs;
};

/** General MIDI has fifteen channels for pitched instruments. */
constexpr int kPitchedChannels = 15;
/** The name of the track the instruments beyond kPitchedChannels share. */
inline QString sharedTrackName() { return QStringLiteral("Other instruments"); }

/** The tracks the writers make, in file order. With more than fifteen pitched
 *  instruments the fourteen with the most notes keep a track and a channel of
 *  their own, and the others share one track (Track::programs): one channel
 *  sounds one program at a time, so tracks of their own on a shared channel
 *  would play each other's program. */
QList<Track> layout(const QList<MuScriptorTokens::Note> &notes);

/** A type-1 file: a conductor track (name, tempo, Options::beatsPerBar), then
 *  layout()'s. */
QByteArray write(const QList<MuScriptorTokens::Note> &notes, const Options &options);

/** The tick of \a seconds at \a options' tempo. */
int tickOf(double seconds, const Options &options);

// ---- with a beat grid -------------------------------------------------------------

struct TimedNote {
    bool drum = false;
    int program = 0;   ///< 128 for drums
    int pitch = 0;
    int on = 0;        ///< ticks
    int off = 0;       ///< as the original writes it (a drum hit: a 32nd of a beat)
    int votes = 0;     ///< Note::votes
};

struct Timed {
    BeatGrid::Grid grid;                              ///< the grid that was written
    std::vector<std::pair<int, int>> tempoChanges;    ///< (tick, microseconds per quarter)
    int beatsPerBar = 0;                              ///< 0 = no time signature
    /** (tick, beats in a bar) from where on the bars have another length than
     *  before; empty = beatsPerBar throughout. An entry at tick 0 stands for
     *  beatsPerBar there. */
    std::vector<std::pair<int, int>> meterChanges;
    /** The bars of another length that keep the bar lines on the downbeats. */
    std::vector<BeatGrid::BarShift> barShifts;
    double barOffset = 0.0;   ///< seconds the music starts later in the file than in the recording
    /** The notes were snapped onto this many steps per beat (0 = not snapped),
     *  \a snapStrength of the way. */
    int snapSubdivision = 0;
    double snapStrength = 0.0;
    QList<TimedNote> notes;
};

/** notes_to_midi() up to the file: \a detected (nullptr = no grid: a
 *  placeholder 120 BPM, nothing moved) with \a gridOptions' corrections. */
Timed layoutTimed(const QList<MuScriptorTokens::Note> &notes, const BeatGrid::Grid *detected,
                  const BeatGrid::Options &gridOptions, int ticksPerQuarter = 480);

/** The tracks of \a timed - the notes as writeTimed() writes them: snapping can
 *  merge notes and change the order in which the instruments first play. */
QList<Track> layout(const Timed &timed);

/** The file of \a timed: the conductor track carries the tempo changes, the
 *  time signature (and its changes) and - when the music was delayed - a marker
 *  "muscriptor:bar_offset=<seconds>" as the original writes it; and, the
 *  editor's own, "muscriptor:onset_delay=<seconds>" when the notes were moved
 *  back onto the beats and snapMarker() when they were snapped. A note of the
 *  recording's second s sits at s - onset_delay + bar_offset of the file
 *  (before any snapping). */
QByteArray writeTimed(const Timed &timed, const Options &options);

/** The marker of a snapped file, "muscriptor:snap=1/<subdivision>,<strength>":
 *  a check against the recording reads from it how far a note may have been
 *  moved off the time it was heard at (half a step times the strength). */
QString snapMarker(int subdivision, double strength);
/** snapMarker()'s values from a marker's \a text; false for any other text. */
bool parseSnapMarker(const QString &text, int *subdivision, double *strength);

} // namespace TranscribeMidi

#endif // TRANSCRIBEMIDI_H
