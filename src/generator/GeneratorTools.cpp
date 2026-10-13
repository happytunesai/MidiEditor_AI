#include "GeneratorTools.h"

#include "../gui/MainWindow.h"

#include <QCoreApplication>
#include <QRegularExpression>
#include <QTimer>

#include <climits>
#include <memory>

namespace {

const QString kGenerate = QStringLiteral("generate_midi");
const QString kGetVariant = QStringLiteral("get_generated_variant");
const QString kApply = QStringLiteral("apply_generated_variant");

QJsonObject failure(const QString &error) {
    QJsonObject r;
    r[QStringLiteral("success")] = false;
    r[QStringLiteral("error")] = error;
    return r;
}

QJsonObject nullable(const QJsonObject &schema, const QString &description) {
    return QJsonObject{{"anyOf", QJsonArray{schema, QJsonObject{{"type", "null"}}}},
                       {"description", description}};
}

QJsonObject makeTool(const QString &name, const QString &description, const QJsonObject &properties) {
    QJsonArray required;
    for (auto it = properties.constBegin(); it != properties.constEnd(); ++it) {
        required.append(it.key()); // strict mode: every key; optional = anyOf[..., null]
    }
    QJsonObject params;
    params["type"] = QStringLiteral("object");
    params["properties"] = properties;
    params["required"] = required;
    params["additionalProperties"] = false;
    QJsonObject fn;
    fn["name"] = name;
    fn["description"] = description;
    fn["strict"] = true;
    fn["parameters"] = params;
    QJsonObject tool;
    tool["type"] = QStringLiteral("function");
    tool["function"] = fn;
    return tool;
}

bool isNull(const QJsonValue &v) {
    return v.isNull() || v.isUndefined();
}

} // namespace

bool GeneratorTools::enabled() {
    return GeneratorService::aiToolsEnabled();
}

bool GeneratorTools::handles(const QString &toolName) {
    return toolName == kGenerate || toolName == kGetVariant || toolName == kApply;
}

bool GeneratorTools::isAsync(const QString &toolName) {
    return toolName == kGenerate;
}

QJsonArray GeneratorTools::schemas() {
    QJsonArray tools;
    {
        QJsonObject p;
        p["mode"] = QJsonObject{
            {"type", "string"}, {"enum", QJsonArray{"continue", "compose"}},
            {"description", "continue = the model continues music of this document (the prompt); "
                            "compose = new music from a frame (instruments, drums, tempo, meter, key)."}};
        p["promptSource"] = nullable(
            QJsonObject{{"type", "string"}, {"enum", QJsonArray{"bars_before", "selection", "range"}}},
            "continue: bars_before (default) = the `bars` bars before atTick; selection = the "
            "selected notes; range = startTick..endTick.");
        p["bars"] = nullable(QJsonObject{{"type", "integer"}},
                             "continue/bars_before: how many bars feed the prompt (default 8).");
        p["atTick"] = nullable(QJsonObject{{"type", "integer"}},
                               "continue/bars_before: continue from this tick (default: the cursor).");
        p["startTick"] = nullable(QJsonObject{{"type", "integer"}}, "continue/range: prompt start.");
        p["endTick"] = nullable(QJsonObject{{"type", "integer"}}, "continue/range: prompt end.");
        p["trackIndexes"] = nullable(
            QJsonObject{{"type", "array"}, {"items", QJsonObject{{"type", "integer"}}}},
            "continue: only these tracks feed the prompt (and are continued). null = all audible tracks.");
        p["instruments"] = nullable(
            QJsonObject{{"type", "array"}, {"items", QJsonObject{{"type", "integer"}}}},
            "compose: General MIDI program numbers 0-127, at most 15. null/empty = the model chooses.");
        p["drumKit"] = nullable(
            QJsonObject{{"type", "string"},
                        {"enum", QJsonArray{"None", "Standard", "Room", "Power", "Electric", "TR-808",
                                            "Jazz", "Blush", "Orchestra"}}},
            "compose: drum kit (default None).");
        p["bpm"] = nullable(QJsonObject{{"type", "integer"}}, "compose: tempo, 0 = auto (default).");
        p["timeSignature"] = nullable(QJsonObject{{"type", "string"}},
                                      "compose: e.g. \"4/4\", \"3/4\", \"6/8\"; default auto.");
        p["key"] = nullable(QJsonObject{{"type", "string"}},
                            "compose: e.g. \"C\", \"Am\", \"Bb\", \"F#m\"; default auto.");
        p["model"] = nullable(QJsonObject{{"type", "string"}},
                              "Model variant by its exact name (see the MidiCreator guide); null = default.");
        p["length"] = nullable(QJsonObject{{"type", "integer"}},
                               "MIDI events to generate, 16-1024 (default 256).");
        p["temperature"] = nullable(QJsonObject{{"type", "number"}},
                                    "0.1-1.2 (default 1.0): lower = closer to the prompt/style.");
        p["topP"] = nullable(QJsonObject{{"type", "number"}}, "0.1-1.0 (default 0.95).");
        p["topK"] = nullable(QJsonObject{{"type", "integer"}}, "1-128 (default 20).");
        p["seed"] = nullable(QJsonObject{{"type", "integer"}},
                             "Reproducibility: the same seed + settings + prompt give the same 8 "
                             "variants. null = random (the result reports the seed used).");
        tools.append(makeTool(
            kGenerate,
            "EXPERIMENTAL MidiCreator: generate 8 variants with a MIDI-generation model (not a "
            "language model - it has NO text input). Steer it with the music you give it "
            "(mode continue) or the frame (mode compose), following the MidiCreator guide "
            "(MCP: resource midi://midicreator-guide). Takes about 6-30 s and spends the "
            "user's GPU quota - inspect the variants before running it again. Returns jobId, "
            "seed and a summary per variant; nothing is changed in the document.",
            p));
    }
    {
        QJsonObject p;
        p["jobId"] = QJsonObject{{"type", "integer"}, {"description", "From generate_midi."}};
        p["variant"] = QJsonObject{{"type", "integer"}, {"description", "1-8."}};
        p["maxNotes"] = nullable(QJsonObject{{"type", "integer"}}, "Default 200.");
        tools.append(makeTool(
            kGetVariant,
            "EXPERIMENTAL MidiCreator: the notes of one generated variant (bar, tick, channel, "
            "pitch name, velocity, duration). Continue jobs list only the NEW notes, at the "
            "document ticks and channels an insert would use. Read-only.",
            p));
    }
    {
        QJsonObject p;
        p["jobId"] = QJsonObject{{"type", "integer"}, {"description", "From generate_midi."}};
        p["variant"] = QJsonObject{{"type", "integer"}, {"description", "1-8."}};
        p["mode"] = QJsonObject{
            {"type", "string"}, {"enum", QJsonArray{"insert", "new_document"}},
            {"description", "insert (continue jobs): the new notes become new tracks of the prompt's "
                            "document on the prompt's channels, ONE undo step, instruments unchanged. "
                            "new_document: the variant opens as a new tab (the active document)."}};
        tools.append(makeTool(
            kApply,
            "EXPERIMENTAL MidiCreator: use a generated variant - insert it into the document the "
            "prompt came from, or open it as a new document.",
            p));
    }
    return tools;
}

QString GeneratorTools::normalizeKey(const QString &key) {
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

QString GeneratorTools::requestFromArgs(const QJsonObject &args, MidiComposerBackend::Request *r,
                                        GeneratorService::PromptSpec *spec) {
    auto string = [&](const char *key, const QString &fallback) {
        const QJsonValue v = args.value(QLatin1String(key));
        return v.isString() && !v.toString().trimmed().isEmpty() ? v.toString().trimmed() : fallback;
    };
    auto integer = [&](const char *key, int fallback, int lo, int hi) {
        const QJsonValue v = args.value(QLatin1String(key));
        return isNull(v) || !v.isDouble() ? fallback : qBound(lo, v.toInt(fallback), hi);
    };
    auto number = [&](const char *key, double fallback, double lo, double hi) {
        const QJsonValue v = args.value(QLatin1String(key));
        return isNull(v) || !v.isDouble() ? fallback : qBound(lo, v.toDouble(), hi);
    };

    const QString mode = string("mode", QString());
    if (mode == QLatin1String("continue")) {
        r->mode = MidiComposerBackend::Mode::Continue;
    } else if (mode == QLatin1String("compose")) {
        r->mode = MidiComposerBackend::Mode::Compose;
    } else {
        return QStringLiteral("mode must be \"continue\" or \"compose\".");
    }

    const QString source = string("promptSource", QStringLiteral("bars_before"));
    if (source == QLatin1String("bars_before")) {
        spec->source = GeneratorService::PromptSpec::Source::BarsBefore;
    } else if (source == QLatin1String("selection")) {
        spec->source = GeneratorService::PromptSpec::Source::Selection;
    } else if (source == QLatin1String("range")) {
        spec->source = GeneratorService::PromptSpec::Source::Range;
    } else {
        return QStringLiteral("promptSource must be \"bars_before\", \"selection\" or \"range\".");
    }
    spec->bars = integer("bars", 8, 1, 64);
    spec->atTick = integer("atTick", -1, -1, INT_MAX);
    spec->startTick = integer("startTick", -1, -1, INT_MAX);
    spec->endTick = integer("endTick", -1, -1, INT_MAX);
    spec->trackIndexes.clear();
    for (const QJsonValue &v : args.value(QStringLiteral("trackIndexes")).toArray()) {
        spec->trackIndexes.append(v.toInt(-1));
    }
    if (spec->source == GeneratorService::PromptSpec::Source::Range
            && r->mode == MidiComposerBackend::Mode::Continue
            && (spec->startTick < 0 || spec->endTick <= spec->startTick)) {
        return QStringLiteral("promptSource \"range\" needs startTick < endTick.");
    }

    r->instrumentPrograms.clear();
    r->instruments.clear();
    for (const QJsonValue &v : args.value(QStringLiteral("instruments")).toArray()) {
        const int program = v.toInt(-1);
        if (!v.isDouble() || program < 0 || program > 127) {
            return QStringLiteral("instruments are General MIDI program numbers 0-127.");
        }
        if (!r->instrumentPrograms.contains(program)) {
            r->instrumentPrograms.append(program);
        }
    }
    if (r->instrumentPrograms.size() > 15) {
        return QStringLiteral("At most 15 instruments.");
    }
    r->drumKit = string("drumKit", QStringLiteral("None"));
    r->bpm = integer("bpm", 0, 0, 255);
    r->timeSignature = string("timeSignature", QStringLiteral("auto"));
    r->keySignature = normalizeKey(string("key", QStringLiteral("auto")));
    r->model = string("model", QString());
    r->generateEvents = integer("length", 256, 16, 1024);
    r->temperature = number("temperature", 1.0, 0.1, 1.2);
    r->topP = number("topP", 0.95, 0.1, 1.0);
    r->topK = integer("topK", 20, 1, 128);
    const QJsonValue seed = args.value(QStringLiteral("seed"));
    if (isNull(seed) || !seed.isDouble()) {
        r->seed = -1;
    } else {
        const qint64 value = qint64(seed.toDouble());
        r->seed = value < 0 ? 0 : (value > 2147483647 ? 2147483647 : value);
    }
    r->allowControllers = false;
    return QString();
}

QJsonObject GeneratorTools::execute(const QString &toolName, const QJsonObject &args, MidiFile *file,
                                    MainWindow *mainWindow, const QString &actor) {
    Q_UNUSED(file);
    if (mainWindow && mainWindow->isShuttingDown()) {
        return failure(QStringLiteral("The editor is shutting down."));
    }
    GeneratorService *service = GeneratorService::instance();
    const int jobId = args.value(QStringLiteral("jobId")).toInt(0);
    const int variant = args.value(QStringLiteral("variant")).toInt(0);
    if (toolName == kGetVariant) {
        const GeneratorService::Job *job = service->job(jobId);
        if (!job) {
            return failure(QStringLiteral("Unknown jobId %1 - only the last few jobs are kept.").arg(jobId));
        }
        if (job->running) {
            return failure(QStringLiteral("Job %1 is still running.").arg(jobId));
        }
        const QJsonValue maxNotes = args.value(QStringLiteral("maxNotes"));
        return GeneratorService::variantNotes(*job, variant - 1,
                                              isNull(maxNotes) ? 200 : maxNotes.toInt(200));
    }
    if (toolName == kApply) {
        const QString mode = args.value(QStringLiteral("mode")).toString();
        if (mode == QLatin1String("insert")) {
            return service->insertVariant(jobId, variant - 1, actor);
        }
        if (mode == QLatin1String("new_document")) {
            return service->openVariant(jobId, variant - 1, mainWindow);
        }
        return failure(QStringLiteral("mode must be \"insert\" or \"new_document\"."));
    }
    return failure(QStringLiteral("%1 is asynchronous.").arg(toolName));
}

std::function<void()> GeneratorTools::executeAsync(const QString &toolName, const QJsonObject &args,
                                                   MidiFile *file, const QString &actor,
                                                   std::function<void(const QJsonObject &)> done) {
    // Errors before the run starts are delivered on the next event-loop pass
    // as well: the caller never sees done() inside this call.
    auto deliverLater = [done](const QJsonObject &result) {
        QTimer::singleShot(0, QCoreApplication::instance(), [done, result]() { done(result); });
        return std::function<void()>([]() {});
    };
    if (toolName != kGenerate) {
        return deliverLater(failure(QStringLiteral("%1 is not asynchronous.").arg(toolName)));
    }
    MidiComposerBackend::Request request;
    GeneratorService::PromptSpec spec;
    const QString invalid = requestFromArgs(args, &request, &spec);
    if (!invalid.isEmpty()) {
        return deliverLater(failure(invalid));
    }
    MidiSnippet::Result prompt;
    if (request.mode == MidiComposerBackend::Mode::Continue) {
        prompt = GeneratorService::buildPrompt(file, spec);
        if (!prompt.ok) {
            return deliverLater(failure(prompt.error));
        }
    }
    GeneratorService *service = GeneratorService::instance();
    auto pending = std::make_shared<bool>(true);
    QString startError;
    const int jobId = service->start(
        request, prompt, file, actor,
        [done, pending](const GeneratorService::Job &job) {
            if (!*pending) {
                return;
            }
            *pending = false;
            QJsonObject result;
            if (!job.error.isEmpty()) {
                result = failure(job.error);
                result[QStringLiteral("jobId")] = job.id;
            } else {
                result = GeneratorService::jobSummary(job);
                result[QStringLiteral("success")] = true;
                result[QStringLiteral("next")] = QStringLiteral(
                    "Check promising variants with get_generated_variant, then "
                    "apply_generated_variant(jobId, variant, \"insert\" or \"new_document\").");
            }
            done(result);
        },
        &startError);
    if (!jobId) {
        *pending = false;
        return deliverLater(failure(startError));
    }
    return [pending, service, jobId]() {
        if (!*pending) {
            return;
        }
        *pending = false;
        if (service->runningJobId() == jobId) {
            service->cancel();
        }
    };
}
