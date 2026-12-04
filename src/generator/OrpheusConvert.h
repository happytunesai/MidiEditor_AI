#ifndef ORPHEUSCONVERT_H
#define ORPHEUSCONVERT_H

/*
 * MidiCreator (issue #16): the pure half of the
 * Orpheus Music Transformer backend (asigalov61/Orpheus-Music-Transformer).
 *
 * Orpheus thinks in milliseconds, not beats: it reads a MIDI prompt with its
 * tempo, encodes every note with its instrument (GM program, 128 = drums) in
 * 16 ms steps, and returns 10 continuations as MIDI files at 1000 tpq and 60
 * BPM (one tick = one millisecond). Each file starts with a PREVIEW - the
 * prompt's last ~120 tokens (about 40 notes), possibly led by a stray note
 * (the cut can fall inside a note) - followed by the new notes.
 *
 * To fit the rest of the generator (GeneratedSplice, the Song Builder, the
 * tools), every variant is rewritten in midi-composer's form: the prompt's
 * notes plus the continuation, beat-based at 480 tpq on the prompt's own grid
 * (its tempo, meter and key), one track per prompt channel in the prompt's
 * order. The preview is found by matching (same instrument and pitch, start
 * within a tolerance), which gives the offset; notes before the end of the
 * preview that match nothing are the stray lead-in and are dropped.
 *
 * Instruments a section brings in ("announced" - a prompt track with a
 * program change but no notes) cannot be announced to Orpheus that way: it
 * only reads notes. They join with one short note each at the prompt's end -
 * a note of the last bar's harmony in the instrument's register, a kick for
 * the drums. Like the compose seed (a count-in bar and a chord in the key),
 * these notes are ours, so they are matched as prompt notes and never reach
 * the result: every note of a variant is the model's.
 */

#include "MidiSnippet.h"
#include "../UiText.h"

#include <QByteArray>
#include <QHash>
#include <QList>
#include <QPair>
#include <QString>

namespace OrpheusConvert {

constexpr int kDrums = 128;  ///< Orpheus' instrument number for the drum channel

struct Note {
    double ms = 0.0;
    double durMs = 0.0;
    qint64 tick = 0;      ///< in the file's own ticks
    qint64 endTick = 0;
    int channel = 0;
    int program = 0;      ///< 0-127; kDrums on channel 9
    int pitch = 60;
    int velocity = 90;
};

struct Song {
    bool ok = false;
    UiText error;
    int tpq = 480;
    QList<QPair<qint64, int>> tempos;        ///< (tick, microseconds per quarter), first at tick 0
    QList<MidiSnippet::RawEvent> conductor;  ///< tempo, meter and key events at their ticks
    int numerator = 4;                       ///< the first time signature
    int denominator = 4;
    QHash<int, int> programs;                ///< channel -> its first program change
    QList<int> channels;                     ///< channels in the order of their tracks
    QList<int> silentChannels;               ///< a program change but no note (announced)
    QList<Note> notes;                       ///< sorted by start
    qint64 endTick = 0;                      ///< the last note-off
};

/** Reads a Standard MIDI File; note times also in milliseconds (tempo map
 *  applied). Channel 9 counts as the drums. */
Song read(const QByteArray &smf);
/** Milliseconds at \a tick / ticks at \a ms on \a song's tempo map (the last
 *  tempo continues behind the last change). */
double msAt(const Song &song, double tick);
double tickAt(const Song &song, double ms);

struct Alignment {
    bool ok = false;
    double offsetMs = 0.0;     ///< output time + offset = prompt time
    int matched = 0;           ///< output notes that repeat a prompt note
    int considered = 0;        ///< output notes the offset was judged on
    double previewEndMs = -1;  ///< output time of the last repeated note
    QList<bool> isPrompt;      ///< per output note
};
/** Finds where the output's leading notes repeat the prompt: same
 *  instrument and pitch, start within \a toleranceMs. Ties go to the later
 *  offset (the preview is the prompt's END). */
Alignment align(const QList<Note> &prompt, const QList<Note> &output, double toleranceMs = 40.0);

struct Converted {
    bool ok = false;
    UiText error;
    QByteArray smf;        ///< 480 tpq on the prompt's grid, onsets on a musical grid
    int newNotes = 0;
    int matched = 0;
    int droppedLeadIn = 0; ///< stray notes before the end of the preview
};

/** A continuation in midi-composer's form: \a original's notes (the prompt
 *  the job keeps) plus the output's new notes, on \a original's grid. \a sent
 *  is what went to the Space (the prompt with join notes) - the output is
 *  aligned against it, so the join notes count as prompt and vanish. New
 *  notes go to the prompt channel with the same program (drums to 9; an
 *  instrument the prompt does not have gets a track of its own behind the
 *  prompt's). Onsets and ends snap to the prompt's grid when it keeps to
 *  sixteenths or thirty-seconds (MidiSnippet::gridOf), else to the nearest
 *  musical grid down to 1/\a gridPerQuarter of a quarter. */
Converted continuation(const Song &sent, const Song &original, const QByteArray &output,
                       int gridPerQuarter = 24);

struct Seed {
    QByteArray smf;
    int tpq = 480;
    qint64 downbeatTick = 0;  ///< where the chord sits (the start of bar 2)
    int bpm = 120;
    int numerator = 4;
    int denominator = 4;
    int notes = 0;
};
/** The compose seed (Orpheus' own way - a few drum hits and a chord of the
 *  instruments - but on OUR grid): a count-in bar in eighths at \a bpm in
 *  \a numerator / \a denominator (with \a drums hi-hats, a kick on the one and
 *  a snare in the middle; else the first instrument arpeggiates the tonic
 *  chord), then on the next downbeat a chord of the key's tonic triad, one
 *  note per instrument in its register (+ a kick). The model takes over
 *  tempo, meter, key and instruments from it.
 *  \a key in the usual spellings ("Dm", "F#", "Bb", "E♭m"); "auto" = C. */
Seed composeSeed(const QList<int> &programs, bool drums, int bpm, int numerator, int denominator,
                 const QString &key);

/** A compose result: the output's new notes from the seed's downbeat on
 *  (tick 0 = the downbeat; the seed itself is dropped), on the seed's grid,
 *  with the seed's tempo, meter and key. */
Converted composition(const Seed &seed, const QByteArray &output, int gridPerQuarter = 24);

/** \a prompt with its silent (announced) channels joining: at the bar line
 *  after the last note EVERY instrument plays one short note - the new ones
 *  and the ones already playing (with the new ones alone Orpheus dropped
 *  the others) - a pitch of the last bar's harmony in the instrument's
 *  register (the lowest instrument gets the root), a kick on the drums.
 *  Returns the prompt unchanged when nothing is announced; \a added = notes
 *  added. */
QByteArray withJoinNotes(const QByteArray &prompt, int *added = nullptr);

/** Lowest pitch of an instrument's typical register (a chord tone is placed
 *  at or above it). */
int registerBase(int program);
/** Tonic pitch class (0-11) of a key name and whether it is minor; -1 for
 *  "auto" and anything unreadable. */
int tonicOf(const QString &key, bool *minor);
/** The same, and the accidental the name was written with: -1 flat, +1
 *  sharp, 0 none (the compose seed spells its key signature that way). */
int tonicOf(const QString &key, bool *minor, int *accidental);

} // namespace OrpheusConvert

#endif // ORPHEUSCONVERT_H
