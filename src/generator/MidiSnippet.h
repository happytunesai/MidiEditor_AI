#ifndef MIDISNIPPET_H
#define MIDISNIPPET_H

/*
 * MidiCreator (issue #16): the prompt for a
 * "continue" generation - a window of the open document written as a small
 * Standard MIDI File.
 *
 * - The window starts on a bar line (the model reads meter and beat position
 *   from the file start) and ends where the continuation should begin; notes
 *   that sound across the end are cut there.
 * - The model only reads the FIRST n events of the prompt (midi-composer: at
 *   most 512), so whole bars are dropped from the front until it fits - a
 *   prompt cut at the back would make the model continue too early.
 * - One track per channel, channels in ascending order, each with the program
 *   in effect at the channel's first note in the window (an announced channel:
 *   the one at the window's end). midi-composer numbers the channels anew and
 *   orders its tracks by those numbers (modelTrackOrder(): the drums behind up
 *   to nine pitched channels); GeneratedSplice maps them back.
 * - Tempo, meter and key in effect at the window start go to tick 0, changes
 *   inside the window follow at their positions. A window that ends on a bar
 *   line restates the meter there: the model counts time from event to event
 *   and reads no end of track, so without an event at the end it would start
 *   the continuation where the last note started - before the cursor when
 *   rests lead up to it.
 * - Muted tracks and channels stay out (Options::skipMuted; the Song Builder
 *   turns it off - a build hears the song it wrote, not the listening setup).
 *
 * Read-only on the document: no events are cloned, nothing touches the
 * Protocol or MidiFile::save().
 */

#include <QByteArray>
#include <QHash>
#include <QList>
#include <QString>

#include "../UiText.h"

class MidiEvent;
class MidiFile;
class MidiTrack;

namespace MidiSnippet {

struct PromptNote {
    int tick = 0;     ///< relative to the window start, source ticks
    int channel = 0;  ///< source channel
    int pitch = 0;
};

struct Options {
    int startTick = 0;  ///< window start; moved back to the start of its bar
    int endTick = 0;    ///< window end (exclusive); notes are cut here
    /** Non-empty: only these note-ons (a selection); other events are ignored. */
    QList<MidiEvent *> onlyEvents;
    /** Non-empty: only notes of these tracks feed the prompt. */
    QList<MidiTrack *> onlyTracks;
    /** Muted tracks and channels (a solo mutes every other channel) stay out. */
    bool skipMuted = true;
    /** Event budget of the model's prompt (notes + program changes + meta). */
    int maxEvents = 480;
    /** Channels announced to the model although they play nothing in the
     *  window: a track with only the channel's program change, so the
     *  continuation can bring that instrument in (the Song Builder's band
     *  changes). Channels that play anyway are not doubled. */
    QList<int> seedChannels;
};

struct Result {
    bool ok = false;
    UiText error;  ///< english() for tool results, display() for the tab
    /** Failed because no note sounds in the window (a rest, or everything in
     *  it muted or left out) - the one failure after which there is nothing
     *  to continue; every other one (a prompt too dense, an empty range, no
     *  document) is an error of its own. */
    bool nothingAudible = false;
    QByteArray smf;
    int startTick = 0;          ///< absolute source tick of snippet tick 0
    int endTick = 0;            ///< absolute source tick of the window end
    int ticksPerQuarter = 192;
    QList<int> channels;        ///< snippet track k (1-based) plays channels[k-1], ascending
    QHash<int, int> programs;   ///< channel -> its program in the prompt (seeded ones too)
    QList<int> seeded;          ///< channels that were only announced (no notes)
    QHash<int, QString> trackNames; ///< source channel -> name of its main track
    QList<PromptNote> notes;    ///< the prompt notes, for the splice
    int eventCount = 0;         ///< notes + program changes + meta events written
    int barsDropped = 0;        ///< whole bars dropped from the front to fit maxEvents
    /** The window ends on a bar line and the meter is restated there (the
     *  model's time reaches the cursor). */
    bool endAnchored = false;
};

/** Builds the prompt from \a file. */
Result build(MidiFile *file, const Options &options);

/** midi-composer's channel remap (MidiTokenizer::tokenize with the Space's
 *  settings) of a prompt whose tracks bring \a channels in this order: the
 *  drums keep 9, the pitched channels get 0-8, then 10 and on, in their
 *  order. Prompt channel -> the model's channel. Pure. */
QHash<int, int> modelChannels(const QList<int> &channels);
/** The prompt channels in the order of the model's output tracks: its tracks
 *  follow the channel numbers modelChannels() gives - with up to nine pitched
 *  channels the drums come last. Output track k (1-based) plays the k-th.
 *  Pure. */
QList<int> modelTrackOrder(const QList<int> &channels);

/** Does \a prompt hold drums only: it has notes, and every one of them is on
 *  the drum channel? Channels that were only announced (Result::seeded) hold
 *  no notes and do not count - a model that needs a pitched note to go on
 *  from (Orpheus) finds none in such a prompt, however many instruments are
 *  announced. Pure. */
bool drumsOnly(const Result &prompt);

struct RawEvent {
    int tick = 0;
    int order = 0;      ///< same tick: lower first (meta/program 0, note-off 1, note-on 2)
    QByteArray bytes;   ///< status byte included; meta as FF type len data
};

/** Writes a format-1 SMF; tracks[0] is the conductor track. Pure. */
QByteArray writeSmf(int ticksPerQuarter, const QList<QList<RawEvent>> &tracks);

/** MIDI variable-length quantity. */
QByteArray vlq(quint32 value);

// ---- the rhythmic grid (pure) ----------------------------------------------------

/** The grid \a onsets keep to, in steps per quarter: 4 (sixteenths) or 8
 *  (thirty-seconds) when at least \a share of them sit on it (within 1/48 of a
 *  quarter); 0 = triplets or free timing. */
int gridOf(const QList<int> &onsets, int ticksPerQuarter, double share = 0.9);
/** Share (0-1) of \a onsets off the grid of \a gridPerQuarter steps per quarter
 *  (0 = neither on a sixteenth nor on a sixteenth triplet), 1/48 quarter slack. */
double offGrid(const QList<int> &onsets, int ticksPerQuarter, int gridPerQuarter);

} // namespace MidiSnippet

#endif // MIDISNIPPET_H
