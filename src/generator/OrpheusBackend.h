#ifndef ORPHEUSBACKEND_H
#define ORPHEUSBACKEND_H

/*
 * Experimental MidiCreator (issue #16, playground): the Orpheus Music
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
 * MidiComposerBackend; top-k and the seed have no counterpart here.
 */

#include "MidiComposerBackend.h"
#include "OrpheusConvert.h"

#include <QElapsedTimer>
#include <QJsonArray>
#include <QJsonObject>
#include <QList>
#include <QObject>
#include <QString>
#include <QStringList>
#include <QUrl>

#include <functional>

class GradioClient;

class OrpheusBackend : public QObject {
    Q_OBJECT

public:
    static const char *const kUrl;
    static const char *const kSpaceId;
    static const char *const kModelPrefix; ///< "Orpheus " - our names for its models

    struct Schema {
        bool valid = false;
        QString error;
        QString apiPrefix;
        int fnSetModel = -1;   ///< "update_state_from_dropdown"
        int fnGenerate = -1;   ///< "generate_music_and_state"
        QStringList models;    ///< the Space's names ("Large Fine-Tuned Model", ...)
        QString defaultModel;
        int maxGenerateTokens = 1024;
        int maxPromptTokens = 6656;
    };

    explicit OrpheusBackend(QObject *parent = nullptr);

    void setRootUrl(const QUrl &root);
    void setToken(const QString &token);
    QString spaceId() const;

    const Schema &schema() const;
    void loadSchema(std::function<void(bool ok, const QString &error)> done);
    /** Starts one generation (10 variants). Emits finished() or failed(). */
    void start(const MidiComposerBackend::Request &request);
    void cancel();
    bool isRunning() const;

    // ---- pure helpers (unit-tested) ----------------------------------------
    /** True for our names of Orpheus' models ("Orpheus Large Fine-Tuned Model"). */
    static bool isOrpheusModel(const QString &model);
    /** Our names of the models the Space had when this was written. */
    static QStringList knownModels();
    /** The Space's name for one of ours ("Orpheus Large Base Model" -> "Large Base
     *  Model"); empty or unknown stays as it is. */
    static QString spaceModel(const QString &model);
    static Schema parseSchema(const QJsonObject &config);
    /** The 13-slot data array for generate_music_and_state. */
    static QJsonArray buildGenerateData(const QString &promptPath, int generateTokens, double temperature,
                                        double topP, const Schema &schema);
    /** Orpheus counts tokens (about 2.2 per note), the request counts events
     *  (notes): tokens for \a events, within the Space's limits. */
    static int tokensFor(int events, const Schema &schema);

signals:
    void statusChanged(const QString &text);
    void progressChanged(int percent);
    /** \a seed is always -1: the Space takes no seed. */
    void finished(const QList<QByteArray> &variants, qint64 elapsedMs, qint64 seed);
    void failed(const QString &error);

private:
    void runSession(const MidiComposerBackend::Request &request);
    void generate(const MidiComposerBackend::Request &request, const QString &promptPath);
    void onQueueMessage(const QJsonObject &msg);
    void downloadNext(QList<QUrl> urls, QList<QByteArray> raw);
    void convertAndFinish(const QList<QByteArray> &raw);
    void fail(const QString &error);

    GradioClient *_client = nullptr;
    Schema _schema;
    bool _running = false;
    QString _session;
    QElapsedTimer _timer;
    bool _compose = false;
    OrpheusConvert::Seed _seed;       ///< compose
    OrpheusConvert::Song _sent;       ///< continue: what went to the Space (join notes included)
    OrpheusConvert::Song _original;   ///< continue: the job's prompt
};

#endif // ORPHEUSBACKEND_H
