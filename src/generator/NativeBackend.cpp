#include "NativeBackend.h"

#include "../UiTextJoin.h"

#include "MidiTokenizer.h"
#include "NativeDevice.h"
#include "NativeGenerator.h"
#include "NativeModels.h"
#include "OrtShared.h"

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
    : QObject(parent), _generator(std::make_shared<NativeGenerator>()),
      _lane(std::make_unique<OrtShared::Lane>(this)) {
    _lane->onStopped([this]() { emit stoppingFinished(); });
}

NativeBackend::~NativeBackend() {
    cancel();
    // Quitting must not hang on a model that is still being loaded: a short
    // wait for a run that ends when asked, and a longer one is left to itself
    // (it holds its own model and reports to nobody).
    _lane->shutdown(OrtShared::kShutdownWaitMs);
}

bool NativeBackend::isRunning() const {
    return _running;
}

bool NativeBackend::isStopping() const {
    return _lane->isStopping();
}

void NativeBackend::releaseModel() {
    // a run holds its own reference: it keeps the model until it ends, then it goes
    _generator = std::make_shared<NativeGenerator>();
}

bool NativeBackend::holdsModel() const {
    // a run on the worker thread writes to its generator: it is not looked at meanwhile
    if (_lane->isActive()) return true;
    return !_generator->loadedFolder().isEmpty();
}

void NativeBackend::cancel() {
    if (!_running) return;
    _running = false;
    ++_generation;  // a late result is dropped
    // the run in the model ends at once; one that waits behind another never starts
    _lane->cancel();
}

void NativeBackend::start(const MidiComposerBackend::Request &request) {
    if (_running) {
        emit failed(UiText::translate("NativeBackend", "A generation is already running."));
        return;
    }
    if (!NativeGenerator::available()) {
        emit failed(UiText::translate("NativeBackend", "This build has no ONNX Runtime - the native generator is not available."));
        return;
    }
    const QString modelFolder = NativeModels::folderFor(request.model);
    if (modelFolder.isEmpty()) {
        emit failed(UiText::translate("NativeBackend", "The model \"%1\" is not installed - download it or add a folder with "
                       "\"Models...\" in the MidiCreator.").arg(request.model));
        return;
    }

    // the prompt, exactly as the Space makes it
    Rows prompt;
    NativeGenerator::Settings settings;
    Unexpressed unexpressed;  // what the compose prompt cannot hold: the model chooses it itself
    if (request.mode == MidiComposerBackend::Mode::Continue) {
        const Score score = readScore(request.promptSmf);
        if (!score.ok) {
            emit failed(UiText::translate("NativeBackend", "The prompt is not a MIDI file."));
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
                               orAuto(request.keySignature), &channels, &unexpressed);
        if (!programs.isEmpty()) {  // the band is fixed: no other instruments
            settings.allowPatchChange = false;
            for (int c = 0; c < 16; ++c)
                if (!channels.contains(c)) settings.disabledChannels << c;
        }
    }
    settings.events = qBound(1, request.generateEvents, int(kMaxGenerateEvents));
    settings.batch = kVariants;
    settings.temperature = float(qBound(0.1, request.temperature, 2.0));
    settings.topP = float(qBound(0.01, request.topP, 1.0));
    settings.topK = qBound(1, request.topK, 128);
    settings.allowControllers = request.allowControllers;
    const quint32 seed = request.seed >= 0 ? quint32(request.seed & 0x7FFFFFFF)
                                           : quint32(QRandomGenerator::global()->bounded(0x7FFFFFFF));
    settings.seed = seed;
    // Every variant stops once it has the music the caller needs: a
    // continuation counts from where its prompt ends (only known when the
    // caller says so - the window can end bars after the last note), a
    // composition from its first pitched note.
    const bool continuing = request.mode == MidiComposerBackend::Mode::Continue;
    const bool composing = request.mode == MidiComposerBackend::Mode::Compose;
    if (request.stopAfterQuarters > 0.0 && (composing || (continuing && request.promptEndQuarters >= 0.0))) {
        settings.stop = NativeGenerator::stopAfter(request.stopAfterQuarters,
                                                   continuing ? request.promptEndQuarters : -1.0);
    }

    _running = true;
    const int generation = ++_generation;
    auto stop = std::make_shared<OrtShared::Interrupt>();
    _timer.start();
    const QString folder = QDir(modelFolder).absolutePath();
    const bool gpu = NativeDevice::preferred() == NativeDevice::Device::Cuda;
    const int deviceCheck = NativeDevice::checkSerial();
    // Said with every status of the run: the Space refuses such a request, here
    // the model is told what it can be told and chooses the rest.
    UiText unexpressedNote;
    if (!unexpressed.meter.isEmpty() && !unexpressed.key.isEmpty()) {
        unexpressedNote = UiText::translate("NativeBackend",
                                            "The model cannot be given the meter \"%1\" or the key \"%2\" - it chooses "
                                            "that itself.")
                              .arg(unexpressed.meter)
                              .arg(unexpressed.key);
    } else if (!unexpressed.meter.isEmpty()) {
        unexpressedNote = UiText::translate("NativeBackend", "The model cannot be given the meter \"%1\" - it chooses "
                                                             "that itself.")
                              .arg(unexpressed.meter);
    } else if (!unexpressed.key.isEmpty()) {
        unexpressedNote = UiText::translate("NativeBackend", "The model cannot be given the key \"%1\" - it chooses "
                                                             "that itself.")
                              .arg(unexpressed.key);
    }
    const UiText generating = UiTextJoin::spaced(
        gpu ? UiText::translate("NativeBackend", "Generating on the graphics card (%n variant(s))...", nullptr, kVariants)
            : UiText::translate("NativeBackend", "Generating on this PC (%n variant(s))...", nullptr, kVariants),
        unexpressedNote);
    const UiText loading = UiText::translate("NativeBackend", "Loading the model...");
    // A run before this one may still be on the worker thread (a cancelled one
    // loading its model): this one follows it there. Nothing waits here, and
    // the generator that run writes to is not looked at.
    const bool follows = _lane->isActive();
    emit statusChanged(follows ? UiText::translate("NativeBackend", "Waiting for the previous run to stop...")
                               : _generator->loadedFolder() == folder ? generating : loading);
    emit progressChanged(0);

    // The run may outlive this object (the editor quitting while a model
    // loads): it touches nothing of it, and what it reports comes back to this
    // thread through the lane - dropped when this is gone, ignored when stale.
    std::shared_ptr<NativeGenerator> generator = _generator;
    _lane->start(stop, [this, generator, stop, folder, prompt, settings, generation, seed, gpu, deviceCheck, generating,
                        loading, follows, unexpressedNote](const OrtShared::Lane::Post &post) {
        QString error;
        QList<QByteArray> variants;
        UiText stopNote;  // how much the stop saved, said with the result
        generator->setInterrupt(stop);
        if (follows) {
            // the status this run could not know while it waited
            const UiText text = generator->loadedFolder() == folder ? generating : loading;
            post([this, generation, text]() {
                if (generation == _generation) emit statusChanged(text);
            });
        }
        if (generator->load(folder, &error, gpu, deviceCheck)) {
            const QString note = generator->deviceNote();
            post([this, generation, generating, note, unexpressedNote]() {
                if (generation == _generation) emit statusChanged(note.isEmpty() ? generating
                                                                   : UiTextJoin::spaced(UiText::verbatim(note), unexpressedNote));
            });
            int lastPercent = -1;
            const QVector<Rows> rows = generator->generate(prompt, settings, [&](int done) {
                const int percent = done * 100 / qMax(1, settings.events);
                if (percent != lastPercent) {
                    lastPercent = percent;
                    post([this, generation, percent]() {
                        if (generation == _generation) emit progressChanged(percent);
                    });
                }
                return !stop->requested();
            }, &error);
            int stopped = 0, written = 0;
            for (const Rows &generated : rows) {
                variants << writeScore(detokenize(prompt + generated));
                written = qMax(written, int(generated.size()));
                if (settings.stop.active()) {
                    NativeGenerator::Clock clock = NativeGenerator::clockAfter(prompt);
                    for (const Row &row : generated) NativeGenerator::advance(clock, row, settings.stop);
                    if (clock.passed) ++stopped;
                }
            }
            if (stopped > 0) {
                stopNote = UiText::translate("NativeBackend", "%1 of %n variant(s) stopped at the end of the bars asked for, after %2 of up to %3.",
                                             nullptr, int(rows.size()))
                               .arg(stopped).arg(written)
                               .arg(UiText::translate("NativeBackend", "%n event(s)", "stopped ... after %2 of up to %3", settings.events));
            }
        }
        generator->setInterrupt(nullptr);  // the next user of the generator brings its own
        post([this, generation, variants, error, seed, stopNote, unexpressedNote]() {
            if (generation != _generation) return;
            _running = false;
            if (variants.isEmpty()) {
                emit failed(error.isEmpty() ? UiText::translate("NativeBackend", "The native generator returned no variants.")
                                            : UiText::verbatim(error));
            } else {
                const UiText last = UiTextJoin::spaced(stopNote, unexpressedNote);
                if (!last.isEmpty()) emit statusChanged(last);
                emit finished(variants, _timer.elapsed(), qint64(seed));
            }
        });
    });
}
