#include "GeneratorService.h"

#include "ComposeFrame.h"
#include "GeneratedSplice.h"
#include "GeneratorAccount.h"
#include "GeneratorLog.h"
#include "GradioClient.h"
#include "NativeDevice.h"
#include "NativeModels.h"
#include "SongAssembly.h"
#include "SongPlan.h"
#include "TentativePlacement.h"
#include "TranscribeService.h"

#include "../AppPaths.h"
#include "../gui/MainWindow.h"
#include "../midi/MidiChannel.h"
#include "../midi/MidiFile.h"
#include "../midi/MidiTrack.h"
#include "../midi/TrackImport.h"
#include "../protocol/Protocol.h"
#include "../MidiEvent/NoteOnEvent.h"
#include "../MidiEvent/OffEvent.h"
#include "../tool/Selection.h"

#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QMap>
#include <QPair>
#include <QRegularExpression>
#include <QSettings>

#include <algorithm>
#include <type_traits>
#include <climits>
#include <cmath>

namespace {

constexpr int kKeptJobs = 6;       // per source: the tab's, an agent's, each MCP client's
constexpr int kKeptOwnedJobs = 2;  // per build or Creator session: they keep their own copy
constexpr int kPromptEventBudget = 480; // below the Space's 512 for tokenizer slack
constexpr int kRepitchEventBudget = 2000; // a re-pitch prompt: the context and the selection's bars

// Loads \a bytes from memory: no temporary file whose name another editor
// window could use at the same moment, and none for a virus scanner to open
// at every click. The file is only read from and goes back through
// MidiFile::destroyDetached() - a plain delete leaves its events behind.
MidiFile *loadMidi(const QByteArray &bytes, UiText *error) {
    MidiFile *mf = MidiFile::fromSmf(bytes);
    if (!mf) {
        *error = UiText::translate("GeneratorService", "The variant is not a readable MIDI file.");
        return nullptr;
    }
    return mf;
}

// A tool result: English for the language model (Phase 54).
QJsonObject failure(const UiText &error) {
    QJsonObject r;
    r[QStringLiteral("success")] = false;
    r[QStringLiteral("error")] = error.english();
    return r;
}

// Generated tick -> document tick and bar. Continue jobs map onto the origin
// document (its tempo-independent bar grid); compose jobs - and continue jobs
// whose document was closed - count bars in the variant's own meter.
struct TickMapper {
    const GeneratorService::Job &job;
    int variantTpq = 480;      // the variant's resolution and first meter
    int meterNumerator = 4;
    int meterDenominator = 4;

    bool onDocument() const {
        return job.mode == MidiComposerBackend::Mode::Continue && job.origin;
    }
    int documentTick(int tick) const {
        return GeneratedSplice::targetTick(tick, variantTpq, job.origin->ticksPerQuarter(),
                                           job.prompt.startTick);
    }
    int tick(int generatedTick) const {
        return onDocument() ? documentTick(generatedTick) : generatedTick;
    }
    int ticksPerQuarter() const {
        return onDocument() ? job.origin->ticksPerQuarter() : variantTpq;
    }
    int bar(int generatedTick) const {
        if (onDocument()) {
            int s = 0, e = 0;
            return job.origin->measure(documentTick(generatedTick), &s, &e);
        }
        const int perBar = qMax(1, variantTpq * 4 * meterNumerator / qMax(1, meterDenominator));
        return generatedTick / perBar + 1;
    }
};

// The notes of the origin's selection that can get a new pitch.
QList<NoteOnEvent *> selectedNotes(MidiFile *file) {
    QList<NoteOnEvent *> chosen;
    Selection *sel = file ? Selection::forFile(file) : nullptr;
    for (MidiEvent *ev : sel ? sel->selectedEvents() : QList<MidiEvent *>()) {
        NoteOnEvent *on = dynamic_cast<NoteOnEvent *>(ev);
        if (on && on->offEvent() && on->channel() >= 0 && on->channel() <= 15) {
            chosen << on;
        }
    }
    return chosen;
}

int maxPolyphony(const QList<GeneratedSplice::NoteInfo> &notes) {
    QList<QPair<int, int>> edges; // (tick, +1/-1), ends before starts at one tick
    for (const GeneratedSplice::NoteInfo &n : notes) {
        edges.append(qMakePair(n.tick, 1));
        edges.append(qMakePair(n.tick + qMax(1, n.duration), -1));
    }
    std::sort(edges.begin(), edges.end(), [](const QPair<int, int> &x, const QPair<int, int> &y) {
        return x.first != y.first ? x.first < y.first : x.second < y.second;
    });
    int current = 0, best = 0;
    for (const auto &e : edges) {
        current += e.second;
        best = qMax(best, current);
    }
    return best;
}

// A re-pitch variant: how many selected notes got another pitch.
QJsonObject repitchSummary(const GeneratorService::Job &job, int index) {
    QJsonObject v;
    v[QStringLiteral("variant")] = index + 1;
    const QList<int> pitches = job.pitches.value(index);
    int changed = 0, reached = 0;
    for (int i = 0; i < job.request.repitch.size() && i < pitches.size(); ++i) {
        if (pitches[i] < 0) continue;
        ++reached;
        if (pitches[i] != job.request.repitch[i].pitch) ++changed;
    }
    // "notes" are the ones in the prompt; "selected" says how many were chosen
    // (more, when bars were dropped from the prompt's front to fit the model)
    v[QStringLiteral("notes")] = int(job.request.repitch.size());
    if (job.repitchSelected > job.request.repitch.size()) {
        v[QStringLiteral("selected")] = job.repitchSelected;
    }
    v[QStringLiteral("reached")] = reached;
    v[QStringLiteral("changedPitches")] = changed;
    return v;
}

// A whole variant: every (new) note of it, as "insert" and "open" place it.
QJsonObject wholeVariantSummary(const GeneratorService::Job &job, int index) {
    if (job.mode == MidiComposerBackend::Mode::Inpaint) {
        return repitchSummary(job, index);
    }
    const GeneratedSplice::Analysis a = GeneratorService::analysis(job, index);
    if (!a.ok) {
        QJsonObject v;
        v[QStringLiteral("variant")] = index + 1;
        v[QStringLiteral("error")] = QStringLiteral("unreadable");
        return v;
    }
    return GeneratorService::variantSummary(job, index, GeneratedSplice::metrics(a));
}

// "host" or "host:port" of a server of the user's own - never the whole
// address: it may carry a user name.
QString serverName(const QUrl &root) {
    return root.port() > 0 ? QStringLiteral("%1:%2").arg(root.host()).arg(root.port()) : root.host();
}

QString modeName(MidiComposerBackend::Mode mode) {
    return mode == MidiComposerBackend::Mode::Continue  ? QStringLiteral("continue")
           : mode == MidiComposerBackend::Mode::Inpaint ? QStringLiteral("repitch")
                                                        : QStringLiteral("compose");
}

// For the log: the model's name, or that the server's default runs.
QString logModel(const QString &model) {
    return model.trimmed().isEmpty() ? QStringLiteral("(server default)") : model;
}

} // namespace

GeneratedSplice::Analysis GeneratorService::analysis(const Job &job, int variantIndex) {
    if (variantIndex < 0 || variantIndex >= job.variants.size()) {
        return GeneratedSplice::Analysis();
    }
    const QByteArray &bytes = job.variants.at(variantIndex);
    const bool withPrompt = job.mode == MidiComposerBackend::Mode::Continue;
    if (!job.analyses) {
        return GeneratedSplice::analyze(bytes, withPrompt ? &job.prompt : nullptr);
    }
    // The same data, not merely equal data: the entry holds its own reference
    // to both, so the pointers cannot have been given to anything else.
    const auto it = job.analyses->entries.constFind(variantIndex);
    if (it != job.analyses->entries.constEnd()) {
        const VariantAnalyses::Entry &e = it.value();
        const bool sameVariant = e.bytes.constData() == bytes.constData() && e.bytes.size() == bytes.size();
        const bool samePrompt = e.withPrompt == withPrompt
            && (!withPrompt
                || (e.promptNotes.constData() == job.prompt.notes.constData()
                    && e.promptNotes.size() == job.prompt.notes.size() && e.promptChannels == job.prompt.channels
                    && e.promptPrograms == job.prompt.programs
                    && e.promptTicksPerQuarter == job.prompt.ticksPerQuarter));
        if (sameVariant && samePrompt) {
            return e.analysis;
        }
    }
    VariantAnalyses::Entry entry;
    entry.bytes = bytes;
    entry.withPrompt = withPrompt;
    if (withPrompt) {
        entry.promptNotes = job.prompt.notes;
        entry.promptChannels = job.prompt.channels;
        entry.promptPrograms = job.prompt.programs;
        entry.promptTicksPerQuarter = job.prompt.ticksPerQuarter;
    }
    entry.analysis = GeneratedSplice::analyze(bytes, withPrompt ? &job.prompt : nullptr);
    ++job.analyses->computed;
    job.analyses->entries.insert(variantIndex, entry);
    return entry.analysis;
}

QJsonObject GeneratorService::variantSummary(const Job &job, int index, const GeneratedSplice::Metrics &m) {
    const bool continueJob = job.mode == MidiComposerBackend::Mode::Continue;
    QJsonObject v;
    v[QStringLiteral("variant")] = index + 1;
    const TickMapper map{job, m.ticksPerQuarter, m.meterNumerator, m.meterDenominator};
    v[continueJob ? QStringLiteral("newNotes") : QStringLiteral("notes")] = m.notes;
    if (m.notes > 0) {
        v[QStringLiteral("firstBar")] = map.bar(m.firstTick);
        v[QStringLiteral("lastBar")] = map.bar(m.lastTick);
    }
    const QMap<int, QList<GeneratedSplice::NoteInfo>> &byChannel = m.voices;
    QJsonArray channels;
    for (auto it = byChannel.constBegin(); it != byChannel.constEnd(); ++it) {
        int lo = 127, hi = 0;
        for (const GeneratedSplice::NoteInfo &n : it.value()) {
            lo = qMin(lo, n.pitch);
            hi = qMax(hi, n.pitch);
        }
        QJsonObject c;
        c[QStringLiteral("channel")] = it.key();
        QString name;
        if (continueJob) {
            name = job.prompt.trackNames.value(it.key());
        } else if (it.key() == 9) {
            name = QStringLiteral("Drums");
        } else {
            name = MidiFile::gmInstrumentNameEnglish(m.programs.value(it.key(), 0)); // for the AI: English
        }
        if (!name.isEmpty()) {
            c[continueJob ? QStringLiteral("track") : QStringLiteral("instrument")] = name;
        }
        c[QStringLiteral("notes")] = int(it.value().size());
        c[QStringLiteral("lowest")] = GeneratorService::pitchName(lo);
        c[QStringLiteral("highest")] = GeneratorService::pitchName(hi);
        c[QStringLiteral("maxPolyphony")] = maxPolyphony(it.value());
        if (it.key() == 9) {
            // which parts the drums have: a beat without hats or cymbals sounds empty
            const GeneratedSplice::DrumParts d = GeneratedSplice::drumParts(it.value());
            c[QStringLiteral("drumParts")] = QJsonObject{{"kick", d.kick}, {"snare", d.snare}, {"hats", d.hats},
                                                          {"cymbals", d.cymbals}, {"toms", d.toms}};
        } else {
            QSet<int> pitches;
            for (const GeneratedSplice::NoteInfo &n : it.value()) pitches.insert(n.pitch);
            c[QStringLiteral("distinctPitches")] = int(pitches.size());
            // a short figure repeated all the time is a loop (ostinato), not a melody
            const int loop = GeneratedSplice::loopPeriod(GeneratedSplice::melodyLine(it.value()));
            if (loop > 0) c[QStringLiteral("repeatsFigureOfNotes")] = loop;
        }
        channels.append(c);
    }
    v[QStringLiteral("channels")] = channels;
    // voices that are not independent: a line doubled in unison or octaves,
    // and lockstep rhythms - the pairs the variant score counts, not a
    // second computation of them
    auto pairs = [](const QList<GeneratedSplice::VoicePair> &list) {
        QJsonArray out;
        for (const GeneratedSplice::VoicePair &p : list) {
            out.append(QJsonObject{{"channels", QJsonArray{qMin(p.upper, p.lower), qMax(p.upper, p.lower)}},
                                   {"percent", int(std::lround(p.share * 100.0))}});
        }
        return out;
    };
    if (!m.doublings.isEmpty()) v[QStringLiteral("octaveDoublings")] = pairs(m.doublings);
    if (!m.lockstep.isEmpty()) v[QStringLiteral("sameRhythm")] = pairs(m.lockstep);
    // onsets off the song's grid (a continuation: the prompt's; else sixteenths or triplets)
    if (m.notes > 0) {
        int grid = 0;
        if (continueJob) {
            QList<int> promptOnsets;
            for (const MidiSnippet::PromptNote &p : job.prompt.notes) promptOnsets << p.tick;
            grid = MidiSnippet::gridOf(promptOnsets, job.prompt.ticksPerQuarter);
        }
        QList<int> onsets;
        for (auto it = byChannel.constBegin(); it != byChannel.constEnd(); ++it) {
            for (const GeneratedSplice::NoteInfo &n : it.value()) onsets << n.tick;
        }
        v[QStringLiteral("offGridPercent")] =
            int(std::lround(MidiSnippet::offGrid(onsets, m.ticksPerQuarter, grid) * 100.0));
    }
    if (continueJob && m.promptNotesMissing > 0) {
        v[QStringLiteral("promptNotesMissing")] = m.promptNotesMissing;
    }
    if (m.droppedNotes > 0) {
        v[QStringLiteral("droppedNotes")] = m.droppedNotes;
    }
    return v;
}

GeneratorService *GeneratorService::instance() {
    static QPointer<GeneratorService> s;
    if (!s) {
        s = new GeneratorService(QCoreApplication::instance());
    }
    return s;
}

GeneratorService::GeneratorService(QObject *parent)
    : QObject(parent), _backend(new MidiComposerBackend(this)), _orpheus(new OrpheusBackend(this)),
      _native(new NativeBackend(this)) {
    NativeModels::migrateLegacySetting();  // the first version's single model folder
    reloadSettings();
    // Both backends report alike; whichever runs, the job is the running one.
    auto wire = [this](auto *backend) {
        using Backend = std::remove_pointer_t<decltype(backend)>;
        connect(backend, &Backend::statusChanged, this, [this](const UiText &text) {
            if (_runningId) {
                // a model on this PC ends its run with a line of what it did
                // differently than asked (onBackendFinished)
                _lastStatus = text;
                _statusAfterProgress = true;
                emit jobStatus(_runningId, text);
            }
        });
        connect(backend, &Backend::progressChanged, this, [this](int percent) {
            if (_runningId) {
                _statusAfterProgress = false;
                emit jobProgress(_runningId, percent);
            }
        });
        // A backend may end a run while its start() is still on the stack (a
        // model that cannot load, a prompt it refuses). That end is delivered
        // after start() has returned: every caller learns its job id first and
        // never sees done() inside the call - a pick window opened after a
        // successful start() would otherwise wait for a job that is already
        // over. The job id ties the late answer to its own job.
        connect(backend, &Backend::finished, this,
                [this](const QList<QByteArray> &variants, qint64 elapsedMs, qint64 seed) {
                    if (_starting) {
                        const int id = _runningId;
                        QMetaObject::invokeMethod(this, [this, id, variants, elapsedMs, seed]() {
                            if (id && _runningId == id) onBackendFinished(variants, elapsedMs, seed);
                        }, Qt::QueuedConnection);
                        return;
                    }
                    onBackendFinished(variants, elapsedMs, seed);
                });
        connect(backend, &Backend::failed, this, [this](const UiText &reported) {
            // The failure brings its kind (a quota is marked by the backend); a
            // backend that names none failed for a reason of its own.
            const UiText error = reported.kind() == UiErrorKind::None ? reported.withKind(UiErrorKind::Other)
                                                                     : reported;
            if (_starting) {
                const int id = _runningId;
                QMetaObject::invokeMethod(this, [this, id, error]() {
                    if (id && _runningId == id) onBackendFailed(error);
                }, Qt::QueuedConnection);
                return;
            }
            onBackendFailed(error);
        });
    };
    wire(_backend);
    wire(_orpheus);
    wire(_native);
    // a variant placed for listening or taken back: the window's modified
    // marker and the pick windows follow
    QPointer<GeneratorService> self(this);
    TentativePlacement::setChangeNotifier([self](MidiFile *file) {
        if (self) {
            emit self->tentativePreviewChanged(file);
        }
    });
}

void GeneratorService::onBackendFinished(const QList<QByteArray> &variants, qint64 elapsedMs, qint64 seed) {
    const int id = _runningId;
    _runningId = 0;
    const Done done = _done;
    _done = nullptr;
    Job *job = mutableJob(id);
    if (!job) {
        return;
    }
    job->variants = variants;
    if (job->mode == MidiComposerBackend::Mode::Inpaint) {
        job->pitches = _orpheus->lastPitches();
    }
    // A backend's line after its final progress, right before the end, says
    // what the run did differently than asked: what a model on this PC could
    // not be told (a key, a meter) or where its variants stopped, and how many
    // variants a Space run could not download. Every backend reports progress
    // 100 right before that line, so a Space's "where it was" line never counts.
    if (_statusAfterProgress && !_lastStatus.english().trimmed().isEmpty()) {
        job->modelNote = _lastStatus;
    }
    if (job->request.model.isEmpty() && _backend->schema().valid) {
        // the server's default model ran: the run read which one that is
        job->modelName = _backend->schema().defaultModel;
    }
    job->elapsedMs = elapsedMs;
    job->seed = seed;
    job->running = false;
    qCInfo(generatorLog).noquote() << "job" << id << "finished:" << variants.size() << "variants in" << elapsedMs
                                   << "ms, model" << logModel(job->modelName);
    const Job snapshot = *job; // done() may start the next job
    emit jobFinished(id);
    if (done) {
        done(snapshot);
    }
}

void GeneratorService::onBackendFailed(const UiText &error) {
    const int id = _runningId;
    _runningId = 0;
    const Done done = _done;
    _done = nullptr;
    Job *job = mutableJob(id);
    if (!job) {
        return;
    }
    job->running = false;
    job->error = error;
    qCWarning(generatorLog).noquote() << "job" << id << "failed:" << error.english().left(300);
    const Job snapshot = *job;
    emit jobFailed(id, error);
    if (done) {
        done(snapshot);
    }
}

MidiComposerBackend *GeneratorService::backend() const {
    return _backend;
}

OrpheusBackend *GeneratorService::orpheus() const {
    return _orpheus;
}

NativeBackend *GeneratorService::native() const {
    return _native;
}

void GeneratorService::releaseModels() {
    _native->releaseModel();
    _orpheus->releaseModel();
}

bool GeneratorService::holdsModels() const {
    return _native->holdsModel() || _orpheus->holdsModel();
}

GeneratorService::RunBudget GeneratorService::runBudget(const QString &model, int promptEvents) {
    RunBudget b;
    if (OrpheusBackend::isOrpheusModel(model)) {
        const OrpheusBackend::Budget orpheus = OrpheusBackend::budget(model, promptEvents);
        b.promptEvents = orpheus.promptEvents;
        b.generateEvents = orpheus.generateEvents;
        b.canStopEarly = NativeModels::isNativeName(model);  // a native Orpheus model
        return b;
    }
    b.promptEvents = kPromptEventBudget;
    b.canStopEarly = NativeBackend::isNativeModel(model);
    b.generateEvents = b.canStopEarly ? int(NativeBackend::kMaxGenerateEvents)
                                      : MidiComposerBackend::Schema().maxGenerateEvents;
    return b;
}

int GeneratorService::promptBudget(const QString &model) {
    return runBudget(model).promptEvents;
}

QString GeneratorService::densityKey(const QString &model) {
    // The rule of AiFileNaming::modelMark, repeated here: the generator is
    // linked without the AI file layer (its tests too).
    QString name = model.trimmed();
    // where it runs is no part of the model: "(native)", "(native, own)"
    name.remove(QRegularExpression(QStringLiteral("\\s*\\((native|on this pc)[^)]*\\)"),
                                   QRegularExpression::CaseInsensitiveOption));
    // midi-composer's Space names its models "generic pretrain model (<model>) by <author>
    // [with <x> lora]": the model in the brackets is the name, a LoRA its variant
    const QRegularExpressionMatch inner = QRegularExpression(QStringLiteral("\\(([^)]+)\\)")).match(name);
    if (inner.hasMatch()) {
        QString mark = inner.captured(1);
        const QRegularExpressionMatch lora =
            QRegularExpression(QStringLiteral("with\\s+(\\S+)\\s+lora"), QRegularExpression::CaseInsensitiveOption)
                .match(name);
        if (lora.hasMatch()) mark += QLatin1Char('-') + lora.captured(1);
        name = mark;
    }
    name.remove(QRegularExpression(QStringLiteral("\\s+model$"), QRegularExpression::CaseInsensitiveOption));
    QString slug;
    for (const QChar c : name.toLower()) {
        if (c.isLetterOrNumber()) {
            slug += c;
        } else if (!slug.endsWith(QLatin1Char('-')) && !slug.isEmpty()) {
            slug += QLatin1Char('-');
        }
    }
    while (slug.endsWith(QLatin1Char('-'))) slug.chop(1);
    return slug.isEmpty() ? QStringLiteral("default") : slug;
}

double GeneratorService::learnedDensity(const QString &model) {
    bool ok = false;
    const double value = AppPaths::settings()
                             ->value(QStringLiteral("Generator/density/") + densityKey(model))
                             .toDouble(&ok);
    return ok && std::isfinite(value) && value > 0.0 ? value : 0.0;
}

void GeneratorService::recordDensity(const QString &model, double sample) {
    if (!(sample > 0.0) || !std::isfinite(sample)) {
        return;
    }
    AppPaths::settings()->setValue(QStringLiteral("Generator/density/") + densityKey(model),
                                   SongPlan::nextDensity(learnedDensity(model), sample));
}

double GeneratorService::recordRunDensity(const Job &job, int variantIndex, int windowStartTick, int windowBars,
                                          double quartersPerBar, int voices) {
    const GeneratedSplice::Analysis a = analysis(job, variantIndex);
    if (!a.ok || a.ticksPerQuarter <= 0 || windowBars < 1 || quartersPerBar <= 0.0) {
        return -1.0;
    }
    int start = windowStartTick;
    if (job.mode == MidiComposerBackend::Mode::Continue) {
        start = int(std::lround(double(windowStartTick - job.prompt.startTick) * double(a.ticksPerQuarter)
                                / double(qMax(1, job.prompt.ticksPerQuarter))));
    }
    const int ticksPerBar = qMax(1, int(std::lround(double(a.ticksPerQuarter) * quartersPerBar)));
    const int end = start + windowBars * ticksPerBar;
    int notes = 0, last = -1;
    for (const GeneratedSplice::NoteInfo &n : a.notes) {
        if (n.tick >= start && n.tick < end) {
            ++notes;
            last = qMax(last, n.tick);
        }
    }
    const int covered = last >= 0 ? (last - start) / ticksPerBar + 1 : 0;
    const double sample = SongPlan::densitySample(notes, covered, windowBars, quartersPerBar, voices,
                                                  job.request.generateEvents);
    recordDensity(job.request.model, sample);
    return sample;
}

QStringList GeneratorService::allModels() const {
    QStringList models = _backend->schema().models + OrpheusBackend::knownModels();
    if (NativeBackend::available()) {
        for (const NativeModels::Model &m : NativeModels::generators()) models << m.name;
    }
    return models;
}

UiText GeneratorService::backendName(const QString &model) const {
    if (NativeModels::isNativeName(model)) {
        //: where a model runs: on this computer; inserted as %2 into "%1 on %2" and as %1 into "the default model of %1"
        return UiText::translate("GeneratorService", "this PC");
    }
    if (OrpheusBackend::isOrpheusModel(model)) {
        return _orpheus->spaceId().isEmpty() ? UiText::translate("GeneratorService", "the Orpheus server %1").arg(serverName(_orpheus->rootUrl()))
                                             //: where a model runs: the Orpheus app hosted as a Hugging Face Space; inserted as %2 into "%1 on %2" and as %1 into "the default model of %1"
                                             : UiText::translate("GeneratorService", "the Orpheus Space");
    }
    return _backend->spaceId().isEmpty() ? UiText::translate("GeneratorService", "the midi-composer server %1").arg(serverName(_backend->rootUrl()))
                                         : UiText::translate("GeneratorService", "the midi-composer Space");
}

UiText GeneratorService::describeModel(const QString &model) const {
    if (model.trimmed().isEmpty()) {
        return UiText::translate("GeneratorService", "the default model of %1").arg(backendName(model));
    }
    return UiText::translate("GeneratorService", "%1 on %2").arg(model).arg(backendName(model));
}

UiText GeneratorService::sourceText(const QString &source) {
    // the keys the editor's own callers use (MidiCreatorWidget, CreatorSession,
    // SongBuilder, SongPlanWidget); a tool caller's name ("MidiPilot", "MidiPilotMCP (...)") is a name
    if (source == QLatin1String("the MidiCreator tab")) {
        return UiText::translate("MidiCreatorWidget", "the MidiCreator tab");
    }
    if (source == QLatin1String("MidiPilot (Creator)")) {
        return UiText::translate("CreatorSession", "MidiPilot (Creator)");
    }
    if (source == QLatin1String("the Song Builder")) {
        return UiText::translate("SongBuilder", "the Song Builder");
    }
    if (source == QLatin1String("the Song Plan tab")) {
        return UiText::translate("SongPlanWidget", "the Song Plan tab");
    }
    return UiText::verbatim(source);
}

void GeneratorService::reloadSettings() {
    if (isBusy()) {
        return; // a running job keeps its server and token; start() reads them again
    }
    auto s = AppPaths::settings();
    const QString url = s->value(QStringLiteral("Generator/space_url")).toString().trimmed();
    // rootFromUserInput(): a Space address typed without "https://" must not
    // become a plain http root.
    _backend->setRootUrl(url.isEmpty() ? QUrl(QString::fromLatin1(MidiComposerBackend::kDefaultUrl))
                                       : GradioClient::rootFromUserInput(url));
    // From the Settings, like every key - and only from the profile that is
    // marked as shared with the MidiCreator (empty = anonymous runs).
    _backend->setToken(GeneratorAccount::token());
    _orpheus->setToken(GeneratorAccount::token());
    const QString orpheusUrl = s->value(QStringLiteral("Generator/orpheus_url")).toString().trimmed();
    _orpheus->setRootUrl(orpheusUrl.isEmpty() ? QUrl(QString::fromLatin1(OrpheusBackend::kUrl))
                                              : GradioClient::rootFromUserInput(orpheusUrl));
}

bool GeneratorService::aiToolsEnabled() {
    return AppPaths::settings()->value(QStringLiteral("Generator/ai_tools"), false).toBool();
}

void GeneratorService::setAiToolsEnabled(bool enabled) {
    if (enabled == aiToolsEnabled()) {
        return;
    }
    AppPaths::settings()->setValue(QStringLiteral("Generator/ai_tools"), enabled);
    emit aiToolsChanged(enabled);
}

bool GeneratorService::isBusy() const {
    return _runningId != 0;
}

bool GeneratorService::isWindingDown() const {
    return _native->isStopping() || _orpheus->isStopping();
}

int GeneratorService::runningJobId() const {
    return _runningId;
}

const GeneratorService::Job *GeneratorService::job(int id) const {
    for (const Job &j : _jobs) {
        if (j.id == id) {
            return &j;
        }
    }
    return nullptr;
}

GeneratorService::Job *GeneratorService::mutableJob(int id) {
    for (Job &j : _jobs) {
        if (j.id == id) {
            return &j;
        }
    }
    return nullptr;
}

const GeneratorService::Job *GeneratorService::latestJob() const {
    return _jobs.isEmpty() ? nullptr : &_jobs.last();
}

QList<int> GeneratorService::jobIds() const {
    QList<int> ids;
    for (const Job &j : _jobs) {
        ids << j.id;
    }
    return ids;
}

MidiSnippet::Result GeneratorService::buildPrompt(MidiFile *file, const PromptSpec &spec) {
    MidiSnippet::Result r;
    if (!file) {
        r.error = UiText::translate("GeneratorService", "No document is open.");
        return r;
    }
    MidiSnippet::Options options;
    options.maxEvents = spec.maxEvents > 0 ? spec.maxEvents : kPromptEventBudget;
    options.seedChannels = spec.seedChannels;
    options.skipMuted = spec.skipMuted;
    for (int t : spec.trackIndexes) {
        MidiTrack *track = t >= 0 ? file->track(t) : nullptr;
        if (!track) {
            r.error = UiText::translate("GeneratorService", "Invalid track index %1 (the document has %n track(s)).", nullptr,
                                        file->numTracks())
                          .arg(t);
            return r;
        }
        options.onlyTracks.append(track);
    }
    switch (spec.source) {
    case PromptSpec::Source::Selection: {
        Selection *sel = Selection::forFile(file);
        const QList<MidiEvent *> events = sel ? sel->selectedEvents() : QList<MidiEvent *>();
        int first = -1, last = -1;
        for (MidiEvent *ev : events) {
            NoteOnEvent *on = dynamic_cast<NoteOnEvent *>(ev);
            if (!on || !on->offEvent()) {
                continue;
            }
            first = first < 0 ? on->midiTime() : qMin(first, on->midiTime());
            last = qMax(last, on->offEvent()->midiTime());
        }
        if (first < 0) {
            r.error = UiText::translate("GeneratorService", "No notes are selected.");
            return r;
        }
        options.startTick = first;
        options.endTick = last;
        options.onlyEvents = events;
        break;
    }
    case PromptSpec::Source::Range:
        if (spec.startTick < 0 || spec.endTick <= spec.startTick) {
            r.error = UiText::translate("GeneratorService", "The prompt range needs 0 <= startTick < endTick.");
            return r;
        }
        options.startTick = spec.startTick;
        options.endTick = spec.endTick;
        break;
    case PromptSpec::Source::BarsBefore: {
        const int at = spec.atTick >= 0 ? spec.atTick : file->cursorTick();
        if (at <= 0) {
            r.error = UiText::translate("GeneratorService", "Place the cursor (or give atTick) after the music to continue.");
            return r;
        }
        int barStart = 0, barEnd = 0;
        const int bar = file->measure(at, &barStart, &barEnd);
        options.startTick = file->startTickOfMeasure(qMax(1, bar - qMax(1, spec.bars)));
        options.endTick = at;
        break;
    }
    }
    return MidiSnippet::build(file, options);
}

MidiSnippet::Result GeneratorService::buildRepitchPrompt(MidiFile *file, int contextBars, int maxEvents,
                                                         QList<MidiComposerBackend::NoteRef> *notes) {
    MidiSnippet::Result r;
    if (!file) {
        r.error = UiText::translate("GeneratorService", "No document is open.");
        return r;
    }
    const QList<NoteOnEvent *> chosen = selectedNotes(file);
    int first = -1, last = -1;
    for (NoteOnEvent *on : chosen) {
        first = first < 0 ? on->midiTime() : qMin(first, on->midiTime());
        last = qMax(last, on->offEvent()->midiTime());
    }
    if (chosen.isEmpty()) {
        r.error = UiText::translate("GeneratorService", "Select the notes that should get new pitches.");
        return r;
    }
    MidiSnippet::Options options;
    int barStart = 0, barEnd = 0;
    const int bar = file->measure(first, &barStart, &barEnd);
    options.startTick = file->startTickOfMeasure(qMax(1, bar - qMax(0, contextBars)));
    options.endTick = last;
    // \a maxEvents is what the model READS before the first chosen note (on
    // the processor less than on the graphics card). The bars of the selection
    // themselves come on top: the model goes through them note by note, up to
    // the most a prompt holds. So the context is cut by whole bars - reported
    // as barsDropped - instead of in the middle of a bar by the model's
    // window, and a long selection is not shortened by a short window.
    const int reads = maxEvents > 0 ? maxEvents : kPromptEventBudget;
    options.maxEvents = reads;
    MidiSnippet::Options selectionOnly = options;
    selectionOnly.startTick = barStart;
    selectionOnly.maxEvents = 1 << 30;
    const MidiSnippet::Result selectionBars = MidiSnippet::build(file, selectionOnly);
    if (selectionBars.ok) {
        options.maxEvents = qMax(reads, qMin(reads + selectionBars.eventCount, kRepitchEventBudget));
    }
    r = MidiSnippet::build(file, options);
    if (!r.ok) {
        return r;
    }
    notes->clear();
    for (NoteOnEvent *on : chosen) {
        if (on->midiTime() < r.startTick) {
            continue;  // in a bar dropped to fit the budget
        }
        notes->append({on->midiTime() - r.startTick, on->channel(), on->note()});
    }
    if (notes->isEmpty()) {
        r.ok = false;
        r.error = UiText::translate("GeneratorService", "The selection is too long for one run - select fewer bars.");
    }
    return r;
}

int GeneratorService::start(const MidiComposerBackend::Request &request,
                            const MidiSnippet::Result &prompt, MidiFile *origin,
                            const QString &source, Done done, UiText *error, const QObject *owner) {
    if (isBusy()) {
        const Job *running = job(_runningId);
        *error = UiText::translate("GeneratorService", "A generation is already running (started by %1). Wait for it, or cancel it "
                    "in the MidiCreator tab.")
                     .arg(running ? sourceText(running->source) :
                                  //: who started the running generation, when that is not known; inserted as %1 into "A generation is already running (started by %1). ..."
                                  UiText::translate("GeneratorService", "someone else"));
        return 0;
    }
    // a live session, a build's reservation, the other work on this PC
    const UiText blocked = refusalFor(request.model, owner);
    if (!blocked.isEmpty()) {
        *error = blocked;
        return 0;
    }
    // A cancelled run on this PC may still be loading its model. Its own backend
    // lets the next run follow it without anyone waiting; a run of the other
    // backend would load a second model next to it.
    const bool nativeOrpheus = NativeModels::isNativeName(request.model) && NativeModels::isOrpheusName(request.model);
    if ((nativeOrpheus && _native->isStopping())
        || (NativeBackend::isNativeModel(request.model) && _orpheus->isStopping())) {
        *error = UiText::translate("GeneratorService", "The cancelled generation is still stopping - try again in a moment.");
        return 0;
    }
    if (NativeModels::isHelperName(request.model)) {
        // it would fall through to the Space, which does not know it either
        *error = UiText::translate("GeneratorService", "\"%1\" belongs to the Transcribe tab (recordings to MIDI) - it cannot compose.").arg(request.model);
        return 0;
    }
    if (NativeModels::isNativeName(request.model)) {
        // Refused here, before a job exists: a model chosen to run on this PC
        // that cannot run here (removed meanwhile, or a build without the
        // runtime) ends with a sentence - it is never handed to a server, and
        // the caller hears it from this call instead of in the middle of it.
        if (!NativeBackend::available()) {
            *error = UiText::translate("GeneratorService", "This build has no ONNX Runtime - \"%1\" cannot run on this PC. Choose a Space model.")
                         .arg(request.model);
            return 0;
        }
        if (NativeModels::folderFor(request.model).isEmpty()) {
            *error = UiText::translate("GeneratorService", "The model \"%1\" is not installed on this PC - \"Models...\" in the MidiCreator tab "
                        "downloads it, or choose another model.")
                         .arg(request.model);
            return 0;
        }
    }
    const bool repitchJob = request.mode == MidiComposerBackend::Mode::Inpaint;
    const bool continueJob = request.mode == MidiComposerBackend::Mode::Continue || repitchJob;
    if (continueJob && (!prompt.ok || prompt.smf.isEmpty())) {
        *error = prompt.error.isEmpty() ? UiText::translate("GeneratorService", "There is no prompt to continue.") : prompt.error;
        return 0;
    }
    if (repitchJob && !(NativeModels::isOrpheusName(request.model) && OrpheusBackend::nativeAvailable())) {
        *error = UiText::translate("GeneratorService", "Re-pitching runs with a native Orpheus model: choose one as the model (MidiCreator > "
                    "Models... downloads one).");
        return 0;
    }
    if (repitchJob && request.repitch.isEmpty()) {
        *error = UiText::translate("GeneratorService", "No notes to re-pitch.");
        return 0;
    }
    reloadSettings();

    // Orpheus and the models on this PC take General MIDI programs. Instrument
    // NAMES are mapped here by the editor's own list (and the server's, when
    // it is known) - a name that stands for no instrument is refused: left
    // out, the run would ignore part of the chosen band without a word.
    const bool orpheusJob = OrpheusBackend::isOrpheusModel(request.model);
    const bool nativeJob = NativeBackend::isNativeModel(request.model);
    QList<int> programs = request.instrumentPrograms;
    if ((orpheusJob || nativeJob) && !request.instruments.isEmpty()) {
        QStringList unknown;
        for (int program : ComposeFrame::programsOf(request.instruments, _backend->schema().instruments, &unknown)) {
            if (!programs.contains(program)) {
                programs.append(program);
            }
        }
        if (!unknown.isEmpty()) {
            *error = UiText::translate("GeneratorService", "Unknown instrument \"%1\" - instruments are named as in General MIDI.")
                         .arg(unknown.first().simplified().left(60));
            return 0;
        }
    }
    // Names and numbers together can come to more than the 15 pitched
    // channels a prompt has: refused as the tools and the tab refuse it,
    // instead of the extra instruments being dropped without a word.
    if (programs.size() > 15) {
        *error = UiText::translate("GeneratorService", "At most 15 instruments (%1 were asked for, names and program numbers together).")
                     .arg(programs.size());
        return 0;
    }

    Job job;
    job.id = _nextId++;
    job.source = source;
    job.owner = owner;
    job.mode = request.mode;
    job.request = request;
    job.modelName = request.model;
    job.backend = backendName(request.model);
    job.origin = origin;
    if (continueJob) {
        job.prompt = prompt;
    }
    if (repitchJob) {
        // the prompt was just made from this selection: what did not fit into
        // it is told with the result, not kept quiet
        job.repitchSelected = qMax(int(selectedNotes(origin).size()), int(request.repitch.size()));
    }
    job.running = true;
    _jobs.append(job);
    _runningId = job.id;
    trimJobs();
    _done = done;
    qCInfo(generatorLog).noquote() << "job" << job.id << "starts:" << modeName(request.mode) << "with"
                                   << logModel(request.model) << "on" << job.backend.english() << "for" << source;

    MidiComposerBackend::Request r = request;
    if (continueJob) {
        r.promptSmf = prompt.smf;
        r.promptEvents = 512;
    }
    emit jobStarted(job.id);
    if (_runningId != job.id) {
        // a listener cancelled it from inside jobStarted (cancel() has ended
        // the job): no backend is started for a job that no longer runs - its
        // end would be taken for the next job's
        return job.id;
    }
    _orpheusJob = orpheusJob;
    if (_orpheusJob || nativeJob) {
        r.instrumentPrograms = programs;
    }
    // Switching between a midi-composer and an Orpheus model on this PC: the
    // one not in use lets go of its memory first - two models loaded side by
    // side do not fit on many graphics cards.
    if (nativeJob && !_orpheus->isRunning()) {
        _orpheus->releaseModel();
    } else if (nativeOrpheus && !_native->isRunning()) {
        _native->releaseModel();
    }
    _lastStatus = UiText();
    _statusAfterProgress = false;
    // (an end the backend reports from inside its start() arrives queued)
    _starting = true;
    if (_runOverride) {
        _runOverride(r);  // tests only: a scripted run instead of a server or a model
    } else if (_orpheusJob) {
        _orpheus->start(r);
    } else if (nativeJob) {
        _native->start(r);
    } else {
        _backend->start(r);
    }
    _starting = false;
    return job.id;
}

void GeneratorService::cancel() {
    if (!_runningId) {
        return;
    }
    const int id = _runningId;
    _runningId = 0;
    const Done done = _done;
    _done = nullptr;
    _backend->cancel();
    _orpheus->cancel();
    _native->cancel();
    qCInfo(generatorLog) << "job" << id << "cancelled";
    Job *job = mutableJob(id);
    if (!job) {
        emit jobCancelled(id);
        return;
    }
    job->running = false;
    job->error = UiText::translate("GeneratorService", "Cancelled.").withKind(UiErrorKind::Cancelled);
    const Job snapshot = *job;
    emit jobCancelled(id);
    // Whoever started it hears the end too (an MCP reply, an agent step) -
    // the caller that cancelled has dropped its callback already.
    if (done) {
        done(snapshot);
    }
}

int GeneratorService::addJobForTests(Job job) {
    job.id = _nextId++;
    job.running = false;
    _jobs.append(job);
    trimJobs();
    return job.id;
}

void GeneratorService::trimJobs() {
    // Per caller, newest first: a song build's sections never push the tab's
    // or an agent's variants out before they are used.
    QHash<QString, int> kept;
    for (int i = int(_jobs.size()) - 1; i >= 0; --i) {
        const Job &j = _jobs.at(i);
        if (j.id == _runningId) {
            continue;
        }
        const QString caller = j.owner ? QStringLiteral("owner %1").arg(quintptr(j.owner))
                                       : QStringLiteral("source ") + j.source;
        if (++kept[caller] > (j.owner ? kKeptOwnedJobs : kKeptJobs)) {
            _jobs.removeAt(i);
        }
    }
}

QJsonObject GeneratorService::jobSummary(const Job &job) {
    QJsonObject s;
    s[QStringLiteral("jobId")] = job.id;
    s[QStringLiteral("mode")] = job.mode == MidiComposerBackend::Mode::Continue ? QStringLiteral("continue")
                                : job.mode == MidiComposerBackend::Mode::Inpaint ? QStringLiteral("repitch")
                                                                                 : QStringLiteral("compose");
    s[QStringLiteral("seed")] = job.seed >= 0 ? QJsonValue(double(job.seed)) : QJsonValue();
    s[QStringLiteral("elapsedSeconds")] = std::round(double(job.elapsedMs) / 100.0) / 10.0;
    s[QStringLiteral("model")] = !job.modelName.isEmpty()       ? job.modelName
                                 : job.request.model.isEmpty() ? QStringLiteral("(Space default)")
                                                               : job.request.model;
    if (!job.backend.isEmpty()) {
        s[QStringLiteral("backend")] = job.backend.english(); // "this PC", or the server the prompt went to
    }
    if (job.mode == MidiComposerBackend::Mode::Continue) {
        QJsonObject p;
        p[QStringLiteral("notes")] = int(job.prompt.notes.size());
        p[QStringLiteral("channels")] = [&]() {
            QJsonArray a;
            for (int ch : job.prompt.channels) a.append(ch);
            return a;
        }();
        if (job.origin) {
            int s1 = 0, e1 = 0;
            p[QStringLiteral("firstBar")] = job.origin->measure(job.prompt.startTick, &s1, &e1);
            p[QStringLiteral("endTick")] = job.prompt.endTick;
        }
        if (job.prompt.barsDropped > 0) {
            p[QStringLiteral("barsDroppedToFit")] = job.prompt.barsDropped;
        }
        s[QStringLiteral("prompt")] = p;
    }
    if (job.mode == MidiComposerBackend::Mode::Inpaint) {
        // how much of the selection the model got: a long one loses its first
        // bars to the model's reach, and nobody would know
        QJsonObject p;
        p[QStringLiteral("selectedNotes")] = qMax(job.repitchSelected, int(job.request.repitch.size()));
        p[QStringLiteral("notesSent")] = int(job.request.repitch.size());
        if (job.prompt.barsDropped > 0) {
            p[QStringLiteral("barsDroppedToFit")] = job.prompt.barsDropped;
        }
        s[QStringLiteral("prompt")] = p;
    } else {
        // more events asked for than one run writes: the variants are shorter
        // than the request says - told here instead of ending in silence
        const int most = runBudget(job.request.model, job.mode == MidiComposerBackend::Mode::Continue
                                                          ? job.prompt.eventCount : -1).generateEvents;
        if (job.request.generateEvents > most) {
            s[QStringLiteral("lengthAsked")] = job.request.generateEvents;
            s[QStringLiteral("lengthPerRunMaximum")] = most;
        }
    }
    if (!job.error.isEmpty()) {
        s[QStringLiteral("error")] = job.error.english();
    }
    if (!job.modelNote.isEmpty()) {
        s[QStringLiteral("modelNote")] = job.modelNote.english(); // what the model was not told, where it stopped
    }
    QJsonArray variants;
    for (int i = 0; i < job.variants.size(); ++i) {
        variants.append(wholeVariantSummary(job, i));
    }
    s[QStringLiteral("variants")] = variants;
    return s;
}

QJsonObject GeneratorService::variantNotes(const Job &job, int variantIndex, int maxNotes) {
    if (variantIndex < 0 || variantIndex >= job.variants.size()) {
        return failure(UiText::translate("GeneratorService", "Variant %1 does not exist (the job has %n variant(s)).", nullptr,
                                         int(job.variants.size()))
                           .arg(variantIndex + 1));
    }
    if (job.mode == MidiComposerBackend::Mode::Inpaint) {
        // the selected notes with their old and new pitches, at document ticks
        const QList<int> pitches = job.pitches.value(variantIndex);
        QJsonArray notes;
        for (int i = 0; i < job.request.repitch.size() && notes.size() < qBound(1, maxNotes, 2000); ++i) {
            const MidiComposerBackend::NoteRef &n = job.request.repitch[i];
            QJsonObject o;
            o[QStringLiteral("tick")] = job.prompt.startTick + n.tick;
            o[QStringLiteral("channel")] = n.channel;
            o[QStringLiteral("pitch")] = n.pitch;
            const int to = pitches.value(i, -1);
            o[QStringLiteral("newPitch")] = to;
            if (to >= 0) o[QStringLiteral("newName")] = pitchName(to);
            notes.append(o);
        }
        QJsonObject r;
        r[QStringLiteral("success")] = true;
        r[QStringLiteral("jobId")] = job.id;
        r[QStringLiteral("variant")] = variantIndex + 1;
        r[QStringLiteral("ticks")] = QStringLiteral("document ticks");
        r[QStringLiteral("notes")] = notes;
        return r;
    }
    const GeneratedSplice::Analysis a = analysis(job, variantIndex);
    if (!a.ok) {
        return failure(UiText::translate("GeneratorService", "The variant is not a readable MIDI file."));
    }
    const TickMapper map{job, a.ticksPerQuarter, a.meterNumerator, a.meterDenominator};
    const int limit = qBound(1, maxNotes, 2000);
    QJsonArray notes;
    for (const GeneratedSplice::NoteInfo &n : a.notes) {
        if (notes.size() >= limit) {
            break;
        }
        const int tick = map.tick(n.tick);
        QJsonObject o;
        o[QStringLiteral("tick")] = tick;
        o[QStringLiteral("bar")] = map.bar(n.tick);
        o[QStringLiteral("channel")] = n.channel;
        o[QStringLiteral("pitch")] = n.pitch;
        o[QStringLiteral("name")] = pitchName(n.pitch);
        o[QStringLiteral("velocity")] = n.velocity;
        o[QStringLiteral("duration")] = qMax(1, map.tick(n.tick + n.duration) - tick);
        notes.append(o);
    }
    QJsonObject r;
    r[QStringLiteral("success")] = true;
    r[QStringLiteral("jobId")] = job.id;
    r[QStringLiteral("variant")] = variantIndex + 1;
    r[QStringLiteral("ticks")] = map.onDocument() ? QStringLiteral("document ticks (insert places them here)")
                                                  : QStringLiteral("ticks of the variant itself");
    r[QStringLiteral("ticksPerQuarter")] = map.ticksPerQuarter();
    r[QStringLiteral("meter")] = QStringLiteral("%1/%2").arg(a.meterNumerator).arg(a.meterDenominator);
    r[QStringLiteral("totalNotes")] = int(a.notes.size());
    r[QStringLiteral("truncated")] = a.notes.size() > notes.size();
    r[QStringLiteral("notes")] = notes;
    return r;
}

QJsonObject GeneratorService::insertVariant(int jobId, int variantIndex, const QString &actor, bool asNewTracks,
                                            UiText *error) {
    const auto refused = [error](const UiText &why) {
        if (error) *error = why;
        return failure(why);
    };
    const Job *j = job(jobId);
    if (!j) {
        return refused(UiText::translate("GeneratorService", "Unknown jobId %1 (only the last %2 jobs of each caller are kept).").arg(jobId).arg(kKeptJobs));
    }
    if (j->running) {
        return refused(UiText::translate("GeneratorService", "Job %1 is still running.").arg(jobId));
    }
    if (variantIndex < 0 || variantIndex >= j->variants.size()) {
        return refused(UiText::translate("GeneratorService", "Variant %1 does not exist (the job has %n variant(s)).", nullptr,
                                         int(j->variants.size()))
                           .arg(variantIndex + 1));
    }
    if (j->owner) {
        // The Song Plan's build or MidiPilot's Creator placed its variant
        // itself: inserting one again places a section twice or breaks a pick.
        return refused(UiText::translate("GeneratorService", "Job %1 belongs to the Song Plan or MidiPilot's Creator, which placed its variant itself - "
                          "open the variant as a new document to look at it.").arg(jobId));
    }
    // During a live session every edit reaches the peers, and a viewer's
    // insert would change only its own copy (the tab's Insert refuses too).
    const UiText live = liveSessionRefusal();
    if (!live.isEmpty()) {
        return refused(live);
    }
    if (j->mode == MidiComposerBackend::Mode::Inpaint) {
        return applyRepitch(jobId, variantIndex, actor, error);
    }
    if (j->mode != MidiComposerBackend::Mode::Continue) {
        return refused(UiText::translate("GeneratorService", "Insert is for continue jobs - open a compose variant as a new document."));
    }
    MidiFile *origin = j->origin;
    if (!origin) {
        return refused(UiText::translate("GeneratorService", "The source document of job %1 was closed - open the variant as a new "
                          "document instead.").arg(jobId));
    }
    UiText unreadable;
    MidiFile *generated = loadMidi(j->variants.at(variantIndex), &unreadable);
    if (!generated) {
        return refused(unreadable);
    }
    const QString label = QStringLiteral("v%1").arg(variantIndex + 1);
    GeneratedSplice::Plan plan = GeneratedSplice::plan(generated, j->prompt, label);
    if (!plan.ok) {
        MidiFile::destroyDetached(generated);
        return refused(plan.error);
    }
    // Continuing a piece step by step must not grow a track per step: the
    // notes go into the track that plays the channel in the prompt's bars -
    // the way the Song Plan and MidiPilot's Creator write. New tracks only
    // when asked for (or for a channel no track plays).
    QJsonArray intoTracks;
    if (!asNewTracks) {
        const QHash<int, MidiTrack *> owners =
            SongAssembly::tracksByChannel(origin, j->prompt.startTick, qMax(j->prompt.startTick + 1, j->prompt.endTick));
        for (TrackImport::Track &t : plan.tracks) {
            MidiTrack *track = owners.value(t.assignedChannel, nullptr);
            if (track && origin->tracks()->contains(track)) {
                t.existing = track;
                intoTracks.append(track->name());
            }
        }
    }
    const int windowStart = j->prompt.startTick;
    const int targetTpq = origin->ticksPerQuarter();
    const int generatedTpq = plan.generatedTpq;
    const QHash<MidiEvent *, int> channelOf = plan.channelOf;
    int skipped = 0;
    TrackImport::Options options;
    options.oneNotePerOnset = true; // overlaid on what is there: never two notes on one key
    options.skippedNotes = &skipped;
    const int firstTrack = TrackImport::apply(
        origin, plan.tracks,
        (actor.isEmpty() ? QStringLiteral("MidiCreator: insert ")
                         : actor + QStringLiteral(": MidiCreator insert "))
            + label + QStringLiteral(" (") + QString::number(plan.newNotes)
            + QStringLiteral(" notes)"),
        [=](int tick) { return GeneratedSplice::targetTick(tick, generatedTpq, targetTpq, windowStart); },
        [channelOf](MidiEvent *ev) { return channelOf.value(ev, ev->channel()); }, {}, options);
    // the insert holds copies: the variant's own events go with its file
    MidiFile::destroyDetached(generated);

    int s = 0, e = 0;
    const int firstTick = GeneratedSplice::targetTick(plan.firstNewTick, generatedTpq, targetTpq, windowStart);
    const int firstBar = origin->measure(firstTick, &s, &e);
    const int lastBar = origin->measure(
        GeneratedSplice::targetTick(plan.lastNewTick, generatedTpq, targetTpq, windowStart), &s, &e);
    QJsonObject r;
    r[QStringLiteral("success")] = true;
    r[QStringLiteral("insertedNotes")] = plan.newNotes - skipped;
    QJsonArray names;
    for (const TrackImport::Track &t : plan.tracks) {
        if (!t.existing) names.append(t.name);
    }
    r[QStringLiteral("tracksCreated")] = int(names.size());
    if (!names.isEmpty()) {
        r[QStringLiteral("firstNewTrackIndex")] = firstTrack;
        r[QStringLiteral("trackNames")] = names;
    }
    if (!intoTracks.isEmpty()) {
        r[QStringLiteral("intoTracks")] = intoTracks;
    }
    r[QStringLiteral("firstBar")] = firstBar;
    r[QStringLiteral("lastBar")] = lastBar;
    if (plan.droppedNotes > 0) {
        r[QStringLiteral("droppedNotes")] = plan.droppedNotes;
    }
    if (skipped > 0) {
        r[QStringLiteral("duplicatesLeftOut")] = skipped; // a note of that key already started there
    }
    // The model may start the new part before the prompt's end (it does not
    // always hear rests leading up to the cursor): said, not found by ear.
    if (plan.firstNewTick >= 0 && firstTick < j->prompt.endTick) {
        r[QStringLiteral("startsBeforePromptEnd")] = true;
        r[QStringLiteral("promptEndBar")] = origin->measure(j->prompt.endTick, &s, &e);
    }
    r[QStringLiteral("note")] = intoTracks.isEmpty()
        ? QStringLiteral("Only notes were inserted, as new tracks (the channels keep their instruments). One undo "
                         "step removes the whole insert.")
        : QStringLiteral("Only notes were inserted, into the tracks that play those channels (the channels keep "
                         "their instruments). One undo step removes the whole insert.");
    return r;
}

QJsonObject GeneratorService::applyRepitch(int jobId, int variantIndex, const QString &actor, UiText *error) {
    const auto refused = [error](const UiText &why) {
        if (error) *error = why;
        return failure(why);
    };
    const Job *j = job(jobId);
    if (!j) {
        return refused(UiText::translate("GeneratorService", "Unknown jobId %1 (only the last %2 jobs of each caller are kept).").arg(jobId).arg(kKeptJobs));
    }
    if (j->running) {
        return refused(UiText::translate("GeneratorService", "Job %1 is still running.").arg(jobId));
    }
    if (j->mode != MidiComposerBackend::Mode::Inpaint || variantIndex < 0 || variantIndex >= j->pitches.size()) {
        return refused(UiText::translate("GeneratorService", "Variant %1 of job %2 has no new pitches.").arg(variantIndex + 1).arg(jobId));
    }
    if (j->owner) {
        return refused(UiText::translate("GeneratorService", "Job %1 belongs to the Song Plan or MidiPilot's Creator, which placed its variant itself.")
                           .arg(jobId));
    }
    const UiText live = liveSessionRefusal(); // as insertVariant()
    if (!live.isEmpty()) {
        return refused(live);
    }
    MidiFile *origin = j->origin;
    if (!origin) {
        return refused(UiText::translate("GeneratorService", "The source document of job %1 was closed - open the variant as a new "
                          "document instead.").arg(jobId));
    }
    // find each note again (the user may have edited meanwhile): its note-on at
    // the tick, on the channel, with the old pitch
    const QList<int> pitches = j->pitches.at(variantIndex);
    QList<QPair<NoteOnEvent *, int>> changes;
    int missing = 0;
    for (int i = 0; i < j->request.repitch.size() && i < pitches.size(); ++i) {
        const MidiComposerBackend::NoteRef &n = j->request.repitch[i];
        if (pitches[i] < 0 || pitches[i] == n.pitch) {
            continue;
        }
        const int tick = j->prompt.startTick + n.tick;
        NoteOnEvent *found = nullptr;
        QMultiMap<int, MidiEvent *> *map = origin->channel(n.channel)->eventMap();
        for (auto it = map->find(tick); it != map->end() && it.key() == tick && !found; ++it) {
            NoteOnEvent *on = dynamic_cast<NoteOnEvent *>(it.value());
            if (on && on->note() == n.pitch) {
                bool taken = false;
                for (const auto &c : changes) taken = taken || c.first == on;
                if (!taken) found = on;
            }
        }
        if (found) {
            changes.append({found, pitches[i]});
        } else {
            ++missing;
        }
    }
    // One note per channel, pitch and onset: a new pitch another note of the
    // channel has at that onset (as the pitches will be) is left out - two
    // notes on one key cut each other off.
    QHash<NoteOnEvent *, int> finalPitch;
    for (const auto &c : changes) {
        finalPitch.insert(c.first, c.second);
    }
    // Repeated until nothing changes: a note left out keeps its old pitch,
    // which may be the new pitch of a note accepted before it (60->64 accepted,
    // then 64->67 left out: both would sound 64).
    int collisions = 0;
    for (bool changed = true; changed;) {
        changed = false;
        for (const auto &c : changes) {
            if (!finalPitch.contains(c.first)) {
                continue; // left out already
            }
            const int tick = c.first->midiTime();
            QMultiMap<int, MidiEvent *> *map = origin->channel(c.first->channel())->eventMap();
            bool clash = false;
            for (auto it = map->find(tick); it != map->end() && it.key() == tick && !clash; ++it) {
                NoteOnEvent *other = dynamic_cast<NoteOnEvent *>(it.value());
                clash = other && other != c.first && finalPitch.value(other, other->note()) == c.second;
            }
            if (clash) {
                finalPitch.remove(c.first);
                ++collisions;
                changed = true;
            }
        }
    }
    QList<QPair<NoteOnEvent *, int>> applied;
    for (const auto &c : changes) {
        if (finalPitch.contains(c.first)) {
            applied.append(c);
        }
    }
    if (!applied.isEmpty()) {
        const int changed = int(applied.size());
        origin->protocol()->startNewAction(actor.isEmpty()
            ? UiText::translate("GeneratorService", "MidiCreator: re-pitch v%1 (%n note(s))", nullptr, changed)
                  .arg(variantIndex + 1)
            : UiText::translate("GeneratorService", "%1: MidiCreator re-pitch v%2 (%n note(s))", nullptr, changed)
                  .arg(actor)
                  .arg(variantIndex + 1));
        for (const auto &c : applied) {
            c.first->setNote(c.second);
        }
        // A note of the new pitch still sounding at the onset ends there, and
        // the re-pitched note ends where its pitch starts again.
        for (const auto &c : applied) {
            NoteOnEvent *on = c.first;
            const int tick = on->midiTime();
            int nextOnset = INT_MAX;
            QMultiMap<int, MidiEvent *> *map = origin->channel(on->channel())->eventMap();
            QList<OffEvent *> heldOver;
            for (auto it = map->begin(); it != map->end(); ++it) {
                NoteOnEvent *other = dynamic_cast<NoteOnEvent *>(it.value());
                if (!other || other == on || !other->offEvent() || other->note() != on->note()) {
                    continue;
                }
                if (it.key() > tick) {
                    nextOnset = qMin(nextOnset, it.key());
                    break; // sorted by tick: the first later one is the next onset
                }
                if (it.key() < tick && other->offEvent()->midiTime() > tick) {
                    heldOver.append(other->offEvent());
                }
            }
            for (OffEvent *off : heldOver) {
                off->setMidiTime(tick, true);
            }
            if (on->offEvent() && nextOnset < on->offEvent()->midiTime()) {
                on->offEvent()->setMidiTime(nextOnset, true);
            }
        }
        origin->protocol()->endAction();
    }
    QJsonObject r;
    r[QStringLiteral("success")] = true;
    r[QStringLiteral("changedNotes")] = int(applied.size());
    if (missing > 0) {
        r[QStringLiteral("missingNotes")] = missing;
    }
    if (collisions > 0) {
        r[QStringLiteral("duplicatesLeftOut")] = collisions; // the channel had that pitch there already
    }
    r[QStringLiteral("note")] = QStringLiteral("Only pitches changed (timing, lengths, velocities and "
                                               "instruments stay). One undo step restores them.");
    return r;
}

QJsonObject GeneratorService::openVariant(int jobId, int variantIndex, MainWindow *mainWindow, UiText *error) {
    const auto refused = [error](const UiText &why) {
        if (error) *error = why;
        return failure(why);
    };
    const Job *j = job(jobId);
    if (!j) {
        return refused(UiText::translate("GeneratorService", "Unknown jobId %1 (only the last %2 jobs of each caller are kept).").arg(jobId).arg(kKeptJobs));
    }
    if (j->running) {
        return refused(UiText::translate("GeneratorService", "Job %1 is still running.").arg(jobId));
    }
    if (variantIndex < 0 || variantIndex >= j->variants.size()) {
        return refused(UiText::translate("GeneratorService", "Variant %1 does not exist (the job has %n variant(s)).", nullptr,
                                         int(j->variants.size()))
                           .arg(variantIndex + 1));
    }
    if (!mainWindow) {
        return refused(UiText::translate("GeneratorService", "Main window not available."));
    }
    // a live session keeps the editor on its one document: no new tab (the
    // tab's Open refuses too)
    const UiText live = liveSessionRefusal();
    if (!live.isEmpty()) {
        return refused(live);
    }
    const QString title = tr("MidiCreator #%1 v%2").arg(jobId).arg(variantIndex + 1);
    UiText notOpened;
    // the model that wrote it (the server's default, read from the run, when none was named)
    const QString model = j->request.model.isEmpty() ? j->modelName : j->request.model;
    MidiFile *doc = mainWindow->openGeneratedDocument(j->variants.at(variantIndex), title, &notOpened, model);
    if (!doc) {
        return refused(notOpened);
    }
    QJsonObject r;
    r[QStringLiteral("success")] = true;
    r[QStringLiteral("title")] = mainWindow->documentShownTitle(doc);   // as its tab and list_documents name it
    r[QStringLiteral("documentIndex")] = mainWindow->documentListIndexOf(doc);
    // "The active tab" and no more: which document a tool caller works on is
    // its own binding, and it does not follow the tab. The tool layer adds
    // how each caller moves to the new document (GeneratorTools::bindingNote).
    r[QStringLiteral("note")] = QStringLiteral(
        "The variant is open as a new, untitled tab - the active tab in the editor. Use the "
        "cross-tab tools (import_tracks_from_document) to bring parts into another document.");
    return r;
}

MidiFile *GeneratorService::loadVariant(const QByteArray &bytes, UiText *error) {
    return loadMidi(bytes, error);
}

void GeneratorService::freeVariant(MidiFile *file) {
    MidiFile::destroyDetached(file);
}

bool GeneratorService::runsOnThisPc(const QString &model) {
    return NativeModels::isNativeName(model);
}

UiText GeneratorService::deviceRefusal(const QString &model) const {
    // A Space or a server of the user's own shares no processor or graphics
    // card with the work on this PC.
    return runsOnThisPc(model) && _blocker ? _blocker() : UiText();
}

UiText GeneratorService::refusalFor(const QString &model, const QObject *owner) const {
    const UiText live = liveSessionRefusal();
    if (!live.isEmpty()) {
        return live;
    }
    // A build between its sections: its next section would find the
    // generator taken and stop.
    if (_reservation.owner && _reservation.owner != owner) {
        return _reservation.refusal;
    }
    return deviceRefusal(model);
}

UiText GeneratorService::blockedReason() const {
    const UiText live = liveSessionRefusal();
    if (!live.isEmpty()) {
        return live;
    }
    if (_reservation.owner) {
        return _reservation.refusal;
    }
    return _blocker ? _blocker() : UiText();
}

bool GeneratorService::reserve(const QObject *owner, const UiText &refusal, bool onThisPc) {
    if (!owner || (_reservation.owner && _reservation.owner != owner)) {
        return false;
    }
    const bool fresh = _reservation.owner != owner;
    _reservation.owner = owner;
    _reservation.refusal = refusal;
    _reservation.onThisPc = onThisPc;
    if (fresh) {
        _reservation.waiting = false;
    }
    return true;
}

void GeneratorService::setReservationWaiting(const QObject *owner, bool waiting) {
    if (owner && _reservation.owner == owner) {
        _reservation.waiting = waiting;
    }
}

void GeneratorService::release(const QObject *owner) {
    if (owner && _reservation.owner == owner) {
        _reservation = Reservation();
    }
}

UiText GeneratorService::localWorkRefusal() const {
    const UiText live = liveSessionRefusal();
    if (!live.isEmpty()) {
        return live;
    }
    if (isWindingDown()) {
        return UiText::translate("GeneratorService", "The cancelled generation is still stopping - try again in a moment.");
    }
    const Job *running = job(_runningId);
    if (_runningId && running && runsOnThisPc(running->request.model)) {
        return UiText::translate("GeneratorService", "The MidiCreator is generating on this PC - wait for it or cancel it first.");
    }
    // A build whose runs are on this PC: between its sections (the language
    // model picks) the next one starts any moment. Waiting for the user's
    // pick it uses nothing - the transcription may run, and the build's next
    // section waits for it (SongBuilder).
    if (_reservation.owner && _reservation.onThisPc && !_reservation.waiting) {
        return UiText::translate("GeneratorService", "A song is being built on this PC - wait for it or stop it first.");
    }
    return UiText();
}

void GeneratorService::coordinateLocalJobs() {
    // Both would want the same processor or graphics card - and only work on
    // this PC does: a generation on a Space and a transcription run together.
    TranscribeService::instance()->setBlocker([]() { return GeneratorService::instance()->localWorkRefusal(); });
    GeneratorService::instance()->setBlocker([]() {
        TranscribeService *transcriber = TranscribeService::instance();
        if (transcriber->isWindingDown()) {
            return UiText::translate("GeneratorService", "The cancelled transcription is still finishing its last step - try again in a moment.");
        }
        return transcriber->isBusy()
                   ? UiText::translate("GeneratorService", "A transcription is running on this PC - wait for it or cancel it in the Transcribe tab.")
                   : UiText();
    });
    // A transcription on the graphics card needs its memory: an idle
    // generator's loaded models load again at its next run anyway.
    TranscribeService::instance()->setBeforeStart([]() {
        GeneratorService *service = GeneratorService::instance();
        if (NativeDevice::preferred() == NativeDevice::Device::Cuda && !service->isBusy()
            && !service->isWindingDown() && service->holdsModels()) {
            qCInfo(generatorLog) << "generator models released for a transcription on the graphics card";
            service->releaseModels();
        }
    });
}

void GeneratorService::setLiveSessionCheck(std::function<bool()> active) {
    _liveSession = std::move(active);
}

UiText GeneratorService::liveSessionRefusal() const {
    if (!_liveSession || !_liveSession()) {
        return UiText();
    }
    // Whatever a generation places - also a variant that is only in the
    // document for listening - would reach every peer as an edit. One
    // sentence for every refused feature (generating, a song build,
    // MidiPilot's Creator, opening a result as a tab).
    return UiText::translate("GeneratorService", "The MidiCreator features are not available during a live collaboration session - end the "
              "session first.");
}

void GeneratorService::takeBackPreviews(MidiFile *file) {
    TentativePlacement::takeBackAll(file);
}

bool GeneratorService::hasTentativePreview(const MidiFile *file) const {
    return TentativePlacement::anyInDocument(file);
}

bool GeneratorService::tentativePreviewIsOnlyChange(const MidiFile *file) const {
    return TentativePlacement::onlyChangeIn(file);
}

QString GeneratorService::pitchName(int pitch) {
    static const char *const kNames[] = {"C", "C#", "D", "D#", "E", "F",
                                         "F#", "G", "G#", "A", "A#", "B"};
    const int p = qBound(0, pitch, 127);
    return QString::fromLatin1(kNames[p % 12]) + QString::number(p / 12 - 1);
}
