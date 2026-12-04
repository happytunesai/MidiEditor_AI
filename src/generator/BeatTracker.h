#ifndef BEATTRACKER_H
#define BEATTRACKER_H

/*
 * Audio transcription: beat-this (JKU Linz, MIT) -
 * the beat and downbeat tracker MuScriptor uses - running in the editor on
 * ONNX Runtime. The model folder holds the export made by
 * MidiGenerators/native/tools/export_beat_this.py:
 *   beat_frontend.onnx - 22.05 kHz audio to log-mel frames (50 per second),
 *   beat_model.onnx    - frames to beat and downbeat logits,
 *   beat_this.json.
 *
 * track() is the original's loop: the spectrogram of the whole recording, read
 * by the model in chunks of 30 s that overlap by a few frames (the earlier
 * chunk wins where they do), and the peaks of the logits as beat times
 * (BeatGrid::pickPeaks). What the beats mean - tempo, bars - is BeatGrid's.
 *
 * Not thread-affine: TranscribeService runs it in its worker thread. Built
 * only with ONNX Runtime (MIDIEDITOR_NATIVE_GENERATOR).
 */

#include "../UiText.h"

#include <QString>

#include <cstddef>
#include <functional>
#include <memory>
#include <vector>

namespace OrtShared {
class Interrupt;
}

class BeatTracker {
public:
    BeatTracker();
    ~BeatTracker();

    static bool available();
    /** A folder with beat_frontend.onnx, beat_model.onnx and beat_this.json? */
    static bool isModelFolder(const QString &dir);

    /** The stop request of the job that uses the tracker (set before load(),
     *  from the thread that calls it): load() and track() ask it between
     *  their steps and end with "Cancelled.", and it ends a model run in
     *  flight - a chunk is 30 s of audio. Without one, track()'s
     *  \a keepGoing alone stops the work. */
    void setInterrupt(std::shared_ptr<OrtShared::Interrupt> stop);

    /** \a gpu: the model on the graphics card through CUDA - when that fails
     *  it runs on the processor and deviceNote() says why. */
    bool load(const QString &dir, UiText *error, bool gpu = false);
    void unload();
    bool usesGpu() const;
    UiText deviceNote() const;

    static constexpr int kSampleRate = 22050;

    /** \a samples: the whole recording, 22.05 kHz mono. Beat and downbeat
     *  times in seconds. \a keepGoing is asked after every chunk (share done,
     *  0..1) and stops the work by returning false. When the model fails on
     *  the graphics card while it runs, it is loaded on the processor and runs
     *  once more there (deviceNote() says so). */
    bool track(const std::vector<float> &samples, std::vector<double> *beats, std::vector<double> *downbeats,
               const std::function<bool(double)> &keepGoing, UiText *error);

    // ---- pure helpers (unit-tested) ------------------------------------------
    /** \a samples with \a pad samples mirrored at each end (the edge sample
     *  itself not repeated), as torch.stft(center=True) pads. */
    static std::vector<float> reflectPadded(const std::vector<float> &samples, int pad);
    /** \a count samples from position \a first of \a samples (it may be
     *  negative), with the positions before the start and after the end
     *  mirrored as reflectPadded() mirrors them: the part of the padded
     *  signal one run of frames reads, without the padded copy of it all. */
    static std::vector<float> mirroredWindow(const std::vector<float> &samples, std::ptrdiff_t first,
                                             std::ptrdiff_t count);
    /** The chunks' logits put back together: every chunk's inner part (its
     *  border frames dropped) at its place, an earlier chunk winning over a
     *  later one. \a chunks[i] = the logits of BeatGrid::splitPiece()[i]. */
    static std::vector<float> aggregate(const std::vector<std::vector<float>> &chunks, int frames, int chunk = 1500,
                                        int border = 6);
    /** Empty when the numbers of a beat_this.json can drive track(), else what
     *  is wrong (a hop of 0 divides by zero, a chunk no longer than its two
     *  borders never moves on). */
    static UiText configError(int nFft, int hop, int mels, int fps, int chunk, int border);

private:
    /** One attempt of track(); \a modelFailed: a run of the model failed (not
     *  a cancel, not a shape the export should not give). */
    bool trackOnce(const std::vector<float> &samples, std::vector<double> *beats, std::vector<double> *downbeats,
                   const std::function<bool(double)> &keepGoing, UiText *error, bool *modelFailed);

    struct Private;
    std::unique_ptr<Private> d;
};

#endif // BEATTRACKER_H
