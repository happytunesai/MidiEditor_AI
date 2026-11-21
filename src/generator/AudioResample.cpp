#include "AudioResample.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <numeric>

namespace AudioResample {

namespace {

constexpr int kZeros = 24;
constexpr double kRolloff = 0.945;

/** One output phase's filter: the taps that are not (numerically) zero. */
struct Kernel {
    std::vector<float> taps;
    int first = 0;  ///< index of taps[0] in the full window
};

} // namespace

std::vector<float> resample(const std::vector<float> &input, int oldRate, int newRate,
                            const std::function<bool(double)> &keepGoing) {
    if (oldRate <= 0 || newRate <= 0) return {};
    const int g = std::gcd(oldRate, newRate);
    const int oldSr = oldRate / g;
    const int newSr = newRate / g;
    if (oldSr == newSr || input.empty()) return input;

    // The kernels, in float32 like the original: y[j] = sum_i x[i] sinc(...) with a
    // cos^2 window, one per output phase, each scaled to keep a constant signal.
    const double sr = double(std::min(newSr, oldSr)) * kRolloff;
    const int width = int(std::ceil(double(kZeros) * oldSr / sr));
    const int span = 2 * width + oldSr;
    const float srF = float(sr);
    const float pi = float(3.141592653589793);
    std::vector<Kernel> kernels(static_cast<size_t>(newSr));
    std::vector<float> full(static_cast<size_t>(span));
    for (int i = 0; i < newSr; ++i) {
        const float phase = float(-double(i) / double(newSr));
        double sum = 0.0;
        for (int k = 0; k < span; ++k) {
            float t = (phase + float(k - width) / float(oldSr)) * srF;
            t = std::min(std::max(t, float(-kZeros)), float(kZeros));
            t *= pi;
            const float c = std::cos(t / float(kZeros) / 2.0f);
            const float window = c * c;
            const float s = t == 0.0f ? 1.0f : std::sin(t) / t;
            full[size_t(k)] = s * window;
            sum += double(full[size_t(k)]);
        }
        const float norm = float(sum);
        int first = 0;
        int last = span - 1;
        for (float &v : full) v /= norm;
        while (first < last && std::fabs(full[size_t(first)]) < 1e-12f) ++first;
        while (last > first && std::fabs(full[size_t(last)]) < 1e-12f) --last;
        kernels[size_t(i)].first = first;
        kernels[size_t(i)].taps.assign(full.begin() + first, full.begin() + last + 1);
    }

    // The original pads by repeating the edge samples (width before, width + oldSr
    // after), filters with a stride of oldSr and keeps floor(newSr * n / oldSr).
    const std::ptrdiff_t n = std::ptrdiff_t(input.size());
    const std::ptrdiff_t outLen =
        std::ptrdiff_t(std::floor(float(double(newSr) * double(n) / double(oldSr))));
    std::vector<float> out(static_cast<size_t>(std::max<std::ptrdiff_t>(0, outLen)));
    const float *x = input.data();
    for (std::ptrdiff_t j = 0; j < outLen; ++j) {
        if (keepGoing && (j & 0x3FFFF) == 0 && !keepGoing(double(j) / double(outLen))) return {};
        const Kernel &kernel = kernels[size_t(j % newSr)];
        const std::ptrdiff_t start = (j / newSr) * oldSr - width + kernel.first;  // in the input
        const std::ptrdiff_t taps = std::ptrdiff_t(kernel.taps.size());
        const float *w = kernel.taps.data();
        double acc = 0.0;
        if (start >= 0 && start + taps <= n) {
            // Four sums side by side: one sum alone makes every tap wait for the addition
            // before it (the compiler may not reorder a floating-point sum), and a kernel
            // has 150 to 600 taps. The products are the same; only the order they are
            // added in differs, far below a float's last digit.
            const float *p = x + start;
            double a0 = 0.0, a1 = 0.0, a2 = 0.0, a3 = 0.0;
            std::ptrdiff_t k = 0;
            for (; k + 4 <= taps; k += 4) {
                a0 += double(p[k]) * double(w[k]);
                a1 += double(p[k + 1]) * double(w[k + 1]);
                a2 += double(p[k + 2]) * double(w[k + 2]);
                a3 += double(p[k + 3]) * double(w[k + 3]);
            }
            for (; k < taps; ++k) a0 += double(p[k]) * double(w[k]);
            acc = (a0 + a1) + (a2 + a3);
        } else {
            for (std::ptrdiff_t k = 0; k < taps; ++k) {
                const std::ptrdiff_t at = std::min(std::max<std::ptrdiff_t>(start + k, 0), n - 1);
                acc += double(x[at]) * double(w[k]);
            }
        }
        out[size_t(j)] = float(acc);
    }
    return out;
}

std::vector<float> toMono(const std::vector<float> &interleaved, int channels) {
    if (channels <= 1) return interleaved;
    std::vector<float> mono(interleaved.size() / size_t(channels));
    for (size_t i = 0; i < mono.size(); ++i) {
        float sum = 0.0f;
        for (int c = 0; c < channels; ++c) sum += interleaved[i * size_t(channels) + size_t(c)];
        mono[i] = sum / float(channels);
    }
    return mono;
}

} // namespace AudioResample
