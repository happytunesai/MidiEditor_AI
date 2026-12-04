#include "TranscribeTools.h"

#include "GeneratorService.h"
#include "GeneratorTools.h"
#include "MuScriptorTokens.h"
#include "NativeDevice.h"
#include "NativeModels.h"

#include "../AppPaths.h"
#include "../gui/MainWindow.h"

#include "../midi/MidiFile.h"

#include <QCoreApplication>
#include <QFileInfo>
#include <QPointer>
#include <QSettings>
#include <QTimer>

#include <memory>

namespace {

const QString kTranscribe = QStringLiteral("transcribe_audio");
const QString kOptions = QStringLiteral("get_transcription_options");
const QString kCompare = QStringLiteral("compare_with_recording");

QJsonObject failure(const QString &error) {
    QJsonObject r;
    r[QStringLiteral("success")] = false;
    r[QStringLiteral("error")] = error;
    return r;
}

// A message of a producer that serves the tab too: the tool result is English (Phase 54).
QJsonObject failure(const UiText &error) {
    return failure(error.english());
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
        *error = QStringLiteral("No transcription model is installed (Transcribe tab > Models...: download "
                                "\"MuScriptor medium\", or \"MuScriptor small\" on a slower PC).");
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
    extension.executeAsync = [](const QString &toolName, const QJsonObject &args, MidiFile *file, MainWindow *mainWindow,
                                const QString &actor, std::function<void(const QJsonObject &)> done) {
        return TranscribeTools::executeAsync(toolName, args, file, mainWindow, actor, std::move(done));
    };
    GeneratorTools::setExtension(extension);
}

bool TranscribeTools::handles(const QString &toolName) {
    return toolName == kTranscribe || toolName == kOptions || toolName == kCompare;
}

bool TranscribeTools::isAsync(const QString &toolName) {
    return toolName == kTranscribe || toolName == kCompare;
}

QJsonArray TranscribeTools::schemas() {
    QJsonArray tools;
    tools.append(makeTool(
        kOptions,
        "Audio transcription: what transcribe_audio can use on this PC - the installed "
        "transcription models, whether the beat tracker (tempo and bars) is installed, processor or graphics "
        "card, the instrument names, and whether a transcription is running. Call it before transcribe_audio.",
        QJsonObject()));

    QJsonObject p;
    p["audioPath"] = QJsonObject{
        {"type", "string"},
        {"description", "Absolute path of the recording on a drive of this PC (no network path): an audio file of at "
                        "most 60 minutes - wav, mp3, flac, m4a ...; get_transcription_options lists the formats this "
                        "installation reads."}};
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
                                "detect: quarter beats in a bar (2-7) when the detected time signature is wrong - "
                                "also kept when no beat is found (the bars at `bpm`); null = detect it.");
    p["tempoScale"] = nullable(QJsonObject{{"type", "string"}, {"enum", QJsonArray{"tracked", "half", "double"}}},
                               "detect: tracked (default) = the beats as the tracker counted them. half = it counted "
                               "twice as fast as the music is felt (the result's bpm is twice the song's): every "
                               "other beat is the beat. double = it counted half as fast: a beat between every two. "
                               "The notes stay where they are; tempo, beat lines and bars change.");
    p["barShift"] = nullable(QJsonObject{{"type", "integer"}},
                             "detect: moves every bar line by whole beats, -3 to 3 (positive = later), when the bars "
                             "start on the wrong beat; null = on the tracked downbeats.");
    p["quantize"] = nullable(QJsonObject{{"type", "boolean"}},
                             "detect: snap note starts and ends onto the subdivision of the beat they sit on "
                             "(default false - the performance's timing is kept).");
    p["quantizeStrength"] = nullable(QJsonObject{{"type", "number"}},
                                     "quantize: how far towards the grid, 0-1 (default 1 = all the way; 0.5 keeps "
                                     "half of the performance's feel).");
    p["readings"] = nullable(QJsonObject{{"type", "integer"}},
                             "1-4 (default 1): how often the model reads the recording, each time with its 5 s pieces "
                             "cut at other places, and (see findInstruments) the first one finding the "
                             "instruments for the others. Measured: 2 readings find clearly more of the notes and "
                             "far more of the drum hits than one; more readings, merged, have fewer wrong notes. "
                             "Each reading takes as long as one transcription - offer 2 or 3 when accuracy matters "
                             "more than time.");
    p["agreement"] = nullable(QJsonObject{{"type", "integer"}},
                              "readings > 1: how many readings must have a note for it to stay (1 - readings). null "
                              "= 2 of 3 or 4 readings, 1 of 2, and every drum hit any reading heard. Lower = more "
                              "notes and more wrong ones, higher = fewer notes, nearly all right. With readings 2 "
                              "and findInstruments the notes come from one reading: only 1 (or null) is taken.");
    p["findInstruments"] = nullable(
        QJsonObject{{"type", "boolean"}},
        "readings >= 2 and no `instruments` (default true): the first reading finds out which instruments play "
        "(at least 2 % of the notes) and the others are limited to them. Of two readings the notes are the limited "
        "one's; of three or four all are merged. Measured, the strongest single lever - two readings this way are as "
        "good as four free ones for the notes and better for the drums. false = every reading free.");
    p["markUnsure"] = nullable(QJsonObject{{"type", "boolean"}},
                               "readings > 1 (default true): a note that not every reading had gets a lower velocity "
                               "(all readings = 100, down to 40 for a single one), so unsure notes can be found by "
                               "their velocity. false = every note 100.");
    p["openAsTab"] = nullable(QJsonObject{{"type", "boolean"}},
                              "Open the result as a new, untitled tab (default true). false = only the report.");
    tools.append(makeTool(
        kTranscribe,
        "Audio transcription: turns a recording into MIDI with the MuScriptor model, on this PC "
        "(nothing is uploaded), one track per instrument, and opens it as a new tab. Takes about a seventh of the "
        "recording's length on a graphics card and about its length on the processor, per reading - tell the user "
        "before a long one. The model hears no dynamics and no pitch bends: velocities are 100, or with several "
        "readings a mark of how sure a note is. Only recordings the user has the rights to. Returns the tracks "
        "with their note counts, tempo and bars, the readings' agreement, and hints.",
        p));

    QJsonObject c;
    c["audioPath"] = nullable(QJsonObject{{"type", "string"}},
                              "Absolute path of the recording on a drive of this PC (no network path); null = the "
                              "recording that was transcribed or compared last in this session.");
    c["readings"] = nullable(QJsonObject{{"type", "integer"}},
                             "1-4 (default 3): how many readings of the recording the notes are checked against. "
                             "When at least that many readings of this very file exist from this session (a "
                             "transcribe_audio or an earlier comparison), they are reused and the answer comes at "
                             "once; otherwise the missing ones are made, each taking as long as a transcription "
                             "(an existing free reading cut at the same place is taken again). One reading is weak "
                             "evidence. Readings a transcription limited to an instrument list cannot judge the "
                             "notes of other instruments: those are left out (readingsLimitedTo, notJudged).");
    c["model"] = nullable(QJsonObject{{"type", "string"}},
                          "The transcription model that listens (get_transcription_options); null = whichever "
                          "made the readings that exist, else the Transcribe tab's.");
    c["fromMeasure"] = nullable(QJsonObject{{"type", "integer"}}, "First measure of the scope, 1-based; null = from the start.");
    c["toMeasure"] = nullable(QJsonObject{{"type", "integer"}}, "Last measure of the scope (included); null = to the end.");
    c["trackIndex"] = nullable(QJsonObject{{"type", "integer"}}, "Only this track's notes; null = every track.");
    c["toleranceMs"] = nullable(QJsonObject{{"type", "number"}},
                                "How far a note's start may be from where a reading heard it, 20-400 ms (default 80). "
                                "Raise it for a document quantized by hand; a transcription snapped to the grid here "
                                "says so in the file and gets the extra tolerance by itself.");
    c["anyOctave"] = nullable(QJsonObject{{"type", "boolean"}},
                              "true = a pitched note counts as heard in any octave (default false). For arrangements "
                              "that moved parts by octaves.");
    c["documentLaterBySeconds"] = nullable(
        QJsonObject{{"type", "number"}},
        "Seconds the document's music is later than the recording's. null = automatic: a transcription made here "
        "notes its delay in the file; otherwise the shift that fits the notes best.");
    c["listNotes"] = nullable(QJsonObject{{"type", "integer"}},
                              "How many notes each list names at most, 0-200 (default 40; 0 = numbers only).");
    c["removeHeardByFewerThan"] = nullable(
        QJsonObject{{"type", "integer"}},
        "EDITS THE DOCUMENT: removes the notes in scope that fewer than this many readings have (1 = the notes no "
        "reading has). null = remove nothing. Look at the numbers first.");
    c["addHeardByAtLeast"] = nullable(
        QJsonObject{{"type", "integer"}},
        "EDITS THE DOCUMENT: adds the notes in scope that at least this many readings heard and the document lacks, "
        "into the track that plays their instrument (quieter when not every reading had them). null = add nothing.");
    tools.append(makeTool(
        kCompare,
        "Checks the notes of the document THIS SESSION IS BOUND TO against a recording, to clean up a "
        "transcription. After transcribe_audio opened a new tab, bind to it first - MidiPilot's agent: "
        "switch_document with the documentIndex it returned; an MCP client: get_editor_state (the new tab is the one "
        "in front; switch_document alone does not bind an MCP session). The answer's documentName and documentIndex "
        "say which document was checked. The model "
        "reads the recording several times (its 5 s pieces cut at other places each time); for every note of the "
        "document the question is how many readings have a note of that pitch starting there. Returns totals, numbers "
        "per track, the measures that fit worst, the notes no reading has and the notes several readings heard that "
        "are missing. With removeHeardByFewerThan / addHeardByAtLeast it also edits (one undo step) - use fromMeasure/"
        "toMeasure/trackIndex to limit that; a document most of whose notes are in no reading is not edited. The document must be on the recording's time (a transcription of it, "
        "edited or not). Only pitch and start are compared, not instruments or lengths. Costs as transcribe_audio "
        "does unless the readings exist.",
        c));
    return tools;
}

QString TranscribeTools::comparisonFromArgs(const QJsonObject &args, Comparison *comparison) {
    Comparison c;
    c.audioPath = args.value(QStringLiteral("audioPath")).toString().trimmed();
    if (!c.audioPath.isEmpty()) {
        // the path's shape, before anything looks at the file system
        const QString refused = TranscribeService::toolPathError(c.audioPath);
        if (!refused.isEmpty()) return refused;
    }
    c.model = args.value(QStringLiteral("model")).toString().trimmed();
    const auto integer = [&args](const char *name, int low, int high, int *out) {
        const QJsonValue v = args.value(QLatin1String(name));
        if (isNull(v)) return QString();
        if (!v.isDouble() || v.toInt() < low || v.toInt() > high || double(v.toInt()) != v.toDouble())
            return QStringLiteral("%1 must be a whole number from %2 to %3, or null.").arg(QLatin1String(name)).arg(low).arg(high);
        *out = v.toInt();
        return QString();
    };
    QString error = integer("readings", 1, TranscribeService::kMaxReadings, &c.readings);
    if (error.isEmpty()) error = integer("fromMeasure", 1, 100000, &c.options.fromMeasure);
    if (error.isEmpty()) error = integer("toMeasure", 1, 100000, &c.options.toMeasure);
    if (error.isEmpty()) error = integer("trackIndex", 0, 10000, &c.options.trackIndex);
    if (error.isEmpty()) error = integer("listNotes", 0, 200, &c.options.listNotes);
    if (error.isEmpty()) error = integer("removeHeardByFewerThan", 1, TranscribeService::kMaxReadings, &c.options.removeHeardByFewerThan);
    if (error.isEmpty()) error = integer("addHeardByAtLeast", 1, TranscribeService::kMaxReadings, &c.options.addHeardByAtLeast);
    if (!error.isEmpty()) return error;
    if (c.options.toMeasure > 0 && c.options.toMeasure < c.options.fromMeasure)
        return QStringLiteral("toMeasure is before fromMeasure.");
    if (c.options.removeHeardByFewerThan > c.readings)
        return QStringLiteral("removeHeardByFewerThan is more than the %1 reading(s): it would remove every note.").arg(c.readings);
    if (c.options.addHeardByAtLeast > c.readings)
        return QStringLiteral("addHeardByAtLeast is more than the %1 reading(s): no note can have that many.").arg(c.readings);
    const QJsonValue tolerance = args.value(QStringLiteral("toleranceMs"));
    if (!isNull(tolerance)) {
        if (!tolerance.isDouble() || tolerance.toDouble() < 20.0 || tolerance.toDouble() > 400.0)
            return QStringLiteral("toleranceMs must be 20-400 or null.");
        c.options.toleranceSeconds = tolerance.toDouble() / 1000.0;
    }
    c.options.anyOctave = args.value(QStringLiteral("anyOctave")).toBool(false);
    const QJsonValue later = args.value(QStringLiteral("documentLaterBySeconds"));
    if (!isNull(later)) {
        if (!later.isDouble() || later.toDouble() < -600.0 || later.toDouble() > 600.0)
            return QStringLiteral("documentLaterBySeconds must be a number of seconds or null.");
        c.options.hasOffset = true;
        c.options.offsetSeconds = later.toDouble();
    }
    *comparison = c;
    return QString();
}

QString TranscribeTools::requestFromArgs(const QJsonObject &args, TranscribeService::Request *request, bool *openAsTab) {
    TranscribeService::Request r;
    r.audioPath = args.value(QStringLiteral("audioPath")).toString().trimmed();
    if (r.audioPath.isEmpty()) return QStringLiteral("audioPath is required (an absolute path on this PC).");
    // the path's shape, before anything looks at the file system
    const QString refused = TranscribeService::toolPathError(r.audioPath);
    if (!refused.isEmpty()) return refused;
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
    const QString scale = args.value(QStringLiteral("tempoScale")).toString();
    if (scale == QLatin1String("half")) r.beatScale = 0.5;
    else if (scale == QLatin1String("double")) r.beatScale = 2.0;
    else if (!scale.isEmpty() && scale != QLatin1String("tracked"))
        return QStringLiteral("tempoScale must be \"tracked\", \"half\" or \"double\".");
    const QJsonValue shift = args.value(QStringLiteral("barShift"));
    if (!isNull(shift)) {
        if (!shift.isDouble() || double(shift.toInt()) != shift.toDouble() || qAbs(shift.toInt()) > BeatGrid::kMaxBarShift)
            return QStringLiteral("barShift must be a whole number from -%1 to %1, or null.").arg(BeatGrid::kMaxBarShift);
        r.barShift = shift.toInt();
    }
    r.quantize = args.value(QStringLiteral("quantize")).toBool(false);
    const QJsonValue strength = args.value(QStringLiteral("quantizeStrength"));
    if (!isNull(strength)) {
        if (!strength.isDouble() || strength.toDouble() < 0.0 || strength.toDouble() > 1.0)
            return QStringLiteral("quantizeStrength must be 0-1 or null.");
        r.quantizeStrength = strength.toDouble();
    }
    const QJsonValue readings = args.value(QStringLiteral("readings"));
    if (!isNull(readings)) {
        if (!readings.isDouble() || readings.toInt() < 1 || readings.toInt() > TranscribeService::kMaxReadings)
            return QStringLiteral("readings must be 1-%1 or null.").arg(TranscribeService::kMaxReadings);
        r.readings = readings.toInt();
    }
    const QJsonValue agreement = args.value(QStringLiteral("agreement"));
    if (!isNull(agreement)) {
        if (!agreement.isDouble() || agreement.toInt() < 1 || agreement.toInt() > r.readings)
            return QStringLiteral("agreement must be 1-%1 (the number of readings) or null.").arg(r.readings);
        r.agreement = agreement.toInt();
    }
    r.markUnsure = isNull(args.value(QStringLiteral("markUnsure"))) || args.value(QStringLiteral("markUnsure")).toBool(true);
    r.findInstruments = isNull(args.value(QStringLiteral("findInstruments")))
                        || args.value(QStringLiteral("findInstruments")).toBool(true);
    // Of two readings with the instrument scout the notes are the limited reading's
    // alone: there is no second reading to agree with (the tab offers no such choice).
    if (r.readings == 2 && r.findInstruments && r.instruments.isEmpty() && r.agreement > 1)
        return QStringLiteral("agreement %1 needs %1 readings that vote: with readings 2 and findInstruments the notes "
                              "come from the one limited reading. Use readings 3, or findInstruments false.")
            .arg(r.agreement);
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
        if (t.programs.size() > 1) {
            // the shared track of the instruments beyond the channels: all of them, one sound
            QJsonArray shared;
            for (int program : t.programs) {
                const QString id = MuScriptorTokens::instrumentIdForProgram(program, false);
                shared.append(id.isEmpty() ? QStringLiteral("program %1").arg(program) : id);
            }
            o[QStringLiteral("instruments")] = shared;
        }
        tracks.append(o);
    }
    r[QStringLiteral("tracks")] = tracks;
    if (result.notesMergedBySnap > 0) r[QStringLiteral("notesMergedBySnapping")] = result.notesMergedBySnap;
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
        if (result.request.beatScale == 0.5) tempo[QStringLiteral("tempoScale")] = QStringLiteral("half");
        else if (result.request.beatScale == 2.0) tempo[QStringLiteral("tempoScale")] = QStringLiteral("double");
        if (result.beatsPerBar > 0 && result.request.barShift != 0)
            tempo[QStringLiteral("barLinesMovedByBeats")] = result.request.barShift;
        if (!result.barShifts.empty()) {
            // every bar the grid gave another length to keep the bar lines on the downbeats
            QJsonArray bars;
            for (const BeatGrid::BarShift &shift : result.barShifts) {
                QJsonObject o;
                o[QStringLiteral("bar")] = shift.bar;
                o[QStringLiteral("beats")] = shift.beats;
                o[QStringLiteral("atSeconds")] = qRound(shift.seconds * 10.0) / 10.0;
                bars.append(o);
            }
            tempo[QStringLiteral("barsWithAnotherLength")] = bars;
        }
        tempo[QStringLiteral("notesMovedBackMs")] = qRound(result.onsetDelay * 10000.0) / 10.0;
        if (result.subdivision > 0) tempo[QStringLiteral("notesSitOnBeatDividedBy")] = result.subdivision;
        tempo[QStringLiteral("quantized")] = result.quantized;
    } else {
        // a time signature asked for along with detect holds without a beat as well: said,
        // so the caller does not take it as dropped
        if (result.request.tempo == TranscribeService::Request::Tempo::Detect && result.request.beatsPerBar > 0
            && result.beatsPerBar > 0)
            tempo[QStringLiteral("timeSignature")] = QStringLiteral("%1/4").arg(result.beatsPerBar);
        if (!result.tempoNote.isEmpty()) tempo[QStringLiteral("note")] = result.tempoNote.english();
    }
    r[QStringLiteral("tempo")] = tempo;

    const bool marked = result.mergedReadings > 1 && result.request.markUnsure
                        && qMin(result.agreement, result.drumAgreement) < result.mergedReadings;
    if (result.readings > 1) {
        QJsonObject readings;
        readings[QStringLiteral("count")] = result.readings;
        readings[QStringLiteral("notesComeFrom")] = result.mergedReadings;
        if (!result.instrumentsFound.isEmpty()) {
            QJsonArray found;
            for (const QString &id : result.instrumentsFound) found.append(id);
            readings[QStringLiteral("instrumentsTheFirstReadingFound")] = found;
        }
        readings[QStringLiteral("keptWhenHeardByAtLeast")] = result.agreement;
        readings[QStringLiteral("drumHitsKeptWhenHeardByAtLeast")] = result.drumAgreement;
        QJsonObject by;
        for (int v = result.mergedReadings; v >= 1; --v) {
            if (result.notesByVotes.value(v - 1) <= 0) continue;
            QJsonObject o;
            o[QStringLiteral("notes")] = result.notesByVotes.value(v - 1);
            if (marked) {
                TranscribeMidi::Options options;
                options.readings = result.mergedReadings;
                o[QStringLiteral("velocity")] = TranscribeMidi::velocityFor(v, options);
            }
            by[QString::number(v)] = o;
        }
        readings[QStringLiteral("notesByReadingsThatHeardThem")] = by;
        r[QStringLiteral("readings")] = readings;
    }

    QJsonArray hints;
    if (result.request.instruments.isEmpty() && result.tracks.size() == 1 && !result.tracks.first().drums
        && result.tracks.first().program == 0) {
        hints.append(QStringLiteral("Everything came out as piano. If other instruments play, call transcribe_audio "
                                    "again with `instruments` naming them."));
    }
    if (result.tempoDetected && result.beatsPerBar > 0 && !result.meterSure) {
        hints.append(QStringLiteral("The time signature is only likely (see barsThatAgree). If the bars have the "
                                    "wrong length, transcribe again with beatsPerBar; if they start on the wrong "
                                    "beat, with barShift."));
    }
    if (result.tempoDetected && result.beatsPerBar == 0) {
        hints.append(QStringLiteral("No time signature could be told: the beat lines sit on the beats, but there are "
                                    "no bars to put on downbeats. Give beatsPerBar if the bars matter."));
    }
    if (result.tempoDetected && !result.barShifts.empty()) {
        hints.append(QStringLiteral("%1 bar(s) got another length (tempo.barsWithAnotherLength): the tracked downbeats "
                                    "moved to another beat of the bar there, and the bar lines follow them. Tell the "
                                    "user which bars - such a bar is in the music, or it is where the tracker lost "
                                    "the beat for a moment.").arg(int(result.barShifts.size())));
    }
    if (result.unfinishedChunks > 0) {
        hints.append(QStringLiteral("%1 passage(s) of 5 s were too dense for the model to finish - notes are missing "
                                    "at their ends.").arg(result.unfinishedChunks));
    }
    if (result.invalidChunks > 0) {
        hints.append(QStringLiteral("%1 passage(s) of 5 s gave the model no usable numbers and have no notes - the "
                                    "audio file may be damaged there.").arg(result.invalidChunks));
    }
    if (result.request.agreement > 0 && result.agreement != result.request.agreement) {
        hints.append(QStringLiteral("agreement %1 was asked for, but the notes come from %2 reading(s): kept what at "
                                    "least %3 heard.")
                         .arg(result.request.agreement).arg(result.mergedReadings).arg(result.agreement));
    }
    for (const TranscribeMidi::Track &t : result.tracks) {
        if (t.programs.size() > 1) {
            hints.append(QStringLiteral("More instruments than MIDI channels: the track \"%1\" holds %2 instruments "
                                        "(tracks[].instruments) and plays them all with one sound.")
                             .arg(t.name).arg(t.programs.size()));
        }
    }
    if (!result.deviceNote.isEmpty()) hints.append(result.deviceNote.english());
    if (marked) {
        hints.append(QStringLiteral("The velocity of a note says how many readings heard it (see readings), not how "
                                    "loud it was: the quieter ones are the unsure ones - check those first, and delete "
                                    "them where they do not fit the music around them."));
    } else if (result.readings <= 1) {
        hints.append(QStringLiteral("One reading only: transcribing again with readings = 2 (the first reading "
                                    "finds the instruments, the second is limited to them) finds clearly more of the "
                                    "notes and far more of the drum hits, at twice the time."));
    }
    hints.append(QStringLiteral("%1 a transcription is a draft: expect wrong and missing notes, check it against the "
                                "recording.").arg(marked ? QStringLiteral("The model hears no dynamics;")
                                                         : QStringLiteral("All velocities are 100 (the model hears no "
                                                                          "dynamics);")));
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
        r[QStringLiteral("note")] = QStringLiteral("No transcription model is installed: the user downloads one in the "
                                                   "Transcribe tab (Models... > MuScriptor medium, or "
                                                   "MuScriptor small on a slower PC).");
    r[QStringLiteral("beatTrackerInstalled")] = !NativeModels::beatTrackerFolder().isEmpty();
    r[QStringLiteral("device")] = NativeDevice::preferred() == NativeDevice::Device::Cuda
                                      ? QStringLiteral("graphics card") : QStringLiteral("processor");
    r[QStringLiteral("instruments")] = instrumentNames();
    // what Qt Multimedia decodes in this installation: other audio files are refused
    QJsonArray formats;
    for (const QString &ending : TranscribeService::readableEndings()) formats.append(ending);
    r[QStringLiteral("audioFormats")] = formats;
    r[QStringLiteral("busy")] = TranscribeService::instance()->isBusy();
    r[QStringLiteral("maxMinutes")] = TranscribeService::kMaxMinutes;
    return r;
}

std::function<void()> TranscribeTools::startComparison(const Comparison &given, MidiFile *file, const UiText &actor,
                                                       std::function<void(const QJsonObject &, const UiText &)> done) {
    // errors before the run starts are delivered on the next event-loop pass as well:
    // the caller never sees done() inside this call
    auto deliverLater = [done](const QJsonObject &result, const UiText &shown) {
        QTimer::singleShot(0, QCoreApplication::instance(), [done, result, shown]() { done(result, shown); });
        return std::function<void()>([]() {});
    };
    // a refusal: English for the tool, the same sentence translated for a person
    auto refuseLater = [deliverLater](const UiText &why) { return deliverLater(failure(why), why); };
    // its edits would reach every peer of the session as edits, and a job ending minutes
    // later is checked against nobody's rights then
    const UiText live = GeneratorService::instance()->liveSessionRefusal();
    if (!live.isEmpty()) return refuseLater(live);
    if (!file) return refuseLater(UiText::translate("TranscribeCheck", "No document is open."));
    Comparison comparison = given;
    TranscribeService *service = TranscribeService::instance();
    if (comparison.audioPath.isEmpty()) {
        comparison.audioPath = service->evidence().audioPath;
    } else {
        // a path the caller gave: only a format this installation reads
        const UiText unreadable = TranscribeService::unreadableReason(comparison.audioPath);
        if (!unreadable.isEmpty()) return refuseLater(unreadable);
    }
    if (comparison.audioPath.isEmpty()) {
        // (the tool's caller gives audioPath; the check dialog's person chooses a recording)
        return deliverLater(failure(QStringLiteral("No recording was transcribed or compared in this session yet: "
                                                   "give audioPath.")),
                            UiText::translate("TranscribeTools", "No recording was transcribed or compared in this session yet: "
                                              "choose the recording to compare with."));
    }
    const QPointer<MidiFile> document(file);
    const TranscribeCheck::Options options = comparison.options;
    const int wanted = comparison.readings;
    // the answer, and the text for a person in *shown
    const auto check = [document, options, wanted, actor, service](bool reused, UiText *shown) {
        const auto refuse = [shown](const UiText &why) {
            *shown = why;
            return failure(why);
        };
        if (!document) return refuse(UiText::translate("TranscribeTools", "The document was closed meanwhile."));
        // A live session that began while the readings were made: the edits would reach
        // its peers all the same. (The readings stay and are used again after the session.)
        if (options.removeHeardByFewerThan > 0 || options.addHeardByAtLeast > 0) {
            const UiText liveNow = GeneratorService::instance()->liveSessionRefusal();
            if (!liveNow.isEmpty()) return refuse(liveNow);
        }
        // as many readings as were asked for, also when more exist (the edit thresholds
        // were checked against that number) - the free ones first, and with each one the
        // instruments it could write: a limited reading says nothing about the others
        const TranscribeService::Evidence &evidence = service->evidence();
        QList<QList<MuScriptorTokens::Note>> readings;
        TranscribeCheck::Options withLimits = options;
        withLimits.readingLimits.clear();
        for (int i : TranscribeService::readingsToCompare(evidence, wanted)) {
            readings << evidence.readings.at(i);
            withLimits.readingLimits << evidence.limits.value(i);
        }
        QJsonObject r = TranscribeCheck::run(document, readings, withLimits, actor, shown);
        if (r.value(QStringLiteral("success")).toBool()) {
            r[QStringLiteral("recording")] = QFileInfo(evidence.audioPath).fileName();
            r[QStringLiteral("readingsReused")] = reused;
        }
        return r;
    };
    // readings of this very file exist: no model has to run
    if (service->hasEvidenceFor(comparison.audioPath, comparison.model, comparison.readings)) {
        UiText shown;
        const QJsonObject r = check(true, &shown);
        return deliverLater(r, shown);
    }

    QString error;
    TranscribeService::Request request;
    request.audioPath = comparison.audioPath;
    request.model = resolveModel(comparison.model, &error);
    if (!error.isEmpty()) return refuseLater(UiText::verbatim(error));  // (a model name the tool was given)
    UiText refused;
    request.readings = comparison.readings;
    request.listenOnly = true;
    request.source = actor.isEmpty() ? QStringLiteral("tool") : actor.english();   // the tab opens nothing of it
    auto pending = std::make_shared<bool>(true);
    auto connections = std::make_shared<QList<QMetaObject::Connection>>();
    auto finish = [pending, connections, done](const QJsonObject &result, const UiText &shown) {
        if (!*pending) return;
        *pending = false;
        for (const QMetaObject::Connection &c : *connections) QObject::disconnect(c);
        done(result, shown);
    };
    connections->append(QObject::connect(service, &TranscribeService::listened, service, [finish, check]() {
        UiText shown;
        const QJsonObject r = check(false, &shown);
        finish(r, shown);
    }));
    connections->append(QObject::connect(service, &TranscribeService::failed, service,
        [finish](const UiText &why) { finish(failure(why), why); }));
    connections->append(QObject::connect(service, &TranscribeService::cancelled, service, [finish]() {
        const UiText why = UiText::translate("TranscribeTools", "Listening to the recording was cancelled.");
        finish(failure(why), why);
    }));
    if (!service->start(request, &refused)) {
        *pending = false;
        for (const QMetaObject::Connection &c : *connections) QObject::disconnect(c);
        return refuseLater(refused);
    }
    return [pending, connections, service]() {
        if (!*pending) return;
        *pending = false;
        for (const QMetaObject::Connection &c : *connections) QObject::disconnect(c);
        service->cancel();
    };
}

std::function<void()> TranscribeTools::executeAsync(const QString &toolName, const QJsonObject &args, MidiFile *file,
                                                    MainWindow *mainWindow, const QString &actor,
                                                    std::function<void(const QJsonObject &)> done) {
    // errors before the run starts are delivered on the next event-loop pass as well:
    // the caller never sees done() inside this call
    auto deliverLater = [done](const QJsonObject &result) {
        QTimer::singleShot(0, QCoreApplication::instance(), [done, result]() { done(result); });
        return std::function<void()>([]() {});
    };
    if (toolName == kCompare) {
        Comparison comparison;
        const QString error = comparisonFromArgs(args, &comparison);
        if (!error.isEmpty()) return deliverLater(failure(error));
        const QPointer<MidiFile> document(file);
        const QPointer<MainWindow> window(mainWindow);
        return startComparison(comparison, file, UiText::verbatim(actor.isEmpty() ? QStringLiteral("MidiPilot") : actor),
                               [done, document, window](const QJsonObject &result, const UiText &) {
                                   QJsonObject r = result;
                                   if (r.value(QStringLiteral("success")).toBool() && window && document)
                                       r[QStringLiteral("documentIndex")] = window->documentListIndexOf(document);
                                   done(r);
                               });
    }
    if (toolName != kTranscribe) return deliverLater(failure(QStringLiteral("Unknown tool: %1").arg(toolName)));

    TranscribeService::Request request;
    bool openAsTab = true;
    QString error = requestFromArgs(args, &request, &openAsTab);
    // an audio file by its name is not yet one this installation has a decoder for
    if (error.isEmpty()) error = TranscribeService::unreadableReason(request.audioPath).english();
    if (error.isEmpty()) request.model = resolveModel(request.model, &error);
    if (!error.isEmpty()) return deliverLater(failure(error));
    request.source = actor.isEmpty() ? QStringLiteral("tool") : actor;   // the tab does not open this job's result
    // its result opens as a tab, which a live session refuses: said now rather than
    // after minutes of work
    if (openAsTab) {
        const UiText live = GeneratorService::instance()->liveSessionRefusal();
        if (!live.isEmpty()) return deliverLater(failure(live));
    }

    TranscribeService *service = TranscribeService::instance();
    auto pending = std::make_shared<bool>(true);
    auto connections = std::make_shared<QList<QMetaObject::Connection>>();
    auto finish = [pending, connections, done](const QJsonObject &result) {
        if (!*pending) return;
        *pending = false;
        for (const QMetaObject::Connection &c : *connections) QObject::disconnect(c);
        done(result);
    };
    // the service outlives the window: the result may arrive when it is gone
    const QPointer<MainWindow> window(mainWindow);
    connections->append(QObject::connect(service, &TranscribeService::finished, service,
        [service, window, openAsTab, finish]() {
            const TranscribeService::Result &result = service->lastResult();
            QJsonObject r = resultJson(result);
            if (openAsTab && window) {
                MainWindow *opener = window.data();
                UiText openError;
                MidiFile *doc = opener->openGeneratedDocument(result.midi, result.title, &openError,
                                                              result.request.model);
                if (doc) {
                    service->setResultDocument(doc);   // the tab's "Select Unsure" works on it
                    const int index = opener->documentListIndexOf(doc);
                    r[QStringLiteral("documentIndex")] = index;
                    // Opening the tab binds nobody to it, and the two kinds of caller bind
                    // differently: an agent run with switch_document, an MCP session only
                    // with get_editor_state (its switch_document just brings a tab to the front).
                    r[QStringLiteral("note")] = QStringLiteral(
                        "The transcription is open as a new, untitled tab (documentIndex %1), the tab in front in "
                        "the editor. This session still works on the document it had before. Before reading, "
                        "comparing (compare_with_recording) or editing the transcription - MidiPilot's agent: call "
                        "switch_document with documentIndex %1; an MCP client: call get_editor_state, which binds "
                        "the session to the tab in front.").arg(index);
                } else {
                    r[QStringLiteral("openError")] = openError.english();
                }
            }
            finish(r);
        }));
    connections->append(QObject::connect(service, &TranscribeService::failed, service,
        [finish](const UiText &why) { finish(failure(why)); }));
    connections->append(QObject::connect(service, &TranscribeService::cancelled, service,
        [finish]() { finish(failure(QStringLiteral("The transcription was cancelled."))); }));

    UiText refused;
    if (!service->start(request, &refused)) {
        *pending = false;
        for (const QMetaObject::Connection &c : *connections) QObject::disconnect(c);
        return deliverLater(failure(refused));
    }
    return [pending, connections, service]() {
        if (!*pending) return;
        *pending = false;
        for (const QMetaObject::Connection &c : *connections) QObject::disconnect(c);
        service->cancel();
    };
}
