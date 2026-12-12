#ifndef ORPHEUSGENERATOR_H
#define ORPHEUSGENERATOR_H

/*
 * MidiCreator (issue #16): the Orpheus Music
 * Transformer running in the editor on ONNX Runtime's CPU provider - no Python,
 * no server. The model folder holds orpheus.onnx (built from the original
 * checkpoint by export_orpheus_gqa.py: GroupQueryAttention with the rotary
 * embedding inside, a key/value cache buffer per layer that the model updates
 * in place, usually 4-bit weights and a float16 cache) and orpheus.json.
 *
 * generate() is the Space's continuation (x-transformers' generate: top-p on
 * the raw logits, then temperature; the end token stops a variant). infill() is
 * inpainting the way the author does it: the known tokens go in as they are,
 * the masked ones (e.g. the pitches of one instrument) are drawn from the model
 * given everything before them, restricted to a range. A batch of variants
 * shares one prefill of the prompt.
 *
 * Not thread-affine: OrpheusBackend runs it in a worker thread. Built only
 * with ONNX Runtime (MIDIEDITOR_NATIVE_GENERATOR); otherwise load() says so.
 */

#include "../UiText.h"

#include <QString>
#include <QVector>

#include <functional>
#include <memory>
#include <vector>

namespace OrtShared {
class Interrupt;
}

class OrpheusGenerator {
public:
    OrpheusGenerator();
    ~OrpheusGenerator();

    static bool available();
    /** A folder with orpheus.onnx? */
    static bool isModelFolder(const QString &dir);

    /** The stop request of the job that uses the generator next (its thread
     *  sets it before load()): load(), generate() and infill() ask it between
     *  their steps - before the cache is made and before the prompt is read,
     *  too - and end with "Cancelled."; it also ends a model run in flight.
     *  Without one nothing but \a progress stops a run. */
    void setInterrupt(std::shared_ptr<OrtShared::Interrupt> stop);

    /** Loads the model (a second or two); a no-op when \a dir is loaded on the
     *  same device. \a gpu: on the graphics card through CUDA (NativeDevice
     *  checked it) - when that fails it runs on the processor and deviceNote()
     *  says why. The model loaded before is released first. A model that fell
     *  back to the processor is loaded again - the card tried once more - when
     *  \a deviceCheck (NativeDevice::checkSerial()) differs from the one it was
     *  loaded with. */
    bool load(const QString &dir, UiText *error, bool gpu = false, int deviceCheck = 0);
    QString loadedFolder() const;
    bool usesGpu() const;
    UiText deviceNote() const;

    /** The prompt window on the processor: longer prompts keep the start
     *  token and their last kWindow - 1 tokens (the cache of ten variants grows
     *  with it, and so does every step). On the graphics card the Space's
     *  window (kGpuWindow = 6656 tokens: about 5 GB of cache for ten variants).
     *  generate() keeps a session on the processor to kWindow whatever
     *  Settings::window says. */
    static constexpr int kWindow = 2048;
    static constexpr int kGpuWindow = 6656;

    struct Settings {
        int tokens = 512;          ///< new tokens per variant (generate)
        int batch = 10;            ///< variants
        float temperature = 0.9f;
        float topP = 0.96f;        ///< >= 1: top-k of 10 % of the vocabulary, as x-transformers does
        quint32 seed = 0;
        int window = kWindow;      ///< prompt tokens the model reads (generate)
        /** The plain loop: every variant reads the prompt itself instead of
         *  getting a copy of the first one's cache. Slower, the same result -
         *  what the tests hold the usual way against. */
        bool reference = false;
        /** generate(): a variant stops once its time tokens - the time since
         *  the prompt's last chord, in 16 ms steps - reach this many, with the
         *  time token that does it as its last token: it has the music its
         *  caller needs. 0 = never (the run is exactly the one without it). */
        int stopAfterSteps = 0;
    };

    /** Continues \a prime (kStart first); the NEW tokens of every variant, up
     *  to (not including) its end token. \a progress gets the tokens done and
     *  returns false to cancel. A variant that passes Settings::stopAfterSteps
     *  ends there like one that wrote its end token (drawn for as before, so
     *  the others do not change); \a progress then gets the larger of the
     *  tokens done and the slowest variant's share of the way, in tokens. With
     *  a stop, a cache that does not fit for all of \a settings' tokens is
     *  reserved for fewer instead of failing the run. */
    QVector<QVector<int>> generate(const QVector<int> &prime, const Settings &settings,
                                   const std::function<bool(int, int)> &progress, UiText *error);

    struct Masked {
        int index = 0;  ///< position in the sequence
        int first = 0;  ///< allowed tokens first..last
        int last = 0;
    };
    /** \a tokens with the \a masked positions drawn anew (left to right, each
     *  given everything before it, never repeating an instrument-and-pitch
     *  token of its chord); every variant's whole sequence. Tokens behind the
     *  last masked one are not needed and stay as they are. */
    QVector<QVector<int>> infill(const QVector<int> &tokens, const QVector<Masked> &masked, const Settings &settings,
                                 const std::function<bool(int, int)> &progress, UiText *error);

    // ---- pure helpers (unit-tested) ------------------------------------------
    /** x-transformers' top_p on raw logits, then softmax(logits / temperature)
     *  over what is left; only the tokens in \a allowed (all when empty). A
     *  draw \a u in [0, 1) picks the token. */
    static int sample(const float *logits, int vocab, float temperature, float topP, double u,
                      const std::vector<int> &allowed = {});
    /** The Space's prompt cut: kStart + the last \a window - 1 tokens. */
    static QVector<int> windowed(const QVector<int> &prime, int window = kWindow);
    /** infill()'s choice at \a pos of \a sequence: the tokens \a first..\a last
     *  without any instrument-and-pitch token of the same chord - the ones
     *  before \a pos and the known ones after it. Positions marked in
     *  \a pending are drawn later and are left out (each of them avoids this
     *  one in turn). */
    static std::vector<int> allowedTokens(const QVector<int> &sequence, int pos, int first, int last,
                                          const std::vector<char> &pending = {});
    /** Following a variant's time: \a elapsed (16 ms steps since the prompt)
     *  after one more \a token - a time token adds its steps, others nothing.
     *  True when this token takes it to \a stopAfterSteps or past it (once;
     *  0 = never). */
    static bool passesStop(int token, qint64 *elapsed, int stopAfterSteps);

private:
    struct Private;
    std::unique_ptr<Private> d;
};

#endif // ORPHEUSGENERATOR_H
