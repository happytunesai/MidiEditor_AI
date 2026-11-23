#include "MuScriptorGenerator.h"

#include "NativeRuntime.h"
#include "OrtShared.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <future>
#include <string>

#ifdef MIDIEDITOR_NATIVE_GENERATOR
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <onnxruntime_cxx_api.h>
#endif

using namespace MuScriptorTokens;

namespace {

QString frontendPath(const QString &dir) {
    return QDir(dir).filePath(QStringLiteral("frontend.onnx"));
}

QString decoderPath(const QString &dir) {
    return QDir(dir).filePath(QStringLiteral("decoder.onnx"));
}

QString configPath(const QString &dir) {
    return QDir(dir).filePath(QStringLiteral("muscriptor.json"));
}

const QString kNoRuntime = QStringLiteral("This build has no ONNX Runtime - transcription is not available.");

} // namespace

std::vector<qint64> MuScriptorGenerator::conditioningRows(const QList<int> &groups, int datasetNullRow,
                                                          int instrumentRowOffset, int instrumentNullRow) {
    std::vector<qint64> rows{qint64(datasetNullRow)};
    // the original's class conditioner: class c sits in row c + 2 of its table
    for (int g : groups) rows.push_back(qint64(instrumentRowOffset) + g + 2);
    if (groups.isEmpty()) rows.push_back(qint64(instrumentNullRow));
    return rows;
}

int MuScriptorGenerator::pick(const float *logits, int vocab, const std::vector<char> &forbidden, bool *invalid) {
    int best = -1;
    bool allowed = false;
    for (int i = 0; i < vocab; ++i) {
        if (size_t(i) < forbidden.size() && forbidden[size_t(i)]) continue;
        allowed = true;
        // NaN compares false with everything: taken as the start it would win every
        // step (padding, never the end), and the chunk would run to its token limit
        if (std::isnan(logits[i])) continue;
        if (best < 0 || logits[i] > logits[best]) best = i;
    }
    if (invalid) *invalid = best < 0 && allowed;
    return best < 0 ? kEos : best;
}

QString MuScriptorGenerator::configError(int chunkSamples, int frames, int maxTokens, int maxLen) {
    if (chunkSamples <= 0) return QStringLiteral("chunk_samples must be a positive number");
    if (frames <= 0) return QStringLiteral("frames must be a positive number");
    if (maxTokens <= 0) return QStringLiteral("max_tokens must be a positive number");
    if (maxLen <= frames + maxTokens) return QStringLiteral("max_len leaves no room for the frames and the tokens");
    return QString();
}

int MuScriptorGenerator::chunkCount(qint64 samples, int chunkSamples) {
    if (samples <= 0 || chunkSamples <= 0) return 0;
    return int((samples + chunkSamples - 1) / chunkSamples);
}

void MuScriptorGenerator::fillChunk(const std::vector<float> &samples, size_t leadSilence, int index,
                                    std::vector<float> *chunk) {
    std::fill(chunk->begin(), chunk->end(), 0.0f);
    if (index < 0) return;
    // positions count in the recording with its silence in front
    const size_t from = size_t(index) * chunk->size();
    const size_t begin = std::max(from, leadSilence);
    const size_t end = std::min(from + chunk->size(), leadSilence + samples.size());
    if (begin >= end) return;
    std::copy_n(samples.begin() + std::ptrdiff_t(begin - leadSilence), end - begin,
                chunk->begin() + std::ptrdiff_t(begin - from));
    // a sample that is no number would make every row of the chunk's prefix one
    for (float &v : *chunk)
        if (!std::isfinite(v)) v = 0.0f;
}

#ifdef MIDIEDITOR_NATIVE_GENERATOR

namespace {

// How often the caller is asked while a chunk is written. By the clock, not by
// tokens: a token takes several times as long on the processor as on the
// graphics card, and a cancel must not take that much longer to be noticed.
constexpr std::chrono::milliseconds kAskEvery{100};

} // namespace

struct MuScriptorGenerator::Private {
    std::unique_ptr<Ort::Session> frontend;
    std::unique_ptr<Ort::Session> decoder;
    // never null: a generator nobody gave one to has its own, which is never asked to stop
    std::shared_ptr<OrtShared::Interrupt> stop = std::make_shared<OrtShared::Interrupt>();
    QString folder;
    QString deviceNote;
    QString size;
    bool wantedGpu = false;
    bool cuda = false;
    bool half = true;
    int layers = 0;
    int heads = 0;
    int headSize = 64;
    int dim = 0;
    int vocab = kVocab;
    int bos = 0;
    int eos = kEos;
    int maxLen = 2560;
    int chunkSamples = 80000;
    int frames = 501;         ///< mel frames the front end makes of a chunk
    int maxTokens = 2000;
    int datasetNullRow = 1;
    int instrumentRowOffset = 5;
    int instrumentNullRow = 6;
    std::vector<std::string> past, present;

    // The cache: per layer a key and a value buffer [1, heads, maxLen, head] that
    // the model reads and writes in place (bound as input AND output) - in main
    // memory, or in the graphics card's.
    struct Buffer {
        char *data = nullptr;
        Ort::Allocator *gpu = nullptr;
        ~Buffer() {
            if (gpu) gpu->Free(data);
            else std::free(data);
        }
    };
    std::unique_ptr<Ort::Allocator> gpuAllocator;
    std::vector<std::unique_ptr<Buffer>> cache;

    size_t bufferBytes() const {
        return size_t(heads) * size_t(maxLen) * size_t(headSize) * (half ? 2 : 4);
    }

    bool allocate(QString *error) {
        cache.clear();
        for (size_t i = 0; i < past.size(); ++i) {
            auto buf = std::make_unique<Buffer>();
            if (cuda) {
                try {
                    buf->data = static_cast<char *>(gpuAllocator->Alloc(bufferBytes()));
                    buf->gpu = gpuAllocator.get();
                } catch (const std::exception &) {
                    buf->data = nullptr;
                }
            } else {
                buf->data = static_cast<char *>(std::calloc(1, bufferBytes()));
            }
            if (!buf->data) {
                cache.clear();
                *error = QStringLiteral("Not enough %1 memory for the model's cache (%2 MB). %3")
                             .arg(cuda ? QStringLiteral("graphics card") : QStringLiteral("main"))
                             .arg(double(bufferBytes()) * double(past.size()) / 1048576.0, 0, 'f', 0)
                             .arg(NativeRuntime::memoryHint(cuda));
                return false;
            }
            cache.push_back(std::move(buf));
        }
        return true;
    }

    /** One run of the transformer: \a prefixRows conditioning rows (0 after a
     *  chunk's first run) and \a ids after \a pastLen cached positions; the
     *  logits of the last position into \a logits. */
    void run(const float *prefix, int prefixRows, std::vector<int64_t> &ids, int pastLen, float *logits) {
        Ort::MemoryInfo cpu = Ort::MemoryInfo::CreateCpu(OrtDeviceAllocator, OrtMemTypeDefault);
        Ort::IoBinding io(*decoder);
        float none = 0.0f;
        const int64_t prefixShape[3] = {1, prefixRows, dim};
        Ort::Value prefixValue = Ort::Value::CreateTensor<float>(
            cpu, prefixRows > 0 ? const_cast<float *>(prefix) : &none, size_t(prefixRows) * size_t(dim), prefixShape, 3);
        const int64_t idsShape[2] = {1, int64_t(ids.size())};
        Ort::Value idsValue = Ort::Value::CreateTensor<int64_t>(cpu, ids.data(), ids.size(), idsShape, 2);
        int32_t total = int32_t(pastLen + prefixRows + int(ids.size()));
        int32_t seqlen = total - 1;
        const int64_t one[1] = {1};
        Ort::Value seqValue = Ort::Value::CreateTensor<int32_t>(cpu, &seqlen, 1, one, 1);
        Ort::Value totalValue = Ort::Value::CreateTensor<int32_t>(cpu, &total, 1, one, 0);  // a scalar
        io.BindInput("prefix", prefixValue);
        io.BindInput("input_ids", idsValue);
        io.BindInput("seqlens_k", seqValue);
        io.BindInput("total_sequence_length", totalValue);
        const int64_t kvShape[4] = {1, heads, maxLen, headSize};
        const auto type = half ? ONNX_TENSOR_ELEMENT_DATA_TYPE_FLOAT16 : ONNX_TENSOR_ELEMENT_DATA_TYPE_FLOAT;
        const Ort::MemoryInfo kvMemory = cuda ? Ort::MemoryInfo("Cuda", OrtDeviceAllocator, 0, OrtMemTypeDefault)
                                              : Ort::MemoryInfo::CreateCpu(OrtDeviceAllocator, OrtMemTypeDefault);
        std::vector<Ort::Value> kv;
        kv.reserve(past.size());
        for (size_t i = 0; i < past.size(); ++i) {
            kv.push_back(Ort::Value::CreateTensor(kvMemory, cache[i]->data, bufferBytes(), kvShape, 4, type));
            io.BindInput(past[i].c_str(), kv.back());
            io.BindOutput(present[i].c_str(), kv.back());
        }
        const int64_t lgShape[2] = {1, vocab};
        Ort::Value lgValue = Ort::Value::CreateTensor<float>(cpu, logits, size_t(vocab), lgShape, 2);
        io.BindOutput("logits", lgValue);
        // the job's options: a stop request ends the run in flight (a chunk's first run takes longest)
        decoder->Run(stop->options(), io);
    }
};

#else

struct MuScriptorGenerator::Private {
    QString folder;
    QString deviceNote;
    QString size;
    std::shared_ptr<OrtShared::Interrupt> stop = std::make_shared<OrtShared::Interrupt>();
};

#endif

MuScriptorGenerator::MuScriptorGenerator() : d(new Private) {}

MuScriptorGenerator::~MuScriptorGenerator() {
    unload();
}

void MuScriptorGenerator::setInterrupt(std::shared_ptr<OrtShared::Interrupt> stop) {
    d->stop = stop ? std::move(stop) : std::make_shared<OrtShared::Interrupt>();
}

bool MuScriptorGenerator::available() {
#ifdef MIDIEDITOR_NATIVE_GENERATOR
    return true;
#else
    return false;
#endif
}

bool MuScriptorGenerator::isModelFolder(const QString &dir) {
    return !dir.trimmed().isEmpty() && QFileInfo(frontendPath(dir)).isFile() && QFileInfo(decoderPath(dir)).isFile()
           && QFileInfo(configPath(dir)).isFile();
}

QString MuScriptorGenerator::loadedFolder() const {
    return d->folder;
}

bool MuScriptorGenerator::usesGpu() const {
#ifdef MIDIEDITOR_NATIVE_GENERATOR
    return d->decoder && d->cuda;
#else
    return false;
#endif
}

QString MuScriptorGenerator::deviceNote() const {
    return d->deviceNote;
}

QString MuScriptorGenerator::modelSize() const {
    return d->size;
}

void MuScriptorGenerator::unload() {
#ifdef MIDIEDITOR_NATIVE_GENERATOR
    d->cache.clear();
    d->gpuAllocator.reset();
    d->decoder.reset();
    d->frontend.reset();
#endif
    d->folder.clear();
}

bool MuScriptorGenerator::load(const QString &dir, QString *error, bool gpu) {
#ifdef MIDIEDITOR_NATIVE_GENERATOR
    const QString folder = QDir(dir).absolutePath();
    if (d->decoder && d->folder == folder && d->wantedGpu == gpu) return true;
    if (!isModelFolder(folder)) {
        *error = QStringLiteral("No transcription model in \"%1\" (it needs frontend.onnx, decoder.onnx and "
                                "muscriptor.json).").arg(dir);
        return false;
    }
    // Making a session cannot be stopped, and the first use of the runtime checks
    // its files before: a cancel is asked for before each of them.
    const auto cancelled = [this, error]() {
        if (!d->stop->requested()) return false;
        *error = QStringLiteral("Cancelled.");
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
    if (cfg.value(QStringLiteral("family")).toString() != QLatin1String("muscriptor")
        || cfg.value(QStringLiteral("vocab")).toInt() != kVocab || cfg.value(QStringLiteral("dim")).toInt() <= 0) {
        *error = QStringLiteral("\"%1\" does not describe a MuScriptor export for the editor.").arg(configPath(dir));
        return false;
    }
    // The loop's sizes come from the file: a folder added by hand may hold any numbers,
    // and one that is zero or does not fit would divide by nothing or read past a buffer.
    const int maxLen = cfg.value(QStringLiteral("max_len")).toInt(2560);
    const int chunkSamples = cfg.value(QStringLiteral("chunk_samples")).toInt(80000);
    // (exports that predate the entry have the original's hop of 160 samples)
    const int frames = cfg.value(QStringLiteral("frames")).toInt(chunkSamples > 0 ? chunkSamples / 160 + 1 : 0);
    const int maxTokens = cfg.value(QStringLiteral("max_tokens")).toInt(2000);
    const QString badConfig = configError(chunkSamples, frames, maxTokens, maxLen);
    if (!badConfig.isEmpty()) {
        *error = QStringLiteral("\"%1\" does not describe a MuScriptor export for the editor: %2.")
                     .arg(configPath(dir), badConfig);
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
        const std::wstring dec = decoderPath(folder).toStdWString();
#else
        const std::string front = frontendPath(folder).toStdString();
        const std::string dec = decoderPath(folder).toStdString();
#endif
        // the front end stays on the processor: one short run per chunk
        auto frontend = std::make_unique<Ort::Session>(*env, front.c_str(), cpuOptions);
        if (cancelled()) return false;
        std::unique_ptr<Ort::Session> decoder;
        try {
            decoder = std::make_unique<Ort::Session>(*env, dec.c_str(), options);
        } catch (const std::exception &e) {
            if (!cuda) throw;
            d->deviceNote = QStringLiteral("The graphics card could not be used (%1) - running on the processor.")
                                .arg(QString::fromLocal8Bit(e.what()));
            cuda = false;
            if (cancelled()) return false;
            decoder = std::make_unique<Ort::Session>(*env, dec.c_str(), cpuOptions);
        }
        Ort::AllocatorWithDefaultOptions alloc;
        std::vector<std::string> past, present;
        bool prefix = false, ids = false, seqlens = false, total = false;
        int heads = 0, headSize = 64;
        bool half = false;
        for (size_t i = 0; i < decoder->GetInputCount(); ++i) {
            const std::string name = decoder->GetInputNameAllocated(i, alloc).get();
            prefix |= name == "prefix";
            ids |= name == "input_ids";
            seqlens |= name == "seqlens_k";
            total |= name == "total_sequence_length";
            if (name.rfind("past_", 0) == 0) {
                past.push_back(name);
                present.push_back("present_" + name.substr(5));
                const auto info = decoder->GetInputTypeInfo(i).GetTensorTypeAndShapeInfo();
                const auto shape = info.GetShape();
                if (shape.size() == 4) {
                    heads = int(shape[1]);
                    headSize = shape[3] > 0 ? int(shape[3]) : 64;
                }
                half = info.GetElementType() == ONNX_TENSOR_ELEMENT_DATA_TYPE_FLOAT16;
            }
        }
        if (!prefix || !ids || !seqlens || !total || past.empty() || heads <= 0) {
            *error = QStringLiteral("The model in \"%1\" is not a MuScriptor export for the editor.").arg(dir);
            return false;
        }
        if (cuda) {
            try {
                d->gpuAllocator = std::make_unique<Ort::Allocator>(
                    *decoder, Ort::MemoryInfo("Cuda", OrtDeviceAllocator, 0, OrtMemTypeDefault));
            } catch (const std::exception &e) {
                // no memory on the card to be had: the processor instead
                d->deviceNote = QStringLiteral("The graphics card could not be used (%1) - running on the processor.")
                                    .arg(QString::fromLocal8Bit(e.what()));
                d->gpuAllocator.reset();
                cuda = false;
                decoder = std::make_unique<Ort::Session>(*env, dec.c_str(), cpuOptions);
            }
        }
        d->cuda = cuda;
        d->wantedGpu = gpu;
        d->frontend = std::move(frontend);
        d->decoder = std::move(decoder);
        d->past = past;
        d->present = present;
        d->layers = int(past.size() / 2);
        d->heads = heads;
        d->headSize = headSize;
        d->half = half;
        d->dim = cfg.value(QStringLiteral("dim")).toInt();
        d->vocab = kVocab;
        d->bos = cfg.value(QStringLiteral("bos")).toInt(kVocab);
        d->eos = cfg.value(QStringLiteral("eos")).toInt(kEos);
        d->maxLen = maxLen;
        d->chunkSamples = chunkSamples;
        d->frames = frames;
        d->maxTokens = maxTokens;
        d->datasetNullRow = cfg.value(QStringLiteral("dataset_null_row")).toInt(1);
        d->instrumentRowOffset = cfg.value(QStringLiteral("instrument_row_offset")).toInt(5);
        d->instrumentNullRow = cfg.value(QStringLiteral("instrument_null_row")).toInt(6);
        d->size = cfg.value(QStringLiteral("model")).toString();
        d->folder = folder;
        return true;
    } catch (const std::exception &e) {
        unload();
        *error = QStringLiteral("The model could not be loaded: %1").arg(QString::fromLocal8Bit(e.what()));
        return false;
    }
#else
    Q_UNUSED(dir);
    Q_UNUSED(gpu);
    *error = kNoRuntime;
    return false;
#endif
}

MuScriptorGenerator::Result MuScriptorGenerator::transcribe(const std::vector<float> &samples,
                                                            const QStringList &instrumentsIn,
                                                            const std::function<bool(const Progress &)> &progress,
                                                            QString *error, size_t leadSilence) {
    Result result;
#ifdef MIDIEDITOR_NATIVE_GENERATOR
    if (!d->decoder) {
        *error = QStringLiteral("No model loaded.");
        return result;
    }
    // silence in front of nothing is still no recording
    const int chunks =
        samples.empty() ? 0 : chunkCount(qint64(leadSilence) + qint64(samples.size()), d->chunkSamples);
    if (chunks == 0) {
        *error = QStringLiteral("The recording is empty.");
        return result;
    }
    // Only names the model knows, in the caller's order (the rows are part of what
    // the model reads, in that order). A list is a hard limit on what may come out -
    // one that names nothing known must not turn into "anything goes".
    QStringList instruments;
    for (const QString &id : instrumentsIn) {
        if (instruments.contains(id)) continue;
        for (const Instrument &i : MuScriptorTokens::instruments())
            if (i.id == id) instruments << id;
    }
    if (!instrumentsIn.isEmpty() && instruments.isEmpty()) {
        *error = QStringLiteral("None of the listed instruments is one the model knows.");
        return result;
    }
    std::vector<char> forbidden;
    if (!instruments.isEmpty()) {
        forbidden.assign(size_t(d->vocab), 0);
        for (int t : forbiddenTokens(instruments))
            if (t >= 0 && t < d->vocab) forbidden[size_t(t)] = 1;
    }
    std::vector<qint64> rows =
        conditioningRows(groupsOf(instruments), d->datasetNullRow, d->instrumentRowOffset, d->instrumentNullRow);
    // the rows the front end makes (load() took the number from muscriptor.json); its
    // output is checked against it before the transformer reads that many
    const int prefixRows = d->frames + int(rows.size());
    if (prefixRows + 1 + d->maxTokens > d->maxLen) {
        *error = QStringLiteral("Too many instruments for the model's context.");
        return result;
    }

    const std::shared_ptr<OrtShared::Interrupt> stop = d->stop;
    // One way out for every cancel: the caller's answer to a question, or the
    // job's stop request (asked on every token - it costs nothing).
    using Clock = std::chrono::steady_clock;
    Clock::time_point asked = Clock::now();
    const auto cancelled = [&](const Progress &p, bool ask) {
        bool yes = stop->requested();
        if (!yes && ask && progress) {
            asked = Clock::now();
            yes = !progress(p);
        }
        if (!yes) return false;
        d->cache.clear();
        *error = QStringLiteral("Cancelled.");
        return true;
    };
    try {
        if (cancelled({0, chunks, 0, 0}, false)) return Result();  // cancelled while the model was loading
        if (!d->allocate(error)) return result;
        std::vector<float> logits(static_cast<size_t>(d->vocab));
        OpenNoteTracker tracker;
        NoteAssembler assembler;
        // The front end: a chunk's audio (silence where a shifted reading starts
        // before the recording, and where a short last chunk ends after it) to the
        // prefix the transformer reads first. Nothing the transformer writes goes
        // into it, so it may run before its chunk's turn, in a thread of its own.
        const auto frontEnd = [&](int index) {
            Ort::MemoryInfo cpu = Ort::MemoryInfo::CreateCpu(OrtDeviceAllocator, OrtMemTypeDefault);
            std::vector<float> chunk(static_cast<size_t>(d->chunkSamples));
            fillChunk(samples, leadSilence, index, &chunk);
            const char *frontInputs[2] = {"audio", "cond_rows"};
            const char *frontOutputs[1] = {"prefix"};
            const int64_t audioShape[2] = {1, d->chunkSamples};
            const int64_t rowsShape[2] = {1, int64_t(rows.size())};
            Ort::Value frontIn[2] = {
                Ort::Value::CreateTensor<float>(cpu, chunk.data(), chunk.size(), audioShape, 2),
                Ort::Value::CreateTensor<int64_t>(cpu, reinterpret_cast<int64_t *>(rows.data()), rows.size(), rowsShape, 2)};
            // the job's options here too: a stop request ends this run like the transformer's
            return d->frontend->Run(stop->options(), frontInputs, frontIn, 2, frontOutputs, 1);
        };
        // The next chunk's prefix, being made while the graphics card writes this
        // chunk (the processor has nothing else to do then). One chunk ahead only:
        // a prefix is about 2 MB. Declared last - whatever way the loop is left, the
        // thread has ended before anything it reads is gone.
        std::future<std::vector<Ort::Value>> ahead;

        // a chunk's length in seconds is the audio it was cut from
        const double chunkSeconds = double(d->chunkSamples) / double(kSampleRate);
        for (int i = 0; i < chunks; ++i) {
            const double seek = i * chunkSeconds;
            QList<Action> actions;
            tracker.beginChunk(seek, i + 1 < chunks ? (i + 1) * chunkSeconds : -1.0, &actions);
            // the notes still sounding are forced as this chunk's opening
            const QList<int> prompt = i > 0 ? tieSection(tracker.openKeys()) : QList<int>();
            if (int(prompt.size()) >= d->maxTokens) {
                d->cache.clear();
                *error = QStringLiteral("Too many notes sound at once for the model (%1 at %2 s).")
                             .arg(prompt.size()).arg(int(seek));
                return Result();
            }
            for (int t : prompt) tracker.feed(t, &actions);
            // asked before every chunk's first run too: a cancel is noticed at once
            if (cancelled({i, chunks, assembler.count(), result.tokens}, true)) return Result();

            // this chunk's prefix: made ahead, or now (get() hands on what the front end threw)
            std::vector<Ort::Value> prefix;
            if (ahead.valid()) prefix = ahead.get();
            else prefix = frontEnd(i);
            // On the processor the transformer needs every core itself: nothing is made ahead there.
            if (d->cuda && i + 1 < chunks) {
                try {
                    ahead = std::async(std::launch::async, [&frontEnd, i]() { return frontEnd(i + 1); });
                } catch (const std::system_error &) {
                    // no thread to be had: the next chunk makes its prefix when its turn comes
                }
            }
            // as many rows as the transformer is told it reads, each of the model's width:
            // an export of another make would have it read past the end of the buffer
            const std::vector<int64_t> prefixShape = prefix[0].GetTensorTypeAndShapeInfo().GetShape();
            if (prefixShape.size() != 3 || prefixShape[1] != prefixRows || prefixShape[2] != d->dim) {
                d->cache.clear();
                *error = QStringLiteral("The model's front end gave %1 rows where %2 were expected: the export does "
                                        "not match its muscriptor.json.")
                             .arg(prefixShape.size() == 3 ? qint64(prefixShape[1]) : qint64(-1))
                             .arg(prefixRows);
                return Result();
            }
            const float *prefixData = prefix[0].GetTensorData<float>();
            // and before the chunk's longest run (the transformer reads the whole prefix)
            if (cancelled({i, chunks, assembler.count(), result.tokens}, true)) return Result();

            std::vector<int64_t> ids{int64_t(d->bos)};
            for (int t : prompt) ids.push_back(t);
            d->run(prefixData, prefixRows, ids, 0, logits.data());
            int length = prefixRows + int(ids.size());
            bool ended = false;
            const int budget = d->maxTokens - int(prompt.size());
            bool invalid = false;
            for (int step = 0; step < budget; ++step) {
                const int tok = pick(logits.data(), d->vocab, forbidden, &invalid);
                ++result.tokens;
                if (invalid) {
                    // no number to pick from: no more steps of this chunk would be either
                    ++result.invalidChunks;
                    ended = true;
                    break;
                }
                if (tok == d->eos) {
                    ended = true;
                    break;
                }
                tracker.feed(tok, &actions);
                if (step + 1 == budget) break;
                if (cancelled({i, chunks, assembler.count(), result.tokens}, Clock::now() - asked >= kAskEvery))
                    return Result();
                ids.assign(1, int64_t(tok));
                d->run(nullptr, 0, ids, length, logits.data());
                ++length;
            }
            if (!ended) ++result.unfinishedChunks;
            assembler.take(actions);
            if (cancelled({i + 1, chunks, assembler.count(), result.tokens}, true)) return Result();
        }
        // The notes still sounding where the audio ends (it ended in the middle of them,
        // or the last chunk ran out of tokens) end there - the original ends them 10 ms
        // after they began, which cuts a chord held into the last second to a click.
        QList<Action> tail;
        tracker.finish(&tail, double(qint64(leadSilence) + qint64(samples.size())) / double(kSampleRate));
        assembler.take(tail);
        d->cache.clear();
        result.notes = assembler.notes();
        result.chunks = chunks;
    } catch (const std::exception &e) {
        d->cache.clear();
        // a run that was ended by the stop request fails with the runtime's own words for it
        *error = stop->requested() ? QStringLiteral("Cancelled.")
                                   : NativeRuntime::runError(QStringLiteral("Transcription"),
                                                             QString::fromLocal8Bit(e.what()), d->cuda);
        return Result();
    }
    return result;
#else
    Q_UNUSED(samples);
    Q_UNUSED(instrumentsIn);
    Q_UNUSED(progress);
    Q_UNUSED(leadSilence);
    *error = kNoRuntime;
    return result;
#endif
}
