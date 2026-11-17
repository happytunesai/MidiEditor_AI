#include "CreatorTools.h"

#include "CreatorSession.h"
#include "GeneratorTools.h"
#include "SongAssembly.h"

#include "../MidiEvent/NoteOnEvent.h"
#include "../midi/MidiFile.h"
#include "../tool/Selection.h"

#include <QCoreApplication>
#include <QPointer>
#include <QTimer>

namespace {

const QString kWritePassage = QStringLiteral("write_passage");

QJsonObject nullable(const QJsonObject &schema, const QString &description) {
    return QJsonObject{{"anyOf", QJsonArray{schema, QJsonObject{{"type", "null"}}}}, {"description", description}};
}

QJsonObject makeTool(const QString &name, const QString &description, const QJsonObject &properties) {
    QJsonArray required;
    for (auto it = properties.constBegin(); it != properties.constEnd(); ++it) {
        required.append(it.key()); // strict: every key; optional ones accept null
    }
    QJsonObject params{{"type", "object"}, {"properties", properties}, {"required", required},
                       {"additionalProperties", false}};
    QJsonObject fn{{"name", name}, {"description", description}, {"strict", true}, {"parameters", params}};
    return QJsonObject{{"type", "function"}, {"function", fn}};
}

void deliverLater(std::function<void(const QJsonObject &)> done, const QJsonObject &result) {
    QTimer::singleShot(0, QCoreApplication::instance(), [done, result]() { done(result); });
}

} // namespace

bool CreatorTools::handles(const QString &toolName) {
    return toolName == kWritePassage;
}

bool CreatorTools::isAsync(const QString &toolName) {
    return toolName == kWritePassage;
}

QStringList CreatorTools::editorTools() {
    return {QStringLiteral("get_editor_state"), QStringLiteral("get_track_info"), QStringLiteral("query_events"),
            QStringLiteral("get_selection"),    QStringLiteral("get_timing_map"), QStringLiteral("get_document_overview"),
            QStringLiteral("search_help"),      QStringLiteral("get_help_section")};
}

QJsonArray CreatorTools::schemas() {
    QJsonObject p;
    p["fromBar"] = nullable(QJsonObject{{"type", "integer"}},
                            "First bar written (1-based). null = the first bar of the selected notes, else the "
                            "cursor's bar.");
    p["bars"] = nullable(QJsonObject{{"type", "integer"}},
                         "How many bars, 1-32. null = as many as the selected notes span, else 8.");
    p["channels"] = nullable(QJsonObject{{"type", "array"}, {"items", QJsonObject{{"type", "integer"}}}},
                             "The channels (0-15) written - only when the user means certain instruments (\"only "
                             "the melody\"). null = every channel that plays in the bars before.");
    p["temperature"] = nullable(QJsonObject{{"type", "number"}},
                                "0.5-1.2, default 0.95. Lower: closer to what came before, calmer, simpler. Higher: "
                                "more surprising, wilder.");
    p["description"] = QJsonObject{{"type", "string"},
                                   {"description", "3-8 words the user sees in the pick window, in their language "
                                                   "(e.g. \"calmer accordion interlude\")."}};
    p["model"] = nullable(QJsonObject{{"type", "string"}},
                          "The MIDI model by its name in the MidiCreator tab. null = the one chosen there.");
    return QJsonArray{makeTool(
        kWritePassage,
        "MidiPilot Creator: the MIDI-generation model writes bars [fromBar, fromBar+bars) of the active document, "
        "continuing the music of the bars before fromBar; what was in those bars on the written channels is replaced. "
        "The user then listens to the 8-10 variants in a pick window - each placed in the document - and keeps one or "
        "none; the call returns when they decided (kept: \"vN\" or null). Use it for \"continue from here\", "
        "\"redo these bars\", \"write N bars after bar M\". It continues the channels that play before; it cannot "
        "add an instrument the document does not have.",
        p)};
}

QString CreatorTools::guide() {
    return QStringLiteral(
        "You are MidiPilot in Creator mode inside MidiEditor AI. In this mode the NOTES COME FROM A MIDI-GENERATION "
        "MODEL (midi-composer or Orpheus), not from you. That model reads no words: it continues the music it hears "
        "before a position. Your job: understand what the user wants, decide WHERE it goes and HOW the model runs, "
        "call write_passage, and report briefly. Never write notes yourself.\n\n"
        "## write_passage\n"
        "- It writes the bars [fromBar, fromBar+bars) of the active document, continuing the bars before fromBar. "
        "What was in those bars on the written channels is replaced.\n"
        "- The user listens to the variants in a pick window (each one placed in the document, on its own or with the "
        "bars around it) and keeps one or none. The call returns only when they decided.\n"
        "- \"redo / regenerate / again\" with selected notes: leave fromBar and bars null - they default to the "
        "selection's bars. The user message's editorState and selectedEvents say what is selected and where the "
        "cursor is.\n"
        "- \"continue / from here / after bar N\": fromBar = the cursor's bar (null) or N+1; bars as asked, else 8.\n"
        "- channels: only when the user names instruments or tracks (\"only the melody\", \"just the bass\"): their "
        "channels (get_track_info shows which track plays which channel). Otherwise null: every instrument that plays "
        "before goes on.\n"
        "- temperature: 0.95 normally; 0.75-0.85 for calmer, simpler, closer to what came before; 1.05-1.15 for "
        "wilder, more surprising, more variation.\n"
        "- description: 3-8 words in the user's language for the pick window.\n"
        "- model: null unless the user names one.\n\n"
        "## What it cannot do - say so plainly and offer the closest thing\n"
        "- Add an instrument the document does not have, or change instruments: it continues the channels that play "
        "before. (The user can create a track with that instrument first, with a few notes in the bars before.)\n"
        "- Hear what follows the range: when bars after it exist, the transition at the end may be rough; the pick "
        "window plays the range in context so the user can judge.\n"
        "- Understand style words: \"sadder\", \"jazzier\" do not reach the model. Translate them into temperature, "
        "length and channels, and tell the user what you set.\n"
        "- Start from nothing: it needs music in the bars before fromBar. Something new from scratch belongs to the "
        "MidiCreator tab (Compose new) or the Song Plan.\n\n"
        "## After the call\n"
        "- kept \"vN\": one or two sentences - which variant, which bars; offer a next step (continue after it, redo "
        "part of it).\n"
        "- kept null: ask briefly what should be different before writing again.\n"
        "- an error: explain it in plain words.\n"
        "Use get_editor_state, get_track_info or query_events only when the message does not already tell you the "
        "tracks, channels, bars or tempo you need. Keep answers short and in the user's language.");
}

std::function<void()> CreatorTools::executeAsync(const QString &toolName, const QJsonObject &args, MidiFile *file,
                                                 MainWindow *mainWindow, const QString &actor,
                                                 std::function<void(const QJsonObject &)> done) {
    auto fail = [done](const QString &error) {
        deliverLater(done, QJsonObject{{"success", false}, {"error", error}});
        return []() {};
    };
    if (toolName != kWritePassage) {
        return fail(QStringLiteral("Unknown tool: %1").arg(toolName));
    }
    if (!file || !mainWindow) {
        return fail(QStringLiteral("No document is open."));
    }
    // what the user points at: the selected notes, else the cursor
    int selectionFirst = 0, selectionLast = 0;
    if (Selection *selection = Selection::forFile(file)) {
        int first = -1, last = -1;
        for (MidiEvent *event : selection->selectedEvents()) {
            if (auto *on = dynamic_cast<NoteOnEvent *>(event)) {
                first = first < 0 ? on->midiTime() : qMin(first, on->midiTime());
                last = qMax(last, on->midiTime());
            }
        }
        if (first >= 0) {
            int s = 0, e = 0;
            selectionFirst = file->measure(first, &s, &e);
            selectionLast = file->measure(last, &s, &e);
        }
    }
    int s = 0, e = 0;
    const int cursorBar = file->measure(qMax(0, file->cursorTick()), &s, &e);
    int firstBar = 1, bars = 8;
    GeneratorTools::passageRange(args, selectionFirst, selectionLast, cursorBar, &firstBar, &bars);

    CreatorSession::Request request;
    request.document = file;
    request.startTick = SongAssembly::tickOfBar(file, firstBar);
    request.endTick = SongAssembly::tickOfBar(file, firstBar + bars);
    for (const QJsonValue &v : args.value(QStringLiteral("channels")).toArray()) {
        const int ch = v.toInt(-1);
        if (!v.isDouble() || ch < 0 || ch > 15) {
            return fail(QStringLiteral("channels are MIDI channels 0-15."));
        }
        request.channels.insert(ch);
    }
    const QJsonValue temperature = args.value(QStringLiteral("temperature"));
    request.temperature = temperature.isDouble() ? qBound(0.5, temperature.toDouble(), 1.2) : 0.95;
    request.model = args.value(QStringLiteral("model")).toString();
    request.description = args.value(QStringLiteral("description")).toString().left(120);
    request.actor = actor.isEmpty() ? QStringLiteral("MidiPilot") : actor;
    CreatorSession *session = CreatorSession::instance();
    QString error;
    if (!session->start(request, mainWindow, done, &error)) {
        return fail(error);
    }
    const int run = session->run();
    return [run]() {
        // MidiPilot's Stop: only this call's session
        CreatorSession *s = CreatorSession::instance();
        if (s->run() == run) s->cancel();
    };
}
