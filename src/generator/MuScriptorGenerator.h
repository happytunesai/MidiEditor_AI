#ifndef MUSCRIPTORGENERATOR_H
#define MUSCRIPTORGENERATOR_H

/*
 * Audio transcription: MuScriptor (Kyutai x Mirelo)
 * running in the editor on ONNX Runtime - no Python, no server. The model
 * folder holds the export made by MidiGenerators/native/tools/
 * export_muscriptor.py from the original weights:
 *   frontend.onnx - 5 s of 16 kHz audio to the conditioning prefix (the
 *                   log-mel frames through the model's projection, then the
 *                   data-set row and the instrument rows),
 *   decoder.onnx  - the transformer (GroupQueryAttention, one key/value cache
 *                   buffer per layer that it updates in place),
 *   muscriptor.json.
 *
 * transcribe() is the original's loop: 5 s chunks strictly in order, greedy;
 * the notes still sounding at a chunk's end are forced as the next chunk's
 * opening tokens ("prelude forcing"), so one state machine
 * (MuScriptorTokens::OpenNoteTracker) serves both the decoding and the forcing.
 * The front end always runs on the processor; while the graphics card writes
 * a chunk, it already prepares the next one.
 *
 * Not thread-affine: TranscribeService runs it in a worker thread. Built only
 * with ONNX Runtime (MIDIEDITOR_NATIVE_GENERATOR); otherwise load() says so.
 */

#include "MuScriptorTokens.h"
#include "../UiText.h"

#include <QList>
#include <QString>
#include <QStringList>

#include <cstddef>
#include <functional>
#include <memory>
#include <vector>

namespace OrtShared {
class Interrupt;
}

class MuScriptorGenerator {
public:
    MuScriptorGenerator();
    ~MuScriptorGenerator();

    static bool available();
    /** A folder with frontend.onnx, decoder.onnx and muscriptor.json? */
    static bool isModelFolder(const QString &dir);

    /** The stop request of the job that uses the generator next (set before
     *  load(), from the thread that calls it): load() and transcribe() ask it
     *  between their steps and on every token and end with "Cancelled.", and
     *  it ends a model run in flight. Without one, transcribe()'s \a progress
     *  alone stops a run. */
    void setInterrupt(std::shared_ptr<OrtShared::Interrupt> stop);

    /** Loads the model with its key/value cache; a no-op when \a dir is loaded
     *  on the same device. \a gpu: the transformer on the graphics card through
     *  CUDA - when that fails, or the card has no room left for the cache, it
     *  runs on the processor and deviceNote() says why. */
    bool load(const QString &dir, UiText *error, bool gpu = false);
    void unload();
    QString loadedFolder() const;
    bool usesGpu() const;
    UiText deviceNote() const;
    /** "small", "medium", "large" - as the export recorded it. */
    QString modelSize() const;

    static constexpr int kSampleRate = 16000;

    struct Progress {
        int chunk = 0;    ///< chunks done
        int chunks = 0;
        int notes = 0;    ///< notes finished so far
        int tokens = 0;   ///< tokens the model wrote so far
    };

    struct Result {
        QList<MuScriptorTokens::Note> notes;
        int chunks = 0;
        int tokens = 0;
        int unfinishedChunks = 0;  ///< chunks the model did not end within its token limit
        /** Chunks whose model output was not a number (an overflow in the
         *  model, or audio that was): ended at once, without notes, instead of
         *  writing padding up to the token limit. */
        int invalidChunks = 0;
    };

    /** \a samples: the whole recording, 16 kHz mono. \a instruments: ids of
     *  MuScriptorTokens::instruments() - empty lets the model decide; a list
     *  is a hard limit (no other instrument can come out; names the model
     *  does not know are left out, a list of only such names is an error).
     *  \a progress is called before and after every chunk, before the chunk's
     *  first run of the transformer and several times a second while it
     *  writes (by the clock, so a cancel is noticed as soon on a slow device
     *  as on a fast one), and returns false to cancel.
     *  \a leadSilence: the recording is read as if this many samples of
     *  silence stood in front of it, so its chunks are cut elsewhere - the
     *  notes' times count from the start of that silence. (Asked for here
     *  instead of with a longer copy of \a samples: a reading of an hour of
     *  audio would copy 230 MB for it.) */
    Result transcribe(const std::vector<float> &samples, const QStringList &instruments,
                      const std::function<bool(const Progress &)> &progress, UiText *error, size_t leadSilence = 0);

    // ---- pure helpers (unit-tested) ------------------------------------------
    /** The rows of the class table for a chunk: the data-set row, then one per
     *  instrument group or the "none given" row. */
    static std::vector<qint64> conditioningRows(const QList<int> &groups, int datasetNullRow, int instrumentRowOffset,
                                                int instrumentNullRow);
    /** The best token that is not forbidden; logits that are not a number are
     *  passed over. None left (everything forbidden, or every allowed logit not
     *  a number): the end of the chunk - and \a invalid, when given, says
     *  whether it was for lack of a number. */
    static int pick(const float *logits, int vocab, const std::vector<char> &forbidden, bool *invalid = nullptr);
    /** How many 5 s chunks \a samples make. */
    static int chunkCount(qint64 samples, int chunkSamples);
    /** \a chunk (its size is a chunk's length) filled with chunk \a index of
     *  \a samples behind \a leadSilence samples of silence; whatever lies
     *  before the recording's start or after its end is silence, and so is a
     *  sample that is not a finite number. */
    static void fillChunk(const std::vector<float> &samples, size_t leadSilence, int index, std::vector<float> *chunk);
    /** Empty when the numbers of a muscriptor.json can drive the loop, else
     *  what is wrong: \a chunkSamples of audio per chunk, \a frames rows of
     *  mel frames the front end makes of them, \a maxTokens per chunk and
     *  \a maxLen positions of context. */
    static UiText configError(int chunkSamples, int frames, int maxTokens, int maxLen);

private:
    struct Private;
    std::unique_ptr<Private> d;
};

#endif // MUSCRIPTORGENERATOR_H
