#include "MuScriptorGenerator.h"

#include "GeneratorLog.h"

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

[[maybe_unused]] UiText noRuntime() {
    return UiText::translate("MuScriptorGenerator", "This build has no ONNX Runtime - transcription is not available.");
}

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

UiText MuScriptorGenerator::configError(int chunkSamples, int frames, int maxTokens, int maxLen) {
    // the entries' names are the file's keys and stay as they are
    //: why a model's muscriptor.json is refused - quoted after a colon; %1 an entry of that file
    const UiText positive = UiText::translate("MuScriptorGenerator", "%1 must be a positive number");
    if (chunkSamples <= 0) return positive.arg(QStringLiteral("chunk_samples"));
    if (frames <= 0) return positive.arg(QStringLiteral("frames"));
    if (maxTokens <= 0) return positive.arg(QStringLiteral("max_tokens"));
    if (qint64(maxLen) <= qint64(frames) + qint64(maxTokens)) {
        //: why a model's muscriptor.json is refused - quoted after a colon; %1 an entry of that file
        return UiText::translate("MuScriptorGenerator", "%1 leaves no room for the frames and the tokens")
            .arg(QStringLiteral("max_len"));
    }
    return UiText();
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
    UiText deviceNote;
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
    // memory, or in the graphics card's. Its size follows from the model alone,
    // so it is made with the model (load()), where a card without room for it
    // can still hand the model to the processor; every chunk writes it from its
    // first position on. Declared after the decoder: it goes first.
    OrtShared::KvCache cache;

    size_t bufferBytes() const {
        return size_t(heads) * size_t(maxLen) * size_t(headSize) * (half ? 2 : 4);
    }
    double cacheMegabytes() const {
        return double(bufferBytes()) * double(past.size()) / 1048576.0;
    }

    /** The decoder's binding for one transcribe() call: the cache and the
     *  logits stay where they are from one token to the next, so a run binds
     *  only its own inputs anew. */
    struct Binding {
        std::unique_ptr<Ort::IoBinding> io;
        std::vector<Ort::Value> keep;  // the tensors \a io refers to
    };
    Binding bind(float *logits) {
        Binding b;
        b.io = std::make_unique<Ort::IoBinding>(*decoder);
        const int64_t kvShape[4] = {1, heads, maxLen, headSize};
        const auto type = half ? ONNX_TENSOR_ELEMENT_DATA_TYPE_FLOAT16 : ONNX_TENSOR_ELEMENT_DATA_TYPE_FLOAT;
        cache.bind(*b.io, past, present, kvShape, 4, type, bufferBytes(), &b.keep);
        const Ort::MemoryInfo cpu = Ort::MemoryInfo::CreateCpu(OrtDeviceAllocator, OrtMemTypeDefault);
        const int64_t lgShape[2] = {1, vocab};
        b.keep.push_back(Ort::Value::CreateTensor<float>(cpu, logits, size_t(vocab), lgShape, 2));
        b.io->BindOutput("logits", b.keep.back());
        return b;
    }

    /** One run of the transformer: \a prefixRows conditioning rows (0 after a
     *  chunk's first run) and \a ids after \a pastLen cached positions; the
     *  logits of the last position into the buffer \a binding was made with. */
    void run(Binding &binding, const float *prefix, int prefixRows, std::vector<int64_t> &ids, int pastLen) {
        Ort::MemoryInfo cpu = Ort::MemoryInfo::CreateCpu(OrtDeviceAllocator, OrtMemTypeDefault);
        Ort::IoBinding &io = *binding.io;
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
        // bound anew for every run: an input in main memory is copied to the card when it is bound
        io.BindInput("prefix", prefixValue);
        io.BindInput("input_ids", idsValue);
        io.BindInput("seqlens_k", seqValue);
        io.BindInput("total_sequence_length", totalValue);
        // the job's options: a stop request ends the run in flight (a chunk's first run takes longest)
        decoder->Run(stop->options(), io);
    }
};

#else

struct MuScriptorGenerator::Private {
    QString folder;
    UiText deviceNote;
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

UiText MuScriptorGenerator::deviceNote() const {
    return d->deviceNote;
}

QString MuScriptorGenerator::modelSize() const {
    return d->size;
}

void MuScriptorGenerator::unload() {
#ifdef MIDIEDITOR_NATIVE_GENERATOR
    d->cache.reset();  // before the decoder its buffers come from
    d->decoder.reset();
    d->frontend.reset();
    d->cuda = false;
#endif
    d->folder.clear();
}

bool MuScriptorGenerator::load(const QString &dir, UiText *error, bool gpu) {
#ifdef MIDIEDITOR_NATIVE_GENERATOR
    const QString folder = QDir(dir).absolutePath();
    if (d->decoder && d->folder == folder && d->wantedGpu == gpu) return true;
    if (!isModelFolder(folder)) {
        *error = UiText::translate("MuScriptorGenerator", "No transcription model in \"%1\" (it needs frontend.onnx, "
                                                          "decoder.onnx and muscriptor.json).").arg(dir);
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
    if (cfg.value(QStringLiteral("family")).toString() != QLatin1String("muscriptor")
        || cfg.value(QStringLiteral("vocab")).toInt() != kVocab || cfg.value(QStringLiteral("dim")).toInt() <= 0) {
        *error = UiText::translate("MuScriptorGenerator", "\"%1\" does not describe a MuScriptor export for the editor.")
                     .arg(configPath(dir));
        return false;
    }
    // The loop's sizes come from the file: a folder added by hand may hold any numbers,
    // and one that is zero or does not fit would divide by nothing or read past a buffer.
    const int maxLen = cfg.value(QStringLiteral("max_len")).toInt(2560);
    const int chunkSamples = cfg.value(QStringLiteral("chunk_samples")).toInt(80000);
    // (exports that predate the entry have the original's hop of 160 samples)
    const int frames = cfg.value(QStringLiteral("frames")).toInt(chunkSamples > 0 ? chunkSamples / 160 + 1 : 0);
    const int maxTokens = cfg.value(QStringLiteral("max_tokens")).toInt(2000);
    const UiText badConfig = configError(chunkSamples, frames, maxTokens, maxLen);
    if (!badConfig.isEmpty()) {
        //: %1 the file muscriptor.json, %2 what is wrong in it ("frames must be a positive number")
        *error = UiText::translate("MuScriptorGenerator", "\"%1\" does not describe a MuScriptor export for the "
                                                          "editor: %2.")
                     .arg(configPath(dir))
                     .arg(badConfig);
        return false;
    }
    unload();
    d->deviceNote = UiText();
    bool cuda = false;
    try {
        // the front end stays on the processor: one short run per chunk
        d->frontend = OrtShared::makeSession(*env, frontendPath(folder), false, nullptr, nullptr);
        if (cancelled()) {
            unload();
            return false;
        }
        UiText note;
        d->decoder = OrtShared::makeSession(*env, decoderPath(folder), gpu, &cuda, &note,
                                            [this]() { return d->stop->requested(); });
        if (!d->decoder || cancelled()) {
            unload();
            return false;
        }
        Ort::AllocatorWithDefaultOptions alloc;
        std::vector<std::string> past, present;
        bool prefix = false, ids = false, seqlens = false, total = false;
        int heads = 0, headSize = 64;
        bool half = false;
        for (size_t i = 0; i < d->decoder->GetInputCount(); ++i) {
            const std::string name = d->decoder->GetInputNameAllocated(i, alloc).get();
            prefix |= name == "prefix";
            ids |= name == "input_ids";
            seqlens |= name == "seqlens_k";
            total |= name == "total_sequence_length";
            if (name.rfind("past_", 0) == 0) {
                past.push_back(name);
                present.push_back("present_" + name.substr(5));
                const auto info = d->decoder->GetInputTypeInfo(i).GetTensorTypeAndShapeInfo();
                const auto shape = info.GetShape();
                if (shape.size() == 4) {
                    heads = int(shape[1]);
                    headSize = shape[3] > 0 ? int(shape[3]) : 64;
                }
                half = info.GetElementType() == ONNX_TENSOR_ELEMENT_DATA_TYPE_FLOAT16;
            }
        }
        if (!prefix || !ids || !seqlens || !total || past.empty() || heads <= 0) {
            unload();
            *error = UiText::translate("MuScriptorGenerator", "The model in \"%1\" is not a MuScriptor export for the editor.").arg(dir);
            return false;
        }
        d->past = past;
        d->present = present;
        d->layers = int(past.size() / 2);
        d->heads = heads;
        d->headSize = headSize;
        d->half = half;
        d->maxLen = maxLen;
        // The cache, now: its size is known with the model, and a card that
        // holds the weights but has no room left for the cache hands the model
        // to the processor here - instead of failing the first reading after
        // the recording was decoded and its beats tracked.
        d->cache.attach(*d->decoder, cuda);
        if (!d->cache.allocate(past.size(), d->bufferBytes()) && cuda) {
            note = OrtShared::cacheFallbackNote(d->cacheMegabytes());
            d->cache.reset();
            d->decoder.reset();
            cuda = false;
            if (cancelled()) {
                unload();
                return false;
            }
            d->decoder = OrtShared::makeSession(*env, decoderPath(folder), false, nullptr, nullptr);
            d->cache.attach(*d->decoder, false);
            d->cache.allocate(past.size(), d->bufferBytes());
        }
        if (d->cache.empty()) {
            const double megabytes = d->cacheMegabytes();
            unload();
            *error = OrtShared::cacheMemoryError(cuda, megabytes);
            return false;
        }
        d->cuda = cuda;
        d->wantedGpu = gpu;
        d->deviceNote = note;
        d->dim = cfg.value(QStringLiteral("dim")).toInt();
        d->vocab = kVocab;
        d->bos = cfg.value(QStringLiteral("bos")).toInt(kVocab);
        d->eos = cfg.value(QStringLiteral("eos")).toInt(kEos);
        d->chunkSamples = chunkSamples;
        d->frames = frames;
        d->maxTokens = maxTokens;
        d->datasetNullRow = cfg.value(QStringLiteral("dataset_null_row")).toInt(1);
        d->instrumentRowOffset = cfg.value(QStringLiteral("instrument_row_offset")).toInt(5);
        d->instrumentNullRow = cfg.value(QStringLiteral("instrument_null_row")).toInt(6);
        d->size = cfg.value(QStringLiteral("model")).toString();
        d->folder = folder;
        if (!note.isEmpty()) qCInfo(generatorLog).noquote() << "muscriptor: device fallback -" << note.english();
        qCInfo(generatorLog).noquote() << "muscriptor: model" << QFileInfo(folder).fileName() << "loaded on the"
                                       << (cuda ? "graphics card" : "processor");
        return true;
    } catch (const std::exception &e) {
        unload();
        *error = OrtShared::loadError(e, cuda);
        return false;
    }
#else
    Q_UNUSED(dir);
    Q_UNUSED(gpu);
    *error = noRuntime();
    return false;
#endif
}

MuScriptorGenerator::Result MuScriptorGenerator::transcribe(const std::vector<float> &samples,
                                                            const QStringList &instrumentsIn,
                                                            const std::function<bool(const Progress &)> &progress,
                                                            UiText *error, size_t leadSilence) {
    Result result;
#ifdef MIDIEDITOR_NATIVE_GENERATOR
    if (!d->decoder) {
        *error = UiText::translate("MuScriptorGenerator", "No model loaded.");
        return result;
    }
    // silence in front of nothing is still no recording
    const int chunks =
        samples.empty() ? 0 : chunkCount(qint64(leadSilence) + qint64(samples.size()), d->chunkSamples);
    if (chunks == 0) {
        *error = UiText::translate("MuScriptorGenerator", "The recording is empty.");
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
        *error = UiText::translate("MuScriptorGenerator", "None of the listed instruments is one the model knows.");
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
        *error = UiText::translate("MuScriptorGenerator", "Too many instruments for the model's context.");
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
        *error = OrtShared::cancelledError();
        return true;
    };
    try {
        if (cancelled({0, chunks, 0, 0}, false)) return Result();  // cancelled while the model was loading
        std::vector<float> logits(static_cast<size_t>(d->vocab));
        // the cache was made with the model; it and the logits stay bound for the whole call
        Private::Binding binding = d->bind(logits.data());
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
                //: %1 how many notes, %2 where in the recording (seconds)
                *error = UiText::translate("MuScriptorGenerator", "Too many notes sound at once for the model (%1 at "
                                                                  "%2 s).")
                             .arg(int(prompt.size())).arg(int(seek));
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
            const Ort::TensorTypeAndShapeInfo prefixInfo = prefix[0].GetTensorTypeAndShapeInfo();
            const std::vector<int64_t> prefixShape = prefixInfo.GetShape();
            if (prefixShape.size() != 3 || prefixShape[0] != 1 || prefixShape[1] != prefixRows
                || prefixShape[2] != d->dim || prefixInfo.GetElementType() != ONNX_TENSOR_ELEMENT_DATA_TYPE_FLOAT) {
                *error = UiText::translate("MuScriptorGenerator", "The model's front end gave %1 rows where %2 were "
                                                                  "expected: the export does not match its "
                                                                  "muscriptor.json.")
                             .arg(prefixShape.size() == 3 ? qint64(prefixShape[1]) : qint64(-1))
                             .arg(prefixRows);
                return Result();
            }
            const float *prefixData = prefix[0].GetTensorData<float>();
            // and before the chunk's longest run (the transformer reads the whole prefix)
            if (cancelled({i, chunks, assembler.count(), result.tokens}, true)) return Result();

            std::vector<int64_t> ids{int64_t(d->bos)};
            for (int t : prompt) ids.push_back(t);
            d->run(binding, prefixData, prefixRows, ids, 0);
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
                d->run(binding, nullptr, 0, ids, length);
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
        result.notes = assembler.notes();
        result.chunks = chunks;
    } catch (const std::exception &e) {
        // a run that was ended by the stop request fails with the runtime's own words for it
        *error = stop->requested() ? OrtShared::cancelledError()
                                   : NativeRuntime::runError(NativeRuntime::Run::Transcription,
                                                             OrtShared::errorText(e), d->cuda);
        return Result();
    }
    return result;
#else
    Q_UNUSED(samples);
    Q_UNUSED(instrumentsIn);
    Q_UNUSED(progress);
    Q_UNUSED(leadSilence);
    *error = noRuntime();
    return result;
#endif
}
