#ifndef MUSCRIPTORTOKENS_H
#define MUSCRIPTORTOKENS_H

/*
 * Audio transcription: the token side of MuScriptor
 * (Kyutai x Mirelo, github.com/muscriptor/muscriptor, MIT) in C++ - the
 * vocabulary, the instrument groups, and the state machine that turns the
 * model's tokens into notes (events.py's OpenNoteTracker with the note
 * clean-up of the original's MIDI path). Checked against golden files made
 * with the Python original (tests/golden/muscriptor/tokens.json).
 *
 * The model writes one 5 s chunk of audio as tokens: a "tie prologue" naming
 * the notes still sounding from the chunk before (program, pitches, ..., tie),
 * then time shifts in 10 ms steps from the chunk's start, a program whenever
 * it changes, a note-on/off flag whenever it changes, and pitches. Drums are
 * their own tokens (a hit, no length). There are no velocities.
 *
 * Pure (QtCore only); the generator and the tests share it.
 */

#include <QList>
#include <QPair>
#include <QSet>
#include <QString>
#include <QStringList>

namespace MuScriptorTokens {

constexpr int kVocab = 1393;         ///< real tokens (the larger models' two spare outputs are never used)
constexpr int kPad = 0;
constexpr int kEos = 1;
constexpr int kUnk = 2;
constexpr int kShiftBase = 3;        ///< shift 0..1000: 10 ms steps from the chunk's start
constexpr int kMaxShift = 1000;
constexpr int kPitchBase = 1004;     ///< pitch 0..127
constexpr int kVelocityBase = 1132;  ///< 0 = the next pitches end, 1 = they start
constexpr int kTie = 1134;
constexpr int kProgramBase = 1135;   ///< program 0..129
constexpr int kDrumBase = 1265;      ///< drum 0..127 (the GM drum note)
constexpr int kDrumProgram = 128;    ///< the "program" of drum notes
constexpr int kFrameRate = 100;
constexpr double kMinNoteSeconds = 0.01;
constexpr double kChunkSeconds = 5.0;

enum class Type { Pad, Eos, Unk, Shift, Pitch, Velocity, Tie, Program, Drum, Invalid };

struct Event {
    Type type = Type::Invalid;
    int value = 0;
};

Event eventOf(int token);
/** The token of an event, -1 when there is none. */
int tokenOf(Type type, int value = 0);
/** The original's name of a type ("shift", "pitch", ..., "PAD"). */
QString typeName(Type type);

/** One instrument group the model knows by name. It writes a group as the
 *  group's first General MIDI program. */
struct Instrument {
    QString id;           ///< the original's name, e.g. "acoustic_guitar"
    int group = 0;        ///< the model's group number (conditioning)
    int program = 0;      ///< the program its notes come with (128 = drums)
    QList<int> programs;  ///< every General MIDI program of the group
};

/** The 35 named groups, in the original's order (drums last). */
const QList<Instrument> &instruments();
/** "Acoustic guitar" for "acoustic_guitar". */
QString instrumentLabel(const QString &id);
/** instrumentLabel() as shown on screen, in the interface language (display
 *  only: the transcription file's track names use instrumentLabel()). */
QString instrumentDisplay(const QString &id);
/** The group a decoded note belongs to ("drums" for drums), empty when the
 *  program is none of the named groups' own. */
QString instrumentIdForProgram(int program, bool drum);
/** The group numbers of \a ids for the model's conditioning rows, in their
 *  order; unknown names are left out. */
QList<int> groupsOf(const QStringList &ids);
/** With an instrument list, every program token that is not a listed group's
 *  own and - unless "drums" is listed - every drum token: never sampled. */
QList<int> forbiddenTokens(const QStringList &ids);

using Key = QPair<int, int>;  ///< (program, pitch)

/** The tie prologue that declares \a openKeys as still sounding: sorted by
 *  program and pitch, each program once, closed by the tie token. Forced as
 *  the start of the next chunk ("prelude forcing"). */
QList<int> tieSection(QList<Key> openKeys);

struct Action {
    enum Kind { Start, End, Drum };
    Kind kind = Start;
    int program = 0;
    int pitch = 0;
    double time = 0.0;  ///< seconds from the start of the audio
};

/** The decoder's state machine: chunk starts and tokens in, note actions out.
 *  openKeys() between chunks is what the next chunk's prologue must name. */
class OpenNoteTracker {
public:
    /** A chunk begins at \a seekTime; events at or after \a nextSeekTime are
     *  the model running past its window and are dropped (\a nextSeekTime < 0:
     *  the last chunk, no limit). */
    void beginChunk(double seekTime, double nextSeekTime, QList<Action> *actions);
    void feed(int token, QList<Action> *actions);
    /** The end of the audio: whatever is still open ends - at \a endSeconds
     *  (but never sooner than kMinNoteSeconds after it began). \a endSeconds
     *  < 0: kMinNoteSeconds after it began, as the original ends it. The
     *  generator passes where the audio ends, a deliberate difference: the
     *  original cuts a chord held into the end to a click. */
    void finish(QList<Action> *actions, double endSeconds = -1.0);
    /** The notes held open, sorted by program and pitch. */
    QList<Key> openKeys() const;

private:
    void endAll(double time, QList<Action> *actions);
    int indexOfOpen(const Key &key) const;

    QList<QPair<Key, double>> _open;  ///< in the order they started
    double _seekTime = 0.0;
    double _nextSeekTime = -1.0;
    qint64 _startTick = 0;
    qint64 _tick = 0;
    int _program = -1;
    int _velocity = -1;
    bool _inPrologue = true;
    bool _skipRest = false;
    bool _chunkStarted = false;
    QSet<Key> _tieSet;
};

struct Note {
    bool drum = false;
    int program = 0;  ///< 128 for drums
    int pitch = 0;
    double onset = 0.0;
    double offset = 0.0;
    int votes = 0;    ///< mergeReadings: how many readings have the note (0 = one reading, nothing merged)
};

/** Collects the actions' notes in the order they end, as the original does.
 *  One deliberate difference: the original names notes on program 96 "drums"
 *  as well (its drum group number, 36, is also the model's group of that one
 *  program) and so turns them into drum hits; here they stay pitched notes of
 *  program 96. With an instrument list the model cannot write either. */
class NoteAssembler {
public:
    void take(const QList<Action> &actions);
    int count() const { return int(_notes.size()); }
    /** The notes as the original's MIDI path keeps them: at least 10 ms long,
     *  the same pitch of the same instrument never overlapping itself, sorted
     *  by onset. */
    QList<Note> notes() const;

private:
    QList<Note> _notes;
    QList<QPair<Key, double>> _open;
};

/** validate_notes + trim_overlapping_notes of the original. */
QList<Note> cleanNotes(QList<Note> notes);
/** trim_overlapping_notes alone: a pitch of an instrument never overlaps itself
 *  (the earlier note ends where the later starts), notes left without a
 *  length go; sorted by onset. In whatever unit the times are. */
QList<Note> trimOverlaps(QList<Note> notes);

/** The notes of a reading that had \a seconds of silence put in front of the
 *  recording (so that the chunks cut it elsewhere), back at the recording's
 *  time; what would end before the recording starts goes. */
QList<Note> shiftedBack(QList<Note> notes, double seconds);

/** The instruments a free reading shows to be playing: every named group with
 *  at least \a minShare of the pitched notes, most notes first, and "drums"
 *  (last) when the hits are at least that share of all notes. What the model
 *  wrote on a program that is no group's own counts for no group. A second
 *  reading limited to this list no longer spreads notes over instruments that
 *  are not there - and hears more of the ones that are. */
QStringList foundInstruments(const QList<Note> &notes, double minShare = 0.02);
/** The notes of the listed instruments only (drum hits when "drums" is
 *  listed) - what a reading limited to them could have written. An empty list
 *  keeps every note. */
QList<Note> onlyInstruments(const QList<Note> &notes, const QStringList &ids);

/** Several readings of one recording into one list. Notes of different
 *  readings are the same note when they have the same pitch, are both drum
 *  hits or both not, and start within \a window seconds of the earliest of
 *  them - of the same instrument first; then notes the readings heard on
 *  different instruments are joined as well. A note stays when at least
 *  \a need readings have it - a drum hit when \a needDrums have (0 = the
 *  same): drums are rarely made up and often missed, so they can be asked
 *  less. A note starts and ends at the median of its readings and is the
 *  instrument most of them named (the earliest reading's when they are even).
 *  Note::votes says how many readings had it. With one reading, or none, the
 *  notes come back as they are. */
QList<Note> mergeReadings(const QList<QList<Note>> &readings, int need, double window = 0.05, int needDrums = 0);

} // namespace MuScriptorTokens

#endif // MUSCRIPTORTOKENS_H
