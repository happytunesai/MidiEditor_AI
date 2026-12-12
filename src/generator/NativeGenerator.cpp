#include "NativeGenerator.h"

#include "GeneratorLog.h"
#include "NativeRuntime.h"
#include "OrtShared.h"

#include <QDir>
#include <QFileInfo>

#include <algorithm>
#include <cmath>
#include <random>
#include <string>
#include <vector>

#ifdef MIDIEDITOR_NATIVE_GENERATOR
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <onnxruntime_cxx_api.h>
#endif

using namespace MidiTokenizer;

#ifdef MIDIEDITOR_NATIVE_GENERATOR

namespace {

// Input/output names of a session; for every past_key_values input the index
// of the present output that feeds it next time.
struct Io {
    std::vector<std::string> in, out;
    std::vector<const char *> inC, outC;
    std::vector<int> pastFrom;                    // per input, -1 = no cache input
    std::vector<char> cacheOut;                   // per output: an input takes it next time
    std::vector<std::vector<int64_t>> inShape;    // dims as declared (-1 = dynamic)
    int input(const char *name) const {
        for (size_t i = 0; i < in.size(); ++i)
            if (in[i] == name) return int(i);
        return -1;
    }
    int output(const char *name) const {
        for (size_t i = 0; i < out.size(); ++i)
            if (out[i] == name) return int(i);
        return -1;
    }
};

Io ioOf(Ort::Session &s) {
    Io io;
    Ort::AllocatorWithDefaultOptions alloc;
    for (size_t i = 0; i < s.GetInputCount(); ++i) {
        io.in.push_back(s.GetInputNameAllocated(i, alloc).get());
        io.inShape.push_back(s.GetInputTypeInfo(i).GetTensorTypeAndShapeInfo().GetShape());
    }
    for (size_t i = 0; i < s.GetOutputCount(); ++i) io.out.push_back(s.GetOutputNameAllocated(i, alloc).get());
    for (const std::string &n : io.in) {
        int from = -1;
        static const std::string past = "past_key_values";
        if (n.rfind(past, 0) == 0) from = io.output(("present" + n.substr(past.size())).c_str());
        io.pastFrom.push_back(from);
    }
    io.cacheOut.assign(io.out.size(), 0);
    for (int from : io.pastFrom)
        if (from >= 0) io.cacheOut[size_t(from)] = 1;
    for (auto &n : io.in) io.inC.push_back(n.c_str());
    for (auto &n : io.out) io.outC.push_back(n.c_str());
    return io;
}

std::vector<Ort::Value> nulls(size_t n) {
    std::vector<Ort::Value> v;
    v.reserve(n);
    for (size_t i = 0; i < n; ++i) v.emplace_back(nullptr);
    return v;
}

// One run of a model; the outputs in the order of io.out. Without \a card a
// plain run: every output comes back in main memory. On the graphics card that
// would copy the whole cache down after every step and up again for the next
// one, so with \a card the cache outputs are bound to the card's memory and go
// into the next run as they are (app_onnx.py's io_binding); only what the loop
// reads - the hidden states, the logits - comes to main memory.
std::vector<Ort::Value> runModel(Ort::Session &session, const Io &io, std::vector<Ort::Value> &in,
                                 const Ort::MemoryInfo &cpu, const Ort::MemoryInfo *card,
                                 const Ort::RunOptions &options) {
    if (!card) {
        return session.Run(options, io.inC.data(), in.data(), in.size(), io.outC.data(), io.outC.size());
    }
    Ort::IoBinding binding(session);
    // an input in main memory is copied to the card here, one from the card is taken as it is
    for (size_t i = 0; i < in.size(); ++i) binding.BindInput(io.inC[i], in[i]);
    for (size_t o = 0; o < io.out.size(); ++o) binding.BindOutput(io.outC[o], io.cacheOut[o] ? *card : cpu);
    binding.SynchronizeInputs();
    session.Run(options, binding);
    binding.SynchronizeOutputs();
    return binding.GetOutputValues();
}

// \a one - a float tensor for one variant, [1, ...] - for \a batch variants:
// [batch, ...], every row a copy.
Ort::Value repeated(const Ort::Value &one, int batch) {
    const Ort::TensorTypeAndShapeInfo info = one.GetTensorTypeAndShapeInfo();
    std::vector<int64_t> shape = info.GetShape();
    const size_t count = info.GetElementCount();
    shape[0] = batch;
    Ort::AllocatorWithDefaultOptions allocator;
    Ort::Value all = Ort::Value::CreateTensor<float>(allocator, shape.data(), shape.size());
    const float *from = one.GetTensorData<float>();
    float *to = all.GetTensorMutableData<float>();
    for (int b = 0; b < batch; ++b) std::copy_n(from, count, to + size_t(b) * count);
    return all;
}

// True when \a value is a float tensor of exactly \a count elements - what the
// loop reads from it, nothing more and nothing less.
bool floatsOf(const Ort::Value &value, size_t count) {
    const Ort::TensorTypeAndShapeInfo info = value.GetTensorTypeAndShapeInfo();
    return info.GetElementType() == ONNX_TENSOR_ELEMENT_DATA_TYPE_FLOAT && info.GetElementCount() == count;
}

} // namespace

struct NativeGenerator::Private {
    std::unique_ptr<Ort::Session> base;
    std::unique_ptr<Ort::Session> token;
    Io baseIo, tokenIo;
    QString folder;
    UiText deviceNote;
    bool wantedGpu = false;
    bool cuda = false;      // the sessions run on the graphics card
    int deviceCheck = 0;    // the device check the sessions were made after
    int embedding = 1024;
    // never null: a generator nobody gave one to has its own, which is never asked to stop
    std::shared_ptr<OrtShared::Interrupt> stop = std::make_shared<OrtShared::Interrupt>();

    /** After a generation: one short run of each model (a single row from
     *  \a row, nothing cached) that ends by giving back what the sessions'
     *  memory pools still hold of the caches - the peak of a long prompt
     *  stays there otherwise until the model is released. Whatever goes
     *  wrong here only leaves the memory where it was. */
    void giveBackMemory(const Row &row) noexcept {
        if (!base || !token) return;
        try {
            const Ort::RunOptions options = OrtShared::shrinkingRunOptions(cuda);
            Ort::MemoryInfo cpu = Ort::MemoryInfo::CreateCpu(OrtArenaAllocator, OrtMemTypeDefault);
            static float noFloat = 0.0f;
            static int64_t noInt = 0;
            const auto emptyPast = [&cpu](const Io &io) {
                std::vector<Ort::Value> past = nulls(io.in.size());
                for (size_t i = 0; i < io.in.size(); ++i) {
                    if (io.pastFrom[i] < 0) continue;
                    std::vector<int64_t> shape = io.inShape[i];
                    shape[0] = 1;
                    shape[2] = 0;
                    past[i] = Ort::Value::CreateTensor<float>(cpu, &noFloat, 0, shape.data(), shape.size());
                }
                return past;
            };
            std::vector<int64_t> x(row.begin(), row.end());
            const int64_t xShape[3] = {1, 1, int64_t(x.size())};
            std::vector<Ort::Value> in = emptyPast(baseIo);
            in[size_t(baseIo.input("x"))] = Ort::Value::CreateTensor<int64_t>(cpu, x.data(), x.size(), xShape, 3);
            base->Run(options, baseIo.inC.data(), in.data(), in.size(), baseIo.outC.data(), baseIo.outC.size());
            std::vector<float> hidden(size_t(embedding), 0.0f);
            const int64_t hShape[3] = {1, 1, embedding};
            const int64_t xs[2] = {1, 0};
            std::vector<Ort::Value> tin = emptyPast(tokenIo);
            tin[size_t(tokenIo.input("hidden"))] =
                Ort::Value::CreateTensor<float>(cpu, hidden.data(), hidden.size(), hShape, 3);
            tin[size_t(tokenIo.input("x"))] = Ort::Value::CreateTensor<int64_t>(cpu, &noInt, 0, xs, 2);
            token->Run(options, tokenIo.inC.data(), tin.data(), tin.size(), tokenIo.outC.data(), tokenIo.outC.size());
        } catch (...) {
            // the pools keep what they hold; the next run reuses it
        }
    }
};

#else

struct NativeGenerator::Private {
    QString folder;
    UiText deviceNote;
    std::shared_ptr<OrtShared::Interrupt> stop = std::make_shared<OrtShared::Interrupt>();
};

#endif

NativeGenerator::NativeGenerator() : d(new Private) {}

NativeGenerator::~NativeGenerator() = default;

void NativeGenerator::setInterrupt(std::shared_ptr<OrtShared::Interrupt> stop) {
    d->stop = stop ? std::move(stop) : std::make_shared<OrtShared::Interrupt>();
}

bool NativeGenerator::available() {
#ifdef MIDIEDITOR_NATIVE_GENERATOR
    return true;
#else
    return false;
#endif
}

NativeGenerator::Stop NativeGenerator::stopAfter(double quarters, double fromQuarter) {
    Stop stop;
    if (!(quarters > 0.0)) return stop;
    // up, never down: a variant stops after what is asked for, not just before it
    stop.sixteenths = qMax(1, int(std::ceil(quarters * 16.0 - 1e-6)));
    stop.from = fromQuarter >= 0.0 ? qint64(std::llround(fromQuarter * 16.0)) : -1;
    return stop;
}

namespace {

// detokenize()'s reading of one row: false for a row it skips (no event, or a
// parameter out of range); else the event's type and parameters.
bool readEvent(const Row &row, Type *type, int v[kRowSize]) {
    if (!typeOfId(row[0], type)) return false;
    const QVector<ParamRange> &params = paramsOf(*type);
    for (int i = 0; i < params.size() && i + 1 < kRowSize; ++i) {
        const int value = row[1 + i] - params[i].first;
        if (value < 0 || value >= params[i].count) return false;
        v[i] = value;
    }
    return true;
}

// where a clock's stop counts from
qint64 stopOrigin(const NativeGenerator::Clock &clock, const NativeGenerator::Stop &stop) {
    if (stop.from >= 0) return stop.from;
    return clock.firstPitched >= 0 ? clock.firstPitched : 0;
}

} // namespace

NativeGenerator::Clock NativeGenerator::clockAfter(const Rows &prompt) {
    Clock clock;
    for (const Row &row : prompt) {
        Type type;
        int v[kRowSize] = {};
        if (!readEvent(row, &type, v)) continue;
        clock.quarters += v[0];
        clock.at = clock.quarters * 16 + v[1];
    }
    return clock;
}

bool NativeGenerator::advance(Clock &clock, const Row &row, const Stop &stop) {
    Type type;
    int v[kRowSize] = {};
    if (!readEvent(row, &type, v)) return false;
    clock.quarters += v[0];
    clock.at = clock.quarters * 16 + v[1];
    // note parameters: time1, time2, track, channel, ...
    if (clock.firstPitched < 0 && type == Type::Note && v[3] != 9) clock.firstPitched = clock.at;
    if (clock.passed || !stop.active()) return false;
    if (clock.at - stopOrigin(clock, stop) < stop.sixteenths) return false;
    clock.passed = true;
    return true;
}

double NativeGenerator::share(const Clock &clock, const Stop &stop) {
    if (!stop.active()) return 0.0;
    if (clock.passed) return 1.0;
    const double done = double(clock.at - stopOrigin(clock, stop)) / double(stop.sixteenths);
    return qBound(0.0, done, 1.0);
}

bool NativeGenerator::isModelFolder(const QString &dir) {
    const QDir d(dir);
    return !dir.trimmed().isEmpty() && QFileInfo(d.filePath(QStringLiteral("model_base.onnx"))).isFile()
           && QFileInfo(d.filePath(QStringLiteral("model_token.onnx"))).isFile();
}

QString NativeGenerator::loadedFolder() const {
    return d->folder;
}

bool NativeGenerator::usesGpu() const {
#ifdef MIDIEDITOR_NATIVE_GENERATOR
    return d->base && d->cuda;
#else
    return false;
#endif
}

UiText NativeGenerator::deviceNote() const {
    return d->deviceNote;
}

bool NativeGenerator::load(const QString &dir, UiText *error, bool gpu, int deviceCheck) {
#ifdef MIDIEDITOR_NATIVE_GENERATOR
    const QString folder = QDir(dir).absolutePath();
    if (d->base && d->folder == folder && OrtShared::keepLoaded(d->wantedGpu, d->cuda, d->deviceCheck, gpu, deviceCheck))
        return true;
    if (!isModelFolder(folder)) {
        *error = UiText::translate("NativeGenerator", "No model in \"%1\" (it needs model_base.onnx and model_token.onnx).").arg(dir);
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
    // The model loaded so far goes first. Its sessions - and what their memory
    // pools still hold from its last run - would otherwise share the memory
    // with the new ones while they are made: on the graphics card often enough
    // to push the new model onto the processor, in main memory a peak of both.
    // Nothing is loaded until the new sessions stand (a cancel or an error ends
    // with no model).
    d->token.reset();
    d->base.reset();
    d->baseIo = Io();
    d->tokenIo = Io();
    d->folder.clear();
    d->cuda = false;
    d->deviceNote = UiText();
    bool cuda = false;
    // A session's making fails on the processor only (one that fails on the card falls back):
    // the memory that ran out is the card's only once both sessions stand there.
    bool tokenOnCard = false;
    try {
        const QString basePath = QDir(folder).filePath(QStringLiteral("model_base.onnx"));
        const QString tokenPath = QDir(folder).filePath(QStringLiteral("model_token.onnx"));
        const auto stopped = [this]() { return d->stop->requested(); };
        UiText note;
        std::unique_ptr<Ort::Session> base = OrtShared::makeSession(*env, basePath, gpu, &cuda, &note, stopped);
        if (!base || cancelled()) return false;
        std::unique_ptr<Ort::Session> token = OrtShared::makeSession(*env, tokenPath, cuda, &tokenOnCard, &note, stopped);
        if (!token || cancelled()) return false;
        if (cuda && !tokenOnCard) {
            // the cache goes from one model's run to the other's: both run in one
            // place, so the first model follows the second onto the processor
            base.reset();
            base = OrtShared::makeSession(*env, basePath, false, &cuda, nullptr);
            if (cancelled()) return false;
        }
        Io baseIo = ioOf(*base), tokenIo = ioOf(*token);
        if (baseIo.input("x") < 0 || baseIo.output("hidden") < 0 || tokenIo.input("x") < 0
            || tokenIo.input("hidden") < 0 || tokenIo.output("y") < 0) {
            *error = UiText::translate("NativeGenerator", "The model in \"%1\" is not a midi-composer (v2) export.").arg(dir);
            return false;
        }
        // a cache input is [batch, heads, length, head size]: the empty cache of a run's start sets the length
        for (const Io *io : {&baseIo, &tokenIo}) {
            for (size_t i = 0; i < io->in.size(); ++i) {
                if (io->pastFrom[i] >= 0 && io->inShape[i].size() < 3) {
                    *error = UiText::translate("NativeGenerator", "The model in \"%1\" is not a midi-composer (v2) export.").arg(dir);
                    return false;
                }
            }
        }
        const auto hidden = base->GetOutputTypeInfo(size_t(baseIo.output("hidden"))).GetTensorTypeAndShapeInfo().GetShape();
        d->embedding = hidden.size() == 3 && hidden[2] > 0 ? int(hidden[2]) : 1024;
        d->base = std::move(base);
        d->cuda = cuda;
        d->token = std::move(token);
        d->baseIo = std::move(baseIo);
        d->tokenIo = std::move(tokenIo);
        d->folder = folder;
        d->wantedGpu = gpu;
        d->deviceCheck = deviceCheck;
        d->deviceNote = note;
        if (!note.isEmpty()) qCInfo(generatorLog).noquote() << "native: device fallback -" << note.english();
        qCInfo(generatorLog).noquote() << "native: model" << QFileInfo(folder).fileName() << "loaded on the"
                                       << (cuda ? "graphics card" : "processor");
        return true;
    } catch (const std::exception &e) {
        *error = OrtShared::loadError(e, cuda && tokenOnCard);
        return false;
    }
#else
    Q_UNUSED(dir);
    Q_UNUSED(gpu);
    Q_UNUSED(deviceCheck);
    *error = UiText::translate("NativeGenerator", "This build has no ONNX Runtime - the native generator is not available.");
    return false;
#endif
}

QVector<Rows> NativeGenerator::generate(const Rows &prompt, const Settings &s,
                                        const std::function<bool(int)> &progress, UiText *error) {
    QVector<Rows> generated(qMax(1, s.batch));
#ifdef MIDIEDITOR_NATIVE_GENERATOR
    if (!d->base) {
        *error = UiText::translate("NativeGenerator", "No model loaded.");
        return {};
    }
    if (prompt.isEmpty()) {
        *error = UiText::translate("NativeGenerator", "The prompt is empty.");
        return {};
    }
    const std::shared_ptr<OrtShared::Interrupt> stop = d->stop;
    if (stop->requested()) {  // cancelled while the model was loading
        *error = OrtShared::cancelledError();
        return {};
    }
    // However the run ends: once its caches are gone (they live in the block
    // below), the pools give back what they held for them.
    struct GiveBack {
        Private *d;
        Row row;
        ~GiveBack() { d->giveBackMemory(row); }
    } giveBack{d.get(), prompt.first()};
    try {
        // every run of the two models takes these: a stop request ends the one in flight
        const Ort::RunOptions &runOptions = stop->options();
        const int B = qMax(1, s.batch), S = kRowSize, V = kVocab, E = d->embedding;
        const Io &bio = d->baseIo, &tio = d->tokenIo;
        const int bx = bio.input("x"), bHidden = bio.output("hidden");
        const int tHidden = tio.input("hidden"), tx = tio.input("x"), ty = tio.output("y");
        Ort::MemoryInfo cpu = Ort::MemoryInfo::CreateCpu(OrtArenaAllocator, OrtMemTypeDefault);
        // on the graphics card the caches stay there (runModel); s.reference: the plain runs
        Ort::MemoryInfo cardMemory(nullptr);
        if (d->cuda && !s.reference) cardMemory = Ort::MemoryInfo("Cuda", OrtDeviceAllocator, 0, OrtMemTypeDefault);
        const Ort::MemoryInfo *card = d->cuda && !s.reference ? &cardMemory : nullptr;
        static float noFloat = 0.0f;
        static int64_t noInt = 0;
        auto emptyPast = [&](const Io &io, int batch) {
            std::vector<Ort::Value> past = nulls(io.in.size());
            for (size_t i = 0; i < io.in.size(); ++i) {
                if (io.pastFrom[i] < 0) continue;
                std::vector<int64_t> shape = io.inShape[i];
                shape[0] = batch;
                shape[2] = 0;
                past[i] = Ort::Value::CreateTensor<float>(cpu, &noFloat, 0, shape.data(), shape.size());
            }
            return past;
        };

        // the events the model may start; the parameters per event type
        QVector<int> eventIds;
        for (int t = 0; t < kTypes; ++t) {
            const Type type = Type(t);
            if (type == Type::ControlChange && !s.allowControllers) continue;
            if (type == Type::PatchChange && !s.allowPatchChange) continue;
            eventIds << eventId(type);
        }
        eventIds << kEos;
        std::sort(eventIds.begin(), eventIds.end());

        std::vector<Rows> seqs(size_t(B), prompt);
        std::vector<Ort::Value> bpast;
        size_t pastLen = 0;
        std::mt19937 rng(s.seed);
        std::uniform_real_distribution<float> uni(0.0f, 1.0f);
        std::vector<float> p(static_cast<size_t>(V));

        // The stop only watches. A variant that has passed it goes on being
        // computed and drawn for exactly as before, it just keeps no more rows:
        // every variant shares one stream of draws, and how many a step takes
        // depends on the event types of all of them - a variant that turned to
        // padding would change the draws, and with them every other variant.
        // So would leaving the batch (another shape, other kernels). The run
        // ends once no variant writes anything that is kept any more.
        const bool stopping = s.stop.active();
        std::vector<Clock> clocks;
        if (stopping) clocks.assign(size_t(B), clockAfter(prompt));
        std::vector<char> passed(size_t(B), 0);   // rows end with the event that passed the stop
        std::vector<char> ended(size_t(B), 0);    // wrote an end token in some step

        for (int step = 0; step < s.events; ++step) {
            const size_t cur = size_t(seqs[0].size());
            const size_t rows = cur - pastLen;
            // Every variant starts from the same prompt, and equal rows get the same
            // answer from the model: the prompt is read once, and its cache and last
            // hidden state are copied for the others. That takes main memory (the
            // copies are made there), so this one run is a plain one on the card too.
            // The same answer to the last bit, with one exception: ONNX Runtime's
            // 4-bit MatMul takes a matrix's rows in blocks of 128 and has a kernel of
            // its own for a block of a single row, which rounds differently. Where
            // one of the two ways ends in such a block (a prompt of one row among
            // them, where nothing would be saved anyway), every variant reads the
            // prompt itself.
            const bool loneRow = rows % 128 == 1 || (size_t(B) * rows) % 128 == 1;
            const bool shared = step == 0 && B > 1 && !loneRow && !s.reference;
            const int xB = shared ? 1 : B;
            if (step == 0) bpast = emptyPast(bio, xB);
            std::vector<int64_t> x(size_t(xB) * rows * S);
            for (int b = 0; b < xB; ++b)
                for (size_t r = 0; r < rows; ++r)
                    for (int c = 0; c < S; ++c) x[(b * rows + r) * S + c] = seqs[b][int(pastLen + r)][c];
            const int64_t xShape[3] = {xB, int64_t(rows), S};
            std::vector<Ort::Value> in;
            for (size_t i = 0; i < bio.in.size(); ++i) {
                if (int(i) == bx) in.push_back(Ort::Value::CreateTensor<int64_t>(cpu, x.data(), x.size(), xShape, 3));
                else in.push_back(std::move(bpast[i]));
            }
            std::vector<Ort::Value> out = runModel(*d->base, bio, in, cpu, shared ? nullptr : card, runOptions);
            // the hidden states are read as [variants, rows, width]: a model of another make is refused, not read past
            if (!floatsOf(out[size_t(bHidden)], size_t(xB) * rows * size_t(E))) {
                *error = UiText::translate("NativeGenerator", "The model in \"%1\" gives hidden states of another size than a "
                                                              "midi-composer (v2) export.").arg(d->folder);
                return {};
            }
            const float *hid = out[size_t(bHidden)].GetTensorData<float>();
            std::vector<float> hiddenLast(size_t(B) * E);
            for (int b = 0; b < B; ++b)
                std::copy_n(hid + (size_t(shared ? 0 : b) * rows + rows - 1) * E, E, hiddenLast.begin() + size_t(b) * E);
            bpast = nulls(bio.in.size());
            for (size_t i = 0; i < bio.in.size(); ++i) {
                if (bio.pastFrom[i] < 0) continue;
                Ort::Value &present = out[size_t(bio.pastFrom[i])];
                if (shared) bpast[i] = repeated(present, B);
                else bpast[i] = std::move(present);
            }

            // the event's tokens, one at a time
            std::vector<Ort::Value> tpast = emptyPast(tio, B);
            std::vector<Row> next(static_cast<size_t>(B));
            for (Row &r : next) r.fill(kPad);
            std::vector<bool> end(size_t(B), false);
            std::vector<Type> type(size_t(B), Type::Note);
            std::vector<int64_t> last(size_t(B), 0);
            for (int i = 0; i < S; ++i) {
                if (stop->requested()) {
                    *error = OrtShared::cancelledError();
                    return {};
                }
                const int64_t hShape[3] = {B, i == 0 ? 1 : 0, E};
                const int64_t xs[2] = {B, i == 0 ? 0 : 1};
                std::vector<Ort::Value> tin;
                for (size_t k = 0; k < tio.in.size(); ++k) {
                    if (int(k) == tHidden) {
                        tin.push_back(i == 0 ? Ort::Value::CreateTensor<float>(cpu, hiddenLast.data(), hiddenLast.size(), hShape, 3)
                                             : Ort::Value::CreateTensor<float>(cpu, &noFloat, 0, hShape, 3));
                    } else if (int(k) == tx) {
                        tin.push_back(i == 0 ? Ort::Value::CreateTensor<int64_t>(cpu, &noInt, 0, xs, 2)
                                             : Ort::Value::CreateTensor<int64_t>(cpu, last.data(), last.size(), xs, 2));
                    } else {
                        tin.push_back(std::move(tpast[k]));
                    }
                }
                std::vector<Ort::Value> tout = runModel(*d->token, tio, tin, cpu, card, runOptions);
                tpast = nulls(tio.in.size());
                for (size_t k = 0; k < tio.in.size(); ++k)
                    if (tio.pastFrom[k] >= 0) tpast[k] = std::move(tout[size_t(tio.pastFrom[k])]);
                if (!floatsOf(tout[size_t(ty)], size_t(B) * size_t(V))) {
                    *error = UiText::translate("NativeGenerator", "The model in \"%1\" gives logits of another size than a "
                                                                  "midi-composer (v2) export.").arg(d->folder);
                    return {};
                }
                const float *logits = tout[size_t(ty)].GetTensorData<float>();

                for (int b = 0; b < B; ++b) {
                    // allowed tokens - app_onnx.py's mask
                    QVector<int> allowed;
                    if (end[b]) {
                        allowed << kPad;
                    } else if (i == 0) {
                        allowed = eventIds;
                    } else {
                        const QVector<ParamRange> &params = paramsOf(type[b]);
                        if (i > params.size()) {
                            allowed << kPad;
                        } else {
                            const ParamRange range = params[i - 1];
                            const bool channel = range.first == paramsOf(Type::Note)[3].first;
                            for (int v = 0; v < range.count; ++v)
                                if (!channel || !s.disabledChannels.contains(v)) allowed << range.first + v;
                        }
                    }
                    // softmax over the vocabulary, then top-p / top-k among the allowed
                    const float *l = logits + size_t(b) * V;
                    float mx = -INFINITY;
                    for (int v = 0; v < V; ++v) mx = std::max(mx, l[v] / s.temperature);
                    float sum = 0.0f;
                    for (int v = 0; v < V; ++v) sum += (p[size_t(v)] = std::exp(l[v] / s.temperature - mx));
                    std::vector<std::pair<float, int>> cand;
                    cand.reserve(size_t(allowed.size()));
                    for (int id : allowed) cand.push_back({p[size_t(id)] / sum, id});
                    std::stable_sort(cand.begin(), cand.end(), [](const auto &a, const auto &c) { return a.first > c.first; });
                    float before = 0.0f, keep = 0.0f;
                    for (size_t k = 0; k < cand.size(); ++k) {
                        const float pk = cand[k].first;
                        if (before > s.topP || int(k) >= s.topK) cand[k].first = 0.0f;
                        before += pk;
                        keep += cand[k].first;
                    }
                    int pick = cand.front().second;
                    if (keep > 0.0f) {
                        float u = uni(rng) * keep;
                        for (const auto &c : cand) {
                            if (c.first <= 0.0f) continue;
                            pick = c.second;
                            if ((u -= c.first) <= 0.0f) break;
                        }
                    }
                    last[size_t(b)] = pick;
                    next[size_t(b)][i] = pick;
                    if (i == 0 && !end[b]) {
                        if (pick == kEos) end[b] = true;
                        else typeOfId(pick, &type[size_t(b)]);
                    }
                }
                if (i > 0) {
                    bool done = true;
                    for (int b = 0; b < B; ++b)
                        if (!end[b] && paramsOf(type[size_t(b)]).size() != i) done = false;
                    if (done) break;
                }
            }
            for (int b = 0; b < B; ++b) {
                seqs[size_t(b)] << next[size_t(b)];
                if (passed[size_t(b)]) continue;
                generated[b] << next[size_t(b)];
                if (stopping && advance(clocks[size_t(b)], next[size_t(b)], s.stop)) passed[size_t(b)] = 1;
                if (end[size_t(b)]) ended[size_t(b)] = 1;
            }
            pastLen = cur;
            int done = step + 1;
            if (stopping) {
                // with a generous budget the events alone would crawl: the slowest variant's way to the stop
                double least = 1.0;
                for (int b = 0; b < B; ++b)
                    if (!passed[size_t(b)] && !ended[size_t(b)]) least = std::min(least, share(clocks[size_t(b)], s.stop));
                done = std::max(done, int(std::lround(least * double(s.events))));
            }
            if (progress && !progress(done)) {
                *error = OrtShared::cancelledError();
                return {};
            }
            if (std::all_of(end.begin(), end.end(), [](bool e) { return e; })) break;
            // A variant that wrote its end is done too: what follows an end
            // token is not music for the bars asked for, and without this one
            // such variant would keep the run going to its whole budget.
            if (stopping) {
                bool all = true;
                for (int b = 0; b < B; ++b)
                    if (!passed[size_t(b)] && !ended[size_t(b)]) all = false;
                if (all) break;
            }
        }
    } catch (const std::exception &e) {
        // a run that was ended by the stop request fails with the runtime's own words for it
        *error = stop->requested() ? OrtShared::cancelledError()
                                   : NativeRuntime::runError(NativeRuntime::Run::Generation, OrtShared::errorText(e),
                                                             d->cuda);
        return {};
    }
    return generated;
#else
    Q_UNUSED(prompt);
    Q_UNUSED(s);
    Q_UNUSED(progress);
    *error = UiText::translate("NativeGenerator", "This build has no ONNX Runtime - the native generator is not available.");
    return {};
#endif
}
