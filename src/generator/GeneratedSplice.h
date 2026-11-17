#ifndef GENERATEDSPLICE_H
#define GENERATEDSPLICE_H

/*
 * MidiCreator (issue #16): turns one generated
 * "continue" variant into an import plan for the source document.
 *
 * midi-composer returns prompt + continuation in one file (480 tpq, the
 * prompt's timing preserved from tick 0). The plan
 * - finds the prompt notes in it (same pitch, start within 1/16 beat - the
 *   model's grid) and leaves them out,
 * - maps the remapped channels back to the document's channels: by the prompt
 *   notes each output channel carries (majority vote), else by track order
 *   (snippet track k = output track k),
 * - keeps NOTES only: the channel's instrument is already set in the document,
 *   and a generated program change or controller would change it for the
 *   existing material too (the MOVE-PC-001 rule: a program change belongs to
 *   its channel),
 * - groups the new notes per target channel into one new track each.
 * TrackImport::apply() then inserts them as ONE undo step.
 */

#include "MidiSnippet.h"

#include "../midi/TrackImport.h"

#include <QByteArray>
#include <QHash>
#include <QString>
#include <QVector>

class MidiEvent;
class MidiFile;

namespace GeneratedSplice {

struct Plan {
    bool ok = false;
    QString error;
    QVector<TrackImport::Track> tracks;  ///< one per target channel with new notes
    QHash<MidiEvent *, int> channelOf;   ///< generated note-on -> target channel
    int generatedTpq = 480;
    int newNotes = 0;
    int promptNotesFound = 0;
    int promptNotesMissing = 0;  ///< prompt notes the output did not contain
    int droppedNotes = 0;        ///< new notes on channels that could not be mapped back
    int firstNewTick = -1;       ///< generated ticks of the first / last new note
    int lastNewTick = -1;
};

/** Plans the import of \a generated (one variant) continuing \a prompt.
 *  \a variantLabel goes into the new tracks' names ("Piano - gen v3"). */
Plan plan(MidiFile *generated, const MidiSnippet::Result &prompt, const QString &variantLabel);

/** Target tick of generated tick \a tick: the snippet's tick 0 is the
 *  document's \a windowStart; ticks rescaled between the resolutions. */
int targetTick(int tick, int generatedTpq, int targetTpq, int windowStart);

struct Summary {
    bool ok = false;
    int ticksPerQuarter = 0;
    int notes = 0;
    int lastNoteTick = 0;
};
/** Note count and length of an SMF without building a MidiFile (no global
 *  state touched - safe to call at any time). Pure. */
Summary summarize(const QByteArray &smf);

struct NoteInfo {
    int tick = 0;      ///< generated tick
    int channel = 0;   ///< continue: the DOCUMENT channel it maps to; compose: its own
    int pitch = 0;
    int velocity = 0;
    int duration = 0;  ///< generated ticks
};

struct Analysis {
    bool ok = false;
    int ticksPerQuarter = 0;
    int meterNumerator = 4;     ///< first time signature of the file (4/4 without one)
    int meterDenominator = 4;
    /** With a prompt: the NEW notes only, channels mapped back exactly as
     *  plan() maps them. Without one (compose): every note. Sorted by tick. */
    QList<NoteInfo> notes;
    QHash<int, int> programs;   ///< channel -> first program change in the file
    int promptNotesFound = 0;
    int promptNotesMissing = 0;
    int droppedNotes = 0;       ///< new notes on channels that cannot be mapped back
};

/** The same splice decision as plan(), but on the raw SMF: no MidiFile is
 *  built, so no global state (OffEvent's pairing map) is touched - safe for
 *  summaries at any time. \a prompt null = a compose variant. Pure. */
Analysis analyze(const QByteArray &smf, const MidiSnippet::Result *prompt);

// ---- what a voice does (for the summaries and the score) - pure ----------------

/** The voice's pitches in time order, one per onset (the highest of a chord). */
QList<int> melodyLine(const QList<NoteInfo> &notes);
/** The shortest figure the line keeps repeating: \a period p (1..\a maxPeriod)
 *  when at least \a share of the notes equal the note p before and the line is
 *  at least two figures long; 0 = no short loop. 1 = one repeated note. */
int loopPeriod(const QList<int> &line, int maxPeriod = 8, double share = 0.9);

struct DrumParts {
    int kick = 0;
    int snare = 0;     ///< snare, side stick, clap
    int hats = 0;      ///< closed, pedal, open hi-hat
    int cymbals = 0;   ///< crash, ride, splash, china, ride bell
    int toms = 0;
    int other = 0;
};
/** The General MIDI drum notes of channel 10 by part. */
DrumParts drumParts(const QList<NoteInfo> &drums);

/** Share (0-1) of \a a's onsets that \a b doubles: a note of \a b starting
 *  within \a tolerance ticks at the same pitch class (unison or octaves). */
double doubling(const QList<NoteInfo> &a, const QList<NoteInfo> &b, int tolerance);
/** Share (0-1) of \a a's onsets that \a b also has (within \a tolerance). */
double sameRhythm(const QList<NoteInfo> &a, const QList<NoteInfo> &b, int tolerance);

} // namespace GeneratedSplice

#endif // GENERATEDSPLICE_H
