#ifndef TRANSCRIBESERVICE_H
#define TRANSCRIBESERVICE_H

/*
 * Audio transcription: one job at a time - a
 * recording in, a MIDI file out.
 *
 *   1. the audio file is decoded (Qt Multimedia: wav, mp3, flac, ogg, m4a, ...)
 *      and mixed to one channel,
 *   2. a worker thread resamples it to 16 kHz the way the model's own loader
 *      does (AudioResample), loads the model and transcribes
 *      (MuScriptorGenerator),
 *      - once, or several times with the 5 s chunks cut at different places
 *      (Request::readings): the readings differ in what they miss and what
 *      they make up, and a note most of them have is far more often right,
 *   3. the notes become a MIDI file (TranscribeMidi) - with tempo, bars and a
 *      time signature found by the beat tracker (BeatTracker, BeatGrid), or in
 *      the recording's own time at one given tempo.
 *
 * The job runs on this PC only; nothing is uploaded. The panel names what else
 * must not run at the same time (setBlocker: the MidiCreator's generations -
 * both would want the same processor or graphics card).
 */

#include "TranscribeMidi.h"

#include <QByteArray>
#include <QDateTime>
#include <QElapsedTimer>
#include <QList>
#include <QObject>
#include <QPointer>
#include <QString>
#include <QStringList>

#include <atomic>
#include <functional>
#include <memory>
#include <vector>

class MuScriptorGenerator;
class QAudioBuffer;
class QAudioDecoder;
class QThread;

class TranscribeService : public QObject {
    Q_OBJECT

public:
    struct Request {
        QString source;            ///< who started it: empty = the Transcribe tab; else a tool's caller
        QString audioPath;
        QString model;             ///< a name of NativeModels::transcribers()
        QString modelFolder;       ///< instead of the model name: the export's folder (tests, tools)
        QStringList instruments;   ///< MuScriptorTokens ids; empty = the model decides
        /** Detect: tempo, bars and time signature from the beat tracker; when
         *  there is none installed or it finds no beat, the job goes on at
         *  \a bpm and the result says why. Fixed: \a bpm, nothing is moved. */
        enum class Tempo { Detect, Fixed };
        Tempo tempo = Tempo::Detect;
        double bpm = 120.0;        ///< the tempo of Fixed (and of a failed detection)
        int tempoMap = -1;         ///< Detect: 1 follow the beats, 0 one tempo, -1 follow them when they are not steady
        bool quantize = false;     ///< Detect: snap the notes onto the subdivision of the beat they sit on
        double quantizeStrength = 1.0;  ///< how far towards the grid: 1 = all the way, 0.5 = halfway
        int beatsPerBar = 0;       ///< Detect: > 0 = this many quarters in a bar instead of the detected meter
        QString beatFolder;        ///< instead of the installed beat tracker (tests, tools)
        /** 1 - kMaxReadings: how often the model reads the recording. Reading k
         *  of n has k * 5 / n seconds of silence in front, so its chunks cut the
         *  music elsewhere; the readings are merged (MuScriptorTokens::
         *  mergeReadings). Each reading takes as long as a transcription. */
        int readings = 1;
        /** How many readings must have a note for it to stay; 0 = agreementFor(). */
        int agreement = 0;
        /** Two readings or more and no instrument list: the first reading finds
         *  out which instruments play (MuScriptorTokens::foundInstruments) and
         *  the others are limited to them - the strongest single lever
         *  measured. With two readings the notes are the limited one's; with
         *  three or four the first reading votes along with the limited ones
         *  (measured better than leaving it out) - with its notes of the
         *  instruments it found, so nothing outside the list comes back. */
        bool findInstruments = true;
        /** Several readings: a note not all of them had is written quieter. */
        bool markUnsure = true;
        /** No MIDI file, no tempo: only the readings, kept as evidence() - what
         *  a document is compared with (TranscribeCheck). Ends with listened(). */
        bool listenOnly = false;
    };

    /** The readings of the recording heard last (by a transcription or a
     *  listenOnly job): each reading's notes at the recording's own time. */
    struct Evidence {
        QString audioPath;
        qint64 size = 0;           ///< of the file, and
        QDateTime modified;        ///< its date: another file under the same name is not this one
        QString modelFolder;
        QStringList instruments;   ///< the list the readings were limited to (empty = none)
        double audioSeconds = 0.0;
        QList<QList<MuScriptorTokens::Note>> readings;
    };

    struct Result {
        QByteArray midi;
        QString title;             ///< the recording's file name without its ending
        QList<TranscribeMidi::Track> tracks;
        int notes = 0;
        int tokens = 0;
        int chunks = 0;
        int unfinishedChunks = 0;
        double audioSeconds = 0.0;
        double elapsedSeconds = 0.0;
        bool gpu = false;
        QString deviceNote;        ///< why the graphics card was not used although asked for
        bool tempoDetected = false;
        double bpm = 120.0;        ///< the tempo written (the average one of a tempo map)
        int beatsPerBar = 0;       ///< 0 = no time signature could be told
        double meterAgreement = 0.0;  ///< share of the bars that have beatsPerBar beats (0 = given by hand or unknown)
        bool meterSure = true;     ///< false: beatsPerBar is the most common bar length, but under nine in ten bars
        bool steady = true;        ///< false: a tempo map follows the performance
        int tempoChanges = 1;
        double barOffset = 0.0;    ///< seconds the music starts later in the file than in the recording
        double onsetDelay = 0.0;   ///< seconds the notes were moved back onto the beats
        int subdivision = 0;       ///< steps per beat the notes sit on (0 = none found)
        bool quantized = false;
        QString tempoNote;         ///< why tempo and bars were not detected although asked for
        int readings = 1;          ///< how often the recording was read
        int mergedReadings = 1;    ///< the readings the notes come from (of two with a scout: the limited one alone)
        QStringList instrumentsFound;  ///< what the first reading found and the others were limited to
        int agreement = 1;         ///< readings that had to have a note
        int drumAgreement = 1;     ///< ... a drum hit
        QList<int> notesByVotes;   ///< several merged readings: [v - 1] = the notes v of them had (after the cut)
        Request request;
    };

    /** The longest recording taken (minutes). */
    static constexpr int kMaxMinutes = 60;
    static constexpr int kMaxReadings = 4;

    static TranscribeService *instance();
    ~TranscribeService() override;

    bool isBusy() const { return _busy; }
    /** A cancelled job's worker is still at its last step (a model that loads
     *  cannot be interrupted): nothing else should start on the device yet. */
    bool isWindingDown() const;
    /** Starts a job; false with \a error when it cannot (busy, no model, no file). */
    bool start(const Request &request, QString *error);
    void cancel();
    /** Asked before a start: a non-empty answer is the reason not to. */
    void setBlocker(std::function<QString()> blocker) { _blocker = std::move(blocker); }
    /** The last finished job (empty midi when there is none). */
    const Result &lastResult() const { return _result; }
    const Evidence &evidence() const { return _evidence; }
    /** The document the last result was opened as (the tab or a tool opens it);
     *  null when there is none or it was closed. */
    QObject *resultDocument() const { return _resultDocument.data(); }
    void setResultDocument(QObject *document) { _resultDocument = document; }
    /** The notes of a result with several readings that not every reading had
     *  are written quieter: this many, 0 when nothing was marked. */
    static int unsureNotes(const Result &result);
    /** evidence() is of this file as it is now, heard by this model (a name of
     *  NativeModels::transcribers(); empty = whichever), in at least
     *  \a readings readings? */
    bool hasEvidenceFor(const QString &audioPath, const QString &model, int readings) const;

    /** The file-dialog filter of the audio formats worth trying. */
    static QString fileFilter();
    /** True for a file name that looks like audio (drag and drop). */
    static bool isAudioFile(const QString &path);

    // ---- pure helpers (unit-tested) --------------------------------------------
    /** The readings that must have a note: \a wanted when it is 1..\a readings,
     *  else what measured best on real songs - two of three or four, and with
     *  two readings whatever either heard (asking both to agree loses more
     *  right notes than wrong ones). */
    static int agreementFor(int readings, int wanted);
    /** The same for drum hits: \a wanted when it is 1..\a readings, else one -
     *  a reading rarely makes a hit up and often misses one. */
    static int drumAgreementFor(int readings, int wanted);
    /** The readings the notes are voted from. \a limited: every reading but a
     *  scout's. \a found: what the scout found and the others were limited to
     *  (empty = there was no scout). Of three readings or more the scout votes
     *  too, last - with its notes of the found instruments only, so that no
     *  instrument outside the list can come back through it; of two readings
     *  the limited one alone is the result. */
    static QList<QList<MuScriptorTokens::Note>> votingReadings(const QList<QList<MuScriptorTokens::Note>> &limited,
                                                               const QList<MuScriptorTokens::Note> &scout,
                                                               const QStringList &found, int readings);
    /** Seconds of silence in front of reading \a index of \a readings: the
     *  chunk cuts spread evenly over the chunk length. */
    static double readingShift(int index, int readings);
    /** Interleaved samples of \a sampleFormat (QAudioFormat::SampleFormat as
     *  int: 1 = UInt8, 2 = Int16, 3 = Int32, 4 = Float) appended to \a mono as
     *  the mean of the channels, scaled to [-1, 1]. */
    static void appendMono(const void *data, qsizetype frames, int channels, int sampleFormat, std::vector<float> *mono);

signals:
    void started();
    void statusChanged(const QString &text);
    void progressChanged(int percent);
    void finished();
    /** A listenOnly job is done: evidence() is its recording's. */
    void listened();
    void failed(const QString &error);
    void cancelled();

private:
    explicit TranscribeService(QObject *parent = nullptr);
    void onBufferReady();
    void onDecoded();
    void fail(const QString &error);
    void releaseDecoder();
    void waitForWorker();

    QAudioDecoder *_decoder = nullptr;
    std::vector<float> _mono;      ///< the recording, one channel, at _sampleRate
    int _sampleRate = 0;
    bool _busy = false;
    bool _decoding = false;
    int _generation = 0;           ///< a late result of a cancelled job is dropped
    Request _request;
    Result _result;
    Evidence _evidence;
    QPointer<QObject> _resultDocument;
    QElapsedTimer _timer;
    QPointer<QThread> _worker;
    std::shared_ptr<std::atomic<bool>> _cancel;
    std::shared_ptr<MuScriptorGenerator> _generator;
    std::function<QString()> _blocker;
};

#endif // TRANSCRIBESERVICE_H
