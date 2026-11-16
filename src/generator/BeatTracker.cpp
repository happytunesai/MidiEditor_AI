#include "BeatTracker.h"

#include "NativeRuntime.h"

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

#ifdef MIDIEDITOR_NATIVE_GENERATOR

struct BeatTracker::Private {
    // made at the first load(): the runtime's DLL is only in the process from then on
    std::unique_ptr<Ort::Env> env;
    std::unique_ptr<Ort::Session> frontend;
    std::unique_ptr<Ort::Session> model;
    QString folder;
    QString deviceNote;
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
    QString deviceNote;
};

#endif

BeatTracker::BeatTracker() : d(new Private) {}

BeatTracker::~BeatTracker() {
    unload();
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

QString BeatTracker::deviceNote() const {
    return d->deviceNote;
}

void BeatTracker::unload() {
#ifdef MIDIEDITOR_NATIVE_GENERATOR
    d->model.reset();
    d->frontend.reset();
#endif
    d->folder.clear();
}

bool BeatTracker::load(const QString &dir, QString *error, bool gpu) {
#ifdef MIDIEDITOR_NATIVE_GENERATOR
    const QString folder = QDir(dir).absolutePath();
    if (d->model && d->folder == folder && d->wantedGpu == gpu) return true;
    if (!isModelFolder(folder)) {
        *error = QStringLiteral("No beat tracker in \"%1\" (it needs beat_frontend.onnx, beat_model.onnx and "
                                "beat_this.json).").arg(dir);
        return false;
    }
    // the runtime is fetched on demand (NativeRuntime): without it there is nothing to load with
    if (!NativeRuntime::ensureLoaded(error)) return false;
    try {
        if (!d->env) d->env = std::make_unique<Ort::Env>(ORT_LOGGING_LEVEL_WARNING, "BeatThis");
    } catch (const Ort::Exception &e) {
        *error = QStringLiteral("ONNX Runtime does not start: %1").arg(QString::fromUtf8(e.what()));
        return false;
    }
    QFile configFile(configPath(folder));
    const QJsonObject cfg = configFile.open(QIODevice::ReadOnly) ? QJsonDocument::fromJson(configFile.readAll()).object()
                                                                 : QJsonObject();
    if (cfg.value(QStringLiteral("family")).toString() != QLatin1String("beat_this")
        || cfg.value(QStringLiteral("sample_rate")).toInt() != kSampleRate) {
        *error = QStringLiteral("\"%1\" does not describe a beat-this export for the editor.").arg(configPath(dir));
        return false;
    }
    unload();
    d->deviceNote.clear();
    try {
        Ort::SessionOptions cpuOptions;
        cpuOptions.SetGraphOptimizationLevel(GraphOptimizationLevel::ORT_ENABLE_ALL);
        Ort::SessionOptions options;
        options.SetGraphOptimizationLevel(GraphOptimizationLevel::ORT_ENABLE_ALL);
        bool cuda = false;
        if (gpu) {
            try {
                OrtCUDAProviderOptions cudaOptions;
                cudaOptions.device_id = 0;
                options.AppendExecutionProvider_CUDA(cudaOptions);
                cuda = true;
            } catch (const std::exception &e) {
                d->deviceNote = QStringLiteral("The graphics card could not be used (%1) - running on the processor.")
                                    .arg(QString::fromLocal8Bit(e.what()));
            }
        }
#ifdef _WIN32
        const std::wstring front = frontendPath(folder).toStdWString();
        const std::wstring net = modelPath(folder).toStdWString();
#else
        const std::string front = frontendPath(folder).toStdString();
        const std::string net = modelPath(folder).toStdString();
#endif
        auto frontend = std::make_unique<Ort::Session>(*d->env, front.c_str(), cpuOptions);
        std::unique_ptr<Ort::Session> model;
        try {
            model = std::make_unique<Ort::Session>(*d->env, net.c_str(), options);
        } catch (const std::exception &e) {
            if (!cuda) throw;
            d->deviceNote = QStringLiteral("The graphics card could not be used (%1) - running on the processor.")
                                .arg(QString::fromLocal8Bit(e.what()));
            cuda = false;
            model = std::make_unique<Ort::Session>(*d->env, net.c_str(), cpuOptions);
        }
        d->cuda = cuda;
        d->wantedGpu = gpu;
        d->frontend = std::move(frontend);
        d->model = std::move(model);
        d->nFft = cfg.value(QStringLiteral("n_fft")).toInt(1024);
        d->hop = cfg.value(QStringLiteral("hop")).toInt(441);
        d->mels = cfg.value(QStringLiteral("mels")).toInt(128);
        d->fps = cfg.value(QStringLiteral("fps")).toInt(50);
        d->chunk = cfg.value(QStringLiteral("chunk_frames")).toInt(1500);
        d->border = cfg.value(QStringLiteral("border_frames")).toInt(6);
        d->folder = folder;
        return true;
    } catch (const std::exception &e) {
        unload();
        *error = QStringLiteral("The beat tracker could not be loaded: %1").arg(QString::fromLocal8Bit(e.what()));
        return false;
    }
#else
    Q_UNUSED(dir);
    Q_UNUSED(gpu);
    *error = QStringLiteral("This build has no ONNX Runtime - tempo detection is not available.");
    return false;
#endif
}

bool BeatTracker::track(const std::vector<float> &samples, std::vector<double> *beats, std::vector<double> *downbeats,
                        const std::function<bool(double)> &keepGoing, QString *error) {
    beats->clear();
    downbeats->clear();
#ifdef MIDIEDITOR_NATIVE_GENERATOR
    if (!d->model) {
        *error = QStringLiteral("No beat tracker loaded.");
        return false;
    }
    if (samples.size() < size_t(kSampleRate)) {
        *error = QStringLiteral("The recording is too short to tell a tempo.");
        return false;
    }
    try {
        Ort::MemoryInfo cpu = Ort::MemoryInfo::CreateCpu(OrtDeviceAllocator, OrtMemTypeDefault);
        const int hop = d->hop, nFft = d->nFft, mels = d->mels;
        const std::vector<float> padded = reflectPadded(samples, nFft / 2);
        const int frames = int(samples.size() / size_t(hop)) + 1;

        // the spectrogram of the whole recording, a run of frames at a time: frame t
        // reads samples t*hop .. t*hop + nFft - 1 of the padded signal
        std::vector<float> spect(size_t(frames) * size_t(mels));
        const char *frontIn[1] = {"audio"};
        const char *frontOut[1] = {"spect"};
        const int run = 3000;
        for (int a = 0; a < frames; a += run) {
            const int b = std::min(frames, a + run);
            const int64_t count = int64_t(b - a - 1) * hop + nFft;
            const int64_t shape[2] = {1, count};
            Ort::Value in = Ort::Value::CreateTensor<float>(
                cpu, const_cast<float *>(padded.data()) + size_t(a) * size_t(hop), size_t(count), shape, 2);
            std::vector<Ort::Value> out = d->frontend->Run(Ort::RunOptions{nullptr}, frontIn, &in, 1, frontOut, 1);
            const auto got = out[0].GetTensorTypeAndShapeInfo().GetShape();
            if (got.size() != 3 || got[1] != b - a || got[2] != mels) {
                *error = QStringLiteral("The beat tracker's front end returned an unexpected shape.");
                return false;
            }
            std::memcpy(spect.data() + size_t(a) * size_t(mels), out[0].GetTensorData<float>(),
                        size_t(b - a) * size_t(mels) * sizeof(float));
            if (keepGoing && !keepGoing(0.1 * double(b) / double(frames))) {
                *error = QStringLiteral("Cancelled.");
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
            std::vector<Ort::Value> out = d->model->Run(Ort::RunOptions{nullptr}, modelIn, &in, 1, modelOut, 2);
            const float *b = out[0].GetTensorData<float>();
            const float *dn = out[1].GetTensorData<float>();
            beatChunks.emplace_back(b, b + length);
            downChunks.emplace_back(dn, dn + length);
            if (keepGoing && !keepGoing(0.1 + 0.9 * double(i + 1) / double(plan.size()))) {
                *error = QStringLiteral("Cancelled.");
                return false;
            }
        }
        BeatGrid::pickPeaks(aggregate(beatChunks, frames, d->chunk, d->border),
                            aggregate(downChunks, frames, d->chunk, d->border), d->fps, beats, downbeats);
        return true;
    } catch (const std::exception &e) {
        *error = NativeRuntime::runError(QStringLiteral("Tempo detection"), QString::fromLocal8Bit(e.what()), d->cuda);
        return false;
    }
#else
    Q_UNUSED(samples);
    Q_UNUSED(keepGoing);
    *error = QStringLiteral("This build has no ONNX Runtime - tempo detection is not available.");
    return false;
#endif
}
