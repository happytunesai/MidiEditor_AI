#ifndef RESOURCEMONITORWIDGET_H
#define RESOURCEMONITORWIDGET_H

/*
 * MidiCreator (issue #16): a task manager for local
 * models, a tab inside the MidiPilot dock. Graphs of the last two minutes for
 * CPU, memory, GPU utilisation, dedicated GPU memory (VRAM) and shared GPU
 * memory - the light area is the whole machine, the strong one the local
 * model servers. Below them the servers the editor talks to (midi-composer,
 * Orpheus, MidiPilot's connection, Ollama): running or not, process, CPU,
 * RAM, VRAM, GPU, and the models Ollama keeps loaded; and the processes that
 * hold the most video memory. Samples once a second in a worker thread, only
 * while the dock is open.
 */

#include "ResourceSampler.h"
#include "ResourceStats.h"

#include <QElapsedTimer>
#include <QHash>
#include <QList>
#include <QSet>
#include <QUrl>
#include <QWidget>

class QLabel;
class QPushButton;
class QNetworkAccessManager;
class QThread;
class QTimer;
class UsageGraph;

class ResourceMonitorWidget : public QWidget {
    Q_OBJECT

public:
    explicit ResourceMonitorWidget(QWidget *parent = nullptr);
    ~ResourceMonitorWidget() override;

    /** Samples while \a active (MainWindow: while the MidiPilot dock is open). */
    void setActive(bool active);

private:
    struct Endpoint {
        QString id;
        QString label;
        QUrl url;
        bool ollama = false;
        QString remoteNote;   ///< shown for a server that is not on this machine
        /// A local copy's usual port, probed while the URL points elsewhere:
        /// shown under that endpoint (the id it belongs to) - a server that
        /// runs here but is not used.
        QString companionOf;
        QString hint;         ///< what to set to use it
    };

    void buildUi();
    void reloadEndpoints();
    void requestSample();
    void onSample(const ResourceSample &sample);
    void pollOllama(const Endpoint &endpoint);
    QString serversHtml(const ResourceSample &sample) const;
    QString usageHtml(const EndpointUse &use) const;
    QString topVramHtml(const ResourceSample &sample) const;

    QThread *_thread = nullptr;
    ResourceSampler *_sampler = nullptr;
    QTimer *_timer = nullptr;
    bool _active = false;
    bool _waiting = false;
    QElapsedTimer _waitClock;
    int _ticks = 0;
    qint64 _vramScale = 0;  ///< graph scale when the GPU's total memory is unknown

    QList<Endpoint> _endpoints;
    QNetworkAccessManager *_network = nullptr;
    QSet<QString> _ollamaPending;
    QHash<QString, QList<ResourceStats::LoadedModel>> _ollamaModels;

    UsageGraph *_cpu = nullptr;
    UsageGraph *_memory = nullptr;
    UsageGraph *_gpu = nullptr;
    UsageGraph *_vram = nullptr;
    UsageGraph *_shared = nullptr;
    QLabel *_adapter = nullptr;
    QLabel *_servers = nullptr;
    QLabel *_topVram = nullptr;
    QLabel *_status = nullptr;
    QPushButton *_release = nullptr;   ///< the models inside the editor let go of their memory
    void updateRelease();
};

#endif // RESOURCEMONITORWIDGET_H
