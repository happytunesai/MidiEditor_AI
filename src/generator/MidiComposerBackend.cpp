#include "MidiComposerBackend.h"

#include "GradioClient.h"

#include <QJsonDocument>
#include <QRegularExpression>

const char *const MidiComposerBackend::kDefaultUrl = "https://skytnt-midi-composer.hf.space";
const char *const MidiComposerBackend::kSpaceId = "skytnt/midi-composer";

namespace {

// Component types of the run handler's 23 inputs, in order (Space state of
// 2026-10-13). Positions 1-3 are session State.
const char *const kRunInputTypes[] = {
    "dropdown",  // 0 model_name
    "state",     // 1 prompt mode (set by lambda / lambda_1 / lambda_2)
    "state",     // 2 generated sequences
    "state",     // 3 continuation state
    "radio",     // 4 continuation_select
    "dropdown",  // 5 instruments
    "dropdown",  // 6 drum_kit
    "slider",    // 7 bpm
    "radio",     // 8 time_sig
    "radio",     // 9 key_sig
    "file",      // 10 mid
    "slider",    // 11 midi_events
    "checkbox",  // 12 reduce_cc_st
    "checkbox",  // 13 remap_track_channel
    "checkbox",  // 14 add_default_instr
    "checkbox",  // 15 remove_empty_channels
    "slider",    // 16 seed
    "checkbox",  // 17 seed_rand
    "slider",    // 18 gen_events
    "slider",    // 19 temp
    "slider",    // 20 top_p
    "slider",    // 21 top_k
    "checkbox",  // 22 allow_cc
};
constexpr int kRunInputCount = int(sizeof(kRunInputTypes) / sizeof(kRunInputTypes[0]));

QStringList choicesOf(const QJsonObject &component) {
    QStringList out;
    const QJsonArray choices =
        component.value(QStringLiteral("props")).toObject().value(QStringLiteral("choices")).toArray();
    for (const QJsonValue &c : choices) {
        // Gradio 4+: [label, value] pairs; older: plain values.
        if (c.isArray()) {
            const QJsonArray pair = c.toArray();
            out.append(pair.size() > 1 ? pair.at(1).toVariant().toString()
                                       : pair.at(0).toVariant().toString());
        } else {
            out.append(c.toVariant().toString());
        }
    }
    return out;
}

int maximumOf(const QJsonObject &component, int fallback) {
    const QJsonValue v =
        component.value(QStringLiteral("props")).toObject().value(QStringLiteral("maximum"));
    return v.isDouble() ? v.toInt(fallback) : fallback;
}

} // namespace

MidiComposerBackend::MidiComposerBackend(QObject *parent)
    : QObject(parent), _client(new GradioClient(this)) {
    _client->setRootUrl(QUrl(QString::fromLatin1(kDefaultUrl)));
}

void MidiComposerBackend::setRootUrl(const QUrl &root) {
    if (root != _client->rootUrl()) {
        _client->setRootUrl(root);
        _schema = Schema(); // another server: re-read its schema
    }
}

QUrl MidiComposerBackend::rootUrl() const {
    return _client->rootUrl();
}

void MidiComposerBackend::setToken(const QString &token) {
    _client->setToken(token);
}

QString MidiComposerBackend::spaceId() const {
    return GradioClient::baseOf(_client->rootUrl()) == QLatin1String(kDefaultUrl)
        ? QString::fromLatin1(kSpaceId) : QString();
}

const MidiComposerBackend::Schema &MidiComposerBackend::schema() const {
    return _schema;
}

GradioClient *MidiComposerBackend::client() const {
    return _client;
}

bool MidiComposerBackend::isRunning() const {
    return _running;
}

MidiComposerBackend::Schema MidiComposerBackend::parseSchema(const QJsonObject &config) {
    Schema s;
    s.apiPrefix = GradioClient::apiPrefixOf(config);
    s.fnCompose = GradioClient::fnIndexOf(config, QStringLiteral("lambda"));
    s.fnContinue = GradioClient::fnIndexOf(config, QStringLiteral("lambda_1"));
    s.fnRun = GradioClient::fnIndexOf(config, QStringLiteral("run"));
    s.fnFinish = GradioClient::fnIndexOf(config, QStringLiteral("finish_run"));
    if (s.fnCompose < 0 || s.fnContinue < 0 || s.fnRun < 0 || s.fnFinish < 0) {
        s.error = tr("The Space no longer offers the expected functions "
                     "(lambda, lambda_1, run, finish_run) - its API has changed.");
        return s;
    }
    const QList<QJsonObject> inputs = GradioClient::inputComponentsOf(config, s.fnRun);
    if (inputs.size() != kRunInputCount) {
        s.error = tr("The Space's generate function has changed (%1 inputs, expected %2).")
                      .arg(inputs.size()).arg(kRunInputCount);
        return s;
    }
    for (int i = 0; i < kRunInputCount; ++i) {
        const QString type = inputs[i].value(QStringLiteral("type")).toString();
        if (type != QLatin1String(kRunInputTypes[i])) {
            // The type name is the server's text: a short piece of it is enough.
            s.error = tr("The Space's generate function has changed (input %1 is a %2, "
                         "expected a %3).")
                          .arg(i).arg(type.simplified().left(40), QLatin1String(kRunInputTypes[i]));
            return s;
        }
    }
    const QList<QJsonObject> finishInputs = GradioClient::inputComponentsOf(config, s.fnFinish);
    if (finishInputs.size() != 2) {
        s.error = tr("The Space's result function has changed (%1 inputs, expected 2).")
                      .arg(finishInputs.size());
        return s;
    }
    s.models = choicesOf(inputs[0]);
    s.defaultModel = inputs[0].value(QStringLiteral("props")).toObject()
                         .value(QStringLiteral("value")).toString();
    if (s.defaultModel.isEmpty() && !s.models.isEmpty()) {
        s.defaultModel = s.models.first();
    }
    s.instruments = choicesOf(inputs[5]);
    s.drumKits = choicesOf(inputs[6]);
    s.timeSignatures = choicesOf(inputs[8]);
    s.keySignatures = choicesOf(inputs[9]);
    s.maxPromptEvents = maximumOf(inputs[11], 512);
    s.maxGenerateEvents = maximumOf(inputs[18], 1024);
    if (s.models.isEmpty()) {
        s.error = tr("The Space lists no models.");
        return s;
    }
    s.valid = true;
    return s;
}

QJsonArray MidiComposerBackend::buildRunData(const Request &r, const Schema &s,
                                             const QString &promptPath) {
    const bool compose = r.mode == Mode::Compose;
    QJsonArray instruments;
    if (compose) {
        for (const QString &name : r.instruments.mid(0, 15)) {
            instruments.append(name);
        }
    }
    QJsonValue file = QJsonValue::Null;
    if (!compose) {
        QJsonObject fd;
        fd[QStringLiteral("path")] = promptPath;
        fd[QStringLiteral("orig_name")] = QStringLiteral("prompt.mid");
        fd[QStringLiteral("meta")] = QJsonObject{{QStringLiteral("_type"), QStringLiteral("gradio.FileData")}};
        file = fd;
    }
    QJsonArray data;
    data.append(r.model.isEmpty() ? s.defaultModel : r.model);         // 0 model
    data.append(QJsonValue::Null);                                      // 1 State
    data.append(QJsonValue::Null);                                      // 2 State
    data.append(QJsonValue::Null);                                      // 3 State
    data.append(QStringLiteral("all"));                                 // 4 continuation_select
    data.append(instruments);                                           // 5 instruments
    data.append(compose ? r.drumKit : QStringLiteral("None"));         // 6 drum kit
    data.append(compose ? qBound(0, r.bpm, 255) : 0);                   // 7 bpm
    data.append(compose ? r.timeSignature : QStringLiteral("auto"));   // 8 meter
    data.append(compose ? r.keySignature : QStringLiteral("auto"));    // 9 key
    data.append(file);                                                  // 10 mid
    data.append(qBound(1, r.promptEvents, s.maxPromptEvents));          // 11 midi_events
    data.append(true);                                                  // 12 reduce_cc_st
    data.append(true);                                                  // 13 remap_track_channel
    data.append(true);                                                  // 14 add_default_instr
    data.append(false);                                                 // 15 remove_empty_channels
    data.append(r.seed >= 0 ? double(qMin<qint64>(r.seed, 2147483647)) : 0.0); // 16 seed
    data.append(r.seed < 0);                                            // 17 seed_rand
    data.append(qBound(1, r.generateEvents, s.maxGenerateEvents));      // 18 gen_events
    data.append(r.temperature);                                         // 19 temp
    data.append(r.topP);                                                // 20 top_p
    data.append(r.topK);                                                // 21 top_k
    data.append(r.allowControllers);                                    // 22 allow_cc
    return data;
}

int MidiComposerBackend::progressPercent(const QJsonArray &generatingData) {
    if (generatingData.size() < 4) {
        return -1;
    }
    // Slot 3 is the JS message textbox: the full string in the first update,
    // later an sse_v3 diff list [["replace", [], "<string>"], ...].
    QString jsMsg;
    const QJsonValue slot = generatingData.at(3);
    if (slot.isString()) {
        jsMsg = slot.toString();
    } else if (slot.isArray()) {
        for (const QJsonValue &op : slot.toArray()) {
            const QJsonArray o = op.toArray();
            if (o.size() >= 3 && o.at(0).toString() == QLatin1String("replace")
                    && o.at(1).toArray().isEmpty() && o.at(2).isString()) {
                jsMsg = o.at(2).toString();
            }
        }
    }
    if (jsMsg.isEmpty()) {
        return -1;
    }
    int percent = -1;
    for (const QJsonValue &v : QJsonDocument::fromJson(jsMsg.toUtf8()).array()) {
        const QJsonObject o = v.toObject();
        if (o.value(QStringLiteral("name")).toString() == QLatin1String("progress")) {
            const QJsonArray d = o.value(QStringLiteral("data")).toArray();
            const int total = d.at(1).toInt();
            if (total > 0) {
                percent = qBound(0, d.at(0).toInt() * 100 / total, 100);
            }
        }
    }
    return percent;
}

QString MidiComposerBackend::normalizeKey(const QString &key) {
    QString k = key.trimmed();
    if (k.isEmpty() || k.compare(QLatin1String("auto"), Qt::CaseInsensitive) == 0) {
        return QStringLiteral("auto");
    }
    k.remove(QLatin1Char(' '));
    k.replace(QRegularExpression(QStringLiteral("(?i)minor$|min$")), QStringLiteral("m"));
    k.replace(QRegularExpression(QStringLiteral("(?i)major$|maj$")), QString());
    static const QRegularExpression re(QStringLiteral("^([A-Ga-g])([#b\\x{266F}\\x{266D}]?)(m?)$"));
    const QRegularExpressionMatch m = re.match(k);
    if (!m.hasMatch()) {
        return key.trimmed();
    }
    QString out = m.captured(1).toUpper();
    const QString accidental = m.captured(2);
    if (accidental == QLatin1String("#") || accidental == QString(QChar(0x266F))) {
        out += QChar(0x266F);
    } else if (accidental == QLatin1String("b") || accidental == QString(QChar(0x266D))) {
        out += QChar(0x266D);
    }
    return out + m.captured(3);
}

QString MidiComposerBackend::resolveRequest(Request &r, const Schema &s) {
    // The names come from the server's /config: an error text carries a
    // bounded piece of the list, never all of an oversized one.
    auto listed = [](const QStringList &values) {
        QString text = values.join(QStringLiteral(", ")).simplified();
        if (text.size() > 500) {
            text.truncate(500);
            text += QStringLiteral("...");
        }
        return text;
    };
    if (!r.model.isEmpty() && !s.models.contains(r.model)) {
        return tr("Unknown model \"%1\". Models: %2.").arg(r.model, listed(s.models));
    }
    if (r.mode != Mode::Compose) {
        return QString();
    }
    for (int program : r.instrumentPrograms) {
        if (program < 0 || program >= s.instruments.size()) {
            return tr("Instrument program %1 is out of range (0-%2, General MIDI order).")
                .arg(program).arg(s.instruments.size() - 1);
        }
        const QString name = s.instruments.at(program);
        if (!r.instruments.contains(name)) {
            r.instruments.append(name);
        }
    }
    r.instrumentPrograms.clear();
    if (r.instruments.size() > 15) {
        return tr("At most 15 instruments (got %1).").arg(r.instruments.size());
    }
    for (const QString &name : r.instruments) {
        if (!s.instruments.contains(name)) {
            return tr("Unknown instrument \"%1\".").arg(name);
        }
    }
    if (!s.drumKits.isEmpty() && !s.drumKits.contains(r.drumKit)) {
        return tr("Unknown drum kit \"%1\". Drum kits: %2.").arg(r.drumKit, listed(s.drumKits));
    }
    if (!s.timeSignatures.isEmpty() && !s.timeSignatures.contains(r.timeSignature)) {
        return tr("Unknown time signature \"%1\". Accepted: %2.")
            .arg(r.timeSignature, listed(s.timeSignatures));
    }
    if (!s.keySignatures.isEmpty() && !s.keySignatures.contains(r.keySignature)) {
        return tr("Unknown key \"%1\". Accepted: %2.").arg(r.keySignature, listed(s.keySignatures));
    }
    return QString();
}

void MidiComposerBackend::loadSchema(std::function<void(bool, const QString &)> done) {
    _client->fetchConfig([this, done](bool ok, const QJsonObject &config, const QString &error) {
        if (!ok) {
            done(false, tr("Could not read the Space's configuration: %1").arg(error));
            return;
        }
        _schema = parseSchema(config);
        if (_schema.valid) {
            _client->setApiPrefix(_schema.apiPrefix);
        }
        done(_schema.valid, _schema.error);
    });
}

void MidiComposerBackend::start(const Request &request) {
    if (_running) {
        return;
    }
    _running = true;
    _timer.start();
    emit progressChanged(-1);
    emit statusChanged(tr("Reading the Space's configuration..."));
    // The schema is re-read for every session: a Space can be updated any
    // time, and the positional inputs make a stale schema a silent failure.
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

void MidiComposerBackend::runSession(const Request &requestIn) {
    Request request = requestIn;
    const QString invalid = resolveRequest(request, _schema);
    if (!invalid.isEmpty()) {
        fail(invalid);
        return;
    }
    _session = GradioClient::newSessionHash();
    _seed = -1;
    const bool compose = request.mode == Mode::Compose;

    auto runAndFinish = [this, request](const QString &promptPath) {
        emit statusChanged(tr("Waiting for the GPU..."));
        _client->predict(
            _schema.fnRun, buildRunData(request, _schema, promptPath), _session,
            [this](const QJsonObject &msg) { onQueueMessage(msg); },
            [this, request](bool ok, const QJsonArray &runData, const QString &error) {
                if (!_running) {
                    return;
                }
                if (!ok) {
                    fail(error);
                    return;
                }
                // run's outputs: [State, State, seed, js message] - the seed
                // the Space really used, also when it picked a random one.
                if (runData.size() > 2 && runData.at(2).isDouble()) {
                    _seed = qint64(runData.at(2).toDouble());
                }
                emit statusChanged(tr("Collecting the variants..."));
                const QString model = request.model.isEmpty() ? _schema.defaultModel : request.model;
                _client->predict(
                    _schema.fnFinish, QJsonArray{model, QJsonValue::Null}, _session, nullptr,
                    [this](bool ok2, const QJsonArray &data, const QString &error2) {
                        if (!_running) {
                            return;
                        }
                        if (!ok2) {
                            fail(error2);
                            return;
                        }
                        QList<QUrl> urls;
                        for (const QJsonValue &v : data) {
                            if (v.isObject()) {
                                const QUrl url = GradioClient::fileUrl(v, _client->rootUrl(),
                                                                       _client->apiPrefix());
                                if (url.isValid()) {
                                    urls.append(url);
                                }
                            }
                        }
                        if (urls.isEmpty()) {
                            fail(tr("The Space returned no MIDI files."));
                            return;
                        }
                        emit statusChanged(tr("Downloading %1 variants...").arg(urls.size()));
                        downloadNext(urls, {});
                    });
            });
    };

    auto setModeThenRun = [this, compose, runAndFinish](const QString &promptPath) {
        _client->predict(compose ? _schema.fnCompose : _schema.fnContinue, QJsonArray(), _session,
                         nullptr,
                         [this, runAndFinish, promptPath](bool ok, const QJsonArray &,
                                                          const QString &error) {
                             if (!_running) {
                                 return;
                             }
                             if (!ok) {
                                 fail(error);
                                 return;
                             }
                             runAndFinish(promptPath);
                         });
    };

    if (compose) {
        setModeThenRun(QString());
        return;
    }
    if (request.promptSmf.isEmpty()) {
        fail(tr("There is no prompt material to continue."));
        return;
    }
    emit statusChanged(tr("Uploading the prompt..."));
    _client->upload(request.promptSmf, QStringLiteral("prompt.mid"),
                    [this, setModeThenRun](bool ok, const QString &path, const QString &error) {
                        if (!_running) {
                            return;
                        }
                        if (!ok) {
                            fail(tr("Upload failed: %1").arg(error));
                            return;
                        }
                        setModeThenRun(path);
                    });
}

void MidiComposerBackend::onQueueMessage(const QJsonObject &msg) {
    const QString kind = msg.value(QStringLiteral("msg")).toString();
    if (kind == QLatin1String("estimation")) {
        const int rank = msg.value(QStringLiteral("rank")).toInt();
        const int size = msg.value(QStringLiteral("queue_size")).toInt();
        if (rank > 0) {
            emit statusChanged(tr("Queued: position %1 of %2...").arg(rank + 1).arg(size));
        } else {
            emit statusChanged(tr("Waiting for the GPU..."));
        }
    } else if (kind == QLatin1String("process_starts")) {
        emit statusChanged(tr("Generating..."));
    } else if (kind == QLatin1String("process_generating")) {
        const int p = progressPercent(
            msg.value(QStringLiteral("output")).toObject().value(QStringLiteral("data")).toArray());
        if (p >= 0) {
            emit progressChanged(p);
            emit statusChanged(tr("Generating... %1 %").arg(p));
        }
    }
}

void MidiComposerBackend::downloadNext(QList<QUrl> urls, QList<QByteArray> done) {
    if (urls.isEmpty()) {
        _running = false;
        emit progressChanged(100);
        emit finished(done, _timer.elapsed(), _seed);
        return;
    }
    const QUrl url = urls.takeFirst();
    _client->download(url, [this, urls, done](bool ok, const QByteArray &bytes, const QString &error) mutable {
        if (!_running) {
            return;
        }
        if (!ok) {
            fail(tr("Download failed: %1").arg(error));
            return;
        }
        done.append(bytes);
        downloadNext(urls, done);
    });
}

void MidiComposerBackend::fail(const QString &error) {
    _running = false;
    _client->cancel();
    emit failed(error);
}

void MidiComposerBackend::cancel() {
    if (!_running) {
        return;
    }
    _running = false;
    _client->cancel();
}
