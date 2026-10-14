#include "OrpheusBackend.h"

#include "GradioClient.h"

#include <QCoreApplication>
#include <QJsonValue>

#include <algorithm>
#include <cmath>

const char *const OrpheusBackend::kUrl = "https://asigalov61-orpheus-music-transformer.hf.space";
const char *const OrpheusBackend::kSpaceId = "asigalov61/Orpheus-Music-Transformer";
const char *const OrpheusBackend::kModelPrefix = "Orpheus ";

namespace {

constexpr int kInputs = 13;

QString tr(const char *text) {
    return QCoreApplication::translate("OrpheusBackend", text);
}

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

int maximumOf(const QJsonObject &component, int fallback) {
    const QJsonValue v = propsOf(component).value(QStringLiteral("maximum"));
    return v.isDouble() ? int(v.toDouble()) : fallback;
}

} // namespace

OrpheusBackend::OrpheusBackend(QObject *parent) : QObject(parent), _client(new GradioClient(this)) {
    _client->setRootUrl(QUrl(QString::fromLatin1(kUrl)));
}

void OrpheusBackend::setRootUrl(const QUrl &root) {
    _client->setRootUrl(root);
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
        s.error = tr("The Space does not offer the expected handlers (update_state_from_dropdown, "
                     "generate_music_and_state) - it may have changed.");
        return s;
    }
    const QList<QJsonObject> inputs = GradioClient::inputComponentsOf(config, s.fnGenerate);
    static const char *const expected[kInputs] = {"file", "dropdown", "slider", "slider", "slider",
                                                  "slider", "checkbox", "checkbox", "state", "state",
                                                  "state", "state", "checkbox"};
    if (inputs.size() != kInputs) {
        s.error = tr("generate_music_and_state takes %1 inputs, expected %2 - the Space has changed.")
                      .arg(inputs.size()).arg(kInputs);
        return s;
    }
    for (int i = 0; i < kInputs; ++i) {
        if (typeOf(inputs.at(i)) != QLatin1String(expected[i])) {
            s.error = tr("Input %1 of generate_music_and_state is a %2, expected a %3 - the Space has changed.")
                          .arg(i).arg(typeOf(inputs.at(i)), QLatin1String(expected[i]));
            return s;
        }
    }
    s.maxPromptTokens = maximumOf(inputs.at(2), 6656);
    s.maxGenerateTokens = maximumOf(inputs.at(3), 1024);
    const QList<QJsonObject> modelInputs = GradioClient::inputComponentsOf(config, s.fnSetModel);
    if (!modelInputs.isEmpty()) {
        s.models = choicesOf(modelInputs.first());
        s.defaultModel = propsOf(modelInputs.first()).value(QStringLiteral("value")).toString();
    }
    if (s.models.isEmpty()) {
        s.error = tr("The Space lists no models.");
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
    return qBound(64, int(std::lround(double(qMax(1, events)) * 2.2)), schema.maxGenerateTokens);
}

void OrpheusBackend::loadSchema(std::function<void(bool, const QString &)> done) {
    _client->fetchConfig([this, done](bool ok, const QJsonObject &config, const QString &error) {
        if (!ok) {
            done(false, tr("Could not read the Orpheus Space's configuration: %1").arg(error));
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
    _running = true;
    _timer.start();
    emit progressChanged(-1);
    emit statusChanged(tr("Reading the Orpheus Space's configuration..."));
    loadSchema([this, request](bool ok, const QString &error) {
        if (!_running) {
            return;
        }
        if (!ok) {
            fail(error);
            return;
        }
        runSession(request);
    });
}

void OrpheusBackend::runSession(const MidiComposerBackend::Request &request) {
    const QString model = spaceModel(request.model);
    if (!model.isEmpty() && !_schema.models.contains(model)) {
        fail(tr("Unknown Orpheus model \"%1\". Models: %2.")
                 .arg(request.model, QStringLiteral("Orpheus ") + _schema.models.join(QStringLiteral(", Orpheus "))));
        return;
    }
    _session = GradioClient::newSessionHash();
    _compose = request.mode == MidiComposerBackend::Mode::Compose;
    QByteArray input;
    if (_compose) {
        const bool drums = !request.drumKit.isEmpty() && request.drumKit != QLatin1String("None");
        // the Space marks the prompt's end by its last pitched note: drums
        // alone make it fail
        if (request.instrumentPrograms.isEmpty()) {
            fail(tr("Orpheus composes from instruments: choose at least one pitched instrument "
                    "(drums alone are not enough)."));
            return;
        }
        const QString meter = request.timeSignature;
        const int numerator = meter.contains(QLatin1Char('/')) ? meter.section(QLatin1Char('/'), 0, 0).toInt() : 4;
        const int denominator = meter.contains(QLatin1Char('/')) ? meter.section(QLatin1Char('/'), 1, 1).toInt() : 4;
        _seed = OrpheusConvert::composeSeed(request.instrumentPrograms, drums, request.bpm, numerator, denominator,
                                            request.keySignature);
        input = _seed.smf;
    } else {
        _original = OrpheusConvert::read(request.promptSmf);
        if (!_original.ok || _original.notes.isEmpty()) {
            fail(tr("There is no prompt material to continue."));
            return;
        }
        input = OrpheusConvert::withJoinNotes(request.promptSmf);
        _sent = OrpheusConvert::read(input);
        const bool pitched = std::any_of(_sent.notes.cbegin(), _sent.notes.cend(), [](const OrpheusConvert::Note &n) {
            return n.program != OrpheusConvert::kDrums;
        });
        if (!pitched) {
            fail(tr("Orpheus continues from pitched instruments - the prompt has drums only. "
                    "Use midi-composer for it, or include an instrument."));
            return;
        }
    }

    auto uploadAndGenerate = [this, request, input]() {
        emit statusChanged(tr("Uploading the prompt..."));
        _client->upload(input, QStringLiteral("prompt.mid"),
                        [this, request](bool ok, const QString &path, const QString &error) {
                            if (!_running) {
                                return;
                            }
                            if (!ok) {
                                fail(tr("Upload failed: %1").arg(error));
                                return;
                            }
                            generate(request, path);
                        });
    };
    if (model.isEmpty() || model == _schema.defaultModel) {
        uploadAndGenerate();
        return;
    }
    emit statusChanged(tr("Choosing the model %1...").arg(model));
    _client->predict(_schema.fnSetModel, QJsonArray{model, QJsonValue::Null}, _session, nullptr,
                     [this, uploadAndGenerate](bool ok, const QJsonArray &, const QString &error) {
                         if (!_running) {
                             return;
                         }
                         if (!ok) {
                             fail(error);
                             return;
                         }
                         uploadAndGenerate();
                     });
}

void OrpheusBackend::generate(const MidiComposerBackend::Request &request, const QString &promptPath) {
    emit statusChanged(tr("Waiting for the GPU..."));
    const QJsonArray data = buildGenerateData(promptPath, tokensFor(request.generateEvents, _schema),
                                              request.temperature, request.topP, _schema);
    _client->predict(
        _schema.fnGenerate, data, _session, [this](const QJsonObject &msg) { onQueueMessage(msg); },
        [this](bool ok, const QJsonArray &outputs, const QString &error) {
            if (!_running) {
                return;
            }
            if (!ok) {
                fail(error);
                return;
            }
            // [State, State, State] + per batch (audio, plot, MIDI file)
            QList<QUrl> urls;
            for (int i = 3; i + 2 < outputs.size(); i += 3) {
                const QJsonValue file = outputs.at(i + 2);
                if (file.isObject()) {
                    const QUrl url = GradioClient::fileUrl(file, _client->rootUrl(), _client->apiPrefix());
                    if (url.isValid()) {
                        urls.append(url);
                    }
                }
            }
            if (urls.isEmpty()) {
                fail(tr("The Orpheus Space returned no MIDI files."));
                return;
            }
            emit statusChanged(tr("Downloading %1 variants...").arg(urls.size()));
            downloadNext(urls, {});
        });
}

void OrpheusBackend::onQueueMessage(const QJsonObject &msg) {
    const QString kind = msg.value(QStringLiteral("msg")).toString();
    if (kind == QLatin1String("estimation")) {
        const int rank = msg.value(QStringLiteral("rank")).toInt();
        const int size = msg.value(QStringLiteral("queue_size")).toInt();
        emit statusChanged(rank > 0 ? tr("Queued: position %1 of %2...").arg(rank + 1).arg(size)
                                    : tr("Waiting for the GPU..."));
    } else if (kind == QLatin1String("process_starts")) {
        emit statusChanged(tr("Orpheus is composing (10 variants)..."));
    }
}

void OrpheusBackend::downloadNext(QList<QUrl> urls, QList<QByteArray> raw) {
    if (urls.isEmpty()) {
        convertAndFinish(raw);
        return;
    }
    const QUrl url = urls.takeFirst();
    _client->download(url, [this, urls, raw](bool ok, const QByteArray &bytes, const QString &error) mutable {
        if (!_running) {
            return;
        }
        if (!ok) {
            fail(tr("Download failed: %1").arg(error));
            return;
        }
        raw.append(bytes);
        downloadNext(urls, raw);
    });
}

void OrpheusBackend::convertAndFinish(const QList<QByteArray> &raw) {
    QList<QByteArray> variants;
    QString firstError;
    for (const QByteArray &bytes : raw) {
        const OrpheusConvert::Converted c = _compose ? OrpheusConvert::composition(_seed, bytes)
                                                     : OrpheusConvert::continuation(_sent, _original, bytes);
        if (c.ok && c.newNotes > 0) {
            variants.append(c.smf);
        } else if (firstError.isEmpty()) {
            firstError = c.ok ? tr("A variant has no new notes.") : c.error;
        }
    }
    if (variants.isEmpty()) {
        fail(tr("No variant could be placed on the song's grid: %1").arg(firstError));
        return;
    }
    _running = false;
    emit progressChanged(100);
    emit finished(variants, _timer.elapsed(), -1);
}

void OrpheusBackend::fail(const QString &error) {
    _running = false;
    _client->cancel();
    emit failed(error);
}

void OrpheusBackend::cancel() {
    if (!_running) {
        return;
    }
    _running = false;
    _client->cancel();
}
