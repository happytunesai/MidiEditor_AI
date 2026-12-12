#ifndef SONGBUILDER_H
#define SONGBUILDER_H

/*
 * MidiCreator (issue #16): the Song Builder - a whole
 * song from a description, Suno-style, with the language model as planner and
 * critic and the MIDI model as composer.
 *
 * 1. requestPlan(): MidiPilot's language model turns "upbeat pirate metal, at
 *    least 4 minutes" into a SongPlan (tempo, meter, key, band, sections).
 * 2. start(): the plan is built section by section into a NEW tab:
 *    compose -> one generation with the section's instruments, placed at its
 *    bar; continue -> the last bars of the song continued; repeat -> a copy of
 *    an earlier section (no generation). Each section is one undo step (a
 *    variation too: the bars it takes over and the new part are joined), its
 *    marker included - a stopped build keeps the markers of the sections it
 *    built, and an undo takes back one section with its marker.
 * 3. Per section the variants are scored (SongPlan::scoreVariant) and, if
 *    asked, the language model picks one from their summaries and the
 *    section's intent. Or the user picks (Song Plan tab): the build waits,
 *    each variant can be put into the song for listening (previewVariant(),
 *    one undo step that the next one takes back - TentativePlacement: only
 *    the notes it put in go again, whatever else was written into the bars
 *    stays), choose() keeps one - the next section is built on it.
 * 4. One run of a model often stops before a section ends (a dense model, a
 *    Space that writes few tokens). When the kept variant leaves one whole
 *    bar or more empty at the section's end, up to two more runs continue the
 *    song from the first empty bar, and the score's best variant fills the
 *    missing bars - joined into the section's undo step (GrowingUndoStep; a
 *    song edited meanwhile keeps its edit, the fill becomes a step of its
 *    own). Generator/fill_sections switches it off (fillSectionsEnabled()).
 * A failed section (quota, network) stops the build; resume() continues from
 * there - within the session, while the song's tab is open (nothing of a
 * build is stored with the song). A song whose tab is closed ends its build.
 * One build at a time; the panel and the build_song tool share the instance.
 * A running build reserves the generator (GeneratorService::reserve): while
 * it waits for a pick nobody else's run can take the generator from its next
 * section. While it waits for the user's pick it uses no device, so a
 * transcription may start then; a next section on this PC then waits for it.
 *
 * Plan requests and the variant pick each have a language-model client of
 * their own: a plan asked for while a build runs neither takes the pick's
 * connection nor turns its picks into score picks. One plan request at a
 * time; each has an id that its planReady / planFailed / planCancelled /
 * planStatus carry, so whoever asked (the tab, MidiPilot, an MCP client)
 * takes only its own answer. A refused request sends no signal - the caller
 * gets the reason.
 */

#include "GeneratorService.h"
#include "SongAssembly.h"
#include "SongPlan.h"
#include "TentativePlacement.h"
#include "VariantPicker.h"

#include <QHash>
#include <QJsonObject>
#include <QList>
#include <QMetaObject>
#include <QObject>
#include <QPair>
#include <QPointer>
#include <QString>

class AiClient;
class MainWindow;
class MidiFile;
class MidiTrack;

class SongBuilder : public QObject, public VariantPicker {
    Q_OBJECT

public:
    struct SectionResult {
        QString name;
        int startTick = 0;
        int endTick = 0;
        int firstBar = 0;
        int bars = 0;
        int notes = 0;
        /** Bars at the section's end that stayed empty (the variant stopped
         *  early - a section longer than one run of the model fills - and the
         *  runs that fill the end did not reach it either). */
        int emptyBarsAtEnd = 0;
        /** Bars at the section's end that more runs wrote after the variant. */
        int filledBars = 0;
        int fillRuns = 0;  ///< the runs that added notes there
        UiText how;    ///< "compose v5 - AI: strong anthem melody", "repeat of Chorus (+2)"
    };

    /** How a plan is built. */
    struct Options {
        bool aiPicks = false;      ///< the language model chooses each section's variant
        /** The build waits at every generated section for the user's pick
         *  (with aiPicks the language model's pick is the suggestion). */
        bool userPicks = false;
        double weirdness = 0.5;    ///< generator randomness (temperature / top-p / top-k)
        double accuracy = 0.5;     ///< variant choice: instruments and key weigh more
        QString style;             ///< for the language model's pick
        QString exclude;           ///< for the language model's pick
        QString midiModel;         ///< the generator model; empty = the plan's "model"
    };

    static SongBuilder *instance();

    /** Asks the Song Builder's language model for a plan: planReady() /
     *  planFailed() / planCancelled() with the returned request id. \a source
     *  names who asks when it is not the Song Plan tab (an MCP client,
     *  MidiPilot) - the tab's planner view shows it. 0 = refused (another
     *  plan request runs, no description, no language model): \a error says
     *  why, and no signal is sent. */
    int requestPlan(const SongPlan::Brief &brief, const QString &source, UiText *error);
    /** Asks it to change \a planJson as \a instruction says; as requestPlan(). */
    int refinePlan(const QString &planJson, const QString &instruction, const QString &source, UiText *error);
    /** Ends the running plan request (\a requestId 0: whichever runs, else
     *  only that one) - at once, without waiting for the network: the reply
     *  is aborted and planCancelled() is sent. False when there was none. */
    bool cancelPlan(int requestId = 0);
    bool isPlanning() const;
    /** The id of the running plan request, 0 = none. */
    int planRequestId() const { return _planning ? _planRequest : 0; }
    /** Who asked for the running plan request (empty = the Song Plan tab). */
    QString planSource() const { return _planning ? _planSource : QString(); }
    /** The id of the last plan request that was accepted (counts up). */
    int lastPlanRequest() const { return _planRequest; }
    /** The number of the last build started (counts up; 0 = none yet). */
    int lastBuild() const { return _buildNumber; }
    /** The language model the plan requests go to ("provider / model"). */
    QString plannerName();

    /** The Song Builder's own language model: a provider profile from the
     *  Settings and one of its models - empty profile = MidiPilot's active
     *  connection. Stored in Generator/song_llm_*; keys stay in the profiles.
     *  Once set in this process (the Song Plan tab does so when it is made
     *  and on every change), that choice counts: the stored one is only the
     *  value a session starts with, and another editor window storing its
     *  own does not change where this one's requests go. */
    static QString languageModelProfile();
    static QString languageModelModel();
    static void setLanguageModel(const QString &profile, const QString &model);

    /** Sections (and MidiPilot Creator ranges) whose kept variant stops early
     *  are filled to their end with more runs (Generator/fill_sections,
     *  default on). */
    static bool fillSectionsEnabled();

    /** Request::stopAfterQuarters for a run on this PC that has to write
     *  \a newTicks ticks (at \a ticksPerQuarter) of new music: those quarter
     *  notes and half a bar more, at least one quarter - the last notes of the
     *  bars all start before the stop, and an event that steps back within
     *  its beat does not reach in front of the end. Pure. */
    static double stopQuarters(int newTicks, int ticksPerQuarter, double quartersPerBar) {
        const double quarters = double(qMax(0, newTicks)) / double(qMax(1, ticksPerQuarter));
        return quarters > 0.0 ? quarters + qMax(1.0, quartersPerBar / 2.0) : 0.0;
    }
    /** Request::promptEndQuarters of \a prompt: its window's end, in quarter
     *  notes from its start - where the new music begins. Pure. */
    static double promptEndQuarters(const MidiSnippet::Result &prompt) {
        return double(qMax(0, prompt.endTick - prompt.startTick)) / double(qMax(1, prompt.ticksPerQuarter));
    }

    /** What a continue or vary section does with the prompt built from the
     *  bars before it (\a fromSongStart: the window already starts at the
     *  song's first bar). */
    enum class PromptOutcome {
        Continue,         ///< the prompt is usable
        LookFurtherBack,  ///< no note in the window (a rest): try from the song's start
        Compose,          ///< no note in the whole song before it: new material
        Fail              ///< any other failure (a prompt too dense for the model): the build stops
    };
    /** Only "nothing audible" turns a section into new material - and only
     *  after the whole song before it was heard: a long rest before a section
     *  is not a reason to forget the song. Pure. */
    static PromptOutcome promptOutcome(const MidiSnippet::Result &prompt, bool fromSongStart) {
        if (prompt.ok) {
            return PromptOutcome::Continue;
        }
        if (!prompt.nothingAudible) {
            return PromptOutcome::Fail;
        }
        return fromSongStart ? PromptOutcome::Compose : PromptOutcome::LookFurtherBack;
    }

    /** Builds \a plan into a new tab. */
    bool start(const SongPlan::Plan &plan, MainWindow *mainWindow, const Options &options,
               const QString &source, UiText *error);
    /** Continues a stopped or failed build at the section where it stopped,
     *  with the build's own plan. \a options (null = the build's own): the
     *  MIDI model, the picker, weirdness, accuracy, style and exclude to go on
     *  with - after a quota stop the next sections can come from a model on
     *  this PC. The new MIDI model is checked as start() checks it. */
    bool resume(UiText *error, const Options *options = nullptr);
    /** Stops at once: the section being generated is dropped, and resume()
     *  generates it again. Variants that are complete stay: stopped while the
     *  language model picks, resume() asks it again; a waiting pick's variant
     *  leaves the song, and resume() offers the same variants again. A
     *  section whose end is being filled keeps what it has (resume() goes on
     *  with the next one). */
    void stop();

    bool isRunning() const;
    /** Inside a failed() handler: what ended the build (UiErrorKind::Quota
     *  after a run that hit the GPU quota) - what the tab decides its hint on,
     *  never the wording of the error (Phase 54). */
    UiErrorKind failureKind() const;
    /** Job \a id was started by a build (the Song Plan tab's status and log
     *  show only these). */
    bool isBuildJob(int id) const;
    bool canResume() const;
    MidiFile *song() const;
    const SongPlan::Plan &plan() const;
    /** How the current (or last) build runs - the Song Plan tab shows a build
     *  that MidiPilot or an MCP client started with these. */
    const Options &options() const { return _options; }
    QList<SectionResult> results() const;
    /** For the build_song tool: title, bars, seconds, document index, sections. */
    QJsonObject report(MainWindow *mainWindow) const;

    // ---- the user's pick (Options::userPicks), for the pick window ----
    /** A generated section waits for the user's pick. */
    bool isWaitingForPick() const override;
    /** The section's variants in the score's order (the ones that fill it first). */
    Offer pickOffer() const override;
    int previewedVariant() const override;
    int placedNotes(int variant) const override;
    /** Puts \a variant into the song for listening, exactly as it would be
     *  used; 0 = it has nothing for the section's band. */
    int previewVariant(int variant, UiText *error) override;
    /** Keeps \a variant for the section; the build goes on. */
    bool choose(int variant, UiText *error) override;
    /** New variants for the waiting section. */
    bool generateAgain(UiText *error) override;
    /** The score (or with aiPicks the language model) picks this section and
     *  the rest - the build no longer waits. */
    bool handOver(UiText *error) override;

signals:
    /** A section waits for the user's pick (pickOffer()). */
    void pickWanted();
    /** The song is about to change for the pick (a variant put in or taken
     *  back): a preview playing it stops first. */
    void songAboutToChange();
    /** A plan request went out: to \a model, what was asked for (the brief as
     *  sent, or - \a change - the change in words), by \a source (empty = the
     *  Song Plan tab). \a basePlanJson: the plan a change starts from - the
     *  one that was sent, which an MCP client may have edited itself (empty
     *  for a new plan). */
    void planRequested(const QString &model, const QString &request, bool change, const QString &source,
                       const QString &basePlanJson);
    /** A plan was asked for with \a brief by \a source (empty = the Song Plan
     *  tab): the tab takes over the fields of a request from elsewhere. */
    void planBrief(const SongPlan::Brief &brief, const QString &source);
    /** The planner's answer so far, while it streams in (the whole text). */
    void planWriting(const QString &textSoFar);
    /** A piece of the planner's thinking summary, when the provider sends one. */
    void planThinking(const QString &delta);
    /** The plan of request \a requestId, as toJson() writes it, and what
     *  parse() had to correct in the planner's answer (\a warnings) - the
     *  written plan itself reads without them. */
    void planReady(int requestId, const QString &planJson, const QList<UiText> &warnings);
    void planFailed(int requestId, const UiText &error);
    /** Request \a requestId was cancelled (cancelPlan()). */
    void planCancelled(int requestId);
    /** A progress line of plan request \a requestId ("Planning the song with
     *  ...", a retry) - the build's lines come with status(). */
    void planStatus(int requestId, const UiText &text);
    /** A build began - from the Song Plan tab, MidiPilot or an MCP client. */
    void started(const QString &planJson, const QString &source);
    /** The build's lines are UiText (Phase 54): english() for MCP job
     *  progress and the tools, display() for the tab. */
    void status(const UiText &text);
    void sectionDone(int index, const UiText &text);
    void finished(const UiText &summary);
    void failed(const UiText &error);
    void stopped();

private:
    explicit SongBuilder(QObject *parent = nullptr);

    /** Points \a client at the chosen language model (without touching
     *  MidiPilot's stored connection); false = no usable connection. */
    bool prepareLanguageModel(AiClient *client);
    /** Why a plan request cannot go out now (empty = it can). */
    UiText planRefusal() const;

    void runSection();
    /** Starts a run for the section (\a fill: one that fills its end); false
     *  when it could not start - a section's run then fails the build, a fill
     *  only says so. */
    bool startGeneration(const MidiComposerBackend::Request &request,
                         const MidiSnippet::Result &prompt, bool fill = false);
    void onGenerated(const GeneratorService::Job &job);
    void askLanguageModel(const GeneratorService::Job &job, int bestByScore);
    void place(const GeneratorService::Job &job, int variant, const UiText &why);
    /** Puts \a variant into the song at the current section: its notes, -1 on error. */
    int placeVariant(const GeneratorService::Job &job, int variant, UiText *error);
    /** The section's variant is in the song (\a stepIsLast: its undo step is
     *  the last one, so fills can join it): the run's density is learned, then
     *  its end is filled or the section is done. */
    void completeSection(const GeneratorService::Job &job, int variant, int notes, const UiText &why,
                         bool stepIsLast);
    /** Fills the section's empty end with one more run, or completes it. */
    void fillOrFinishSection();
    /** Starts the run that writes \a step's bars; false = none started. */
    bool startFill(const SongPlan::FillStep &step);
    void onFillGenerated(const GeneratorService::Job &job);
    /** One fill variant into the gap on \a channels: its notes, -1 on error. */
    int placeFill(const GeneratorService::Job &job, int variant, const QSet<int> &channels, UiText *error);
    /** The section's result as the song holds it now (empty and filled bars);
     *  ends the filling. */
    SectionResult finalResult();
    /** The channels the section's placement writes (empty = every channel). */
    QSet<int> sectionChannels() const;
    /** SongAssembly::emptyBarsAtEnd() of the section, on its channels. */
    int sectionEmptyBars() const;
    /** Records the density of the section's run (\a variant was kept). */
    void learnRunDensity(const GeneratorService::Job &job, int variant);
    /** Adds the result and moves to the next section (without starting it). */
    void appendResult(const SectionResult &result);
    void advance(const SectionResult &result);
    void offerPick(const GeneratorService::Job &job, int suggested, const QString &suggestion);
    /** The variant put in for listening goes again (undo while its step is
     *  still the last one, else exactly its notes are removed as one step). */
    void takeBackPreview();
    /** The name of a variant's undo step in the section being built. */
    UiText variantLabel(int variant) const;
    /** The band channels a composed variant of \a section is placed on. */
    QSet<int> composeBand(const SongPlan::Section &section) const;
    /** The channels of a continuation that are kept (the section's own band,
     *  a variation's the original's); empty = all of them. What
     *  placeVariant() places is what is scored. */
    QSet<int> keptChannels() const;
    /** The section's marker into its undo step (_sectionStep, started). */
    void addSectionMarker(int tick, const QString &name);
    /** The song's tab was closed: the build ends (its job is cancelled). */
    void onSongGone();
    /** Holds the generator for the build's own runs (GeneratorService::reserve). */
    void reserveGenerator();
    /** Ends waiting for a pick (stop, failure); \a keep: Resume offers it again. */
    void endPick(bool keep);
    /** Stops a preview (and the song's playback): no edit under a playing song. */
    void stopPlayback();
    void finishSong();
    /** Ends the build with \a error (its kind is failureKind()) - after a
     *  "Generate Again" that could not start its run, the waiting variants
     *  are offered again instead. */
    void fail(const UiText &error);
    /** What runSection() sets up for the section's run. "Generate Again"
     *  keeps it: the waiting variants are placed with the setup they were
     *  made with when they come back. */
    struct SectionSetup {
        bool composing = true;
        int varyFrom = -1;
        int varyKeepTicks = 0;
        QSet<int> sectionChannels;
        int runBars = 0;
        int runVoices = 0;
        QVector<double> songProfile;
    };
    SectionSetup sectionSetup() const;
    void restoreSectionSetup(const SectionSetup &setup);
    /** After a "Generate Again" that failed or could not start: the variants
     *  that waited go back on offer with their setup (\a error is said);
     *  false when there is nothing to offer (the build then ends). */
    bool offerWaitingVariantsAgain(const UiText &error);
    void onPlanResponse(const QString &content);
    void onPlanError(const UiText &error);
    void onPickResponse(const QString &content);
    void onPickError(const UiText &error);
    int sectionStart() const;
    int sectionEnd() const;
    bool bandTracksIntact() const;

    AiClient *_ai = nullptr;       ///< the planner's connection
    AiClient *_pickAi = nullptr;   ///< the variant pick's connection
    bool _planning = false;        ///< a plan request runs on _ai
    bool _picking = false;         ///< a pick request runs on _pickAi
    int _planRequest = 0;          ///< the running (or last) plan request's id
    QString _planSource;           ///< who asked for it (empty = the Song Plan tab)
    int _buildNumber = 0;          ///< counts the builds started
    QString _planText;     ///< the planner's answer so far (streaming)

    SongPlan::Plan _plan;
    QPointer<MidiFile> _song;
    MainWindow *_mainWindow = nullptr;
    SongAssembly::BandLayout _layout;
    QHash<int, MidiTrack *> _tracks;
    QString _source;
    Options _options;
    bool _running = false;
    UiErrorKind _failureKind = UiErrorKind::None; ///< failureKind()
    bool _started = false;
    int _generation = 0;   ///< bumped by stop()/start(): stale callbacks are dropped
    int _index = 0;        ///< the section being built
    int _tick = 0;         ///< where it starts
    QList<SectionResult> _results;

    // the section being generated
    bool _composing = true;            ///< compose (also when continue had nothing to continue)
    int _varyFrom = -1;                ///< vary: where the original starts (song ticks); -1 = no vary
    int _varyKeepTicks = 0;            ///< vary: the original's bars taken over, in song ticks
    QSet<int> _sectionChannels;        ///< continue with its own band, vary: the channels that play
    int _runBars = 0;                  ///< bars one run fills when that is less than the section needs; 0 = enough
    int _runVoices = 0;                ///< voices the section's run was budgeted for (its density)
    QVector<double> _songProfile;      ///< pitch classes of the song so far (continuity score)
    QList<SongPlan::Score> _scores;
    QList<int> _entryTicks;  ///< compose: where each variant's section begins (its ticks)
    QList<int> _offered;     ///< variant indexes the language model was shown (the best by score)
    QSet<int> _tried;        ///< variants of this job that had nothing to place
    QHash<int, QList<int>> _leftOut; ///< compose: variant -> programs of its parts no band track takes
    GeneratorService::Job _pendingJob; ///< waiting for the language model's or the user's pick
    int _jobId = 0;          ///< the generator job of the section being built

    bool _waitingForDevice = false;    ///< the section's run waits for this PC's processor or graphics card
    bool _regenerating = false;        ///< "Generate Again" runs: a failure offers the waiting variants again
    SectionSetup _beforeRegenerate;    ///< the setup the waiting variants were made with
    UiText _regenerateError;           ///< why the last "Generate Again" brought them back

    // the user's pick
    bool _waitingForPick = false;
    bool _pickOnResume = false;        ///< stopped while waiting: Resume offers the same variants
    bool _askOnResume = false;         ///< stopped while the language model picked: Resume asks it again
    int _suggested = -1;               ///< the language model's pick for the waiting section
    QString _suggestion;
    TentativePlacement _placement;     ///< the variant that is in the song for listening
    QMetaObject::Connection _songWatch; ///< the song's destroyed()
    QHash<int, int> _placedNotes;      ///< variant -> notes it placed when it was tried

    // filling the section's end after its variant is in the song
    bool _filling = false;             ///< a fill run is generating
    SectionResult _pending;            ///< the section's result until its end is filled
    QString _sectionModel;             ///< the model that wrote the kept variant
    GrowingUndoStep _sectionStep;      ///< the variant's undo step, which the fills join
    int _fillsDone = 0;                ///< fill runs that came back
    int _fillNotes = -1;               ///< notes the last fill added (-1 = none ran yet)
    int _fillRunsUsed = 0;             ///< fill runs that added notes
    int _emptyBefore = 0;              ///< empty bars at the end before the first fill
    int _fillFrom = 0;                 ///< the running fill: where the gap starts
    int _fillBars = 0;                 ///< ... its bars
    int _fillVoices = 0;               ///< ... the voices it was budgeted for
    QSet<int> _fillChannels;           ///< ... the channels it writes
};

#endif // SONGBUILDER_H
