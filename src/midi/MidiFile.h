/*
 * MidiEditor
 * Copyright (C) 2010  Markus Schwenk
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#ifndef MIDIFILE_H_
#define MIDIFILE_H_

// Project includes
#include "../protocol/ProtocolEntry.h"

// Qt includes
#include <QHash>
#include <QList>
#include <QMultiMap>
#include <QPair>
#include <QMutex>
#include <QObject>

// Standard includes
#include <memory>
#include <vector>

// Forward declarations
class MidiEvent;
class TimeSignatureEvent;
class TempoChangeEvent;
class Protocol;
class MidiChannel;
class MidiTrack;
class OffEvent;
class LyricManager;
class QIODevice;

/**
 * \class MidiFile
 *
 * \brief Core class representing a complete MIDI file with all its data and functionality.
 *
 * MidiFile is the central class of the MIDI editor, managing all aspects of MIDI
 * file handling, playback, and editing. It provides comprehensive functionality for:
 *
 * - **File I/O**: Loading and saving MIDI files in standard format
 * - **Track management**: Multiple MIDI tracks with independent content
 * - **Channel management**: 16 MIDI channels per track
 * - **Event management**: All types of MIDI events and meta-events
 * - **Timing**: Tempo changes, time signatures, and timing calculations
 * - **Protocol integration**: Full undo/redo support for all operations
 * - **Playback support**: Integration with MIDI playback systems
 *
 * Key features:
 * - Standard MIDI file format support (Type 0 and Type 1)
 * - Real-time event manipulation and editing
 * - Comprehensive timing and measure calculations
 * - Multi-track and multi-channel organization
 * - Protocol-based undo/redo for all changes
 * - Event filtering and selection capabilities
 * - Tempo and time signature management
 *
 * The class serves as both a data container and a controller, managing
 * the relationships between tracks, channels, events, and timing information.
 *
 * \par Thread safety
 * MidiFile is a document-thread object (the thread it was constructed on -
 * the GUI thread for every document the editor opens) with ONE documented
 * exception: two timing conversions are also called from the playback thread.
 * PlayerThread::run() asks msOfTick() for its start position and
 * PlayerThread::timeout() asks tick(ms) every 15 ms while the user keeps
 * editing on the GUI thread.
 *
 * The rule that makes those two safe is a single invariant:
 *
 *   NO THREAD BUT THE DOCUMENT THREAD EVER READS OR WRITES A CHANNEL MAP.
 *
 * The tempo map is therefore published to other threads as an IMMUTABLE
 * SNAPSHOT: a std::shared_ptr to a const, sorted array of tempo anchors.
 * Rebuilding it (the only step that iterates channel 17) happens exclusively
 * on the document thread and produces a NEW array whose pointer is swapped in
 * under the cache mutex; the old array is never modified, so a player-thread
 * reader that already holds it keeps a valid, self-consistent tempo map for as
 * long as it needs one. Off-thread queries take a reference-counted copy of
 * that pointer under the mutex and then do a pure binary search on it - no
 * rebuild, no allocation, no map access.
 *
 * The following are therefore safe to call from ANY thread:
 *
 *   - msOfTick(tick) (the events == nullptr form)
 *   - tick(ms)
 *   - invalidateTempoCache()
 *
 * Their off-thread contract is "correct, possibly one edit stale": a query
 * made from another thread after an edit but before the document thread has
 * asked for a timing again still answers from the previous snapshot. That is
 * deliberate and harmless - it is at most a frame of stale tempo during an
 * active edit, and it self-corrects on the document thread's next query
 * (every repaint and every file-length recompute is one). Trading it away
 * would mean letting the player thread walk a map the GUI thread is editing,
 * which is a use-after-free.
 *
 * DOCUMENT-THREAD ONLY, despite touching the same cache:
 *
 *   - tick(startms, endms, ...) - it hands out pointers to live tempo events
 *   - calcMaxTime()             - it writes maxTimeMS and emits
 *                                 recalcWidgetSize() into repainting widgets
 *
 * Nothing else on this class is thread-safe: every other event/channel
 * accessor reads the channel maps without synchronisation, and no thread but
 * the document thread may MUTATE the file. PlayerThread also calls measure(),
 * which walks channel 18 unguarded - that predates the tempo cache and is NOT
 * covered by any of the above; it is a known, pre-existing hazard, and the
 * reason to keep new work off the player thread.
 */
class MidiFile : public QObject, public ProtocolEntry {
    Q_OBJECT

public:
    /**
     * \brief Creates a new MidiFile by loading from a file path.
     * \param path Path to the MIDI file to load
     * \param ok Pointer to bool indicating success/failure
     * \param log Optional string list to receive loading messages
     */
    MidiFile(QString path, bool *ok, QStringList *log = 0);

    /**
     * \brief Creates a new empty MidiFile.
     */
    MidiFile();

    /**
     * \brief Creates a new MidiFile for protocol operations.
     * \param maxTime Maximum time in ticks
     * \param p Protocol instance for undo/redo support
     */
    MidiFile(int maxTime, Protocol *p);

    /**
     * \brief Destroys the MidiFile and cleans up all resources.
     */
    ~MidiFile();

    /**
     * \brief Loads a Standard MIDI File from memory (no file on disk, no path).
     * \param smf The file's bytes
     * \param log Optional string list to receive loading messages
     * \return The file, or nullptr when the bytes are no readable MIDI file
     *
     * For files that are only read from - a generated variant that is analysed,
     * copied from or played. Give one back with destroyDetached().
     */
    static MidiFile *fromSmf(const QByteArray &smf, QStringList *log = nullptr);

    /**
     * \brief Deletes a file that never was a document, with its events.
     *
     * The destructor leaves the events and the protocol alone on purpose: undo
     * steps, selections and widgets of a document may still point at them. A
     * file that was only loaded to be read from (fromSmf(), or a path, never
     * shown, selected in or edited) has no such references, and deleting just
     * the file would leak every one of its events. Playback of it must have
     * ended. Null is ignored.
     */
    static void destroyDetached(MidiFile *file);

    // === File I/O Operations ===

    /**
     * \brief Saves the MIDI file to the specified path.
     * \param path File path to save to
     * \param skipMutedTrackEvents When true, tracks marked as muted are
     *        written as empty track chunks (header + end-of-track only).
     *        Used by the audio export path so muted tracks are silent in
     *        the rendered file, mirroring live-playback mute behaviour.
     * \param drumProgramByTrackName When non-empty, every NoteOn on
     *        channel 9 from a track whose name is a key in this map is
     *        prefixed with a Program Change event (channel 9, value =
     *        the mapped program). Used by the audio export path so
     *        offline FluidSynth picks the same FFXIV percussion preset
     *        for each drum track that the live MidiOutput injects per
     *        NoteOn — without this a Snare Drum track whose hits land
     *        on a non-GM key would fall through to the bongo preset.
     * \param markSaved When true (the default) a successful write clears the
     *        document dirty flag. Pass false for every write that is not the
     *        document itself - audio-export temp files, auto-save backups,
     *        clones - otherwise the close prompt is skipped and the pending
     *        edits are discarded without asking.
     * \return True if save was successful, false otherwise
     */
    bool save(QString path, bool skipMutedTrackEvents = false,
              const QHash<QString, int> &drumProgramByTrackName = QHash<QString, int>(),
              bool markSaved = true);

    /**
     * \brief The Standard MIDI File bytes save() would write, built in memory.
     *
     * Same content as save() with the same two options; nothing is written
     * and the dirty flag stays as it is. For handing the document as it is
     * right now (unsaved edits included) to someone else, e.g. a peer that
     * joins a live session.
     */
    QByteArray toSmf(bool skipMutedTrackEvents = false,
                     const QHash<QString, int> &drumProgramByTrackName = QHash<QString, int>());

    /**
     * \brief Writes a delta time value to a byte array.
     * \param time The time value to encode
     * \return QByteArray containing the encoded delta time
     */
    QByteArray writeDeltaTime(int time);

    // === Timing and Measurement ===

    /**
     * \brief Gets the maximum time of all events in the file.
     * \return Maximum time in MIDI ticks
     */
    int maxTime();

    /**
     * \brief Gets the end tick of the file (last event + duration).
     * \return End time in MIDI ticks
     */
    int endTick();

    /**
     * \brief Set the file's end tick directly. Protocol-aware (push/pop a
     *  state for undo) and triggers a maxTime recompute. Used by the
     *  collaboration sync layer to propagate Insert-measures changes
     *  that grow the file length without adding any events on the
     *  shifted side. No-op if \a tick equals the current value.
     */
    void setEndTick(int tick);

    /**
     * \brief Converts MIDI time to milliseconds.
     * \param midiTime Time in MIDI ticks
     * \return Time in milliseconds
     */
    int timeMS(int midiTime);

    /**
     * \brief Gets measure information for a given tick position.
     * \param startTick The tick position to query
     * \param startTickOfMeasure Pointer to receive measure start tick.
     *        MUST NOT be null - it is dereferenced unconditionally.
     * \param endTickOfMeasure Pointer to receive measure end tick.
     *        MUST NOT be null - it is dereferenced unconditionally.
     * \return The measure number, 1-BASED: tick 0 is in measure 1. This is
     *         the number the status bar, the time display and the measure
     *         tool show, so it is what the user sees - never add 1 to it.
     *         Matches startTickOfMeasure(), which is 1-based as well.
     */
    int measure(int startTick, int *startTickOfMeasure, int *endTickOfMeasure);

    /**
     * \brief Number of measures the song occupies - the 1-based bar number of
     *        the last SOUNDING tick, i.e. measure(endTick() - 1).
     *
     *        Do NOT use measure(endTick()) for this. endTick() is the EXCLUSIVE
     *        end of the song, so a file that ends exactly on a bar line (File >
     *        New: 7680 ticks = 10 bars of 4/4 at 192 ticks/quarter) has its end
     *        tick in the first tick of the NEXT bar and measure() then reports
     *        one bar too many. Every "how many bars does this song have?"
     *        caller must go through here so they cannot drift apart.
     * \return The bar count, always >= 1 (an empty file still shows one bar).
     */
    int measureCount();

    // === Event Access and Management ===

    /**
     * \brief Gets the map of tempo change events.
     * \return Pointer to QMap containing tempo events organized by tick
     */
    QMultiMap<int, MidiEvent *> *tempoEvents();

    /**
     * \brief Gets the map of time signature events.
     * \return Pointer to QMultiMap containing time signature events organized by tick
     */
    QMultiMap<int, MidiEvent *> *timeSignatureEvents();

    /**
     * \brief Recalculates the maximum time of all events in the file.
     *
     *  DOCUMENT THREAD ONLY. It writes maxTimeMS (an unsynchronised int that
     *  maxTime() hands out) and then emits recalcWidgetSize(), whose directly
     *  connected slots repaint widgets - neither is a thing to do off the GUI
     *  thread. It takes the tempo-snapshot pointer and releases the cache lock
     *  before emitting, because a repainting slot asks msOfTick() again.
     */
    void calcMaxTime();

    // === Time Conversion Methods ===

    /**
     * \brief Converts milliseconds to MIDI ticks.
     *
     *  Thread-safe (see the class-level "Thread safety" note): PlayerThread
     *  calls this every 15 ms while the GUI thread edits. Off the document
     *  thread it answers from the published tempo snapshot and never rebuilds
     *  it, so it may be one edit stale - see that note.
     * \param ms Time in milliseconds
     * \return Time in MIDI ticks
     */
    int tick(int ms);

    /**
     * \brief Gets events and timing information for a time range.
     *
     *  DOCUMENT THREAD ONLY - unlike the other conversions. The returned list
     *  holds pointers to the file's own live tempo events, so it is only valid
     *  as long as the caller does not let the document thread delete them (the
     *  same lifetime rule as before the cache), and there is no safe way to
     *  hand those pointers to another thread at all.
     * \param startms Start time in milliseconds
     * \param endms End time in milliseconds
     * \param events Pointer to receive list of events in range
     * \param endTick Pointer to receive end tick
     * \param msOfFirstEvent Pointer to receive timing of first event
     * \return Start tick of the time range
     */
    int tick(int startms, int endms, QList<MidiEvent *> **events, int *endTick, int *msOfFirstEvent);

    /**
     * \brief Gets measure information for a tick range.
     * \param startTick Start tick position
     * \param endTick End tick position
     * \param eventList Pointer to receive list of time signature events
     * \param tickInMeasure Optional pointer to receive tick within measure
     * \return The measure number
     */
    int measure(int startTick, int endTick, QList<TimeSignatureEvent *> **eventList, int *tickInMeasure = 0);

    /**
     * \brief Converts MIDI ticks to milliseconds with event context.
     * \param tick Time in MIDI ticks
     * \param events Optional list of events for timing context. When null
     *        (the normal case - grid lines, notes, cursor, playback prep)
     *        the answer comes out of the O(log n) tempo cache; when a list
     *        is given the original linear walk over THAT list is used
     *        unchanged, because the list is the caller's own window into
     *        the tempo map and carries its own time origin.
     *
     *        The cached form is thread-safe (PlayerThread::run() calls it for
     *        its start position); off the document thread it reads the
     *        published snapshot and never rebuilds it, so it may be one edit
     *        stale. The \a events form is NOT thread-safe: it walks a list the
     *        caller owns, so the caller keeps that list alive itself.
     * \param msOfFirstEventInList Timing reference for first event
     * \return Time in milliseconds
     */
    int msOfTick(int tick, QList<MidiEvent *> *events = 0, int msOfFirstEventInList = 0);

    /**
     * \brief Marks the cached tempo map stale, forcing a rebuild on the next
     *        DOCUMENT-THREAD timing query (the only kind that rebuilds).
     *
     *  Normal mutations do not need this: every channel-17 mutation path
     *  bumps MidiChannel::tempoRevision(), and the cache also re-checks the
     *  size of the tempo map on every document-thread query. It exists for the
     *  wholesale state swaps MidiFile itself performs (undo/redo, loading).
     *
     *  Thread-safe, but note what it does NOT promise: it only marks the cache
     *  stale, it does not unpublish the current snapshot. Queries from other
     *  threads keep answering from that snapshot until the document thread
     *  rebuilds - deliberately, because the alternative (answering 0 ms) would
     *  jump the playback cursor, while a frame of stale tempo is inaudible.
     */
    void invalidateTempoCache();

    /**
     * \brief Gets all events between two tick positions.
     * \param start Start tick position
     * \param end End tick position
     * \return Pointer to list of events in the specified range
     */
    QList<MidiEvent *> *eventsBetween(int start, int end);

    /**
     * \brief Gets the ticks per quarter note resolution.
     * \return Number of ticks per quarter note
     */
    int ticksPerQuarter();

    /**
     * \brief Sets the resolution of a NEW, still empty document (Phase 51,
     *        new_document). Refused once any event sits after tick 0: changing
     *        the resolution of a populated file would retime everything.
     * \param tpq Ticks per quarter note, 1-32767 (bit 15 would mean SMPTE).
     * \return False when refused or out of range.
     */
    bool initTicksPerQuarter(int tpq);

    // === Channel and Protocol Access ===

    /**
     * \brief Gets all events for a specific MIDI channel.
     * \param channel The MIDI channel number (0-15)
     * \return Pointer to QMultiMap containing channel events organized by tick
     */
    QMultiMap<int, MidiEvent *> *channelEvents(int channel);

    /**
     * \brief Gets the protocol system for undo/redo operations.
     * \return Pointer to the Protocol instance
     */
    Protocol *protocol();

    /**
     * \brief Gets the lyric manager for this file.
     * \return Pointer to the LyricManager instance
     */
    LyricManager *lyricManager();

    /**
     * \brief Gets a specific MIDI channel.
     * \param i The channel number (0-18, where 16-18 are special channels)
     * \return Pointer to the MidiChannel instance
     */
    MidiChannel *channel(int i);

    // === Playback Support ===

    /**
     * \brief Prepares player data starting from a specific tick.
     * \param tickFrom The starting tick position for playback preparation
     */
    void preparePlayerData(int tickFrom);

    /**
     * \brief Gets the prepared player data.
     * \return Pointer to QMultiMap containing events organized for playback
     */
    QMultiMap<int, MidiEvent *> *playerData();

    /**
     * \brief Orders events that are sent or written together so every Note-On
     *        follows the program changes of its channel at the same tick.
     *
     * Events of one tick leave the channel maps in insertion-dependent order,
     * so a program change added after the notes (the FFXIV fixer's tick-0 and
     * guitar switch programs) came out behind them and the first note played
     * the old instrument. The Note-Ons in front of a channel's last program
     * change at their tick move right behind it (a zero-length note keeps its
     * note-off behind its note-on); everything else keeps its order, so a bank
     * select still precedes its program change. Used by save() per track and
     * tick and by the player per sending batch.
     */
    static void programChangesBeforeNotes(QList<MidiEvent *> &events);

    // === Static Utility Methods ===
    //
    // Name pairs (Phase 54, the display bridge - src/UiText.h): the plain
    // function returns the name in the interface language and is for widgets
    // only; the ...English() function returns the English name for file
    // content, the AI, stored settings and name matching. Both read the same
    // table (src/midi/GmNames).

    /**
     * @brief Gets the name of a General MIDI instrument, for display.
     * @param prog The program number (0-127)
     * @return The user's instrument definition, else the translated GM name
     */
    static QString instrumentName(int prog);

    /**
     * @brief The English counterpart of instrumentName(): the user's
     *        instrument definition (as is), else the English GM name.
     */
    static QString instrumentNameEnglish(int prog);

    /**
     * @brief Gets the default GM name of an instrument (ignoring custom definitions), for display.
     * @param prog The program number (0-127)
     * @return String name of the instrument in the interface language
     */
    static QString gmInstrumentName(int prog);

    /** @brief The English GM name of an instrument (ignoring custom definitions). */
    static QString gmInstrumentNameEnglish(int prog);

    /**
     * \brief Gets the name of a MIDI control change, for display.
     * \param control The control change number (0-127)
     * \return The user's definition, else the translated GM name
     */
    static QString controlChangeName(int control);

    /** \brief The English counterpart of controlChangeName(). */
    static QString controlChangeNameEnglish(int control);

    // === Cursor and Position Management ===

    /**
     * \brief Gets the current cursor position.
     * \return Cursor position in MIDI ticks
     */
    int cursorTick();

    /**
     * \brief Gets the pause position.
     * \return Pause position in MIDI ticks
     */
    int pauseTick();

    /**
     * \brief Sets the cursor position.
     * \param tick New cursor position in MIDI ticks
     */
    void setCursorTick(int tick);

    /**
     * \brief Sets the pause position.
     * \param tick New pause position in MIDI ticks
     */
    void setPauseTick(int tick);

    // === File Management ===

    /**
     * \brief Gets the file path.
     * \return String path to the MIDI file
     */
    QString path();

    /**
     * \brief Checks if the file has been saved.
     * \return True if the file is saved, false if modified
     */
    bool saved();

    /**
     * \brief Sets the saved state of the file.
     * \param b True to mark as saved, false to mark as modified
     */
    void setSaved(bool b);

    /**
     * \brief Counts how often the file was marked as modified (setSaved(false)).
     * \return A number that only grows
     *
     * Two equal readings mean that nothing marked the file in between - no
     * action ended and no edit without an undo step was made. Undo, redo and
     * saving do not count.
     */
    quint64 changeMarks() const { return _changeMarks; }

    /**
     * \brief Sets the file path.
     * \param path New file path string
     */
    void setPath(QString path);

    // === Channel and Track Management ===

    /**
     * \brief Checks if a channel is muted.
     * \param ch The channel number to check
     * \return True if the channel is muted
     */
    bool channelMuted(int ch);

    /**
     * \brief Gets the number of tracks in the file.
     * \return Number of MIDI tracks
     */
    int numTracks();

    /**
     * \brief Gets the list of all tracks.
     * \return Pointer to QList containing all MidiTrack instances
     */
    QList<MidiTrack *> *tracks();

    /**
     * \brief Adds a new track to the file.
     */
    void addTrack();

    /**
     * \brief Removes a track from the file.
     *
     * The track's own events go with it; its song-wide events
     * (isSongWideEvent) are handed to the first remaining track instead.
     * \param track The MidiTrack to remove
     * \return True if the track was successfully removed
     */
    bool removeTrack(MidiTrack *track);

    /**
     * \brief Moves a track one slot up/down (delta -1 / +1) in the track list
     *        and renumbers all tracks, as one protocolled operation (the file
     *        snapshot restores the LIST ORDER on undo, not just the numbers).
     *
     * Any track may move, the first one included: when another track becomes
     * the first, the song-wide events of the previous first track move to it,
     * so tempo, meter, key and markers always stay in the first track.
     * \return False when the move is out of range.
     */
    bool moveTrack(MidiTrack *track, int delta);

    /**
     * \brief True for the song-wide ("conductor") events: tempo changes, time
     *        and key signatures, markers, cue points and the copyright notice.
     *
     * They belong to the song rather than to one instrument. The first track
     * holds them: loading gathers them there, moving or removing the first
     * track hands them to the next first track, saving writes them into the
     * first track chunk (the SMF convention - many readers look for the tempo
     * map nowhere else), and they are never dropped with a muted or removed
     * track. Everything else - notes, program changes, controllers, the track
     * name, lyrics and plain text - belongs to its track and moves with it.
     */
    static bool isSongWideEvent(MidiEvent *event);

    /**
     * \brief Moves events to another MIDI channel (0-15) inside the caller's
     *        protocol action - "Move events to channel" and "Move Track Events
     *        to Channel".
     *
     * A note takes its off event along. Program changes stay on their
     * channel: they set the instrument of everything that plays there, so
     * moving one would take the sound away from its channel and stack it onto
     * the target's (a file set up by Fix X|V Channels holds the program of
     * every channel in every track). A single program change can still be
     * given another channel in the event panel. Meta events (channel 16-18)
     * never move. One snapshot per touched channel plus a small item
     * per event, so the undo stays cheap for thousands of notes.
     * \return The number of program changes that stayed on their channel.
     */
    int moveEventsToChannel(const QList<MidiEvent *> &events, int target);

    /**
     * \brief The events moveEventsToChannel() would move (no off events, no
     *        program changes, nothing on 16-18 or already on the target, no
     *        duplicates). Lets a caller skip its protocol action when nothing
     *        moves - an empty action still clears the redo history.
     * \param stayed Receives the number of program changes that would stay.
     */
    static QList<MidiEvent *> channelMoveCandidates(const QList<MidiEvent *> &events,
                                                    int target, int *stayed = nullptr);

    /**
     * \brief The program change rule of every move, copy, paste and import
     *        onto another channel (MOVE-PC-001): true for a program change of
     *        a MIDI channel (0-15) other than `target` - it is that channel's
     *        instrument and stays out.
     */
    static bool isForeignProgramChange(MidiEvent *event, int target);

    /**
     * \brief The channel a pasted event goes to. `pasteChannel` is the paste
     *        option: -1 keeps the event's channel, -2 ("Same as selected")
     *        takes `editChannel`, 0-15 that channel. Meta events (16-18) always
     *        keep theirs - on a MIDI channel the tempo map would not see them.
     */
    static int pasteTargetChannel(int eventChannel, int pasteChannel, int editChannel);

    /**
     * \brief A track's events without the program changes of channels it
     *        plays no notes on (a track imported from a file set up by Fix X|V
     *        Channels carries the programs of several channels).
     * \param leftOut Receives the number of program changes left out.
     */
    static QList<MidiEvent *> withoutProgramsOfUnplayedChannels(const QList<MidiEvent *> &events,
                                                                int *leftOut = nullptr);

    // === File Structure Modification ===

    /**
     * \brief Sets the maximum length of the file in milliseconds.
     * \param ms Maximum length in milliseconds
     */
    void setMaxLengthMs(int ms);

    /**
     * \brief Deletes a range of measures from the file.
     * \param from Starting measure number
     * \param to Ending measure number
     */
    void deleteMeasures(int from, int to);

    /**
     * \brief Inserts empty measures into the file.
     * \param after Measure number to insert after
     * \param numMeasures Number of measures to insert
     */
    void insertMeasures(int after, int numMeasures);

    // === Protocol System Integration ===

    /**
     * \brief Creates a copy of this file for the protocol system.
     * \return A new ProtocolEntry representing this file's state
     */
    ProtocolEntry *copy();

    /**
     * \brief Reloads the file's state from a protocol entry.
     * \param entry The protocol entry to restore state from
     */
    void reloadState(ProtocolEntry *entry);

    /**
     * \brief Gets this file instance (for ProtocolEntry interface).
     * \return Pointer to this MidiFile
     */
    MidiFile *file();

    /**
     * \brief Gets a track by its number.
     * \param number The track number to retrieve
     * \return Pointer to the MidiTrack, or nullptr if not found
     */
    MidiTrack *track(int number);

    /**
     * \brief Gets the tonality (key signature) at a specific tick.
     * \param tick The tick position to query
     * \return The tonality value (positive for sharps, negative for flats)
     */
    int tonalityAt(int tick);

    /**
     * \brief Gets the time signature at a specific tick.
     * \param tick The tick position to query
     * \param num Pointer to receive the numerator
     * \param denum Pointer to receive the denominator as the SMF POWER-OF-TWO
     *        EXPONENT, not the printed number: 2 means /4, 3 means /8. To show
     *        or divide by it, use `1 << *denum`.
     * \param lastTimeSigEvent Optional pointer to receive the time signature
     *        event the reported meter comes from. Set to NULLPTR when channel
     *        18 holds no event at or before \a tick - and that null is the ONLY
     *        way to tell that case apart, because the fallback then reported in
     *        num/denum is a valid 4/4 (4, 2). Never decide "is the meter still
     *        anchored?" by comparing num/denum.
     */
    void meterAt(int tick, int *num, int *denum, TimeSignatureEvent **lastTimeSigEvent = 0);

    // === Static Utility Methods ===

    /**
     * \brief Reads a variable-length value from a MIDI data stream.
     * \param content The data stream to read from
     * \return The decoded variable-length value
     */
    static int variableLengthvalue(QDataStream *content);

    /**
     * \brief Encodes a value as a variable-length MIDI value.
     * \param value The value to encode
     * \return QByteArray containing the encoded variable-length value
     */
    static QByteArray writeVariableLengthValue(int value);

    /** \brief Default ticks per quarter note for new files */
    static int defaultTimePerQuarter;

    // === Copy/Paste Support ===

    /**
     * \brief Registers a track copy operation for paste functionality.
     * \param source The source track that was copied
     * \param destination The destination track for pasting
     * \param fileFrom The source file
     */
    void registerCopiedTrack(MidiTrack *source, MidiTrack *destination, MidiFile *fileFrom);

    /**
     * \brief Gets the appropriate track for pasting copied content.
     * \param source The source track that was copied
     * \param fileFrom The source file
     * \return Pointer to the track to paste into
     */
    MidiTrack *getPasteTrack(MidiTrack *source, MidiFile *fileFrom);

    // === Quantization and Timing ===

    /**
     * \brief Gets quantization tick values for a given fraction size.
     * \param fractionSize The fraction size for quantization
     * \return List of tick values for quantization grid
     */
    QList<int> quantization(int fractionSize);

    /**
     * \brief Gets the starting tick of a specific measure.
     * \param measure The measure number
     * \return The tick position where the measure starts
     */
    int startTickOfMeasure(int measure);

signals:
    /**
     * \brief Emitted when the cursor position changes.
     */
    void cursorPositionChanged();

    /**
     * \brief Emitted when widgets need to recalculate their size.
     */
    void recalcWidgetSize();

    /**
     * \brief Emitted when track information changes.
     */
    void trackChanged();

private:
    /** \brief fromSmf(): reads the file from \a device; \a ok tells whether it could be read. */
    MidiFile(QIODevice *device, bool *ok, QStringList *log);

    // === File Reading Methods ===

    /**
     * \brief Reads a complete MIDI file from a data stream.
     * \param content The data stream containing MIDI data
     * \param log Optional string list to receive loading messages
     * \return True if reading was successful
     */
    bool readMidiFile(QDataStream *content, QStringList *log);

    /**
     * \brief Reads a single MIDI track from a data stream.
     * \param content The data stream containing track data
     * \param num The track number being read
     * \param log Optional string list to receive loading messages
     * \return True if reading was successful
     */
    bool readTrack(QDataStream *content, int num, QStringList *log);

    /**
     * \brief Reads a delta time value from a data stream.
     * \param content The data stream to read from
     * \return The delta time value
     */
    int deltaTime(QDataStream *content);

    /**
     * \brief Prints log messages to debug output.
     * \param log The string list containing log messages
     */
    void printLog(QStringList *log);

    /**
     * \brief Length of one measure in ticks for a meter given as the
     *        (numerator, power-of-two denominator EXPONENT) pair that
     *        meterAt() reports - i.e. 4 * num * ticksPerQuarter() / (1 <<
     *        denumPow).
     *
     *        Used wherever channel 18 holds no TimeSignatureEvent to ask:
     *        those paths used to dereference a null (or, in deleteMeasures()
     *        and insertMeasures(), an uninitialised) TimeSignatureEvent*.
     * \return The measure length, always >= 1.
     */
    int ticksPerMeasureOfMeter(int num, int denumPow);

    // === Tempo map cache (Phase 48) ===

    /**
     * \brief One entry of the cached tempo map: a tempo change, the time in
     *        milliseconds at which it takes effect, and the ms-per-tick that
     *        is valid from there until the next anchor.
     *
     *  The vector is sorted by \a tick (the tempo map is an ordered
     *  QMultiMap) and, because msPerTick is always positive, by \a msAtTick
     *  as well - so both directions of the conversion are a binary search.
     */
    struct TempoAnchor {
        int tick;
        double msAtTick;
        double msPerTick;
        /** \brief The live event this anchor came from. DOCUMENT THREAD ONLY -
         *  the snapshot keeps the anchor arithmetic alive across threads, it
         *  does NOT keep this pointer alive. Only tick(startms, endms, ...)
         *  reads it, and that overload is document-thread only. */
        TempoChangeEvent *event;
    };

    /**
     * \brief The published form of the tempo map: a sorted array of anchors
     *        that is IMMUTABLE once published. A rebuild never edits it in
     *        place, it builds a new one and swaps the pointer.
     */
    typedef std::vector<TempoAnchor> TempoSnapshot;

    /** \brief A counted reference to one published TempoSnapshot. Holding one
     *  is what makes an off-thread lookup safe: the array it points at cannot
     *  change or be freed while the reference lives. */
    typedef std::shared_ptr<const TempoSnapshot> TempoSnapshotPtr;

    /**
     * \brief True when the caller runs on the thread this document belongs to
     *        (QObject affinity - the thread it was created on, or whatever
     *        moveToThread() last handed it to). Only that thread may touch the
     *        channel maps, so only that thread may rebuild the tempo snapshot.
     *
     *  Returns true when the object has no thread affinity at all, so a
     *  document deliberately detached from every thread degrades to the old
     *  single-threaded behaviour instead of freezing its cache forever.
     */
    bool onOwnerThread() const;

    /**
     * \brief The current tempo anchors as a reference the caller owns.
     *
     *  This is the ONE door to the cache. On the document thread it rebuilds
     *  first when the map has moved on; on any other thread it rebuilds
     *  NOTHING and simply hands out whatever is published - see the
     *  class-level "Thread safety" note for why that is the correct trade.
     *
     *  The mutex is held only for the pointer copy (and, on the document
     *  thread, the rebuild). The returned array is const and kept alive by the
     *  returned pointer, so the actual binary search runs lock-free.
     *
     *  Never returns null: before anything has ever been published it returns
     *  a shared empty array, which converts every tick to 0 ms - the same
     *  answer the old code gave for a file without tempo events. In practice
     *  no player-thread query can be the first one: loading a file, and every
     *  repaint after it, goes through calcMaxTime() / msOfTick() on the
     *  document thread long before playback can start.
     */
    TempoSnapshotPtr tempoSnapshot();

    /**
     * \brief Rebuilds and republishes the tempo snapshot if it can no longer
     *        be trusted.
     *
     *  PRECONDITIONS: the caller holds \a _tempoCacheMutex - hence the name -
     *  AND runs on the document thread, because this is the only code in the
     *  cache that touches channel 17's live QMultiMap. tempoSnapshot() is the
     *  only caller and enforces both.
     *
     *  It must never call a public (locking) method of this class, or a query
     *  would deadlock on the non-recursive mutex; the only outward call it
     *  makes is TempoChangeEvent::msPerTick(), which reads ticksPerQuarter()
     *  and takes no lock.
     *
     *  Two independent triggers, both cheap:
     *   - MidiChannel::tempoRevision() differs from the value the cache was
     *     built at (every channel-17 mutation bumps it), and
     *   - the size of the tempo map differs from the size recorded at build
     *     time. This is the safety net for mutation sites that bypass
     *     MidiChannel entirely and write into eventMap() directly. It cannot
     *     replace the revision counter - same-size mutations exist (a BPM
     *     edit, a moved tempo event) - but it catches drift for free.
     *
     *  The revision counter is process-wide, so an edit in ANY open document
     *  can force a rebuild here. That only ever costs a wasted walk: the walk
     *  reads THIS file's own tempo map, which only this file's document thread
     *  writes.
     *
     *  A rebuild is ONE linear walk plus one allocation, i.e. roughly the work
     *  the old msOfTick() did on every single query.
     */
    void rebuildTempoCacheLocked();

    /**
     * \brief Index of the anchor in \a anchors that governs \a tick, or -1 when
     *        the array is empty. Ticks before the first anchor are governed by
     *        that first anchor (extrapolated backwards), which is what the
     *        original linear walk did.
     *
     *  Static and snapshot-based on purpose: it touches no member, so it needs
     *  no lock and cannot accidentally read a vector another thread may swap.
     */
    static int tempoAnchorIndexForTick(const TempoSnapshot &anchors, int tick);

    /** \brief Index of the anchor that governs \a ms, or -1 if there is none.
     *  Same rules as tempoAnchorIndexForTick(). */
    static int tempoAnchorIndexForMs(const TempoSnapshot &anchors, double ms);

    /** \brief Cached msOfTick() in full double precision. Takes a snapshot
     *  itself (and therefore the cache mutex, briefly); do not call it with
     *  the lock already held. */
    double msOfTickCached(int tick);

    // === Private Member Variables ===

    /**
     * \brief Serialises publication of the tempo snapshot: the pointer swap in
     *        rebuildTempoCacheLocked() and the pointer copy in
     *        tempoSnapshot(), plus the three bookkeeping fields below.
     *
     *  It does NOT cover the lookups. It cannot: holding a lock across a
     *  lookup would only ever have protected the ARRAY, and the real hazard
     *  was never the array - it was the rebuild walking channel 17's live
     *  QMultiMap from the player thread while the GUI thread deleted it (undo
     *  swaps the whole map out). That is fixed by keeping the rebuild on the
     *  document thread, not by a bigger critical section.
     *
     *  So the lock is held for a pointer copy and nothing else. Uncontended
     *  that is a few nanoseconds and allocates nothing, which is what the hot
     *  path (one call per grid line, note and cursor per paint) requires, and
     *  the binary search that follows runs with no lock at all.
     *
     *  Mutable so const helpers could lock; recursive locking is NOT
     *  supported, so no method that holds it may call a public method.
     */
    mutable QMutex _tempoCacheMutex;

    /** \brief Phase 48 / v2.3: the published sorted tempo anchors; see
     *  tempoSnapshot() and rebuildTempoCacheLocked(). The POINTER is guarded by
     *  _tempoCacheMutex; the array it points at is const and never mutated
     *  after publication, which is what lets other threads read it safely.
     *  Null until the first publication.
     *  Deliberately NOT part of copy()/reloadState(): protocol snapshots must
     *  stay cheap, and reloadState() invalidates instead. */
    TempoSnapshotPtr _tempoCache;
    bool _tempoCacheValid = false;
    quint64 _tempoCacheRevision = 0;
    int _tempoCacheEventCount = -1;

    // These in-class initializers are load-bearing, not style: the loading
    // constructor returns early when the file cannot be opened or parsed, and
    // the callers then delete the half-built object - ~MidiFile must see null
    // pointers there, not whatever the fresh heap block happened to hold.
    /** \brief Ticks per quarter note resolution */
    int timePerQuarter = defaultTimePerQuarter;

    /** \brief Array of MIDI channels (0-15 standard, 16-18 special) */
    MidiChannel *channels[19] = {};

    /** \brief Loading only: Note-Offs (with their tick) whose Note-On was not
     *  pending while their track was read - paired against later tracks' Note-Ons
     *  at the end of readMidiFile(), dropped if still unpaired. */
    QList<QPair<OffEvent *, int>> _orphanOffEvents;

    /** \brief Loading only: the default 4/4 and 120 BPM readTrack() put at tick
     *  0 when a track left them missing. The file may still carry its own in a
     *  later track; readMidiFile() drops a default that got superseded. */
    MidiEvent *_loaderDefaultTimeSig = nullptr;
    MidiEvent *_loaderDefaultTempo = nullptr;

    /** \brief Moves the song-wide events (isSongWideEvent) owned by \a from to
     *  \a to, one protocolled setTrack() per event. */
    void handOverSongWideEvents(MidiTrack *from, MidiTrack *to);

    /** \brief File path and basic properties */
    QString _path;
    int midiTicks = 0, maxTimeMS = 0, _cursorTick = 0, _pauseTick = -1, _midiFormat = 1;

    /** \brief Protocol system for undo/redo */
    Protocol *prot = nullptr;

    /** \brief Lyric manager for lyric block operations */
    LyricManager *_lyricManager = nullptr;

    /** \brief Player data and state */
    QMultiMap<int, MidiEvent *> *playerMap = nullptr;
    bool _saved = true;
    quint64 _changeMarks = 0; ///< changeMarks()

    /** \brief Track management */
    QList<MidiTrack *> *_tracks = nullptr;
    QMap<MidiFile *, QMap<MidiTrack *, MidiTrack *> > pasteTracks;
};

#endif // MIDIFILE_H_
