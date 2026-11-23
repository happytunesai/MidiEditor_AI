#ifndef RESOURCESAMPLER_H
#define RESOURCESAMPLER_H

/*
 * MidiCreator (issue #16): one sample of what this
 * machine is doing - CPU, memory, the GPU's utilisation and memory (dedicated
 * and shared, the Task Manager's numbers) - and of the local model servers:
 * the process listening on each watched port plus its child processes (Ollama
 * runs a model in a child process), and the editor's own process, where the
 * models on this PC run. Video memory per process counts every graphics card;
 * the GPU graphs show one card - the one that holds most of the models' video
 * memory, else the one with the most memory. Lives in a worker thread of its own
 * (ResourceMonitorWidget): reading the GPU counters can take a moment.
 * Windows only for now; elsewhere every part reports itself as unavailable.
 */

#include <QList>
#include <QMetaType>
#include <QObject>
#include <QString>
#include <QStringList>

#include <memory>

struct ProcessUse {
    quint32 pid = 0;
    QString name;
    double cpu = 0.0;   ///< percent of the whole machine
    qint64 ram = 0;     ///< working set
    qint64 vram = 0;    ///< dedicated GPU memory
};

struct EndpointUse {
    QString id;
    int port = -1;
    bool listening = false; ///< the server runs (a watched process: it exists)
    bool counts = true;     ///< part of the models' share (the strong area of the graphs)
    quint32 pid = 0;        ///< the process listening on the port (or the watched process)
    QString process;        ///< its executable name
    int processCount = 0;   ///< with child processes
    QList<quint32> pids;    ///< the listener and its children
    double cpu = 0.0;
    qint64 ram = 0;
    qint64 vram = 0;        ///< on every graphics card together
    double gpu = 0.0;       ///< its busiest engine on any graphics card
};

struct ResourceSample {
    bool cpuValid = false;
    double cpu = 0.0;
    int cores = 0;
    bool memoryValid = false;
    qint64 memoryUsed = 0;
    qint64 memoryTotal = 0;
    bool gpuValid = false;
    /** The utilisation was measured over a real interval - not right after
     *  the counters were (re)started, when a rate means nothing. */
    bool gpuRateValid = false;
    QString gpuName;        ///< the graphics card the GPU graphs show
    double gpu = 0.0;
    QString gpuEngine;      ///< the busiest engine's type
    qint64 vramUsed = 0;
    qint64 vramTotal = 0;
    qint64 sharedUsed = 0;
    qint64 sharedTotal = 0;
    double modelsGpu = 0.0; ///< the GPU utilisation of all counted endpoints together, on the shown card
    /** The shown card is another one than in the sample before: the models
     *  moved to it (the card that holds most of their video memory is shown). */
    bool adapterChanged = false;
    QStringList otherGpus;  ///< the other graphics cards (per-process memory counts them all)
    QList<EndpointUse> endpoints;
    QList<ProcessUse> topVram;  ///< the biggest users of dedicated GPU memory, every card together
};
Q_DECLARE_METATYPE(ResourceSample)

class ResourceSampler : public QObject {
    Q_OBJECT

public:
    /** What one endpoint watches. */
    struct Watch {
        QString id;
        int port = -1;      ///< a server on this machine: the process listening here, with its children
        quint32 pid = 0;    ///< instead of a port: exactly this process (the editor itself)
        bool counts = true; ///< part of the models' share
    };

    explicit ResourceSampler(QObject *parent = nullptr);
    ~ResourceSampler() override;

    /** Takes one sample and emits sampled(). Call it in the sampler's thread. */
    void sample(const QList<Watch> &watched);
    /** Starts the measurements anew after a pause: CPU and GPU rates are
     *  averages since the last reading, and one from before the pause would
     *  smear the whole pause into the first point. Call it in the sampler's
     *  thread, before the first sample after the pause. */
    void restart();

signals:
    void sampled(const ResourceSample &sample);

private:
    struct Private;
    std::unique_ptr<Private> d;
};

#endif // RESOURCESAMPLER_H
