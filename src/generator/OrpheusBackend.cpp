#include "OrpheusBackend.h"

#include "GeneratorLog.h"
#include "GradioClient.h"
#include "NativeDevice.h"
#include "NativeModels.h"
#include "OrpheusGenerator.h"
#include "OrpheusTokenizer.h"
#include "OrtShared.h"

#include <QCoreApplication>
#include <QDir>
#include <QJsonValue>
#include <QRandomGenerator>
#include <QSet>
#include <QThread>

#include <cstring>

#include "../UiTextJoin.h"

#include <algorithm>
#include <cmath>

const char *const OrpheusBackend::kUrl = "https://asigalov61-orpheus-music-transformer.hf.space";
const char *const OrpheusBackend::kSpaceId = "asigalov61/Orpheus-Music-Transformer";
const char *const OrpheusBackend::kModelPrefix = "Orpheus ";

namespace {

constexpr int kInputs = 13;
constexpr int kVariants = 10;        // NUM_OUT_BATCHES
constexpr int kPreviewTokens = 120;  // PREVIEW_LENGTH
constexpr double kTokensPerEvent = 2.2;  // measured: a note is two or three tokens
constexpr int kPromptEvents = 2000;      // the most a prompt holds (the Space's window of 6656 tokens)

QString typeOf(const QJsonObject &component) {
    return component.value(QStringLiteral("type")).toString();
}

QJsonObject propsOf(const QJsonObject &component) {
    return component.value(QStringLiteral("props")).toObject();
}

QStringList choicesOf(const QJsonObject &component) {
    QStringList out;
    for (const QJsonValue &c : propsOf(component).value(QStringLiteral("choices")).toArray()) {
        if (c.isArray()) {
            const QJsonArray pair = c.toArray();
            out.append(pair.size() > 1 ? pair.at(1).toVariant().toString() : pair.at(0).toVariant().toString());
        } else {
            out.append(c.toVariant().toString());
        }
    }
    return out;
}

// A slider's maximum from the server's /config. A value that is no whole
// number in int's range, or one below \a minimum (what is sent anyway), is
// not the Space's: the fallback stands in for it.
int maximumOf(const QJsonObject &component, int fallback, int minimum) {
    const QJsonValue v = propsOf(component).value(QStringLiteral("maximum"));
    const int m = v.isDouble() ? v.toInt(fallback) : fallback;
    return m >= minimum ? m : fallback;
}

// Names from the server's /config for an error text: a bounded piece of the
// list, never all of an oversized one.
QString listed(const QStringList &values) {
    QString text = values.join(QStringLiteral(", ")).simplified();
    if (text.size() > 500) {
        text.truncate(500);
        text += QStringLiteral("...");
    }
    return text;
}

} // namespace

OrpheusBackend::OrpheusBackend(QObject *parent)
    : QObject(parent), _client(new GradioClient(this)), _native(std::make_shared<OrpheusGenerator>()),
      _lane(std::make_unique<OrtShared::Lane>(this)) {
    _client->setRootUrl(QUrl(QString::fromLatin1(kUrl)));
    _lane->onStopped([this]() { emit stoppingFinished(); });
    // a run that waits for a waking Space says so; a lookup on the same
    // client (no run) must not write into another job's status line
    connect(_client, &GradioClient::retrying, this, [this](const UiText &text) {
        if (_running) {
            emit statusChanged(text);
        }
    });
}

OrpheusBackend::~OrpheusBackend() {
    cancel();
    // Quitting must not hang on a model that is still being loaded: a short
    // wait for a run that ends when asked, and a longer one is left to itself
    // (it holds its own model and reports to nobody).
    _lane->shutdown(OrtShared::kShutdownWaitMs);
}

void OrpheusBackend::releaseModel() {
    // a run holds its own reference: it keeps the model until it ends, then it goes
    _native = std::make_shared<OrpheusGenerator>();
}

bool OrpheusBackend::holdsModel() const {
    // a run on the worker thread writes to its generator: it is not looked at meanwhile
    if (_lane->isActive()) return true;
    return !_native->loadedFolder().isEmpty();
}

bool OrpheusBackend::isStopping() const {
    return _lane->isStopping();
}

bool OrpheusBackend::nativeAvailable() {
    return OrpheusGenerator::available();
}

void OrpheusBackend::setRootUrl(const QUrl &root) {
    _client->setRootUrl(root);
}

QUrl OrpheusBackend::rootUrl() const {
    return _client->rootUrl();
}

void OrpheusBackend::setToken(const QString &token) {
    _client->setToken(token);
}

QString OrpheusBackend::spaceId() const {
    return _client->rootUrl().host() == QUrl(QString::fromLatin1(kUrl)).host()
        ? QString::fromLatin1(kSpaceId) : QString();
}

const OrpheusBackend::Schema &OrpheusBackend::schema() const {
    return _schema;
}

bool OrpheusBackend::isRunning() const {
    return _running;
}

bool OrpheusBackend::isOrpheusModel(const QString &model) {
    if (NativeModels::isNativeName(model)) return NativeModels::isOrpheusName(model);
    return model.trimmed().startsWith(QLatin1String("Orpheus"), Qt::CaseInsensitive);
}

QStringList OrpheusBackend::knownModels() {
    return {QStringLiteral("Orpheus Medium Base Model"), QStringLiteral("Orpheus Large Base Model"),
            QStringLiteral("Orpheus Large Fine-Tuned Model")};
}

QString OrpheusBackend::spaceModel(const QString &model) {
    QString m = model.trimmed();
    if (m.startsWith(QLatin1String("Orpheus"), Qt::CaseInsensitive)) {
        m = m.mid(7).trimmed();
        if (m.startsWith(QLatin1Char('-')) || m.startsWith(QLatin1Char(':'))) {
            m = m.mid(1).trimmed();
        }
    }
    return m;
}

OrpheusBackend::Schema OrpheusBackend::parseSchema(const QJsonObject &config) {
    Schema s;
    s.apiPrefix = GradioClient::apiPrefixOf(config);
    s.fnSetModel = GradioClient::fnIndexOf(config, QStringLiteral("update_state_from_dropdown"));
    s.fnGenerate = GradioClient::fnIndexOf(config, QStringLiteral("generate_music_and_state"));
    if (s.fnSetModel < 0 || s.fnGenerate < 0) {
        s.error = UiText::translate("OrpheusBackend", "The Space does not offer the expected handlers (update_state_from_dropdown, "
                     "generate_music_and_state) - it may have changed.");
        return s;
    }
    const QList<QJsonObject> inputs = GradioClient::inputComponentsOf(config, s.fnGenerate);
    static const char *const expected[kInputs] = {"file", "dropdown", "slider", "slider", "slider",
                                                  "slider", "checkbox", "checkbox", "state", "state",
                                                  "state", "state", "checkbox"};
    if (inputs.size() != kInputs) {
        s.error = UiText::translate("OrpheusBackend", "generate_music_and_state takes %1 inputs, expected %2 - the Space has changed.")
                      .arg(inputs.size()).arg(kInputs);
        return s;
    }
    for (int i = 0; i < kInputs; ++i) {
        if (typeOf(inputs.at(i)) != QLatin1String(expected[i])) {
            // the type name is the server's text: a short piece of it is enough
            s.error = UiText::translate("OrpheusBackend", "Input %1 of generate_music_and_state is a %2, expected a %3 - the Space has changed.")
                          .arg(i).arg(typeOf(inputs.at(i)).simplified().left(40)).arg(QString::fromLatin1(expected[i]));
            return s;
        }
    }
    // The answer is read by position too: [State, State, State] and then per
    // batch (audio, plot, MIDI file). A Space that adds or moves an output
    // must be refused here, with this message - not end in ten audio files
    // that cannot be converted.
    bool outputsListed = false;
    s.fileOutputs = GradioClient::fileOutputsOf(config, s.fnGenerate, &outputsListed);
    if (outputsListed && s.fileOutputs.isEmpty()) {
        s.error = UiText::translate("OrpheusBackend", "generate_music_and_state returns no MIDI files - the Space has changed.");
        return s;
    }
    s.maxPromptTokens = maximumOf(inputs.at(2), 6656, 1);
    s.maxGenerateTokens = maximumOf(inputs.at(3), 1024, 16); // buildGenerateData() sends 16 at least
    const QList<QJsonObject> modelInputs = GradioClient::inputComponentsOf(config, s.fnSetModel);
    if (!modelInputs.isEmpty()) {
        s.models = choicesOf(modelInputs.first());
        s.defaultModel = propsOf(modelInputs.first()).value(QStringLiteral("value")).toString();
    }
    if (s.models.isEmpty()) {
        s.error = UiText::translate("OrpheusBackend", "The Space lists no models.");
        return s;
    }
    if (s.defaultModel.isEmpty()) {
        s.defaultModel = s.models.first();
    }
    s.valid = true;
    return s;
}

QJsonArray OrpheusBackend::buildGenerateData(const QString &promptPath, int generateTokens, double temperature,
                                             double topP, const Schema &schema) {
    QJsonObject file;
    file[QStringLiteral("path")] = promptPath;
    file[QStringLiteral("orig_name")] = QStringLiteral("prompt.mid");
    file[QStringLiteral("meta")] = QJsonObject{{QStringLiteral("_type"), QStringLiteral("gradio.FileData")}};
    QJsonArray data;
    data.append(file);                                                     // 0 input MIDI
    data.append(QJsonArray());                                             // 1 prime instruments (the MIDI wins)
    data.append(schema.maxPromptTokens);                                   // 2 prime tokens: all
    data.append(qBound(16, generateTokens, schema.maxGenerateTokens));     // 3 tokens to generate
    data.append(qBound(0.1, temperature, 1.0));                            // 4 temperature
    data.append(qBound(0.1, topP, 1.0));                                   // 5 top-p
    data.append(false);                                                    // 6 add drums (join notes instead)
    data.append(false);                                                    // 7 add outro
    data.append(QJsonValue::Null);                                         // 8 State
    data.append(QJsonValue::Null);                                         // 9 State
    data.append(QJsonValue::Null);                                         // 10 State
    data.append(QJsonValue::Null);                                         // 11 State (the model)
    data.append(false);                                                    // 12 legacy plot
    return data;
}

int OrpheusBackend::tokensFor(int events, const Schema &schema) {
    return tokensFor(events, schema.maxGenerateTokens);
}

int OrpheusBackend::tokensFor(int events, int maxTokens) {
    return qBound(64, int(std::lround(double(qMax(1, events)) * kTokensPerEvent)), qMax(64, maxTokens));
}

int OrpheusBackend::eventsFor(int tokens) {
    return qMax(1, int(std::floor(double(qMax(0, tokens)) / kTokensPerEvent)));
}

int OrpheusBackend::nativeWindow(bool onGpu) {
    return onGpu ? OrpheusGenerator::kGpuWindow : OrpheusGenerator::kWindow;
}

int OrpheusBackend::nativeMaxTokens(int window) {
    return qMax(64, kContextTokens - qBound(1, window, kContextTokens) - 1);
}

OrpheusBackend::Budget OrpheusBackend::budgetFor(bool native, bool onGpu, const Schema &schema, int promptEvents) {
    Budget b;
    if (!native) {
        b.promptEvents = kPromptEvents; // within the Space's prompt window in every case
        b.generateEvents = eventsFor(schema.maxGenerateTokens);
        return b;
    }
    // The generator keeps the last window - 1 tokens of the prompt, wherever
    // that falls - in the middle of a bar or a chord, and without a word. A
    // note costs three tokens at most (time, pitch, length): a prompt of a
    // third of the window always fits, so it is the bar-wise cut of the
    // prompt (which is reported) that shortens it. Some tokens stay free for
    // the join notes.
    const int window = nativeWindow(onGpu);
    b.promptEvents = qMin(kPromptEvents, window / 3 - 32);
    // what the prompt takes of the sequence, at three tokens a note and the join notes
    const int primeTokens = promptEvents < 0 ? window : qMin(window, promptEvents * 3 + 64);
    b.generateEvents = eventsFor(nativeMaxTokens(primeTokens));
    return b;
}

OrpheusBackend::Budget OrpheusBackend::budget(const QString &model, int promptEvents) {
    const bool native = NativeModels::isNativeName(model);
    return budgetFor(native, native && NativeDevice::preferred() == NativeDevice::Device::Cuda, Schema(),
                     promptEvents);
}

UiText OrpheusBackend::shortRunNote(int events, int maxTokens) {
    if (int(std::lround(double(qMax(1, events)) * kTokensPerEvent)) <= qMax(64, maxTokens)) {
        return UiText();
    }
    return UiText::translate("OrpheusBackend", "One run writes about %n note(s) at most - %1 were asked for, the rest is left out.",
                             nullptr, eventsFor(maxTokens))
        .arg(events);
}

int OrpheusBackend::stopSteps(const OrpheusConvert::Song &song, const OrpheusTokenizer::Tokenized &t, int primeTokens,
                              double fromTick, double quarters) {
    if (!(quarters > 0.0) || fromTick < 0.0 || !song.ok) {
        return 0;
    }
    // The model's time counts from the prompt's last chord: its last note's
    // note-on in the file, read on the file's own tempo map - not the
    // tokenizer's milliseconds, which may start elsewhere.
    qint64 lastTick = -1;
    for (int p = qMin(primeTokens, int(t.tokens.size())) - 1; p >= 0 && lastTick < 0; --p) {
        const int n = t.noteOfToken.value(p, -1);
        if (n < 0 || n >= t.notes.size()) {
            continue;
        }
        const int source = t.notes[n].source;
        if (source >= 0 && source < t.sources.size()) {
            lastTick = t.sources[source].tick;
        }
    }
    if (lastTick < 0) {
        return 0;
    }
    const double endMs = OrpheusConvert::msAt(song, fromTick + quarters * double(qMax(1, song.tpq)));
    const double ms = endMs - OrpheusConvert::msAt(song, double(lastTick));
    // up, never down: a variant stops after what is asked for, not just before it
    return qMax(1, int(std::ceil(ms / 16.0 - 1e-9)));
}

void OrpheusBackend::loadSchema(std::function<void(bool, const UiText &)> done) {
    _client->fetchConfig([this, done](bool ok, const QJsonObject &config, const UiText &error) {
        if (!ok) {
            done(false, UiText::translate("OrpheusBackend", "Could not read the Orpheus Space's configuration: %1").arg(error)
                            .withKind(error.kind(), error.httpStatus()));
            return;
        }
        _schema = parseSchema(config);
        if (_schema.valid) {
            _client->setApiPrefix(_schema.apiPrefix);
        }
        done(_schema.valid, _schema.error);
    });
}

void OrpheusBackend::start(const MidiComposerBackend::Request &request) {
    if (_running) {
        return;
    }
    _failedForQuota = false;
    if (NativeModels::isNativeName(request.model)) {
        startNative(request);
        return;
    }
    if (request.mode == MidiComposerBackend::Mode::Inpaint) {
        emit failed(UiText::translate("OrpheusBackend", "Re-pitching runs with a native Orpheus model only (MidiCreator > Models...: "
                       "download one).").withKind(UiErrorKind::Other));
        return;
    }
    _seedUsed = -1;
    _running = true;
    _timer.start();
    emit progressChanged(-1);
    emit statusChanged(UiText::translate("OrpheusBackend", "Reading the Orpheus Space's configuration..."));
    loadSchema([this, request](bool ok, const UiText &error) {
        if (!_running) {
            return;
        }
        if (!ok) {
            fail(error, _client->failureIsQuota());
            return;
        }
        runSession(request);
    });
}

bool OrpheusBackend::prepare(const MidiComposerBackend::Request &request, QByteArray *input) {
    _compose = request.mode == MidiComposerBackend::Mode::Compose;
    if (_compose) {
        const bool drums = !request.drumKit.isEmpty() && request.drumKit != QLatin1String("None");
        // the Space marks the prompt's end by its last pitched note: drums
        // alone make it fail
        if (request.instrumentPrograms.isEmpty()) {
            fail(UiText::translate("OrpheusBackend", "Orpheus composes from instruments: choose at least one pitched instrument "
                    "(drums alone are not enough)."));
            return false;
        }
        const QString meter = request.timeSignature;
        const int numerator = meter.contains(QLatin1Char('/')) ? meter.section(QLatin1Char('/'), 0, 0).toInt() : 4;
        const int denominator = meter.contains(QLatin1Char('/')) ? meter.section(QLatin1Char('/'), 1, 1).toInt() : 4;
        _seed = OrpheusConvert::composeSeed(request.instrumentPrograms, drums, request.bpm, numerator, denominator,
                                            request.keySignature);
        *input = _seed.smf;
    } else {
        _original = OrpheusConvert::read(request.promptSmf);
        if (!_original.ok || _original.notes.isEmpty()) {
            fail(UiText::translate("OrpheusBackend", "There is no prompt material to continue."));
            return false;
        }
        *input = OrpheusConvert::withJoinNotes(request.promptSmf);
        _sent = OrpheusConvert::read(*input);
        const bool pitched = std::any_of(_sent.notes.cbegin(), _sent.notes.cend(), [](const OrpheusConvert::Note &n) {
            return n.program != OrpheusConvert::kDrums;
        });
        if (!pitched) {
            fail(UiText::translate("OrpheusBackend", "Orpheus continues from pitched instruments - the prompt has drums only. "
                    "Use midi-composer for it, or include an instrument."));
            return false;
        }
    }
    return true;
}

void OrpheusBackend::runSession(const MidiComposerBackend::Request &request) {
    const QString model = spaceModel(request.model);
    if (!model.isEmpty() && !_schema.models.contains(model)) {
        QStringList ours;
        for (const QString &m : _schema.models) {
            ours << QStringLiteral("Orpheus ") + m;
        }
        fail(UiText::translate("OrpheusBackend", "Unknown Orpheus model \"%1\". Models: %2.").arg(request.model).arg(listed(ours)));
        return;
    }
    _session = GradioClient::newSessionHash();
    QByteArray input;
    if (!prepare(request, &input)) {
        return;
    }

    auto uploadAndGenerate = [this, request, input]() {
        emit statusChanged(UiText::translate("OrpheusBackend", "Uploading the prompt..."));
        _client->upload(input, QStringLiteral("prompt.mid"),
                        [this, request](bool ok, const QString &path, const UiText &error) {
                            if (!_running) {
                                return;
                            }
                            if (!ok) {
                                fail(UiText::translate("OrpheusBackend", "Upload failed: %1").arg(error)
                                         .withKind(error.kind(), error.httpStatus()),
                                     _client->failureIsQuota());
                                return;
                            }
                            generate(request, path);
                        });
    };
    if (model.isEmpty() || model == _schema.defaultModel) {
        uploadAndGenerate();
        return;
    }
    emit statusChanged(UiText::translate("OrpheusBackend", "Choosing the model %1...").arg(model));
    _client->predict(_schema.fnSetModel, QJsonArray{model, QJsonValue::Null}, _session, nullptr,
                     [this, uploadAndGenerate](bool ok, const QJsonArray &, const UiText &error) {
                         if (!_running) {
                             return;
                         }
                         if (!ok) {
                             fail(error, _client->failureIsQuota());
                             return;
                         }
                         uploadAndGenerate();
                     });
}

void OrpheusBackend::generate(const MidiComposerBackend::Request &request, const QString &promptPath) {
    // (a request for more notes than the Space writes in one run is said, not cut in silence)
    const UiText shortRun = shortRunNote(request.generateEvents, _schema.maxGenerateTokens);
    emit statusChanged(shortRun.isEmpty() ? UiText::translate("OrpheusBackend", "Waiting for the GPU...")
                                          : UiText::translate("OrpheusBackend", "Waiting for the GPU... %1").arg(shortRun));
    const QJsonArray data = buildGenerateData(promptPath, tokensFor(request.generateEvents, _schema),
                                              request.temperature, request.topP, _schema);
    _client->predict(
        _schema.fnGenerate, data, _session, [this](const QJsonObject &msg) { onQueueMessage(msg); },
        [this](bool ok, const QJsonArray &outputs, const UiText &error) {
            if (!_running) {
                return;
            }
            if (!ok) {
                fail(error, _client->failureIsQuota());
                return;
            }
            const QList<QUrl> urls = resultFiles(outputs, _schema, _client->rootUrl(), _client->apiPrefix());
            if (urls.isEmpty()) {
                fail(UiText::translate("OrpheusBackend", "The Orpheus Space returned no MIDI files."));
                return;
            }
            emit statusChanged(UiText::translate("OrpheusBackend", "Downloading %n variant(s)...", nullptr, int(urls.size())));
            downloadAll(urls);
        });
}

QList<QUrl> OrpheusBackend::resultFiles(const QJsonArray &outputs, const Schema &schema, const QUrl &root,
                                        const QString &prefix) {
    // ("slots" would be Qt's keyword macro)
    QList<int> positions = schema.fileOutputs;
    if (positions.isEmpty()) {
        // a server whose /config does not list the outputs: the Space's
        // layout, [State, State, State] + per batch (audio, plot, MIDI file)
        for (int i = 3; i + 2 < outputs.size(); i += 3) {
            positions.append(i + 2);
        }
    }
    QList<QUrl> urls;
    for (const int at : positions) {
        if (at >= outputs.size() || !outputs.at(at).isObject()) {
            continue;
        }
        const QUrl url = GradioClient::fileUrl(outputs.at(at), root, prefix);
        if (url.isValid()) {
            urls.append(url);
        }
    }
    return urls;
}

void OrpheusBackend::onQueueMessage(const QJsonObject &msg) {
    const QString kind = msg.value(QStringLiteral("msg")).toString();
    if (kind == QLatin1String("estimation")) {
        const int rank = msg.value(QStringLiteral("rank")).toInt();
        const int size = msg.value(QStringLiteral("queue_size")).toInt();
        emit statusChanged(rank > 0 ? UiText::translate("OrpheusBackend", "Queued: position %1 of %2...").arg(rank + 1).arg(size)
                                    : UiText::translate("OrpheusBackend", "Waiting for the GPU..."));
    } else if (kind == QLatin1String("process_starts")) {
        emit statusChanged(UiText::translate("OrpheusBackend", "Orpheus is composing (10 variants)..."));
    }
}

void OrpheusBackend::downloadAll(const QList<QUrl> &urls) {
    // The ten files are small and independent: fetched together (the network
    // layer spreads them over its connections), each tried again after a
    // failure in passing, kept in their order. The GPU step is paid for by
    // now: when only some arrive, the run ends with those.
    const int wanted = int(urls.size());
    _client->downloadAll(urls, [this, wanted](const QList<QByteArray> &files, int lost, const UiText &firstError) {
        if (!_running) {
            return;
        }
        if (files.isEmpty()) {
            fail(UiText::translate("OrpheusBackend", "Download failed: %1").arg(firstError)
                     .withKind(firstError.kind(), firstError.httpStatus()));
            return;
        }
        UiText note;
        if (lost > 0) {
            qCWarning(generatorLog).noquote() << "space (Orpheus):" << lost << "of" << wanted
                                              << "variant downloads failed -" << firstError.english().left(200);
            // one pass: a "%" in the server's error text must not take a number meant for the sentence
            note = UiText::translate("OrpheusBackend", "%1 of %n variant(s) could not be downloaded (%2) - the other %3 are kept.", nullptr, wanted)
                       .arg(lost).arg(firstError).arg(int(files.size()));
        }
        convertAndFinish(files, note);
    });
}

void OrpheusBackend::convertAndFinish(const QList<QByteArray> &raw, const UiText &note) {
    QList<QByteArray> variants;
    UiText firstError;
    for (const QByteArray &bytes : raw) {
        const OrpheusConvert::Converted c = _compose ? OrpheusConvert::composition(_seed, bytes)
                                                     : OrpheusConvert::continuation(_sent, _original, bytes);
        if (c.ok && c.newNotes > 0) {
            variants.append(c.smf);
        } else if (firstError.isEmpty()) {
            // (the converter's own words are plain English, no template)
            firstError = c.ok ? UiText::translate("OrpheusBackend", "A variant has no new notes.") : UiText::verbatim(c.error);
        }
    }
    if (variants.isEmpty()) {
        fail(UiText::translate("OrpheusBackend", "No variant could be placed on the song's grid: %1").arg(firstError)
                 .withKind(UiErrorKind::Other));
        return;
    }
    _running = false;
    emit progressChanged(100);
    if (!note.isEmpty()) {
        emit statusChanged(note); // after the progress: the run's last word
    }
    emit finished(variants, _timer.elapsed(), _seedUsed);
}

bool OrpheusBackend::failureIsQuota() const {
    return _failedForQuota;
}

void OrpheusBackend::fail(const UiText &error, bool quota) {
    _failedForQuota = quota; // read before cancel(): a later request's end changes the client's flag
    _running = false;
    _client->cancel();
    // the kind says it, not the wording (Phase 54): a quota is a quota
    emit failed(quota ? error.withKind(UiErrorKind::Quota)
                      : error.kind() == UiErrorKind::None ? error.withKind(UiErrorKind::Other) : error);
}

void OrpheusBackend::cancel() {
    if (!_running) {
        return;
    }
    _running = false;
    ++_generation;  // a late native result is dropped
    _client->cancel();
    // on this PC the run in the model ends at once; one that waits behind another never starts
    _lane->cancel();
}

void OrpheusBackend::startNative(const MidiComposerBackend::Request &request) {
    if (!OrpheusGenerator::available()) {
        emit failed(UiText::translate("OrpheusBackend", "This build has no ONNX Runtime - native models are not available.")
                        .withKind(UiErrorKind::Other));
        return;
    }
    const QString modelFolder = NativeModels::folderFor(request.model);
    if (modelFolder.isEmpty()) {
        emit failed(UiText::translate("OrpheusBackend", "The model \"%1\" is not installed - download it (or add its folder) with \"Models...\" in the "
                       "MidiCreator.")
                        .arg(request.model)
                        .withKind(UiErrorKind::Other));
        return;
    }
    _running = true;
    _timer.start();
    _lastPitches.clear();
    // on the graphics card the model reads as much of the prompt as the Space does
    const bool onGpu = NativeDevice::preferred() == NativeDevice::Device::Cuda;
    const int gpuWindow = nativeWindow(onGpu);
    if (request.mode == MidiComposerBackend::Mode::Inpaint) {
        OrpheusGenerator::Settings settings;
        settings.batch = kVariants;
        settings.window = gpuWindow;
        settings.temperature = float(qBound(0.1, request.temperature, 1.0));
        settings.topP = float(qBound(0.1, request.topP, 1.0));
        settings.seed = request.seed >= 0 ? quint32(request.seed & 0x7FFFFFFF)
                                          : quint32(QRandomGenerator::global()->bounded(0x7FFFFFFF));
        _seedUsed = qint64(settings.seed);
        startInpaint(request, QDir(modelFolder).absolutePath(), settings);
        return;
    }
    QByteArray input;
    if (!prepare(request, &input)) {
        return;  // prepare() reported it
    }
    // the Space's settings: all of the prompt (the generator applies its
    // window), the tokens for the events, temperature and top-p in its ranges
    // (the tokens are set on the worker thread, once the prompt's length is known)
    const int events = request.generateEvents;
    OrpheusGenerator::Settings settings;
    settings.batch = kVariants;
    settings.window = gpuWindow;
    settings.temperature = float(qBound(0.1, request.temperature, 1.0));
    settings.topP = float(qBound(0.1, request.topP, 1.0));
    const quint32 seed = request.seed >= 0 ? quint32(request.seed & 0x7FFFFFFF)
                                           : quint32(QRandomGenerator::global()->bounded(0x7FFFFFFF));
    settings.seed = seed;
    _seedUsed = qint64(seed);
    // Every variant stops once it has the music the caller needs, counted
    // where the new music begins in the file the model reads: a
    // continuation's prompt end (only known when the caller says so), a
    // composition's downbeat after the seed (where composition() starts).
    // Turned into the model's 16 ms steps on the worker thread, once the
    // prompt is tokenized.
    OrpheusConvert::Song timeline;
    double stopFromTick = -1.0;
    if (request.stopAfterQuarters > 0.0) {
        if (_compose) {
            timeline = OrpheusConvert::read(input);
            stopFromTick = double(_seed.downbeatTick);
        } else if (request.promptEndQuarters >= 0.0) {
            timeline = _sent;
            stopFromTick = request.promptEndQuarters * double(qMax(1, _sent.tpq));
        }
    }
    const double stopQuarters = stopFromTick >= 0.0 ? request.stopAfterQuarters : 0.0;

    const int generation = ++_generation;
    auto stop = std::make_shared<OrtShared::Interrupt>();
    const QString folder = QDir(modelFolder).absolutePath();
    emit progressChanged(0);
    const bool gpu = onGpu;
    const UiText composing = gpu ? UiText::translate("OrpheusBackend", "Orpheus is composing on the graphics card (%n variant(s))...", nullptr, kVariants)
                                 : UiText::translate("OrpheusBackend", "Orpheus is composing on this PC (%n variant(s))...", nullptr, kVariants);
    const UiText loading = UiText::translate("OrpheusBackend", "Loading the Orpheus model...");
    // A run before this one may still be on the worker thread (a cancelled one
    // loading its model): this one follows it there. Nothing waits here, and
    // the generator that run writes to is not looked at.
    const bool follows = _lane->isActive();
    emit statusChanged(follows ? UiText::translate("OrpheusBackend", "Waiting for the previous run to stop...")
                               : _native->loadedFolder() == folder ? composing : loading);

    // The run may outlive this object (the editor quitting while a model
    // loads): it touches nothing of it, and what it reports comes back to this
    // thread through the lane - dropped when this is gone, ignored when stale.
    std::shared_ptr<OrpheusGenerator> generator = _native;
    const int deviceCheck = NativeDevice::checkSerial();
    _lane->start(stop, [this, generator, stop, folder, input, settings, events, generation, gpu, deviceCheck,
                        composing, loading, follows, timeline, stopFromTick,
                        stopQuarters](const OrtShared::Lane::Post &post) {
        QString error;     // the model's own words (plain English, no template)
        QList<QByteArray> raw;
        UiText stopNote;   // how much the stop saved, said with the result
        generator->setInterrupt(stop);
        if (follows) {
            // the status this run could not know while it waited
            const UiText text = generator->loadedFolder() == folder ? composing : loading;
            post([this, generation, text]() {
                if (generation == _generation) emit statusChanged(text);
            });
        }
        if (generator->load(folder, &error, gpu, deviceCheck)) {
            // load_midi(), the Space's prompt cut and its preview
            const OrpheusTokenizer::Tokenized tokenized = OrpheusTokenizer::tokenize(input);
            // A prompt over the Space's window keeps its END - the bars the
            // continuation follows, the join notes and the preview are there.
            const QVector<int> prime = OrpheusGenerator::windowed(tokenized.tokens, OrpheusTokenizer::kMaxPrime);
            const QVector<int> preview = prime.mid(qMax(0, int(prime.size()) - kPreviewTokens));
            OrpheusGenerator::Settings run = settings;
            // the window of the device the model runs on now - a model that did
            // not fit on the card runs on the processor, with its window
            run.window = nativeWindow(generator->usesGpu());
            // The new tokens are limited by the model's own sequence length
            // behind the prompt it reads - not by the Space's slider, whose
            // schema is not even loaded on this path: its default of 1024
            // tokens cut a section's budget to less than half, and the
            // continuation ended in silence long before the section did.
            const int room = nativeMaxTokens(qMin(int(prime.size()), run.window));
            run.tokens = tokensFor(events, room);
            // the prime ends where the tokens end: its last note is the prompt's last
            run.stopAfterSteps = stopSteps(timeline, tokenized, int(tokenized.tokens.size()), stopFromTick,
                                           stopQuarters);
            const UiText shortRun = shortRunNote(events, room);
            const QString note = generator->deviceNote();
            post([this, generation, composing, note, shortRun]() {
                if (generation != _generation) return;
                const UiText text = note.isEmpty() ? composing : UiText::verbatim(note);
                emit statusChanged(UiTextJoin::spaced(text, shortRun));
            });
            int lastPercent = -1;
            const QVector<QVector<int>> variants = generator->generate(prime, run, [&](int done, int total) {
                const int percent = done * 100 / qMax(1, total);
                if (percent != lastPercent) {
                    lastPercent = percent;
                    post([this, generation, percent]() {
                        if (generation == _generation) emit progressChanged(percent);
                    });
                }
                return !stop->requested();
            }, &error);
            int stopped = 0, written = 0;
            for (const QVector<int> &tokens : variants) {
                raw << OrpheusTokenizer::writeMidi(preview + OrpheusTokenizer::sanitize(tokens));
                written = qMax(written, int(tokens.size()));
                qint64 elapsed = 0;
                bool passed = false;
                for (int tok : tokens) passed = OrpheusGenerator::passesStop(tok, &elapsed, run.stopAfterSteps) || passed;
                if (passed) ++stopped;
            }
            if (stopped > 0) {
                stopNote = UiText::translate("OrpheusBackend", "%1 of %n variant(s) stopped at the end of the bars asked for, after %2 of up to %3.",
                                             nullptr, int(variants.size()))
                               .arg(stopped).arg(written)
                               .arg(UiText::translate("OrpheusBackend", "%n token(s)", "stopped ... after %2 of up to %3", run.tokens));
            }
        }
        generator->setInterrupt(nullptr);  // the next user of the generator brings its own
        post([this, generation, raw, error, stopNote]() {
            if (generation != _generation) return;
            if (raw.isEmpty()) {
                _running = false;
                emit failed((error.isEmpty() ? UiText::translate("OrpheusBackend", "The native Orpheus model returned no variants.")
                                             : UiText::verbatim(error))
                                .withKind(UiErrorKind::Other));
                return;
            }
            // the note goes out after the progress reaches 100, so the job keeps it as
            // its last word (the summary a caller reads)
            convertAndFinish(raw, stopNote);
        });
    });
}

QList<QList<int>> OrpheusBackend::lastPitches() const {
    return _lastPitches;
}

void OrpheusBackend::startInpaint(const MidiComposerBackend::Request &request, const QString &folder,
                                  const OrpheusGenerator::Settings &settings) {
    const int generation = ++_generation;
    auto stop = std::make_shared<OrtShared::Interrupt>();
    emit progressChanged(0);
    const bool gpu = NativeDevice::preferred() == NativeDevice::Device::Cuda;
    const UiText choosing = gpu ? UiText::translate("OrpheusBackend", "Orpheus is choosing new pitches on the graphics card...")
                                : UiText::translate("OrpheusBackend", "Orpheus is choosing new pitches on this PC...");
    const UiText loading = UiText::translate("OrpheusBackend", "Loading the Orpheus model...");
    // as in startNative(): a run still on the worker thread is followed, not waited for
    const bool follows = _lane->isActive();
    emit statusChanged(follows ? UiText::translate("OrpheusBackend", "Waiting for the previous run to stop...")
                               : _native->loadedFolder() == folder ? choosing : loading);
    std::shared_ptr<OrpheusGenerator> generator = _native;
    const QByteArray smf = request.promptSmf;
    const QList<MidiComposerBackend::NoteRef> notes = request.repitch;
    const int deviceCheck = NativeDevice::checkSerial();
    _lane->start(stop, [this, generator, stop, folder, smf, notes, settings, generation, gpu, deviceCheck, choosing,
                        loading, follows](const OrtShared::Lane::Post &post) {
        UiText error;
        QString modelError;  // the model's own words (plain English, no template)
        QList<QByteArray> raw;
        QList<QList<int>> pitches;
        generator->setInterrupt(stop);
        if (follows) {
            const UiText text = generator->loadedFolder() == folder ? choosing : loading;
            post([this, generation, text]() {
                if (generation == _generation) emit statusChanged(text);
            });
        }
        if (generator->load(folder, &modelError, gpu, deviceCheck)) {
            const QString note = generator->deviceNote();
            post([this, generation, choosing, note]() {
                if (generation == _generation) emit statusChanged(note.isEmpty() ? choosing : UiText::verbatim(note));
            });
            // the window of the device the model runs on now (it may have fallen back to the processor)
            OrpheusGenerator::Settings run = settings;
            run.window = nativeWindow(generator->usesGpu());
            const RepitchPlan plan = repitchPlan(OrpheusTokenizer::tokenize(smf), notes, run.window);
            if (plan.masked.isEmpty()) {
                error = UiText::translate("OrpheusBackend", "None of the chosen notes reached the model (muted, or outside the prompt).");
            } else {
                int lastPercent = -1;
                const QVector<QVector<int>> rows = generator->infill(plan.tokens, plan.masked, run,
                                                                     [&](int done, int total) {
                    const int percent = done * 100 / qMax(1, total);
                    if (percent != lastPercent) {
                        lastPercent = percent;
                        post([this, generation, percent]() {
                            if (generation == _generation) emit progressChanged(percent);
                        });
                    }
                    return !stop->requested();
                }, &modelError);
                for (const QVector<int> &row : rows) {
                    QList<int> p;
                    for (int i = 0; i < notes.size(); ++i) p << -1;
                    for (int k = 0; k < plan.masked.size(); ++k)
                        p[plan.target[k]] = OrpheusTokenizer::pitchOf(row[plan.masked[k].index]);
                    pitches << p;
                    raw << repitched(smf, notes, p);
                }
            }
        }
        generator->setInterrupt(nullptr);  // the next user of the generator brings its own
        if (error.isEmpty() && !modelError.isEmpty()) {
            error = UiText::verbatim(modelError);
        }
        post([this, generation, raw, pitches, error]() {
            if (generation != _generation) return;
            _running = false;
            if (raw.isEmpty()) {
                emit failed((error.isEmpty() ? UiText::translate("OrpheusBackend", "The native Orpheus model returned no variants.") : error)
                                .withKind(UiErrorKind::Other));
                return;
            }
            _lastPitches = pitches;
            emit progressChanged(100);
            emit finished(raw, _timer.elapsed(), _seedUsed);
        });
    });
}

OrpheusBackend::RepitchPlan OrpheusBackend::repitchPlan(const OrpheusTokenizer::Tokenized &t,
                                                        const QList<MidiComposerBackend::NoteRef> &notes,
                                                        int window) {
    using namespace OrpheusTokenizer;
    RepitchPlan plan;
    // the chosen notes by their note-on (first one wins)
    QHash<quint64, int> wanted;
    auto key = [](qint64 tick, int channel, int pitch) {
        return (quint64(tick) << 16) | (quint64(channel & 0xFF) << 8) | quint64(pitch & 0xFF);
    };
    for (int i = 0; i < notes.size(); ++i) {
        const quint64 k = key(notes[i].tick, notes[i].channel, notes[i].pitch);
        if (!wanted.contains(k)) wanted.insert(k, i);
    }
    QVector<int> index, target;  // token index and chosen note per masked token
    QSet<int> taken;
    for (int p = 0; p < t.tokens.size(); ++p) {
        if (!isNote(t.tokens[p]) || t.noteOfToken.value(p, -1) < 0) continue;
        const Note &n = t.notes[t.noteOfToken[p]];
        if (n.source < 0 || n.source >= t.sources.size()) continue;
        const Source &s = t.sources[n.source];
        const int i = wanted.value(key(s.tick, s.channel, s.pitch), -1);
        if (i < 0 || taken.contains(i)) continue;
        taken.insert(i);
        index << p;
        target << i;
    }
    if (index.isEmpty()) return plan;
    // the model reads at most window - 1 tokens before the first chosen note
    const int keepFrom = qMax(1, index.first() - (window - 1));
    plan.tokens = QVector<int>{kStart} + t.tokens.mid(keepFrom);
    for (int k = 0; k < index.size(); ++k) {
        const int at = index[k] - keepFrom + 1;
        if (at + 2 >= 8192) break;  // beyond the model's reach
        const int patch = patchOf(t.tokens[index[k]]);
        OrpheusGenerator::Masked m;
        m.index = at;
        // pitched: a wide but playable range; drums: the General MIDI kit
        m.first = noteToken(patch, patch == kDrums ? 27 : 12);
        m.last = noteToken(patch, patch == kDrums ? 87 : 120);
        plan.masked << m;
        plan.target << target[k];
    }
    return plan;
}

QByteArray OrpheusBackend::repitched(const QByteArray &smf, const QList<MidiComposerBackend::NoteRef> &notes,
                                     const QList<int> &pitches) {
    QHash<quint64, int> newPitch;  // (tick, channel, pitch) -> new pitch
    for (int i = 0; i < notes.size() && i < pitches.size(); ++i) {
        if (pitches[i] < 0 || pitches[i] == notes[i].pitch) continue;
        const quint64 k = (quint64(notes[i].tick) << 16) | (quint64(notes[i].channel & 0xFF) << 8)
                          | quint64(notes[i].pitch & 0xFF);
        if (!newPitch.contains(k)) newPitch.insert(k, qBound(0, pitches[i], 127));
    }
    QByteArray out = smf;
    if (newPitch.isEmpty() || out.size() < 14 || !out.startsWith("MThd")) return out;
    auto *b = reinterpret_cast<unsigned char *>(out.data());
    const int n = int(out.size());
    auto u32 = [b](int at) {
        return (quint32(b[at]) << 24) | (quint32(b[at + 1]) << 16) | (quint32(b[at + 2]) << 8) | quint32(b[at + 3]);
    };
    auto vlq = [b](int &i, int end) {
        quint32 v = 0;
        for (int k = 0; k < 4 && i < end; ++k) {
            const unsigned char c = b[i++];
            v = (v << 7) | (c & 0x7F);
            if (!(c & 0x80)) break;
        }
        return v;
    };
    // Chunk lengths are unsigned 32 bit: counted in 64 bits, a broken length
    // can neither move the position before the buffer nor keep it in place.
    qint64 pos = 8 + qint64(u32(4));
    while (pos + 8 <= n) {
        const int at = int(pos);
        const bool track = std::memcmp(b + at, "MTrk", 4) == 0;
        const qint64 next = pos + 8 + qint64(u32(at + 4));
        const int end = int(qMin<qint64>(n, next));
        int i = at + 8;
        pos = next;
        if (!track) continue;
        // open notes per (channel, pitch): the new pitch of each, first in first out
        QHash<int, QList<int>> open;
        qint64 tick = 0;
        int running = 0;
        while (i < end) {
            tick += vlq(i, end);
            if (i >= end) break;
            int status = b[i];
            if (status & 0x80) {
                ++i;
                if (status < 0xF0) running = status;
            } else if (running) {
                status = running;
            } else {
                break;
            }
            if (status == 0xFF) {
                if (i >= end) break;
                ++i;
                const int len = int(vlq(i, end));
                i += len;
                continue;
            }
            if (status == 0xF0 || status == 0xF7) {
                const int len = int(vlq(i, end));
                i += len;
                continue;
            }
            const int kind = status & 0xF0, ch = status & 0x0F;
            const int bytes = (kind == 0xC0 || kind == 0xD0) ? 1 : 2;
            if (i + bytes > end) break;
            if (kind == 0x90 && b[i + 1] > 0) {
                const int pitch = b[i];
                const quint64 k = (quint64(tick) << 16) | (quint64(ch) << 8) | quint64(pitch);
                const int to = newPitch.value(k, -1);
                open[ch * 128 + pitch].append(to);
                if (to >= 0) b[i] = static_cast<unsigned char>(to);
            } else if (kind == 0x80 || kind == 0x90) {
                const int pitch = b[i];
                QList<int> &queue = open[ch * 128 + pitch];
                if (!queue.isEmpty()) {
                    const int to = queue.takeFirst();
                    if (to >= 0) b[i] = static_cast<unsigned char>(to);
                }
            }
            i += bytes;
        }
    }
    return out;
}
