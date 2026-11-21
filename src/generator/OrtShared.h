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
 *
 * Header only: every target that compiles a generator has it without another
 * source file. The parts that need ONNX Runtime exist only in a build with it
 * (MIDIEDITOR_NATIVE_GENERATOR), like the generators' own.
 */

#include <QDeadlineTimer>
#include <QObject>
#include <QPointer>
#include <QString>
#include <QThread>

#include <atomic>
#include <exception>
#include <functional>
#include <memory>
#include <mutex>
#include <utility>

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

#ifdef MIDIEDITOR_NATIVE_GENERATOR

/** The process's environment, made at the first call: nullptr with the reason
 *  when the runtime is not installed or does not start. Brings the runtime's
 *  DLL into the process first (NativeRuntime) - nothing of ONNX Runtime may be
 *  touched before that. Thread-safe. */
inline Ort::Env *env(QString *error) {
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
            if (error) *error = QStringLiteral("ONNX Runtime does not start: %1").arg(QString::fromUtf8(e.what()));
            return nullptr;
        }
    }
    return shared;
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
