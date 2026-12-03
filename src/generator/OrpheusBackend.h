#ifndef ORPHEUSBACKEND_H
#define ORPHEUSBACKEND_H

/*
 * MidiCreator (issue #16): the Orpheus Music
 * Transformer Space (asigalov61/Orpheus-Music-Transformer, Gradio 6, ZeroGPU)
 * as a second generator backend.
 *
 * One generation is a short session (probed 2026-10-14):
 *   update_state_from_dropdown  picks the model in the session State
 *                               (Medium Base / Large Base / Large Fine-Tuned)
 *   generate_music_and_state    13 positional inputs (4 of them State, sent
 *                               as null): the prompt MIDI, prime instruments,
 *                               prime / generated tokens, temperature, top-p,
 *                               add drums / outro; returns 10 batches, each as
 *                               (audio, plot, MIDI file)
 * About 18 s for 128 tokens on the medium model, 25 s for 512 on the large
 * fine-tuned one. Orpheus always continues: "compose" is a continuation of a
 * seed this backend writes on the requested tempo, meter and key
 * (OrpheusConvert::composeSeed). The results come back millisecond-timed and
 * are rewritten on the prompt's grid in midi-composer's form, so the rest of
 * the generator treats both backends alike. Requests use the same Request as
 * MidiComposerBackend; top-k has no counterpart here.
 *
 * A native Orpheus model (NativeModels: a folder with orpheus.onnx) runs the
 * same job on this PC instead (OrpheusGenerator in a worker thread): the same
 * prompt file, tokens exactly as the Space makes them (OrpheusTokenizer), ten
 * continuations written as the Space writes its MIDI files (preview + new
 * notes) - so the conversion and everything after it are the same. Only the
 * prompt window is shorter on the processor (OrpheusGenerator::kWindow; on the
 * graphics card the Space's), and the seed works.
 *
 * Inpainting (Mode::Inpaint, native only): the prompt's chosen notes get new
 * pitches - their instrument-and-pitch tokens are masked and drawn again from
 * the model, each given everything before it, within its instrument; rhythm,
 * lengths, velocities and instruments stay. Each variant is the prompt file
 * with the new pitches; lastPitches() has them per chosen note.
 */

#include "MidiComposerBackend.h"
#include "OrpheusConvert.h"
#include "OrpheusGenerator.h"
#include "OrpheusTokenizer.h"

#include <QElapsedTimer>
#include <QJsonArray>
#include <QJsonObject>
#include <QList>
#include <QObject>
#include <QString>
#include <QStringList>

#include "../UiText.h"
#include <QUrl>

#include <QPointer>

#include <atomic>
#include <functional>
#include <memory>

class GradioClient;
class OrpheusGenerator;
class QThread;
namespace OrtShared {
class Lane;
}

class OrpheusBackend : public QObject {
    Q_OBJECT

public:
    static const char *const kUrl;
    static const char *const kSpaceId;
    static const char *const kModelPrefix; ///< "Orpheus " - our names for its models

    struct Schema {
        bool valid = false;
        UiText error;
        QString apiPrefix;
        int fnSetModel = -1;   ///< "update_state_from_dropdown"
        int fnGenerate = -1;   ///< "generate_music_and_state"
        QStringList models;    ///< the Space's names ("Large Fine-Tuned Model", ...)
        QString defaultModel;
        int maxGenerateTokens = 1024;
        int maxPromptTokens = 6656;
        /** generate_music_and_state's outputs that are files, by position;
         *  empty = the /config does not list outputs (the Space's layout is
         *  assumed: three States, then audio, plot, MIDI file per batch). */
        QList<int> fileOutputs;
    };

    explicit OrpheusBackend(QObject *parent = nullptr);
    ~OrpheusBackend() override;

    void setRootUrl(const QUrl &root);
    QUrl rootUrl() const;
    void setToken(const QString &token);
    QString spaceId() const;

    const Schema &schema() const;
    void loadSchema(std::function<void(bool ok, const UiText &error)> done);
    /** Starts one generation (10 variants). Emits finished() or failed().
     *  Never waits: while a cancelled run on this PC is still in its last
     *  step, a new one follows it on the worker thread. */
    void start(const MidiComposerBackend::Request &request);
    /** Ends the run. On this PC a step in the model stops at once, and
     *  nothing of it is reported; only a model that is being loaded finishes
     *  loading first - isStopping() until then. */
    void cancel();
    bool isRunning() const;
    /** A cancelled run on this PC is still on the worker thread (loading its
     *  model, or in its last step) - the processor or the graphics card is
     *  not free yet. */
    bool isStopping() const;
    /** Lets go of the loaded model and its memory (the graphics card's too);
     *  the next run loads it again. A run in progress keeps its own model
     *  until it ends. */
    void releaseModel();
    /** A model is loaded, or a run is using one. */
    bool holdsModel() const;

    // ---- pure helpers (unit-tested) ----------------------------------------
    /** True for our names of Orpheus' models ("Orpheus Large Fine-Tuned Model")
     *  and for native models of the Orpheus family. */
    static bool isOrpheusModel(const QString &model);
    /** Built with ONNX Runtime (native Orpheus models can run)? */
    static bool nativeAvailable();
    /** Our names of the models the Space had when this was written. */
    static QStringList knownModels();
    /** The Space's name for one of ours ("Orpheus Large Base Model" -> "Large Base
     *  Model"); empty or unknown stays as it is. */
    static QString spaceModel(const QString &model);
    static Schema parseSchema(const QJsonObject &config);
    /** The 13-slot data array for generate_music_and_state. */
    static QJsonArray buildGenerateData(const QString &promptPath, int generateTokens, double temperature,
                                        double topP, const Schema &schema);
    /** The MIDI files in generate_music_and_state's answer \a outputs: at
     *  \a schema's file outputs, or by the Space's layout when it lists none. */
    static QList<QUrl> resultFiles(const QJsonArray &outputs, const Schema &schema, const QUrl &root,
                                   const QString &prefix);
    /** Orpheus counts tokens (about 2.2 per note), the request counts events
     *  (notes): tokens for \a events, within the Space's limits. */
    static int tokensFor(int events, const Schema &schema);
    /** The same within \a maxTokens (a run on this PC: nativeMaxTokens()). */
    static int tokensFor(int events, int maxTokens);
    /** Events (notes) that \a tokens are, at the same rate. */
    static int eventsFor(int tokens);

    /** The model's sequence length (its position tables): the prompt window,
     *  the new tokens and the end token share it. */
    static constexpr int kContextTokens = 8192;
    /** New tokens one run on this PC can write behind a prompt window of
     *  \a window tokens. The Space's own limit (Schema::maxGenerateTokens, its
     *  slider) is not the model's: a native run that asked for a section's
     *  events and got the Space's default stopped at less than half of them. */
    static int nativeMaxTokens(int window);
    /** The prompt window of a run on this PC: the graphics card's or the processor's. */
    static int nativeWindow(bool onGpu);

    /** What one run reads and writes, in events (notes). */
    struct Budget {
        int promptEvents = 0;     ///< of the song before: more is cut from the front, by whole bars
        int generateEvents = 0;   ///< new ones at most
    };
    /** On the Space (\a native false: \a schema's limits) or on this PC, on
     *  the graphics card or the processor. \a promptEvents, when known (>= 0):
     *  the prompt the run gets - on this PC a shorter prompt leaves more of
     *  the sequence for new notes; unknown = a prompt that fills the window.
     *  Pure. */
    static Budget budgetFor(bool native, bool onGpu, const Schema &schema, int promptEvents = -1);
    /** For \a model as it would run now (a native model: on the preferred device). */
    static Budget budget(const QString &model, int promptEvents = -1);
    /** Empty, or a sentence for the status line: fewer notes than \a events
     *  can be written in one run of \a maxTokens tokens. */
    static UiText shortRunNote(int events, int maxTokens);
    /** A native run's stop (OrpheusGenerator::Settings::stopAfterSteps): the
     *  16 ms steps from the prompt's last note to \a fromTick + \a quarters
     *  quarter notes, in the ticks of \a song - the file the tokens \a t were
     *  made from, of which the model reads the first \a primeTokens. Its tempo
     *  map turns ticks into milliseconds, the last tempo going on behind its
     *  end - as when the result is mapped back to the prompt's ticks. 0 (no
     *  stop) for \a quarters of 0 or less, \a fromTick below 0, or a prompt
     *  without a note. */
    static int stopSteps(const OrpheusConvert::Song &song, const OrpheusTokenizer::Tokenized &t, int primeTokens,
                         double fromTick, double quarters);

    /** Inpainting, the pure part: which tokens of \a t are the chosen \a notes'
     *  pitches (masked, with the range of their instrument), on a sequence cut
     *  to \a window tokens before the first one. target = index into \a notes
     *  per masked token. */
    struct RepitchPlan {
        QVector<int> tokens;
        QVector<OrpheusGenerator::Masked> masked;
        QVector<int> target;
    };
    static RepitchPlan repitchPlan(const OrpheusTokenizer::Tokenized &t,
                                   const QList<MidiComposerBackend::NoteRef> &notes,
                                   int window = OrpheusGenerator::kWindow);
    /** \a smf with \a notes' pitches replaced by \a pitches (-1 = unchanged):
     *  each note-on and the note-off that ends it. */
    static QByteArray repitched(const QByteArray &smf, const QList<MidiComposerBackend::NoteRef> &notes,
                                const QList<int> &pitches);
    /** The last native inpainting's new pitches: per variant, per chosen note
     *  (-1 = not found in the prompt, unchanged). */
    QList<QList<int>> lastPitches() const;
    /** After failed(): the Space run ended on an exhausted GPU quota
     *  (GradioClient::failureIsQuota()); always false for a model on this PC. */
    bool failureIsQuota() const;

signals:
    /** Status and errors are UiText (Phase 54): english() for MCP job progress
     *  and the AI tools, display() for the tab. */
    void statusChanged(const UiText &text);
    void progressChanged(int percent);
    /** \a seed is -1 from the Space (it takes none), the seed used on this PC. */
    void finished(const QList<QByteArray> &variants, qint64 elapsedMs, qint64 seed);
    void failed(const UiText &error);
    /** A cancelled run on this PC has left the worker thread and none
     *  followed it: isStopping() is false again. */
    void stoppingFinished();

private:
    /** The prompt file for a request (compose: the seed; continue: the prompt
     *  with join notes) and the state the conversion needs; false = failed(). */
    bool prepare(const MidiComposerBackend::Request &request, QByteArray *input);
    void runSession(const MidiComposerBackend::Request &request);
    void startNative(const MidiComposerBackend::Request &request);
    void startInpaint(const MidiComposerBackend::Request &request, const QString &folder,
                      const OrpheusGenerator::Settings &settings);
    void generate(const MidiComposerBackend::Request &request, const QString &promptPath);
    void onQueueMessage(const QJsonObject &msg);
    /** The Space's files, fetched together (each tried again after a failure
     *  in passing); the run ends with those that arrived. */
    void downloadAll(const QList<QUrl> &urls);
    /** \a note (optional): said in the status line once the run is done -
     *  e.g. how many of the Space's files could not be downloaded. */
    void convertAndFinish(const QList<QByteArray> &raw, const UiText &note = UiText());
    void fail(const UiText &error, bool quota = false);

    GradioClient *_client = nullptr;
    Schema _schema;
    bool _running = false;
    bool _failedForQuota = false; ///< failureIsQuota()
    QString _session;
    QElapsedTimer _timer;
    bool _compose = false;
    OrpheusConvert::Seed _seed;       ///< compose
    OrpheusConvert::Song _sent;       ///< continue: what went to the Space (join notes included)
    OrpheusConvert::Song _original;   ///< continue: the job's prompt

    // native runs
    std::shared_ptr<OrpheusGenerator> _native;
    std::unique_ptr<OrtShared::Lane> _lane;  ///< the worker thread: one run at a time, never waited for
    int _generation = 0;
    qint64 _seedUsed = -1;            ///< reported with the result (-1 = the Space's run)
    QList<QList<int>> _lastPitches;   ///< inpainting: per variant, per chosen note
};

#endif // ORPHEUSBACKEND_H
