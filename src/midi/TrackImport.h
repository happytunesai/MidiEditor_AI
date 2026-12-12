#ifndef TRACKIMPORT_H
#define TRACKIMPORT_H

/*
 * The track import engine: copies events of another MidiFile into NEW tracks of
 * a document as ONE undo step. It was the apply half of the
 * import_tracks_from_document tool (ToolDefinitions) and lives in its own unit
 * so every import path shares the delicate parts - note-offs re-paired to
 * their cloned note-ons, one Protocol snapshot per touched channel (per-event
 * snapshots cost ~1 MB each on dense channels) and one action for the whole
 * import.
 *
 * The caller decides WHAT is imported (which events, track names, channels,
 * where in time); apply() only performs it.
 */

#include <QList>
#include <QString>
#include <QVector>

#include "../UiText.h"

#include <functional>

class MidiEvent;
class MidiFile;
class MidiTrack;

namespace TrackImport {

struct Track {
    /** Name of the new track. A null QString keeps the name addTrack() gives. */
    QString name;
    /** Channel the new track is assigned (0-15). */
    int assignedChannel = 0;
    /** Source events (channels 0-15). A note-on brings its note-off along;
     *  note-offs in the list are skipped. */
    QList<MidiEvent *> events;
    /** Set: the events go into this EXISTING track of \a dst instead of a
     *  new one (name and assignedChannel are then ignored). */
    MidiTrack *existing = nullptr;
};

struct Options {
    /** Generated notes: one note per (target channel, pitch, onset), and no
     *  note of a pitch still sounding when the same pitch starts again on
     *  that channel. Two such notes share one key: the first note-off cuts
     *  both, and the piano roll shows one note. So a new note whose onset an
     *  existing note of that pitch already has is left out (the document's
     *  note stays), of several new ones at one onset the longest stays, an
     *  existing note that still sounds at a new onset ends there (inside the
     *  same undo step), and a new note ends at the next onset of its pitch.
     *  The rule reads each note's pitch before \a adjust - do not combine it
     *  with an adjust that changes pitches. */
    bool oneNotePerOnset = false;
    /** With oneNotePerOnset: the document's notes STARTING in [ignoreFrom,
     *  ignoreTo) are not looked at - the caller replaces them right after
     *  (a pick window clears the range once the variant is in). */
    int ignoreFrom = 0;
    int ignoreTo = 0;
    /** Out (may be null): the new notes left out by that rule. */
    int *skippedNotes = nullptr;
};

/**
 * \brief Creates one new track per entry at the end of \a dst and inserts
 *        clones of the entries' events, all inside ONE Protocol action.
 * \param dst        Target document.
 * \param tracks     Tracks to create, in order (an entry without events still
 *                   creates its track).
 * \param label      Protocol action label (the undo step's name; a plain
 *                   string is taken as it is, UiText::verbatim).
 * \param tickMap    Source tick -> target tick; results below 0 are clamped
 *                   to 0. Applied to note-offs too.
 * \param channelMap Source event -> target channel 0-15. Empty keeps every
 *                   event's own channel.
 * \param adjust     Called on every clone before it is inserted (e.g. to
 *                   transpose a note-on - its note-off follows it). The
 *                   clone is detached from any file then, so a setter's
 *                   undo record goes nowhere: the channel snapshot covers it.
 * \param options    See Options (off by default: an import copies as it is).
 * \return Index of the first new track (the track count when every entry
 *         went into an existing track), or -1 when \a dst is null or
 *         \a tracks is empty (nothing done, no action recorded).
 */
int apply(MidiFile *dst, const QVector<Track> &tracks, const UiText &label,
          const std::function<int(int)> &tickMap,
          const std::function<int(MidiEvent *)> &channelMap = {},
          const std::function<void(MidiEvent *)> &adjust = {},
          const Options &options = Options());
inline int apply(MidiFile *dst, const QVector<Track> &tracks, const QString &label,
                 const std::function<int(int)> &tickMap,
                 const std::function<int(MidiEvent *)> &channelMap = {},
                 const std::function<void(MidiEvent *)> &adjust = {},
                 const Options &options = Options()) {
    return apply(dst, tracks, UiText::verbatim(label), tickMap, channelMap, adjust, options);
}

} // namespace TrackImport

#endif // TRACKIMPORT_H
