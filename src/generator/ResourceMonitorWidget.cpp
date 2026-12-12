#include "ResourceMonitorWidget.h"

#include "GeneratorService.h"
#include "MidiComposerBackend.h"
#include "NativeModels.h"
#include "OrpheusBackend.h"
#include "TranscribeService.h"

#include "../AppPaths.h"
#include "../ai/AiProviderIds.h"
#include "../ai/ChatGptCredentials.h"
#include "../ai/ProviderProfileStore.h"

#include <QApplication>
#include <QCoreApplication>
#include <QFileInfo>
#include <QFrame>
#include <QHBoxLayout>
#include <QHostAddress>
#include <QHostInfo>
#include <QLabel>
#include <QPushButton>
#include <QNetworkAccessManager>
#include <QNetworkInterface>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QPainter>
#include <QPolygonF>
#include <QScrollArea>
#include <QSettings>
#include <QThread>
#include <QTimer>
#include <QVBoxLayout>

#include <algorithm>
#include <cmath>

namespace {

constexpr int kHistory = 120;       // samples = seconds on screen
constexpr int kIntervalMs = 1000;
constexpr int kGapMs = 5000;        // a longer pause starts the graphs anew
constexpr int kReloadTicks = 5;     // re-read the server URLs from the settings
constexpr int kOllamaTicks = 3;

QString percent(double value) {
    return QStringLiteral("%1%").arg(qRound(value));
}

QString usedOfTotal(qint64 used, qint64 total) {
    return total > 0 ? QStringLiteral("%1 / %2").arg(ResourceStats::formatBytes(used),
                                                     ResourceStats::formatBytes(total))
                     : ResourceStats::formatBytes(used);
}

double share(qint64 part, qint64 whole) {
    return whole > 0 ? double(part) / double(whole) : 0.0;
}

// The same names the MidiPilot footer shows for its fixed providers.
QString providerName(const QString &provider) {
    if (provider == QLatin1String("openai")) return QStringLiteral("OpenAI");
    if (AiProviderIds::isChatGpt(provider)) return QStringLiteral("OpenAI (ChatGPT plan)");
    if (provider == QLatin1String("openrouter")) return QStringLiteral("OpenRouter");
    if (provider == QLatin1String("gemini")) return QStringLiteral("Gemini");
    if (provider == QLatin1String("anthropic")) return QStringLiteral("Claude");
    if (provider == QLatin1String("ollama")) return QStringLiteral("Ollama");
    if (provider == QLatin1String("huggingface")) return QStringLiteral("Hugging Face");
    return QStringLiteral("Custom");
}

// This machine's own addresses and name: a server the user addressed by the
// PC's LAN IP or host name runs here all the same.
QStringList machineHosts() {
    QStringList hosts;
    for (const QHostAddress &address : QNetworkInterface::allAddresses()) {
        QHostAddress plain = address;
        plain.setScopeId(QString());  // a URL's host carries no interface scope
        hosts << plain.toString();
    }
    const QString name = QHostInfo::localHostName();
    if (!name.isEmpty()) hosts << name;
    return hosts;
}

const char kEditorId[] = "editor";

} // namespace

/** One task-manager graph: a title, the current value, and the history as a
 *  light area (the whole machine) with a strong area inside (the models). */
class UsageGraph : public QWidget {
    // No Q_OBJECT: the translation context for tr() (otherwise QWidget's)
    Q_DECLARE_TR_FUNCTIONS(UsageGraph)

public:
    UsageGraph(const QString &title, const QColor &color, QWidget *parent = nullptr)
        : QWidget(parent), _title(title), _color(color) {
        setMinimumHeight(64);
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    }

    QSize sizeHint() const override { return {220, 82}; }

    void push(double total, double models, bool hasModels) {
        _total << std::clamp(total, 0.0, 1.0);
        _models << (hasModels ? std::clamp(models, 0.0, 1.0) : 0.0);
        if (_total.size() > kHistory) {
            _total.removeFirst();
            _models.removeFirst();
        }
        _hasModels = _hasModels || hasModels;
        update();
    }

    void setValueText(const QString &text) {
        _value = text;
        update();
    }

    void setAvailable(bool available) {
        if (_available == available) return;
        _available = available;
        update();
    }

    void clear() {
        _total.clear();
        _models.clear();
        _hasModels = false;
        update();
    }

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing, true);
        const QPalette pal = palette();
        QFont bold = font();
        bold.setBold(true);
        const QFontMetrics fm(font());
        const int header = fm.height() + 4;

        p.setPen(pal.color(QPalette::WindowText));
        p.setFont(bold);
        p.drawText(QRect(0, 0, width(), header), Qt::AlignLeft | Qt::AlignVCenter, _title);
        const int titleWidth = QFontMetrics(bold).horizontalAdvance(_title) + 10;
        p.setFont(font());
        p.drawText(QRect(titleWidth, 0, width() - titleWidth, header), Qt::AlignRight | Qt::AlignVCenter,
                   fm.elidedText(_available ? _value : tr("not available"), Qt::ElideLeft,
                                 std::max(0, width() - titleWidth)));

        const QRectF area(0.5, header + 0.5, width() - 1.0, height() - header - 1.0);
        p.fillRect(area, pal.color(QPalette::Base));
        QColor grid = _color;
        grid.setAlpha(40);
        p.setPen(QPen(grid, 1));
        for (int i = 1; i < 10; ++i) {
            const double x = area.left() + area.width() * i / 10.0;
            p.drawLine(QPointF(x, area.top()), QPointF(x, area.bottom()));
        }
        for (int i = 1; i < 4; ++i) {
            const double y = area.top() + area.height() * i / 4.0;
            p.drawLine(QPointF(area.left(), y), QPointF(area.right(), y));
        }

        if (_available && !_total.isEmpty()) {
            drawSeries(p, area, _total, 60, 1.5);
            if (_hasModels) drawSeries(p, area, _models, 170, 0.0);
        }
        QColor frame = _color;
        frame.setAlpha(170);
        p.setPen(QPen(frame, 1));
        p.setBrush(Qt::NoBrush);
        p.drawRect(area);
    }

private:
    void drawSeries(QPainter &p, const QRectF &area, const QVector<double> &values, int fillAlpha,
                    double lineWidth) {
        const int n = int(values.size());
        const double step = area.width() / double(kHistory - 1);
        const double x0 = area.right() - step * (n - 1);
        QPolygonF line;
        for (int i = 0; i < n; ++i) {
            line << QPointF(x0 + step * i, area.bottom() - area.height() * values.at(i));
        }
        QPolygonF fill = line;
        fill.prepend(QPointF(line.first().x(), area.bottom()));
        fill.append(QPointF(line.last().x(), area.bottom()));
        QColor fillColor = _color;
        fillColor.setAlpha(fillAlpha);
        p.setPen(Qt::NoPen);
        p.setBrush(fillColor);
        p.drawPolygon(fill);
        if (lineWidth > 0.0) {
            p.setPen(QPen(_color, lineWidth));
            p.setBrush(Qt::NoBrush);
            p.drawPolyline(line);
        }
    }

    QString _title;
    QString _value;
    QColor _color;
    QVector<double> _total;
    QVector<double> _models;
    bool _hasModels = false;
    bool _available = true;
};

ResourceMonitorWidget::ResourceMonitorWidget(QWidget *parent)
    : QWidget(parent) {
    _network = new QNetworkAccessManager(this);
    _timer = new QTimer(this);
    _timer->setInterval(kIntervalMs);
    connect(_timer, &QTimer::timeout, this, &ResourceMonitorWidget::requestSample);
    buildUi();
}

ResourceMonitorWidget::~ResourceMonitorWidget() {
    _timer->stop();
    if (!_thread) return;
    disconnect(_sampler, nullptr, this, nullptr);
    _thread->quit();
    if (_thread->wait(5000)) {
        delete _sampler;
        delete _thread;
    } else {
        // A sample hangs in a system call: both go when it returns.
        connect(_thread, &QThread::finished, _sampler, &QObject::deleteLater);
        connect(_thread, &QThread::finished, _thread, &QObject::deleteLater);
    }
}

void ResourceMonitorWidget::buildUi() {
    auto *outer = new QVBoxLayout(this);
    outer->setContentsMargins(0, 0, 0, 0);
    auto *scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    outer->addWidget(scroll);

    auto *content = new QWidget(scroll);
    auto *layout = new QVBoxLayout(content);
    layout->setContentsMargins(8, 8, 8, 8);
    layout->setSpacing(8);

    auto *intro = new QLabel(tr("A task manager for local models. Light area: the whole machine - "
                                "strong area: the local models (the servers below, and the editor itself "
                                "while one of its models is loaded or running)."), content);
    intro->setWordWrap(true);
    layout->addWidget(intro);

    _adapter = new QLabel(content);
    _adapter->setWordWrap(true);
    layout->addWidget(_adapter);

    _cpu = new UsageGraph(tr("CPU"), QColor(0x3b, 0x8e, 0xea), content);
    _memory = new UsageGraph(tr("Memory"), QColor(0xa3, 0x5e, 0xe8), content);
    _gpu = new UsageGraph(tr("GPU"), QColor(0x2f, 0xb3, 0x5a), content);
    _vram = new UsageGraph(tr("Dedicated GPU memory"), QColor(0xe3, 0x8a, 0x1d), content);
    _shared = new UsageGraph(tr("Shared GPU memory"), QColor(0xd4, 0x50, 0x8a), content);
    _gpu->setToolTip(tr("The busiest GPU engine, like the Task Manager counts it. Depending on "
                        "the driver, CUDA work (the models) shows up as \"3D\", \"Compute\" or "
                        "\"CUDA\"."));
    _vram->setToolTip(tr("Video memory on the graphics card (VRAM). Models that do not fit "
                         "spill into shared GPU memory, which is much slower."));
    _shared->setToolTip(tr("System memory the GPU borrows when its own memory is full."));
    for (UsageGraph *graph : {_cpu, _memory, _gpu, _vram, _shared}) {
        layout->addWidget(graph);
    }

    auto *serversTitle = new QLabel(tr("<b>Model servers</b>"), content);
    layout->addWidget(serversTitle);
    _servers = new QLabel(content);
    _servers->setWordWrap(true);
    _servers->setTextFormat(Qt::RichText);
    _servers->setTextInteractionFlags(Qt::TextSelectableByMouse);
    layout->addWidget(_servers);

    // the models inside the editor keep theirs loaded for the next run - until asked
    auto *releaseRow = new QHBoxLayout();
    _release = new QPushButton(tr("Free Model Memory"), content);
    _release->setToolTip(tr("The models that run inside the editor (MidiCreator, Song Plan) keep their memory for "
                            "the next run. This lets go of it - the graphics card's too, apart from a small part "
                            "the driver keeps until the editor is closed. The next run loads the model again. "
                            "The transcriber gives its memory back after every job by itself."));
    connect(_release, &QPushButton::clicked, this, [this]() {
        GeneratorService *service = GeneratorService::instance();
        const bool running = service->native()->isRunning() || service->orpheus()->isRunning();
        service->releaseModels();
        _status->setText(running ? tr("A generation is running - its model lets go of the memory when it ends.")
                                 : tr("The models let go of their memory. The next run loads them again."));
        updateRelease();
    });
    _release->setEnabled(false);   // until it is known that a model is loaded
    releaseRow->addWidget(_release);
    releaseRow->addStretch(1);
    layout->addLayout(releaseRow);

    auto *topTitle = new QLabel(tr("<b>Video memory by process</b>"), content);
    layout->addWidget(topTitle);
    _topVram = new QLabel(content);
    _topVram->setWordWrap(true);
    _topVram->setTextFormat(Qt::RichText);
    layout->addWidget(_topVram);

    _status = new QLabel(content);
    _status->setWordWrap(true);
    QPalette muted = _status->palette();
    muted.setColor(QPalette::WindowText, muted.color(QPalette::PlaceholderText));
    _status->setPalette(muted);
    layout->addWidget(_status);
    layout->addStretch(1);

    scroll->setWidget(content);
#ifndef Q_OS_WIN
    _status->setText(tr("Resource monitoring is only available on Windows for now."));
#else
    _status->setText(tr("Starts when this tab is shown."));
#endif
}

void ResourceMonitorWidget::setActive(bool active) {
    _hostActive = active;
    updateSampling();
}

// A page of the dock's tab widget is shown and hidden with its tab, with the
// dock, and - by the window system - with a minimized window.
void ResourceMonitorWidget::showEvent(QShowEvent *event) {
    QWidget::showEvent(event);
    _shown = true;
    updateRelease();   // also where nothing is sampled
    updateSampling();
}

void ResourceMonitorWidget::hideEvent(QHideEvent *event) {
    QWidget::hideEvent(event);
    _shown = false;
    updateSampling();
}

void ResourceMonitorWidget::updateSampling() {
#ifdef Q_OS_WIN
    const bool active = _hostActive && _shown;
    if (_active == active) return;
    _active = active;
    if (!active) {
        _timer->stop();
        if (!_pauseClock.isValid()) _pauseClock.start();
        _status->setText(tr("Paused while this tab is not shown."));
        return;
    }
    if (!_thread) {
        _thread = new QThread();
        _thread->setObjectName(QStringLiteral("ResourceSampler"));
        _sampler = new ResourceSampler();
        _sampler->moveToThread(_thread);
        connect(_sampler, &ResourceSampler::sampled, this, &ResourceMonitorWidget::onSample);
        _thread->start(QThread::LowPriority);
    }
    _ticks = 0;
    _status->setText(tr("Updated every second while this tab is shown - the graphs show the last "
                        "two minutes."));
    requestSample();
    _timer->start();
#endif
}

// A floating dock is a window of its own and gets no hide event when the main
// window is minimized, so every window above this widget is asked.
bool ResourceMonitorWidget::windowMinimized() const {
    for (const QWidget *w = this; w; w = w->parentWidget()) {
        if (w->isWindow() && w->isMinimized()) return true;
    }
    return false;
}

void ResourceMonitorWidget::clearHistory() {
    for (UsageGraph *graph : {_cpu, _memory, _gpu, _vram, _shared}) {
        graph->clear();
    }
}

void ResourceMonitorWidget::reloadEndpoints() {
    // re-read with the URLs: a network that comes up later brings its address
    _ownHosts = machineHosts();
    auto s = AppPaths::settings();
    const auto urlOr = [](const QString &value, const char *fallback) {
        const QString v = value.trimmed();
        return QUrl::fromUserInput(v.isEmpty() ? QString::fromLatin1(fallback) : v);
    };
    QList<Endpoint> list;

    // The generators: the server set in Settings > MIDI Models decides where they
    // run. While it points elsewhere, the local copy's usual port is probed
    // too - a server running here but unused is shown, not hidden.
    struct Generator {
        const char *id;
        QString label;
        QString setting;  // the field in Settings > MIDI Models
        QString key;
        const char *defaultUrl;
        int localPort;    // the port the local copy uses (MidiGenerators start scripts)
    };
    const Generator generators[] = {
        {"midi-composer", tr("midi-composer"), tr("midi-composer server"), QStringLiteral("Generator/space_url"),
         MidiComposerBackend::kDefaultUrl, 7860},
        {"orpheus", tr("Orpheus"), tr("Orpheus server"), QStringLiteral("Generator/orpheus_url"),
         OrpheusBackend::kUrl, 7861},
    };
    for (const Generator &g : generators) {
        Endpoint e;
        e.id = QString::fromLatin1(g.id);
        e.label = g.label;
        const QString value = s->value(g.key).toString().trimmed();
        e.url = urlOr(value, g.defaultUrl);
        if (ResourceStats::localPort(e.url, _ownHosts) >= 0) {
            list << e;
            continue;
        }
        // The server is only where the Space models run: the models marked
        // (native) run inside the editor, the entry above.
        e.remoteNote = e.url.host().endsWith(QLatin1String(".hf.space"))
            ? tr("its Space models use the Hugging Face Space (%1 = %2) - they run there, not on this PC")
                  .arg(g.setting, value.isEmpty() ? tr("Default") : e.url.host())
            : tr("its Space models use %1 - a server on another machine").arg(e.url.host());
        list << e;
        Endpoint local;
        local.id = e.id + QStringLiteral(":local");
        local.label = tr("%1 (local, not in use)").arg(g.label);
        local.url = QUrl(QStringLiteral("http://127.0.0.1:%1").arg(g.localPort));
        local.companionOf = e.id;
        local.hint = tr("To use it: Settings > MIDI Models > %1 = http://127.0.0.1:%2")
                         .arg(g.setting).arg(g.localPort);
        list << local;
    }

    // MidiPilot's connection, when it is a server on this machine.
    const QString provider = s->value(QStringLiteral("AI/provider")).toString();
    QString base = s->value(QStringLiteral("AI/api_base_url")).toString().trimmed();
    if (provider == QLatin1String("ollama") && base.isEmpty()) {
        base = QStringLiteral("http://localhost:11434/v1");
    }
    // Plan requests never use the configurable base URL (see ChatGptCredentials.h),
    // so the monitor names the endpoint they really go to.
    if (AiProviderIds::isChatGpt(provider)) {
        base = ChatGpt::apiBaseUrl();
    }
    Endpoint pilot;
    pilot.id = QStringLiteral("midipilot");
    pilot.label = tr("MidiPilot (%1)").arg(providerName(provider));
    pilot.url = QUrl::fromUserInput(base);
    pilot.ollama = provider == QLatin1String("ollama");
    if (base.isEmpty() || ResourceStats::localPort(pilot.url, _ownHosts) < 0) {
        //: shown after MidiPilot's name when its AI provider is not on this machine: "MidiPilot (OpenAI) - a remote service"
        pilot.remoteNote = tr("a remote service");
    }
    list << pilot;

    // Ollama from a stored provider profile, when MidiPilot does not use it.
    QSet<int> ports;
    for (const Endpoint &e : list) {
        const int port = ResourceStats::localPort(e.url, _ownHosts);
        if (port > 0) ports.insert(port);
    }
    for (const QString &name : ProviderProfileStore::profileNames()) {
        const ProviderProfileStore::Profile profile = ProviderProfileStore::load(name);
        if (profile.provider != QLatin1String("ollama")) continue;
        Endpoint ollama;
        ollama.id = QStringLiteral("ollama:") + name;
        ollama.label = tr("Ollama (profile \"%1\")").arg(name);
        ollama.url = QUrl::fromUserInput(profile.baseUrl.trimmed().isEmpty()
                                             ? QStringLiteral("http://localhost:11434/v1")
                                             : profile.baseUrl.trimmed());
        ollama.ollama = true;
        const int port = ResourceStats::localPort(ollama.url, _ownHosts);
        if (port < 0 || ports.contains(port)) continue;
        ports.insert(port);
        list << ollama;
    }
    _endpoints = list;
}

void ResourceMonitorWidget::requestSample() {
    if (!_sampler) return;
    if (windowMinimized()) {
        if (!_pauseClock.isValid()) _pauseClock.start();
        return;
    }
    ResourceSampler *sampler = _sampler;
    if (_pauseClock.isValid()) {
        // The graphs have no time axis of their own: samples from before a
        // pause would stand right next to the new ones as if nothing lay between.
        if (_pauseClock.elapsed() > kGapMs) clearHistory();
        _pauseClock.invalidate();
        // The sampler's CPU and GPU rates average since its last reading: one
        // from before the pause would put the whole pause into the first point.
        // (Queued before the sample below, so it comes first.)
        QMetaObject::invokeMethod(sampler, [sampler]() { sampler->restart(); }, Qt::QueuedConnection);
    }
    // The last one is still running. Every sample answers, also a slow one, so
    // nothing is lost by waiting; asking again would only queue samples behind a
    // system call that hangs, to run back to back once it returns.
    if (_waiting) return;
    if (_endpoints.isEmpty() || _ticks % kReloadTicks == 0) {
        reloadEndpoints();
    }
    ++_ticks;
    QList<ResourceSampler::Watch> watched;
    for (const Endpoint &e : _endpoints) {
        ResourceSampler::Watch w;
        w.id = e.id;
        w.port = e.remoteNote.isEmpty() ? ResourceStats::localPort(e.url, _ownHosts) : -1;
        watched << w;
    }
    // The models on this PC run inside the editor's own process: counted
    // while one is loaded or running, watched always (this window's row in
    // the video memory list).
    ResourceSampler::Watch self;
    self.id = QString::fromLatin1(kEditorId);
    self.pid = quint32(QCoreApplication::applicationPid());
    self.counts = editorState(nullptr);
    watched << self;
    _waiting = true;
    QMetaObject::invokeMethod(sampler, [sampler, watched]() { sampler->sample(watched); }, Qt::QueuedConnection);
}

bool ResourceMonitorWidget::editorState(QString *text) const {
    GeneratorService *service = GeneratorService::instance();
    if (TranscribeService::instance()->isBusy()) {
        if (text) *text = tr("transcribing");
        return true;
    }
    const GeneratorService::Job *job = service->isBusy() ? service->job(service->runningJobId()) : nullptr;
    if (job && NativeModels::isNativeName(job->request.model)) {
        if (text) *text = tr("generating with %1").arg(job->request.model);
        return true;
    }
    if (service->holdsModels()) {
        if (text) *text = tr("a model stays loaded for the next run (Free Model Memory lets go of it)");
        return true;
    }
    if (text) {
        *text = tr("no model loaded - the models marked (native) and the transcriber run here while they "
                   "are used");
    }
    return false;
}

void ResourceMonitorWidget::updateRelease() {
    if (_release) _release->setEnabled(GeneratorService::instance()->holdsModels());
}

void ResourceMonitorWidget::onSample(const ResourceSample &sample) {
    _waiting = false;
    if (!_active) return;
    updateRelease();

    double modelsCpu = 0.0;
    qint64 modelsRam = 0;
    qint64 modelsVram = 0;
    bool anyModel = false;
    for (const EndpointUse &e : sample.endpoints) {
        // the editor itself counts only while one of its models is loaded or runs
        if (!e.listening || !e.counts) continue;
        anyModel = true;
        modelsCpu += e.cpu;
        modelsRam += e.ram;
        modelsVram += e.vram;
    }
    modelsCpu = std::min(100.0, modelsCpu);

    // A rate right after a start or a pause has no interval behind it yet:
    // that point is left out instead of drawn as 0, and its value is not
    // written as 0% either.
    _cpu->setAvailable(sample.cpuValid || _ticks <= 1);
    if (sample.cpuValid) {
        _cpu->push(sample.cpu / 100.0, modelsCpu / 100.0, anyModel);
        _cpu->setValueText(anyModel ? tr("%1 (models %2)").arg(percent(sample.cpu), percent(modelsCpu))
                                    : percent(sample.cpu));
    } else {
        _cpu->setValueText(QStringLiteral("..."));
    }

    _memory->setAvailable(sample.memoryValid);
    _memory->push(share(sample.memoryUsed, sample.memoryTotal), share(modelsRam, sample.memoryTotal), anyModel);
    _memory->setValueText(anyModel ? tr("%1 (models %2)").arg(usedOfTotal(sample.memoryUsed, sample.memoryTotal),
                                                               ResourceStats::formatBytes(modelsRam))
                                   : usedOfTotal(sample.memoryUsed, sample.memoryTotal));

    _gpu->setAvailable(sample.gpuValid);
    _vram->setAvailable(sample.gpuValid);
    _shared->setAvailable(sample.gpuValid);
    if (sample.gpuValid) {
        if (sample.adapterChanged) {
            // another card from now on: its history is not the old card's
            for (UsageGraph *graph : {_gpu, _vram, _shared}) graph->clear();
            _vramScale = 0;
        }
        if (sample.gpuRateValid) _gpu->push(sample.gpu / 100.0, sample.modelsGpu / 100.0, anyModel);
        const QString engine = sample.gpuEngine.isEmpty() || sample.gpu < 0.5
                                   ? QString()
                                   : QStringLiteral(" ") + ResourceStats::engineLabel(sample.gpuEngine);
        if (!sample.gpuRateValid) {
            _gpu->setValueText(QStringLiteral("..."));   // no rate yet (or no engine counters): not 0%
        } else {
            _gpu->setValueText(anyModel ? tr("%1%2 (models %3)").arg(percent(sample.gpu), engine,
                                                                     percent(sample.modelsGpu))
                                        : percent(sample.gpu) + engine);
        }

        qint64 vramTotal = sample.vramTotal;
        if (vramTotal <= 0) {
            _vramScale = std::max<qint64>(_vramScale, sample.vramUsed + sample.vramUsed / 4);
            vramTotal = _vramScale;
        }
        // The models' figure counts every card, the graph one: the strong area
        // never stands above the card's own use.
        _vram->push(share(sample.vramUsed, vramTotal), share(std::min(modelsVram, sample.vramUsed), vramTotal),
                    anyModel);
        _vram->setValueText(anyModel ? tr("%1 (models %2)").arg(usedOfTotal(sample.vramUsed, sample.vramTotal),
                                                                 ResourceStats::formatBytes(modelsVram))
                                     : usedOfTotal(sample.vramUsed, sample.vramTotal));
        // Without the card's own figure (no DXGI) the graph is drawn against the
        // limit Windows sets for shared GPU memory, half of the RAM; the text
        // then names only what is used.
        const qint64 sharedTotal = sample.sharedTotal > 0 ? sample.sharedTotal : sample.memoryTotal / 2;
        _shared->push(share(sample.sharedUsed, sharedTotal), 0.0, false);
        _shared->setValueText(usedOfTotal(sample.sharedUsed, sample.sharedTotal));
        QString adapter;
        if (!sample.gpuName.isEmpty() && !sample.otherGpus.isEmpty()) {
            adapter = tr("Graphics card: %1, %2 video memory (also: %3 - the video memory by process counts every "
                         "card; the graphs show the card that holds most of the models' memory)")
                          .arg(sample.gpuName, ResourceStats::formatBytes(sample.vramTotal),
                               QLocale().createSeparatedList(sample.otherGpus));
        } else if (!sample.gpuName.isEmpty()) {
            adapter = tr("Graphics card: %1, %2 video memory")
                          .arg(sample.gpuName, ResourceStats::formatBytes(sample.vramTotal));
        }
        _adapter->setText(adapter);
    } else {
        _adapter->setText(tr("No GPU counters on this system (Windows 10 1709 or later reports them)."));
    }

    // The list can be selected to copy an address or a hint; a new text every
    // second would take the selection away again, also in the middle of a drag.
    const bool selecting = _servers->hasSelectedText()
                           || (_servers->underMouse() && QApplication::mouseButtons() != Qt::NoButton);
    if (!selecting) _servers->setText(serversHtml(sample));
    _topVram->setText(topVramHtml(sample));

    if (_ticks % kOllamaTicks == 1) {
        for (const Endpoint &endpoint : _endpoints) {
            if (!endpoint.ollama || !endpoint.remoteNote.isEmpty()) continue;
            const auto found = std::find_if(sample.endpoints.cbegin(), sample.endpoints.cend(),
                                            [&](const EndpointUse &e) { return e.id == endpoint.id; });
            if (found != sample.endpoints.cend() && found->listening) {
                pollOllama(endpoint);
            } else {
                _ollamaModels.remove(endpoint.id);
            }
        }
    }
}

void ResourceMonitorWidget::pollOllama(const Endpoint &endpoint) {
    if (_ollamaPending.contains(endpoint.id)) return;
    QUrl url = ResourceStats::ollamaRoot(endpoint.url);
    url.setPath(url.path() + QStringLiteral("/api/ps"));
    QNetworkRequest request(url);
    request.setTransferTimeout(2000);
    QNetworkReply *reply = _network->get(request);
    _ollamaPending.insert(endpoint.id);
    const QString id = endpoint.id;
    connect(reply, &QNetworkReply::finished, this, [this, reply, id]() {
        reply->deleteLater();
        _ollamaPending.remove(id);
        bool ok = false;
        const QList<ResourceStats::LoadedModel> models =
            reply->error() == QNetworkReply::NoError ? ResourceStats::parseOllamaPs(reply->readAll(), &ok)
                                                     : QList<ResourceStats::LoadedModel>();
        if (ok) {
            _ollamaModels.insert(id, models);
        } else {
            _ollamaModels.remove(id);
        }
    });
}

QString ResourceMonitorWidget::usageHtml(const EndpointUse &use) const {
    const QString name = use.process.isEmpty() ? tr("process") : use.process;
    const QString process = use.processCount > 1
        ? tr("%1, PID %2 + %n child process(es)", nullptr, use.processCount - 1).arg(name, QString::number(use.pid))
        : tr("%1, PID %2").arg(name, QString::number(use.pid));
    return process.toHtmlEscaped() + QStringLiteral("<br>")
           + tr("CPU %1 &middot; RAM %2 &middot; VRAM %3 &middot; GPU %4")
                 .arg(percent(use.cpu), ResourceStats::formatBytes(use.ram),
                      ResourceStats::formatBytes(use.vram), percent(use.gpu));
}

QString ResourceMonitorWidget::serversHtml(const ResourceSample &sample) const {
    const QString muted = palette().color(QPalette::PlaceholderText).name();
    const auto useOf = [&sample](const QString &id) -> const EndpointUse * {
        const auto found = std::find_if(sample.endpoints.cbegin(), sample.endpoints.cend(),
                                        [&](const EndpointUse &e) { return e.id == id; });
        return found != sample.endpoints.cend() && found->listening ? &*found : nullptr;
    };
    QStringList blocks;
    {
        // The models on this PC (MidiCreator, Song Plan, the transcriber) run in
        // the editor's own process, not behind a port.
        QString state;
        const bool active = editorState(&state);
        QString html = QStringLiteral("<b>%1</b> <span style='color:%2'>- %3</span><br>")
                           .arg(tr("Inside the editor").toHtmlEscaped(), muted,
                                tr("this window").toHtmlEscaped());
        const EndpointUse *use = useOf(QString::fromLatin1(kEditorId));
        if (active && use) {
            html += QStringLiteral("<span style='color:#2fb35a'>&#9679;</span> %1<br>%2")
                        .arg(state.toHtmlEscaped(), usageHtml(*use));
        } else {
            html += QStringLiteral("<span style='color:%1'>&#9675; %2</span>").arg(muted, state.toHtmlEscaped());
        }
        blocks << html;
    }
    for (const Endpoint &endpoint : _endpoints) {
        if (!endpoint.companionOf.isEmpty()) {
            continue; // shown under the endpoint it belongs to
        }
        QString html = QStringLiteral("<b>%1</b>").arg(endpoint.label.toHtmlEscaped());
        if (!endpoint.remoteNote.isEmpty()) {
            html += QStringLiteral(" <span style='color:%1'>- %2</span>")
                        .arg(muted, endpoint.remoteNote.toHtmlEscaped());
            // the local copy runs anyway: say so, with what it holds
            for (const Endpoint &local : _endpoints) {
                const EndpointUse *use = local.companionOf == endpoint.id ? useOf(local.id) : nullptr;
                if (!use) continue;
                html += QStringLiteral("<br><span style='color:#e3a72f'>&#9679;</span> %1<br>%2<br>"
                                       "<span style='color:%3'>%4</span>")
                            .arg(tr("A local copy runs on %1:%2 but is not in use")
                                     .arg(local.url.host()).arg(local.url.port())
                                     .toHtmlEscaped(),
                                 usageHtml(*use), muted, local.hint.toHtmlEscaped());
            }
            blocks << html;
            continue;
        }
        const int port = ResourceStats::localPort(endpoint.url, _ownHosts);
        html += QStringLiteral(" <span style='color:%1'>%2:%3 - %4</span><br>")
                    .arg(muted, endpoint.url.host().toHtmlEscaped())
                    .arg(port)
                    //: after a local server's address: "127.0.0.1:7860 - on this PC"
                    .arg(tr("on this PC"));
        const EndpointUse *use = useOf(endpoint.id);
        if (!use) {
            html += QStringLiteral("<span style='color:%1'>&#9675; %2</span>")
                        .arg(muted, tr("not running - start the local server").toHtmlEscaped());
            blocks << html;
            continue;
        }
        html += QStringLiteral("<span style='color:#2fb35a'>&#9679;</span> ") + usageHtml(*use);
        const auto models = _ollamaModels.constFind(endpoint.id);
        if (models != _ollamaModels.constEnd()) {
            if (models->isEmpty()) {
                html += QStringLiteral("<br><span style='color:%1'>%2</span>")
                            .arg(muted, tr("no model loaded").toHtmlEscaped());
            }
            for (const ResourceStats::LoadedModel &model : *models) {
                const int onGpu = model.size > 0 ? qRound(100.0 * double(model.vram) / double(model.size)) : 0;
                html += QStringLiteral("<br>&nbsp;&nbsp;%1 &middot; %2 &middot; %3")
                            .arg(model.name.toHtmlEscaped(), ResourceStats::formatBytes(model.size),
                                 tr("%1% on the GPU").arg(onGpu).toHtmlEscaped());
            }
        }
        blocks << html;
    }
    return blocks.join(QStringLiteral("<br><br>"));
}

QString ResourceMonitorWidget::topVramHtml(const ResourceSample &sample) const {
    if (!sample.gpuValid) return QString();
    if (sample.topVram.isEmpty()) {
        return tr("No process reports video memory.");
    }
    QHash<quint32, QString> serverOf;
    for (const EndpointUse &e : sample.endpoints) {
        if (!e.listening) continue;
        const auto endpoint = std::find_if(_endpoints.cbegin(), _endpoints.cend(),
                                           [&](const Endpoint &x) { return x.id == e.id; });
        if (endpoint == _endpoints.cend()) continue;
        for (const quint32 pid : e.pids) serverOf.insert(pid, endpoint->label);
    }
    // Two editor windows are two processes of one name: say which one this
    // is, and that another one's models are freed in its own Monitor tab.
    const quint32 self = quint32(QCoreApplication::applicationPid());
    const QString exe = QFileInfo(QCoreApplication::applicationFilePath()).fileName();
    QString html = QStringLiteral("<table cellspacing='0' cellpadding='1'>");
    for (const ProcessUse &use : sample.topVram) {
        QString name = QStringLiteral("%1 <span style='color:%2'>(%3)</span>")
                           .arg(use.name.toHtmlEscaped(), palette().color(QPalette::PlaceholderText).name())
                           .arg(use.pid);
        if (use.pid == self) {
            name += QStringLiteral(" - <b>%1</b>").arg(tr("this window").toHtmlEscaped());
        } else if (serverOf.contains(use.pid)) {
            name += QStringLiteral(" - <b>%1</b>").arg(serverOf.value(use.pid).toHtmlEscaped());
        } else if (!exe.isEmpty() && use.name.compare(exe, Qt::CaseInsensitive) == 0) {
            name += QStringLiteral(" - %1").arg(
                tr("another MidiEditor AI window (Free Model Memory in its Monitor tab lets go of its models)")
                    .toHtmlEscaped());
        }
        html += QStringLiteral("<tr><td>%1</td><td align='right'>&nbsp;&nbsp;%2</td></tr>")
                    .arg(name, ResourceStats::formatBytes(use.vram));
    }
    html += QStringLiteral("</table>");
    return html;
}
