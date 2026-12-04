#include "CreatorTools.h"

#include "CreatorSession.h"
#include "GeneratorService.h"
#include "GeneratorTools.h"
#include "SongAssembly.h"

#include "../MidiEvent/NoteOnEvent.h"
#include "../MidiEvent/ProgChangeEvent.h"
#include "../midi/MidiChannel.h"
#include "../midi/MidiFile.h"
#include "../midi/MidiTrack.h"
#include "../protocol/Protocol.h"
#include "../tool/Selection.h"

#include <QCoreApplication>
#include <QPointer>
#include <QSet>
#include <QTimer>

namespace {

const QString kWritePassage = QStringLiteral("write_passage");
const QString kAddTrack = QStringLiteral("add_instrument_track");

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
    // one list of the Creator's names: the access rule reads the same one
    return GeneratorTools::isCreatorTool(toolName);
}

bool CreatorTools::isAsync(const QString &toolName) {
    return toolName == kWritePassage;
}

QJsonArray CreatorTools::schemas() {
    QJsonObject p;
    p["fromBar"] = nullable(QJsonObject{{"type", "integer"}},
                            "First bar written (1-based). null = the first bar of the selected notes, else the "
                            "cursor's bar.");
    p["bars"] = nullable(QJsonObject{{"type", "integer"}},
                         "How many bars, 1-32. A range longer than one run of the model writes is written in "
                         "parts: after the user keeps a variant, up to two more runs continue it to the range's "
                         "end (one undo step). A range longer than three runs write is refused with the number "
                         "that fits (with the filling switched off in the Settings: one longer than one run). "
                         "null = as many as the selected notes span, else 8. The result's filledBars says how "
                         "many bars the extra runs wrote, emptyBarsAtEnd how many at the end stayed empty.");
    p["channels"] = nullable(QJsonObject{{"type", "array"}, {"items", QJsonObject{{"type", "integer"}}}},
                             "The channels (0-15) written - only when the user means certain instruments (\"only "
                             "the melody\"). null = the selected notes' channels when the bars lie within the "
                             "selected notes' bars and those are only some of the instruments playing there; else "
                             "every channel that plays in the bars before.");
    p["temperature"] = nullable(QJsonObject{{"type", "number"}},
                                "0.5-1.2, default 0.95. Lower: closer to what came before, calmer, simpler. Higher: "
                                "more surprising, wilder.");
    p["description"] = QJsonObject{{"type", "string"},
                                   {"description", "3-8 words the user sees in the pick window, in their language "
                                                   "(e.g. \"calmer accordion interlude\")."}};
    p["model"] = nullable(QJsonObject{{"type", "string"}},
                          "The MIDI model by its name in the MidiCreator tab. null = the one chosen there.");
    QJsonObject t;
    t["name"] = QJsonObject{{"type", "string"},
                            {"description", "The track's name. In FFXIV mode the game's instrument name (Violin, "
                                            "Viola, Cello, Double Bass, Flute, Oboe, Clarinet, Fife, Panpipes, "
                                            "Trumpet, Trombone, Tuba, Horn, Saxophone, Harp, Piano, Lute, Fiddle, "
                                            "Timpani, Bongo, Bass Drum, Snare Drum, Cymbal ...): it picks the sound "
                                            "in the game."}};
    t["program"] = QJsonObject{{"type", "integer"},
                               {"description", "General MIDI program 0-127 of the instrument (40 Violin, 41 Viola, "
                                               "42 Cello, 48 String Ensemble, 73 Flute, 56 Trumpet ...). For drums "
                                               "the kit (0 Standard)."}};
    t["drums"] = nullable(QJsonObject{{"type", "boolean"}},
                          "true: a drum track on channel 10 (9). null/false: a pitched instrument on a free channel.");
    const QJsonObject addTrack = makeTool(
        kAddTrack,
        "MidiPilot Creator: adds an EMPTY track with an instrument on a free channel (one undo step) - for a part "
        "the document does not have yet, e.g. strings to a vocal line. Then call write_passage with channels: [the "
        "returned channel] for the bars the part should play: the MIDI model writes it, the other instruments stay.",
        t);
    return QJsonArray{addTrack, makeTool(
        kWritePassage,
        "MidiPilot Creator: the MIDI-generation model writes bars [fromBar, fromBar+bars) of the active document, "
        "continuing the music of the bars before fromBar; what was in those bars on the written channels is replaced. "
        "The user then listens to the 8-10 variants in a pick window - each placed in the document - and keeps one or "
        "none; the call returns when they decided (kept: \"vN\" or null). Use it for \"continue from here\", "
        "\"redo these bars\", \"write N bars after bar M\", and - with channels: [one channel] - a part for "
        "another instrument over bars that keep their notes (a new track from add_instrument_track). With "
        "music before fromBar the model continues it (silent written channels are announced to it); with none "
        "it composes the bars with the written channels' instruments in the document's tempo, meter and key. It "
        "does not hear the other notes in the bars while it writes - the variants are ordered by how well they "
        "fit them.",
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
        "selection's bars. The user message's editorState says where the cursor is, and its selection - when "
        "notes are selected - how many, in which bars, on which channels and tracks.\n"
        "- \"continue / from here / after bar N\": pass fromBar AND bars as numbers - fromBar = the cursor's bar "
        "from editorState (or the bar the message names), N+1 for \"after bar N\"; bars as asked, else 8. Never null "
        "here: null means the selected notes' bars whenever notes are selected, wherever the cursor is.\n"
        "- channels: only when the user names instruments or tracks (\"only the melody\", \"just the bass\"): their "
        "channels (get_track_info shows which track plays which channel). Otherwise null: in the selected notes' "
        "bars the selected notes' channels are written when they are only some of the instruments there; else "
        "every instrument that plays before goes on.\n"
        "- temperature: 0.95 normally; 0.75-0.85 for calmer, simpler, closer to what came before; 1.05-1.15 for "
        "wilder, more surprising, more variation.\n"
        "- description: 3-8 words in the user's language for the pick window.\n"
        "- model: null unless the user names one.\n\n"
        "## A part for a new instrument (\"add strings to the vocals\")\n"
        "1. add_instrument_track with a fitting name and GM program (in FFXIV mode the game's instrument name - "
        "the user message's editorState tells whether FFXIV mode is on). Skip it when the document already has "
        "that instrument.\n"
        "2. write_passage with channels: [its channel] and the bars the part should play. The other notes stay; "
        "the model writes the new part only.\n"
        "With music before fromBar the model continues it, with the new instrument announced; at the very start "
        "(nothing before) it composes the bars with that instrument in the document's tempo, meter and key. Either "
        "way it does NOT hear the notes that stay in those bars while it writes - the variants are ordered by how "
        "well their harmony fits them, and the user listens in context. Say so in one sentence, so the user knows "
        "why to listen to several.\n\n"
        "## What it cannot do - say so plainly and offer the closest thing\n"
        "- Change the instrument of existing notes (that is an edit for the Agent mode).\n"
        "- Hear what follows the range: when bars after it exist, the transition at the end may be rough; the pick "
        "window plays the range in context so the user can judge.\n"
        "- Understand style words: \"sadder\", \"jazzier\", \"powerful\" do not reach the model. Translate them "
        "into temperature, length, instrument and channels, and tell the user what you set.\n"
        "- Write into an empty document: something new from scratch belongs to the MidiCreator tab (Compose new) "
        "or the Song Plan.\n\n"
        "## After the call\n"
        "- kept \"vN\": one or two sentences - which variant, which bars; offer a next step (continue after it, redo "
        "part of it).\n"
        "- kept null: ask briefly what should be different before writing again.\n"
        "- an error: explain it in plain words.\n"
        "Use get_editor_state, get_track_info or query_events only when the message does not already tell you the "
        "tracks, channels, bars or tempo you need. Keep answers short and in the user's language.");
}

QJsonObject CreatorTools::execute(const QString &toolName, const QJsonObject &args, MidiFile *file,
                                  MainWindow *mainWindow, const QString &actor) {
    Q_UNUSED(mainWindow);
    auto failure = [](const QString &error) { return QJsonObject{{"success", false}, {"error", error}}; };
    if (toolName != kAddTrack) {
        return failure(QStringLiteral("%1 runs asynchronously.").arg(toolName));
    }
    if (!file) {
        return failure(QStringLiteral("No document is open."));
    }
    // The track is made for write_passage, which a live session refuses: it
    // would stay behind empty (and reach every peer).
    const UiText live = GeneratorService::instance()->liveSessionRefusal();
    if (!live.isEmpty()) {
        return failure(live.english());  // the tool result is English (Phase 54)
    }
    const QString name = args.value(QStringLiteral("name")).toString().trimmed().left(60);
    const bool drums = args.value(QStringLiteral("drums")).toBool(false);
    const QJsonValue programValue = args.value(QStringLiteral("program"));
    const int program = programValue.isDouble() ? programValue.toInt(-1) : -1;
    if (name.isEmpty()) {
        return failure(QStringLiteral("The track needs a name."));
    }
    if (program < 0 || program > 127) {
        return failure(QStringLiteral("program is a General MIDI program 0-127."));
    }
    const int channel = SongAssembly::freeChannel(file, drums);
    if (channel < 0) {
        return failure(drums ? QStringLiteral("The drum channel (10) is already in use - write the drums on that "
                                              "track instead (write_passage with channels: [9]).")
                             : QStringLiteral("No channel is free any more (15 instruments and drums are in use)."));
    }
    file->protocol()->startNewAction(UiText::translate("CreatorTools", "%1 Creator: new track - %2")
                                         .arg(actor.isEmpty() ? QStringLiteral("MidiPilot") : actor)
                                         .arg(name));
    file->addTrack();
    MidiTrack *track = file->tracks()->last();
    track->setName(name);
    track->assignChannel(channel);
    // the instrument from the start (a program change belongs to its channel)
    file->channel(channel)->insertEvent(new ProgChangeEvent(channel, program, track), 0);
    file->protocol()->endAction();
    // "Keep None", a failed run or Stop of the passage written for it takes
    // the empty track back
    CreatorSession::instance()->noteAddedTrack(file, track);
    QJsonObject r;
    r[QStringLiteral("success")] = true;
    r[QStringLiteral("trackIndex")] = file->numTracks() - 1;
    r[QStringLiteral("trackName")] = name;
    r[QStringLiteral("channel")] = channel;
    r[QStringLiteral("program")] = program;
    r[QStringLiteral("instrument")] = drums ? QStringLiteral("Drums") : MidiFile::gmInstrumentNameEnglish(program);
    r[QStringLiteral("next")] = QStringLiteral("The track is empty. To have the MIDI model write it, call "
                                               "write_passage with channels: [%1] and the bars it should play. "
                                               "If the user keeps none of the variants, or that run fails or is "
                                               "stopped, the empty track is removed again.")
                                    .arg(channel);
    return r;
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
    QSet<int> selectionChannels;
    if (Selection *selection = Selection::forFile(file)) {
        int first = -1, last = -1;
        for (MidiEvent *event : selection->selectedEvents()) {
            if (auto *on = dynamic_cast<NoteOnEvent *>(event)) {
                first = first < 0 ? on->midiTime() : qMin(first, on->midiTime());
                last = qMax(last, on->midiTime());
                if (on->channel() >= 0 && on->channel() < 16) selectionChannels.insert(on->channel());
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
    const QString rangeError = GeneratorTools::passageRange(args, selectionFirst, selectionLast, cursorBar, &firstBar,
                                                            &bars);
    if (!rangeError.isEmpty()) {
        return fail(rangeError);
    }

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
    if (request.channels.isEmpty() && selectionFirst > 0 && firstBar >= selectionFirst
        && firstBar + bars - 1 <= selectionLast) {
        // The bars are the selected notes' bars and no channel was named: the
        // selection says which instruments - melody notes selected for "more
        // drive" must not rewrite the drums, bass and chords of those bars too.
        // Only when the selection is part of what plays there; all of it
        // selected means the bars as a whole.
        QSet<int> playing;
        for (int ch = 0; ch < 16; ++ch) {
            if (SongAssembly::notesStartingIn(file, request.startTick, request.endTick, {ch}) > 0) playing.insert(ch);
        }
        if (!selectionChannels.isEmpty() && selectionChannels != playing && playing.contains(selectionChannels)) {
            request.channels = selectionChannels;
        }
    }
    const QJsonValue temperature = args.value(QStringLiteral("temperature"));
    request.temperature = temperature.isDouble() ? qBound(0.5, temperature.toDouble(), 1.2) : 0.95;
    request.model = args.value(QStringLiteral("model")).toString();
    request.description = args.value(QStringLiteral("description")).toString().left(120);
    request.actor = actor.isEmpty() ? QStringLiteral("MidiPilot") : actor;
    CreatorSession *session = CreatorSession::instance();
    UiText error;
    if (!session->start(request, mainWindow, done, &error)) {
        return fail(error.english());  // the tool result is English (Phase 54)
    }
    const int run = session->run();
    return [run]() {
        // MidiPilot's Stop: only this call's session
        CreatorSession *s = CreatorSession::instance();
        if (s->run() == run) s->cancel();
    };
}
