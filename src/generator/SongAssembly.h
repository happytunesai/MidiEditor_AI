#ifndef SONGASSEMBLY_H
#define SONGASSEMBLY_H

/*
 * MidiCreator (issue #16): the building blocks the
 * Song Builder assembles a song with - no network, no language model, no main
 * window, so they are unit-tested on real MidiFiles.
 *
 * The song has ONE track per band instrument on its own channel (drums on 9)
 * and every section goes INTO those tracks - a 10-section song keeps its band
 * of tracks instead of growing 50 "gen" tracks. Sections sit on a fixed bar
 * grid: notes past a section's end are dropped, durations cut there. Every
 * call is one undo step (TrackImport).
 */

#include "GeneratedSplice.h"
#include "MidiSnippet.h"
#include "SongPlan.h"

#include <QByteArray>
#include <QHash>
#include <QList>
#include <QPair>
#include <QSet>
#include <QString>

#include <functional>

class MidiEvent;
class MidiFile;
class MidiTrack;

namespace SongAssembly {

struct BandLayout {
    QList<int> programs;   ///< band instruments, in track order
    QList<int> channels;   ///< their channels (0-15 without 9)
    bool drums = false;    ///< a drum track on channel 9 after the band
    int drumProgram = 0;   ///< GM2 drum kit program for the editor's playback

    /** Band channel for a GM program: the same instrument, else one of the
     *  same family (program / 8), else -1. */
    int channelForProgram(int program) const;
};

BandLayout layoutFor(const SongPlan::Plan &plan);

/** The empty song: conductor track (title, tempo, meter, key) and one named
 *  track per band instrument with its program; 480 ticks per quarter. */
QByteArray emptySongSmf(const SongPlan::Plan &plan, const BandLayout &layout);

/** The band tracks of a song loaded from emptySongSmf(), by channel (also
 *  assigns each track its channel). */
QHash<int, MidiTrack *> bandTracks(MidiFile *song, const BandLayout &layout);

/** Ticks of one bar of the plan's meter in \a song. */
int ticksPerBar(MidiFile *song, const SongPlan::Plan &plan);

/** A COMPOSE variant at [start, end): its channels go to the band by GM
 *  program (drums to 9). \a entryTick (the variant's ticks, see
 *  SongPlan::entryTick) lands on \a start; notes before it are left out.
 *  Returns the notes placed. */
int placeComposed(MidiFile *song, MidiFile *variant, const BandLayout &layout,
                  const QHash<int, MidiTrack *> &tracks, int start, int end, const QString &label,
                  int entryTick = 0, const QSet<int> &onlyChannels = {});

/** The channels of a COMPOSE variant (its own numbers, as its analysis has
 *  them) that placeComposed() puts into the song with the same \a layout and
 *  \a onlyChannels: the ones whose instrument has a band channel - and 9 when
 *  the drums are placed, also for a variant without any. What is not in the
 *  set never reaches the song (the variant score leaves it out). */
QSet<int> composedChannels(const GeneratedSplice::Analysis &variant, const BandLayout &layout,
                           const QSet<int> &onlyChannels = {});

/** A CONTINUE variant's new notes (GeneratedSplice::plan, channels mapped
 *  back) whose start falls in [start, end), into the existing tracks.
 *  \a shift moves them in the song (a variation continues an EARLIER
 *  section's first bars and lands at its own position); \a onlyChannels,
 *  when not empty, keeps the section's own band (the others fall silent). */
int placeContinuation(MidiFile *song, const GeneratedSplice::Plan &plan,
                      const MidiSnippet::Result &prompt, const QHash<int, MidiTrack *> &tracks,
                      int start, int end, const QString &label, int shift = 0,
                      const QSet<int> &onlyChannels = {});

/** Pitch classes of the pitched notes (not channel 9, nor \a exceptChannels)
 *  sounding in [from, to), weighted by their duration inside the range: 12
 *  values, empty when nothing pitched sounds there. */
QVector<double> pitchClassProfile(MidiFile *song, int from, int to, const QSet<int> &exceptChannels = {});

/** Copies the notes starting in [from, to) to \a at (same tracks and
 *  channels); pitched notes transposed by \a transpose semitones. */
int repeatSection(MidiFile *song, int from, int to, int at, int transpose, const QString &label);

/** Section markers (tick, name) on the first track, one undo step; returns
 *  how many (0: no step recorded). The Song Builder adds each section's
 *  marker into that section's own undo step (GrowingUndoStep). */
int addMarkers(MidiFile *song, const QList<QPair<int, QString>> &markers, const QString &label);

/** Removes the notes (channels 0-15, or only \a onlyChannels) that START in
 *  [from, to) - their note-offs go with them; a note that ends at \a from
 *  stays. One undo step; \a beforeRemoval sees the notes inside that step
 *  first (e.g. to take them out of a selection). Returns the notes removed
 *  (0: no step recorded). */
int removeNotes(MidiFile *song, int from, int to, const QString &label,
                const std::function<void(const QList<MidiEvent *> &)> &beforeRemoval = {},
                const QSet<int> &onlyChannels = {});

/** How many notes (channels 0-15, or only \a onlyChannels) start in [from, to). */
int notesStartingIn(MidiFile *song, int from, int to, const QSet<int> &onlyChannels = {});

/** The whole bars at the end of [from, to) (bars of \a ticksPerBar, counted
 *  from \a from) after the last one a note starting in the range sounds in -
 *  the measure of the variant score's emptyTailBars, read from the document:
 *  pitched notes cover the bars they sound in, drums count only when nothing
 *  pitched plays. Channels 0-15, or only \a onlyChannels. All bars when no
 *  note starts there. */
int emptyBarsAtEnd(MidiFile *song, int from, int to, int ticksPerBar, const QSet<int> &onlyChannels = {});

/** For writing into an existing document: per channel 0-15 the track with
 *  the most notes on it starting in [from, to), else in the whole document,
 *  else a track assigned that channel (the first track, which holds the
 *  song-wide data, last). Channels without any are left out. */
QHash<int, MidiTrack *> tracksByChannel(MidiFile *file, int from, int to);

/** Tick where 1-based bar \a bar starts (the document's meter). */
int tickOfBar(MidiFile *file, int bar);

/** A channel no track is assigned and no event uses: 0-15 without 9, or 9
 *  for \a drums (when free); -1 when none is left. */
int freeChannel(MidiFile *file, bool drums);

} // namespace SongAssembly

#endif // SONGASSEMBLY_H
