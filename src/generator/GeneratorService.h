#ifndef GENERATORSERVICE_H
#define GENERATORSERVICE_H

/*
 * MidiCreator (issue #16): the ONE generator job
 * queue, shared by the MidiCreator panel, MidiPilot's agent and MCP clients.
 *
 * - One job at a time (the Space's GPU quota is the user's; a second start
 *   while one runs is refused, not queued).
 * - A job keeps what it needs to be applied later: the request, the prompt
 *   (continue), the origin document (QPointer - closing it just disables
 *   "insert"), the 8 variants and the seed the Space reported.
 * - Results are described for language models without building MidiFiles
 *   (GeneratedSplice::analyze - no global state touched); only insert and
 *   open load a variant into the editor.
 * - A variant that a pick window placed into a document for listening
 *   (TentativePlacement) is not the user's edit yet: takeBackPreviews() takes
 *   it out again before the document is saved, backed up or shared.
 * - During a live collaboration session the generator features are refused
 *   (setLiveSessionCheck): a variant placed for listening would reach every
 *   peer as if it were an edit.
 * Every job's progress is broadcast, so the panel shows runs an agent started.
 *
 * Re-pitch jobs (Mode::Inpaint, a native Orpheus model): the selected notes
 * get new pitches; the prompt is the selection with bars of context before it,
 * each variant keeps the new pitch per selected note (Job::pitches), and
 * applyRepitch() changes those notes in the origin document - one undo step.
 */

#include "GeneratedSplice.h"
#include "MidiComposerBackend.h"
#include "MidiSnippet.h"
#include "NativeBackend.h"
#include "OrpheusBackend.h"

#include <QByteArray>
#include <QHash>
#include <QJsonObject>
#include <QList>
#include <QObject>
#include <QPointer>
#include <QString>

#include <functional>
#include <memory>

class MainWindow;
class MidiFile;

class GeneratorService : public QObject {
    Q_OBJECT

public:
    /** What GeneratedSplice::analyze() found in the variants of one job, kept
     *  with the job. A finished job is described several times - the tab's
     *  list, a tool's summary, the score, the language model's pick - and
     *  each of them used to read and match every variant again on the UI
     *  thread. An entry belongs to the bytes and the prompt it was made
     *  from: a job whose variants are replaced is analysed anew. */
    struct VariantAnalyses {
        struct Entry {
            QByteArray bytes;                             ///< the variant
            bool withPrompt = false;
            QList<MidiSnippet::PromptNote> promptNotes;   ///< the prompt's parts the analysis reads
            QList<int> promptChannels;
            QHash<int, int> promptPrograms;
            int promptTicksPerQuarter = 0;
            GeneratedSplice::Analysis analysis;
        };
        QHash<int, Entry> entries;  ///< by variant index
        int computed = 0;           ///< analyses that were made, not found here
    };

    struct Job {
        int id = 0;
        QString source;   ///< who started it: "MidiCreator panel", "MidiPilot", "MidiPilotMCP (...)"
        MidiComposerBackend::Mode mode = MidiComposerBackend::Mode::Compose;
        MidiComposerBackend::Request request;
        /** The model that runs, for the result: request.model, and for the
         *  midi-composer server's default its name once the server told it. */
        QString modelName;
        /** Where it runs (backendName()): "this PC", "the midi-composer Space", ... */
        QString backend;
        QPointer<MidiFile> origin;  ///< continue: the document the prompt came from
        MidiSnippet::Result prompt; ///< continue only
        QList<QByteArray> variants;
        /** Re-pitch jobs: per variant the new pitch of each request.repitch note
         *  (-1 = not reached, unchanged). */
        QList<QList<int>> pitches;
        /** Re-pitch jobs: the notes that were selected when the job started.
         *  request.repitch holds the ones that are in the prompt - fewer when
         *  bars were dropped from its front to fit the model. */
        int repitchSelected = 0;
        qint64 seed = -1;
        qint64 elapsedMs = 0;
        bool running = false;
        QString error;
        /** analysis() keeps its results here; copies of a job share them. */
        std::shared_ptr<VariantAnalyses> analyses = std::make_shared<VariantAnalyses>();
    };

    /** Where a continue prompt comes from (panel and tools). */
    struct PromptSpec {
        enum class Source { Selection, Range, BarsBefore };
        Source source = Source::BarsBefore;
        int startTick = -1;        ///< Range
        int endTick = -1;          ///< Range
        int atTick = -1;           ///< BarsBefore: continue from here; -1 = the cursor
        int bars = 8;              ///< BarsBefore
        QList<int> trackIndexes;   ///< non-empty: only these tracks feed the prompt
        QList<int> seedChannels;   ///< announced although silent (MidiSnippet::Options)
        int maxEvents = 0;         ///< prompt budget; 0 = midi-composer's (promptBudget())
        /** Muted tracks and channels (a solo mutes the others) stay out of the
         *  prompt (MidiSnippet::Options::skipMuted). The MidiCreator tab
         *  continues what the user hears; a run that writes into the song
         *  itself (Creator mode, the Song Plan's build) sets it false, so the
         *  listening setup of the moment does not thin out what is continued. */
        bool skipMuted = true;
    };

    static GeneratorService *instance();

    MidiComposerBackend *backend() const;
    OrpheusBackend *orpheus() const;
    NativeBackend *native() const;
    /** The models that run inside the editor (midi-composer, Orpheus) let go
     *  of their memory; they load again on the next run. The transcriber
     *  gives its models back after every job anyway. */
    void releaseModels();
    /** One of them is loaded or in use. */
    bool holdsModels() const;
    /** What ONE run of a model reads and writes, in events, on the backend and
     *  the device it would run on now. Every budget is planned against it:
     *  a longer prompt is cut from the front by whole bars (and said so), and
     *  a range that needs more new events than one run writes ends in silence
     *  - callers shorten it or tell the user (SongPlan::barsFor). */
    struct RunBudget {
        int promptEvents = 480;     ///< of the song before
        int generateEvents = 1024;  ///< new ones at most
        /** The run is on this PC and stops each variant once it has passed
         *  the music asked for (Request::stopAfterQuarters): it can be asked
         *  for all of generateEvents without writing what would be cut away.
         *  A Space run writes every event it is asked for. */
        bool canStopEarly = false;
    };
    /** midi-composer: 480 of at most 512 prompt events (tokenizer slack), 1024
     *  new ones on its Space and 2048 on this PC. Orpheus: up to 2000 prompt
     *  events (more context is what it is best at) - on the processor only as
     *  many as its shorter window holds; new events by the Space's limit, on
     *  this PC by what the model's sequence leaves behind the prompt
     *  (\a promptEvents when the prompt is known, else a full window). */
    static RunBudget runBudget(const QString &model, int promptEvents = -1);
    /** runBudget(model).promptEvents: how many prompt events \a model reads. */
    static int promptBudget(const QString &model);

    // ---- how densely each model writes, learned from its runs ----
    /** The settings name of \a model's learned density: its short mark (the
     *  rule of AiFileNaming::modelMark - where it runs is no part of it, so a
     *  model on this PC and on a Space share one value); "default" for the
     *  server's default model (empty name). */
    static QString densityKey(const QString &model);
    /** The notes per voice and quarter \a model wrote on average so far
     *  (Generator/density/<densityKey>); 0 = nothing learned yet. Budgets ask
     *  with SongPlan::budgetDensity() of it. */
    static double learnedDensity(const QString &model);
    /** Adds one sample (SongPlan::densitySample) to \a model's moving
     *  average; a sample of 0 or less (implausible) changes nothing. */
    static void recordDensity(const QString &model, double sample);
    /** Measures one finished run and records it for the model that ran
     *  (job.request.model): the notes variant \a variantIndex wrote in a window
     *  of \a windowBars bars from \a windowStartTick - a continue job's
     *  DOCUMENT ticks (mapped through its prompt, as the score does), a compose
     *  job's own ticks (its entry bar) - for \a voices voices, every channel the
     *  model wrote counted: that is what its budget pays for. Returns the
     *  sample, -1 when it was not plausible (and not recorded). */
    static double recordRunDensity(const Job &job, int variantIndex, int windowStartTick, int windowBars,
                                   double quartersPerBar, int voices);
    /** Our name for every model of both backends, midi-composer's first (from
     *  its schema once read, else empty) and Orpheus' (known names). */
    QStringList allModels() const;
    /** Where \a model runs, for results and status lines: "this PC", "the
     *  midi-composer Space", "the Orpheus Space", or "the midi-composer
     *  server <host>" for a server of the user's own. An empty name is the
     *  midi-composer server's default model. */
    QString backendName(const QString &model) const;
    /** "<model> on this PC", "the default model of the midi-composer Space". */
    QString describeModel(const QString &model) const;
    /** Server URL and HF token from Generator/* (the panel calls it after edits).
     *  No-op while a job runs: it keeps its server; start() reads them again. */
    void reloadSettings();
    /** Opt-in: may MidiPilot and MCP clients start generations? (Generator/ai_tools) */
    static bool aiToolsEnabled();
    /** Switches the opt-in; aiToolsChanged() tells the MCP server, whose
     *  clients must list their tools again. */
    void setAiToolsEnabled(bool enabled);

    bool isBusy() const;
    /** A cancelled run on this PC is still on its worker thread (a model that is
     *  being loaded cannot be stopped): the processor or the graphics card is
     *  not free yet. */
    bool isWindingDown() const;
    int runningJobId() const;
    const Job *job(int id) const;
    const Job *latestJob() const;

    /** Builds a continue prompt from \a file. */
    static MidiSnippet::Result buildPrompt(MidiFile *file, const PromptSpec &spec);
    /** The prompt for re-pitching the selected notes of \a file: from \a contextBars
     *  bars before the first one to the end of the last one, every (unmuted)
     *  track; \a notes gets the selected notes in the prompt's ticks. */
    static MidiSnippet::Result buildRepitchPrompt(MidiFile *file, int contextBars, int maxEvents,
                                                  QList<MidiComposerBackend::NoteRef> *notes);

    using Done = std::function<void(const Job &job)>;
    /** Starts a job. Returns its id, or 0 with \a error (busy, no prompt).
     *  \a done is called once when the job finishes, fails or is cancelled
     *  (error "Cancelled.") - a caller that cancels drops its callback first.
     *  It is never called inside this call, also when the backend refuses the
     *  run at once: that end arrives after the id was returned. */
    int start(const MidiComposerBackend::Request &request, const MidiSnippet::Result &prompt,
              MidiFile *origin, const QString &source, Done done, QString *error);
    /** Stops waiting for the running job (the Space finishes it anyway). */
    void cancel();
    /** Asked before a start: a non-empty answer is the reason not to (the
     *  Transcribe tab's job wants the same processor or graphics card). */
    void setBlocker(std::function<QString()> blocker) { _blocker = std::move(blocker); }
    /** Why nothing may start now (empty = free): a live session, else the
     *  blocker's answer - also asked between the jobs of a longer run. */
    QString blockedReason() const;

    /** Installed by the main window: true while a live collaboration session
     *  is active. */
    void setLiveSessionCheck(std::function<bool()> active);
    /** Empty, or the sentence why the generator features are refused during a
     *  live session. start(), the Song Plan's build and MidiPilot's Creator
     *  mode answer with it. */
    QString liveSessionRefusal() const;

    /** Every variant that is placed into \a file for listening (nullptr = into
     *  any document) is taken back out; the offer stays open, the user can
     *  place one again. A document that was unmodified before the variant went
     *  in is unmodified again. To be called before a document is saved, backed
     *  up, closed with a save prompt or shared. */
    void takeBackPreviews(MidiFile *file = nullptr);
    /** A variant is placed for listening in \a file right now (nullptr = in
     *  any document). */
    bool hasTentativePreview(const MidiFile *file) const;
    /** The variants placed for listening are all that changed \a file since it
     *  was last unmodified (nothing else to back up). */
    bool tentativePreviewIsOnlyChange(const MidiFile *file) const;
    /** Tests only: adopts a finished job (no network) and returns its id. */
    int addJobForTests(Job job);

    /** GeneratedSplice::analyze() of one variant of \a job - of a continue
     *  job against its prompt - made once per job and variant
     *  (Job::analyses). Not ok for a variant the job does not have. */
    static GeneratedSplice::Analysis analysis(const Job &job, int variantIndex);
    /** The job and its variants for a language model: model and where it
     *  ran, seed, and per variant the new notes, bars, and per channel
     *  count/range/polyphony. */
    static QJsonObject jobSummary(const Job &job);
    /** One variant of \a job for a language model, from \a metrics - the
     *  numbers of the part that counts (GeneratedSplice::metrics: for a pick,
     *  the section's window and the placed channels - the same numbers the
     *  variant score was made from). jobSummary() describes whole variants. */
    static QJsonObject variantSummary(const Job &job, int variantIndex, const GeneratedSplice::Metrics &metrics);
    /** The notes of one variant (continue: the NEW notes at document ticks
     *  and channels; compose: every note), at most \a maxNotes. */
    static QJsonObject variantNotes(const Job &job, int variantIndex, int maxNotes);
    /** Continue jobs: the variant's new notes as new tracks of the origin
     *  document, one undo step. \a actor prefixes the Protocol entry
     *  ("MidiPilot", "MidiPilotMCP (...)"; empty = the MidiCreator tab). */
    QJsonObject insertVariant(int jobId, int variantIndex, const QString &actor);
    /** Re-pitch jobs: the variant's new pitches on the selected notes of the
     *  origin document, one undo step (notes changed since are left alone). */
    QJsonObject applyRepitch(int jobId, int variantIndex, const QString &actor);
    /** Any job: the variant as a new untitled tab. */
    QJsonObject openVariant(int jobId, int variantIndex, MainWindow *mainWindow);

    static QString pitchName(int pitch);
    /** Loads generated SMF bytes as a MidiFile to read from (from memory: no
     *  file on disk). nullptr with \a error when they cannot be read. The file
     *  is the caller's and goes back through freeVariant(). */
    static MidiFile *loadVariant(const QByteArray &bytes, QString *error);
    /** Deletes a file from loadVariant() with its events (a plain delete
     *  leaves every one of them behind). Playback of it must have ended. */
    static void freeVariant(MidiFile *file);

signals:
    void jobStarted(int id);
    void jobStatus(int id, const QString &text);
    void jobProgress(int id, int percent);
    void jobFinished(int id);
    void jobFailed(int id, const QString &error);
    void jobCancelled(int id);
    void aiToolsChanged(bool enabled);
    /** A variant was placed into \a file for listening or taken back out: its
     *  notes and its modified state (MidiFile::saved()) may have changed. */
    void tentativePreviewChanged(MidiFile *file);

private:
    explicit GeneratorService(QObject *parent = nullptr);
    void onBackendFinished(const QList<QByteArray> &variants, qint64 elapsedMs, qint64 seed);
    void onBackendFailed(const QString &error);
    Job *mutableJob(int id);

    MidiComposerBackend *_backend = nullptr;
    OrpheusBackend *_orpheus = nullptr;
    NativeBackend *_native = nullptr;  ///< midi-composer in the editor (ONNX Runtime)
    bool _orpheusJob = false;  ///< the running job is Orpheus' (cancel the right one)
    QList<Job> _jobs;   ///< newest last, the last few only
    int _nextId = 1;
    int _runningId = 0;
    /** start() is calling a backend: what it reports as the run's end is
     *  delivered after start() returned (never inside the call). */
    bool _starting = false;
    Done _done;
    std::function<QString()> _blocker;
    std::function<bool()> _liveSession;
};

#endif // GENERATORSERVICE_H
