#ifndef ORPHEUSTOKENIZER_H
#define ORPHEUSTOKENIZER_H

/*
 * MidiCreator (issue #16): the Orpheus Music
 * Transformer's tokens (asigalov61/Orpheus-Music-Transformer, app.py's
 * load_midi / save_midi / sanitize_tokens with TMIDIX) in C++ for the native
 * Orpheus generator - the model sees exactly the tokens the Space would make.
 *
 * A song is a start token, then per chord (notes starting together) the time
 * since the previous chord in 16 ms steps (0-255), then per note an
 * instrument-and-pitch token (128 * patch + pitch + 256; patch 128 = drums)
 * and a duration-and-velocity token (8 * duration + velocity bucket + 16768).
 * Getting there, TMIDIX turns the file into milliseconds (every event's delta
 * rounded on its own, 400 ms per quarter until the first tempo), applies the
 * sustain pedal, drops duplicates and sorts in its own ways; every quirk is kept
 * on purpose - tests/test_orpheus_tokenizer.cpp compares with golden files of
 * the Python code.
 *
 * For inpainting each token knows its note and each note the note-on in the
 * file it came from (Tokenized::notes, sources()).
 */

#include <QByteArray>
#include <QVector>

namespace OrpheusTokenizer {

constexpr int kStart = 18816;
constexpr int kOutro = 18817;
constexpr int kEos = 18818;
constexpr int kPad = 18819;
constexpr int kVocab = 18820;
constexpr int kDrums = 128;            ///< the drum channel's "patch"
constexpr int kNoteFirst = 256;        ///< 128 * patch + pitch + 256
constexpr int kDurVelFirst = 16768;    ///< 8 * duration + velocity bucket + 16768
constexpr int kMaxPrime = 6656;        ///< the Space's prompt window

inline bool isTime(int t) { return t >= 0 && t < kNoteFirst; }
inline bool isNote(int t) { return t >= kNoteFirst && t < kDurVelFirst; }
inline bool isDurVel(int t) { return t >= kDurVelFirst && t < kStart; }
inline int noteToken(int patch, int pitch) { return 128 * patch + pitch + kNoteFirst; }
inline int patchOf(int noteTok) { return (noteTok - kNoteFirst) / 128; }
inline int pitchOf(int noteTok) { return (noteTok - kNoteFirst) % 128; }

struct Note {
    qint64 time = 0;   ///< tokenize: 16 ms steps; notesOf: milliseconds
    qint64 dur = 1;    ///< same unit
    int channel = 0;
    int pitch = 60;
    int velocity = 90;
    int patch = 0;     ///< 0-127, kDrums
    int source = -1;   ///< tokenize: index into sources(), else -1
};

/** A note-on of the file a note came from. */
struct Source {
    int track = 0;     ///< chunk index after the header
    qint64 tick = 0;   ///< absolute, in the file's ticks
    int channel = 0;
    int pitch = 0;
    int velocity = 0;
};

struct Tokenized {
    bool ok = false;           ///< a MIDI file with at least one note
    QVector<int> tokens;       ///< kStart first
    QVector<Note> notes;       ///< the notes in token order
    QVector<int> noteOfToken;  ///< per token: index into notes, -1 for start / time tokens
    QVector<Source> sources;   ///< every note-on of the file, in reading order
};

/** load_midi() of the Space. A file without notes gives [kStart] (ok = false). */
Tokenized tokenize(const QByteArray &smf);

/** save_midi(): the notes of \a tokens in milliseconds, on save_midi's
 *  channels (a new instrument takes the first free channel, then 15; drums 9),
 *  duplicates removed and durations fixed - pitched notes longer than 4 s are
 *  dropped, as in the Space (with \a keepLong cut to 4 s instead). */
QVector<Note> notesOf(const QVector<int> &tokens, bool keepLong = false);
/** A Standard MIDI File of notesOf(\a tokens, keepLong): 1000 ticks per
 *  quarter at 60 BPM (one tick = one millisecond), every instrument on a
 *  channel of its own with its program change (drums on 9), as the Space
 *  writes it - but a note of 4 s or longer is kept at 4 s instead of being
 *  dropped. */
QByteArray writeMidi(const QVector<int> &tokens);
/** sanitize_tokens(): per chord the leading time token(s), then each
 *  instrument-and-pitch token once with its duration-and-velocity token;
 *  orphans and repeats dropped, special tokens kept. */
QVector<int> sanitize(const QVector<int> &tokens);

} // namespace OrpheusTokenizer

#endif // ORPHEUSTOKENIZER_H
