#ifndef MIDICOMPOSERBACKEND_H
#define MIDICOMPOSERBACKEND_H

/*
 * MidiCreator (issue #16): the skytnt/midi-composer
 * Space (Gradio 5, ZeroGPU, Apache-2.0) as a generator backend.
 *
 * One generation is a short session (measured 2026-10-13, M0 probe):
 *   lambda   (prompt mode 0: compose from instruments/drums/tempo/meter/key)
 *   lambda_1 (prompt mode 1: continue an uploaded MIDI file)
 *   run         streams progress, keeps 8 generated sequences in the session
 *   finish_run  returns them as 8 MIDI files (prompt + continuation, 480 tpq,
 *               the prompt's tempo/meter/key and leading silence preserved)
 * remap_track_channel stays ON: the model was trained on remapped files (track
 * n plays channel n-1, drums on 9). With it OFF the continuation mixed up the
 * prompt's channels; with it ON every track stayed on its own channel, so the
 * splice maps the remapped channels back by track order (GeneratedSplice).
 *
 * The run handler takes 23 POSITIONAL inputs (3 of them session State, sent as
 * null). The Space can change them any time, so the schema is checked against
 * /config before every session; choices (models, instruments, drum kits,
 * meters, keys) are read from there too.
 *
 * After the GPU step nothing costs quota any more: finish_run and each file
 * download are tried again after a failure in passing, and a run whose files
 * arrive only in part ends with the variants that did (saying how many were
 * lost) instead of throwing the spent run away. A waking Space's 503 is
 * waited out by the client (GradioClient).
 */

#include <QElapsedTimer>
#include <QJsonArray>
#include <QJsonObject>
#include <QList>
#include <QObject>
#include <QString>
#include <QStringList>
#include <QUrl>

#include <functional>

#include "../UiText.h"

class GradioClient;

class MidiComposerBackend : public QObject {
    Q_OBJECT

public:
    static const char *const kDefaultUrl;
    static const char *const kSpaceId;

    /** Inpaint: new pitches for chosen notes of the prompt (a native Orpheus
     *  model only - OrpheusBackend). */
    enum class Mode { Compose, Continue, Inpaint };

    /** A note of the prompt file: its note-on tick (the file's ticks), channel, pitch. */
    struct NoteRef {
        int tick = 0;
        int channel = 0;
        int pitch = 0;
    };

    struct Request {
        Mode mode = Mode::Compose;
        QByteArray promptSmf;          ///< Continue / Inpaint: the prompt file
        QList<NoteRef> repitch;        ///< Inpaint: the notes that get new pitches
        QString model;                 ///< exact choice; empty = the Space's default
        QStringList instruments;       ///< Compose: exact choices, at most 15
        /** Compose: GM program numbers (0-127) instead of names - mapped to
         *  the Space's instrument list (GM order) once its schema is read. */
        QList<int> instrumentPrograms;
        QString drumKit = QStringLiteral("None");
        int bpm = 0;                   ///< Compose: 0 = auto
        QString timeSignature = QStringLiteral("auto");
        QString keySignature = QStringLiteral("auto");
        int promptEvents = 512;        ///< Continue: "use first n midi events"
        int generateEvents = 256;
        double temperature = 1.0;
        double topP = 0.95;
        int topK = 20;
        qint64 seed = -1;              ///< -1 = random
        bool allowControllers = false;
        /** Runs on this PC only (NativeBackend, OrpheusBackend with a native
         *  model; not re-pitching): every variant stops once it has passed
         *  this many quarter notes of new music - what the caller needs plus
         *  a margin it chooses - so generateEvents can be generous without
         *  costing time for music that is cut away. 0 = off: a variant writes
         *  until generateEvents (or its end), exactly as without the field.
         *  Counted from promptEndQuarters (continue; without it nothing
         *  stops), from the first pitched note a midi-composer compose run
         *  writes (its count-in left out, as SongPlan::entryTick does), from
         *  the seed's downbeat for an Orpheus compose run. A Space run cannot
         *  stop early and ignores it. */
        double stopAfterQuarters = 0.0;
        /** Continue: where the prompt ends and the new music begins, in
         *  quarter notes from the prompt file's start - its window can end
         *  bars after its last note. Below 0 = not given. Only read together
         *  with stopAfterQuarters. */
        double promptEndQuarters = -1.0;
    };

    struct Schema {
        bool valid = false;
        UiText error;
        QString apiPrefix;
        int fnCompose = -1;   ///< "lambda"
        int fnContinue = -1;  ///< "lambda_1"
        int fnRun = -1;       ///< "run"
        int fnFinish = -1;    ///< "finish_run"
        QStringList models;
        QString defaultModel;
        QStringList instruments;   ///< GM order: index = program number
        QStringList drumKits;
        QStringList timeSignatures;
        QStringList keySignatures;
        int maxPromptEvents = 512;
        int maxGenerateEvents = 1024;
        /** finish_run's outputs that are files, by position; empty = the
         *  server's /config does not list outputs (every file object counts). */
        QList<int> finishFiles;
        /** run's output that returns the seed (the seed slider); -1 = none. */
        int seedOutput = 2;
    };

    explicit MidiComposerBackend(QObject *parent = nullptr);

    void setRootUrl(const QUrl &root);
    QUrl rootUrl() const;
    void setToken(const QString &token);
    /** HF Space id for a status check, empty for a custom server. */
    QString spaceId() const;

    const Schema &schema() const;
    /** Fetches /config and validates the handlers' inputs and outputs - a
     *  lookup (the tabs' Check, filling their lists): it runs on a client of
     *  its own, so the end of a run does not drop it. An answer that arrives
     *  after setRootUrl() moved to another server is dropped (\a done is not
     *  called, as for a cancelled request). */
    void loadSchema(std::function<void(bool ok, const UiText &error)> done);
    /** Starts one generation (8 variants). Emits finished() or failed(). */
    void start(const Request &request);
    void cancel();
    bool isRunning() const;
    /** After failed(): the run ended on an exhausted GPU quota
     *  (GradioClient::failureIsQuota()) - what a widget decides its account
     *  hint on, never the wording of the error (Phase 54). */
    bool failureIsQuota() const;
    /** The client for lookups (the Space's status): not the runs' one, whose
     *  cancel() would drop a lookup in flight together with the run. */
    GradioClient *client() const;

    // ---- pure helpers (unit-tested) ----------------------------------------
    static Schema parseSchema(const QJsonObject &config);
    /** The 23-slot data array for "run". \a promptPath = uploaded prompt
     *  (Continue), ignored for Compose. */
    static QJsonArray buildRunData(const Request &request, const Schema &schema,
                                   const QString &promptPath);
    /** Progress 0-100 from one process_generating message's output.data
     *  (full array or sse_v3 diff form), or -1 when it carries none. */
    static int progressPercent(const QJsonArray &generatingData);
    /** Resolves instrumentPrograms to names and checks model, drum kit,
     *  meter and key against \a schema. Empty = fine; else a readable error
     *  that lists the accepted values. */
    static UiText resolveRequest(Request &request, const Schema &schema);
    /** "Bb" -> "B\u266D", "F#m" -> "F\u266Fm", "Eb major" -> "E\u266D" (the
     *  Space's spelling); empty -> "auto"; anything else unchanged. */
    static QString normalizeKey(const QString &key);
    /** The files finish_run answered with (\a data): its file outputs by
     *  \a schema, or every file object when the outputs are not listed. */
    static QList<QUrl> resultFiles(const QJsonArray &data, const Schema &schema, const QUrl &root,
                                   const QString &prefix);

signals:
    /** Status and errors are UiText (Phase 54): english() for MCP job progress
     *  and the AI tools, display() for the tab. */
    void statusChanged(const UiText &text);
    void progressChanged(int percent);
    /** \a seed = the seed the Space actually used (also for "random"), or
     *  -1 when it did not report one: same seed + same settings + same
     *  prompt = the same 8 variants. Fewer than 8 when some downloads failed
     *  even when tried again - the last status line says how many. */
    void finished(const QList<QByteArray> &variants, qint64 elapsedMs, qint64 seed);
    /** \a error's kind is Quota when the run ended on an exhausted GPU quota. */
    void failed(const UiText &error);

private:
    void runSession(const Request &request);
    void readSchema(GradioClient *client, std::function<void(bool ok, const UiText &error)> done);
    void fail(const UiText &error, bool quota = false);
    void onQueueMessage(const QJsonObject &msg);
    /** finish_run after the GPU step: asked again (\a attempt counts) when it
     *  fails in passing, then the files are downloaded. */
    void collectVariants(const QString &model, int attempt);
    /** The variants' files, fetched together; ends the run with those that
     *  arrived (failed() only when none did). */
    void downloadAll(const QList<QUrl> &urls);

    GradioClient *_client = nullptr;   ///< the runs
    GradioClient *_lookup = nullptr;   ///< loadSchema() and client(): lookups a run's end must not drop
    Schema _schema;
    bool _running = false;
    bool _failedForQuota = false; ///< failureIsQuota()
    QString _session;
    QElapsedTimer _timer;
    qint64 _seed = -1;
};

#endif // MIDICOMPOSERBACKEND_H
