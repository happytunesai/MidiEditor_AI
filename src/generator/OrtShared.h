#ifndef ORTSHARED_H
#define ORTSHARED_H

/*
 * MidiCreator (issue #16): what the models that run inside the editor on ONNX
 * Runtime share - the generators (midi-composer, Orpheus), the transcriber and
 * the beat tracker.
 *
 * - env(): the ONE ONNX Runtime environment of the process, with the
 *   runtime's telemetry events switched off. Microsoft's builds of the
 *   runtime report sessions and errors to Windows' diagnostic data unless
 *   they are told not to; a model on this PC must not report anything.
 * - Interrupt: the stop request of one job. The job's steps ask it, and it
 *   ends a model run that is in flight (ONNX Runtime looks at it between two
 *   operations of the model), so a cancel does not wait for a prefill or a
 *   decoding step to come back.
 * - Lane: the worker thread of a backend. One job at a time, and the owner's
 *   thread never waits for one: a job that is started while the cancelled one
 *   before it is still in its last step follows it when that thread ends.
 * - makeSession(): a model's session made the same way for every model - on
 *   the graphics card when asked, else (and when the card fails) on the
 *   processor, with the reason - with one thread pool setting for all of them.
 * - KvCache: the in-place key/value cache of the models with
 *   GroupQueryAttention (Orpheus, MuScriptor), in main or video memory.
 * - shrinkingRunOptions(): the options of a last run that gives the memory a
 *   session's pools still hold back to the system.
 *
 * Header only: every target that compiles a generator has it without another
 * source file. The parts that need ONNX Runtime exist only in a build with it
 * (MIDIEDITOR_NATIVE_GENERATOR), like the generators' own.
 */

#include "../UiText.h"

#include <QByteArrayView>
#include <QDeadlineTimer>
#include <QObject>
#include <QPointer>
#include <QString>
#include <QStringDecoder>
#include <QThread>
#include <QtGlobal>

#include <algorithm>
#include <atomic>
#include <cstdlib>
#include <exception>
#include <functional>
#include <memory>
#include <mutex>
#include <string>
#include <utility>
#include <vector>

#ifdef MIDIEDITOR_NATIVE_GENERATOR
#include "NativeRuntime.h"

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <onnxruntime_cxx_api.h>
#endif

namespace OrtShared {

/** How long the end of a backend (the editor quitting) waits for its worker
 *  after asking it to stop. A run in the model ends well within it; only a
 *  model that is still being loaded takes longer, and quitting does not wait
 *  for that. */
constexpr int kShutdownWaitMs = 1500;

// ---- pure helpers (unit-tested without ONNX Runtime) -----------------------

/** The threads a model's session computes with on a processor with
 *  \a physicalCores cores: one less, so the editor's own threads (the window,
 *  playback) always find a core that is not busy with the model; at least one.
 *  \a setForTest: a value set for testing (MIDIEDITOR_ORT_THREADS), 0 = the
 *  runtime's own choice (one per core), below 0 = not set. Returns 0 for the
 *  runtime's own choice. */
inline int intraOpThreads(int physicalCores, int setForTest = -1) {
    if (setForTest >= 0) return setForTest;
    return qMax(1, physicalCores - 1);
}

/** The runtime's error text. ONNX Runtime writes UTF-8 (file names with
 *  accents included); a text that is no valid UTF-8 comes from somewhere else
 *  in the system and is read in the local code page instead. */
inline QString errorText(const char *raw) {
    if (!raw) return QString();
    // Stateless: a decoder with state keeps a sequence cut off at the end for a next
    // chunk that never comes - no error, the bytes are just dropped ("caf\xe9" would read
    // "caf"). The whole text is here at once, so an unfinished sequence is invalid too.
    QStringDecoder utf8(QStringDecoder::Utf8, QStringDecoder::Flag::Stateless);
    const QString text = utf8(QByteArrayView(raw));
    if (!utf8.hasError()) return text;
    return QString::fromLocal8Bit(raw);
}
inline QString errorText(const std::exception &e) {
    return errorText(e.what());
}

/*
 * Messages (Phase 54): what the models on this PC report is UiText (see
 * NativeRuntime.h) - english() for the AI, tool results and logs, display()
 * for a widget. Context "OrtShared" for the sentences of this header.
 */

/** What a model that was to run on the graphics card says when it runs on
 *  the processor instead, \a why being the card's error (the runtime's words). */
inline UiText cpuFallbackNote(const QString &why) {
    //: %1 is ONNX Runtime's error message
    return UiText::translate("OrtShared", "The graphics card could not be used (%1) - running on the processor.").arg(why);
}

/** The same when the model's weights fit on the card but its cache of
 *  \a megabytes does not. */
inline UiText cacheFallbackNote(double megabytes) {
    return UiText::translate("OrtShared", "The graphics card has not enough memory for the model's cache (%1 MB) - "
                                          "running on the processor.")
        .arg(megabytes, 'f', 0);
}

/** The error of a job's step that saw the job's stop request. */
inline UiText cancelledError() {
    return UiText::translate("OrtShared", "Cancelled.").withKind(UiErrorKind::Cancelled);
}

/** The memory pools a run gives back at its end (the run option
 *  memory.enable_memory_arena_shrinkage): main memory always, the graphics
 *  card's only for a session on it - naming a pool the session does not have
 *  fails the run. */
inline const char *shrinkDevices(bool cuda) {
    return cuda ? "cpu:0;gpu:0" : "cpu:0";
}

/** Whether a model that is loaded from the folder asked for serves a run as
 *  it is: it was loaded for the same device choice (\a wantedGpuAtLoad vs
 *  \a wantGpu), and - when it fell back to the processor although the
 *  graphics card was wanted (\a onCard false) - the device check has not been
 *  run again since its load (\a checkAtLoad vs \a checkNow,
 *  NativeDevice::checkSerial()). A new check may follow freed video memory or
 *  an install; the card is tried again then instead of staying on the
 *  processor for the rest of the session. */
inline bool keepLoaded(bool wantedGpuAtLoad, bool onCard, int checkAtLoad, bool wantGpu, int checkNow) {
    if (wantedGpuAtLoad != wantGpu) return false;
    return !(wantGpu && !onCard && checkNow != checkAtLoad);
}

#ifdef MIDIEDITOR_NATIVE_GENERATOR

/** The process's environment, made at the first call: nullptr with the reason
 *  when the runtime is not installed or does not start. Brings the runtime's
 *  DLL into the process first (NativeRuntime) - nothing of ONNX Runtime may be
 *  touched before that. Thread-safe. */
inline Ort::Env *env(UiText *error) {
    if (!NativeRuntime::ensureLoaded(error)) return nullptr;
    static std::mutex mutex;
    // Never destroyed: the environment has to outlive every session, and at
    // quit a worker that is still loading a model may be inside one.
    static Ort::Env *shared = nullptr;
    std::lock_guard<std::mutex> lock(mutex);
    if (!shared) {
        try {
            auto made = std::make_unique<Ort::Env>(ORT_LOGGING_LEVEL_WARNING, "MidiEditor");
            // before the first session: an environment that cannot be silenced is not used
            made->DisableTelemetryEvents();
            shared = made.release();
        } catch (const std::exception &e) {
            //: %1 is ONNX Runtime's error message
            if (error) *error = UiText::translate("OrtShared", "ONNX Runtime does not start: %1").arg(errorText(e));
            return nullptr;
        }
    }
    return shared;
}

/** A model file's path as the runtime takes it. */
inline std::basic_string<ORTCHAR_T> ortPath(const QString &path) {
#ifdef _WIN32
    return path.toStdWString();
#else
    return path.toStdString();
#endif
}

/** The options every session of a model on this PC is made with: the full
 *  graph optimisation, and a thread pool that leaves the editor room. The
 *  worker thread's low priority does not reach the runtime's own threads, and
 *  by default the runtime takes a thread per core that keeps spinning between
 *  two operations - the window and the playback would compete with all of
 *  them. Only how the work is spread changes: each result is computed the
 *  same way. */
inline Ort::SessionOptions sessionOptions() {
    Ort::SessionOptions options;
    options.SetGraphOptimizationLevel(GraphOptimizationLevel::ORT_ENABLE_ALL);
    bool set = false;
    const int wanted = qEnvironmentVariableIntValue("MIDIEDITOR_ORT_THREADS", &set);
    const int threads = intraOpThreads(NativeRuntime::physicalCores(), set ? qMax(0, wanted) : -1);
    if (threads > 0) options.SetIntraOpNumThreads(threads);
    // (onnxruntime_session_options_config_keys.h: kOrtSessionOptionsConfigAllowIntraOpSpinning)
    options.AddConfigEntry("session.intra_op.allow_spinning", "0");
    return options;
}

/** The memory pool's growth on the graphics card: 0 = to the next power of two
 *  (the runtime's default), 1 = by exactly what a request asks for. */
constexpr int kCudaArenaExtendStrategy = 0;

/** Puts the graphics card in front of \a options. Its memory pool keeps the
 *  runtime's default growth, to the next power of two: grown by exactly what a
 *  request asks for, every token of a long generation - whose attention works
 *  over one more position each step - asked a little more than the step before,
 *  no block given back by the previous step was large enough, and the pool laid
 *  out a new one each time. Over a few thousand tokens that piled up gigabytes
 *  beside the cache until the card ran out (Orpheus large, ten variants, 15 of
 *  16 GB). What a run leaves unused is still given back after it
 *  (shrinkingRunOptions). Throws when the CUDA provider cannot be used. */
inline void appendCuda(Ort::SessionOptions &options) {
    OrtCUDAProviderOptions cuda;
    cuda.device_id = 0;
    cuda.arena_extend_strategy = kCudaArenaExtendStrategy;
    options.AppendExecutionProvider_CUDA(cuda);
}

/** A session for the model at \a path. With \a gpu on the graphics card; when
 *  that fails - its provider does not load, the model does not fit into the
 *  card's free memory - on the processor, and \a note says why. \a cuda tells
 *  where it runs. \a stop is asked before the second attempt (a session
 *  cannot be stopped while it is made): nullptr when it says stop. Throws
 *  what the processor's attempt throws. */
inline std::unique_ptr<Ort::Session> makeSession(Ort::Env &env, const QString &path, bool gpu, bool *cuda,
                                                 UiText *note, const std::function<bool()> &stop = {}) {
    if (cuda) *cuda = false;
    const std::basic_string<ORTCHAR_T> file = ortPath(path);
    if (gpu) {
        try {
            Ort::SessionOptions options = sessionOptions();
            appendCuda(options);
            auto session = std::make_unique<Ort::Session>(env, file.c_str(), options);
            if (cuda) *cuda = true;
            return session;
        } catch (const std::exception &e) {
            if (note) *note = cpuFallbackNote(errorText(e));
        }
        if (stop && stop()) return nullptr;
    }
    Ort::SessionOptions options = sessionOptions();
    return std::make_unique<Ort::Session>(env, file.c_str(), options);
}

/** What a load failed for: a model, or the beat tracker (a sentence each). */
enum class Loaded { Model, BeatTracker };

/** A load that failed with \a e: in plain words with the way out when memory
 *  ran out, else "The model could not be loaded: ..." (\a what: "The beat
 *  tracker could not be loaded: ..."). */
inline UiText loadError(const std::exception &e, bool cuda, Loaded what = Loaded::Model) {
    const QString raw = errorText(e);
    if (NativeRuntime::isOutOfMemory(raw)) return NativeRuntime::runError(NativeRuntime::Run::Loading, raw, cuda);
    //: %1 is ONNX Runtime's error message
    if (what == Loaded::BeatTracker) return UiText::translate("OrtShared", "The beat tracker could not be loaded: %1").arg(raw);
    //: %1 is ONNX Runtime's error message
    return UiText::translate("OrtShared", "The model could not be loaded: %1").arg(raw);
}

/** Options for one last, short run of a session that ends by giving what its
 *  memory pools hold beyond what is in use back to the system. The pools
 *  otherwise keep the largest amount a run ever needed until the model is
 *  released - gigabytes after a long prompt, idle in main or video memory.
 *  Not for every run: the next run would have to ask the system again. */
inline Ort::RunOptions shrinkingRunOptions(bool cuda) {
    Ort::RunOptions options;
    // (onnxruntime_run_options_config_keys.h: kOrtRunOptionsConfigEnableMemoryArenaShrinkage)
    options.AddConfigEntry("memory.enable_memory_arena_shrinkage", shrinkDevices(cuda));
    return options;
}

/** The key/value cache of a model with GroupQueryAttention that writes its
 *  cache in place: per past input one buffer, bound as that input AND as its
 *  present output - in main memory, or in the graphics card's when the
 *  session runs there (else every step would copy the cache). The buffers are
 *  made by the session's own allocator on the card, so the cache has to go
 *  before the session (declare it after the session). */
class KvCache {
public:
    KvCache() = default;
    KvCache(const KvCache &) = delete;
    KvCache &operator=(const KvCache &) = delete;
    ~KvCache() { reset(); }

    /** The buffers go where \a session runs: its allocator on the graphics
     *  card when \a cuda (throws what the runtime throws), else main memory.
     *  Frees what was held. */
    void attach(Ort::Session &session, bool cuda) {
        reset();
        if (cuda) _gpu = std::make_unique<Ort::Allocator>(session, Ort::MemoryInfo("Cuda", OrtDeviceAllocator, 0,
                                                                                  OrtMemTypeDefault));
        _cuda = cuda;
    }
    /** Frees the buffers and lets go of the session's allocator. */
    void reset() noexcept {
        clear();
        _gpu.reset();
        _cuda = false;
    }
    /** \a count buffers of \a bytes each (in main memory as zero pages, which
     *  are only touched where they are written); false when one cannot be had -
     *  then nothing is held. */
    bool allocate(size_t count, size_t bytes) {
        clear();
        for (size_t i = 0; i < count; ++i) {
            void *data = nullptr;
            if (_cuda) {
                try {
                    data = _gpu ? _gpu->Alloc(bytes) : nullptr;
                } catch (const std::exception &) {
                    data = nullptr;
                }
            } else {
                data = std::calloc(1, bytes);
            }
            if (!data) {
                clear();
                return false;
            }
            _data.push_back(static_cast<char *>(data));
        }
        _bytes = bytes;
        return true;
    }
    /** Frees the buffers (the allocator stays). */
    void clear() noexcept {
        for (char *data : _data) {
            if (_cuda && _gpu) {
                try {
                    _gpu->Free(data);
                } catch (...) {
                    // the runtime refuses to take it back: nothing else can be done with it
                }
            } else {
                std::free(data);
            }
        }
        _data.clear();
        _bytes = 0;
    }
    /** On the graphics card: what the session's memory pool holds without using
     *  it (its statistics: TotalAllocated - InUse) - room a run gets without the
     *  card giving anything more. 0 in main memory or when the pool does not say. */
    size_t idleBytes() const {
        if (!_cuda || !_gpu) return 0;
        try {
            const Ort::KeyValuePairs stats = _gpu->GetStats();
            const char *total = stats.GetValue("TotalAllocated");
            const char *inUse = stats.GetValue("InUse");
            if (!total || !inUse) return 0;
            const unsigned long long t = std::strtoull(total, nullptr, 10);
            const unsigned long long u = std::strtoull(inUse, nullptr, 10);
            return t > u ? size_t(t - u) : 0;
        } catch (...) {
            return 0;
        }
    }
    bool empty() const { return _data.empty(); }
    size_t count() const { return _data.size(); }
    size_t bytes() const { return _bytes; }
    bool onCard() const { return _cuda; }
    char *data(size_t i) const { return _data[i]; }
    /** Where the buffers are, for the tensors over them. */
    Ort::MemoryInfo memory() const {
        return _cuda ? Ort::MemoryInfo("Cuda", OrtDeviceAllocator, 0, OrtMemTypeDefault)
                     : Ort::MemoryInfo::CreateCpu(OrtDeviceAllocator, OrtMemTypeDefault);
    }
    /** Binds buffer i as \a past[i] and as \a present[i] to \a io: a tensor of
     *  \a shape (\a rank dimensions, \a type) over its first \a used bytes. The
     *  tensors go into \a keep, which has to live as long as the binding. */
    void bind(Ort::IoBinding &io, const std::vector<std::string> &past, const std::vector<std::string> &present,
              const int64_t *shape, size_t rank, ONNXTensorElementDataType type, size_t used,
              std::vector<Ort::Value> *keep) const {
        const Ort::MemoryInfo where = memory();
        keep->reserve(keep->size() + _data.size());
        for (size_t i = 0; i < _data.size() && i < past.size() && i < present.size(); ++i) {
            keep->push_back(Ort::Value::CreateTensor(where, _data[i], used, shape, rank, type));
            io.BindInput(past[i].c_str(), keep->back());
            io.BindOutput(present[i].c_str(), keep->back());
        }
    }

private:
    std::unique_ptr<Ort::Allocator> _gpu;
    std::vector<char *> _data;
    size_t _bytes = 0;
    bool _cuda = false;
};

/** "Not enough graphics card memory for the model's cache (N MB)" - or main
 *  memory without \a cuda -, with \a shorterPromptFits that a shorter prompt
 *  would fit, and the way out (NativeRuntime::memoryHint()). One whole
 *  sentence per case. */
inline UiText cacheMemoryError(bool cuda, double megabytes, bool shorterPromptFits = false) {
    UiText text;
    //: %1 the cache's size, %2 what to do (a whole sentence)
    if (cuda && shorterPromptFits) text = UiText::translate("OrtShared", "Not enough graphics card memory for the model's cache (%1 MB) - a shorter prompt would fit. %2");
    //: %1 the cache's size, %2 what to do (a whole sentence)
    else if (cuda) text = UiText::translate("OrtShared", "Not enough graphics card memory for the model's cache (%1 MB). %2");
    //: %1 the cache's size, %2 what to do (a whole sentence)
    else if (shorterPromptFits) text = UiText::translate("OrtShared", "Not enough main memory for the model's cache (%1 MB) - a shorter prompt would fit. %2");
    //: %1 the cache's size, %2 what to do (a whole sentence)
    else text = UiText::translate("OrtShared", "Not enough main memory for the model's cache (%1 MB). %2");
    return text.arg(megabytes, 'f', 0).arg(NativeRuntime::memoryHint(cuda));
}

#endif // MIDIEDITOR_NATIVE_GENERATOR

class Interrupt {
public:
    Interrupt() = default;
    Interrupt(const Interrupt &) = delete;
    Interrupt &operator=(const Interrupt &) = delete;

    /** Stops the job, from any thread: its next question gets a yes, and a
     *  model run in flight ends with an error. Stays set - a job has its own. */
    void request() {
        _requested.store(true);
#ifdef MIDIEDITOR_NATIVE_GENERATOR
        std::lock_guard<std::mutex> lock(_mutex);
        if (_options) endRuns();
#endif
    }

    bool requested() const { return _requested.load(); }

#ifdef MIDIEDITOR_NATIVE_GENERATOR
    /** What every Session::Run of the job is given, so that request() reaches
     *  into it. Made at the first call (the runtime is in the process by
     *  then); throws what ONNX Runtime throws. */
    const Ort::RunOptions &options() {
        std::lock_guard<std::mutex> lock(_mutex);
        if (!_options) {
            _options = std::make_unique<Ort::RunOptions>();
            if (_requested.load()) endRuns();  // asked before the first run
        }
        return *_options;
    }
#endif

private:
    std::atomic<bool> _requested{false};
#ifdef MIDIEDITOR_NATIVE_GENERATOR
    void endRuns() noexcept {
        try {
            _options->SetTerminate();
        } catch (...) {
            // the flag is set all the same: the job's next question ends it
        }
    }

    std::mutex _mutex;  // request() from one thread, the first options() from another
    std::unique_ptr<Ort::RunOptions> _options;
#endif
};

class Lane {
public:
    /** Hands a call to the owner's thread. It is dropped when the owner is
     *  gone by then, so a job may outlive its owner. */
    using Post = std::function<void(std::function<void()>)>;
    /** A job: runs on the worker thread and reports through \a post only -
     *  nothing of the owner is touched from there. */
    using Job = std::function<void(const Post &post)>;

    /** \a owner: whom the jobs report to; the lane is used in its thread and
     *  ends before it does (the owner holds it). */
    explicit Lane(QObject *owner) : _owner(owner), _relay(new QObject, &Lane::releaseRelay) {}
    Lane(const Lane &) = delete;
    Lane &operator=(const Lane &) = delete;
    ~Lane() { dropWaiting(); }

    /** Runs \a job on a worker thread: at once, or - without waiting here -
     *  as soon as the job before it has ended. \a stop is the job's own. */
    void start(std::shared_ptr<Interrupt> stop, Job job) {
        dropWaiting();
        if (!_owner) return;
        const std::shared_ptr<QObject> relay = _relay;
        const QPointer<QObject> owner = _owner;
        QThread *thread = QThread::create([relay, owner, job = std::move(job)]() {
            job([relay, owner](std::function<void()> call) {
                // The relay belongs to the jobs as much as to the lane, so there is
                // always an object to post to; whether the owner still listens is
                // looked at in its own thread.
                QMetaObject::invokeMethod(relay.get(), [owner, call = std::move(call)]() {
                    if (owner) call();
                }, Qt::QueuedConnection);
            });
        });
        // The thread's own signal says that it has ended (QThread::isFinished()
        // turns true only after it), and it arrives here before the thread
        // object is given up.
        QObject::connect(thread, &QThread::finished, _owner.data(), [this, thread]() { advance(thread); });
        QObject::connect(thread, &QThread::finished, thread, &QObject::deleteLater);
        if (isActive()) {
            _waiting = thread;
            _waitingStop = std::move(stop);
            return;
        }
        _active = thread;
        _activeStop = std::move(stop);
        thread->start(QThread::LowPriority);
    }

    /** Asks the job on the thread to stop and forgets the one waiting for it. */
    void cancel() {
        dropWaiting();
        if (_activeStop) _activeStop->request();
    }

    /** A job is on the worker thread (its last step included). */
    bool isActive() const { return !_active.isNull(); }
    /** The job on the worker thread was asked to stop and has not ended yet. */
    bool isStopping() const { return isActive() && _activeStop && _activeStop->requested(); }
    /** \a stopped is called in the owner's thread when a job that was asked to
     *  stop has ended and none follows it. */
    void onStopped(std::function<void()> stopped) { _stopped = std::move(stopped); }

    /** For the owner's end: cancel(), then at most \a waitMs for the thread.
     *  A job that takes longer (a model that is still being loaded cannot be
     *  stopped) is left to end on its own - it reports to nobody then. */
    void shutdown(int waitMs) {
        cancel();
        if (QThread *thread = _active.data()) thread->wait(QDeadlineTimer(qint64(waitMs)));
    }

private:
    static void releaseRelay(QObject *relay) {
        // the last reference may go on a worker thread
        if (relay->thread() == QThread::currentThread()) delete relay;
        else relay->deleteLater();
    }

    /** \a ended has run its job to the end (called in the owner's thread). */
    void advance(QThread *ended) {
        if (_active.data() != ended) return;
        _active.clear();
        const bool stopped = _activeStop && _activeStop->requested();
        _activeStop.reset();
        if (QThread *next = _waiting.data()) {
            _waiting.clear();
            _active = next;
            _activeStop = std::move(_waitingStop);
            _waitingStop.reset();
            next->start(QThread::LowPriority);
            return;
        }
        if (stopped && _stopped) _stopped();
    }

    void dropWaiting() {
        if (QThread *thread = _waiting.data()) delete thread;  // never started: nothing runs in it
        _waiting.clear();
        _waitingStop.reset();
    }

    QPointer<QObject> _owner;
    std::shared_ptr<QObject> _relay;
    QPointer<QThread> _active;                 ///< started, and its end has not been seen yet
    std::shared_ptr<Interrupt> _activeStop;
    QPointer<QThread> _waiting;                ///< made, starts when _active has ended
    std::shared_ptr<Interrupt> _waitingStop;
    std::function<void()> _stopped;
};

} // namespace OrtShared

#endif // ORTSHARED_H
