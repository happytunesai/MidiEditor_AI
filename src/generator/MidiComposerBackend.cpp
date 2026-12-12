#include "MidiComposerBackend.h"

#include "GeneratorLog.h"
#include "GradioClient.h"

#include <QJsonDocument>
#include <QRegularExpression>

#include <memory>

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

// A slider's maximum from the server's /config; one below 1 is not the
// Space's (the requests are bounded by it, from 1 up): the fallback stands in.
int maximumOf(const QJsonObject &component, int fallback) {
    const QJsonValue v =
        component.value(QStringLiteral("props")).toObject().value(QStringLiteral("maximum"));
    const int m = v.isDouble() ? v.toInt(fallback) : fallback;
    return m >= 1 ? m : fallback;
}

} // namespace

MidiComposerBackend::MidiComposerBackend(QObject *parent)
    : QObject(parent), _client(new GradioClient(this)), _lookup(new GradioClient(this)) {
    _client->setRootUrl(QUrl(QString::fromLatin1(kDefaultUrl)));
    _lookup->setRootUrl(_client->rootUrl());
    // a run that waits for a waking Space says so instead of looking stuck
    connect(_client, &GradioClient::retrying, this, [this](const UiText &text) {
        if (_running) {
            emit statusChanged(text);
        }
    });
}

void MidiComposerBackend::setRootUrl(const QUrl &root) {
    if (root != _client->rootUrl()) {
        _client->setRootUrl(root);
        _lookup->setRootUrl(root);
        _schema = Schema(); // another server: re-read its schema
    }
}

QUrl MidiComposerBackend::rootUrl() const {
    return _client->rootUrl();
}

void MidiComposerBackend::setToken(const QString &token) {
    _client->setToken(token);
    _lookup->setToken(token);
}

QString MidiComposerBackend::spaceId() const {
    return GradioClient::baseOf(_client->rootUrl()) == QLatin1String(kDefaultUrl)
        ? QString::fromLatin1(kSpaceId) : QString();
}

const MidiComposerBackend::Schema &MidiComposerBackend::schema() const {
    return _schema;
}

GradioClient *MidiComposerBackend::client() const {
    return _lookup;
}

bool MidiComposerBackend::failureIsQuota() const {
    return _failedForQuota;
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
        s.error = UiText::translate("MidiComposerBackend", "The Space no longer offers the expected functions "
                     "(lambda, lambda_1, run, finish_run) - its API has changed.");
        return s;
    }
    const QList<QJsonObject> inputs = GradioClient::inputComponentsOf(config, s.fnRun);
    if (inputs.size() != kRunInputCount) {
        s.error = UiText::translate("MidiComposerBackend", "The Space's generate function has changed (%1 inputs, expected %2).")
                      .arg(inputs.size()).arg(kRunInputCount);
        return s;
    }
    for (int i = 0; i < kRunInputCount; ++i) {
        const QString type = inputs[i].value(QStringLiteral("type")).toString();
        if (type != QLatin1String(kRunInputTypes[i])) {
            // The type name is the server's text: a short piece of it is enough.
            s.error = UiText::translate("MidiComposerBackend", "The Space's generate function has changed (input %1 is a %2, "
                         "expected a %3).")
                          .arg(i).arg(type.simplified().left(40)).arg(QString::fromLatin1(kRunInputTypes[i]));
            return s;
        }
    }
    const QList<QJsonObject> finishInputs = GradioClient::inputComponentsOf(config, s.fnFinish);
    if (finishInputs.size() != 2) {
        s.error = UiText::translate("MidiComposerBackend", "The Space's result function has changed (%1 inputs, expected 2).")
                      .arg(finishInputs.size());
        return s;
    }
    // The outputs are read by position as well: a Space that adds or moves
    // one must be refused here, with this message, and not end in a variant
    // that cannot be converted.
    bool finishListed = false;
    s.finishFiles = GradioClient::fileOutputsOf(config, s.fnFinish, &finishListed);
    if (finishListed && s.finishFiles.isEmpty()) {
        s.error = UiText::translate("MidiComposerBackend", "The Space's result function has changed (it returns no files).");
        return s;
    }
    bool runListed = false;
    const QList<QJsonObject> runOutputs = GradioClient::outputComponentsOf(config, s.fnRun, &runListed);
    if (runListed) {
        // the seed comes back in the component that took it in (input 16)
        s.seedOutput = -1;
        const int seedId = inputs[16].value(QStringLiteral("id")).toInt(-1);
        for (int i = 0; i < runOutputs.size() && seedId >= 0; ++i) {
            if (runOutputs.at(i).value(QStringLiteral("id")).toInt(-2) == seedId) {
                s.seedOutput = i;
                break;
            }
        }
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
        s.error = UiText::translate("MidiComposerBackend", "The Space lists no models.");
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
                // (in 64 bits: the server's count times 100 may not fit an int)
                const qint64 scaled = qint64(d.at(0).toInt()) * 100 / total;
                percent = int(qBound(qint64(0), scaled, qint64(100)));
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

UiText MidiComposerBackend::resolveRequest(Request &r, const Schema &s) {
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
        return UiText::translate("MidiComposerBackend", "Unknown model \"%1\". Models: %2.").arg(r.model).arg(listed(s.models));
    }
    if (r.mode != Mode::Compose) {
        return UiText();
    }
    for (int program : r.instrumentPrograms) {
        if (program < 0 || program >= s.instruments.size()) {
            return UiText::translate("MidiComposerBackend", "Instrument program %1 is out of range (0-%2, General MIDI order).")
                .arg(program).arg(s.instruments.size() - 1);
        }
        const QString name = s.instruments.at(program);
        if (!r.instruments.contains(name)) {
            r.instruments.append(name);
        }
    }
    r.instrumentPrograms.clear();
    if (r.instruments.size() > 15) {
        return UiText::translate("MidiComposerBackend", "At most 15 instruments (got %1).").arg(r.instruments.size());
    }
    for (const QString &name : r.instruments) {
        if (!s.instruments.contains(name)) {
            return UiText::translate("MidiComposerBackend", "Unknown instrument \"%1\".").arg(name);
        }
    }
    if (!s.drumKits.isEmpty() && !s.drumKits.contains(r.drumKit)) {
        return UiText::translate("MidiComposerBackend", "Unknown drum kit \"%1\". Drum kits: %2.").arg(r.drumKit).arg(listed(s.drumKits));
    }
    if (!s.timeSignatures.isEmpty() && !s.timeSignatures.contains(r.timeSignature)) {
        return UiText::translate("MidiComposerBackend", "Unknown time signature \"%1\". Accepted: %2.")
            .arg(r.timeSignature).arg(listed(s.timeSignatures));
    }
    if (!s.keySignatures.isEmpty() && !s.keySignatures.contains(r.keySignature)) {
        return UiText::translate("MidiComposerBackend", "Unknown key \"%1\". Accepted: %2.").arg(r.keySignature).arg(listed(s.keySignatures));
    }
    return UiText();
}

void MidiComposerBackend::loadSchema(std::function<void(bool, const UiText &)> done) {
    readSchema(_lookup, std::move(done));
}

void MidiComposerBackend::readSchema(GradioClient *client, std::function<void(bool, const UiText &)> done) {
    const QUrl asked = client->rootUrl();
    client->fetchConfig([this, client, asked, done](bool ok, const QJsonObject &config, const UiText &error) {
        if (client->rootUrl() != asked) {
            // The server was changed while its configuration was on the way:
            // the old server's schema must not stand for the new one. Dropped
            // like a cancelled request - a read of the new server reports.
            return;
        }
        if (!ok) {
            done(false, UiText::translate("MidiComposerBackend", "Could not read the Space's configuration: %1").arg(error)
                            .withKind(error.kind(), error.httpStatus()));
            return;
        }
        const Schema schema = parseSchema(config);
        // A lookup that comes back while a run is going leaves the run's
        // schema alone: the run read its own just before it started.
        if (client == _client || !_running) {
            _schema = schema;
            if (_schema.valid) {
                _client->setApiPrefix(_schema.apiPrefix);
            }
        }
        done(schema.valid, schema.error);
    });
}

void MidiComposerBackend::start(const Request &request) {
    if (_running) {
        return;
    }
    _failedForQuota = false;
    _running = true;
    _timer.start();
    emit progressChanged(-1);
    emit statusChanged(UiText::translate("MidiComposerBackend", "Reading the Space's configuration..."));
    // The schema is re-read for every session: a Space can be updated any
    // time, and the positional inputs make a stale schema a silent failure.
    readSchema(_client, [this, request](bool ok, const UiText &error) {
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

void MidiComposerBackend::runSession(const Request &requestIn) {
    Request request = requestIn;
    const UiText invalid = resolveRequest(request, _schema);
    if (!invalid.isEmpty()) {
        fail(invalid);
        return;
    }
    _session = GradioClient::newSessionHash();
    _seed = -1;
    const bool compose = request.mode == Mode::Compose;

    auto runAndFinish = [this, request](const QString &promptPath) {
        emit statusChanged(UiText::translate("MidiComposerBackend", "Waiting for the GPU..."));
        _client->predict(
            _schema.fnRun, buildRunData(request, _schema, promptPath), _session,
            [this](const QJsonObject &msg) { onQueueMessage(msg); },
            [this, request](bool ok, const QJsonArray &runData, const UiText &error) {
                if (!_running) {
                    return;
                }
                if (!ok) {
                    fail(error, _client->failureIsQuota());
                    return;
                }
                // run's outputs: [State, State, seed, js message] - the seed
                // the Space really used, also when it picked a random one.
                const int seedAt = _schema.seedOutput;
                if (seedAt >= 0 && runData.size() > seedAt && runData.at(seedAt).isDouble()) {
                    _seed = qint64(runData.at(seedAt).toDouble());
                }
                emit statusChanged(UiText::translate("MidiComposerBackend", "Collecting the variants..."));
                collectVariants(request.model.isEmpty() ? _schema.defaultModel : request.model, 0);
            });
    };

    auto setModeThenRun = [this, compose, runAndFinish](const QString &promptPath) {
        _client->predict(compose ? _schema.fnCompose : _schema.fnContinue, QJsonArray(), _session,
                         nullptr,
                         [this, runAndFinish, promptPath](bool ok, const QJsonArray &,
                                                          const UiText &error) {
                             if (!_running) {
                                 return;
                             }
                             if (!ok) {
                                 fail(error, _client->failureIsQuota());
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
        fail(UiText::translate("MidiComposerBackend", "There is no prompt material to continue."));
        return;
    }
    emit statusChanged(UiText::translate("MidiComposerBackend", "Uploading the prompt..."));
    _client->upload(request.promptSmf, QStringLiteral("prompt.mid"),
                    [this, setModeThenRun](bool ok, const QString &path, const UiText &error) {
                        if (!_running) {
                            return;
                        }
                        if (!ok) {
                            fail(UiText::translate("MidiComposerBackend", "Upload failed: %1").arg(error)
                                     .withKind(error.kind(), error.httpStatus()),
                                 _client->failureIsQuota());
                            return;
                        }
                        setModeThenRun(path);
                    });
}

void MidiComposerBackend::collectVariants(const QString &model, int attempt) {
    _client->predict(
        _schema.fnFinish, QJsonArray{model, QJsonValue::Null}, _session, nullptr,
        [this, model, attempt](bool ok, const QJsonArray &data, const UiText &error) {
            if (!_running) {
                return;
            }
            if (!ok) {
                // The GPU step is done and its quota spent; finish_run only
                // hands over what the session holds. A failure in passing (no
                // answer, a 5xx) is worth another try - a client error or an
                // error the Space itself reports is not.
                const int delay = _client->failureIsTransient() ? GradioClient::retryDelayMs(attempt) : -1;
                if (delay >= 0) {
                    qCInfo(generatorLog).noquote() << "space: finish_run failed (status" << _client->failureStatus()
                                                   << ") - try" << attempt + 2 << "in" << delay << "ms";
                    emit statusChanged(UiText::translate("MidiComposerBackend", "Collecting the variants failed - trying again in %1 s...")
                                           .arg(qMax(1, delay / 1000)));
                    _client->later(delay, [this, model, attempt]() {
                        if (_running) {
                            collectVariants(model, attempt + 1);
                        }
                    });
                    return;
                }
                fail(error, _client->failureIsQuota());
                return;
            }
            const QList<QUrl> urls = resultFiles(data, _schema, _client->rootUrl(), _client->apiPrefix());
            if (urls.isEmpty()) {
                fail(UiText::translate("MidiComposerBackend", "The Space returned no MIDI files."));
                return;
            }
            emit statusChanged(UiText::translate("MidiComposerBackend", "Downloading %n variant(s)...", nullptr, int(urls.size())));
            downloadAll(urls);
        });
}

void MidiComposerBackend::onQueueMessage(const QJsonObject &msg) {
    const QString kind = msg.value(QStringLiteral("msg")).toString();
    if (kind == QLatin1String("estimation")) {
        const int rank = msg.value(QStringLiteral("rank")).toInt();
        const int size = msg.value(QStringLiteral("queue_size")).toInt();
        if (rank > 0) {
            emit statusChanged(UiText::translate("MidiComposerBackend", "Queued: position %1 of %2...").arg(rank + 1).arg(size));
        } else {
            emit statusChanged(UiText::translate("MidiComposerBackend", "Waiting for the GPU..."));
        }
    } else if (kind == QLatin1String("process_starts")) {
        emit statusChanged(UiText::translate("MidiComposerBackend", "Generating..."));
    } else if (kind == QLatin1String("process_generating")) {
        const int p = progressPercent(
            msg.value(QStringLiteral("output")).toObject().value(QStringLiteral("data")).toArray());
        if (p >= 0) {
            emit progressChanged(p);
            emit statusChanged(UiText::translate("MidiComposerBackend", "Generating... %1 %").arg(p));
        }
    }
}

QList<QUrl> MidiComposerBackend::resultFiles(const QJsonArray &data, const Schema &schema, const QUrl &root,
                                             const QString &prefix) {
    QList<QUrl> urls;
    const auto take = [&](const QJsonValue &v) {
        if (!v.isObject()) {
            return;
        }
        const QUrl url = GradioClient::fileUrl(v, root, prefix);
        if (url.isValid()) {
            urls.append(url);
        }
    };
    if (schema.finishFiles.isEmpty()) {
        // a server whose /config does not list the outputs: every file object
        for (const QJsonValue &v : data) {
            take(v);
        }
        return urls;
    }
    for (const int at : schema.finishFiles) {
        if (at < data.size()) {
            take(data.at(at));
        }
    }
    return urls;
}

void MidiComposerBackend::downloadAll(const QList<QUrl> &urls) {
    // The files are small and independent: they are fetched together (the
    // network layer spreads them over its connections), each tried again
    // after a failure in passing, and kept in their order. The run's GPU time
    // is spent by now: when only some arrive, the run ends with those.
    const int wanted = int(urls.size());
    _client->downloadAll(urls, [this, wanted](const QList<QByteArray> &files, int lost, const UiText &firstError) {
        if (!_running) {
            return;
        }
        if (files.isEmpty()) {
            fail(UiText::translate("MidiComposerBackend", "Download failed: %1").arg(firstError)
                     .withKind(firstError.kind(), firstError.httpStatus()));
            return;
        }
        _running = false;
        emit progressChanged(100);
        if (lost > 0) {
            qCWarning(generatorLog).noquote() << "space:" << lost << "of" << wanted
                                              << "variant downloads failed -" << firstError.english().left(200);
            // one pass: a "%" in the server's error text must not take a number meant for the sentence
            emit statusChanged(UiText::translate("MidiComposerBackend", "%1 of %n variant(s) could not be downloaded (%2) - the other %3 are kept.", nullptr, wanted)
                                   .arg(lost).arg(firstError).arg(int(files.size())));
        }
        emit finished(files, _timer.elapsed(), _seed);
    });
}

void MidiComposerBackend::fail(const UiText &error, bool quota) {
    _failedForQuota = quota; // read before cancel(): a later request's end changes the client's flag
    _running = false;
    _client->cancel();
    // the kind says it, not the wording (Phase 54): a quota is a quota
    emit failed(quota ? error.withKind(UiErrorKind::Quota)
                      : error.kind() == UiErrorKind::None ? error.withKind(UiErrorKind::Other) : error);
}

void MidiComposerBackend::cancel() {
    if (!_running) {
        return;
    }
    _running = false;
    _client->cancel();
}
