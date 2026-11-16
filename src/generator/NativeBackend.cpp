#include "NativeBackend.h"

#include "MidiTokenizer.h"
#include "NativeDevice.h"
#include "NativeGenerator.h"
#include "NativeModels.h"

#include <QDir>
#include <QHash>
#include <QRandomGenerator>
#include <QThread>

using namespace MidiTokenizer;

const char *const NativeBackend::kModelName = NativeModels::kLegacyName;

namespace {
constexpr int kVariants = 8;  // like the Space
}

bool NativeBackend::isNativeModel(const QString &model) {
    // native Orpheus models run in the OrpheusBackend
    return NativeModels::isNativeName(model) && !NativeModels::isOrpheusName(model)
           && !NativeModels::isHelperName(model);
}

bool NativeBackend::available() {
    return NativeGenerator::available();
}

int NativeBackend::drumKitProgram(const QString &name) {
    // app_onnx.py's number2drum_kits
    static const QHash<QString, int> kits{
        {QStringLiteral("Standard"), 0}, {QStringLiteral("Room"), 8},     {QStringLiteral("Power"), 16},
        {QStringLiteral("Electric"), 24}, {QStringLiteral("TR-808"), 25}, {QStringLiteral("Jazz"), 32},
        {QStringLiteral("Blush"), 40},    {QStringLiteral("Orchestra"), 48}};
    return kits.value(name.trimmed(), -1);
}

NativeBackend::NativeBackend(QObject *parent)
    : QObject(parent), _generator(std::make_shared<NativeGenerator>()) {}

NativeBackend::~NativeBackend() {
    cancel();
    waitForWorker();
}

bool NativeBackend::isRunning() const {
    return _running;
}

void NativeBackend::releaseModel() {
    // a run holds its own reference: it keeps the model until it ends, then it goes
    _generator = std::make_shared<NativeGenerator>();
}

bool NativeBackend::holdsModel() const {
    if (_worker && _worker->isRunning()) return true;
    return !_generator->loadedFolder().isEmpty();
}

void NativeBackend::waitForWorker() {
    if (_worker) _worker->wait();
}

void NativeBackend::cancel() {
    if (_cancel) _cancel->store(true);
    if (!_running) return;
    _running = false;
    ++_generation;  // a late result is dropped
}

void NativeBackend::start(const MidiComposerBackend::Request &request) {
    if (_running) {
        emit failed(tr("A generation is already running."));
        return;
    }
    waitForWorker();  // a cancelled run finishing its last step
    if (!NativeGenerator::available()) {
        emit failed(tr("This build has no ONNX Runtime - the native generator is not available."));
        return;
    }
    const QString modelFolder = NativeModels::folderFor(request.model);
    if (modelFolder.isEmpty()) {
        emit failed(tr("The model \"%1\" is not installed - download it or add a folder with "
                       "\"Models...\" in the MidiCreator.").arg(request.model));
        return;
    }

    // the prompt, exactly as the Space makes it
    Rows prompt;
    NativeGenerator::Settings settings;
    if (request.mode == MidiComposerBackend::Mode::Continue) {
        const Score score = readScore(request.promptSmf);
        if (!score.ok) {
            emit failed(tr("The prompt is not a MIDI file."));
            return;
        }
        prompt = tokenize(score);
        const int limit = qBound(1, request.promptEvents, 512);  // "use first n midi events"
        if (prompt.size() > limit) prompt.resize(limit);
    } else {
        const QVector<int> programs(request.instrumentPrograms.begin(), request.instrumentPrograms.end());
        const auto orAuto = [](const QString &v) {
            return v.trimmed().compare(QLatin1String("auto"), Qt::CaseInsensitive) == 0 ? QString() : v;
        };
        QVector<int> channels;
        prompt = composePrompt(programs, drumKitProgram(request.drumKit), request.bpm, orAuto(request.timeSignature),
                               orAuto(request.keySignature), &channels);
        if (!programs.isEmpty()) {  // the band is fixed: no other instruments
            settings.allowPatchChange = false;
            for (int c = 0; c < 16; ++c)
                if (!channels.contains(c)) settings.disabledChannels << c;
        }
    }
    settings.events = qBound(1, request.generateEvents, 2048);
    settings.batch = kVariants;
    settings.temperature = float(qBound(0.1, request.temperature, 2.0));
    settings.topP = float(qBound(0.01, request.topP, 1.0));
    settings.topK = qBound(1, request.topK, 128);
    settings.allowControllers = request.allowControllers;
    const quint32 seed = request.seed >= 0 ? quint32(request.seed & 0x7FFFFFFF)
                                           : quint32(QRandomGenerator::global()->bounded(0x7FFFFFFF));
    settings.seed = seed;

    _running = true;
    const int generation = ++_generation;
    auto cancelFlag = std::make_shared<std::atomic<bool>>(false);
    _cancel = cancelFlag;
    _timer.start();
    const QString folder = QDir(modelFolder).absolutePath();
    const bool gpu = NativeDevice::preferred() == NativeDevice::Device::Cuda;
    const QString generating = gpu ? tr("Generating on the graphics card (%1 variants)...").arg(kVariants)
                                   : tr("Generating on this PC (%1 variants)...").arg(kVariants);
    emit statusChanged(_generator->loadedFolder() == folder ? generating : tr("Loading the model..."));
    emit progressChanged(0);

    // The destructor waits for the worker, so `this` outlives it; results go
    // back to this thread through queued calls (dropped when stale).
    std::shared_ptr<NativeGenerator> generator = _generator;
    QThread *worker = QThread::create([this, generator, folder, prompt, settings, generation, cancelFlag, seed, gpu,
                                       generating]() {
        QString error;
        QList<QByteArray> variants;
        if (generator->load(folder, &error, gpu)) {
            const QString note = generator->deviceNote();
            QMetaObject::invokeMethod(this, [this, generation, generating, note]() {
                if (generation == _generation) emit statusChanged(note.isEmpty() ? generating : note);
            }, Qt::QueuedConnection);
            int lastPercent = -1;
            const QVector<Rows> rows = generator->generate(prompt, settings, [&](int done) {
                const int percent = done * 100 / qMax(1, settings.events);
                if (percent != lastPercent) {
                    lastPercent = percent;
                    QMetaObject::invokeMethod(this, [this, generation, percent]() {
                        if (generation == _generation) emit progressChanged(percent);
                    }, Qt::QueuedConnection);
                }
                return !cancelFlag->load();
            }, &error);
            for (const Rows &generated : rows) {
                variants << writeScore(detokenize(prompt + generated));
            }
        }
        QMetaObject::invokeMethod(this, [this, generation, variants, error, seed]() {
            if (generation != _generation) return;
            _running = false;
            if (variants.isEmpty()) {
                emit failed(error.isEmpty() ? tr("The native generator returned no variants.") : error);
            } else {
                emit finished(variants, _timer.elapsed(), qint64(seed));
            }
        }, Qt::QueuedConnection);
    });
    connect(worker, &QThread::finished, worker, &QObject::deleteLater);
    _worker = worker;
    worker->start(QThread::LowPriority);
}
