#ifndef AUDIORESAMPLE_H
#define AUDIORESAMPLE_H

/*
 * Experimental audio transcription (playground): sample-rate conversion the way
 * MuScriptor's own loader does it (utils/resample.py, julius' ResampleFrac by
 * A. Defossez, MIT): a windowed-sinc filter with 24 zero crossings, cut at
 * 94.5 % of the lower Nyquist frequency, one kernel per output phase. The model
 * was trained on audio prepared this way; golden files from the Python code
 * keep the port honest (tests/golden/muscriptor/resample.json).
 *
 * Pure (no Qt).
 */

#include <functional>
#include <vector>

namespace AudioResample {

/** \a input at \a oldRate as \a newRate; floor(newRate * n / oldRate) samples.
 *  \a keepGoing (optional) is asked now and then with the share done (0..1)
 *  and stops the work by returning false - the result is then empty. */
std::vector<float> resample(const std::vector<float> &input, int oldRate, int newRate,
                            const std::function<bool(double)> &keepGoing = {});

/** Interleaved frames to one channel: the mean of the channels. */
std::vector<float> toMono(const std::vector<float> &interleaved, int channels);

} // namespace AudioResample

#endif // AUDIORESAMPLE_H
