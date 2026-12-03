#include "TranscribeService.h"

#include "../UiTextJoin.h"

#include "AudioResample.h"
#include "BeatGrid.h"
#include "BeatTracker.h"
#include "GeneratorLog.h"
#include "MuScriptorGenerator.h"
#include "NativeDevice.h"
#include "NativeModels.h"
#include "OrtShared.h"

#include <QAudioBuffer>
#include <QAudioDecoder>
#include <QAudioFormat>
#include <QCoreApplication>
#include <QDeadlineTimer>
#include <QDir>
#include <QFileInfo>
#include <QMediaFormat>
#include <QThread>
#include <QUrl>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <functional>
#include <new>

namespace {

// what is audio by its name - not all of it is read by every installation (readableEndings())
const char *const kAudioEndings[] = {"wav", "mp3", "flac", "ogg", "oga", "opus", "m4a", "aac", "wma", "aiff", "aif"};

// A file's own figure for its length may be a poor estimate (a VBR MP3 without a length
// header can claim far more than it holds): only a claim of more than twice the limit is
// refused unread. The count of the decoded samples stays the decisive check.
constexpr int kClaimFactor = 2;

// The room made up front is capped: a claim that is far too long must not set aside
// memory for audio that never comes. Beyond this the buffer grows as the samples arrive.
constexpr qint64 kMaxReserveSeconds = 10 * 60;

} // namespace

TranscribeService *TranscribeService::instance() {
    static TranscribeService *service = new TranscribeService(QCoreApplication::instance());
    return service;
}

TranscribeService::TranscribeService(QObject *parent)
    : QObject(parent), _generator(std::make_shared<MuScriptorGenerator>()), _relay(new QObject, [](QObject *relay) {
          // the last reference may go on the worker thread
          if (relay->thread() == QThread::currentThread()) delete relay;
          else relay->deleteLater();
      }) {}

TranscribeService::~TranscribeService() {
    if (_cancel) _cancel->store(true);
    if (_stop) _stop->request();
    waitForWorker();
}

void TranscribeService::waitForWorker() {
    // Bounded, as the generator backends do it: the stop request ends a model run in
    // flight, but a model that is still being loaded cannot be stopped, and the editor
    // must not hang at quit for it. A worker that takes longer ends on its own and
    // reports to nobody - it posts through the relay, and the owner is looked up there.
    if (_worker) _worker->wait(QDeadlineTimer(qint64(OrtShared::kShutdownWaitMs)));
}

QStringList TranscribeService::endingsFor(const QList<int> &decodableFormats) {
    const auto names = [&decodableFormats](QMediaFormat::FileFormat format) {
        return decodableFormats.contains(int(format));
    };
    // A backend with decoders of its own (FFmpeg) names WAV. The one that only hands a
    // file to the codecs of Windows names neither WAV nor Ogg - and reads no Ogg, no
    // Opus and no AIFF unless the user installed codecs for them.
    const bool ownDecoders = names(QMediaFormat::Wave);
    // uncompressed audio: every backend reads it, whether it names it or not
    QStringList endings{QStringLiteral("wav")};
    // (a backend with its own decoders lists the formats it can also write, and reads
    // MP3 without being able to write it)
    if (names(QMediaFormat::MP3) || ownDecoders) endings << QStringLiteral("mp3");
    if (names(QMediaFormat::FLAC)) endings << QStringLiteral("flac");
    if (names(QMediaFormat::Ogg)) endings << QStringLiteral("ogg") << QStringLiteral("oga") << QStringLiteral("opus");
    if (names(QMediaFormat::Mpeg4Audio) || names(QMediaFormat::MPEG4)) endings << QStringLiteral("m4a");
    if (names(QMediaFormat::AAC)) endings << QStringLiteral("aac");
    if (names(QMediaFormat::WMA)) endings << QStringLiteral("wma");
    // AIFF has no entry in Qt's list of formats: it comes with a backend's own decoders
    if (ownDecoders) endings << QStringLiteral("aiff") << QStringLiteral("aif");
    return endings;
}

QStringList TranscribeService::readableEndings() {
    // asked once: the question brings Qt Multimedia's backend into the process
    static const QStringList endings = []() {
        QList<int> formats;
        const QList<QMediaFormat::FileFormat> decodable = QMediaFormat().supportedFileFormats(QMediaFormat::Decode);
        for (QMediaFormat::FileFormat format : decodable) formats << int(format);
        return endingsFor(formats);
    }();
    return endings;
}

QString TranscribeService::fileFilter() {
    QStringList patterns;
    for (const QString &ending : readableEndings()) patterns << QStringLiteral("*.") + ending;
    return tr("Audio files (%1);;All files (*)").arg(patterns.join(QLatin1Char(' ')));
}

bool TranscribeService::isAudioFile(const QString &path) {
    const QString ending = QFileInfo(path).suffix().toLower();
    for (const char *e : kAudioEndings)
        if (ending == QLatin1String(e)) return true;
    return false;
}

bool TranscribeService::isReadableAudioFile(const QString &path) {
    return readableEndings().contains(QFileInfo(path).suffix().toLower());
}

UiText TranscribeService::unreadableReason(const QString &path) {
    if (isReadableAudioFile(path)) return UiText();
    const QString ending = QFileInfo(path).suffix().toLower();
    const QString formats = readableEndings().join(QStringLiteral(", "));
    return ending.isEmpty() ? UiText::translate("TranscribeService", "The file's name does not say which audio format it is - this installation reads %1.")
                                  .arg(formats)
                            : UiText::translate("TranscribeService", ".%1 is not an audio format this installation reads - it reads %2.")
                                  .arg(ending)
                                  .arg(formats);
}

QString TranscribeService::toolPathError(const QString &path) {
    // Looked at as text, before anything asks the file system: a path on another machine
    // (\\server\share, //server/share) makes Windows log on there with the user's
    // account, and a device path (\\?\, \\.\) reaches past what a file path may name.
    // The caller is a language model, and what it was told to open may come from a
    // document or a server rather than from the user.
    const auto slash = [](QChar c) { return c == QLatin1Char('\\') || c == QLatin1Char('/'); };
    if (path.size() >= 2 && slash(path.at(0)) && slash(path.at(1)))
        return QStringLiteral("audioPath must be a file on a drive of this PC: network and device paths "
                              "(\\\\server\\share, \\\\?\\...) are not taken.");
    if (!QFileInfo(path).isAbsolute()) return QStringLiteral("audioPath must be an absolute path.");
    if (!isAudioFile(path))
        return QStringLiteral("audioPath must be an audio file (wav, mp3, flac ... - get_transcription_options "
                              "lists the formats this installation reads).");
    return QString();
}

bool TranscribeService::isTooLong(qint64 milliseconds) {
    return milliseconds / 1000 > qint64(kClaimFactor) * kMaxMinutes * 60;
}

size_t TranscribeService::samplesToReserve(qint64 milliseconds, int sampleRate) {
    if (milliseconds <= 0 || sampleRate <= 0) return 0;
    // the part of a second the figure leaves out and a second more: the last buffer may
    // run a little over
    const qint64 seconds = qMin(milliseconds / 1000 + 2, kMaxReserveSeconds);
    return size_t(seconds) * size_t(sampleRate);
}

bool TranscribeService::isUsableSampleRate(int hertz) {
    return hertz >= kMinSampleRate && hertz <= kMaxSampleRate;
}

void TranscribeService::appendMono(const void *data, qsizetype frames, int channels, int sampleFormat,
                                   std::vector<float> *mono) {
    if (!data || frames <= 0 || channels <= 0) return;
    const size_t at = mono->size();
    mono->resize(at + size_t(frames));
    float *out = mono->data() + at;
    const float scale = 1.0f / float(channels);
    switch (sampleFormat) {
    case QAudioFormat::UInt8: {
        const auto *p = static_cast<const quint8 *>(data);
        for (qsizetype i = 0; i < frames; ++i) {
            float sum = 0.0f;
            for (int c = 0; c < channels; ++c) sum += (float(*p++) - 128.0f) / 128.0f;
            out[i] = sum * scale;
        }
        break;
    }
    case QAudioFormat::Int16: {
        const auto *p = static_cast<const qint16 *>(data);
        for (qsizetype i = 0; i < frames; ++i) {
            float sum = 0.0f;
            for (int c = 0; c < channels; ++c) sum += float(*p++) / 32768.0f;
            out[i] = sum * scale;
        }
        break;
    }
    case QAudioFormat::Int32: {
        const auto *p = static_cast<const qint32 *>(data);
        for (qsizetype i = 0; i < frames; ++i) {
            float sum = 0.0f;
            for (int c = 0; c < channels; ++c) sum += float(double(*p++) / 2147483648.0);
            out[i] = sum * scale;
        }
        break;
    }
    case QAudioFormat::Float: {
        // A damaged float file can hold NaN or infinite samples. The resampler would
        // spread one over its neighbours and the model would read a whole chunk of
        // not-a-number: such a sample is silence instead.
        const auto *p = static_cast<const float *>(data);
        for (qsizetype i = 0; i < frames; ++i) {
            float sum = 0.0f;
            for (int c = 0; c < channels; ++c) {
                const float v = *p++;
                if (std::isfinite(v)) sum += v;
            }
            out[i] = std::isfinite(sum) ? sum * scale : 0.0f;
        }
        break;
    }
    default:
        mono->resize(at);
        break;
    }
}

bool TranscribeService::start(const Request &request, UiText *error) {
    if (_busy) {
        *error = UiText::translate("TranscribeService", "A transcription is already running.");
        return false;
    }
    const UiText blocked = _blocker ? _blocker() : UiText();
    if (!blocked.isEmpty()) {
        *error = blocked;
        return false;
    }
    if (!MuScriptorGenerator::available()) {
        *error = UiText::translate("TranscribeService", "This build has no ONNX Runtime - transcription is not available.");
        return false;
    }
    const QString modelFolder = !request.modelFolder.isEmpty()                  ? request.modelFolder
                                : NativeModels::isTranscriberName(request.model) ? NativeModels::folderFor(request.model)
                                                                                 : QString();
    if (!MuScriptorGenerator::isModelFolder(modelFolder)) {
        *error = UiText::translate("TranscribeService", "No transcription model is installed - add a folder with a MuScriptor export with \"Models...\".");
        return false;
    }
    const QFileInfo file(request.audioPath);
    if (!file.isFile()) {
        *error = UiText::translate("TranscribeService", "The file \"%1\" does not exist.").arg(request.audioPath);
        return false;
    }
    if (isWindingDown()) {
        // no waiting on this (the window's) thread: loading a model cannot be interrupted
        *error = UiText::translate("TranscribeService", "The cancelled transcription is still finishing its last step - try again in a moment.");
        return false;
    }
    if (_beforeStart) {
        _beforeStart();
    }

    _busy = true;
    _decoding = true;
    ++_generation;
    _request = request;
    _request.modelFolder = modelFolder;
    _mono.clear();
    _sampleRate = 0;
    _durationMs = 0;
    _readShown = -1;
    _timer.start();
    _cancel = std::make_shared<std::atomic<bool>>(false);
    _stop = std::make_shared<OrtShared::Interrupt>();

    releaseDecoder();
    _decoder = new QAudioDecoder(this);
    if (!_decoder->isSupported()) {
        // without a decoder backend start() would do nothing and no signal would ever come
        releaseDecoder();
        _busy = false;
        _decoding = false;
        *error = UiText::translate("TranscribeService", "Qt Multimedia has no audio decoder in this installation.");
        return false;
    }
    connect(_decoder, &QAudioDecoder::bufferReady, this, &TranscribeService::onBufferReady);
    connect(_decoder, &QAudioDecoder::durationChanged, this, &TranscribeService::onDurationKnown);
    connect(_decoder, &QAudioDecoder::finished, this, &TranscribeService::onDecoded);
    connect(_decoder, QOverload<QAudioDecoder::Error>::of(&QAudioDecoder::error), this,
            [this](QAudioDecoder::Error) {
                if (!_decoding) return;
                const QString why = _decoder->errorString();
                UiText text = UiText::translate("TranscribeService", "The audio file could not be read: %1").arg(why);
                // Qt's FFmpeg decoder gives up on a file with a cover picture it has no
                // decoder for (an MP3 or FLAC with album art)
                if (why.contains(QLatin1String("create codec"), Qt::CaseInsensitive)) {
                    text = UiTextJoin::lines(text, UiText::translate("TranscribeService", "A cover picture inside the file can be the reason: save the recording without "
                                 "it, or convert it to WAV."));
                }
                // a format this installation has no decoder for: say which ones it has
                text = UiTextJoin::lines(text, unreadableReason(_request.audioPath));
                fail(text);
            });
    // the format and the size, not the name: the log may be attached to a report
    qCInfo(generatorLog).noquote() << "transcribe:" << (request.listenOnly ? "listening for a comparison" : "job started")
                                   << "- model" << QFileInfo(modelFolder).fileName() << "- a" << file.suffix().toLower()
                                   << "file of" << file.size() << "bytes, readings" << request.readings
                                   << (request.instruments.isEmpty() ? QStringLiteral("free")
                                                                     : QStringLiteral("limited to %1 instrument(s)")
                                                                           .arg(request.instruments.size()));
    emit started();
    emit statusChanged(UiText::translate("TranscribeService", "Reading %1...").arg(file.fileName()));
    emit progressChanged(0);
    // The decoder opens the file from the event loop: an unreadable file reports
    // its error at once, and callers answer "started" before they hear how a job
    // ended - so no failure may arrive inside this call. A cancel in between
    // moves the generation on, and the decoder is not started at all.
    const int generation = _generation;
    const QString source = file.absoluteFilePath();
    QMetaObject::invokeMethod(this, [this, generation, source]() {
        if (generation != _generation || !_decoding || !_decoder) return;
        _decoder->setSource(QUrl::fromLocalFile(source));
        _decoder->start();
    }, Qt::QueuedConnection);
    return true;
}

void TranscribeService::releaseDecoder() {
    if (!_decoder) return;
    // a late signal of this decoder must not reach the next job
    _decoder->disconnect(this);
    // Stopped and deleted from the event loop, never from inside one of its own
    // signals: Qt's FFmpeg decoder reports some errors from inside start() (an MP3
    // with a cover picture: "Cannot create codec"), and stopping it there deletes
    // what start() is still working on - the editor crashed. Deleting it also lets
    // go of the recording's file.
    QAudioDecoder *old = _decoder;
    _decoder = nullptr;
    QMetaObject::invokeMethod(old, [old]() {
        old->stop();
        old->deleteLater();
    }, Qt::QueuedConnection);
}

bool TranscribeService::isWindingDown() const {
    // A worker whose result has been delivered only frees its memory (the model was
    // unloaded before): a job started in answer to that result must not be refused.
    return !_busy && _worker && _worker->isRunning() && !_workerReported;
}

void TranscribeService::onDurationKnown(qint64 milliseconds) {
    if (!_decoding || milliseconds <= 0) return;
    _durationMs = milliseconds;
    // a recording that is clearly too long is refused now - not after an hour of it was decoded
    if (isTooLong(milliseconds)) {
        fail(UiText::translate("TranscribeService", "The recording is longer than %n minute(s).", nullptr, kMaxMinutes));
        return;
    }
    // Room up front (up to ten minutes): a buffer that grows as the samples come is copied
    // again and again, and for a moment the old and the new one both exist. Beyond the
    // room (or with a figure that is wrong) it grows as before.
    const size_t wanted = samplesToReserve(_durationMs, _sampleRate);
    if (wanted > _mono.capacity()) {
        try {
            _mono.reserve(wanted);
        } catch (const std::bad_alloc &) {
        }
    }
}

void TranscribeService::onBufferReady() {
    if (!_decoding || !_decoder) return;
    try {
        while (_decoder->bufferAvailable()) {
            const QAudioBuffer buffer = _decoder->read();
            if (!buffer.isValid()) continue;
            const QAudioFormat format = buffer.format();
            if (_sampleRate == 0) {
                _sampleRate = format.sampleRate();
                if (_sampleRate > 0 && !isUsableSampleRate(_sampleRate)) {
                    fail(UiText::translate("TranscribeService", "The recording's sample rate of %1 Hz is not one a recording has (%2 to %3 Hz) - the "
                            "file may be damaged.")
                             .arg(_sampleRate)
                             .arg(kMinSampleRate)
                             .arg(kMaxSampleRate));
                    return;
                }
                // the sample rate was the missing half of the room to make (and a decoder
                // may know the length without having said so)
                onDurationKnown(_durationMs > 0 ? _durationMs : _decoder->duration());
                if (!_decoding || !_decoder) return;   // refused as too long
            }
            if (format.sampleRate() != _sampleRate) continue;
            appendMono(buffer.constData<void>(), buffer.frameCount(), format.channelCount(),
                       int(format.sampleFormat()), &_mono);
        }
    } catch (const std::bad_alloc &) {
        fail(UiText::translate("TranscribeService", "Not enough memory for this recording."));
        return;
    }
    if (_sampleRate > 0 && _mono.size() / size_t(_sampleRate) > size_t(kMaxMinutes) * 60) {
        fail(UiText::translate("TranscribeService", "The recording is longer than %n minute(s).", nullptr, kMaxMinutes));
        return;
    }
    // how far the reading is, in steps that do not flood the status line
    if (_sampleRate > 0 && _durationMs > 0) {
        const qint64 readMs = qint64(_mono.size()) * 1000 / _sampleRate;
        const int percent = int(qBound(qint64(0), qint64(readMs * 100 / _durationMs), qint64(99))) / 5 * 5;
        if (percent != _readShown) {
            _readShown = percent;
            if (percent > 0) {
                // (both at once: a file name may hold a "%2" of its own)
                emit statusChanged(UiText::translate("TranscribeService", "Reading %1... %2 %")
                                       .arg(QFileInfo(_request.audioPath).fileName())
                                       .arg(percent));
            }
        }
    }
}

QStringList TranscribeService::foundInstruments(const Result &result) {
    if (!result.request.instruments.isEmpty()) return {};
    if (!result.instrumentsFound.isEmpty()) return result.instrumentsFound;
    QStringList ids;
    for (const TranscribeMidi::Track &t : result.tracks) {
        // the shared track holds several instruments: every one of them played
        const QList<int> programs = t.programs.isEmpty() ? QList<int>{t.program} : t.programs;
        for (int program : programs) {
            const QString id = MuScriptorTokens::instrumentIdForProgram(program, t.drums);
            if (!id.isEmpty() && !ids.contains(id)) ids << id;
        }
    }
    return ids;
}

void TranscribeService::setResultDocument(QObject *document) {
    if (_resultDocument.data() == document) return;
    if (_resultDocument)
        disconnect(_resultDocument.data(), &QObject::destroyed, this, &TranscribeService::resultDocumentChanged);
    _resultDocument = document;
    // Its tab closed: whoever follows the document hears it then, not at its next click.
    // (Queued: the document is still being torn down when it says so.)
    if (document)
        connect(document, &QObject::destroyed, this, &TranscribeService::resultDocumentChanged, Qt::QueuedConnection);
    emit resultDocumentChanged();
}

int TranscribeService::unsureNotes(const Result &result) {
    if (result.mergedReadings <= 1 || !result.request.markUnsure) return 0;
    int unsure = 0;
    for (int v = 1; v < result.mergedReadings; ++v) unsure += result.notesByVotes.value(v - 1);
    return unsure;
}

int TranscribeService::agreementFor(int readings, int wanted) {
    readings = qBound(1, readings, kMaxReadings);
    if (wanted >= 1 && wanted <= readings) return wanted;
    return readings >= 3 ? 2 : 1;
}

QList<QList<MuScriptorTokens::Note>> TranscribeService::votingReadings(
    const QList<QList<MuScriptorTokens::Note>> &limited, const QList<MuScriptorTokens::Note> &scout,
    const QStringList &found, int readings) {
    if (found.isEmpty() || readings < 3) return limited;
    // The scout heard freely, the others could only write what it found: a note of
    // another instrument (or a drum hit when no drums were found) has nobody to
    // agree with and would stay on the scout's word alone wherever one vote is
    // enough. It votes with what the others could have written too.
    QList<QList<MuScriptorTokens::Note>> voting = limited;
    voting << MuScriptorTokens::onlyInstruments(scout, found);
    return voting;
}

int TranscribeService::drumAgreementFor(int readings, int wanted) {
    readings = qBound(1, readings, kMaxReadings);
    return wanted >= 1 && wanted <= readings ? wanted : 1;
}

double TranscribeService::readingShift(int index, int readings) {
    if (readings <= 1 || index <= 0) return 0.0;
    return MuScriptorTokens::kChunkSeconds * double(index % readings) / double(readings);
}

BeatGrid::Options TranscribeService::gridOptionsFor(const Request &request) {
    BeatGrid::Options options;
    options.tempoMap = request.tempoMap;
    options.quantize = request.quantize;
    options.strength = qBound(0.0, request.quantizeStrength, 1.0);
    if (request.beatsPerBar > 0) options.beatsPerBar = request.beatsPerBar;
    // the grid halves and doubles by powers of two; one step either way is what a tracker
    // gets wrong
    if (request.beatScale == 0.5 || request.beatScale == 2.0) options.beatScale = request.beatScale;
    options.barShift = qBound(-BeatGrid::kMaxBarShift, request.barShift, BeatGrid::kMaxBarShift);
    return options;
}

QString TranscribeService::barShiftSummary(const std::vector<BeatGrid::BarShift> &shifts) {
    if (shifts.empty()) return QString();
    // a tracker that lost the bars altogether would fill the panel: the first ones by
    // name, the rest as a number
    constexpr int kListed = 20;
    QStringList bars;
    for (const BeatGrid::BarShift &shift : shifts) {
        if (bars.size() >= kListed) break;
        const int seconds = int(shift.seconds + 0.5);
        bars << tr("bar %1 (at %2:%3) in %4/4")
                    .arg(shift.bar)
                    .arg(seconds / 60)
                    .arg(seconds % 60, 2, 10, QLatin1Char('0'))
                    .arg(shift.beats);
    }
    QString list = bars.join(QStringLiteral(", "));
    const int more = int(shifts.size()) - int(bars.size());
    if (more > 0) list = tr("%1 and %n more", "bars in a list: the listed ones, how many are not listed", more).arg(list);
    return tr("%n bar(s) got another length, because the downbeats moved to another beat of the bar there and the "
              "bar lines follow them: %1.", nullptr, int(shifts.size())).arg(list);
}

bool TranscribeService::hasEvidenceFor(const QString &audioPath, const QString &model, int readings) const {
    if (_evidence.readings.isEmpty() || int(_evidence.readings.size()) < readings) return false;
    if (model.isEmpty()) return sameRecording(_evidence, audioPath, QString());
    return NativeModels::isTranscriberName(model) && sameRecording(_evidence, audioPath, NativeModels::folderFor(model));
}

bool TranscribeService::sameRecording(const Evidence &evidence, const QString &audioPath, const QString &modelFolder) {
    if (evidence.readings.isEmpty()) return false;
    const QFileInfo file(audioPath);
    if (!file.isFile() || QFileInfo(evidence.audioPath) != file) return false;
    if (file.size() != evidence.size || file.lastModified() != evidence.modified) return false;
    // (empty: whichever model made them)
    return modelFolder.isEmpty() || QDir(modelFolder).absolutePath() == QDir(evidence.modelFolder).absolutePath();
}

QList<int> TranscribeService::reusableReadings(const Evidence &previous, int readings) {
    readings = qBound(1, readings, kMaxReadings);
    QList<int> reuse(readings, -1);
    QList<bool> taken(previous.readings.size(), false);
    for (int k = 0; k < readings; ++k) {
        const double shift = readingShift(k, readings);
        for (int i = 0; i < previous.readings.size(); ++i) {
            // a reading of unknown shift, or limited to a list, is not what this one would be
            if (taken[i] || i >= previous.shifts.size() || !previous.limits.value(i).isEmpty()) continue;
            if (std::abs(previous.shifts.at(i) - shift) > 1e-6) continue;
            reuse[k] = i;
            taken[i] = true;
            break;
        }
    }
    return reuse;
}

QList<int> TranscribeService::readingsToCompare(const Evidence &evidence, int wanted) {
    QList<int> free, limited;
    for (int i = 0; i < evidence.readings.size(); ++i)
        (evidence.limits.value(i).isEmpty() ? free : limited) << i;
    QList<int> picked = free + limited;
    if (wanted >= 0 && picked.size() > wanted) picked = picked.mid(0, wanted);
    return picked;
}

void TranscribeService::fail(const UiText &error) {
    if (!_busy) return;
    _busy = false;
    _decoding = false;
    ++_generation;
    if (_cancel) _cancel->store(true);
    if (_stop) _stop->request();
    releaseDecoder();
    _mono.clear();
    _mono.shrink_to_fit();
    qCWarning(generatorLog).noquote() << "transcribe: failed -" << error.english();
    emit failed(error);
}

void TranscribeService::cancel() {
    if (!_busy) return;
    _busy = false;
    _decoding = false;
    ++_generation;  // a late result is dropped
    if (_cancel) _cancel->store(true);
    // ends the model run that is in flight; nothing here waits for the worker
    if (_stop) _stop->request();
    releaseDecoder();
    _mono.clear();
    _mono.shrink_to_fit();
    qCInfo(generatorLog) << "transcribe: cancelled";
    emit cancelled();
}

void TranscribeService::onDecoded() {
    if (!_decoding) return;
    _decoding = false;
    releaseDecoder();
    if (_mono.empty() || _sampleRate <= 0) {
        _busy = false;
        const UiText text = UiTextJoin::lines(
            UiText::translate("TranscribeService", "The file holds no audio that could be read."),
            unreadableReason(_request.audioPath));
        qCWarning(generatorLog).noquote() << "transcribe: no audio decoded -" << text.english();
        emit failed(text);
        return;
    }

    const int generation = _generation;
    Request request = _request;
    if (request.tempo == Request::Tempo::Detect && request.beatFolder.isEmpty())
        request.beatFolder = NativeModels::beatTrackerFolder();
    const QString folder = QDir(request.modelFolder).absolutePath();
    const bool gpu = NativeDevice::preferred() == NativeDevice::Device::Cuda;
    const int sampleRate = _sampleRate;
    // A comparison's listening: the readings this recording already has from this
    // model (a transcription's, an earlier comparison's) with the same cut are taken
    // as they are instead of being made again.
    const Evidence previous =
        request.listenOnly && sameRecording(_evidence, request.audioPath, folder) ? _evidence : Evidence();
    auto audio = std::make_shared<std::vector<float>>(std::move(_mono));
    _mono.clear();
    const std::shared_ptr<std::atomic<bool>> cancelFlag = _cancel;
    const std::shared_ptr<OrtShared::Interrupt> stop = _stop;
    const std::shared_ptr<MuScriptorGenerator> generator = _generator;
    // The room made from the file's own length figure may be more than arrived: these samples
    // live for the whole transcription, so they keep only what they hold. Without the memory
    // for the copy they stay as they are.
    if (audio->capacity() > audio->size()) {
        try {
            audio->shrink_to_fit();
        } catch (const std::bad_alloc &) {
        }
    }
    const double audioSeconds = double(audio->size()) / sampleRate;
    const UiText audioLength = UiText::translate("TranscribeService", "%1:%2 min")
                                   .arg(int(audioSeconds) / 60)
                                   .arg(QStringLiteral("%1").arg(int(audioSeconds) % 60, 2, 10, QLatin1Char('0')));
    emit statusChanged(UiText::translate("TranscribeService", "Preparing %1 of audio...").arg(audioLength));

    // The worker may outlive this service (the destructor waits only briefly), so it
    // touches nothing of it: results come back to this thread through queued calls on
    // the relay, run only while the service still exists (and dropped when stale).
    qCInfo(generatorLog).noquote() << "transcribe: audio decoded," << QString::number(audioSeconds, 'f', 1)
                                   << "s at" << sampleRate << "Hz; readings" << request.readings
                                   << (gpu ? "- graphics card asked for" : "- processor");
    const std::shared_ptr<QObject> relay = _relay;
    const QPointer<TranscribeService> owner(this);
    // `this` is captured for the calls handed to post() only: they run in this thread,
    // and only while `owner` still exists.
    QThread *worker = QThread::create([this, relay, owner, generation, request, folder, gpu, sampleRate, audio,
                                       cancelFlag, stop, generator, audioSeconds, audioLength, previous]() {
        const auto post = [relay, owner, generation](std::function<void()> f) {
            QMetaObject::invokeMethod(relay.get(), [owner, generation, f]() {
                if (owner && generation == owner->_generation) f();
            }, Qt::QueuedConnection);
        };
        QString error;   // the model's own words
        UiText failure;  // a sentence of this service
        Result result;
        Evidence evidence;
        evidence.audioPath = request.audioPath;
        evidence.size = QFileInfo(request.audioPath).size();
        evidence.modified = QFileInfo(request.audioPath).lastModified();
        evidence.modelFolder = folder;
        evidence.instruments = request.instruments;
        evidence.audioSeconds = audioSeconds;
        result.request = request;
        result.title = QFileInfo(request.audioPath).completeBaseName();
        result.audioSeconds = audioSeconds;

        bool ok = false;
        try {
        // to the model's sample rate - a recording that has it already is taken as it is
        int shown = 0;   // the share of this step the status last named (percent)
        std::vector<float> samples =
            sampleRate == MuScriptorGenerator::kSampleRate
                ? std::move(*audio)
                : AudioResample::resample(*audio, sampleRate, MuScriptorGenerator::kSampleRate, [&](double done) {
                      // an hour of audio takes its seconds: say how far it is, a tenth at a time
                      const int percent = qBound(0, int(done * 100.0), 99) / 10 * 10;
                      if (percent != shown) {
                          shown = percent;
                          const UiText text = UiText::translate("TranscribeService", "Preparing %1 of audio... %2 %").arg(audioLength).arg(percent);
                          post([this, text]() { emit statusChanged(text); });
                      }
                      return !cancelFlag->load();
                  });
        audio->clear();
        audio->shrink_to_fit();
        ok = !samples.empty() && !cancelFlag->load();

        // tempo and bars first (as the original does): the beat tracker on the same audio
        BeatGrid::Grid grid;
        bool haveGrid = false;
        const bool detect = request.tempo == Request::Tempo::Detect && !request.listenOnly;
        if (ok && detect) {
            if (!BeatTracker::isModelFolder(request.beatFolder)) {
                result.tempoNote = UiText::translate("TranscribeService", "No beat tracker is installed (download it with \"Models...\") - written at "
                                      "%1 BPM in the recording's own time.").arg(request.bpm, 'f', 1);
            } else {
                post([this]() {
                    emit statusChanged(UiText::translate("TranscribeService", "Finding the beat..."));
                    emit progressChanged(1);
                });
                QString why;
                BeatTracker tracker;
                tracker.setInterrupt(stop);   // a cancel ends the chunk the model is reading
                std::vector<double> beats, downbeats;
                bool found = false;
                const std::vector<float> forBeats = AudioResample::resample(
                    samples, MuScriptorGenerator::kSampleRate, BeatTracker::kSampleRate,
                    [&](double) { return !cancelFlag->load(); });
                if (!forBeats.empty() && tracker.load(request.beatFolder, &why, gpu)) {
                    found = tracker.track(forBeats, &beats, &downbeats, [&](double done) {
                        const int percent = 1 + int(done * 9.0);
                        post([this, percent]() { emit progressChanged(percent); });
                        return !cancelFlag->load();
                    }, &why) && BeatGrid::detect(beats, downbeats, &grid, &why);
                }
                if (found) {
                    // the meter: the original's strict rule, then the editor's softer one
                    const BeatGrid::Meter meter = BeatGrid::likelyMeter(grid.beats, downbeats);
                    result.meterAgreement = meter.agreement;
                    result.meterSure = grid.beatsPerBar > 0;
                    if (grid.beatsPerBar == 0 && meter.agreement >= BeatGrid::kLikelyMeterAgreement)
                        grid.beatsPerBar = meter.beatsPerBar;
                }
                tracker.unload();
                ok = !cancelFlag->load();
                haveGrid = ok && found;
                if (ok && !found) {
                    result.tempoNote = UiText::translate("TranscribeService", "%1 Written at %2 BPM in the recording's own time.")
                                           .arg(why.isEmpty() ? UiText::translate("TranscribeService", "No beat was found.")
                                                              : UiText::verbatim(why))
                                           .arg(QString::number(request.bpm, 'f', 1));
                }
            }
        }
        const int base = detect ? 10 : 0;   // the share of the progress bar the beat tracker had
        if (!result.tempoNote.isEmpty()) qCInfo(generatorLog).noquote() << "transcribe: no beat grid -" << result.tempoNote.english();

        // once, or several times with the chunks cut elsewhere (silence in front)
        const int readings = qBound(1, request.readings, kMaxReadings);
        // a comparison's listening: the readings that exist already are not made again
        const QList<int> reuse = request.listenOnly ? reusableReadings(previous, readings) : QList<int>();
        const bool needsModel = !request.listenOnly || reuse.contains(-1);
        if (request.listenOnly && reuse.size() - reuse.count(-1) > 0)
            qCInfo(generatorLog) << "transcribe: reusing" << (reuse.size() - reuse.count(-1)) << "of" << readings
                                 << "readings of the same recording";
        if (ok && needsModel) {
            post([this]() { emit statusChanged(UiText::translate("TranscribeService", "Loading the model...")); });
            // the job's stop request: asked between the steps of loading, and it ends a
            // run of the model that is in flight
            generator->setInterrupt(stop);
            ok = generator->load(folder, &error, gpu) && !cancelFlag->load();
        }
        if (ok) {
            result.gpu = needsModel && generator->usesGpu();
            result.deviceNote = needsModel ? generator->deviceNote() : QString();
            if (needsModel) {
                qCInfo(generatorLog).noquote() << "transcribe: model" << QFileInfo(folder).fileName() << "runs on the"
                                               << (result.gpu ? "graphics card" : "processor");
                if (!result.deviceNote.isEmpty())
                    qCInfo(generatorLog).noquote() << "transcribe: device fallback -" << result.deviceNote;
            }
            const UiText where = result.gpu ? UiText::translate("TranscribeService", "on the graphics card") : UiText::translate("TranscribeService", "on the processor");
            // with two readings or more and no list given, the first one finds the instruments
            // and the others are limited to them
            bool scouting = readings >= 2 && request.findInstruments && request.instruments.isEmpty()
                            && !request.listenOnly;
            QStringList instruments = request.instruments;
            QList<MuScriptorTokens::Note> scoutNotes;
            MuScriptorGenerator::Result r;
            QList<QList<MuScriptorTokens::Note>> heard;
            QList<double> heardShifts;          // per reading in heard: its shift
            QList<QStringList> heardLimits;     // ... and the instruments it could write
            for (int k = 0; ok && k < readings; ++k) {
                const double shift = readingShift(k, readings);
                if (k < reuse.size() && reuse.at(k) >= 0) {
                    // made already, from the same samples the same way: the same notes
                    heard << previous.readings.at(reuse.at(k));
                    heardShifts << shift;
                    heardLimits << QStringList();
                    continue;
                }
                // the silence in front is the transcriber's to add: a copy of the recording
                // with it would be made for every reading
                const size_t lead = size_t(std::llround(shift * MuScriptorGenerator::kSampleRate));
                const MuScriptorGenerator::Result one = generator->transcribe(
                    samples, instruments,
                    [&](const MuScriptorGenerator::Progress &p) {
                        const double done = (k + (p.chunks > 0 ? double(p.chunk) / p.chunks : 0.0)) / readings;
                        const int percent = base + int(done * (100 - base));
                        const int secondsDone = qBound(0, int(p.chunk * 5 - shift), int(audioSeconds));
                        const UiText text = readings > 1
                            ? UiText::translate("TranscribeService", "Reading %1 of %2 - transcribing %3: %4 of %5 s, %n note(s)",
                                                nullptr, int(p.notes))
                                  .arg(k + 1)
                                  .arg(readings)
                                  .arg(where)
                                  .arg(secondsDone)
                                  .arg(int(audioSeconds))
                            : UiText::translate("TranscribeService", "Transcribing %1: %2 of %3 s, %n note(s)", nullptr, int(p.notes))
                                  .arg(where)
                                  .arg(secondsDone)
                                  .arg(int(audioSeconds));
                        post([this, percent, text]() {
                            emit progressChanged(percent);
                            emit statusChanged(text);
                        });
                        return !cancelFlag->load();
                    },
                    &error, lead);
                ok = error.isEmpty();
                if (!ok) break;
                const QList<MuScriptorTokens::Note> notes =
                    lead > 0 ? MuScriptorTokens::shiftedBack(one.notes, shift) : one.notes;
                r.tokens += one.tokens;
                if (k == 0) r.chunks = one.chunks;
                if (scouting && k == 0) {
                    instruments = MuScriptorTokens::foundInstruments(notes);
                    if (!instruments.isEmpty()) {
                        // its notes wait: of two readings the limited one alone is the result, of
                        // three or four the scout votes last (so a limited reading names the instrument)
                        result.instrumentsFound = instruments;
                        scoutNotes = notes;
                        // a reading that votes counts with the passages it could not finish
                        if (readings >= 3) r.unfinishedChunks = std::max(r.unfinishedChunks, one.unfinishedChunks);
                        r.invalidChunks = std::max(r.invalidChunks, one.invalidChunks);
                        continue;
                    }
                    scouting = false;   // nothing found to limit to: an ordinary reading
                }
                r.unfinishedChunks = std::max(r.unfinishedChunks, one.unfinishedChunks);
                r.invalidChunks = std::max(r.invalidChunks, one.invalidChunks);
                heard << notes;
                heardShifts << shift;
                heardLimits << instruments;   // what this reading was given to write
            }
            if (ok) {
                // scouting is still set only when the scout found something to limit to
                const QList<QList<MuScriptorTokens::Note>> voting =
                    votingReadings(heard, scoutNotes, scouting ? instruments : QStringList(), readings);
                const int merged = int(voting.size());
                const int need = agreementFor(merged, request.agreement);
                const int needDrums = drumAgreementFor(merged, request.agreement);
                r.notes = MuScriptorTokens::mergeReadings(voting, need, 0.05, needDrums);
                // what a later comparison can ask: every reading made, the scout's too - whole, as
                // it was heard, and last
                evidence.readings = heard;
                evidence.shifts = heardShifts;
                evidence.limits = heardLimits;
                if (scouting) {
                    // the scout: the first reading, free
                    evidence.readings << scoutNotes;
                    evidence.shifts << readingShift(0, readings);
                    evidence.limits << QStringList();
                }
                evidence.instruments = instruments;
                heard.clear();
                result.readings = readings;
                result.mergedReadings = merged;
                result.agreement = need;
                result.drumAgreement = needDrums;
            }
            if (ok && request.listenOnly) {
                bool any = false;
                for (const QList<MuScriptorTokens::Note> &one : evidence.readings) any = any || !one.isEmpty();
                if (!any) {
                    ok = false;
                    failure = UiText::translate("TranscribeService", "The model found no notes in this recording.");
                }
            } else if (ok) {
                TranscribeMidi::Options options;
                options.bpm = qBound(20.0, request.bpm, 400.0);
                options.title = result.title;
                options.readings = result.mergedReadings > 1 && request.markUnsure ? result.mergedReadings : 0;
                result.bpm = options.bpm;
                // what the report says is what the file holds: the written notes (snapping
                // can merge notes and reorder the instruments, and with them the channels)
                QList<int> votes;
                if (haveGrid) {
                    const BeatGrid::Options gridOptions = gridOptionsFor(request);
                    if (request.beatsPerBar > 0) {
                        result.meterAgreement = 0.0;
                        result.meterSure = true;
                    }
                    const TranscribeMidi::Timed timed = TranscribeMidi::layoutTimed(r.notes, &grid, gridOptions);
                    result.midi = TranscribeMidi::writeTimed(timed, options);
                    result.tracks = TranscribeMidi::layout(timed);
                    result.notes = int(timed.notes.size());
                    result.notesMergedBySnap = std::max(0, int(r.notes.size()) - result.notes);
                    for (const TranscribeMidi::TimedNote &n : timed.notes) votes << n.votes;
                    result.tempoDetected = true;
                    result.bpm = timed.grid.bpm;
                    result.beatsPerBar = timed.beatsPerBar;
                    result.steady = timed.grid.steady;
                    result.tempoChanges = int(timed.tempoChanges.size());
                    result.barOffset = timed.barOffset;
                    result.barShifts = timed.barShifts;
                    result.onsetDelay = timed.grid.onsetDelay;
                    result.subdivision = timed.grid.subdivision;
                    result.quantized = request.quantize && timed.grid.subdivision > 0;
                } else {
                    // A time signature asked for along with "detect" holds when no beat
                    // was found as well: the bars at the given tempo get that length.
                    // (Fixed takes none: its file is the recording's own time.)
                    const bool givenMeter = request.tempo == Request::Tempo::Detect && request.beatsPerBar > 0;
                    options.beatsPerBar = givenMeter ? request.beatsPerBar : 4;
                    result.beatsPerBar = options.beatsPerBar;
                    if (givenMeter) {
                        result.meterAgreement = 0.0;
                        result.meterSure = true;
                    }
                    result.midi = TranscribeMidi::write(r.notes, options);
                    result.tracks = TranscribeMidi::layout(r.notes);   // write() keeps every note, in order
                    result.notes = int(r.notes.size());
                    for (const MuScriptorTokens::Note &n : r.notes) votes << n.votes;
                }
                const int merged = result.mergedReadings;
                if (merged > 1) {
                    result.notesByVotes = QList<int>(merged, 0);
                    for (int v : votes)
                        if (v >= 1 && v <= merged) ++result.notesByVotes[v - 1];
                }
                result.tokens = r.tokens;
                result.chunks = r.chunks;
                result.unfinishedChunks = r.unfinishedChunks;
                result.invalidChunks = r.invalidChunks;
                if (r.notes.isEmpty()) {
                    ok = false;
                    failure = UiText::translate("TranscribeService", "The model found no notes in this recording.");
                }
            }
        }
        } catch (const std::bad_alloc &) {
            ok = false;
            failure = UiText::translate("TranscribeService", "Not enough memory for this recording.");
        } catch (const std::exception &e) {
            ok = false;
            failure = UiText::translate("TranscribeService", "The transcription failed: %1").arg(QString::fromLocal8Bit(e.what()));
        }
        // The model does not stay in memory (or on the graphics card) between jobs:
        // the composing models want the same room, and loading takes a few seconds.
        generator->unload();
        generator->setInterrupt(nullptr);   // the next job brings its own
        post([this, ok, error, failure, result, evidence]() {
            _busy = false;
            _workerReported = true;
            if (!ok) {
                const UiText why = !failure.isEmpty() ? failure
                                   : !error.isEmpty() ? UiText::verbatim(error)
                                                      : UiText::translate("TranscribeService", "The transcription failed.");
                qCWarning(generatorLog).noquote() << "transcribe: failed -" << why.english();
                emit failed(why);
                return;
            }
            _evidence = evidence;
            qCInfo(generatorLog).noquote() << "transcribe:" << (result.request.listenOnly ? "listened," : "finished,")
                                           << evidence.readings.size() << "reading(s),"
                                           << (result.request.listenOnly ? 0 : result.notes) << "notes written in"
                                           << QString::number(_timer.elapsed() / 1000.0, 'f', 1) << "s";
            if (result.request.listenOnly) {
                // the last transcription stays what "Open Again" opens
                emit progressChanged(100);
                emit listened();
                return;
            }
            _result = result;
            _result.elapsedSeconds = _timer.elapsed() / 1000.0;
            // the tab an older result was opened as is not this one's: whoever opens
            // this result (the tab, or the tool that started it) sets it again
            setResultDocument(nullptr);
            emit progressChanged(100);
            emit finished();
        });
    });
    connect(worker, &QThread::finished, worker, &QObject::deleteLater);
    _worker = worker;
    _workerReported = false;
    worker->start(QThread::LowPriority);
}
