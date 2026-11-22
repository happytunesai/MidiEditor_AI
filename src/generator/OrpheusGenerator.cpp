#include "OrpheusGenerator.h"

#include "NativeRuntime.h"
#include "OrtShared.h"

#include "OrpheusTokenizer.h"

#include <QDir>
#include <QFileInfo>

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <numeric>
#include <random>
#include <string>

#ifdef MIDIEDITOR_NATIVE_GENERATOR
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <onnxruntime_cxx_api.h>
#ifdef Q_OS_WIN
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>  // the CUDA runtime that is in the process (cardCopy)
#endif
#endif

using namespace OrpheusTokenizer;

namespace {

constexpr int kMaxLen = 8192;  // the model's max_seq_len (its rotary tables)

QString modelPath(const QString &dir) {
    return QDir(dir).filePath(QStringLiteral("orpheus.onnx"));
}

} // namespace

int OrpheusGenerator::sample(const float *logits, int vocab, float temperature, float topP, double u,
                             const std::vector<int> &allowed) {
    std::vector<int> idx = allowed;
    if (idx.empty()) {
        idx.resize(size_t(vocab));
        std::iota(idx.begin(), idx.end(), 0);
    }
    auto byLogit = [logits](int a, int c) { return logits[a] > logits[c]; };
    size_t keep = idx.size();
    if (topP < 1.0f) {
        // top_p(): drop a token once the probabilities BEFORE it exceed the
        // threshold. Only tokens within e^-30 of the best can matter (all the
        // others together weigh less than the vocabulary x 1e-13), so only they
        // are sorted - the normalisation still runs over every token.
        double mx = -INFINITY;
        for (int i : idx) mx = std::max(mx, double(logits[i]));
        double sum = 0.0;
        for (int i : idx) sum += std::exp(double(logits[i]) - mx);
        const auto split = std::stable_partition(idx.begin(), idx.end(), [&](int i) { return double(logits[i]) > mx - 30.0; });
        std::stable_sort(idx.begin(), split, byLogit);
        const size_t candidates = size_t(split - idx.begin());
        double cum = 0.0;
        keep = 0;
        for (size_t k = 0; k < candidates; ++k) {
            if (k > 0 && cum > double(topP)) break;
            cum += std::exp(double(logits[idx[k]]) - mx) / sum;
            keep = k + 1;
        }
        if (keep == candidates && cum <= double(topP)) {
            // a threshold so close to 1 that the far tail counts: the full order
            std::stable_sort(idx.begin(), idx.end(), byLogit);
            keep = idx.size();
            cum = 0.0;
            for (size_t k = 0; k < idx.size(); ++k) {
                if (k > 0 && cum > double(topP)) {
                    keep = k;
                    break;
                }
                cum += std::exp(double(logits[idx[k]]) - mx) / sum;
            }
        }
    } else {
        // generate()'s default filter: top_k with 10 % of the vocabulary
        keep = std::min(keep, size_t(std::ceil(0.1 * double(vocab))));
        std::nth_element(idx.begin(), idx.begin() + std::ptrdiff_t(keep - 1), idx.end(), byLogit);
        std::stable_sort(idx.begin(), idx.begin() + std::ptrdiff_t(keep), byLogit);
    }
    if (temperature <= 0.0f) return idx[0];
    const double mx = double(logits[idx[0]]) / double(temperature);
    std::vector<double> p(keep);
    double sum = 0.0;
    for (size_t k = 0; k < keep; ++k) sum += (p[k] = std::exp(double(logits[idx[k]]) / double(temperature) - mx));
    double r = u * sum;
    for (size_t k = 0; k < keep; ++k) {
        r -= p[k];
        if (r < 0.0) return idx[k];
    }
    return idx[keep - 1];
}

QVector<int> OrpheusGenerator::windowed(const QVector<int> &prime, int window) {
    if (prime.size() <= window) return prime;
    QVector<int> out{kStart};
    out += prime.mid(prime.size() - (window - 1));
    return out;
}

bool OrpheusGenerator::passesStop(int token, qint64 *elapsed, int stopAfterSteps) {
    if (!isTime(token)) return false;
    const qint64 before = *elapsed;
    *elapsed += token;
    return stopAfterSteps > 0 && before < stopAfterSteps && *elapsed >= stopAfterSteps;
}

#ifdef MIDIEDITOR_NATIVE_GENERATOR

namespace {

// The CUDA runtime's copy from one place in the graphics card's memory to
// another (cudaMemcpy2D) and its wait for everything that is queued on the card
// (cudaDeviceSynchronize). ONNX Runtime has no such copy, and without one the
// prompt has to be read for every variant on the card.
struct CardCopy {
    using Copy = int (*)(void *to, size_t toPitch, const void *from, size_t fromPitch, size_t width, size_t height,
                         int kind);
    using Wait = int (*)();
    Copy copy = nullptr;
    Wait wait = nullptr;
    explicit operator bool() const { return copy && wait; }
};

// Empty when the runtime is not there to be asked: the prompt is read for every
// variant then, as without the copy.
CardCopy cardCopy() {
    CardCopy fn;
#ifdef Q_OS_WIN
    // The library ONNX Runtime's CUDA provider works with (it is linked to this
    // name), looked up among those in the process only: nothing is loaded here.
    if (const HMODULE cudart = GetModuleHandleW(L"cudart64_12.dll")) {
        fn.copy = reinterpret_cast<CardCopy::Copy>(GetProcAddress(cudart, "cudaMemcpy2D"));
        fn.wait = reinterpret_cast<CardCopy::Wait>(GetProcAddress(cudart, "cudaDeviceSynchronize"));
    }
#endif
    return fn;
}

} // namespace

struct OrpheusGenerator::Private {
    std::unique_ptr<Ort::Session> session;
    // never null: a generator nobody gave one to has its own, which is never asked to stop
    std::shared_ptr<OrtShared::Interrupt> stop = std::make_shared<OrtShared::Interrupt>();
    QString folder;
    QString deviceNote;     // why the graphics card is not used although asked for
    bool wantedGpu = false; // what load() was asked for (a fallback keeps it)
    int layers = 0;
    int heads = 0;
    int headSize = 64;
    int vocab = kVocab;
    bool half = true;
    bool cuda = false;  // the session runs on the graphics card
    std::vector<std::string> past, present;

    // The cache: per layer a key and a value buffer [batch, heads, maxLen, head]
    // that the model reads and writes in place (bound as input AND output) - in
    // main memory, or in the graphics card's (else every step would copy it).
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
    int batch = 0;
    int maxLen = 0;

    size_t element() const { return half ? 2 : 4; }
    size_t rowBytes() const { return size_t(heads) * size_t(maxLen) * size_t(headSize) * element(); }

    Ort::MemoryInfo cacheMemory() const {
        return cuda ? Ort::MemoryInfo("Cuda", OrtDeviceAllocator, 0, OrtMemTypeDefault)
                    : Ort::MemoryInfo::CreateCpu(OrtDeviceAllocator, OrtMemTypeDefault);
    }

    bool allocate(int b, int len, QString *error) {
        cache.clear();
        batch = b;
        maxLen = len;
        for (size_t i = 0; i < past.size(); ++i) {
            auto buf = std::make_unique<Buffer>();
            if (cuda) {
                try {
                    buf->data = static_cast<char *>(gpuAllocator->Alloc(size_t(b) * rowBytes()));
                    buf->gpu = gpuAllocator.get();
                } catch (const std::exception &) {
                    buf->data = nullptr;
                }
            } else {
                buf->data = static_cast<char *>(std::calloc(size_t(b), rowBytes()));  // zero pages, touched lazily
            }
            if (!buf->data) {
                cache.clear();
                *error = QStringLiteral("Not enough %1 memory for the model's cache (%2 MB) - fewer variants or a "
                                        "shorter prompt would fit. %3")
                             .arg(cuda ? QStringLiteral("graphics card") : QStringLiteral("main"))
                             .arg(double(rowBytes()) * b * double(past.size()) / 1048576.0, 0, 'f', 0)
                             .arg(NativeRuntime::memoryHint(cuda));
                return false;
            }
            cache.push_back(std::move(buf));
        }
        return true;
    }

    /** One run: \a n tokens per row for the first \a rows rows, after \a pastLen
     *  cached ones; logits of the last token per row into \a logits. */
    void run(const std::vector<int64_t> &ids, int rows, int n, int pastLen, float *logits) {
        Ort::MemoryInfo cpu = Ort::MemoryInfo::CreateCpu(OrtDeviceAllocator, OrtMemTypeDefault);
        Ort::IoBinding io(*session);
        const int64_t idsShape[2] = {rows, n};
        Ort::Value idsValue = Ort::Value::CreateTensor<int64_t>(cpu, const_cast<int64_t *>(ids.data()), ids.size(),
                                                                idsShape, 2);
        std::vector<int32_t> seqlens(size_t(rows), int32_t(pastLen + n - 1));
        const int64_t slShape[1] = {rows};
        Ort::Value slValue = Ort::Value::CreateTensor<int32_t>(cpu, seqlens.data(), seqlens.size(), slShape, 1);
        int32_t total = int32_t(pastLen + n);
        Ort::Value totalValue = Ort::Value::CreateTensor<int32_t>(cpu, &total, 1, slShape, 0);  // a scalar
        io.BindInput("input_ids", idsValue);
        io.BindInput("seqlens_k", slValue);
        io.BindInput("total_sequence_length", totalValue);
        const int64_t kvShape[4] = {rows, heads, maxLen, headSize};
        const auto type = half ? ONNX_TENSOR_ELEMENT_DATA_TYPE_FLOAT16 : ONNX_TENSOR_ELEMENT_DATA_TYPE_FLOAT;
        const Ort::MemoryInfo kvMemory = cacheMemory();
        std::vector<Ort::Value> kv;
        kv.reserve(past.size());
        for (size_t i = 0; i < past.size(); ++i) {
            kv.push_back(Ort::Value::CreateTensor(kvMemory, cache[i]->data, rowBytes() * size_t(rows), kvShape, 4, type));
            io.BindInput(past[i].c_str(), kv.back());
            io.BindOutput(present[i].c_str(), kv.back());
        }
        const int64_t lgShape[2] = {rows, vocab};
        Ort::Value lgValue = Ort::Value::CreateTensor<float>(cpu, logits, size_t(rows) * size_t(vocab), lgShape, 2);
        io.BindOutput("logits", lgValue);
        // the job's options: a stop request ends the run in flight (a prefill can take seconds)
        session->Run(stop->options(), io);
    }

    /** Row 0's first \a len positions into every other row. */
    void broadcastRow0(int len) {
        const size_t span = size_t(len) * size_t(headSize) * element();
        const size_t headBytes = size_t(maxLen) * size_t(headSize) * element();
        for (auto &buf : cache) {
            for (int r = 1; r < batch; ++r)
                for (int h = 0; h < heads; ++h)
                    std::memcpy(buf->data + (size_t(r) * size_t(heads) + size_t(h)) * headBytes,
                                buf->data + size_t(h) * headBytes, span);
        }
    }

    /** broadcastRow0() in the graphics card's memory. False when the card's
     *  runtime refuses a copy: the rows are as good as untouched then, and the
     *  caller prefills them all. */
    bool broadcastRow0OnCard(const CardCopy &fn, int len) {
        constexpr int kDeviceToDevice = 3;  // cudaMemcpyDeviceToDevice
        const size_t span = size_t(len) * size_t(headSize) * element();
        const size_t headBytes = size_t(maxLen) * size_t(headSize) * element();
        // row 0 has to be written: ONNX Runtime waits for its run itself, this makes sure of it
        if (fn.wait() != 0) return false;
        bool ok = true;
        for (auto &buf : cache) {
            // per row a matrix: one line per head, of which the first len positions are copied
            for (int r = 1; r < batch && ok; ++r)
                ok = fn.copy(buf->data + size_t(r) * rowBytes(), headBytes, buf->data, headBytes, span, size_t(heads),
                             kDeviceToDevice) == 0;
        }
        // A copy within the card is only queued when the call returns, and not in
        // the queue the model's runs wait for: the next run comes after it is done.
        const bool done = fn.wait() == 0;
        return ok && done;
    }

    /** Runs \a prefix and gives every row its cache and logits. Row 0 reads it
     *  and the others get copies - on the processor, and on the graphics card
     *  when its runtime offers the copy. \a everyRow (and a card without the
     *  copy): all rows read it themselves, in one run. */
    void prefill(const QVector<int> &prefix, std::vector<float> &logits, bool everyRow) {
        const CardCopy onCard = cuda && !everyRow ? cardCopy() : CardCopy();
        if (!everyRow && (!cuda || onCard)) {
            std::vector<int64_t> ids(prefix.begin(), prefix.end());
            run(ids, 1, int(ids.size()), 0, logits.data());
            bool copied = true;
            if (!cuda) broadcastRow0(int(ids.size()));
            else if (batch > 1) copied = broadcastRow0OnCard(onCard, int(ids.size()));
            if (copied) {
                for (int r = 1; r < batch; ++r)
                    std::copy_n(logits.begin(), vocab, logits.begin() + std::ptrdiff_t(r) * vocab);
                return;
            }
        }
        std::vector<int64_t> ids;
        ids.reserve(size_t(batch) * size_t(prefix.size()));
        for (int r = 0; r < batch; ++r) ids.insert(ids.end(), prefix.begin(), prefix.end());
        run(ids, batch, int(prefix.size()), 0, logits.data());
    }
};

#else

struct OrpheusGenerator::Private {
    QString folder;
    QString deviceNote;
    std::shared_ptr<OrtShared::Interrupt> stop = std::make_shared<OrtShared::Interrupt>();
};

#endif

OrpheusGenerator::OrpheusGenerator() : d(new Private) {}

OrpheusGenerator::~OrpheusGenerator() = default;

void OrpheusGenerator::setInterrupt(std::shared_ptr<OrtShared::Interrupt> stop) {
    d->stop = stop ? std::move(stop) : std::make_shared<OrtShared::Interrupt>();
}

bool OrpheusGenerator::available() {
#ifdef MIDIEDITOR_NATIVE_GENERATOR
    return true;
#else
    return false;
#endif
}

bool OrpheusGenerator::isModelFolder(const QString &dir) {
    return !dir.trimmed().isEmpty() && QFileInfo(modelPath(dir)).isFile();
}

QString OrpheusGenerator::loadedFolder() const {
    return d->folder;
}

bool OrpheusGenerator::usesGpu() const {
#ifdef MIDIEDITOR_NATIVE_GENERATOR
    return d->session && d->cuda;
#else
    return false;
#endif
}

QString OrpheusGenerator::deviceNote() const {
    return d->deviceNote;
}

bool OrpheusGenerator::load(const QString &dir, QString *error, bool gpu) {
#ifdef MIDIEDITOR_NATIVE_GENERATOR
    const QString folder = QDir(dir).absolutePath();
    if (d->session && d->folder == folder && d->wantedGpu == gpu) return true;
    if (!isModelFolder(folder)) {
        *error = QStringLiteral("No Orpheus model in \"%1\" (it needs orpheus.onnx).").arg(dir);
        return false;
    }
    // Making a session cannot be stopped, and the first use of the runtime checks
    // its files before: a cancel is asked for before each of them (the model
    // that is loaded stays as it is then).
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
    d->deviceNote.clear();
    d->cache.clear();
    d->gpuAllocator.reset();
    d->session.reset();
    d->folder.clear();  // nothing is loaded until the new session stands (a cancel or an error ends here)
    try {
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
        const std::wstring path = modelPath(folder).toStdWString();
#else
        const std::string path = modelPath(folder).toStdString();
#endif
        std::unique_ptr<Ort::Session> session;
        try {
            session = std::make_unique<Ort::Session>(*env, path.c_str(), options);
        } catch (const std::exception &e) {
            if (!cuda) throw;
            // e.g. a CUDA DLL that does not load: the processor instead
            d->deviceNote = QStringLiteral("The graphics card could not be used (%1) - running on the processor.")
                                .arg(QString::fromLocal8Bit(e.what()));
            cuda = false;
            if (cancelled()) return false;
            Ort::SessionOptions cpuOptions;
            cpuOptions.SetGraphOptimizationLevel(GraphOptimizationLevel::ORT_ENABLE_ALL);
            session = std::make_unique<Ort::Session>(*env, path.c_str(), cpuOptions);
        }
        Ort::AllocatorWithDefaultOptions alloc;
        std::vector<std::string> past, present;
        bool ids = false, seqlens = false, total = false;
        int heads = 0, headSize = 64;
        bool half = false;
        for (size_t i = 0; i < session->GetInputCount(); ++i) {
            const std::string name = session->GetInputNameAllocated(i, alloc).get();
            ids |= name == "input_ids";
            seqlens |= name == "seqlens_k";
            total |= name == "total_sequence_length";
            if (name.rfind("past_", 0) == 0) {
                past.push_back(name);
                present.push_back("present_" + name.substr(5));
                const auto info = session->GetInputTypeInfo(i).GetTensorTypeAndShapeInfo();
                const auto shape = info.GetShape();
                if (shape.size() == 4) {
                    heads = int(shape[1]);
                    headSize = shape[3] > 0 ? int(shape[3]) : 64;
                }
                half = info.GetElementType() == ONNX_TENSOR_ELEMENT_DATA_TYPE_FLOAT16;
            }
        }
        if (!ids || !seqlens || !total || past.empty() || heads <= 0) {
            *error = QStringLiteral("The model in \"%1\" is not an Orpheus export for the editor "
                                    "(GroupQueryAttention with a cache buffer).").arg(dir);
            return false;
        }
        if (cuda) {
            d->gpuAllocator = std::make_unique<Ort::Allocator>(
                *session, Ort::MemoryInfo("Cuda", OrtDeviceAllocator, 0, OrtMemTypeDefault));
        }
        d->cuda = cuda;
        d->wantedGpu = gpu;
        d->session = std::move(session);
        d->past = past;
        d->present = present;
        d->layers = int(past.size() / 2);
        d->heads = heads;
        d->headSize = headSize;
        d->half = half;
        d->cache.clear();
        d->folder = folder;
        return true;
    } catch (const std::exception &e) {
        *error = QStringLiteral("The model could not be loaded: %1").arg(QString::fromLocal8Bit(e.what()));
        return false;
    }
#else
    Q_UNUSED(dir);
    *error = QStringLiteral("This build has no ONNX Runtime - the native generator is not available.");
    return false;
#endif
}

QVector<QVector<int>> OrpheusGenerator::generate(const QVector<int> &primeIn, const Settings &s,
                                                 const std::function<bool(int, int)> &progress, QString *error) {
#ifdef MIDIEDITOR_NATIVE_GENERATOR
    if (!d->session) {
        *error = QStringLiteral("No model loaded.");
        return {};
    }
    const QVector<int> prime = windowed(primeIn.isEmpty() ? QVector<int>{kStart} : primeIn, qMax(16, s.window));
    const int B = qMax(1, s.batch), V = d->vocab;
    int T = qBound(1, s.tokens, kMaxLen - int(prime.size()) - 1);
    const bool stopping = s.stopAfterSteps > 0;
    QVector<QVector<int>> out(B);
    const std::shared_ptr<OrtShared::Interrupt> stop = d->stop;
    // Asked before each long step, not only once tokens come: the cache of ten
    // variants and reading the prompt take seconds on their own.
    const auto cancelled = [this, &stop, error]() {
        if (!stop->requested()) return false;
        d->cache.clear();
        *error = QStringLiteral("Cancelled.");
        return true;
    };
    try {
        if (cancelled()) return {};
        bool allocated = d->allocate(B, int(prime.size()) + T + 1, error);
        // A run that stops at the end of what its caller needs is asked for
        // generously, and the cache for every token it may write is reserved
        // at once (on the graphics card all of it): when that does not fit,
        // fewer tokens that fit still reach the stop in most runs, where the
        // generous budget would fail outright.
        constexpr int kFewestTokens = 64;
        while (!allocated && stopping && T > kFewestTokens) {
            if (cancelled()) return {};
            T = qMax(kFewestTokens, T * 3 / 4);
            error->clear();
            allocated = d->allocate(B, int(prime.size()) + T + 1, error);
        }
        if (!allocated) return {};
        if (cancelled()) return {};
        std::vector<float> logits(size_t(B) * size_t(V));
        d->prefill(prime, logits, s.reference);
        if (cancelled()) return {};
        std::mt19937_64 rng(s.seed);
        std::uniform_real_distribution<double> uni(0.0, 1.0);
        std::vector<bool> done(size_t(B), false);
        std::vector<int64_t> next(size_t(B), kPad);
        std::vector<qint64> elapsed(size_t(B), 0);  // per row: 16 ms steps since the prompt's last chord
        for (int step = 0; step < T; ++step) {
            for (int r = 0; r < B; ++r) {
                const double u = uni(rng);  // drawn for every row: a variant does not depend on the others ending
                if (done[size_t(r)]) {
                    next[size_t(r)] = kPad;
                    continue;
                }
                const int tok = sample(logits.data() + size_t(r) * size_t(V), V, s.temperature, s.topP, u);
                next[size_t(r)] = tok;
                if (tok == kEos) {
                    done[size_t(r)] = true;
                } else {
                    out[r] << tok;
                    // past the music asked for: done like a variant that wrote its end token
                    if (stopping && passesStop(tok, &elapsed[size_t(r)], s.stopAfterSteps)) done[size_t(r)] = true;
                }
            }
            int doneTokens = step + 1;
            if (stopping) {
                // with a generous budget the tokens alone would crawl: the slowest variant's way to the stop
                double least = 1.0;
                for (int r = 0; r < B; ++r)
                    if (!done[size_t(r)])
                        least = std::min(least, std::min(1.0, double(elapsed[size_t(r)]) / double(s.stopAfterSteps)));
                doneTokens = std::max(doneTokens, int(std::lround(least * double(T))));
            }
            if (stop->requested() || (progress && !progress(doneTokens, T))) {
                *error = QStringLiteral("Cancelled.");
                d->cache.clear();
                return {};
            }
            if (step + 1 == T || std::all_of(done.begin(), done.end(), [](bool v) { return v; })) break;
            d->run(next, B, 1, int(prime.size()) + step, logits.data());
        }
        d->cache.clear();  // the cache of ten variants is large: give it back
    } catch (const std::exception &e) {
        d->cache.clear();
        // a run that was ended by the stop request fails with the runtime's own words for it
        *error = stop->requested() ? QStringLiteral("Cancelled.")
                                   : NativeRuntime::runError(QStringLiteral("Generation"),
                                                             QString::fromLocal8Bit(e.what()), d->cuda);
        return {};
    }
    return out;
#else
    Q_UNUSED(primeIn);
    Q_UNUSED(s);
    Q_UNUSED(progress);
    *error = QStringLiteral("This build has no ONNX Runtime - the native generator is not available.");
    return {};
#endif
}

QVector<QVector<int>> OrpheusGenerator::infill(const QVector<int> &tokens, const QVector<Masked> &maskedIn,
                                               const Settings &s, const std::function<bool(int, int)> &progress,
                                               QString *error) {
    const int B = qMax(1, s.batch);
    QVector<Masked> masked;
    for (const Masked &m : maskedIn)
        if (m.index > 0 && m.index < tokens.size() && m.first <= m.last) masked << m;
    std::sort(masked.begin(), masked.end(), [](const Masked &a, const Masked &c) { return a.index < c.index; });
    if (masked.isEmpty()) return QVector<QVector<int>>(B, tokens);
#ifdef MIDIEDITOR_NATIVE_GENERATOR
    if (!d->session) {
        *error = QStringLiteral("No model loaded.");
        return {};
    }
    const int V = d->vocab;
    const int first = masked.first().index, end = masked.last().index + 1;
    if (end + 1 > kMaxLen) {
        *error = QStringLiteral("The passage is too long for the model (%1 tokens, at most %2).").arg(end).arg(kMaxLen - 1);
        return {};
    }
    QVector<QVector<int>> seqs(B, tokens);
    const std::shared_ptr<OrtShared::Interrupt> stop = d->stop;
    // asked before each long step, as in generate()
    const auto cancelled = [this, &stop, error]() {
        if (!stop->requested()) return false;
        d->cache.clear();
        *error = QStringLiteral("Cancelled.");
        return true;
    };
    try {
        if (cancelled()) return {};
        if (!d->allocate(B, end + 1, error)) return {};
        if (cancelled()) return {};
        std::vector<float> logits(size_t(B) * size_t(V));
        d->prefill(tokens.mid(0, first), logits, s.reference);
        if (cancelled()) return {};
        std::mt19937_64 rng(s.seed);
        std::uniform_real_distribution<double> uni(0.0, 1.0);
        std::vector<int64_t> column(static_cast<size_t>(B));
        int mi = 0;
        for (int pos = first; pos < end; ++pos) {
            if (mi < masked.size() && masked[mi].index == pos) {
                const Masked &m = masked[mi++];
                for (int r = 0; r < B; ++r) {
                    // never two notes of one instrument on one pitch in a chord
                    std::vector<int> chord;
                    for (int k = pos - 1; k >= 0 && !isTime(seqs[r][k]); --k)
                        if (isNote(seqs[r][k])) chord.push_back(seqs[r][k]);
                    std::vector<int> allowed;
                    for (int t = m.first; t <= m.last; ++t)
                        if (std::find(chord.begin(), chord.end(), t) == chord.end()) allowed.push_back(t);
                    if (allowed.empty()) allowed.push_back(tokens[pos]);
                    seqs[r][pos] = sample(logits.data() + size_t(r) * size_t(V), V, s.temperature, s.topP, uni(rng),
                                          allowed);
                }
            }
            if (stop->requested() || (progress && !progress(pos - first + 1, end - first))) {
                *error = QStringLiteral("Cancelled.");
                d->cache.clear();
                return {};
            }
            if (pos + 1 == end) break;
            // One token per run, the known ones too, although logits are only needed
            // in front of a masked token. A stretch of known tokens in one run would
            // save runs, but not give the same pitches: after a cache the model
            // takes several tokens for one row at a time only, and its kernels
            // round a stretch differently from single tokens (logits apart by up
            // to 0.1 with 4-bit weights, 0.002 with float32 ones - enough to turn
            // a draw).
            for (int r = 0; r < B; ++r) column[size_t(r)] = seqs[r][pos];
            d->run(column, B, 1, pos, logits.data());
        }
        d->cache.clear();
    } catch (const std::exception &e) {
        d->cache.clear();
        *error = stop->requested() ? QStringLiteral("Cancelled.")
                                   : NativeRuntime::runError(QStringLiteral("Re-pitching"),
                                                             QString::fromLocal8Bit(e.what()), d->cuda);
        return {};
    }
    return seqs;
#else
    Q_UNUSED(progress);
    *error = QStringLiteral("This build has no ONNX Runtime - the native generator is not available.");
    return {};
#endif
}
