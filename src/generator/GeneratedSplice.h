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
 *   notes each output channel carries (majority vote; drums with drums), else
 *   by program, else by track order (midi-composer's: MidiSnippet::
 *   modelTrackOrder) - never across the drum channel,
 * - keeps NOTES only: the channel's instrument is already set in the document,
 *   and a generated program change or controller would change it for the
 *   existing material too (the MOVE-PC-001 rule: a program change belongs to
 *   its channel),
 * - groups the new notes per target channel into one track each: a new one
 *   named after the channel's track, or - set by the caller - that track
 *   itself (Track::existing).
 * TrackImport::apply() then inserts them as ONE undo step.
 */

#include "MidiSnippet.h"

#include "../midi/TrackImport.h"

#include <QByteArray>
#include <QHash>
#include <QList>
#include <QMap>
#include <QSet>
#include <QString>
#include <QVector>

#include "../UiText.h"

class MidiEvent;
class MidiFile;

namespace GeneratedSplice {

struct Plan {
    bool ok = false;
    UiText error;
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
 *  \a variantLabel goes into the new tracks' names ("Piano - gen v3"; an
 *  earlier " - gen vN" of the channel's track is dropped first). */
Plan plan(MidiFile *generated, const MidiSnippet::Result &prompt, const QString &variantLabel);

/** \a name without the " - gen vN" marks continuations gave it ("Flute - gen
 *  v3 - gen v5" -> "Flute"). Pure. */
QString baseTrackName(const QString &name);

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
    /** The instrument of each channel, keyed like NoteInfo::channel. With a
     *  prompt: the DOCUMENT channels with their programs in the prompt (the
     *  model's output numbers its channels anew - looked up by a document
     *  channel, its own numbers name another instrument). Without one: the
     *  first program change in the file. */
    QHash<int, int> programs;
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

/** Share (0-1) of \a a's onsets where \a b doubles its line: \a a plays one
 *  pitch class there and \a b, within \a tolerance ticks, plays that pitch
 *  class and no other (unison or octaves). A chord is no doubling, on either
 *  side: a piano chord over the bass's root, or two instruments sharing a
 *  chord, add harmony - only a line copied note for note adds nothing. */
double doubling(const QList<NoteInfo> &a, const QList<NoteInfo> &b, int tolerance);
/** Share (0-1) of \a a's onsets that \a b also has (within \a tolerance). */
double sameRhythm(const QList<NoteInfo> &a, const QList<NoteInfo> &b, int tolerance);

// ---- one variant, measured where it is placed - pure ---------------------------

/** The part of a variant that counts: the notes starting in the window on
 *  the channels that are placed. Whatever else the file holds - the bars
 *  before the section, a count-in, continued instruments that are not kept -
 *  never reaches the document and must not be judged or described. */
struct MetricsScope {
    int startTick = 0;        ///< the variant's ticks; notes before it are left out
    int endTick = 0;          ///< exclusive; <= startTick = to the end of the variant
    bool placedOnly = false;  ///< only \a channels are placed (false: every channel is)
    QSet<int> channels;       ///< numbered like NoteInfo::channel
};

struct VoicePair {
    int upper = -1;      ///< the higher voice (mean pitch): "upper doubles lower"
    int lower = -1;
    double share = 0.0;  ///< 0-1
};

/** What a variant does inside a MetricsScope - computed once, and the one
 *  source of both the variant score and the summaries a language model (or
 *  an MCP client) reads, so the two never describe different notes. */
struct Metrics {
    int ticksPerQuarter = 0;
    int meterNumerator = 4;
    int meterDenominator = 4;
    QMap<int, QList<NoteInfo>> voices;  ///< channel -> its notes in the scope, in the analysis' order
    QHash<int, int> programs;           ///< Analysis::programs
    int notes = 0;                      ///< all of them
    int firstTick = -1;                 ///< first / last onset, -1 without notes
    int lastTick = -1;
    DrumParts drums;                    ///< channel 9
    /** Among the pitched voices with 8 notes or more: pairs where one doubles
     *  the other's line at half of its onsets or more; of the others, pairs
     *  that move in the same rhythm (80 %). */
    QList<VoicePair> doublings;
    QList<VoicePair> lockstep;
    VoicePair strongestDoubling;        ///< share 0 = no pair doubles anywhere
    int promptNotesMissing = 0;         ///< of the whole variant (Analysis)
    int droppedNotes = 0;
};

Metrics metrics(const Analysis &analysis, const MetricsScope &scope = MetricsScope());

} // namespace GeneratedSplice

#endif // GENERATEDSPLICE_H
