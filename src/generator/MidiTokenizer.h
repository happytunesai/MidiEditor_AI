#ifndef MIDITOKENIZER_H
#define MIDITOKENIZER_H

/*
 * MidiCreator (issue #16): midi-composer's v2 MIDI
 * tokenizer (skytnt/midi-model, midi_tokenizer.py + MIDI.py) in C++ for the
 * native generator - the model sees exactly the tokens the Space would make.
 *
 * An event is one row of 8 tokens: the event type, then its parameters
 * (time1 = beats since the previous event, time2 = sixteenths, track, ...),
 * padded. Times are quantised to sixteenths; tracks and channels are remapped
 * the way the model was trained. Every Python quirk is kept on purpose (dict
 * insertion order, stable sorts, round half to even, the setup optimisation
 * comparing t1 + t2) - tests/test_midi_tokenizer.cpp compares with golden
 * files from the Python tokenizer.
 */

#include <QByteArray>
#include <QString>
#include <QStringList>
#include <QVector>

#include <array>

namespace MidiTokenizer {

constexpr int kRowSize = 8;  // max_token_seq
constexpr int kVocab = 3406;
constexpr int kPad = 0;
constexpr int kBos = 1;
constexpr int kEos = 2;

using Row = std::array<int, kRowSize>;
using Rows = QVector<Row>;

enum class Type { Note, PatchChange, ControlChange, SetTempo, TimeSignature, KeySignature };
constexpr int kTypes = 6;

/** The token of an event type (note = 3 ... key_signature = 8). */
int eventId(Type type);
/** The event type of a first token, false for bos/eos/pad. */
bool typeOfId(int id, Type *type);

struct ParamRange {
    int first = 0;  ///< the token of value 0
    int count = 0;  ///< values 0..count-1
};
/** The parameters of an event type in token order (time1, time2, track, ...). */
const QVector<ParamRange> &paramsOf(Type type);

/** MIDI.py's "score": absolute ticks, notes with durations, one list per track.
 *  v: note = duration, channel, pitch, velocity; patch_change = channel,
 *  patch; control_change = channel, controller, value; set_tempo = tempo
 *  (us per quarter); time_signature = nn, dd (power of two), cc, bb;
 *  key_signature = sf (-7..7), mi. */
struct ScoreEvent {
    Type type = Type::Note;
    qint64 time = 0;
    int v[4] = {0, 0, 0, 0};
};
struct Score {
    bool ok = false;
    int ticks = 480;
    QVector<QVector<ScoreEvent>> tracks;
};

/** midi2score: notes paired first-in-first-out per channel and pitch, a note
 *  listed where it ends (as MIDI.py does). */
Score readScore(const QByteArray &smf);
/** score2midi: a format-1 file, one track per score track. */
QByteArray writeScore(const Score &score);

struct Options {
    int ccEps = 4;                    ///< reduce_cc_st
    int tempoEps = 4;
    bool remapTrackChannel = true;    ///< the Space's settings
    bool addDefaultInstrument = true;
    bool removeEmptyChannels = false;
    bool addBosEos = true;
};
/** tokenize(): bos, the events, eos. */
Rows tokenize(const Score &score, const Options &options = Options());
/** detokenize(): 480 ticks per quarter, overlapping notes shortened. */
Score detokenize(const Rows &rows);
/** event2tokens(): \a params after the type; false when one is out of range. */
bool eventRow(Type type, const QVector<int> &params, Row *row);

/** The Space's compose prompt (app_onnx.py, tab 0): bos, meter, key, tempo, a
 *  patch change per instrument (channels 0..8, 10..15; drums on 9). \a meter
 *  "3/4" or empty, \a key "Dm"/"F#"/"Bb" or empty, \a bpm 0 = none,
 *  \a drumKit -1 = no drums. \a channels gets the channels in use. A key the
 *  Space's list spells another way ("G#", "Dbm") is given as the list's
 *  spelling of the same key (composeKey()). \a unexpressed gets what the
 *  prompt cannot hold and leaves to the model. */
struct Unexpressed {
    QString meter;  ///< a meter the prompt cannot hold ("7/16"), else empty
    QString key;    ///< a key the prompt cannot hold ("H"), else empty
    bool isEmpty() const { return meter.isEmpty() && key.isEmpty(); }
};
Rows composePrompt(const QVector<int> &programs, int drumKit, int bpm, const QString &meter,
                   const QString &key, QVector<int> *channels = nullptr, Unexpressed *unexpressed = nullptr);
/** \a key ("G#", "Dbm", "E♭m", "F# minor") as the index into the Space's 30
 *  keys (sf = index / 2 - 7, minor = index % 2): the same spelling when it is
 *  in the list, else the list's spelling of the same key - fewer accidentals
 *  first, the typed kind of accidental on a tie. -1 when it is no key. */
int composeKey(const QString &key);

} // namespace MidiTokenizer

#endif // MIDITOKENIZER_H
