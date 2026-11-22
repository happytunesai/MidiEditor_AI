#ifndef NATIVEGENERATOR_H
#define NATIVEGENERATOR_H

/*
 * MidiCreator (issue #16): midi-composer running in
 * the editor - its ONNX export (model_base.onnx, a 12-layer transformer with a
 * key/value cache, and model_token.onnx for the up to 8 tokens of an event) on
 * ONNX Runtime's CPU provider. The generation loop of the Space's app_onnx.py:
 * masks per event type, temperature, top-p, top-k, a batch of variants.
 * No Python, no server; the model folder holds the two .onnx files (a 4-bit
 * block-wise quantised copy is as good as the original at a fifth of the size).
 *
 * Not thread-affine: NativeBackend runs it in a worker thread. Built only with
 * ONNX Runtime (MIDIEDITOR_NATIVE_GENERATOR); otherwise load() says so.
 */

#include "MidiTokenizer.h"

#include <QString>
#include <QVector>

#include <functional>
#include <memory>

namespace OrtShared {
class Interrupt;
}

class NativeGenerator {
public:
    NativeGenerator();
    ~NativeGenerator();

    /** True when the editor was built with ONNX Runtime. */
    static bool available();
    /** A folder with model_base.onnx and model_token.onnx? */
    static bool isModelFolder(const QString &dir);

    /** The stop request of the job that uses the generator next (its thread
     *  sets it before load()): load() and generate() ask it between their
     *  steps and end with "Cancelled.", and it ends a model run in flight.
     *  Without one nothing but generate()'s \a progress stops a run. */
    void setInterrupt(std::shared_ptr<OrtShared::Interrupt> stop);

    /** Loads the two models (about a second); a no-op when \a dir is loaded on
     *  the same device. \a gpu: through CUDA (NativeDevice checked it); when
     *  that fails the processor, and deviceNote() says why. */
    bool load(const QString &dir, QString *error, bool gpu = false);
    QString loadedFolder() const;
    /** The loaded model runs on the graphics card. */
    bool usesGpu() const;
    QString deviceNote() const;

    struct Settings {
        int events = 256;          ///< new events per variant
        int batch = 8;             ///< variants
        float temperature = 1.0f;
        float topP = 0.95f;
        int topK = 20;
        quint32 seed = 0;
        bool allowControllers = false;
        bool allowPatchChange = true;
        QVector<int> disabledChannels;  ///< channels the model may not use
        /** The plain loop: every variant reads the prompt itself, and nothing
         *  stays on the graphics card between two runs. Slower, the same
         *  variants - what the tests hold the usual way against. */
        bool reference = false;
    };
    /** Continues \a prompt; returns the NEW rows of every variant. \a progress
     *  gets the events done so far and returns false to cancel. The variants
     *  share one reading of the prompt; on the graphics card the model's cache
     *  stays in the card's memory from step to step. */
    QVector<MidiTokenizer::Rows> generate(const MidiTokenizer::Rows &prompt, const Settings &settings,
                                          const std::function<bool(int)> &progress, QString *error);

private:
    struct Private;
    std::unique_ptr<Private> d;
};

#endif // NATIVEGENERATOR_H
