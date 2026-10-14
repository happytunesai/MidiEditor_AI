#ifndef RESOURCESAMPLER_H
#define RESOURCESAMPLER_H

/*
 * Experimental MidiCreator (issue #16, playground): one sample of what this
 * machine is doing - CPU, memory, the GPU's utilisation and memory (dedicated
 * and shared, the Task Manager's numbers) - and of the local model servers:
 * the process listening on each watched port plus its child processes (Ollama
 * runs a model in a child process). Lives in a worker thread of its own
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
    bool listening = false;
    quint32 pid = 0;        ///< the process listening on the port
    QString process;        ///< its executable name
    int processCount = 0;   ///< with child processes
    QList<quint32> pids;    ///< the listener and its children
    double cpu = 0.0;
    qint64 ram = 0;
    qint64 vram = 0;
    double gpu = 0.0;
};

struct ResourceSample {
    bool cpuValid = false;
    double cpu = 0.0;
    int cores = 0;
    bool memoryValid = false;
    qint64 memoryUsed = 0;
    qint64 memoryTotal = 0;
    bool gpuValid = false;
    QString gpuName;
    double gpu = 0.0;
    QString gpuEngine;      ///< the busiest engine's type
    qint64 vramUsed = 0;
    qint64 vramTotal = 0;
    qint64 sharedUsed = 0;
    qint64 sharedTotal = 0;
    double modelsGpu = 0.0; ///< the GPU utilisation of all watched servers together
    QList<EndpointUse> endpoints;
    QList<ProcessUse> topVram;  ///< the biggest users of dedicated GPU memory
};
Q_DECLARE_METATYPE(ResourceSample)

class ResourceSampler : public QObject {
    Q_OBJECT

public:
    explicit ResourceSampler(QObject *parent = nullptr);
    ~ResourceSampler() override;

    /** Takes one sample and emits sampled(). \a ids and \a ports are the
     *  watched local servers (same length). Call it in the sampler's thread. */
    void sample(const QStringList &ids, const QList<int> &ports);

signals:
    void sampled(const ResourceSample &sample);

private:
    struct Private;
    std::unique_ptr<Private> d;
};

#endif // RESOURCESAMPLER_H
