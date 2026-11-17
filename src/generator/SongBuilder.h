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
 *    variation two: the bars it takes over, then the new part); the section
 *    markers come last.
 * 3. Per section the 8 variants are scored (SongPlan::scoreVariant) and, if
 *    asked, the language model picks one from their summaries and the
 *    section's intent. Or the user picks (Song Plan tab): the build waits,
 *    each variant can be put into the song for listening (previewVariant(),
 *    one undo step that the next one takes back), choose() keeps one - the
 *    next section is built on it.
 * A failed section (quota, network) stops the build; resume() continues from
 * there. One build at a time; the panel and the build_song tool share the
 * instance.
 */

#include "GeneratorService.h"
#include "SongAssembly.h"
#include "SongPlan.h"

#include <QHash>
#include <QJsonObject>
#include <QList>
#include <QObject>
#include <QPair>
#include <QPointer>
#include <QString>

class AiClient;
class MainWindow;
class MidiFile;
class MidiTrack;
class ProtocolStep;

class SongBuilder : public QObject {
    Q_OBJECT

public:
    struct SectionResult {
        QString name;
        int startTick = 0;
        int endTick = 0;
        int firstBar = 0;
        int bars = 0;
        int notes = 0;
        QString how;   ///< "compose v5 - AI: strong anthem melody", "repeat of Chorus (+2)"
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

    /** Asks MidiPilot's language model for a plan: planReady() / planFailed(). */
    void requestPlan(const SongPlan::Brief &brief);
    /** Asks it to change \a planJson as \a instruction says. */
    void refinePlan(const QString &planJson, const QString &instruction);
    bool isPlanning() const;
    /** The language model the plan requests go to ("provider / model"). */
    QString plannerName();

    /** The Song Builder's own language model: a provider profile from the
     *  Settings and one of its models - empty profile = MidiPilot's active
     *  connection. Stored in Generator/song_llm_*; keys stay in the profiles. */
    static QString languageModelProfile();
    static QString languageModelModel();
    static void setLanguageModel(const QString &profile, const QString &model);
    /** The model that composes new material when \a orpheusModel builds (Orpheus
     *  only continues): midi-composer - natively when Orpheus runs natively and a
     *  native midi-composer model is installed, else its Space (empty). */
    static QString composeModelFor(const QString &orpheusModel);

    /** Builds \a plan into a new tab. */
    bool start(const SongPlan::Plan &plan, MainWindow *mainWindow, const Options &options,
               const QString &source, QString *error);
    /** Continues a stopped or failed build at the section where it stopped. */
    bool resume(QString *error);
    /** Stops after the current step (the running generation is cancelled). */
    void stop();

    bool isRunning() const;
    bool canResume() const;
    MidiFile *song() const;
    const SongPlan::Plan &plan() const;
    QList<SectionResult> results() const;
    /** For the build_song tool: title, bars, seconds, document index, sections. */
    QJsonObject report(MainWindow *mainWindow) const;

    // ---- the user's pick (Options::userPicks) ----
    struct PickVariant {
        int index = 0;            ///< 0-based (shown as v<index + 1>)
        double score = 0.0;
        double coverage = 0.0;    ///< share of the section's bars it fills
        QString reason;           ///< what the score says
    };
    struct PickOffer {
        int section = 0;          ///< 0-based
        int sections = 0;
        QString name;
        QString how;              ///< "new material", "continues the song", ...
        int bars = 0;
        int firstBar = 0;         ///< 1-based bar of the song
        int startTick = 0;
        int endTick = 0;
        int ticksPerBar = 0;
        QList<PickVariant> variants; ///< the score's order: the ones that fill the section first
        int scoreBest = 0;
        int suggested = -1;       ///< the language model's pick, -1 = none
        QString suggestion;       ///< its reason
        bool languageModel = false; ///< handOver() gives the rest to the language model
    };
    /** A generated section waits for the user's pick. */
    bool isWaitingForPick() const;
    PickOffer pickOffer() const;
    /** The variant that is in the song for listening, -1 = none. */
    int previewedVariant() const;
    /** Notes \a variant placed when it was put in the song, -1 = not tried. */
    int placedNotes(int variant) const;
    /** Puts \a variant into the song for listening, exactly as it would be
     *  used (the one before is taken back first). Returns its notes, 0 = it
     *  has nothing for the section's band (nothing placed), -1 = error. */
    int previewVariant(int variant, QString *error);
    /** Keeps \a variant for the section; the build goes on. */
    bool choose(int variant, QString *error);
    /** New variants for the waiting section. */
    bool generateAgain(QString *error);
    /** The score (or with aiPicks the language model) picks this section and
     *  the rest - the build no longer waits. */
    bool handOver(QString *error);

signals:
    /** A section waits for the user's pick (pickOffer()). */
    void pickWanted();
    /** The song is about to change for the pick (a variant put in or taken
     *  back): a preview playing it stops first. */
    void songAboutToChange();
    /** A plan request went out: to \a model, what the user asked for (the
     *  brief as sent, or - \a change - the change in words). */
    void planRequested(const QString &model, const QString &request, bool change);
    /** The planner's answer so far, while it streams in (the whole text). */
    void planWriting(const QString &textSoFar);
    /** A piece of the planner's thinking summary, when the provider sends one. */
    void planThinking(const QString &delta);
    void planReady(const QString &planJson);
    void planFailed(const QString &error);
    /** A build began - from the Song Plan tab, MidiPilot or an MCP client. */
    void started(const QString &planJson, const QString &source);
    void status(const QString &text);
    void sectionDone(int index, const QString &text);
    void finished(const QString &summary);
    void failed(const QString &error);
    void stopped();

private:
    explicit SongBuilder(QObject *parent = nullptr);

    /** Points the client at the chosen language model (without touching
     *  MidiPilot's stored connection); false = no usable connection. */
    bool prepareLanguageModel();

    void runSection();
    void startGeneration(const MidiComposerBackend::Request &request,
                         const MidiSnippet::Result &prompt);
    void onGenerated(const GeneratorService::Job &job);
    void askLanguageModel(const GeneratorService::Job &job, int bestByScore);
    void place(const GeneratorService::Job &job, int variant, const QString &why);
    /** Puts \a variant into the song at the current section: its notes, -1 on error. */
    int placeVariant(const GeneratorService::Job &job, int variant, QString *error);
    void completeSection(const GeneratorService::Job &job, int variant, int notes, const QString &why);
    void advance(const SectionResult &result);
    void offerPick(const GeneratorService::Job &job, int suggested, const QString &suggestion);
    /** The variant put in for listening goes again (undo when its steps are
     *  still the last ones, else its notes are removed as a step of its own). */
    void takeBackPreview();
    bool previewOnTop() const;
    /** The previewed variant is still in the song (not undone by hand). */
    bool previewInSong() const;
    /** Ends waiting for a pick (stop, failure); \a keep: Resume offers it again. */
    void endPick(bool keep);
    /** Stops a preview (and the song's playback): no edit under a playing song. */
    void stopPlayback();
    void finishSong();
    void fail(const QString &error);
    void onAiResponse(const QString &content);
    void onAiError(const QString &error);
    int sectionStart() const;
    int sectionEnd() const;
    bool bandTracksIntact() const;

    AiClient *_ai = nullptr;
    enum class AiTask { None, Plan, Pick };
    AiTask _aiTask = AiTask::None;
    QString _planText;     ///< the planner's answer so far (streaming)

    SongPlan::Plan _plan;
    QPointer<MidiFile> _song;
    MainWindow *_mainWindow = nullptr;
    SongAssembly::BandLayout _layout;
    QHash<int, MidiTrack *> _tracks;
    QString _source;
    Options _options;
    bool _running = false;
    bool _started = false;
    int _generation = 0;   ///< bumped by stop()/start(): stale callbacks are dropped
    int _index = 0;        ///< the section being built
    int _tick = 0;         ///< where it starts
    QList<SectionResult> _results;

    // the section being generated
    bool _composing = true;            ///< compose (also when continue had nothing to continue)
    int _varyFrom = -1;                ///< vary: where the original starts (song ticks); -1 = no vary
    int _varyKeepTicks = 0;            ///< vary: the original's bars taken over, in song ticks
    QSet<int> _sectionChannels;        ///< continue with its own band: the channels that play
    QVector<double> _songProfile;      ///< pitch classes of the song so far (continuity score)
    QList<SongPlan::Score> _scores;
    QList<int> _entryTicks;  ///< compose: where each variant's section begins (its ticks)
    QList<int> _offered;     ///< variant indexes the language model was shown (the best by score)
    QSet<int> _tried;        ///< variants of this job that had nothing to place
    GeneratorService::Job _pendingJob; ///< waiting for the language model's or the user's pick
    int _jobId = 0;          ///< the generator job of the section being built

    // the user's pick
    bool _waitingForPick = false;
    bool _pickOnResume = false;        ///< stopped while waiting: Resume offers the same variants
    int _suggested = -1;               ///< the language model's pick for the waiting section
    QString _suggestion;
    int _previewVariant = -1;          ///< in the song for listening
    QList<QPair<ProtocolStep *, QString>> _previewSteps; ///< its undo steps (and their labels)
    QHash<int, int> _placedNotes;      ///< variant -> notes it placed when it was tried
};

#endif // SONGBUILDER_H
