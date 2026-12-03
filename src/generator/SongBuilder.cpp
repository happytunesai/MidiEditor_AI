#include "SongBuilder.h"

#include "GeneratedSplice.h"
#include "GeneratorLog.h"
#include "ModelChoice.h"
#include "NativeModels.h"

#include "../AppPaths.h"
#include "../ai/AiClient.h"
#include "../ai/ProviderProfileStore.h"
#include "../gui/MainWindow.h"
#include "../midi/MidiFile.h"
#include "../midi/MidiPlayer.h"
#include "../protocol/Protocol.h"

#include <QCoreApplication>
#include <QJsonArray>
#include <QJsonDocument>
#include <QSettings>
#include <QTimer>

#include <algorithm>
#include <cmath>

namespace {

// How many variants the language model sees for a pick (the best by score).
constexpr int kVariantsForThePick = 4;

// The most a pick's answer may cost. It is one small JSON object; the room is
// for a model that cannot answer without thinking first.
constexpr int kPickOutputTokens = 4096;

// The language model chosen in this process (SongBuilder::setLanguageModel).
struct LanguageModelChoice {
    bool set = false;
    QString profile;
    QString model;
};

LanguageModelChoice &languageModelChoice() {
    static LanguageModelChoice choice;
    return choice;
}

// The run that fills a section's end, counted after the section's own run.
QString fillRunName(int fillIndex) {
    return fillIndex <= 0 ? SongBuilder::tr("a second run") : SongBuilder::tr("a third run");
}

QString lastBarsText(int bars) {
    return bars == 1 ? SongBuilder::tr("the last bar") : SongBuilder::tr("the last %1 bars").arg(bars);
}

QList<int> sortedChannels(const QSet<int> &channels) {
    QList<int> list(channels.begin(), channels.end());
    std::sort(list.begin(), list.end());
    return list;
}

QString pickSystemPrompt() {
    return QStringLiteral(
        "You choose one of several MIDI variants that a MIDI-generation model wrote for ONE "
        "section of a song. Each variant is described by numbers: per channel the notes, range, "
        "polyphony, distinctPitches and repeatsFigureOfNotes (the channel repeats a figure of that "
        "many notes over and over - 1-4 is a loop or ostinato, not a melody), for the drums their "
        "drumParts (kick, snare, hats, cymbals, toms); octaveDoublings and sameRhythm name channels "
        "that are not independent; plus a heuristic score with its reasons. Judge ONLY from these "
        "numbers (offGridPercent: onsets between the song's grid steps - sloppy) - never call a "
        "line varied or melodic when it has few distinct pitches or "
        "repeats a short figure, never call voices independent when they double or move in the "
        "same rhythm, and do not praise what a variant does not have. Flaws that rule a variant "
        "out when another one avoids them: an instrument doubling another (octaveDoublings - it "
        "adds no line and wastes a performer), drums without kick or snare, or without hats or "
        "cymbals. Prefer the variant that covers the whole section, has the wanted instruments "
        "and a full beat, a lead with many distinct pitches and no short loop, and fits the "
        "section's intent and the song's genre; respect what to avoid. Answer with JSON only: "
        "{\"variant\": <number>, \"reason\": \"<at most 12 words, from the numbers>\"}");
}

} // namespace

SongBuilder *SongBuilder::instance() {
    static QPointer<SongBuilder> s;
    if (!s) {
        s = new SongBuilder(QCoreApplication::instance());
    }
    return s;
}

SongBuilder::SongBuilder(QObject *parent)
    : QObject(parent), _ai(new AiClient(this)), _pickAi(new AiClient(this)) {
    // The planner: the plan streams in (a request that cannot stream ends in
    // responseReceived).
    connect(_ai, &AiClient::responseReceived, this,
            [this](const QString &content, const QJsonObject &) { onPlanResponse(content); });
    connect(_ai, &AiClient::streamFinished, this,
            [this](const QString &content, const QJsonObject &) { onPlanResponse(content); });
    connect(_ai, &AiClient::streamDelta, this, [this](const QString &text) {
        if (!_planning) return;
        _planText += text;
        emit planWriting(_planText);
    });
    connect(_ai, &AiClient::streamReasoningDelta, this, [this](const QString &text) {
        if (_planning) emit planThinking(text);
    });
    connect(_ai, &AiClient::retrying, this, [this](const QString &message) {
        if (_planning) emit planStatus(_planRequest, message);
    });
    // The shown sentence, as before: the builder's own error texts are not on
    // the display bridge yet (Phase 54).
    connect(_ai, &AiClient::errorOccurred, this,
            [this](const AiError &error) { onPlanError(error.message.display()); });
    // The pick: a connection of its own, so that a plan asked for during a
    // build (by MidiPilot, an MCP client) never takes it from the build.
    connect(_pickAi, &AiClient::responseReceived, this,
            [this](const QString &content, const QJsonObject &) { onPickResponse(content); });
    connect(_pickAi, &AiClient::streamFinished, this,
            [this](const QString &content, const QJsonObject &) { onPickResponse(content); });
    connect(_pickAi, &AiClient::errorOccurred, this,
            [this](const AiError &error) { onPickError(error.message.display()); });
    // Cancelled elsewhere (the MidiCreator tab, an agent): the build stops
    // there - Resume generates the section again.
    connect(GeneratorService::instance(), &GeneratorService::jobCancelled, this, [this](int id) {
        if (!_running || id != _jobId) {
            return;
        }
        _jobId = 0;
        ++_generation; // the job's done callback comes too late then
        // cancelled by hand: the build stops (fail() would otherwise offer
        // the variants a "Generate Again" replaced, as after a failed run)
        _regenerating = false;
        if (_filling) {
            // the section's variant is in the song: it stays, as it is
            appendResult(finalResult());
            fail(tr("The run that filled a section's end was cancelled - the section stays as it is; Resume "
                    "continues with the next one."));
            return;
        }
        fail(tr("The generation was cancelled - Resume builds the section again."));
    });
    _placement.setBeforeEdit([this]() { stopPlayback(); });
}

bool SongBuilder::isPlanning() const {
    return _planning;
}

bool SongBuilder::isRunning() const {
    return _running;
}

bool SongBuilder::isBuildJob(int id) const {
    const GeneratorService::Job *job = GeneratorService::instance()->job(id);
    return job && job->owner == this;
}

void SongBuilder::reserveGenerator() {
    // The build's next section needs the generator the moment a pick is
    // made: a run someone else starts in between would stop the build.
    const QString midiModel = _options.midiModel.isEmpty() ? _plan.model : _options.midiModel;
    const ModelChoice::Companion composer = ModelChoice::companionFor(midiModel);
    const bool onThisPc = GeneratorService::runsOnThisPc(midiModel)
                          || (composer.ok() && GeneratorService::runsOnThisPc(composer.model));
    GeneratorService *service = GeneratorService::instance();
    service->reserve(this,
                     tr("A song is being built - its next section needs the MIDI model. Wait until it is done, or stop "
                        "it in the Song Plan tab."),
                     onThisPc);
    service->setReservationWaiting(this, false);
}

bool SongBuilder::canResume() const {
    return _started && !_running && _song && _index < _plan.sections.size();
}

MidiFile *SongBuilder::song() const {
    return _song;
}

const SongPlan::Plan &SongBuilder::plan() const {
    return _plan;
}

QList<SongBuilder::SectionResult> SongBuilder::results() const {
    return _results;
}

QString SongBuilder::plannerName() {
    if (_planning) {
        return _ai->model(); // preparing it again would reset the running request's connection
    }
    return prepareLanguageModel(_ai) ? _ai->model() : QString();
}

QString SongBuilder::languageModelProfile() {
    const LanguageModelChoice &choice = languageModelChoice();
    return choice.set ? choice.profile
                      : AppPaths::settings()->value(QStringLiteral("Generator/song_llm_profile")).toString();
}

QString SongBuilder::languageModelModel() {
    const LanguageModelChoice &choice = languageModelChoice();
    return choice.set ? choice.model
                      : AppPaths::settings()->value(QStringLiteral("Generator/song_llm_model")).toString();
}

void SongBuilder::setLanguageModel(const QString &profile, const QString &model) {
    LanguageModelChoice &choice = languageModelChoice();
    choice.set = true;
    choice.profile = profile;
    choice.model = profile.isEmpty() ? QString() : model;
    auto s = AppPaths::settings();
    if (profile.isEmpty()) {
        s->remove(QStringLiteral("Generator/song_llm_profile"));
        s->remove(QStringLiteral("Generator/song_llm_model"));
        return;
    }
    s->setValue(QStringLiteral("Generator/song_llm_profile"), profile);
    s->setValue(QStringLiteral("Generator/song_llm_model"), model);
}

bool SongBuilder::fillSectionsEnabled() {
    return AppPaths::settings()->value(QStringLiteral("Generator/fill_sections"), true).toBool();
}

bool SongBuilder::prepareLanguageModel(AiClient *client) {
    client->reloadSettings(); // MidiPilot's connection - also ends an earlier transient one
    const QString profile = languageModelProfile();
    if (!profile.isEmpty()) {
        bool ok = false;
        const ProviderProfileStore::Profile p = ProviderProfileStore::load(profile, &ok);
        if (ok) {
            const QString model = languageModelModel();
            client->useTransientConnection(p.provider, p.baseUrl, ProviderProfileStore::apiKeyFor(profile),
                                           model.isEmpty() ? p.model : model);
        }
        // a vanished profile: MidiPilot's connection
    }
    return client->isConfigured() && !client->model().isEmpty();
}

QString SongBuilder::planRefusal() const {
    if (_planning) {
        return _planSource.isEmpty()
            ? tr("The planner is busy with a request from the Song Plan tab - wait for it or cancel it there.")
            : tr("The planner is busy with a request from %1 - wait for it, or cancel it in the Song Plan tab.")
                  .arg(_planSource);
    }
    return QString();
}

// The texts below reach the tab and tool callers alike (plan_song): they name
// places either can find.
int SongBuilder::requestPlan(const SongPlan::Brief &brief, const QString &source, QString *error) {
    QString refusal = planRefusal();
    if (refusal.isEmpty()) {
        // the build it is for is refused during a live session (the Song Plan's
        // features are one): said now, before a language model is paid for it
        refusal = GeneratorService::instance()->liveSessionRefusal();
    }
    if (refusal.isEmpty() && brief.style.trimmed().isEmpty() && brief.description.trimmed().isEmpty()) {
        refusal = tr("Describe the style or the song first.");
    }
    if (refusal.isEmpty() && !prepareLanguageModel(_ai)) {
        refusal = tr("No language model - choose one in the Song Plan tab or set up MidiPilot's provider in "
                     "the Settings.");
    }
    if (!refusal.isEmpty()) {
        if (error) *error = refusal;
        return 0;
    }
    _planning = true;
    const int id = ++_planRequest;
    _planSource = source;
    _planText.clear();
    const QString message = SongPlan::plannerUserMessage(brief);
    emit planStatus(id, tr("Planning the song with %1...").arg(_ai->model()));
    emit planRequested(_ai->model(), message, false, source, QString());
    emit planBrief(brief, source);
    // A plan is a long answer: thinking and effort as MidiPilot has them, but
    // not its output limit - one chosen for chat answers cuts a plan in the
    // middle, and half a plan cannot be read.
    _ai->useTransientRequestSettings(_ai->thinkingEnabled(), QString(), 0);
    _ai->setNextRequestPolicyOverride(false, QString());
    _ai->sendStreamingRequest(SongPlan::plannerSystemPrompt(), QJsonArray(), message);
    return id;
}

int SongBuilder::refinePlan(const QString &planJson, const QString &instruction, const QString &source,
                            QString *error) {
    QString refusal = planRefusal();
    if (refusal.isEmpty()) {
        refusal = GeneratorService::instance()->liveSessionRefusal(); // as requestPlan()
    }
    if (refusal.isEmpty() && instruction.trimmed().isEmpty()) {
        refusal = tr("Say what should change.");
    }
    if (refusal.isEmpty() && !prepareLanguageModel(_ai)) {
        refusal = tr("No language model - choose one in the Song Plan tab or set up MidiPilot's provider in "
                     "the Settings.");
    }
    if (!refusal.isEmpty()) {
        if (error) *error = refusal;
        return 0;
    }
    _planning = true;
    const int id = ++_planRequest;
    _planSource = source;
    _planText.clear();
    emit planStatus(id, tr("Changing the plan with %1...").arg(_ai->model()));
    // the plan the change is made to - the tab shows what changed against it
    emit planRequested(_ai->model(), instruction.trimmed(), true, source, planJson);
    _ai->useTransientRequestSettings(_ai->thinkingEnabled(), QString(), 0); // as in requestPlan()
    _ai->setNextRequestPolicyOverride(false, QString());
    _ai->sendStreamingRequest(SongPlan::plannerSystemPrompt(), QJsonArray(),
                              SongPlan::refineUserMessage(planJson, instruction));
    return id;
}

bool SongBuilder::cancelPlan(int requestId) {
    if (!_planning || (requestId != 0 && requestId != _planRequest)) {
        return false;
    }
    // AiClient::cancelRequest() aborts the reply without waiting and sends
    // nothing of its own: the request ends here, and its answer can no longer
    // replace a plan anywhere.
    _planning = false;
    _planText.clear();
    _ai->cancelRequest();
    emit planCancelled(_planRequest);
    return true;
}

bool SongBuilder::start(const SongPlan::Plan &plan, MainWindow *mainWindow, const Options &options,
                        const QString &source, QString *error) {
    if (_running) {
        *error = tr("A song is already being built.");
        return false;
    }
    if (!plan.ok) {
        *error = plan.error.isEmpty() ? tr("The plan is not valid.") : plan.error;
        return false;
    }
    // Orpheus only continues: the first section and every other compose
    // section are written by a midi-composer model. With Orpheus on this PC
    // that is one installed here - and without one the build does not start,
    // instead of sending those sections to a Space nobody chose.
    const QString midiModel = options.midiModel.isEmpty() ? plan.model : options.midiModel;
    const ModelChoice::Companion composer = ModelChoice::companionFor(midiModel);
    if (!composer.ok()) {
        *error = composer.refusal;
        return false;
    }
    if (!mainWindow) {
        *error = tr("Main window not available.");
        return false;
    }
    if (GeneratorService::instance()->isBusy()) {
        *error = tr("A generation is running - wait for it first.");
        return false;
    }
    // e.g. a transcription on the same processor or graphics card: asked BEFORE the
    // song's tab opens, not at the first section - for both models a build runs
    QString blocked = GeneratorService::instance()->refusalFor(midiModel, this);
    if (blocked.isEmpty() && composer.model != midiModel) {
        blocked = GeneratorService::instance()->refusalFor(composer.model, this);
    }
    if (!blocked.isEmpty()) {
        *error = blocked;
        return false;
    }
    SongAssembly::BandLayout layout = SongAssembly::layoutFor(plan);
    QString openError;
    MidiFile *song = mainWindow->openGeneratedDocument(
        SongAssembly::emptySongSmf(plan, layout), tr("Song: %1").arg(plan.title), &openError, midiModel);
    if (!song) {
        *error = openError;
        return false;
    }
    _plan = plan;
    _layout = layout;
    _song = song;
    _tracks = SongAssembly::bandTracks(song, layout);
    _mainWindow = mainWindow;
    _options = options;
    _source = source;
    _index = 0;
    _tick = 0;
    _results.clear();
    _waitingForPick = false;
    _pickOnResume = false;
    _askOnResume = false;
    _waitingForDevice = false;
    _regenerating = false;
    _suggested = -1;
    _suggestion.clear();
    _placement.keep(); // nothing of an earlier build
    _placedNotes.clear();
    _filling = false;
    _sectionStep.clear();
    _started = true;
    _running = true;
    ++_buildNumber;
    reserveGenerator();
    qCInfo(generatorLog).noquote() << "song build" << _buildNumber << "starts:" << plan.sections.size()
                                   << "sections, model" << (midiModel.isEmpty() ? QStringLiteral("(server default)")
                                                                                : midiModel);
    // The tab closed while the build runs or waits for a pick: it ends at
    // once, instead of staying "running" until someone presses Stop.
    disconnect(_songWatch);
    _songWatch = connect(song, &QObject::destroyed, this, [this]() { onSongGone(); });
    const int generation = ++_generation;
    emit started(SongPlan::toJson(plan), _source);
    const QString picker = options.userPicks
        ? (options.aiPicks ? tr("you pick the variants, the language model suggests")
                           : tr("you pick the variants"))
        : options.aiPicks ? tr("the language model picks the variants")
                          : tr("the score picks the variants");
    emit status(tr("Building \"%1\" for %2: %3 sections, %4 bars (weirdness %5%, accuracy %6%, %7).")
                    .arg(plan.title, _source.isEmpty() ? tr("the Song Builder") : _source,
                         QString::number(plan.sections.size()), QString::number(plan.totalBars()),
                         QString::number(int(std::lround(options.weirdness * 100))),
                         QString::number(int(std::lround(options.accuracy * 100))), picker));
    // which model writes, and where: said before the first note is asked for
    GeneratorService *service = GeneratorService::instance();
    emit status(composer.model == midiModel
                    ? tr("MIDI model: %1.").arg(service->describeModel(midiModel))
                    : tr("MIDI model: %1; new material and bars with drums only: %2.")
                          .arg(service->describeModel(midiModel), service->describeModel(composer.model)));
    QTimer::singleShot(0, this, [this, generation]() {
        if (generation == _generation) {
            runSection();
        }
    });
    return true;
}

bool SongBuilder::resume(QString *error, const Options *options) {
    if (!canResume()) {
        *error = tr("There is no stopped song to continue.");
        return false;
    }
    // also the offer that needs no generation: its variants go into the song
    const QString live = GeneratorService::instance()->liveSessionRefusal();
    if (!live.isEmpty()) {
        *error = live;
        return false;
    }
    // What the tab shows now is what the rest is built with - after a quota
    // stop that is often another MIDI model. Checked as start() checks it (an
    // Orpheus model on this PC needs a composer here too), applied once the
    // build really goes on.
    const QString oldModel = _options.midiModel.isEmpty() ? _plan.model : _options.midiModel;
    const QString newModel = options ? (options->midiModel.isEmpty() ? _plan.model : options->midiModel) : oldModel;
    if (options) {
        const ModelChoice::Companion composer = ModelChoice::companionFor(newModel);
        if (!composer.ok()) {
            *error = composer.refusal;
            return false;
        }
    }
    auto applyOptions = [this, options, oldModel, newModel]() {
        if (!options) {
            return;
        }
        _options = *options;
        if (newModel != oldModel) {
            emit status(tr("Resumed with another MIDI model: %1.")
                            .arg(GeneratorService::instance()->describeModel(newModel)));
        }
    };
    // Also before the variants that waited are offered again: the build takes
    // the generator back (reserveGenerator()), and its next run would find it
    // busy with someone else's.
    if (GeneratorService::instance()->isBusy()) {
        *error = tr("A generation is running - wait for it first.");
        return false;
    }
    if (_pickOnResume && !_pendingJob.variants.isEmpty()) {
        applyOptions();
        _running = true;
        reserveGenerator();
        qCInfo(generatorLog) << "song build" << _buildNumber << "resumes at section" << _index + 1
                             << "with the variants it had";
        const int generation = ++_generation;
        if (_options.userPicks) {
            // Stopped while the variants waited for a pick: the same ones
            // again - and the language model's suggestion asked for again
            // when the stop came while it was thinking.
            const bool ask = _askOnResume && _options.aiPicks;
            _askOnResume = false;
            QTimer::singleShot(0, this, [this, generation, ask]() {
                if (generation != _generation) {
                    return;
                }
                if (ask) {
                    const GeneratorService::Job job = _pendingJob;
                    askLanguageModel(job, SongPlan::candidates(_scores, 1).value(0, 0));
                } else {
                    offerPick(_pendingJob, _suggested, _suggestion);
                }
            });
        } else {
            _askOnResume = false;
            // the picker was switched away from "you pick": the waiting
            // variants are picked as the build now picks
            _pickOnResume = false;
            QTimer::singleShot(0, this, [this, generation]() {
                if (generation != _generation) {
                    return;
                }
                const GeneratorService::Job job = _pendingJob;
                const int best = SongPlan::candidates(_scores, 1).value(0, 0);
                if (_options.aiPicks) {
                    askLanguageModel(job, best);
                } else {
                    place(job, best, tr("score %1: %2").arg(_scores.value(best).total, 0, 'f', 2)
                                         .arg(_scores.value(best).reason));
                }
            });
        }
        return true;
    }
    QString blocked = GeneratorService::instance()->refusalFor(newModel, this);
    const ModelChoice::Companion composer = ModelChoice::companionFor(newModel);
    if (blocked.isEmpty() && composer.ok() && composer.model != newModel) {
        blocked = GeneratorService::instance()->refusalFor(composer.model, this);
    }
    if (!blocked.isEmpty()) {
        *error = blocked;
        return false;
    }
    applyOptions();
    _running = true;
    reserveGenerator();
    qCInfo(generatorLog) << "song build" << _buildNumber << "resumes at section" << _index + 1;
    const int generation = ++_generation;
    QTimer::singleShot(0, this, [this, generation]() {
        if (generation == _generation) {
            runSection();
        }
    });
    return true;
}

void SongBuilder::stop() {
    if (!_running) {
        return;
    }
    _running = false;
    ++_generation;
    const bool wasPicking = _picking;
    if (_picking) {
        _picking = false;
        _pickAi->cancelRequest();
    }
    // only our own job (the reservation kept others out, but a job of the
    // build that is already over must not cancel someone else's)
    GeneratorService *service = GeneratorService::instance();
    if (_jobId && service->runningJobId() == _jobId) {
        service->cancel();
    }
    _jobId = 0;
    _waitingForDevice = false;
    _regenerating = false;
    if (_filling && _song) {
        // stopped while its end was being filled: the section's variant is in
        // the song and stays - Resume goes on with the next section
        appendResult(finalResult());
    }
    _filling = false;
    if (_waitingForPick) {
        endPick(true);
    } else if (wasPicking && _song && !_pendingJob.variants.isEmpty()) {
        // The variants are complete - only the language model's pick was
        // pending: Resume asks it again instead of running the generator
        // (and a Space's quota) for new ones.
        _pickOnResume = true;
        _askOnResume = true;
    }
    service->release(this);
    qCInfo(generatorLog) << "song build" << _buildNumber << "stopped at section" << _index + 1;
    emit stopped();
}

void SongBuilder::onSongGone() {
    if (!_running) {
        return; // a stopped build simply cannot be resumed (canResume())
    }
    ++_generation; // the job's done callback and queued steps come too late
    if (_picking) {
        _picking = false;
        _pickAi->cancelRequest();
    }
    // only our own job, and without the "cancelled" failure of its own
    const int jobId = _jobId;
    _jobId = 0;
    GeneratorService *service = GeneratorService::instance();
    if (jobId && service->runningJobId() == jobId) {
        service->cancel();
    }
    _placement.keep(); // gone with the song
    _sectionStep.clear();
    _filling = false;
    _waitingForPick = false;
    _pickOnResume = false;
    _askOnResume = false;
    _waitingForDevice = false;
    _regenerating = false;
    _running = false;
    service->release(this);
    qCInfo(generatorLog) << "song build" << _buildNumber << "ended: its tab was closed";
    // told a turn later: the song is in the middle of being destroyed, and
    // whoever listens may look at the open documents - unless a new build
    // began meanwhile, which this must not report as failed
    const int generation = _generation;
    QTimer::singleShot(0, this, [this, generation]() {
        if (generation == _generation) {
            emit failed(tr("The song's tab was closed."));
        }
    });
}

int SongBuilder::sectionStart() const {
    return _tick;
}

int SongBuilder::sectionEnd() const {
    return _tick + _plan.sections.at(_index).bars * SongAssembly::ticksPerBar(_song, _plan);
}

bool SongBuilder::bandTracksIntact() const {
    // The user may edit the song meanwhile - but the band tracks must stay.
    for (MidiTrack *track : _tracks) {
        if (!_song->tracks()->contains(track)) {
            return false;
        }
    }
    return true;
}

void SongBuilder::runSection() {
    if (!_running) {
        return;
    }
    if (!_song) {
        fail(tr("The song's tab was closed."));
        return;
    }
    if (_index >= _plan.sections.size()) {
        finishSong();
        return;
    }
    if (!bandTracksIntact()) {
        fail(tr("A band track of the song was removed - the build cannot continue."));
        return;
    }
    const SongPlan::Section &s = _plan.sections.at(_index);
    emit status(tr("Section %1/%2: %3 (%4 bars)...").arg(_index + 1).arg(_plan.sections.size())
                    .arg(s.name, QString::number(s.bars)));

    if (s.source == SongPlan::Source::Repeat) {
        const SectionResult *original = nullptr;
        for (const SectionResult &r : _results) {
            if (r.name == s.repeatOf) {
                original = &r;
            }
        }
        if (original) {
            SectionResult r;
            r.name = s.name;
            r.startTick = _tick;
            r.endTick = _tick + (original->endTick - original->startTick);
            r.bars = original->bars;
            // a copy of the song's bars: the original's filled end comes with
            // it, and so do bars that stayed empty
            r.emptyBarsAtEnd = original->emptyBarsAtEnd;
            const QString label = tr("Song: %1 (repeat of %2)").arg(s.name, s.repeatOf);
            qCInfo(generatorLog) << "song build" << _buildNumber << "section" << _index + 1 << "of"
                                 << _plan.sections.size() << ": repeat, no model";
            Protocol *protocol = _song->protocol();
            const int depthBefore = protocol->stepsBack();
            r.notes = SongAssembly::repeatSection(_song, original->startTick, original->endTick, _tick,
                                                  s.transpose, label);
            // the marker joins the copy's step: one undo takes back the section
            _sectionStep.start(_song, label, protocol->stepsBack() > depthBefore);
            addSectionMarker(r.startTick, s.name);
            _sectionStep.clear();
            r.how = s.transpose ? tr("repeat of %1 (%2%3)")
                                      .arg(s.repeatOf, s.transpose > 0 ? QStringLiteral("+") : QString(),
                                           QString::number(s.transpose))
                                : tr("repeat of %1").arg(s.repeatOf);
            advance(r);
            return;
        }
        // the original failed or was skipped: generate instead
    }

    const int tpb = SongAssembly::ticksPerBar(_song, _plan);
    // a suggestion belongs to the section it was made for: a Resume of this
    // one must not offer the last section's
    _suggested = -1;
    _suggestion.clear();
    _varyFrom = -1;
    _varyKeepTicks = 0;
    if (s.source == SongPlan::Source::Vary) {
        for (const SectionResult &r : _results) {
            if (r.name == s.repeatOf) {
                _varyFrom = r.startTick;
                _varyKeepTicks = qMin(s.keep, r.bars) * tpb;
            }
        }
        // the original failed or was skipped: continue instead
    }
    // the red thread: every variant is compared with the song so far
    _songProfile = SongAssembly::pitchClassProfile(_song, 0, _tick);
    // continue with its own band: the model hears the song so far, the new
    // instruments are announced to it, only the section's band is kept.
    // A variation plays the original's band (or its own): announced like a
    // continue's, so an instrument that enters only after the bars taken over
    // (or that the section before left out - a breakdown) still reaches the
    // model - and kept like one, since its prompt reaches back before the
    // original and what played only there does not belong to it.
    _sectionChannels.clear();
    const bool varies = s.source == SongPlan::Source::Vary && _varyFrom >= 0;
    const bool ownBand = (s.source == SongPlan::Source::Continue || s.source == SongPlan::Source::Vary)
                         && !s.instruments.isEmpty();
    if (varies || ownBand) {
        const SongPlan::SectionBand band = SongPlan::sectionBand(_plan, _index);
        if (band.keepsOnly) {
            for (int program : band.programs) {
                const int ch = _layout.channelForProgram(program);
                if (ch >= 0) _sectionChannels.insert(ch);
            }
            if (band.drums && _layout.drums) {
                _sectionChannels.insert(9);
            }
        }
    }

    MidiComposerBackend::Request request;
    const QString midiModel = _options.midiModel.isEmpty() ? _plan.model : _options.midiModel;
    const bool orpheus = OrpheusBackend::isOrpheusModel(midiModel);
    request.model = midiModel;
    request.temperature = SongPlan::effectiveTemperature(s.temperature, _options.weirdness);
    request.topP = SongPlan::effectiveTopP(_options.weirdness);
    request.topK = SongPlan::effectiveTopK(_options.weirdness);
    request.seed = -1;

    MidiSnippet::Result prompt;
    _composing = s.source == SongPlan::Source::Compose || s.source == SongPlan::Source::Repeat;
    if (!_composing) {
        // continue: the 8 bars before; vary: the original's first bars and
        // what led into them - the model develops them anew
        GeneratorService::PromptSpec spec;
        spec.source = GeneratorService::PromptSpec::Source::Range;
        spec.endTick = _varyFrom >= 0 ? _varyFrom + _varyKeepTicks : _tick;
        // Orpheus reads far more of the song (it continues best with context)
        spec.startTick = qMax(0, spec.endTick - (orpheus ? 16 : 8) * tpb);
        spec.maxEvents = GeneratorService::promptBudget(midiModel);
        spec.seedChannels = QList<int>(_sectionChannels.begin(), _sectionChannels.end());
        std::sort(spec.seedChannels.begin(), spec.seedChannels.end());
        // The build hears the song it wrote, not the user's listening setup:
        // a channel muted or soloed in the song's tab (to audition a pick, say)
        // still goes into the prompt - otherwise it would drop out of every
        // section after this one.
        spec.skipMuted = false;
        // A window that holds no note (a rest before the section) is not the
        // end of the song: the song from its start is heard instead, and the
        // prompt budget drops bars from its front.
        auto buildWindow = [this, &spec]() {
            MidiSnippet::Result result = GeneratorService::buildPrompt(_song, spec);
            if (promptOutcome(result, spec.startTick == 0) == PromptOutcome::LookFurtherBack) {
                spec.startTick = 0;
                result = GeneratorService::buildPrompt(_song, spec);
            }
            return result;
        };
        prompt = buildWindow();
        // (the notes decide, not the announced channels: drums with a new
        // instrument announced are still drums only)
        if (prompt.ok && orpheus && MidiSnippet::drumsOnly(prompt)) {
            // Orpheus needs a pitched note to go on from: midi-composer
            // continues drums alone (with its own prompt length)
            const ModelChoice::Companion companion = ModelChoice::companionFor(midiModel);
            if (!companion.ok()) {
                fail(tr("%1: %2").arg(s.name, companion.refusal));
                return;
            }
            request.model = companion.model;
            spec.startTick = qMax(0, spec.endTick - 8 * tpb);
            spec.maxEvents = GeneratorService::promptBudget(request.model);
            prompt = buildWindow();
        }
        switch (promptOutcome(prompt, spec.startTick == 0)) {
        case PromptOutcome::Continue:
            break;
        case PromptOutcome::Compose:
        case PromptOutcome::LookFurtherBack: // (the window starts at the song's start by now)
            _composing = true; // nothing audible in the whole song before it - compose with the whole band
            _varyFrom = -1;
            _varyKeepTicks = 0;
            break;
        case PromptOutcome::Fail:
            // not "nothing to continue": a new idea in the middle of the song
            // would break its red thread without a word
            fail(tr("%1: %2").arg(s.name, prompt.error));
            return;
        }
    }
    if (_composing) {
        request.mode = MidiComposerBackend::Mode::Compose;
        if (orpheus) {
            // Orpheus is a continuation model (its own Space says so): new
            // material comes from midi-composer, which takes tempo, meter, key
            // and instruments natively - Orpheus continues and varies from there
            const ModelChoice::Companion companion = ModelChoice::companionFor(midiModel);
            if (!companion.ok()) {
                // (start() asks too; a model deleted since then ends here)
                fail(tr("%1: %2").arg(s.name, companion.refusal));
                return;
            }
            request.model = companion.model;
        }
        request.instrumentPrograms = SongPlan::composeInstruments(_plan, s); // the lead first
        request.drumKit = (s.drums && _plan.hasDrums()) ? _plan.drumKit : QStringLiteral("None");
        request.bpm = _plan.bpm;
        request.timeSignature = _plan.timeSignature;
        request.keySignature = _plan.key;
    } else {
        request.mode = MidiComposerBackend::Mode::Continue;
    }
    // The length, now that the model and the prompt are settled: a
    // continuation writes the voices it hears in the prompt (the announced
    // ones included), not the plan's whole band - and no more than one run of
    // this model writes on this device.
    const int voices = _composing
        ? int(request.instrumentPrograms.size()) + (request.drumKit != QLatin1String("None") ? 2 : 0)
        : SongPlan::continuedVoices(prompt.channels);
    const GeneratorService::RunBudget budget =
        GeneratorService::runBudget(request.model, _composing ? -1 : prompt.eventCount);
    SongPlan::Section sized = s;
    if (_composing) {
        sized.source = SongPlan::Source::Compose; // also a continue that had nothing to continue
    } else if (_varyFrom < 0) {
        sized.source = SongPlan::Source::Continue; // a variation without its original writes every bar
    }
    // how densely THIS model writes, once its runs have shown it
    const double learned = GeneratorService::learnedDensity(request.model);
    request.generateEvents = SongPlan::defaultLength(_plan, sized, _composing ? 0 : voices, budget.generateEvents,
                                                     SongPlan::budgetDensity(learned));
    // On this PC every variant stops once it has passed the section's end,
    // so the run gets all one run of the model writes: no section runs out
    // of events early, and none writes music that is cut away. A length the
    // plan sets stays. A Space run cannot stop early: it keeps the estimate.
    if (budget.canStopEarly) {
        const int newTicks = sectionEnd() - sectionStart() - (_varyFrom >= 0 ? _varyKeepTicks : 0);
        request.stopAfterQuarters = stopQuarters(newTicks, _song->ticksPerQuarter(), _plan.quartersPerBar());
        if (!_composing) {
            request.promptEndQuarters = promptEndQuarters(prompt);
        }
        if (request.stopAfterQuarters > 0.0 && s.length <= 0) {
            // twice the estimate, not all the run could write: the stop ends it at the
            // end anyway, and Orpheus reserves its cache for every token allowed
            // (on an 8 GB graphics card the whole sequence would not fit)
            request.generateEvents = qMin(budget.generateEvents, 2 * request.generateEvents);
        }
    }
    _runVoices = voices;
    // the model of THIS section and where it runs (compose sections and
    // drums-only bars of an Orpheus build have another one) - before the
    // warning below, which stays the last line then
    emit status(tr("Section %1/%2: %3 - %4 with %5...")
                    .arg(_index + 1).arg(_plan.sections.size())
                    .arg(s.name, _composing ? tr("new material") : tr("continued"),
                         GeneratorService::instance()->describeModel(request.model)));
    // A section longer than one run fills is not filled by that run, whatever
    // is asked for: said before the run and with the section's result.
    const int newBars = sized.source == SongPlan::Source::Vary ? qMax(1, s.bars - s.keep) : s.bars;
    _runBars = SongPlan::barsFor(budget.generateEvents, _plan.quartersPerBar(), voices,
                                 SongPlan::writtenDensity(learned));
    if (_runBars >= newBars) {
        _runBars = 0; // one run is enough
    } else if (fillSectionsEnabled()) {
        emit status(tr("Section %1/%2: %3 - one run of the model writes about %4 of its %5 bars for %6 voices; "
                       "more runs continue it to the end.")
                        .arg(_index + 1).arg(_plan.sections.size()).arg(s.name, QString::number(_runBars), QString::number(newBars), QString::number(voices)));
    } else {
        emit status(tr("Section %1/%2: %3 - one run of the model writes about %4 of its %5 bars for %6 voices; "
                       "the last bars may stay empty (shorter sections or fewer instruments fill them).")
                        .arg(_index + 1).arg(_plan.sections.size()).arg(s.name, QString::number(_runBars), QString::number(newBars), QString::number(voices)));
    }
    qCInfo(generatorLog).noquote() << "song build" << _buildNumber << "section" << _index + 1 << "of"
                                   << _plan.sections.size() << ":"
                                   << (_composing ? "compose" : _varyFrom >= 0 ? "vary" : "continue") << "with"
                                   << (request.model.isEmpty() ? QStringLiteral("(server default)") : request.model);
    startGeneration(request, prompt);
}

bool SongBuilder::startGeneration(const MidiComposerBackend::Request &request,
                                  const MidiSnippet::Result &prompt, bool fill) {
    const int generation = _generation;
    GeneratorService *service = GeneratorService::instance();
    // A transcription started while the build waited for the user's pick
    // (it uses no device then): the section's run on this PC waits for it
    // instead of stopping the build. A fill run is not worth the wait.
    if (!fill && !service->isBusy() && service->liveSessionRefusal().isEmpty()) {
        const QString device = service->deviceRefusal(request.model);
        if (!device.isEmpty()) {
            if (!_waitingForDevice) {
                _waitingForDevice = true;
                emit status(tr("Section %1/%2: %3 - waits until this PC's processor or graphics card is free (%4)")
                                .arg(QString::number(_index + 1), QString::number(_plan.sections.size()),
                                     _plan.sections.at(_index).name, device));
            }
            QTimer::singleShot(1000, this, [this, generation, request, prompt]() {
                if (generation == _generation && _running) {
                    startGeneration(request, prompt);
                }
            });
            return true;
        }
    }
    _waitingForDevice = false;
    QString error;
    const int jobId = service->start(
        request, prompt, _song, _source.isEmpty() ? tr("the Song Builder") : _source,
        [this, generation, fill](const GeneratorService::Job &job) {
            if (generation != _generation) {
                return;
            }
            if (fill) {
                onFillGenerated(job);
            } else {
                onGenerated(job);
            }
        },
        &error, this);
    _jobId = jobId;
    if (!jobId) {
        if (fill) {
            // the section is in the song already: it stays as it is
            emit status(tr("Section %1/%2: %3 - the run for its last bars could not start (%4).")
                            .arg(QString::number(_index + 1), QString::number(_plan.sections.size()),
                                 _plan.sections.at(_index).name, error));
        } else {
            fail(error);
        }
        return false;
    }
    return true;
}

void SongBuilder::onGenerated(const GeneratorService::Job &job) {
    if (!_running) {
        return;
    }
    _jobId = 0;
    if (!_song) {
        fail(tr("The song's tab was closed."));
        return;
    }
    _tried.clear();
    const SongPlan::Section &s = _plan.sections.at(_index);
    const bool regenerated = _regenerating;
    _regenerating = false;
    if (!job.error.isEmpty() || job.variants.isEmpty()) {
        const QString error = job.error.isEmpty() ? tr("no variants") : job.error;
        // A failed "Generate Again" (a quota, a queue): the variants that
        // waited come back - the earlier offer is not lost to a retry.
        if (regenerated && offerWaitingVariantsAgain(error)) {
            return;
        }
        fail(tr("%1: %2").arg(s.name, error), job.errorKind);
        return;
    }
    // Score every variant for this section.
    _scores.clear();
    _entryTicks.clear();
    _leftOut.clear();
    const QSet<int> scale = SongPlan::scalePitchClasses(_plan.key);
    QList<int> promptOnsets;
    for (const MidiSnippet::PromptNote &p : job.prompt.notes) promptOnsets << p.tick;
    const int promptGrid = MidiSnippet::gridOf(promptOnsets, job.prompt.ticksPerQuarter);
    int best = 0;
    for (int i = 0; i < job.variants.size(); ++i) {
        // (kept with the job: the tab's list and a tool's summary read the same analysis)
        const GeneratedSplice::Analysis a = GeneratorService::analysis(job, i);
        SongPlan::ScoreInput in;
        in.ticksPerBar = int(std::lround(double(a.ticksPerQuarter) * _plan.quartersPerBar()));
        in.sectionBars = s.bars;
        in.scale = scale;
        in.accuracy = _options.accuracy;
        in.songProfile = _songProfile;
        in.foundation = _index == 0; // everything after grows from it
        if (!_composing) {
            in.gridPerQuarter = promptGrid; // the song's own grid
        }
        if (_composing) {
            // skip the count-in: the section starts where the band comes in
            in.sectionStartTick = SongPlan::entryTick(a, in.ticksPerBar);
            in.wantedPrograms = s.instruments.isEmpty() ? _plan.band : s.instruments;
            in.wantDrums = s.drums && _plan.hasDrums();
            if (_plan.lead >= 0 && in.wantedPrograms.contains(_plan.lead)) {
                in.leadProgram = _plan.lead; // the tune must be a tune
            }
            // judged on what placeVariant() puts into the song: the section's band
            in.placedOnly = true;
            in.placedChannels = SongAssembly::composedChannels(a, _layout, composeBand(s));
        } else {
            // the new material starts where the prompt ended, in the variant's ticks
            const int newFrom = _varyFrom >= 0 ? _varyFrom + _varyKeepTicks : _tick;
            in.sectionStartTick = int(std::lround(double(newFrom - job.prompt.startTick)
                                                  * double(a.ticksPerQuarter)
                                                  / double(qMax(1, job.prompt.ticksPerQuarter))));
            if (_varyFrom >= 0) {
                const int tpb = SongAssembly::ticksPerBar(_song, _plan);
                in.sectionBars = qMax(1, s.bars - _varyKeepTicks / qMax(1, tpb));
            }
            if (!_sectionChannels.isEmpty()) {
                in.wantedChannels = QList<int>(_sectionChannels.begin(), _sectionChannels.end());
                in.wantDrums = _sectionChannels.contains(9);
            } else {
                in.wantedChannels = job.prompt.channels;
                in.wantDrums = job.prompt.channels.contains(9);
            }
            const int leadChannel = _plan.lead >= 0 ? _layout.channelForProgram(_plan.lead) : -1;
            if (leadChannel >= 0 && in.wantedChannels.contains(leadChannel)) {
                in.leadChannel = leadChannel; // continuations carry the document's channels
            }
            // The model continues every instrument it heard; only the kept
            // ones reach the song. Judged on all of them, a breakdown whose
            // bass stops after three bars "covers" the section through the
            // guitars that are dropped - and its last bars stay silent.
            const QSet<int> kept = keptChannels();
            if (!kept.isEmpty()) {
                in.placedOnly = true;
                in.placedChannels = kept;
            }
        }
        SongPlan::Score score = SongPlan::scoreVariant(a, in);
        if (_composing && in.sectionStartTick > 0) {
            score.reason = QStringLiteral("from its bar %1 (count-in skipped), %2")
                               .arg(in.sectionStartTick / qMax(1, in.ticksPerBar) + 1).arg(score.reason);
        }
        _scores.append(score);
        _entryTicks.append(_composing ? in.sectionStartTick : 0);
    }
    // the best of those that fill the section (if any do)
    best = SongPlan::candidates(_scores, 1).value(0, 0);
    if (_options.aiPicks) {
        askLanguageModel(job, best); // with userPicks its pick is the suggestion
        return;
    }
    if (_options.userPicks) {
        offerPick(job, -1, QString());
        return;
    }
    place(job, best, tr("score %1: %2").arg(_scores.at(best).total, 0, 'f', 2)
                         .arg(_scores.at(best).reason));
}

void SongBuilder::askLanguageModel(const GeneratorService::Job &job, int bestByScore) {
    // Only the best by score go to the language model: the Space always returns
    // 8 (its batch size), the weakest practically never win, and half the
    // variants is half the tokens of every pick.
    // (and of those, only the ones that fill the section when some do - a
    // short variant leaves its last bars silent)
    _offered.clear();
    for (int i : SongPlan::candidates(_scores, kVariantsForThePick)) {
        if (i < job.variants.size()) _offered.append(i);
    }
    if (_offered.size() <= 1) {
        // One candidate (or none): whatever the language model answered, this
        // variant would be placed - the request would only cost its round
        // trip and its tokens.
        if (_options.userPicks) {
            offerPick(job, -1, QString());
            return;
        }
        place(job, bestByScore, tr("score %1 (the only variant that fills the section): %2")
                                    .arg(_scores.at(bestByScore).total, 0, 'f', 2)
                                    .arg(_scores.at(bestByScore).reason));
        return;
    }
    if (_picking || !prepareLanguageModel(_pickAi)) {
        if (_options.userPicks) {
            offerPick(job, -1, QString());
            return;
        }
        place(job, bestByScore, tr("score %1 (no AI pick - no language model): %2")
                                    .arg(_scores.at(bestByScore).total, 0, 'f', 2)
                                    .arg(_scores.at(bestByScore).reason));
        return;
    }
    const SongPlan::Section &s = _plan.sections.at(_index);
    QString message = tr("Song \"%1\": %2 BPM, %3, key %4.\n").arg(_plan.title, QString::number(_plan.bpm), _plan.timeSignature, _plan.key);
    if (!_options.style.trimmed().isEmpty()) {
        message += tr("Style: %1\n").arg(_options.style.trimmed());
    }
    if (!_options.exclude.trimmed().isEmpty()) {
        message += tr("Avoid: %1\n").arg(_options.exclude.trimmed());
    }
    message += tr("Accuracy %1 (the higher, the more strictly the variant must have the wanted "
                  "instruments, stay in key and fit the style).\n").arg(_options.accuracy, 0, 'f', 2);
    message += tr("Section %1/%2: %3, %4 bars, %5. Intent: %6\n")
                   .arg(_index + 1).arg(_plan.sections.size()).arg(s.name, QString::number(s.bars),
                        _composing ? QStringLiteral("new material")
                        : _varyFrom >= 0 ? QStringLiteral("a variation of %1: its first bars, then new").arg(s.repeatOf)
                                         : QStringLiteral("continues the song"),
                        s.intent.isEmpty() ? QStringLiteral("-") : s.intent);
    if (_index == 0) {
        // the same rule the score applies: strict with a requested lead,
        // lenient with an accompaniment that only happens to be the busiest
        const bool leadWanted = _plan.lead >= 0
                                && (s.instruments.isEmpty() ? _plan.band : s.instruments).contains(_plan.lead);
        message += leadWanted
            ? tr("This is the FIRST section: every later section continues it. A lead (%1) that is missing, "
                 "plays chords, has 4 or fewer distinct pitches or repeats a short figure, or many notes off "
                 "the grid, is out when another variant avoids it.\n")
                  .arg(MidiFile::gmInstrumentNameEnglish(_plan.lead)) // the pick model's brief: English GM name
            : tr("This is the FIRST section: every later section continues it. A part repeating a short "
                 "figure, or many notes off the grid, is out when another variant avoids it.\n");
    }
    // The numbers are the ones each score was made from: the section's bars
    // and the instruments that are kept - not the count-in, the bars past the
    // section's end or continued instruments that the placement drops.
    message += QStringLiteral("Variants (the %1 best of %2 by score; each described by the notes that would be "
                              "placed):\n").arg(_offered.size()).arg(job.variants.size());
    for (int i : _offered) {
        message += QStringLiteral("v%1 score %2 (%3): %4\n")
                       .arg(i + 1).arg(_scores.at(i).total, 0, 'f', 2).arg(_scores.at(i).reason,
                            QString::fromUtf8(QJsonDocument(GeneratorService::variantSummary(job, i, _scores.at(i).metrics))
                                                  .toJson(QJsonDocument::Compact)));
    }
    _pendingJob = job;
    _picking = true;
    emit status(tr("Section %1/%2: %3 - the language model picks a variant...")
                    .arg(_index + 1).arg(_plan.sections.size()).arg(s.name));
    // A pick is one small JSON answer from numbers: asked without thinking and
    // with low effort, whatever is set for MidiPilot's agent work - on every
    // provider path (the override below reaches only two of them), and with
    // an output limit of its own, never above the one the user set.
    _pickAi->useTransientRequestSettings(false, QStringLiteral("low"),
                                         _pickAi->maxTokensEnabled()
                                             ? qMin(_pickAi->maxTokensLimit(), kPickOutputTokens)
                                             : kPickOutputTokens);
    _pickAi->setNextRequestPolicyOverride(false, QStringLiteral("low"));
    _pickAi->sendRequest(pickSystemPrompt(), QJsonArray(), message);
}

void SongBuilder::onPlanResponse(const QString &content) {
    if (!_planning) {
        return; // cancelled meanwhile: its answer replaces nothing
    }
    _planning = false;
    const int id = _planRequest;
    const SongPlan::Plan plan = SongPlan::parse(content);
    if (!plan.ok) {
        qCWarning(generatorLog).noquote() << "plan request" << id << "reply unusable:" << plan.error.left(300);
        emit planFailed(id, tr("The plan could not be read: %1").arg(plan.error));
        return;
    }
    // What parse() corrected goes with the plan: the plan as written reads
    // without warnings, and the tab and the tool would never learn that the
    // meter, the band or the form was changed.
    emit planReady(id, SongPlan::toJson(plan), plan.warnings);
}

void SongBuilder::onPlanError(const QString &error) {
    if (!_planning) {
        return;
    }
    _planning = false;
    qCWarning(generatorLog).noquote() << "plan request" << _planRequest << "failed:" << error.left(300);
    emit planFailed(_planRequest, error);
}

void SongBuilder::onPickResponse(const QString &content) {
    if (!_picking) {
        return;
    }
    _picking = false;
    if (!_running) {
        return;
    }
    const GeneratorService::Job job = _pendingJob;
    const int best = SongPlan::candidates(_scores, 1).value(0, 0);
    // the first object with a "variant" - prose with braces around it is skipped
    const QJsonObject pick = SongPlan::firstJsonObject(content, {QStringLiteral("variant")});
    const int variant = pick.value(QStringLiteral("variant")).toInt(0);
    const bool usable = variant >= 1 && variant <= job.variants.size() && _offered.contains(variant - 1);
    if (_options.userPicks) {
        if (!usable) {
            emit status(tr("The language model's answer could not be read - no suggestion."));
        }
        offerPick(job, usable ? variant - 1 : -1, pick.value(QStringLiteral("reason")).toString());
        return;
    }
    if (usable) {
        place(job, variant - 1, tr("AI: %1").arg(pick.value(QStringLiteral("reason")).toString()));
    } else {
        place(job, best, tr("score %1 (AI answer unusable): %2")
                             .arg(_scores.at(best).total, 0, 'f', 2).arg(_scores.at(best).reason));
    }
}

void SongBuilder::onPickError(const QString &error) {
    if (!_picking) {
        return;
    }
    _picking = false;
    if (_running) {
        if (_options.userPicks) {
            emit status(tr("The language model could not suggest a variant: %1").arg(error.left(120)));
            offerPick(_pendingJob, -1, QString());
            return;
        }
        const int best = SongPlan::candidates(_scores, 1).value(0, 0);
        place(_pendingJob, best, tr("score %1 (AI error: %2)").arg(_scores.at(best).total, 0, 'f', 2)
                                     .arg(error.left(60)));
    }
}

void SongBuilder::place(const GeneratorService::Job &job, int variant, const QString &why) {
    if (!_running || !_song) {
        fail(tr("The song's tab was closed."));
        return;
    }
    if (!bandTracksIntact()) {
        fail(tr("A band track of the song was removed - the build cannot continue."));
        return;
    }
    const SongPlan::Section &s = _plan.sections.at(_index);
    QString error;
    Protocol *protocol = _song->protocol();
    const int depthBefore = protocol->stepsBack();
    const int notes = placeVariant(job, variant, &error);
    const int recorded = protocol->stepsBack() - depthBefore;
    if (notes <= 0 && recorded > 0) {
        // Nothing of it stays (as with a pick window's placement): what was
        // recorded - the bars a variation took over - goes again, with its
        // redo entry, before the next variant is tried.
        for (int i = 0; i < recorded; ++i) {
            protocol->undo(false);
        }
        protocol->clearRedoSteps();
    }
    if (notes < 0) {
        fail(tr("%1: %2").arg(s.name, error));
        return;
    }
    // One undo step for the section, whatever the assembly recorded (a
    // variation: the bars it takes over and the new part) - the runs that
    // fill its end join it later.
    if (notes > 0 && recorded > 1) {
        protocol->joinLastUndoSteps(recorded, variantLabel(variant));
    }
    if (notes == 0) {
        // Nothing of this variant fits the section's band (or no new notes):
        // the next best by score, else the section fails (Resume generates anew).
        _tried.insert(variant);
        int next = -1;
        for (int i = 0; i < job.variants.size() && i < _scores.size(); ++i) {
            if (!_tried.contains(i) && (next < 0 || _scores.at(i).total > _scores.at(next).total)) {
                next = i;
            }
        }
        if (next >= 0) {
            place(job, next, tr("score %1 (v%2 had nothing to place): %3")
                                 .arg(_scores.at(next).total, 0, 'f', 2).arg(variant + 1)
                                 .arg(_scores.at(next).reason));
        } else {
            fail(tr("%1: no variant had notes for the section - Resume generates it again.").arg(s.name));
        }
        return;
    }
    completeSection(job, variant, notes, why, recorded > 0);
}

int SongBuilder::placeVariant(const GeneratorService::Job &job, int variant, QString *error) {
    const SongPlan::Section &s = _plan.sections.at(_index);
    const int start = sectionStart();
    const int end = sectionEnd();
    MidiFile *generated = GeneratorService::loadVariant(job.variants.at(variant), error);
    if (!generated) {
        return -1;
    }
    const QString label = variantLabel(variant);
    int notes = 0;
    if (_composing) {
        // the section's own band only (a model may add instruments of its
        // own: such a part is left out and said, never merged into a track)
        QList<int> leftOut;
        notes = SongAssembly::placeComposed(_song, generated, _layout, _tracks, start, end, label,
                                            _entryTicks.value(variant, 0), composeBand(s), &leftOut);
        _leftOut.insert(variant, leftOut);
    } else {
        const GeneratedSplice::Plan plan = GeneratedSplice::plan(generated, job.prompt,
                                                                 QStringLiteral("v%1").arg(variant + 1));
        if (plan.ok && _varyFrom >= 0) {
            // the bars taken over play the variation's band too, as its new part does
            const int kept = SongAssembly::repeatSection(_song, _varyFrom, _varyFrom + _varyKeepTicks, start, 0,
                                                         tr("Song: %1 (start of %2)").arg(s.name, s.repeatOf),
                                                         keptChannels());
            const int added = SongAssembly::placeContinuation(_song, plan, job.prompt, _tracks,
                                                              start + _varyKeepTicks, end, label, start - _varyFrom,
                                                              keptChannels());
            // a variant with nothing new is a variant with nothing to place:
            // the bars taken over alone are no variation (the caller takes
            // them back and tries the next one)
            notes = added > 0 ? kept + added : 0;
        } else if (plan.ok) {
            notes = SongAssembly::placeContinuation(_song, plan, job.prompt, _tracks, start, end, label, 0,
                                                    keptChannels());
        }
    }
    // the song holds copies: the variant's own events go with its file
    GeneratorService::freeVariant(generated);
    return notes;
}

QSet<int> SongBuilder::composeBand(const SongPlan::Section &s) const {
    QSet<int> band;
    for (int program : (s.instruments.isEmpty() ? _plan.band : s.instruments)) {
        const int ch = _layout.channelForProgram(program);
        if (ch >= 0) band.insert(ch);
    }
    if (s.drums && _layout.drums) {
        band.insert(9);
    }
    return band;
}

QSet<int> SongBuilder::keptChannels() const {
    // a variation keeps the original's band too: its prompt reaches back
    // before the original, and an instrument that played only there would
    // otherwise be continued into it
    return _sectionChannels;
}

void SongBuilder::addSectionMarker(int tick, const QString &name) {
    if (!_song) {
        return;
    }
    // joined with the section's step while that is the last one, else a step
    // of its own - an edit made meanwhile is never swallowed
    _sectionStep.add([this, tick, &name]() {
        return SongAssembly::addMarkers(_song, {qMakePair(tick, name)}, tr("Song: %1 (marker)").arg(name));
    });
}

QString SongBuilder::variantLabel(int variant) const {
    return tr("Song: %1 (v%2)").arg(_plan.sections.at(_index).name, QString::number(variant + 1));
}

void SongBuilder::completeSection(const GeneratorService::Job &job, int variant, int notes, const QString &why,
                                  bool stepIsLast) {
    const SongPlan::Section &s = _plan.sections.at(_index);
    SectionResult r;
    r.name = s.name;
    r.startTick = sectionStart();
    r.endTick = sectionEnd();
    r.bars = s.bars;
    r.notes = notes;
    r.how = tr("%1 (%2) v%3 - %4").arg(_composing ? QStringLiteral("compose")
                                       : _varyFrom >= 0 ? QStringLiteral("variation of %1").arg(s.repeatOf)
                                                        : QStringLiteral("continue"),
                                       NativeModels::isNativeName(job.request.model)
                                           ? job.request.model  // e.g. "Music-Llama-Medium (native)"
                                       : OrpheusBackend::isOrpheusModel(job.request.model) ? QStringLiteral("Orpheus")
                                                                                          : QStringLiteral("midi-composer"),
                                       QString::number(variant + 1), why);
    if (_composing && !_leftOut.value(variant).isEmpty()) {
        QStringList names;
        // (also the AI's report: the English GM name)
        for (int program : _leftOut.value(variant)) names << MidiFile::gmInstrumentNameEnglish(program);
        r.how += tr(" - left out (no track of the band for it): %1").arg(names.join(QStringLiteral(", ")));
    }
    _pending = r;
    _sectionModel = job.request.model;
    _sectionStep.start(_song, variantLabel(variant), stepIsLast);
    // its marker now, in its own undo step: a stopped build keeps the markers
    // of what it built, and an undo takes the section back with its marker
    addSectionMarker(r.startTick, s.name);
    _fillsDone = 0;
    _fillNotes = -1;
    _fillRunsUsed = 0;
    learnRunDensity(job, variant);
    _emptyBefore = sectionEmptyBars();
    fillOrFinishSection();
}

void SongBuilder::learnRunDensity(const GeneratorService::Job &job, int variant) {
    const SongPlan::Section &s = _plan.sections.at(_index);
    // the window the score judged: the section from the composition's entry
    // bar, or the new bars from where the prompt ended
    int windowStart = 0;
    int windowBars = s.bars;
    if (_composing) {
        windowStart = _entryTicks.value(variant, 0);
    } else {
        windowStart = _varyFrom >= 0 ? _varyFrom + _varyKeepTicks : _tick;
        if (_varyFrom >= 0) {
            windowBars = qMax(1, s.bars - _varyKeepTicks / qMax(1, SongAssembly::ticksPerBar(_song, _plan)));
        }
    }
    GeneratorService::recordRunDensity(job, variant, windowStart, windowBars, _plan.quartersPerBar(), _runVoices);
}

QSet<int> SongBuilder::sectionChannels() const {
    return _composing ? composeBand(_plan.sections.at(_index)) : keptChannels();
}

int SongBuilder::sectionEmptyBars() const {
    if (!_song || _index >= _plan.sections.size()) {
        return 0;
    }
    return SongAssembly::emptyBarsAtEnd(_song, sectionStart(), sectionEnd(), SongAssembly::ticksPerBar(_song, _plan),
                                        sectionChannels());
}

void SongBuilder::fillOrFinishSection() {
    if (!fillSectionsEnabled() || !_song) {
        advance(finalResult());
        return;
    }
    const SongPlan::FillStep step =
        SongPlan::nextFill(sectionStart(), sectionEnd(), SongAssembly::ticksPerBar(_song, _plan), sectionEmptyBars(),
                           _fillsDone, _fillNotes);
    if (!step.ok() || !startFill(step)) {
        advance(finalResult());
    }
}

bool SongBuilder::startFill(const SongPlan::FillStep &step) {
    const SongPlan::Section &s = _plan.sections.at(_index);
    GeneratorService *service = GeneratorService::instance();
    // the model that wrote the kept variant continues it
    QString model = _sectionModel;
    const QString blocked = service->isBusy() ? tr("another generation is running") : service->refusalFor(model, this);
    if (!blocked.isEmpty()) {
        emit status(tr("Section %1/%2: %3 - no run for its empty end: %4")
                        .arg(_index + 1).arg(_plan.sections.size()).arg(s.name, blocked));
        return false;
    }
    const int tpb = SongAssembly::ticksPerBar(_song, _plan);
    const bool orpheus = OrpheusBackend::isOrpheusModel(model);
    // the prompt: the song up to the first empty bar - the kept variant's end included
    GeneratorService::PromptSpec spec;
    spec.source = GeneratorService::PromptSpec::Source::Range;
    spec.endTick = step.fromTick;
    spec.startTick = qMax(0, step.fromTick - (orpheus ? 16 : 8) * tpb);
    spec.maxEvents = GeneratorService::promptBudget(model);
    // the section's band is announced, as for its own run
    spec.seedChannels = sortedChannels(_composing ? composeBand(s) : _sectionChannels);
    spec.skipMuted = false; // as for its own run: the song, not the listening setup
    MidiSnippet::Result prompt = GeneratorService::buildPrompt(_song, spec);
    if (prompt.ok && orpheus && MidiSnippet::drumsOnly(prompt)) {
        // Orpheus needs a pitched note to go on from
        const ModelChoice::Companion companion = ModelChoice::companionFor(model);
        if (!companion.ok()) {
            return false;
        }
        model = companion.model;
        spec.startTick = qMax(0, step.fromTick - 8 * tpb);
        spec.maxEvents = GeneratorService::promptBudget(model);
        prompt = GeneratorService::buildPrompt(_song, spec);
    }
    if (!prompt.ok) {
        return false;
    }
    // What the run writes into the gap: the section's channels (each one the
    // model continues, when the section names none) that are silent there -
    // drums that played on to the end keep their bars, nothing doubles them.
    const QSet<int> kept = sectionChannels();
    QSet<int> channels = kept.isEmpty() ? QSet<int>(prompt.channels.begin(), prompt.channels.end()) : kept;
    for (int ch : sortedChannels(channels)) {
        if (!_tracks.contains(ch) || SongAssembly::notesStartingIn(_song, step.fromTick, sectionEnd(), {ch}) > 0) {
            channels.remove(ch);
        }
    }
    if (channels.isEmpty()) {
        return false;
    }
    MidiComposerBackend::Request request;
    request.mode = MidiComposerBackend::Mode::Continue;
    request.model = model;
    request.temperature = SongPlan::effectiveTemperature(s.temperature, _options.weirdness);
    request.topP = SongPlan::effectiveTopP(_options.weirdness);
    request.topK = SongPlan::effectiveTopK(_options.weirdness);
    request.seed = -1;
    const int voices = SongPlan::continuedVoices(prompt.channels);
    const GeneratorService::RunBudget budget = GeneratorService::runBudget(model, prompt.eventCount);
    request.generateEvents = SongPlan::eventsFor(step.bars, _plan.quartersPerBar(), voices, budget.generateEvents,
                                                 SongPlan::budgetDensity(GeneratorService::learnedDensity(model)));
    // as for the section's own run: on this PC it stops at the section's end
    if (budget.canStopEarly) {
        request.stopAfterQuarters = stopQuarters(sectionEnd() - step.fromTick, _song->ticksPerQuarter(),
                                                 _plan.quartersPerBar());
        request.promptEndQuarters = promptEndQuarters(prompt);
        if (request.stopAfterQuarters > 0.0) {
            // twice the estimate, not all the run could write: the stop ends it at the
            // end anyway, and Orpheus reserves its cache for every token allowed
            // (on an 8 GB graphics card the whole sequence would not fit)
            request.generateEvents = qMin(budget.generateEvents, 2 * request.generateEvents);
        }
    }
    int from = 0, to = 0;
    const int bar = _song->measure(step.fromTick, &from, &to);
    emit status(tr("Section %1/%2: %3 - its last %4 bar(s) stayed empty; %5 continues it from bar %6 with %7...")
                    .arg(_index + 1).arg(_plan.sections.size())
                    .arg(s.name, QString::number(step.bars), fillRunName(_fillsDone), QString::number(bar), service->describeModel(model)));
    _fillFrom = step.fromTick;
    _fillBars = step.bars;
    _fillVoices = voices;
    _fillChannels = channels;
    qCInfo(generatorLog).noquote() << "song build" << _buildNumber << "section" << _index + 1 << ": fill run"
                                   << _fillsDone + 1 << "from bar" << bar << "with"
                                   << (model.isEmpty() ? QStringLiteral("(server default)") : model);
    if (!startGeneration(request, prompt, true)) {
        return false;
    }
    _filling = true;
    return true;
}

void SongBuilder::onFillGenerated(const GeneratorService::Job &job) {
    if (!_running) {
        return;
    }
    _jobId = 0;
    _filling = false;
    if (!_song) {
        fail(tr("The song's tab was closed."));
        return;
    }
    const SongPlan::Section &s = _plan.sections.at(_index);
    const QString ordinal = fillRunName(_fillsDone);
    ++_fillsDone;
    if (!job.error.isEmpty() || job.variants.isEmpty()) {
        // the section's own variant is in the song: it stays as it is
        _fillNotes = 0;
        emit status(tr("Section %1/%2: %3 - %4 for its last bars failed (%5); the section stays as it is.")
                        .arg(_index + 1).arg(_plan.sections.size())
                        .arg(s.name, ordinal, job.error.isEmpty() ? tr("no variants") : job.error.left(160)));
        advance(finalResult());
        return;
    }
    if (!bandTracksIntact()) {
        appendResult(finalResult());
        fail(tr("A band track of the song was removed - the build cannot continue."));
        return;
    }
    const QString live = GeneratorService::instance()->liveSessionRefusal();
    if (!live.isEmpty()) {
        emit status(live);
        advance(finalResult());
        return;
    }
    // Scored on the gap alone: what is placed of each variant there, with the
    // song so far as the red thread. No language model is asked again - the
    // section's variant was picked; this only completes it.
    const QSet<int> scale = SongPlan::scalePitchClasses(_plan.key);
    const QVector<double> songSoFar = SongAssembly::pitchClassProfile(_song, 0, _fillFrom);
    QList<int> promptOnsets;
    for (const MidiSnippet::PromptNote &p : job.prompt.notes) promptOnsets << p.tick;
    const int promptGrid = MidiSnippet::gridOf(promptOnsets, job.prompt.ticksPerQuarter);
    const QList<int> wanted = sortedChannels(_fillChannels);
    const int leadChannel = _plan.lead >= 0 ? _layout.channelForProgram(_plan.lead) : -1;
    QList<SongPlan::Score> scores;
    for (int i = 0; i < job.variants.size(); ++i) {
        const GeneratedSplice::Analysis a = GeneratorService::analysis(job, i);
        SongPlan::ScoreInput in;
        in.ticksPerBar = int(std::lround(double(a.ticksPerQuarter) * _plan.quartersPerBar()));
        in.sectionBars = _fillBars;
        in.scale = scale;
        in.accuracy = _options.accuracy;
        in.songProfile = songSoFar;
        in.gridPerQuarter = promptGrid;
        in.sectionStartTick = int(std::lround(double(_fillFrom - job.prompt.startTick) * double(a.ticksPerQuarter)
                                              / double(qMax(1, job.prompt.ticksPerQuarter))));
        in.wantedChannels = wanted;
        in.wantDrums = _fillChannels.contains(9);
        if (leadChannel >= 0 && wanted.contains(leadChannel)) {
            in.leadChannel = leadChannel;
        }
        in.placedOnly = true;
        in.placedChannels = _fillChannels;
        scores.append(SongPlan::scoreVariant(a, in));
    }
    // the ones that fill the gap first, then the rest by score
    QList<int> order = SongPlan::candidates(scores, int(scores.size()));
    QList<int> rest;
    for (int i = 0; i < scores.size(); ++i) {
        if (!order.contains(i)) rest << i;
    }
    std::stable_sort(rest.begin(), rest.end(),
                     [&scores](int a, int b) { return scores.at(a).total > scores.at(b).total; });
    order += rest;
    // a channel that got notes in the gap meanwhile (written by hand) keeps them
    QSet<int> channels = _fillChannels;
    for (int ch : wanted) {
        if (SongAssembly::notesStartingIn(_song, _fillFrom, sectionEnd(), {ch}) > 0) channels.remove(ch);
    }
    const int emptyBefore = sectionEmptyBars();
    int notes = 0, used = -1;
    bool joined = false;
    for (int i : order) {
        if (channels.isEmpty()) break;
        QString error;
        notes = _sectionStep.add([this, &job, i, &channels, &error]() { return placeFill(job, i, channels, &error); },
                                 &joined);
        if (notes > 0) {
            used = i;
            break;
        }
    }
    _fillNotes = qMax(0, notes);
    if (used < 0) {
        emit status(tr("Section %1/%2: %3 - %4 had nothing for its last bars.")
                        .arg(_index + 1).arg(_plan.sections.size()).arg(s.name, ordinal));
        fillOrFinishSection();
        return;
    }
    ++_fillRunsUsed;
    _pending.notes += notes;
    GeneratorService::recordRunDensity(job, used, _fillFrom, _fillBars, _plan.quartersPerBar(), _fillVoices);
    const int emptyAfter = sectionEmptyBars();
    const int filled = qMax(0, emptyBefore - emptyAfter);
    QString text = emptyAfter == 0
        ? tr("filled %1 with %2").arg(lastBarsText(filled)).arg(ordinal)
        : tr("%1 filled %2 of its %3 empty bars at the end").arg(ordinal).arg(filled).arg(emptyBefore);
    if (!joined) {
        text += tr(" (an undo step of its own: the song was edited meanwhile)");
    }
    emit status(tr("Section %1/%2: %3 - %4").arg(_index + 1).arg(_plan.sections.size()).arg(s.name, text));
    fillOrFinishSection();
}

int SongBuilder::placeFill(const GeneratorService::Job &job, int variant, const QSet<int> &channels, QString *error) {
    MidiFile *generated = GeneratorService::loadVariant(job.variants.at(variant), error);
    if (!generated) {
        return -1;
    }
    int notes = 0;
    const GeneratedSplice::Plan plan = GeneratedSplice::plan(generated, job.prompt, QStringLiteral("v%1").arg(variant + 1));
    if (plan.ok) {
        notes = SongAssembly::placeContinuation(_song, plan, job.prompt, _tracks, _fillFrom, sectionEnd(),
                                                tr("Song: %1 (end, v%2)")
                                                    .arg(_plan.sections.at(_index).name, QString::number(variant + 1)),
                                                0, channels);
    }
    // the song holds copies: the variant's own events go with its file
    GeneratorService::freeVariant(generated);
    return notes;
}

SongBuilder::SectionResult SongBuilder::finalResult() {
    _filling = false;
    SectionResult r = _pending;
    const SongPlan::Section &s = _plan.sections.at(_index);
    // what the song holds now: the variant and whatever filled its end
    r.emptyBarsAtEnd = qBound(0, sectionEmptyBars(), s.bars);
    r.fillRuns = _fillRunsUsed;
    r.filledBars = _fillRunsUsed > 0 ? qMax(0, _emptyBefore - r.emptyBarsAtEnd) : 0;
    if (r.filledBars > 0) {
        const QString runs = r.fillRuns == 1 ? tr("a second run") : tr("two more runs");
        r.how += r.emptyBarsAtEnd == 0 ? tr(" - filled %1 with %2").arg(lastBarsText(r.filledBars)).arg(runs)
                                       : tr(" - %1 filled %2 more bar(s)").arg(runs).arg(r.filledBars);
    }
    // A section that still ends early leaves silent bars in the song: said
    // with the result (and in the tool's report), not found by ear.
    if (r.emptyBarsAtEnd > 0) {
        r.how += _runBars > 0
            ? tr(" - the last %1 of its %2 bars are empty: one run of the model writes about %3 bars for this "
                 "band").arg(r.emptyBarsAtEnd).arg(s.bars).arg(_runBars)
            : tr(" - the last %1 of its %2 bars are empty").arg(r.emptyBarsAtEnd).arg(s.bars);
    }
    _sectionStep.clear();
    return r;
}

// ---- the user's pick ------------------------------------------------------------------------

void SongBuilder::offerPick(const GeneratorService::Job &job, int suggested, const QString &suggestion) {
    _pendingJob = job;
    _waitingForPick = true;
    _pickOnResume = false;
    _askOnResume = false;
    // nothing of the build runs while the user listens: local work may start
    GeneratorService::instance()->setReservationWaiting(this, true);
    _suggested = suggested >= 0 && suggested < job.variants.size() ? suggested : -1;
    _suggestion = _suggested >= 0 ? suggestion : QString();
    _placement.takeBack(); // (nothing is in the song at this point)
    _placedNotes.clear();
    const SongPlan::Section &s = _plan.sections.at(_index);
    emit status(tr("Section %1/%2: %3 - %4 variants wait for your pick (listen to them in the pick window).")
                    .arg(_index + 1).arg(_plan.sections.size()).arg(s.name, QString::number(job.variants.size())));
    emit pickWanted();
}

bool SongBuilder::isWaitingForPick() const {
    return _running && _waitingForPick && _song;
}

VariantPicker::Offer SongBuilder::pickOffer() const {
    Offer o;
    if (!isWaitingForPick() || _index >= _plan.sections.size()) {
        return o;
    }
    const SongPlan::Section &s = _plan.sections.at(_index);
    const QString how = _composing ? tr("new material")
                        : _varyFrom >= 0 ? tr("a variation of %1").arg(s.repeatOf)
                                         : tr("continues the song");
    int firstBar = 0;
    if (_song) {
        o.document = _song;
        o.startTick = sectionStart();
        o.endTick = sectionEnd();
        o.ticksPerBar = SongAssembly::ticksPerBar(_song, _plan);
        int from = 0, to = 0;
        firstBar = _song->measure(o.startTick, &from, &to);
    }
    o.title = tr("<b>Section %1/%2: %3</b> - %4 bars from bar %5, %6. Listen to the variants, then use one.")
                  .arg(_index + 1).arg(_plan.sections.size())
                  .arg(s.name.toHtmlEscaped(), QString::number(s.bars), QString::number(firstBar), how.toHtmlEscaped());
    o.musicAfter = false; // the song ends where the section ends
    o.useTip = tr("Keeps the selected variant for this section - the next section is built on it.");
    o.handOverText = _options.aiPicks ? tr("Let the Language Model Pick the Rest") : tr("Let the Score Pick the Rest");
    o.handOverTip = _options.aiPicks
        ? tr("The language model picks this section and the remaining ones - the build no longer waits.")
        : tr("The score picks this section and the remaining ones - the build no longer waits.");
    // the score's order: the ones that fill the section first, then the rest
    const int count = int(qMin(_pendingJob.variants.size(), _scores.size()));
    QList<int> order = SongPlan::candidates(_scores.mid(0, count), count);
    QList<int> rest;
    for (int i = 0; i < count; ++i) {
        if (!order.contains(i)) rest << i;
    }
    std::stable_sort(rest.begin(), rest.end(),
                     [this](int a, int b) { return _scores.at(a).total > _scores.at(b).total; });
    order += rest;
    for (int i : order) {
        Variant v;
        v.index = i;
        v.score = _scores.at(i).total;
        v.coverage = _scores.at(i).coverage;
        v.reason = _scores.at(i).reason;
        o.variants << v;
    }
    o.scoreBest = order.value(0, 0);
    o.suggested = _suggested;
    o.suggestion = _suggestion;
    return o;
}

int SongBuilder::previewedVariant() const {
    // only while it really is there: undone by hand, it is placed again before
    // it is played or kept
    return _placement.isInDocument() ? _placement.variant() : -1;
}

int SongBuilder::placedNotes(int variant) const {
    return _placedNotes.value(variant, -1);
}

void SongBuilder::stopPlayback() {
    emit songAboutToChange(); // the pick window's preview stops
    // the song itself playing on the transport: no edit under it
    if (_mainWindow && _song && MidiPlayer::isPlaying() && _mainWindow->getFile() == _song.data()) {
        _mainWindow->stop();
    }
}

void SongBuilder::takeBackPreview() {
    // By undo while its step is the last one, else note by note: only what the
    // variant put in goes - whatever else was written into the section's bars
    // meanwhile stays. (The playback stops first: setBeforeEdit.)
    _placement.takeBack();
}

void SongBuilder::endPick(bool keep) {
    takeBackPreview();
    _waitingForPick = false;
    GeneratorService::instance()->setReservationWaiting(this, false);
    _pickOnResume = keep && _song && !_pendingJob.variants.isEmpty();
}

int SongBuilder::previewVariant(int variant, QString *error) {
    if (!isWaitingForPick()) {
        *error = tr("No section waits for a pick.");
        return -1;
    }
    if (variant < 0 || variant >= _pendingJob.variants.size()) {
        *error = tr("There is no variant %1.").arg(variant + 1);
        return -1;
    }
    if (!_song) {
        *error = tr("The song's tab was closed.");
        fail(*error);
        return -1;
    }
    if (!bandTracksIntact()) {
        *error = tr("A band track of the song was removed - the build cannot continue.");
        fail(*error);
        return -1;
    }
    if (variant == _placement.variant() && _placement.isInDocument()) {
        return _placedNotes.value(variant, 0);
    }
    const QString live = GeneratorService::instance()->liveSessionRefusal();
    if (!live.isEmpty()) {
        *error = live; // a variant placed for listening would reach every peer
        return -1;
    }
    stopPlayback();
    // One undo step, whatever the assembly records (a variation: the bars it
    // takes over and the new part). The variant before - also one that was
    // undone by hand - is taken back first. Nothing is cleared: the section's
    // bars are the builder's, and what someone else wrote there stays.
    const int notes = _placement.place(_song, variant, variantLabel(variant), 0, 0, {},
                                       [this, variant, error]() { return placeVariant(_pendingJob, variant, error); });
    if (notes < 0) {
        return -1;
    }
    _placedNotes.insert(variant, notes);
    return notes; // 0: nothing of it for this band - nothing stayed in the song
}

bool SongBuilder::choose(int variant, QString *error) {
    if (!isWaitingForPick()) {
        *error = tr("No section waits for a pick.");
        return false;
    }
    if (variant < 0 || variant >= _pendingJob.variants.size()) {
        *error = tr("There is no variant %1.").arg(variant + 1);
        return false;
    }
    if (!_song) {
        *error = tr("The song's tab was closed.");
        fail(*error);
        return false;
    }
    if (!bandTracksIntact()) {
        *error = tr("A band track of the song was removed - the build cannot continue.");
        fail(*error);
        return false;
    }
    const QString live = GeneratorService::instance()->liveSessionRefusal();
    if (!live.isEmpty()) {
        *error = live;
        return false;
    }
    stopPlayback();
    int notes = 0;
    if (variant == _placement.variant() && _placement.isInDocument()) {
        notes = _placement.notesInDocument(); // it stays as it is in the song, edits included
    } else {
        // another one is in the song, or this one was undone by hand: placed
        // now - a section is never completed with a variant that is not there
        notes = _placement.place(_song, variant, variantLabel(variant), 0, 0, {},
                                 [this, variant, error]() { return placeVariant(_pendingJob, variant, error); });
        if (notes < 0) {
            return false;
        }
        _placedNotes.insert(variant, notes);
        if (notes == 0) {
            *error = tr("v%1 has nothing for the section's instruments - pick another one.").arg(variant + 1);
            return false;
        }
    }
    // asked before it is kept: a run that fills the section's end joins its
    // step only while nothing was recorded on top of it
    const bool stepIsLast = _placement.stepIsLast();
    _placement.keep(); // from here on it is the song's: its one undo step stays
    const int scoreBest = SongPlan::candidates(_scores, 1).value(0, 0);
    QString why = tr("your pick");
    if (_suggested >= 0) {
        why += _suggested == variant ? tr(" - the language model's too: %1").arg(_suggestion)
                                     : tr(" (the language model suggested v%1: %2)").arg(_suggested + 1).arg(_suggestion);
    } else if (variant != scoreBest) {
        why += tr(" (the score's: v%1)").arg(scoreBest + 1);
    }
    _waitingForPick = false;
    GeneratorService::instance()->setReservationWaiting(this, false);
    // the pick window showed the variant as it was generated; its empty end
    // (if any) is filled now that it is kept
    completeSection(_pendingJob, variant, notes, why, stepIsLast);
    return true;
}

bool SongBuilder::generateAgain(QString *error) {
    if (!isWaitingForPick()) {
        *error = tr("No section waits for a pick.");
        return false;
    }
    if (GeneratorService::instance()->isBusy()) {
        *error = tr("A generation is running - wait for it first.");
        return false;
    }
    // the model that wrote the waiting variants writes the new ones
    const QString blocked = GeneratorService::instance()->refusalFor(_pendingJob.request.model, this);
    if (!blocked.isEmpty()) {
        *error = blocked;
        return false;
    }
    stopPlayback();
    takeBackPreview();
    _waitingForPick = false;
    GeneratorService::instance()->setReservationWaiting(this, false);
    _suggested = -1;
    _suggestion.clear();
    // runSection() sets the section up anew (it may find the song changed):
    // the waiting variants were made with this setup and are placed with it
    // when they come back
    _beforeRegenerate = sectionSetup();
    _regenerateError.clear();
    _regenerating = true; // a run that fails brings the waiting variants back
    runSection(); // the same section, new variants
    if (isWaitingForPick()) {
        // the run could not start: the earlier variants wait again (fail())
        *error = _regenerateError;
        return false;
    }
    return true;
}

SongBuilder::SectionSetup SongBuilder::sectionSetup() const {
    SectionSetup setup;
    setup.composing = _composing;
    setup.varyFrom = _varyFrom;
    setup.varyKeepTicks = _varyKeepTicks;
    setup.sectionChannels = _sectionChannels;
    setup.runBars = _runBars;
    setup.runVoices = _runVoices;
    setup.songProfile = _songProfile;
    return setup;
}

void SongBuilder::restoreSectionSetup(const SectionSetup &setup) {
    _composing = setup.composing;
    _varyFrom = setup.varyFrom;
    _varyKeepTicks = setup.varyKeepTicks;
    _sectionChannels = setup.sectionChannels;
    _runBars = setup.runBars;
    _runVoices = setup.runVoices;
    _songProfile = setup.songProfile;
}

bool SongBuilder::offerWaitingVariantsAgain(const QString &error) {
    if (!_running || !_song || !_options.userPicks || _pendingJob.variants.isEmpty()
        || _index >= _plan.sections.size()) {
        return false;
    }
    restoreSectionSetup(_beforeRegenerate);
    const SongPlan::Section &s = _plan.sections.at(_index);
    _regenerateError = tr("New variants could not be made (%1); the earlier ones wait for your pick again.")
                           .arg(error.left(160));
    emit status(tr("Section %1/%2: %3 - %4").arg(_index + 1).arg(_plan.sections.size()).arg(s.name, _regenerateError));
    offerPick(_pendingJob, -1, QString());
    return true;
}

bool SongBuilder::handOver(QString *error) {
    if (!isWaitingForPick()) {
        *error = tr("No section waits for a pick.");
        return false;
    }
    const QString live = GeneratorService::instance()->liveSessionRefusal();
    if (!live.isEmpty()) {
        *error = live;
        return false;
    }
    _options.userPicks = false;
    int variant = SongPlan::candidates(_scores, 1).value(0, 0);
    QString why = tr("score %1: %2").arg(_scores.value(variant).total, 0, 'f', 2).arg(_scores.value(variant).reason);
    if (_suggested >= 0) {
        variant = _suggested;
        why = tr("AI: %1").arg(_suggestion);
    }
    stopPlayback();
    takeBackPreview();
    _waitingForPick = false;
    GeneratorService::instance()->setReservationWaiting(this, false);
    emit status(_options.aiPicks ? tr("The language model picks the remaining sections.")
                                 : tr("The score picks the remaining sections."));
    if (_options.aiPicks && _suggested < 0) {
        // No suggestion for this section (its request failed, or its answer
        // could not be read): "the language model picks this section" is kept
        // by asking it now - not by quietly taking the score's variant.
        const GeneratorService::Job job = _pendingJob;
        askLanguageModel(job, variant);
        return true;
    }
    place(_pendingJob, variant, why);
    return true;
}

void SongBuilder::appendResult(const SectionResult &result) {
    SectionResult r = result;
    int s1 = 0, e1 = 0;
    r.firstBar = _song ? _song->measure(r.startTick, &s1, &e1) : 0;
    _results.append(r);
    _tick = r.endTick;
    emit sectionDone(_index, tr("%1. %2 (bars %3-%4, %5 notes): %6")
                                 .arg(_index + 1)
                                 .arg(r.name, QString::number(r.firstBar), QString::number(r.firstBar + r.bars - 1), QString::number(r.notes), r.how));
    ++_index;
}

void SongBuilder::advance(const SectionResult &result) {
    appendResult(result);
    const int generation = _generation;
    QTimer::singleShot(0, this, [this, generation]() {
        if (generation == _generation) {
            runSection();
        }
    });
}

void SongBuilder::finishSong() {
    // (every section brought its marker with its own undo step)
    _running = false;
    int bars = 0, endingEmpty = 0, filled = 0;
    for (const SectionResult &r : _results) {
        bars += r.bars;
        if (r.emptyBarsAtEnd > 0) ++endingEmpty;
        if (r.filledBars > 0) ++filled;
    }
    const int seconds = int(std::lround(double(bars) * _plan.quartersPerBar() * 60.0 / double(_plan.bpm)));
    QString summary = tr("\"%1\" is done: %2 sections, %3 bars, about %4:%5.")
                          .arg(_plan.title, QString::number(_results.size()), QString::number(bars), QString::number(seconds / 60),
                               QStringLiteral("%1").arg(seconds % 60, 2, 10, QLatin1Char('0')));
    if (filled > 0) {
        summary += tr(" %1 section(s) were filled to their end by more runs.").arg(filled);
    }
    if (endingEmpty > 0) {
        summary += tr(" %1 section(s) end with empty bars - the list says which.").arg(endingEmpty);
    }
    GeneratorService::instance()->release(this);
    qCInfo(generatorLog) << "song build" << _buildNumber << "finished:" << _results.size() << "sections," << bars
                         << "bars";
    emit finished(summary);
}

UiErrorKind SongBuilder::failureKind() const {
    return _failureKind;
}

void SongBuilder::fail(const QString &error, UiErrorKind kind) {
    if (_regenerating) {
        // "Generate Again" could not start its run (no prompt, a model gone,
        // a busy device after waiting): the variants that waited come back
        // instead of the build ending without them
        _regenerating = false;
        if (offerWaitingVariantsAgain(error)) {
            return;
        }
    }
    if (_filling && _song && _index < _plan.sections.size()) {
        // the section's variant is in the song: it counts as built
        appendResult(finalResult());
    }
    _filling = false;
    _waitingForDevice = false;
    _regenerating = false;
    if (_waitingForPick) {
        endPick(false);
    }
    _running = false;
    GeneratorService::instance()->release(this);
    qCWarning(generatorLog).noquote() << "song build" << _buildNumber << "failed at section" << _index + 1 << ":"
                                      << error.left(300);
    _failureKind = kind;
    emit failed(error);
}

QJsonObject SongBuilder::report(MainWindow *mainWindow) const {
    QJsonObject r;
    r[QStringLiteral("title")] = _plan.title;
    r[QStringLiteral("bpm")] = _plan.bpm;
    r[QStringLiteral("timeSignature")] = _plan.timeSignature;
    r[QStringLiteral("key")] = _plan.key;
    int bars = 0;
    QJsonArray sections;
    for (const SectionResult &s : _results) {
        bars += s.bars;
        QJsonObject section{{"name", s.name}, {"firstBar", s.firstBar}, {"bars", s.bars},
                            {"notes", s.notes}, {"how", s.how}};
        if (s.emptyBarsAtEnd > 0) {
            section[QStringLiteral("emptyBarsAtEnd")] = s.emptyBarsAtEnd; // the variant stopped early
        }
        if (s.filledBars > 0) {
            section[QStringLiteral("filledBars")] = s.filledBars; // written by more runs after the variant
        }
        sections.append(section);
    }
    r[QStringLiteral("bars")] = bars;
    r[QStringLiteral("seconds")] = int(std::lround(double(bars) * _plan.quartersPerBar() * 60.0
                                                   / double(qMax(1, _plan.bpm))));
    r[QStringLiteral("sections")] = sections;
    // which model wrote the song, and where it ran
    const QString midiModel = _options.midiModel.isEmpty() ? _plan.model : _options.midiModel;
    const GeneratorService *service = GeneratorService::instance();
    r[QStringLiteral("midiModel")] = midiModel.isEmpty() ? QStringLiteral("(midi-composer default)") : midiModel;
    r[QStringLiteral("backend")] = service->backendName(midiModel);
    const ModelChoice::Companion composer = ModelChoice::companionFor(midiModel);
    if (composer.ok() && composer.model != midiModel) {
        r[QStringLiteral("composeModel")] =
            composer.model.isEmpty() ? QStringLiteral("(midi-composer default)") : composer.model;
        r[QStringLiteral("composeBackend")] = service->backendName(composer.model);
    }
    if (mainWindow && _song) {
        r[QStringLiteral("documentIndex")] = mainWindow->documentListIndexOf(_song);
    }
    return r;
}
