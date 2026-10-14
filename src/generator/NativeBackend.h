#ifndef NATIVEBACKEND_H
#define NATIVEBACKEND_H

/*
 * Experimental MidiCreator (issue #16, playground): midi-composer on this PC,
 * inside the editor (NativeGenerator, ONNX Runtime) - the third backend next to
 * the Space (MidiComposerBackend) and Orpheus. Same requests, same signals, the
 * same result: 8 variants as MIDI files of prompt + continuation, made from the
 * tokens exactly as the Space would make them (MidiTokenizer). No network, no
 * quota; the model folder comes from the settings (Generator/native_model_dir).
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
    /** The model name in the panels and the tools. */
    static const char *const kModelName;
    static bool isNativeModel(const QString &model);
    /** Built with ONNX Runtime? */
    static bool available();
    /** Drum kit name (the Space's list) -> its program, -1 for "None"/unknown. */
    static int drumKitProgram(const QString &name);

    explicit NativeBackend(QObject *parent = nullptr);
    ~NativeBackend() override;

    void setModelFolder(const QString &dir);
    QString modelFolder() const;

    /** Starts one generation (8 variants). Emits finished() or failed(). */
    void start(const MidiComposerBackend::Request &request);
    void cancel();
    bool isRunning() const;

signals:
    void statusChanged(const QString &text);
    void progressChanged(int percent);
    void finished(const QList<QByteArray> &variants, qint64 elapsedMs, qint64 seed);
    void failed(const QString &error);

private:
    void waitForWorker();

    std::shared_ptr<NativeGenerator> _generator;
    QString _folder;
    QPointer<QThread> _worker;
    std::shared_ptr<std::atomic<bool>> _cancel;
    int _generation = 0;
    bool _running = false;
    QElapsedTimer _timer;
};

#endif // NATIVEBACKEND_H
