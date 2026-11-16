#include "TranscribeTools.h"

#include "GeneratorTools.h"
#include "MuScriptorTokens.h"
#include "NativeDevice.h"
#include "NativeModels.h"

#include "../AppPaths.h"
#include "../gui/MainWindow.h"

#include <QCoreApplication>
#include <QFileInfo>
#include <QSettings>
#include <QTimer>

#include <memory>

namespace {

const QString kTranscribe = QStringLiteral("transcribe_audio");
const QString kOptions = QStringLiteral("get_transcription_options");

QJsonObject failure(const QString &error) {
    QJsonObject r;
    r[QStringLiteral("success")] = false;
    r[QStringLiteral("error")] = error;
    return r;
}

QJsonObject nullable(const QJsonObject &schema, const QString &description) {
    return QJsonObject{{"anyOf", QJsonArray{schema, QJsonObject{{"type", "null"}}}}, {"description", description}};
}

QJsonObject makeTool(const QString &name, const QString &description, const QJsonObject &properties) {
    QJsonArray required;
    for (auto it = properties.constBegin(); it != properties.constEnd(); ++it) required.append(it.key());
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

QJsonArray instrumentNames() {
    QJsonArray names;
    for (const MuScriptorTokens::Instrument &i : MuScriptorTokens::instruments()) names.append(i.id);
    return names;
}

/** The model a job runs with: the one named, else the Transcribe tab's, else the first installed. */
QString resolveModel(const QString &wanted, QString *error) {
    const QList<NativeModels::Model> models = NativeModels::transcribers();
    if (models.isEmpty()) {
        *error = QStringLiteral("No transcription model is installed (Transcribe tab > Models...: add the folder of a "
                                "MuScriptor export).");
        return QString();
    }
    if (!wanted.isEmpty()) {
        for (const NativeModels::Model &m : models)
            if (m.name == wanted) return m.name;
        QStringList names;
        for (const NativeModels::Model &m : models) names << m.name;
        *error = QStringLiteral("Unknown transcription model \"%1\". Installed: %2.").arg(wanted, names.join(QStringLiteral(", ")));
        return QString();
    }
    const QString saved = AppPaths::settings()->value(QStringLiteral("Generator/transcribe_model")).toString();
    for (const NativeModels::Model &m : models)
        if (m.name == saved) return m.name;
    return models.first().name;
}

} // namespace

void TranscribeTools::install() {
    GeneratorTools::Extension extension;
    extension.handles = &TranscribeTools::handles;
    extension.isAsync = &TranscribeTools::isAsync;
    extension.schemas = &TranscribeTools::schemas;
    extension.execute = [](const QString &toolName, const QJsonObject &args, MidiFile *, MainWindow *, const QString &) {
        return TranscribeTools::execute(toolName, args);
    };
    extension.executeAsync = [](const QString &toolName, const QJsonObject &args, MidiFile *, MainWindow *mainWindow,
                                const QString &actor, std::function<void(const QJsonObject &)> done) {
        return TranscribeTools::executeAsync(toolName, args, mainWindow, actor, std::move(done));
    };
    GeneratorTools::setExtension(extension);
}

bool TranscribeTools::handles(const QString &toolName) {
    return toolName == kTranscribe || toolName == kOptions;
}

bool TranscribeTools::isAsync(const QString &toolName) {
    return toolName == kTranscribe;
}

QJsonArray TranscribeTools::schemas() {
    QJsonArray tools;
    tools.append(makeTool(
        kOptions,
        "EXPERIMENTAL audio transcription: what transcribe_audio can use on this PC - the installed "
        "transcription models, whether the beat tracker (tempo and bars) is installed, processor or graphics "
        "card, the instrument names, and whether a transcription is running. Call it before transcribe_audio.",
        QJsonObject()));

    QJsonObject p;
    p["audioPath"] = QJsonObject{
        {"type", "string"},
        {"description", "Absolute path of the recording on this PC (wav, mp3, flac, ogg, m4a ...), at most 60 minutes."}};
    p["model"] = nullable(QJsonObject{{"type", "string"}},
                          "A transcription model by its exact name (get_transcription_options); null = the one "
                          "chosen in the Transcribe tab. The small model is fast, the medium one finds more of the "
                          "bass and drums and fewer stray instruments.");
    p["instruments"] = nullable(
        QJsonObject{{"type", "array"}, {"items", QJsonObject{{"type", "string"}, {"enum", instrumentNames()}}}},
        "null/empty = the model decides which instruments it hears. A list is a HARD LIMIT: no other instrument "
        "can come out. Naming the instruments that really play is the strongest lever - without it a dense "
        "recording can come out as one piano track.");
    p["tempo"] = nullable(QJsonObject{{"type", "string"}, {"enum", QJsonArray{"detect", "fixed"}}},
                          "detect (default) = tempo, time signature and bar lines from a beat tracker: the notes "
                          "are moved onto the beats by the few ms they lag and the music is delayed by a part of a "
                          "bar so bar lines fall on downbeats. fixed = the recording's own time at `bpm`, nothing "
                          "moved (second 12.34 of the recording = second 12.34 of the file).");
    p["bpm"] = nullable(QJsonObject{{"type", "number"}},
                        "fixed: the tempo, 20-400 (default 120). detect: only used when no beat is found.");
    p["tempoChanges"] = nullable(QJsonObject{{"type", "string"}, {"enum", QJsonArray{"auto", "follow", "one"}}},
                                 "detect: auto (default) = one tempo for a steady song, a tempo map for one that "
                                 "drifts; follow = always a tempo map; one = always one tempo.");
    p["beatsPerBar"] = nullable(QJsonObject{{"type", "integer"}},
                                "detect: quarter beats in a bar (2-7) when the detected time signature is wrong; "
                                "null = detect it.");
    p["quantize"] = nullable(QJsonObject{{"type", "boolean"}},
                             "detect: snap note starts and ends onto the subdivision of the beat they sit on "
                             "(default false - the performance's timing is kept).");
    p["quantizeStrength"] = nullable(QJsonObject{{"type", "number"}},
                                     "quantize: how far towards the grid, 0-1 (default 1 = all the way; 0.5 keeps "
                                     "half of the performance's feel).");
    p["openAsTab"] = nullable(QJsonObject{{"type", "boolean"}},
                              "Open the result as a new, untitled tab (default true). false = only the report.");
    tools.append(makeTool(
        kTranscribe,
        "EXPERIMENTAL audio transcription: turns a recording into MIDI with the MuScriptor model, on this PC "
        "(nothing is uploaded), one track per instrument, and opens it as a new tab. Takes about a seventh of the "
        "recording's length on a graphics card and about its length on the processor - tell the user before a "
        "long one. The model hears no dynamics (every note velocity 100) and no pitch bends. Only recordings the "
        "user has the rights to. Returns the tracks with their note counts, tempo and bars, and hints.",
        p));
    return tools;
}

QString TranscribeTools::requestFromArgs(const QJsonObject &args, TranscribeService::Request *request, bool *openAsTab) {
    TranscribeService::Request r;
    r.audioPath = args.value(QStringLiteral("audioPath")).toString().trimmed();
    if (r.audioPath.isEmpty()) return QStringLiteral("audioPath is required (an absolute path on this PC).");
    if (!QFileInfo(r.audioPath).isAbsolute()) return QStringLiteral("audioPath must be an absolute path.");
    r.model = args.value(QStringLiteral("model")).toString().trimmed();

    const QJsonValue list = args.value(QStringLiteral("instruments"));
    if (!isNull(list)) {
        if (!list.isArray()) return QStringLiteral("instruments must be a list of instrument names or null.");
        QStringList unknown;
        for (const QJsonValue &v : list.toArray()) {
            const QString id = v.toString().trimmed().toLower().replace(QLatin1Char(' '), QLatin1Char('_'));
            bool known = false;
            for (const MuScriptorTokens::Instrument &i : MuScriptorTokens::instruments()) known = known || i.id == id;
            if (!known) unknown << v.toString();
            else if (!r.instruments.contains(id)) r.instruments << id;
        }
        if (!unknown.isEmpty())
            return QStringLiteral("Unknown instrument(s): %1. See get_transcription_options for the names.")
                .arg(unknown.join(QStringLiteral(", ")));
    }

    const QString tempo = args.value(QStringLiteral("tempo")).toString();
    if (!tempo.isEmpty() && tempo != QLatin1String("detect") && tempo != QLatin1String("fixed"))
        return QStringLiteral("tempo must be \"detect\" or \"fixed\".");
    r.tempo = tempo == QLatin1String("fixed") ? TranscribeService::Request::Tempo::Fixed
                                               : TranscribeService::Request::Tempo::Detect;
    const QJsonValue bpm = args.value(QStringLiteral("bpm"));
    if (!isNull(bpm)) {
        if (!bpm.isDouble() || bpm.toDouble() < 20.0 || bpm.toDouble() > 400.0) return QStringLiteral("bpm must be 20-400.");
        r.bpm = bpm.toDouble();
    }
    const QString changes = args.value(QStringLiteral("tempoChanges")).toString();
    if (changes == QLatin1String("follow")) r.tempoMap = 1;
    else if (changes == QLatin1String("one")) r.tempoMap = 0;
    else if (!changes.isEmpty() && changes != QLatin1String("auto"))
        return QStringLiteral("tempoChanges must be \"auto\", \"follow\" or \"one\".");
    const QJsonValue bars = args.value(QStringLiteral("beatsPerBar"));
    if (!isNull(bars)) {
        if (!bars.isDouble() || bars.toInt() < 2 || bars.toInt() > 7) return QStringLiteral("beatsPerBar must be 2-7 or null.");
        r.beatsPerBar = bars.toInt();
    }
    r.quantize = args.value(QStringLiteral("quantize")).toBool(false);
    const QJsonValue strength = args.value(QStringLiteral("quantizeStrength"));
    if (!isNull(strength)) {
        if (!strength.isDouble() || strength.toDouble() < 0.0 || strength.toDouble() > 1.0)
            return QStringLiteral("quantizeStrength must be 0-1 or null.");
        r.quantizeStrength = strength.toDouble();
    }
    *openAsTab = isNull(args.value(QStringLiteral("openAsTab"))) || args.value(QStringLiteral("openAsTab")).toBool(true);
    *request = r;
    return QString();
}

QJsonObject TranscribeTools::resultJson(const TranscribeService::Result &result) {
    QJsonObject r;
    r[QStringLiteral("success")] = true;
    r[QStringLiteral("title")] = result.title;
    r[QStringLiteral("notes")] = result.notes;
    QJsonArray tracks;
    for (const TranscribeMidi::Track &t : result.tracks) {
        QJsonObject o;
        o[QStringLiteral("name")] = t.name;
        o[QStringLiteral("channel")] = t.channel;
        o[QStringLiteral("drums")] = t.drums;
        if (!t.drums) o[QStringLiteral("program")] = t.program;
        o[QStringLiteral("notes")] = t.notes;
        tracks.append(o);
    }
    r[QStringLiteral("tracks")] = tracks;
    r[QStringLiteral("audioSeconds")] = qRound(result.audioSeconds * 10.0) / 10.0;
    r[QStringLiteral("elapsedSeconds")] = qRound(result.elapsedSeconds * 10.0) / 10.0;
    r[QStringLiteral("device")] = result.gpu ? QStringLiteral("graphics card") : QStringLiteral("processor");

    QJsonObject tempo;
    tempo[QStringLiteral("detected")] = result.tempoDetected;
    tempo[QStringLiteral("bpm")] = qRound(result.bpm * 100.0) / 100.0;
    if (result.tempoDetected) {
        if (result.beatsPerBar > 0) {
            tempo[QStringLiteral("timeSignature")] = QStringLiteral("%1/4").arg(result.beatsPerBar);
            tempo[QStringLiteral("timeSignatureSure")] = result.meterSure;
            if (result.meterAgreement > 0.0)
                tempo[QStringLiteral("barsThatAgree")] = qRound(result.meterAgreement * 100.0) / 100.0;
        } else {
            tempo[QStringLiteral("timeSignature")] = QJsonValue();
        }
        tempo[QStringLiteral("steady")] = result.steady;
        tempo[QStringLiteral("tempoChanges")] = result.tempoChanges;
        tempo[QStringLiteral("musicStartsLaterBySeconds")] = qRound(result.barOffset * 1000.0) / 1000.0;
        tempo[QStringLiteral("notesMovedBackMs")] = qRound(result.onsetDelay * 10000.0) / 10.0;
        if (result.subdivision > 0) tempo[QStringLiteral("notesSitOnBeatDividedBy")] = result.subdivision;
        tempo[QStringLiteral("quantized")] = result.quantized;
    } else if (!result.tempoNote.isEmpty()) {
        tempo[QStringLiteral("note")] = result.tempoNote;
    }
    r[QStringLiteral("tempo")] = tempo;

    QJsonArray hints;
    if (result.request.instruments.isEmpty() && result.tracks.size() == 1 && !result.tracks.first().drums
        && result.tracks.first().program == 0) {
        hints.append(QStringLiteral("Everything came out as piano. If other instruments play, call transcribe_audio "
                                    "again with `instruments` naming them."));
    }
    if (result.tempoDetected && result.beatsPerBar > 0 && !result.meterSure) {
        hints.append(QStringLiteral("The time signature is only likely (see barsThatAgree). If the bars are wrong, "
                                    "transcribe again with beatsPerBar."));
    }
    if (result.tempoDetected && result.beatsPerBar == 0) {
        hints.append(QStringLiteral("No time signature could be told: bar lines are not aligned to downbeats. Give "
                                    "beatsPerBar if the bars matter."));
    }
    if (result.unfinishedChunks > 0) {
        hints.append(QStringLiteral("%1 passage(s) of 5 s were too dense for the model to finish - notes are missing "
                                    "at their ends.").arg(result.unfinishedChunks));
    }
    if (!result.deviceNote.isEmpty()) hints.append(result.deviceNote);
    hints.append(QStringLiteral("All velocities are 100 (the model hears no dynamics); a transcription is a draft: "
                                "expect wrong and missing notes, check it against the recording."));
    r[QStringLiteral("hints")] = hints;
    return r;
}

QJsonObject TranscribeTools::execute(const QString &toolName, const QJsonObject &args) {
    Q_UNUSED(args);
    if (toolName != kOptions) return failure(QStringLiteral("Unknown tool: %1").arg(toolName));
    QJsonObject r;
    r[QStringLiteral("success")] = true;
    QJsonArray models;
    for (const NativeModels::Model &m : NativeModels::transcribers()) models.append(m.name);
    r[QStringLiteral("models")] = models;
    if (models.isEmpty())
        r[QStringLiteral("note")] = QStringLiteral("No transcription model is installed: the user adds the folder of a "
                                                   "MuScriptor export in the Transcribe tab (Models...).");
    r[QStringLiteral("beatTrackerInstalled")] = !NativeModels::beatTrackerFolder().isEmpty();
    r[QStringLiteral("device")] = NativeDevice::preferred() == NativeDevice::Device::Cuda
                                      ? QStringLiteral("graphics card") : QStringLiteral("processor");
    r[QStringLiteral("instruments")] = instrumentNames();
    r[QStringLiteral("busy")] = TranscribeService::instance()->isBusy();
    r[QStringLiteral("maxMinutes")] = TranscribeService::kMaxMinutes;
    return r;
}

std::function<void()> TranscribeTools::executeAsync(const QString &toolName, const QJsonObject &args,
                                                    MainWindow *mainWindow, const QString &actor,
                                                    std::function<void(const QJsonObject &)> done) {
    // errors before the run starts are delivered on the next event-loop pass as well:
    // the caller never sees done() inside this call
    auto deliverLater = [done](const QJsonObject &result) {
        QTimer::singleShot(0, QCoreApplication::instance(), [done, result]() { done(result); });
        return std::function<void()>([]() {});
    };
    if (toolName != kTranscribe) return deliverLater(failure(QStringLiteral("Unknown tool: %1").arg(toolName)));

    TranscribeService::Request request;
    bool openAsTab = true;
    QString error = requestFromArgs(args, &request, &openAsTab);
    if (error.isEmpty()) request.model = resolveModel(request.model, &error);
    if (!error.isEmpty()) return deliverLater(failure(error));
    request.source = actor.isEmpty() ? QStringLiteral("tool") : actor;   // the tab does not open this job's result

    TranscribeService *service = TranscribeService::instance();
    auto pending = std::make_shared<bool>(true);
    auto connections = std::make_shared<QList<QMetaObject::Connection>>();
    auto finish = [pending, connections, done](const QJsonObject &result) {
        if (!*pending) return;
        *pending = false;
        for (const QMetaObject::Connection &c : *connections) QObject::disconnect(c);
        done(result);
    };
    connections->append(QObject::connect(service, &TranscribeService::finished, service,
        [service, mainWindow, openAsTab, finish]() {
            const TranscribeService::Result &result = service->lastResult();
            QJsonObject r = resultJson(result);
            if (openAsTab && mainWindow) {
                QString openError;
                MidiFile *doc = mainWindow->openGeneratedDocument(result.midi, result.title, &openError);
                if (doc) {
                    r[QStringLiteral("documentIndex")] = mainWindow->documentListIndexOf(doc);
                    r[QStringLiteral("note")] = QStringLiteral("The transcription is open as a new, untitled tab and is now "
                                                               "the active document.");
                } else {
                    r[QStringLiteral("openError")] = openError;
                }
            }
            finish(r);
        }));
    connections->append(QObject::connect(service, &TranscribeService::failed, service,
        [finish](const QString &why) { finish(failure(why)); }));
    connections->append(QObject::connect(service, &TranscribeService::cancelled, service,
        [finish]() { finish(failure(QStringLiteral("The transcription was cancelled."))); }));

    if (!service->start(request, &error)) {
        *pending = false;
        for (const QMetaObject::Connection &c : *connections) QObject::disconnect(c);
        return deliverLater(failure(error));
    }
    return [pending, connections, service]() {
        if (!*pending) return;
        *pending = false;
        for (const QMetaObject::Connection &c : *connections) QObject::disconnect(c);
        service->cancel();
    };
}
