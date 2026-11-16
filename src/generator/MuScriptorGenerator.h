#ifndef MUSCRIPTORGENERATOR_H
#define MUSCRIPTORGENERATOR_H

/*
 * Experimental audio transcription (playground): MuScriptor (Kyutai x Mirelo)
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
 *
 * Not thread-affine: TranscribeService runs it in a worker thread. Built only
 * with ONNX Runtime (MIDIEDITOR_NATIVE_GENERATOR); otherwise load() says so.
 */

#include "MuScriptorTokens.h"

#include <QList>
#include <QString>
#include <QStringList>

#include <functional>
#include <memory>
#include <vector>

class MuScriptorGenerator {
public:
    MuScriptorGenerator();
    ~MuScriptorGenerator();

    static bool available();
    /** A folder with frontend.onnx, decoder.onnx and muscriptor.json? */
    static bool isModelFolder(const QString &dir);

    /** Loads the model; a no-op when \a dir is loaded on the same device.
     *  \a gpu: the transformer on the graphics card through CUDA - when that
     *  fails it runs on the processor and deviceNote() says why. */
    bool load(const QString &dir, QString *error, bool gpu = false);
    void unload();
    QString loadedFolder() const;
    bool usesGpu() const;
    QString deviceNote() const;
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
    };

    /** \a samples: the whole recording, 16 kHz mono. \a instruments: ids of
     *  MuScriptorTokens::instruments() - empty lets the model decide; a list
     *  is a hard limit (no other instrument can come out; names the model
     *  does not know are left out, a list of only such names is an error).
     *  \a progress is called before and after every chunk and now and then
     *  inside one, and returns false to cancel. */
    Result transcribe(const std::vector<float> &samples, const QStringList &instruments,
                      const std::function<bool(const Progress &)> &progress, QString *error);

    // ---- pure helpers (unit-tested) ------------------------------------------
    /** The rows of the class table for a chunk: the data-set row, then one per
     *  instrument group or the "none given" row. */
    static std::vector<qint64> conditioningRows(const QList<int> &groups, int datasetNullRow, int instrumentRowOffset,
                                                int instrumentNullRow);
    /** The best token that is not forbidden. */
    static int pick(const float *logits, int vocab, const std::vector<char> &forbidden);
    /** How many 5 s chunks \a samples make. */
    static int chunkCount(qint64 samples, int chunkSamples);

private:
    struct Private;
    std::unique_ptr<Private> d;
};

#endif // MUSCRIPTORGENERATOR_H
