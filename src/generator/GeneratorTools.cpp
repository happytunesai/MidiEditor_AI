#include "GeneratorTools.h"

#include "ModelChoice.h"
#include "SongBuilder.h"
#include "SongPlan.h"

#include "../MidiEvent/NoteOnEvent.h"
#include "../gui/MainWindow.h"
#include "../midi/MidiFile.h"
#include "../midi/MidiTrack.h"
#include "../tool/Selection.h"

#include <QCoreApplication>
#include <QJsonDocument>
#include <QPointer>
#include <QRegularExpression>
#include <QSet>
#include <QTimer>

#include <algorithm>
#include <climits>
#include <cmath>
#include <memory>

namespace {

const QString kGenerate = QStringLiteral("generate_midi");
const QString kGetVariant = QStringLiteral("get_generated_variant");
const QString kApply = QStringLiteral("apply_generated_variant");
const QString kBuildSong = QStringLiteral("build_song");
const QString kPlanSong = QStringLiteral("plan_song");
const QString kChangePlan = QStringLiteral("change_song_plan");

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

GeneratorTools::Extension &extension() {
    static GeneratorTools::Extension e;
    return e;
}

bool extended(const QString &toolName) {
    return extension().handles && extension().handles(toolName);
}

} // namespace

void GeneratorTools::setExtension(const Extension &e) {
    extension() = e;
}

bool GeneratorTools::enabled() {
    return GeneratorService::aiToolsEnabled();
}

bool GeneratorTools::handles(const QString &toolName) {
    return toolName == kGenerate || toolName == kGetVariant || toolName == kApply
        || toolName == kBuildSong || toolName == kPlanSong || toolName == kChangePlan || extended(toolName);
}

bool GeneratorTools::isAsync(const QString &toolName) {
    return toolName == kGenerate || toolName == kBuildSong || toolName == kPlanSong || toolName == kChangePlan
        || (extended(toolName) && extension().isAsync && extension().isAsync(toolName));
}

bool GeneratorTools::isCreatorTool(const QString &toolName) {
    return toolName == QLatin1String("write_passage") || toolName == QLatin1String("add_instrument_track");
}

QString GeneratorTools::accessRefusal(const QString &toolName, ToolCaller caller) {
    if (isCreatorTool(toolName)) {
        switch (caller) {
        case ToolCaller::Creator:
            return QString();
        case ToolCaller::Mcp:
            return QStringLiteral("%1 belongs to MidiPilot's Creator mode and is not offered to MCP clients.")
                .arg(toolName);
        case ToolCaller::Agent:
            break;
        }
        return QStringLiteral("%1 belongs to MidiPilot's Creator mode and is not available in Agent mode.")
            .arg(toolName);
    }
    if (handles(toolName)) {
        if (caller == ToolCaller::Creator) {
            return QStringLiteral("%1 is not part of Creator mode - there the MIDI model is run with "
                                  "write_passage.").arg(toolName);
        }
        if (!enabled()) {
            return QStringLiteral("The MidiCreator tools are switched off (Settings > MIDI Models > AI tools).");
        }
    }
    return QString();
}

QString GeneratorTools::guideToolName() {
    return QStringLiteral("get_midicreator_guide");
}

QString GeneratorTools::primer() {
    return QStringLiteral(
        "## MidiCreator tools (MIDI generator and transcriber)\n"
        "You also have tools that run a MIDI-generation model and a transcriber: generate_midi, "
        "get_generated_variant, apply_generated_variant, plan_song, change_song_plan, build_song and - where "
        "listed - get_transcription_options, transcribe_audio, compare_with_recording.\n"
        "- In these flows the MIDI model writes every note. You plan, steer and pick. Never write a motif, a "
        "melody or missing notes yourself to feed or finish a generation: an idea comes from generate_midi "
        "(mode compose) or from notes the user played or selected, which the model continues.\n"
        "- The model reads no words - it is steered by the music it continues and by a few settings. Before "
        "your first generator or transcription call of a task, call get_midicreator_guide with the topic that "
        "fits (generate, songs, models, transcribe) and follow it.\n"
        "- A run takes seconds to minutes and can spend the user's GPU quota: say what you are about to try, "
        "make at most 2 generate_midi calls per request unless the user asks for more, and one build_song call "
        "per song.\n"
        "- A result that opened a new tab (apply_generated_variant with new_document, build_song, "
        "transcribe_audio) leaves this run on the document it had: call switch_document with the result's "
        "documentIndex before you read or edit the new tab.\n");
}

QString GeneratorTools::bindingNote(int documentIndex) {
    return QStringLiteral("The new tab is document %1 and it is the active tab, but you are still bound to the "
                          "document you had: your reads and edits go there until you move. MidiPilot: call "
                          "switch_document with index %1. MCP: call get_editor_state - it binds the session to "
                          "the active tab.").arg(documentIndex);
}

QString GeneratorTools::otherDocumentNote(int documentIndex) {
    const QString where = documentIndex >= 0 ? QStringLiteral("document %1").arg(documentIndex)
                                             : QStringLiteral("another document (list_documents shows them)");
    return QStringLiteral("The notes went into %1 - the one the job was started on, not the document you are "
                          "bound to. To read or edit them there: MidiPilot calls switch_document with that "
                          "index; an MCP client calls switch_document with it and then get_editor_state.")
        .arg(where);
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
                              "Model by its exact name (see the MidiCreator guide): a midi-composer "
                              "variant, a model ending in \"(native)\" / \"(native, own)\" (runs inside "
                              "the editor - no network, no quota; the guide lists the installed ones), or \"Orpheus "
                              "Medium Base Model\" / \"Orpheus Large Base Model\" / \"Orpheus Large "
                              "Fine-Tuned Model\" (the Orpheus Music Transformer, 10 variants, the "
                              "strongest continuation); null = the model the user chose in the MidiCreator "
                              "tab (the result names it and where it ran).");
        p["length"] = nullable(QJsonObject{{"type", "integer"}},
                               "MIDI events (notes) to generate, 16-1024 (default 256; Orpheus: at most "
                               "about 460).");
        p["temperature"] = nullable(QJsonObject{{"type", "number"}},
                                    "0.1-1.2 (default 1.0; Orpheus at most 1.0): lower = closer to the "
                                    "prompt/style.");
        p["topP"] = nullable(QJsonObject{{"type", "number"}}, "0.1-1.0 (default 0.95).");
        p["topK"] = nullable(QJsonObject{{"type", "integer"}}, "1-128 (default 20).");
        p["seed"] = nullable(QJsonObject{{"type", "integer"}},
                             "Reproducibility: the same seed + settings + prompt give the same "
                             "variants (the Orpheus Space takes no seed: its runs differ every time). "
                             "null = random (the result reports the seed used).");
        tools.append(makeTool(
            kGenerate,
            "MidiCreator: generate variants (8; Orpheus 10) with a MIDI-generation model (not a "
            "language model - it has NO text input). Steer it with the music you give it "
            "(mode continue) or the frame (mode compose), following the MidiCreator guide "
            "(MidiPilot: get_midicreator_guide; MCP: resource midi://midicreator-guide). A run on a "
            "Hugging Face Space takes about 6-60 s and spends the user's GPU quota; a model on this PC "
            "spends none but can take minutes on the processor - inspect the variants before running it "
            "again. Returns jobId, seed and a summary per variant; nothing is changed in the document.",
            p));
    }
    {
        QJsonObject p;
        p["jobId"] = QJsonObject{{"type", "integer"}, {"description", "From generate_midi."}};
        p["variant"] = QJsonObject{{"type", "integer"},
                                   {"description", "1 to the job's number of variants (8; Orpheus 10)."}};
        p["maxNotes"] = nullable(QJsonObject{{"type", "integer"}}, "Default 200.");
        tools.append(makeTool(
            kGetVariant,
            "MidiCreator: the notes of one generated variant (bar, tick, channel, "
            "pitch name, velocity, duration). Continue jobs list only the NEW notes, at the "
            "document ticks and channels an insert would use. Read-only.",
            p));
    }
    {
        QJsonObject p;
        p["jobId"] = QJsonObject{{"type", "integer"}, {"description", "From generate_midi."}};
        p["variant"] = QJsonObject{{"type", "integer"},
                                   {"description", "1 to the job's number of variants (8; Orpheus 10)."}};
        p["mode"] = QJsonObject{
            {"type", "string"}, {"enum", QJsonArray{"insert", "new_document"}},
            {"description", "insert (continue jobs): the new notes go into the tracks that play the "
                            "prompt's channels in the prompt's document (new tracks only for a channel no "
                            "track plays there), ONE undo step, instruments unchanged - "
                            "the result names that document when it is not the one you are bound to. "
                            "new_document: the variant opens as a new tab; you stay bound to the "
                            "document you had until you move there (the result says how)."}};
        tools.append(makeTool(
            kApply,
            "MidiCreator: use a generated variant - insert it into the document the "
            "prompt came from, or open it as a new document.",
            p));
    }
    {
        QJsonObject p;
        p["style"] = nullable(QJsonObject{{"type", "string"}},
                              "Genre, instruments and feel, e.g. \"pirate metal, accordion and fiddle, fast shanty "
                              "feel\" (empty or null when song says it all).");
        p["song"] = QJsonObject{{"type", "string"},
                                {"description", "What happens in the song: mood, story, form wishes, e.g. \"a "
                                                "lonely accordion intro, a big singalong chorus, a heavy breakdown "
                                                "before the last chorus\"."}};
        p["exclude"] = nullable(QJsonObject{{"type", "string"}},
                                "What the song must not have (instruments, parts, moods).");
        p["minutes"] = nullable(QJsonObject{{"type", "number"}}, "About how long, 0.5-8 (default 3).");
        p["weirdness"] = nullable(QJsonObject{{"type", "number"}},
                                  "0-1 (default 0.5): how unusual the plan may get (and the generator later).");
        p["accuracy"] = nullable(QJsonObject{{"type", "number"}},
                                 "0-1 (default 0.5): how strictly every section follows the style words.");
        tools.append(makeTool(
            kPlanSong,
            "Song Plan: the editor's own planner - the language model chosen in the Song Plan tab, with the "
            "tab's planning rules - turns a description into a song plan for build_song (title, tempo, meter, "
            "key, band, lead, sections). The plan shows in the Song Plan tab while it is written and lands in "
            "its recent plans. Returns the plan as JSON: show the user the sections, change them with "
            "change_song_plan (or by hand), then call build_song with the plan. Uses the user's configured "
            "language model; writing the plan yourself is the alternative.",
            p));
    }
    {
        QJsonObject p;
        p["plan"] = QJsonObject{{"type", "string"}, {"description", "The current plan as JSON text."}};
        p["change"] = QJsonObject{{"type", "string"},
                                  {"description", "The change in words, e.g. \"longer chorus, add a breakdown "
                                                  "after chorus 2\"."}};
        tools.append(makeTool(
            kChangePlan,
            "Song Plan: the editor's planner changes a plan as asked and returns the complete new plan (only "
            "what the change asks for differs). Shows in the Song Plan tab.",
            p));
    }
    {
        QJsonObject p;
        p["plan"] = QJsonObject{
            {"type", "string"},
            {"description", "The song plan as JSON text: {title, bpm, timeSignature, key, band "
                            "[GM programs], drumKit, lead (the tune's instrument), model, "
                            "sections [{name, bars, source "
                            "compose|continue|repeat|vary, instruments, drums, temperature, "
                            "of, transpose, keep, intent}]} - see the MidiCreator guide."}};
        p["aiPicks"] = nullable(QJsonObject{{"type", "boolean"}},
                                "Let the Song Builder's language model pick each section's "
                                "variant (default false: the heuristic score picks).");
        p["weirdness"] = nullable(QJsonObject{{"type", "number"}},
                                  "0-1 (default 0.5): randomness of the generator.");
        p["accuracy"] = nullable(QJsonObject{{"type", "number"}},
                                 "0-1 (default 0.5): how strictly variants must have the wanted "
                                 "instruments and stay in key.");
        p["style"] = nullable(QJsonObject{{"type", "string"}},
                              "With aiPicks: the style the language model's pick looks for.");
        p["exclude"] = nullable(QJsonObject{{"type", "string"}},
                                "With aiPicks: what the language model's pick avoids.");
        p["midiModel"] = nullable(QJsonObject{{"type", "string"}},
                                  "The MIDI model by its name in the MidiCreator tab; null = the model the user "
                                  "chose in the Song Plan tab (\"As in the plan\" there = the plan's \"model\"). "
                                  "The result names the model and where it ran.");
        p["userPicks"] = nullable(QJsonObject{{"type", "boolean"}},
                                  "true: the build waits after every section until the USER has listened to the "
                                  "variants in the editor's pick window and kept one (with aiPicks the language "
                                  "model's pick is marked as a suggestion). Only when the user sits at the "
                                  "editor and asked for it; the call then takes as long as they take.");
        tools.append(makeTool(
            kBuildSong,
            "MidiCreator Song Builder: builds a WHOLE song from a plan into a new "
            "tab, section by section (compose = new material, continue = continue the song, "
            "repeat = copy an earlier section, vary = an earlier section's first bars developed "
            "anew). Takes several minutes and one generator run per compose/continue/vary "
            "section of the user's GPU quota - plan first, tell the user the "
            "number of runs, then call it once. Returns the sections with their bars and picks, "
            "and the new tab's documentIndex: you stay bound to the document you had until you "
            "move there (the result says how).",
            p));
    }
    if (extension().schemas) {
        for (const QJsonValue &t : extension().schemas()) tools.append(t);
    }
    return tools;
}

QString GeneratorTools::passageRange(const QJsonObject &args, int selectionFirstBar, int selectionLastBar,
                                     int cursorBar, int *firstBar, int *bars) {
    const bool selection = selectionFirstBar > 0 && selectionLastBar >= selectionFirstBar;
    const QJsonValue from = args.value(QStringLiteral("fromBar"));
    const QJsonValue count = args.value(QStringLiteral("bars"));
    // A start no piece reaches is refused, not walked to bar by bar (the tick
    // of a bar is counted from the first one). Compared as a double: toInt()
    // of 1e12 is 0, which would quietly mean "the cursor".
    if (from.isDouble() && from.toDouble() > double(kLastPassageBar)) {
        *firstBar = qMax(1, cursorBar);
        *bars = 8;
        return QStringLiteral("fromBar %1 is past bar %2 - no piece is that long.")
            .arg(from.toDouble(), 0, 'g', 12).arg(kLastPassageBar);
    }
    *firstBar = from.isDouble() && from.toInt() >= 1 ? from.toInt()
                : selection                         ? selectionFirstBar
                                                    : qMax(1, cursorBar);
    *bars = count.isDouble() && count.toInt() >= 1 ? count.toInt()
            : selection                           ? selectionLastBar - selectionFirstBar + 1
                                                  : 8;
    *bars = qBound(1, *bars, 32);
    return QString();
}

QJsonObject GeneratorTools::selectionSummary(MidiFile *file) {
    Selection *selection = file ? Selection::forFile(file) : nullptr;
    if (!selection) {
        return QJsonObject();
    }
    int notes = 0, first = -1, last = -1;
    QSet<int> channels;
    QSet<int> tracks;
    for (MidiEvent *event : selection->selectedEvents()) {
        auto *on = dynamic_cast<NoteOnEvent *>(event);
        if (!on) {
            continue;
        }
        ++notes;
        first = first < 0 ? on->midiTime() : qMin(first, on->midiTime());
        last = qMax(last, on->midiTime());
        channels.insert(on->channel());
        if (on->track()) {
            tracks.insert(on->track()->number());
        }
    }
    if (notes == 0) {
        return QJsonObject();
    }
    auto sorted = [](const QSet<int> &values) {
        QList<int> list(values.begin(), values.end());
        std::sort(list.begin(), list.end());
        QJsonArray array;
        for (int value : list) {
            array.append(value);
        }
        return array;
    };
    int s = 0, e = 0;
    QJsonObject summary;
    summary[QStringLiteral("notes")] = notes;
    summary[QStringLiteral("firstBar")] = file->measure(first, &s, &e);
    summary[QStringLiteral("lastBar")] = file->measure(last, &s, &e);
    summary[QStringLiteral("channels")] = sorted(channels);
    summary[QStringLiteral("tracks")] = sorted(tracks);
    return summary;
}

QString GeneratorTools::normalizeKey(const QString &key) {
    return MidiComposerBackend::normalizeKey(key);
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
        const double index = v.toDouble(-1.0);
        if (!v.isDouble() || index < 0.0 || index > 65535.0 || index != std::floor(index)) {
            return QStringLiteral("trackIndexes are track indexes (0 = the first track).");
        }
        spec->trackIndexes.append(int(index));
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
        // clamped as a double: converting 1e300 to an integer is undefined
        const double value = seed.toDouble();
        r->seed = value < 0.0 ? 0 : (value > 2147483647.0 ? 2147483647 : qint64(value));
    }
    r->allowControllers = false;
    return QString();
}

QJsonObject GeneratorTools::execute(const QString &toolName, const QJsonObject &args, MidiFile *file,
                                    MainWindow *mainWindow, const QString &actor) {
    if (mainWindow && mainWindow->isShuttingDown()) {
        return failure(QStringLiteral("The editor is shutting down."));
    }
    if (extended(toolName)) {
        return extension().execute ? extension().execute(toolName, args, file, mainWindow, actor)
                                   : failure(QStringLiteral("Unknown tool: %1").arg(toolName));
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
            // A job writes into the document it was started on - whichever
            // document the caller is bound to by now. Jobs are shared (the
            // MidiCreator tab, MidiPilot, MCP clients), so the answer names
            // the document: without it an agent bound to another tab looks
            // for the new tracks in the wrong one.
            MidiFile *origin = nullptr;
            if (const GeneratorService::Job *job = service->job(jobId)) {
                origin = job->origin;
            }
            QJsonObject r = service->insertVariant(jobId, variant - 1, actor);
            if (r.value(QStringLiteral("success")).toBool() && origin) {
                const int index = mainWindow ? mainWindow->documentListIndexOf(origin) : -1;
                if (index >= 0) {
                    r[QStringLiteral("documentIndex")] = index;
                }
                if (origin != file) {
                    r[QStringLiteral("otherDocument")] = true;
                    r[QStringLiteral("next")] = otherDocumentNote(index);
                }
            }
            return r;
        }
        if (mode == QLatin1String("new_document")) {
            QJsonObject r = service->openVariant(jobId, variant - 1, mainWindow);
            if (r.value(QStringLiteral("success")).toBool()) {
                r[QStringLiteral("next")] = bindingNote(r.value(QStringLiteral("documentIndex")).toInt(-1));
            }
            return r;
        }
        return failure(QStringLiteral("mode must be \"insert\" or \"new_document\"."));
    }
    return failure(QStringLiteral("%1 is asynchronous.").arg(toolName));
}

std::function<void()> GeneratorTools::executeAsync(const QString &toolName, const QJsonObject &args,
                                                   MidiFile *file, MainWindow *mainWindow,
                                                   const QString &actor,
                                                   std::function<void(const QJsonObject &)> done) {
    // Errors before the run starts are delivered on the next event-loop pass
    // as well: the caller never sees done() inside this call.
    auto deliverLater = [done](const QJsonObject &result) {
        QTimer::singleShot(0, QCoreApplication::instance(), [done, result]() { done(result); });
        return std::function<void()>([]() {});
    };
    if (extended(toolName)) {
        if (mainWindow && mainWindow->isShuttingDown()) {
            return deliverLater(failure(QStringLiteral("The editor is shutting down.")));
        }
        return extension().executeAsync ? extension().executeAsync(toolName, args, file, mainWindow, actor, done)
                                        : deliverLater(failure(QStringLiteral("Unknown tool: %1").arg(toolName)));
    }
    if (toolName == kPlanSong || toolName == kChangePlan) {
        SongBuilder *builder = SongBuilder::instance();
        QString planJson;
        QString change;
        SongPlan::Brief brief;
        if (toolName == kChangePlan) {
            const QJsonValue planValue = args.value(QStringLiteral("plan"));
            const SongPlan::Plan current = SongPlan::parse(
                planValue.isObject() ? QString::fromUtf8(QJsonDocument(planValue.toObject()).toJson())
                                     : planValue.toString());
            if (!current.ok) {
                return deliverLater(failure(current.error));
            }
            planJson = SongPlan::toJson(current);
            change = args.value(QStringLiteral("change")).toString().trimmed();
            if (change.isEmpty()) {
                return deliverLater(failure(QStringLiteral("Say what should change.")));
            }
        } else {
            brief.style = args.value(QStringLiteral("style")).toString();
            brief.description = args.value(QStringLiteral("song")).toString();
            brief.exclude = args.value(QStringLiteral("exclude")).toString();
            const QJsonValue minutes = args.value(QStringLiteral("minutes"));
            brief.minutes = minutes.isDouble() ? qBound(0.5, minutes.toDouble(), 8.0) : 3.0;
            brief.weirdness = qBound(0.0, args.value(QStringLiteral("weirdness")).toDouble(0.5), 1.0);
            brief.accuracy = qBound(0.0, args.value(QStringLiteral("accuracy")).toDouble(0.5), 1.0);
        }
        auto pending = std::make_shared<bool>(true);
        auto connections = std::make_shared<QList<QMetaObject::Connection>>();
        // The planner is shared with the Song Plan tab and other callers:
        // only the answer to this call's own request counts. Its id is known
        // once the request went out - until then (an error the connection
        // reports at once, inside the call) only this request can answer.
        auto requestId = std::make_shared<int>(-1);
        auto mine = [requestId](int id) { return *requestId < 0 || id == *requestId; };
        // never synchronously: the caller sees done() after this call
        auto finish = [pending, connections, done](const QJsonObject &result) {
            if (!*pending) {
                return;
            }
            *pending = false;
            for (const QMetaObject::Connection &c : *connections) {
                QObject::disconnect(c);
            }
            QTimer::singleShot(0, QCoreApplication::instance(), [done, result]() { done(result); });
        };
        connections->append(QObject::connect(builder, &SongBuilder::planReady, builder,
            [finish, mine](int id, const QString &json, const QList<UiText> &corrections) {
                if (!mine(id)) {
                    return;
                }
                const SongPlan::Plan plan = SongPlan::parse(json);
                QJsonObject r;
                r[QStringLiteral("success")] = plan.ok;
                if (!plan.ok) {
                    r[QStringLiteral("error")] = plan.error.english();
                    finish(r);
                    return;
                }
                int runs = 0;
                for (const SongPlan::Section &s : plan.sections) {
                    if (s.source != SongPlan::Source::Repeat) ++runs;
                }
                r[QStringLiteral("plan")] = QJsonDocument::fromJson(json.toUtf8()).object();
                r[QStringLiteral("summary")] = SongPlan::describe(plan);
                r[QStringLiteral("bars")] = plan.totalBars();
                r[QStringLiteral("seconds")] = int(std::lround(plan.seconds()));
                r[QStringLiteral("generatorRuns")] = runs;
                // what the editor corrected in the planner's answer (the plan
                // above already holds the corrected values)
                const QStringList warnings = SongPlan::english(corrections + plan.warnings);
                if (!warnings.isEmpty()) {
                    r[QStringLiteral("corrected")] = QJsonArray::fromStringList(warnings);
                }
                r[QStringLiteral("next")] = QStringLiteral(
                    "Show the user the sections; change them with change_song_plan if asked, then call "
                    "build_song with this plan (tell the user it takes one generator run per non-repeat section).");
                finish(r);
            }));
        connections->append(QObject::connect(builder, &SongBuilder::planFailed, builder,
            [finish, mine](int id, const UiText &error) {
                if (mine(id)) finish(failure(error));
            }));
        connections->append(QObject::connect(builder, &SongBuilder::planCancelled, builder,
            [finish, mine](int id) {
                if (mine(id)) finish(failure(QStringLiteral("The plan request was cancelled in the editor.")));
            }));
        const QString source = actor.isEmpty() ? QStringLiteral("MidiPilot") : actor;
        UiText refusal;
        const int id = toolName == kChangePlan ? builder->refinePlan(planJson, change, source, &refusal)
                                               : builder->requestPlan(brief, source, &refusal);
        if (id <= 0) {
            // refused (busy, no description, no language model): no signal came
            finish(failure(refusal));
            return std::function<void()>([]() {});
        }
        *requestId = id;
        return [pending, connections, builder, id]() {
            if (!*pending) {
                return;
            }
            *pending = false;
            for (const QMetaObject::Connection &c : *connections) {
                QObject::disconnect(c);
            }
            // the asker stopped it (MidiPilot's Stop, an MCP cancel_job):
            // the request ends, and only if it is still this call's own
            builder->cancelPlan(id);
        };
    }
    if (toolName == kBuildSong) {
        const QJsonValue planValue = args.value(QStringLiteral("plan"));
        const QString planText = planValue.isObject()
            ? QString::fromUtf8(QJsonDocument(planValue.toObject()).toJson())
            : planValue.toString();
        const SongPlan::Plan plan = SongPlan::parse(planText);
        if (!plan.ok) {
            return deliverLater(failure(plan.error));
        }
        SongBuilder::Options options;
        options.aiPicks = args.value(QStringLiteral("aiPicks")).toBool(false);
        options.userPicks = args.value(QStringLiteral("userPicks")).toBool(false);
        options.weirdness = qBound(0.0, args.value(QStringLiteral("weirdness")).toDouble(0.5), 1.0);
        options.accuracy = qBound(0.0, args.value(QStringLiteral("accuracy")).toDouble(0.5), 1.0);
        options.style = args.value(QStringLiteral("style")).toString();
        options.exclude = args.value(QStringLiteral("exclude")).toString();
        // no model named: the one the Song Plan tab shows - a model the user
        // chose to run on this PC is not swapped for a Space by leaving it out
        options.midiModel = ModelChoice::resolve(ModelChoice::Purpose::Build,
                                                 args.value(QStringLiteral("midiModel")).toString());
        SongBuilder *builder = SongBuilder::instance();
        auto pending = std::make_shared<bool>(true);
        auto connections = std::make_shared<QList<QMetaObject::Connection>>();
        auto finish = [pending, connections, done](const QJsonObject &result) {
            if (!*pending) {
                return;
            }
            *pending = false;
            for (const QMetaObject::Connection &c : *connections) {
                QObject::disconnect(c);
            }
            done(result);
        };
        const QStringList warnings = SongPlan::english(plan.warnings);
        // The song is a new tab; the caller is still bound to the document it
        // had. Said in every outcome that left a song open - an agent told to
        // "inspect and refine" otherwise does both in its old document.
        auto withBinding = [](QJsonObject r) {
            const QJsonValue index = r.value(QStringLiteral("documentIndex"));
            if (index.isDouble() && index.toInt(-1) >= 0) {
                r[QStringLiteral("next")] = bindingNote(index.toInt());
            }
            return r;
        };
        // The builder outlives the main window: a build that ends after the
        // window is gone reports without it.
        const QPointer<MainWindow> window(mainWindow);
        connections->append(QObject::connect(builder, &SongBuilder::finished, builder,
            [builder, window, warnings, finish, withBinding](const UiText &summary) {
                QJsonObject r = withBinding(builder->report(window.data()));
                r[QStringLiteral("success")] = true;
                r[QStringLiteral("summary")] = summary.english();
                if (!warnings.isEmpty()) {
                    r[QStringLiteral("planWarnings")] = QJsonArray::fromStringList(warnings);
                }
                finish(r);
            }));
        connections->append(QObject::connect(builder, &SongBuilder::failed, builder,
            [builder, window, finish, withBinding](const UiText &error) {
                QJsonObject r = withBinding(builder->report(window.data()));
                r[QStringLiteral("success")] = false;
                r[QStringLiteral("error")] = error.english();
                r[QStringLiteral("note")] = QStringLiteral(
                    "The song so far stays open; the Song Plan tab can resume the build.");
                finish(r);
            }));
        connections->append(QObject::connect(builder, &SongBuilder::stopped, builder,
            [builder, window, finish, withBinding]() {
                QJsonObject r = withBinding(builder->report(window.data()));
                r[QStringLiteral("success")] = false;
                r[QStringLiteral("error")] = QStringLiteral("The build was stopped.");
                finish(r);
            }));
        UiText error;
        if (!builder->start(plan, mainWindow, options, actor, &error)) {
            *pending = false;
            for (const QMetaObject::Connection &c : *connections) {
                QObject::disconnect(c);
            }
            return deliverLater(failure(error));
        }
        return [pending, connections, builder]() {
            if (!*pending) {
                return;
            }
            *pending = false;
            for (const QMetaObject::Connection &c : *connections) {
                QObject::disconnect(c);
            }
            builder->stop();
        };
    }
    if (toolName != kGenerate) {
        return deliverLater(failure(QStringLiteral("%1 is not asynchronous.").arg(toolName)));
    }
    MidiComposerBackend::Request request;
    GeneratorService::PromptSpec spec;
    const QString invalid = requestFromArgs(args, &request, &spec);
    if (!invalid.isEmpty()) {
        return deliverLater(failure(invalid));
    }
    // no model named: the one the MidiCreator tab shows (and the prompt is
    // sized for it) - not a Space's default the user never chose
    request.model = ModelChoice::resolve(ModelChoice::Purpose::Generate, request.model);
    MidiSnippet::Result prompt;
    if (request.mode == MidiComposerBackend::Mode::Continue) {
        spec.maxEvents = GeneratorService::promptBudget(request.model);
        prompt = GeneratorService::buildPrompt(file, spec);
        if (!prompt.ok) {
            return deliverLater(failure(prompt.error));
        }
    }
    GeneratorService *service = GeneratorService::instance();
    auto pending = std::make_shared<bool>(true);
    UiText startError;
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
                // which model it was, and where: an error of a server the
                // asker did not expect is then no riddle
                if (!job.modelName.isEmpty()) {
                    result[QStringLiteral("model")] = job.modelName;
                }
                result[QStringLiteral("backend")] = job.backend.english();
            } else {
                result = GeneratorService::jobSummary(job);
                result[QStringLiteral("success")] = true;
                // insert is for continue jobs: a compose variant has no place in a document yet
                result[QStringLiteral("next")] =
                    job.mode == MidiComposerBackend::Mode::Continue
                        ? QStringLiteral("Check promising variants with get_generated_variant, then "
                                         "apply_generated_variant(jobId, variant, \"insert\" or \"new_document\").")
                        : QStringLiteral("Check promising variants with get_generated_variant, then "
                                         "apply_generated_variant(jobId, variant, \"new_document\") - a compose "
                                         "variant opens as a new tab (insert is for continue jobs).");
            }
            done(result);
        },
        &startError);
    if (!jobId) {
        *pending = false;
        QJsonObject refused = failure(startError);
        if (!request.model.isEmpty()) {
            refused[QStringLiteral("model")] = request.model;
        }
        refused[QStringLiteral("backend")] = service->backendName(request.model).english();
        return deliverLater(refused);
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
