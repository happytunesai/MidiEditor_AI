#include "BeatTracker.h"

#include "GeneratorLog.h"
#include "NativeRuntime.h"
#include "OrtShared.h"

#include "BeatGrid.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>

#include <algorithm>
#include <cstring>
#include <string>

#ifdef MIDIEDITOR_NATIVE_GENERATOR
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <onnxruntime_cxx_api.h>
#endif

namespace {

QString frontendPath(const QString &dir) {
    return QDir(dir).filePath(QStringLiteral("beat_frontend.onnx"));
}

QString modelPath(const QString &dir) {
    return QDir(dir).filePath(QStringLiteral("beat_model.onnx"));
}

QString configPath(const QString &dir) {
    return QDir(dir).filePath(QStringLiteral("beat_this.json"));
}

} // namespace

std::vector<float> BeatTracker::reflectPadded(const std::vector<float> &samples, int pad) {
    const std::ptrdiff_t n = std::ptrdiff_t(samples.size());
    if (pad <= 0 || n <= pad) return samples;   // too short to mirror: the caller refuses such audio
    std::vector<float> out(size_t(n + 2 * pad));
    for (std::ptrdiff_t i = 0; i < pad; ++i) out[size_t(i)] = samples[size_t(pad - i)];
    std::copy(samples.begin(), samples.end(), out.begin() + pad);
    for (std::ptrdiff_t i = 0; i < pad; ++i) out[size_t(pad + n + i)] = samples[size_t(n - 2 - i)];
    return out;
}

std::vector<float> BeatTracker::mirroredWindow(const std::vector<float> &samples, std::ptrdiff_t first,
                                               std::ptrdiff_t count) {
    const std::ptrdiff_t n = std::ptrdiff_t(samples.size());
    std::vector<float> out(size_t(std::max<std::ptrdiff_t>(0, count)), 0.0f);
    if (n == 0) return out;
    for (std::ptrdiff_t i = 0; i < count; ++i) {
        std::ptrdiff_t at = first + i;
        if (at < 0) at = -at;                        // the edge sample is the mirror, not repeated
        else if (at >= n) at = 2 * (n - 1) - at;
        // (further out than the recording is long there is nothing to mirror: its edge)
        out[size_t(i)] = samples[size_t(std::min(std::max<std::ptrdiff_t>(at, 0), n - 1))];
    }
    return out;
}

std::vector<float> BeatTracker::aggregate(const std::vector<std::vector<float>> &chunks, int frames, int chunk,
                                          int border) {
    std::vector<float> piece(size_t(std::max(0, frames)), -1000.0f);
    const std::vector<BeatGrid::Chunk> plan = BeatGrid::splitPiece(frames, chunk, border);
    // in reverse order, so an earlier chunk's frames overwrite a later one's
    for (int i = int(std::min(plan.size(), chunks.size())) - 1; i >= 0; --i) {
        const std::vector<float> &pred = chunks[size_t(i)];
        const int inner = int(pred.size()) - 2 * border;
        for (int k = 0; k < inner; ++k) {
            const int at = plan[size_t(i)].start + border + k;
            if (at >= 0 && at < frames) piece[size_t(at)] = pred[size_t(border + k)];
        }
    }
    return piece;
}

UiText BeatTracker::configError(int nFft, int hop, int mels, int fps, int chunk, int border) {
    // the entries' names are the file's keys and stay as they are
    //: why a beat tracker's beat_this.json is refused - quoted after a colon; %1 an entry of that file
    const UiText positive = UiText::translate("BeatTracker", "%1 must be a positive number");
    if (hop <= 0) return positive.arg(QStringLiteral("hop"));
    if (nFft < hop) {
        //: why a beat tracker's beat_this.json is refused - quoted after a colon; %1 an entry of that file (the hop: the entry hop)
        return UiText::translate("BeatTracker", "%1 must be at least the hop").arg(QStringLiteral("n_fft"));
    }
    if (mels <= 0) return positive.arg(QStringLiteral("mels"));
    if (fps <= 0) return positive.arg(QStringLiteral("fps"));
    if (border < 0) {
        //: why a beat tracker's beat_this.json is refused - quoted after a colon; %1 an entry of that file
        return UiText::translate("BeatTracker", "%1 must not be negative").arg(QStringLiteral("border_frames"));
    }
    if (qint64(chunk) <= 2 * qint64(border)) {
        //: why a beat tracker's beat_this.json is refused - quoted after a colon; %1 an entry of that file
        return UiText::translate("BeatTracker", "%1 must be longer than its two borders").arg(QStringLiteral("chunk_frames"));
    }
    return UiText();
}

#ifdef MIDIEDITOR_NATIVE_GENERATOR

struct BeatTracker::Private {
    std::unique_ptr<Ort::Session> frontend;
    std::unique_ptr<Ort::Session> model;
    // never null: a tracker nobody gave one to has its own, which is never asked to stop
    std::shared_ptr<OrtShared::Interrupt> stop = std::make_shared<OrtShared::Interrupt>();
    QString folder;
    UiText deviceNote;
    bool wantedGpu = false;
    bool cuda = false;
    int nFft = 1024;
    int hop = 441;
    int mels = 128;
    int fps = 50;
    int chunk = 1500;
    int border = 6;
};

#else

struct BeatTracker::Private {
    QString folder;
    UiText deviceNote;
    std::shared_ptr<OrtShared::Interrupt> stop = std::make_shared<OrtShared::Interrupt>();
};

#endif

BeatTracker::BeatTracker() : d(new Private) {}

BeatTracker::~BeatTracker() {
    unload();
}

void BeatTracker::setInterrupt(std::shared_ptr<OrtShared::Interrupt> stop) {
    d->stop = stop ? std::move(stop) : std::make_shared<OrtShared::Interrupt>();
}

bool BeatTracker::available() {
#ifdef MIDIEDITOR_NATIVE_GENERATOR
    return true;
#else
    return false;
#endif
}

bool BeatTracker::isModelFolder(const QString &dir) {
    return !dir.trimmed().isEmpty() && QFileInfo(frontendPath(dir)).isFile() && QFileInfo(modelPath(dir)).isFile()
           && QFileInfo(configPath(dir)).isFile();
}

bool BeatTracker::usesGpu() const {
#ifdef MIDIEDITOR_NATIVE_GENERATOR
    return d->model && d->cuda;
#else
    return false;
#endif
}

UiText BeatTracker::deviceNote() const {
    return d->deviceNote;
}

void BeatTracker::unload() {
#ifdef MIDIEDITOR_NATIVE_GENERATOR
    d->model.reset();
    d->frontend.reset();
#endif
    d->folder.clear();
}

bool BeatTracker::load(const QString &dir, UiText *error, bool gpu) {
#ifdef MIDIEDITOR_NATIVE_GENERATOR
    const QString folder = QDir(dir).absolutePath();
    if (d->model && d->folder == folder && d->wantedGpu == gpu) return true;
    if (!isModelFolder(folder)) {
        *error = UiText::translate("BeatTracker", "No beat tracker in \"%1\" (it needs beat_frontend.onnx, "
                                                  "beat_model.onnx and beat_this.json).").arg(dir);
        return false;
    }
    // Making a session cannot be stopped, and the first use of the runtime checks
    // its files before: a cancel is asked for before each of them.
    const auto cancelled = [this, error]() {
        if (!d->stop->requested()) return false;
        *error = OrtShared::cancelledError();
        return true;
    };
    if (cancelled()) return false;
    // the runtime is fetched on demand (NativeRuntime): without it there is nothing to load with
    Ort::Env *env = OrtShared::env(error);
    if (!env) return false;
    if (cancelled()) return false;
    QFile configFile(configPath(folder));
    const QJsonObject cfg = configFile.open(QIODevice::ReadOnly) ? QJsonDocument::fromJson(configFile.readAll()).object()
                                                                 : QJsonObject();
    if (cfg.value(QStringLiteral("family")).toString() != QLatin1String("beat_this")
        || cfg.value(QStringLiteral("sample_rate")).toInt() != kSampleRate) {
        *error = UiText::translate("BeatTracker", "\"%1\" does not describe a beat-this export for the editor.")
                     .arg(configPath(dir));
        return false;
    }
    // A folder added by hand may hold any numbers: refused here, before the worker
    // divides by them or plans its chunks with them.
    const int nFft = cfg.value(QStringLiteral("n_fft")).toInt(1024);
    const int hop = cfg.value(QStringLiteral("hop")).toInt(441);
    const int mels = cfg.value(QStringLiteral("mels")).toInt(128);
    const int fps = cfg.value(QStringLiteral("fps")).toInt(50);
    const int chunk = cfg.value(QStringLiteral("chunk_frames")).toInt(1500);
    const int border = cfg.value(QStringLiteral("border_frames")).toInt(6);
    const UiText badConfig = configError(nFft, hop, mels, fps, chunk, border);
    if (!badConfig.isEmpty()) {
        //: %1 the file beat_this.json, %2 what is wrong in it ("hop must be a positive number")
        *error = UiText::translate("BeatTracker", "\"%1\" does not describe a beat-this export for the editor: %2.")
                     .arg(configPath(dir))
                     .arg(badConfig);
        return false;
    }
    unload();
    d->deviceNote = UiText();
    bool cuda = false;
    try {
        auto frontend = OrtShared::makeSession(*env, frontendPath(folder), false, nullptr, nullptr);
        if (cancelled()) return false;
        UiText note;
        std::unique_ptr<Ort::Session> model = OrtShared::makeSession(*env, modelPath(folder), gpu, &cuda, &note,
                                                                     [this]() { return d->stop->requested(); });
        if (!model || cancelled()) return false;
        d->deviceNote = note;
        if (!note.isEmpty()) qCInfo(generatorLog).noquote() << "beats: device fallback -" << note.english();
        d->cuda = cuda;
        d->wantedGpu = gpu;
        d->frontend = std::move(frontend);
        d->model = std::move(model);
        d->nFft = nFft;
        d->hop = hop;
        d->mels = mels;
        d->fps = fps;
        d->chunk = chunk;
        d->border = border;
        d->folder = folder;
        return true;
    } catch (const std::exception &e) {
        unload();
        *error = OrtShared::loadError(e, cuda, OrtShared::Loaded::BeatTracker);
        return false;
    }
#else
    Q_UNUSED(dir);
    Q_UNUSED(gpu);
    *error = UiText::translate("BeatTracker", "This build has no ONNX Runtime - tempo detection is not available.");
    return false;
#endif
}

bool BeatTracker::track(const std::vector<float> &samples, std::vector<double> *beats, std::vector<double> *downbeats,
                        const std::function<bool(double)> &keepGoing, UiText *error) {
    bool modelFailed = false;
    if (trackOnce(samples, beats, downbeats, keepGoing, error, &modelFailed)) return true;
#ifdef MIDIEDITOR_NATIVE_GENERATOR
    // The graphics card failed while the model ran (its memory taken by another
    // program, a driver error): on the processor the model needs a few seconds
    // per minute of audio, so it runs there once more rather than the result
    // losing its tempo, bars and snapping.
    if (!modelFailed || !d->cuda || d->stop->requested()) return false;
    const UiText cardError = *error;
    const QString folder = d->folder;
    qCInfo(generatorLog).noquote() << "beats: the graphics card failed during the run, again on the processor -"
                                   << cardError.english();
    UiText why;
    if (!load(folder, &why, false)) {
        *error = cardError;
        return false;
    }
    d->deviceNote = UiText::translate("BeatTracker", "The graphics card failed during tempo detection - it ran on the "
                                                     "processor.");
    return trackOnce(samples, beats, downbeats, keepGoing, error, &modelFailed);
#else
    return false;
#endif
}

bool BeatTracker::trackOnce(const std::vector<float> &samples, std::vector<double> *beats,
                            std::vector<double> *downbeats, const std::function<bool(double)> &keepGoing,
                            UiText *error, bool *modelFailed) {
    beats->clear();
    downbeats->clear();
    *modelFailed = false;
#ifdef MIDIEDITOR_NATIVE_GENERATOR
    if (!d->model) {
        *error = UiText::translate("BeatTracker", "No beat tracker loaded.");
        return false;
    }
    if (samples.size() < size_t(kSampleRate)) {
        *error = UiText::translate("BeatTracker", "The recording is too short to tell a tempo.");
        return false;
    }
    const std::shared_ptr<OrtShared::Interrupt> stop = d->stop;
    if (stop->requested()) {  // cancelled while the tracker was loading
        *error = OrtShared::cancelledError();
        return false;
    }
    try {
        // every run of the two models takes these: a stop request ends the one in flight
        const Ort::RunOptions &runOptions = stop->options();
        Ort::MemoryInfo cpu = Ort::MemoryInfo::CreateCpu(OrtDeviceAllocator, OrtMemTypeDefault);
        const int hop = d->hop, nFft = d->nFft, mels = d->mels;
        const std::ptrdiff_t pad = nFft / 2;
        const std::ptrdiff_t total = std::ptrdiff_t(samples.size());
        const int frames = int(samples.size() / size_t(hop)) + 1;

        // the spectrogram of the whole recording, a run of frames at a time: frame t
        // reads samples t*hop - pad .. t*hop - pad + nFft - 1, and what lies before the
        // recording's start or after its end is its mirror image (reflectPadded()). Only
        // the first and the last run reach that far: they get a copy of their own with
        // the mirrored samples, every other run reads the recording in place - a padded
        // copy of all of it would be another 88 KB for every second of audio.
        std::vector<float> spect(size_t(frames) * size_t(mels));
        const char *frontIn[1] = {"audio"};
        const char *frontOut[1] = {"spect"};
        const int run = 3000;
        std::vector<float> edge;
        for (int a = 0; a < frames; a += run) {
            const int b = std::min(frames, a + run);
            const int64_t count = int64_t(b - a - 1) * hop + nFft;
            const int64_t shape[2] = {1, count};
            const std::ptrdiff_t first = std::ptrdiff_t(a) * hop - pad;
            const float *window = nullptr;
            if (first >= 0 && first + std::ptrdiff_t(count) <= total) {
                window = samples.data() + first;
            } else {
                edge = mirroredWindow(samples, first, std::ptrdiff_t(count));
                window = edge.data();
            }
            Ort::Value in =
                Ort::Value::CreateTensor<float>(cpu, const_cast<float *>(window), size_t(count), shape, 2);
            std::vector<Ort::Value> out = d->frontend->Run(runOptions, frontIn, &in, 1, frontOut, 1);
            const Ort::TensorTypeAndShapeInfo gotInfo = out[0].GetTensorTypeAndShapeInfo();
            const auto got = gotInfo.GetShape();
            if (got.size() != 3 || got[0] != 1 || got[1] != b - a || got[2] != mels
                || gotInfo.GetElementType() != ONNX_TENSOR_ELEMENT_DATA_TYPE_FLOAT) {
                *error = UiText::translate("BeatTracker", "The beat tracker's front end returned an unexpected shape.");
                return false;
            }
            std::memcpy(spect.data() + size_t(a) * size_t(mels), out[0].GetTensorData<float>(),
                        size_t(b - a) * size_t(mels) * sizeof(float));
            if (stop->requested() || (keepGoing && !keepGoing(0.1 * double(b) / double(frames)))) {
                *error = OrtShared::cancelledError();
                return false;
            }
        }

        // the model, chunk by chunk
        const std::vector<BeatGrid::Chunk> plan = BeatGrid::splitPiece(frames, d->chunk, d->border);
        std::vector<std::vector<float>> beatChunks, downChunks;
        const char *modelIn[1] = {"spect"};
        const char *modelOut[2] = {"beat", "downbeat"};
        for (size_t i = 0; i < plan.size(); ++i) {
            const BeatGrid::Chunk &c = plan[i];
            const int length = c.left + (c.to - c.from) + c.right;
            std::vector<float> piece(size_t(length) * size_t(mels), 0.0f);
            std::memcpy(piece.data() + size_t(c.left) * size_t(mels), spect.data() + size_t(c.from) * size_t(mels),
                        size_t(c.to - c.from) * size_t(mels) * sizeof(float));
            const int64_t shape[3] = {1, length, mels};
            Ort::Value in = Ort::Value::CreateTensor<float>(cpu, piece.data(), piece.size(), shape, 3);
            std::vector<Ort::Value> out = d->model->Run(runOptions, modelIn, &in, 1, modelOut, 2);
            // one logit per frame in, as the front end's shape is checked: an export of
            // another make must not have the copies read past its tensors
            const auto floatsOf = [length](const Ort::Value &value) {
                const Ort::TensorTypeAndShapeInfo info = value.GetTensorTypeAndShapeInfo();
                return info.GetElementCount() == size_t(length)
                       && info.GetElementType() == ONNX_TENSOR_ELEMENT_DATA_TYPE_FLOAT;
            };
            if (out.size() != 2 || !floatsOf(out[0]) || !floatsOf(out[1])) {
                *error = UiText::translate("BeatTracker", "The beat tracker's model returned an unexpected shape.");
                return false;
            }
            const float *b = out[0].GetTensorData<float>();
            const float *dn = out[1].GetTensorData<float>();
            beatChunks.emplace_back(b, b + length);
            downChunks.emplace_back(dn, dn + length);
            if (stop->requested() || (keepGoing && !keepGoing(0.1 + 0.9 * double(i + 1) / double(plan.size())))) {
                *error = OrtShared::cancelledError();
                return false;
            }
        }
        BeatGrid::pickPeaks(aggregate(beatChunks, frames, d->chunk, d->border),
                            aggregate(downChunks, frames, d->chunk, d->border), d->fps, beats, downbeats);
        return true;
    } catch (const std::exception &e) {
        // a run that was ended by the stop request fails with the runtime's own words for it
        *modelFailed = !stop->requested();
        *error = stop->requested() ? OrtShared::cancelledError()
                                   : NativeRuntime::runError(NativeRuntime::Run::TempoDetection, OrtShared::errorText(e),
                                                             d->cuda);
        return false;
    }
#else
    Q_UNUSED(samples);
    Q_UNUSED(keepGoing);
    *error = UiText::translate("BeatTracker", "This build has no ONNX Runtime - tempo detection is not available.");
    return false;
#endif
}
