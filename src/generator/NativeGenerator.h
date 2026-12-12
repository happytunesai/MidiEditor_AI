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
#include "../UiText.h"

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
     *  steps and end with "Cancelled." (UiErrorKind::Cancelled), and it ends a
     *  model run in flight.
     *  Without one nothing but generate()'s \a progress stops a run. */
    void setInterrupt(std::shared_ptr<OrtShared::Interrupt> stop);

    /** Loads the two models (about a second); a no-op when \a dir is loaded on
     *  the same device. \a gpu: through CUDA (NativeDevice checked it); when
     *  that fails the processor, and deviceNote() says why. The model loaded
     *  before is released first, so the two never share the memory. A model
     *  that fell back to the processor is loaded again - the card tried once
     *  more - when \a deviceCheck (NativeDevice::checkSerial()) differs from
     *  the one it was loaded with. */
    bool load(const QString &dir, UiText *error, bool gpu = false, int deviceCheck = 0);
    QString loadedFolder() const;
    /** The loaded model runs on the graphics card. */
    bool usesGpu() const;
    UiText deviceNote() const;

    /** Where a variant may stop: once one of its events starts \a sixteenths
     *  after \a from, it has the music its caller needs, and its rows end with
     *  that event. Sixteenths are the tokens' own unit (time1 counts quarter
     *  notes, time2 the sixteenth within one; detokenize() writes 30 ticks of
     *  480 per quarter for each). */
    struct Stop {
        int sixteenths = 0;  ///< 0 = never: every variant writes until Settings::events
        /** Where they count from, in sixteenths of the prompt's time (its
         *  start = 0) - the prompt's end for a continuation. Below 0: from the
         *  first pitched note (a note not on channel 9) a variant writes, from
         *  its start while it has none - a compose run's count-in is not part
         *  of the music asked for (SongPlan::entryTick). */
        qint64 from = -1;
        bool active() const { return sixteenths > 0; }
    };
    /** A variant's time as detokenize() reads its rows. */
    struct Clock {
        qint64 quarters = 0;      ///< time1 summed up
        qint64 at = 0;            ///< the last event, in sixteenths
        qint64 firstPitched = -1; ///< the variant's first pitched note, in sixteenths (-1 = none yet)
        bool passed = false;      ///< the stop was passed (stays so)
    };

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
        /** Inactive (the default): the run is exactly the one without it. */
        Stop stop;
    };
    /** Continues \a prompt; returns the NEW rows of every variant. \a progress
     *  gets the events done so far and returns false to cancel. The variants
     *  share one reading of the prompt; on the graphics card the model's cache
     *  stays in the card's memory from step to step.
     *  With an active Settings::stop a variant's rows end with the event that
     *  passed it, and the run ends once every variant has passed it or has
     *  written an end token; \a progress then gets the larger of the events
     *  done and the slowest variant's share of the way, in events. Every
     *  variant's rows are the start of what the same run without the stop
     *  gives: nothing is drawn or computed differently. */
    QVector<MidiTokenizer::Rows> generate(const MidiTokenizer::Rows &prompt, const Settings &settings,
                                          const std::function<bool(int)> &progress, UiText *error);

    // ---- pure helpers (unit-tested) ------------------------------------------
    /** The stop for \a quarters quarter notes of new music (0 or less: none),
     *  counted from \a fromQuarter quarter notes into the prompt (below 0: from
     *  the first pitched note a variant writes). */
    static Stop stopAfter(double quarters, double fromQuarter = -1.0);
    /** A clock that has read \a prompt (its notes are not the variant's: they
     *  leave Clock::firstPitched as it is). */
    static Clock clockAfter(const MidiTokenizer::Rows &prompt);
    /** \a clock after one more row of a variant; true when that row is the one
     *  that passes \a stop (once - Clock::passed stays). Rows detokenize()
     *  skips (end, padding, a parameter out of range) change nothing. */
    static bool advance(Clock &clock, const MidiTokenizer::Row &row, const Stop &stop);
    /** How far \a clock is on its way to \a stop, 0..1 (0 for an inactive one). */
    static double share(const Clock &clock, const Stop &stop);

private:
    struct Private;
    std::unique_ptr<Private> d;
};

#endif // NATIVEGENERATOR_H
