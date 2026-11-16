#ifndef NATIVEBACKEND_H
#define NATIVEBACKEND_H

/*
 * MidiCreator (issue #16): midi-composer on this PC,
 * inside the editor (NativeGenerator, ONNX Runtime) - the third backend next to
 * the Space (MidiComposerBackend) and Orpheus. Same requests, same signals, the
 * same result: 8 variants as MIDI files of prompt + continuation, made from the
 * tokens exactly as the Space would make them (MidiTokenizer). No network, no
 * quota; the request's model names one of NativeModels::installed() - the
 * user downloads or adds them (NativeModelsDialog).
 */

#include "MidiComposerBackend.h"

#include <QElapsedTimer>
#include <QObject>
#include <QPointer>
#include <QString>

#include <atomic>
#include <memory>

class NativeGenerator;
class QThread;

class NativeBackend : public QObject {
    Q_OBJECT

public:
    /** The first version's single name - now the first installed model. */
    static const char *const kModelName;
    /** "<name> (native)", "<folder> (native, own)" or kModelName - of the
     *  midi-composer family (native Orpheus models go to the OrpheusBackend). */
    static bool isNativeModel(const QString &model);
    /** Built with ONNX Runtime? */
    static bool available();
    /** Drum kit name (the Space's list) -> its program, -1 for "None"/unknown. */
    static int drumKitProgram(const QString &name);

    explicit NativeBackend(QObject *parent = nullptr);
    ~NativeBackend() override;

    /** Starts one generation (8 variants) with the model request.model names.
     *  Emits finished() or failed(). */
    void start(const MidiComposerBackend::Request &request);
    void cancel();
    bool isRunning() const;
    /** Lets go of the loaded model and its memory (the graphics card's too);
     *  the next run loads it again. A run in progress keeps its own model
     *  until it ends. */
    void releaseModel();
    /** A model is loaded, or a run is using one. */
    bool holdsModel() const;

signals:
    void statusChanged(const QString &text);
    void progressChanged(int percent);
    void finished(const QList<QByteArray> &variants, qint64 elapsedMs, qint64 seed);
    void failed(const QString &error);

private:
    void waitForWorker();

    std::shared_ptr<NativeGenerator> _generator;
    QPointer<QThread> _worker;
    std::shared_ptr<std::atomic<bool>> _cancel;
    int _generation = 0;
    bool _running = false;
    QElapsedTimer _timer;
};

#endif // NATIVEBACKEND_H
