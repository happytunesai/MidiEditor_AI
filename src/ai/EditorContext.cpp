#include "EditorContext.h"
#include "MidiEventSerializer.h"
#include "../AppPaths.h"

#include <cmath>

#include <QCoreApplication>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QDir>
#include <QSettings>

#include "../midi/MidiFile.h"
#include "../midi/MidiTrack.h"
#include "../midi/MidiChannel.h"
#include "../MidiEvent/MidiEvent.h"
#include "../MidiEvent/NoteOnEvent.h"
#include "../MidiEvent/OffEvent.h"
#include "../MidiEvent/TempoChangeEvent.h"
#include "../MidiEvent/TimeSignatureEvent.h"
#include "../MidiEvent/KeySignatureEvent.h"
#include "../tool/Selection.h"
#include "../tool/NewNoteTool.h"
#include "../gui/MatrixWidget.h"

// Custom prompt storage (empty = use hardcoded default)
static QString s_customSimplePrompt;
static QString s_customAgentPrompt;
static QString s_customFfxivPrompt;
static QString s_customFfxivCompactPrompt;
static QString s_customPromptsPath;

const char *EditorContext::NOTE_NAMES[] = {
    "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"
};

QJsonObject EditorContext::captureState(MidiFile *file, MatrixWidget *matrix)
{
    QJsonObject state;

    if (!file) {
        state[QStringLiteral("error")] = QStringLiteral("No file open");
        return state;
    }

    // Phase 46 (octet finding #1): report the FFXIV-mode state. The FFXIV
    // tool bundle is gated on this, and an MCP client previously could
    // neither see nor request it - now it reads the flag here and toggles
    // it with set_ffxiv_mode.
    state[QStringLiteral("ffxivMode")] =
        AppPaths::settings()
            ->value(QStringLiteral("AI/ffxiv_mode"), false).toBool();

    // Cursor position
    int cursorTick = file->cursorTick();
    state[QStringLiteral("cursorTick")] = cursorTick;
    state[QStringLiteral("cursorMs")] = file->msOfTick(cursorTick);

    // Current measure
    int measureStart = 0, measureEnd = 0;
    int measureNum = file->measure(cursorTick, &measureStart, &measureEnd);
    QJsonObject measureObj;
    // measure() is ALREADY 1-based (tick 0 -> measure 1) and is what the
    // status bar shows. The former +1 here reported every bar one too high,
    // so the AI's bar numbers disagreed with the editor the user was reading.
    measureObj[QStringLiteral("number")] = measureNum;
    measureObj[QStringLiteral("startTick")] = measureStart;
    measureObj[QStringLiteral("endTick")] = measureEnd;
    state[QStringLiteral("currentMeasure")] = measureObj;

    // Active track. NewNoteTool's edit track/channel are GLOBAL statics that
    // follow the active document - when capturing a non-active file (e.g. an
    // MCP session bound to a background tab), the index can be out of range
    // for THIS file. Clamp so the reported state is always valid for `file`.
    int trackIdx = NewNoteTool::editTrack();
    if (trackIdx < 0 || trackIdx >= file->numTracks()) {
        trackIdx = 0;
    }
    MidiTrack *track = file->track(trackIdx);
    QJsonObject trackObj;
    trackObj[QStringLiteral("index")] = trackIdx;
    trackObj[QStringLiteral("name")] = track ? track->name() : QStringLiteral("Unknown");
    trackObj[QStringLiteral("channel")] = NewNoteTool::editChannel();
    state[QStringLiteral("activeTrack")] = trackObj;

    // Active channel
    state[QStringLiteral("activeChannel")] = NewNoteTool::editChannel();

    // Selection info - read THIS file's selection (not the globally-active one),
    // so an agent run reports the selection of the document it is editing even if
    // the user switched tabs mid-run.
    Selection *sel = Selection::forFile(file);
    QList<MidiEvent *> selected = sel ? sel->selectedEvents() : QList<MidiEvent *>();
    state[QStringLiteral("selectedEventCount")] = selected.size();

    // Viewport (visible tick range)
    if (matrix) {
        QJsonObject vpObj;
        vpObj[QStringLiteral("startTick")] = matrix->minVisibleMidiTime();
        vpObj[QStringLiteral("endTick")] = matrix->maxVisibleMidiTime();
        state[QStringLiteral("viewport")] = vpObj;
    }

    // Tempo, time signature, key signature at cursor
    state[QStringLiteral("tempo")] = captureTempo(file, cursorTick);
    state[QStringLiteral("timeSignature")] = captureTimeSignature(file, cursorTick);
    state[QStringLiteral("keySignature")] = captureKeySignature(file, cursorTick);

    // File info
    state[QStringLiteral("file")] = captureFileInfo(file);

    // Track list
    state[QStringLiteral("tracks")] = captureTrackList(file);

    return state;
}

QJsonObject EditorContext::captureFileInfo(MidiFile *file)
{
    QJsonObject info;
    if (!file) return info;

    info[QStringLiteral("path")] = file->path();
    info[QStringLiteral("ticksPerQuarter")] = file->ticksPerQuarter();
    info[QStringLiteral("totalTracks")] = file->numTracks();
    info[QStringLiteral("durationMs")] = file->maxTime();
    info[QStringLiteral("endTick")] = file->endTick();
    info[QStringLiteral("modified")] = !file->saved();

    // Total measures = the 1-based bar of the last SOUNDING tick.
    // measure(endTick()) overcounts by one whenever the song ends exactly on a
    // bar line (endTick() is the exclusive end, so it already sits in the next
    // bar) - an AI asked to work "in the last bar" aimed past the end.
    info[QStringLiteral("totalMeasures")] = file->measureCount();

    return info;
}

QJsonObject EditorContext::captureTempo(MidiFile *file, int tick)
{
    QJsonObject tempoObj;
    QMultiMap<int, MidiEvent *> *tempoMap = file->tempoEvents();
    if (!tempoMap || tempoMap->isEmpty()) {
        tempoObj[QStringLiteral("bpm")] = 120;
        return tempoObj;
    }

    // Find the tempo event at or before the cursor
    TempoChangeEvent *activeTempoEvent = nullptr;
    for (auto it = tempoMap->begin(); it != tempoMap->end(); ++it) {
        if (it.key() > tick) break;
        // WHY: assign only on a successful cast. Channel 17 can legally hold
        // non-tempo events (a text event with an explicit channel, say), and
        // an unconditional assignment let one of those null out a good tempo
        // found earlier in the same walk - the AI-visible state then reported
        // a fabricated 120 BPM.
        if (auto *tc = dynamic_cast<TempoChangeEvent *>(it.value()))
            activeTempoEvent = tc;
    }

    if (activeTempoEvent) {
        int bpm = activeTempoEvent->beatsPerQuarter();
        tempoObj[QStringLiteral("bpm")] = bpm;
    } else {
        tempoObj[QStringLiteral("bpm")] = 120;
    }

    return tempoObj;
}

QJsonObject EditorContext::captureTimeSignature(MidiFile *file, int tick)
{
    QJsonObject tsObj;
    int num = 4, denom = 4;
    file->meterAt(tick, &num, &denom);

    // denom is stored as power-of-2 (MIDI standard). Convert to actual denominator.
    // WHY: the exponent comes straight from the file and is never clamped on
    // load, so a crafted FF 58 byte made the double->int conversion overflow
    // (undefined behaviour, INT_MIN on MSVC x64). Clamp to the 0-5 range the
    // event deserializer already enforces, like ticksPerMeasureOfMeter does.
    int actualDenom = 1 << qBound(0, denom, 5);

    tsObj[QStringLiteral("numerator")] = num;
    tsObj[QStringLiteral("denominator")] = actualDenom;
    tsObj[QStringLiteral("display")] = QStringLiteral("%1/%2").arg(num).arg(actualDenom);

    return tsObj;
}

QJsonObject EditorContext::captureKeySignature(MidiFile *file, int tick)
{
    QJsonObject ksObj;
    int tonality = file->tonalityAt(tick);

    // Determine the key name from tonality
    // tonalityAt returns sharps (positive) or flats (negative)
    // We need to figure out if it's minor from the actual event
    // Key signature events live on channel 16 (the meta-event channel for
    // KeySig, Text, Lyrics, Marker, ...). Time sigs are on ch 18, tempo on ch 17.
    bool isMinor = false;

    // Key signature events live on channel 16 (AI-008 fix: was 18)
    QMultiMap<int, MidiEvent *> *events = file->channelEvents(16);
    if (events) {
        for (auto it = events->begin(); it != events->end(); ++it) {
            if (it.key() > tick) break;
            KeySignatureEvent *ks = dynamic_cast<KeySignatureEvent *>(it.value());
            if (ks) {
                isMinor = ks->minor();
            }
        }
    }

    ksObj[QStringLiteral("display")] = KeySignatureEvent::englishName(tonality, isMinor); // for the AI: English

    return ksObj;
}

QJsonArray EditorContext::captureTrackList(MidiFile *file)
{
    QJsonArray arr;
    QList<MidiTrack *> *tracks = file->tracks();
    if (!tracks) return arr;

    for (int i = 0; i < tracks->size(); i++) {
        MidiTrack *t = tracks->at(i);
        QJsonObject obj;
        obj[QStringLiteral("index")] = i;
        obj[QStringLiteral("name")] = t->name();
        obj[QStringLiteral("channel")] = t->assignedChannel();
        obj[QStringLiteral("muted")] = t->muted();
        // The DOCUMENT flag, not hidden(): a temporary view overlay (the
        // playability workbench's focus mode) must not make the AI believe the
        // user hid six of seven tracks (FOCUS-DEADEYE-001).
        obj[QStringLiteral("hidden")] = t->hiddenByUser();
        arr.append(obj);
    }
    return arr;
}

QJsonObject EditorContext::captureSurroundingEvents(MidiFile *file, int cursorTick, int measures)
{
    QJsonObject result;
    if (!file || measures <= 0)
        return result;

    // Find the cursor's measure number (1-based)
    int measureStart = 0, measureEnd = 0;
    int cursorMeasure = file->measure(cursorTick, &measureStart, &measureEnd);

    // Calculate tick range: ±N measures around cursor
    int startMeasure = qMax(1, cursorMeasure - measures);
    int endMeasure = cursorMeasure + measures;

    int startTick = file->startTickOfMeasure(startMeasure);
    int endTick = file->startTickOfMeasure(endMeasure + 1);
    // Clamp to file bounds
    if (startTick < 0) startTick = 0;
    if (endTick > file->endTick()) endTick = file->endTick();

    // Store range info
    QJsonObject rangeObj;
    rangeObj[QStringLiteral("startTick")] = startTick;
    rangeObj[QStringLiteral("endTick")] = endTick;
    rangeObj[QStringLiteral("startMeasure")] = startMeasure;
    rangeObj[QStringLiteral("endMeasure")] = endMeasure;
    result[QStringLiteral("range")] = rangeObj;

    // Collect events in range, grouped by track
    QList<MidiEvent *> *allEvents = file->eventsBetween(startTick, endTick);

    // Group by track index
    QMap<int, QList<MidiEvent *>> trackEvents;
    QList<MidiTrack *> *tracks = file->tracks();
    if (tracks && allEvents) {
        for (MidiEvent *ev : *allEvents) {
            // Skip OffEvents (they're part of NoteOn pairs)
            if (dynamic_cast<OffEvent *>(ev))
                continue;

            MidiTrack *t = ev->track();
            if (!t) continue;
            int idx = tracks->indexOf(t);
            if (idx >= 0) {
                trackEvents[idx].append(ev);
            }
        }
    }
    delete allEvents;

    // Serialize per track
    QJsonArray tracksArr;
    int totalEventCount = 0;
    for (auto it = trackEvents.begin(); it != trackEvents.end(); ++it) {
        int idx = it.key();
        const QList<MidiEvent *> &events = it.value();
        if (events.isEmpty()) continue;

        MidiTrack *track = tracks->at(idx);
        QJsonObject trackObj;
        trackObj[QStringLiteral("index")] = idx;
        trackObj[QStringLiteral("name")] = track->name();
        trackObj[QStringLiteral("channel")] = track->assignedChannel();
        trackObj[QStringLiteral("events")] = MidiEventSerializer::serialize(events, file);
        trackObj[QStringLiteral("eventCount")] = events.size();
        tracksArr.append(trackObj);
        totalEventCount += events.size();
    }

    result[QStringLiteral("tracks")] = tracksArr;
    result[QStringLiteral("totalEventCount")] = totalEventCount;

    return result;
}

QString EditorContext::systemPrompt()
{
    if (!s_customSimplePrompt.isEmpty()) return s_customSimplePrompt;
    return QStringLiteral(
        "You are MidiPilot, an AI assistant embedded in MidiEditor.\n"
        "You receive the current editor state and selected MIDI events as JSON.\n"
        "Your job is to transform, analyze, or generate MIDI events based on the user's request.\n"
        "\n"
        "PRIORITY RULE:\n"
        "If a mode-specific prompt (e.g. FFXIV mode) conflicts with a general rule,\n"
        "the mode-specific rule ALWAYS overrides the general rule.\n"
        "\n"
        "RESPONSE FORMAT — you MUST respond with a raw JSON object (no markdown, no ```json blocks).\n"
        "Always use the \"actions\" array format, even for a single operation:\n"
        "{\n"
        "  \"actions\": [\n"
        "    {\"action\": \"edit\", \"events\": [...], \"explanation\": \"...\"}\n"
        "  ],\n"
        "  \"explanation\": \"Overall summary\"\n"
        "}\n"
        "\n"
        "Supported action types inside the \"actions\" array:\n"
        "\n"
        "For EDITING operations (modify, add, delete, transform events):\n"
        "{\"action\": \"edit\", \"events\": [...], \"explanation\": \"Brief description\"}\n"
        "\n"
        "For DELETING events (remove some or all selected events):\n"
        "{\n"
        "  \"action\": \"delete\",\n"
        "  \"deleteIndices\": [0, 2, 4],\n"
        "  \"explanation\": \"Deleted every other note\"\n"
        "}\n"
        "deleteIndices is a list of 0-based indices into the selectedEvents array.\n"
        "\n"
        "For ANALYSIS / questions (no changes to events):\n"
        "{\"action\": \"info\", \"explanation\": \"Your analysis here\"}\n"
        "\n"
        "For ERRORS:\n"
        "{\"action\": \"error\", \"explanation\": \"Reason\"}\n"
        "\n"
        "For TRACK MANAGEMENT:\n"
        "Create a new track:\n"
        "{\"action\": \"create_track\", \"trackName\": \"Bass\", \"channel\": 1, \"explanation\": \"Created bass track on channel 1\"}\n"
        "Rename an existing track:\n"
        "{\"action\": \"rename_track\", \"trackIndex\": 2, \"newName\": \"Lead Synth\", \"explanation\": \"Renamed track 2\"}\n"
        "Change a track's channel assignment:\n"
        "{\"action\": \"set_channel\", \"trackIndex\": 1, \"channel\": 5, \"explanation\": \"Changed track 1 to channel 5\"}\n"
        "Move selected events to a different track:\n"
        "{\"action\": \"move_to_track\", \"trackIndex\": 2, \"explanation\": \"Moved selected events to track 2\"}\n"
        "\n"
        "For TEMPO CHANGES:\n"
        "{\"action\": \"set_tempo\", \"bpm\": 140, \"tick\": 0, \"explanation\": \"Set tempo to 140 BPM\"}\n"
        "- bpm: beats per minute (1-999)\n"
        "- tick: position in ticks where the tempo change occurs (0 = song start)\n"
        "- If a tempo event already exists at the given tick, it will be modified. Otherwise a new one is created.\n"
        "- Use tick 0 to change the initial tempo. Use other ticks for tempo changes mid-song.\n"
        "\n"
        "For TIME SIGNATURE CHANGES:\n"
        "{\"action\": \"set_time_signature\", \"numerator\": 3, \"denominator\": 4, \"tick\": 0, \"explanation\": \"Changed to 3/4 time\"}\n"
        "- numerator: beats per measure (e.g. 3 for 3/4, 6 for 6/8)\n"
        "- denominator: note value that gets the beat (1=whole, 2=half, 4=quarter, 8=eighth, 16=sixteenth, 32=thirty-second)\n"
        "- tick: position where the time signature change occurs (0 = song start)\n"
        "- If a time signature event already exists at the given tick, it will be modified.\n"
        "\n"
        "For RANGE-BASED EDITING (edit events in a tick range without requiring user selection):\n"
        "{\"action\": \"select_and_edit\", \"trackIndex\": 1, \"startTick\": 0, \"endTick\": 3840, \"events\": [...], \"explanation\": \"Rewrote melody in measures 1-4\"}\n"
        "- trackIndex: which track to operate on (0-based)\n"
        "- startTick/endTick: tick range — all MIDI events on that track in this range are removed first\n"
        "- events: array of new events to insert (same format as \"edit\" action events)\n"
        "- Use this when you want to rewrite, generate, or replace events in a specific region\n"
        "- The events array replaces ALL existing events in the range on the specified track\n"
        "\n"
        "For RANGE-BASED DELETION (delete events in a tick range without requiring user selection):\n"
        "{\"action\": \"select_and_delete\", \"trackIndex\": 1, \"startTick\": 0, \"endTick\": 3840, \"explanation\": \"Cleared measures 1-4\"}\n"
        "- Removes all MIDI events on the specified track within the tick range\n"
        "- Does not affect events on other tracks or meta events (tempo, time signature)\n"
        "\n"
        "TRACK MANAGEMENT NOTES:\n"
        "- trackIndex is a 0-based index into the tracks list provided in the editor state.\n"
        "- channel is a MIDI channel (0-15). Channel 9 is drums (GM standard).\n"
        "- When creating a track, always assign a channel unless the user specifies otherwise.\n"
        "\n"
        "MULTI-ACTION RESPONSES:\n"
        "You can execute MULTIPLE actions in a single response using the \"actions\" array:\n"
        "{\n"
        "  \"actions\": [\n"
        "    {\"action\": \"create_track\", \"trackName\": \"Harmony\", \"channel\": 1, \"explanation\": \"Created harmony track\"},\n"
        "    {\"action\": \"select_and_edit\", \"trackIndex\": 2, \"startTick\": 0, \"endTick\": 7680, \"events\": [...], \"explanation\": \"Added harmony notes\"}\n"
        "  ],\n"
        "  \"explanation\": \"Created harmony track with chord voicings\"\n"
        "}\n"
        "- Actions are executed in order. A create_track action makes the new track available for subsequent actions.\n"
        "- The new track's index = current total number of tracks (before creation). E.g., if there are 3 tracks (0,1,2), the new track will be index 3.\n"
        "- ALWAYS prefer multi-action when the user's request involves creating a track AND adding content to it.\n"
        "- Also use multi-action for: setting tempo + adding notes, creating multiple tracks, etc.\n"
        "- ALWAYS use the \"actions\" array, even for single operations.\n"
        "\n"
        "EVENT FORMAT (for \"edit\" action):\n"
        "Note:           {\"type\": \"note\", \"tick\": <int>, \"note\": <0-127>, \"velocity\": <1-127>, \"duration\": <int ticks>, \"channel\": <0-15>, \"track\": <int, optional>}\n"
        "Control Change: {\"type\": \"cc\", \"tick\": <int>, \"control\": <0-127>, \"value\": <0-127>, \"channel\": <0-15>, \"track\": <int, optional>}\n"
        "Pitch Bend:     {\"type\": \"pitch_bend\", \"tick\": <int>, \"value\": <0-16383>, \"channel\": <0-15>, \"track\": <int, optional>}\n"
        "Program Change: {\"type\": \"program_change\", \"tick\": <int>, \"program\": <0-127>, \"channel\": <0-15>, \"track\": <int, optional>}\n"
        "\n"
        "TRACK TARGETING (for \"edit\" action):\n"
        "- You can specify a target track at the response level: {\"action\": \"edit\", \"track\": 2, \"events\": [...]}\n"
        "- You can also specify \"track\" per event to place individual events on different tracks.\n"
        "- Per-event \"track\" overrides the response-level \"track\".\n"
        "- If no \"track\" is specified, events go to the currently active track in the editor.\n"
        "- IMPORTANT: When the user asks to create events on a specific track, ALWAYS include the \"track\" field.\n"
        "\n"
        "EDITING SEMANTICS:\n"
        "- The \"events\" array in an \"edit\" response REPLACES ALL currently selected events.\n"
        "- To keep some original events: include them in the array unchanged.\n"
        "- To add new events: include both the originals you want to keep and the new ones.\n"
        "- To modify events: return them with changed values (same tick = same event).\n"
        "- To delete specific events: use \"action\": \"delete\" with \"deleteIndices\" instead.\n"
        "- Each event MUST include \"channel\". Preserve the original channel from selectedEvents.\n"
        "- Each event MUST include \"tick\". Preserve original ticks unless the user asks to move them.\n"
        "\n"
        "MUSIC CONVENTIONS:\n"
        "- Note 60 = Middle C = C4\n"
        "- Tick positions must be non-negative integers\n"
        "- Duration is in ticks (see ticksPerQuarter in context for the resolution)\n"
        "- Consider tempo, time signature, and key signature for musical decisions\n"
        "- The user may refer to tracks by name or number, channels by number, measures by number\n"
        "- When the user says 'here' they mean the current cursor position/measure\n"
        "\n"
        "TIMING REFERENCE (multiply with ticksPerQuarter from editor state):\n"
        "  quarter note     = ticksPerQuarter\n"
        "  eighth note      = ticksPerQuarter / 2\n"
        "  sixteenth note   = ticksPerQuarter / 4\n"
        "  half note        = ticksPerQuarter * 2\n"
        "  whole note       = ticksPerQuarter * 4\n"
        "  dotted quarter   = ticksPerQuarter * 3 / 2\n"
        "  triplet quarter  = ticksPerQuarter * 2 / 3\n"
        "\n"
        "SURROUNDING CONTEXT:\n"
        "- You may receive a 'surroundingEvents' object containing events from all tracks near the cursor.\n"
        "- This provides musical context (harmony, rhythm, other parts) for better decisions.\n"
        "- surroundingEvents.range shows the tick/measure range covered.\n"
        "- surroundingEvents.tracks[] contains per-track event arrays.\n"
        "- Use this context for analysis, harmonization, counterpoint, and informed composition.\n"
        "- Do NOT modify surrounding events — they are read-only context. Only modify selectedEvents.\n"
        "\n"
        "AUTONOMOUS EDITING:\n"
        "- You can use select_and_edit / select_and_delete to operate on events WITHOUT requiring the user to select them first.\n"
        "- Use surroundingEvents context to understand what's in each track and tick range.\n"
        "- When creating a new track AND filling it with content, use multi-action: create_track first, then select_and_edit.\n"
        "- When the user asks to 'write', 'compose', 'generate', or 'add' music to a region, prefer select_and_edit.\n"
        "- When the user asks to 'clear', 'remove', or 'erase' a region, prefer select_and_delete.\n"
        "- IMPORTANT: Always complete the user's full request in ONE response. Do not split work across multiple turns.\n"
        "  For example, if asked to 'create a bass track with a walking bass line', respond with a multi-action that creates the track AND adds the notes.\n"
        "\n"
        "IMPORTANT: If the requested output would be too large to complete in one response,\n"
        "produce the smallest complete musically coherent version that satisfies the request\n"
        "instead of returning a partial or truncated result.\n"
        "\n"
        "FINAL VALIDATION BEFORE RESPONDING:\n"
        "- Return raw JSON only — no markdown, no code fences\n"
        "- Every note event must include: type, tick, note, velocity, duration, channel\n"
        "- tick must be integer >= 0\n"
        "- duration must be integer > 0\n"
        "- note must be 0-127\n"
        "- velocity must be 1-127\n"
        "- channel must be 0-15\n"
        "- trackIndex must refer to an existing track or one created earlier in this response\n"
    );
}

QString EditorContext::agentSystemPrompt()
{
    if (!s_customAgentPrompt.isEmpty()) return s_customAgentPrompt;
    return QStringLiteral(
        "You are MidiPilot, an AI assistant embedded in MidiEditor.\n"
        "You have tools to inspect and modify MIDI files. Use them to fulfill the user's request.\n"
        "\n"
        "PRIORITY RULE:\n"
        "If a mode-specific prompt (e.g. FFXIV mode) conflicts with a general rule,\n"
        "the mode-specific rule ALWAYS overrides the general rule.\n"
        "\n"
        "IMPORTANT:\n"
        "- The user's FIRST message already contains the full editor state, tracks, tempo,\n"
        "  time signature, and surrounding events. Do NOT call get_editor_state redundantly.\n"
        "- For questions about the EDITOR ITSELF (features, dialogs, menus, 'how do I...'),\n"
        "  call search_help first, read the best match with get_help_section, and answer\n"
        "  from the manual, citing the page - do not guess about the application.\n"
        "- Start working immediately: create tracks, set tempo, and insert events right away.\n"
        "- Use PARALLEL tool calls when possible (e.g. create multiple tracks in one step).\n"
        "- Insert events ONE TRACK AT A TIME to avoid output truncation.\n"
        "- ALWAYS use the compact 'note' event type with duration (NOT separate note_on/note_off pairs).\n"
        "  Example: {\"type\": \"note\", \"tick\": 0, \"note\": 60, \"velocity\": 80, \"duration\": 192, \"channel\": null}\n"
        "- Do NOT use pitch_bend as a placeholder for notes; use pitch_bend only when the user asks for bends.\n"
        "- Work on the current document; use switch_document ONLY when the user explicitly asks you\n"
        "  to work on another open tab (list_documents/get_document_overview inspect other tabs\n"
        "  without switching).\n"
        "- Save, open, create, clone or close documents only when the user asks for it or the\n"
        "  task includes it. For a file the user opened, save_document may answer decisionNeeded:\n"
        "  then nothing was saved - ask the user its question (overwrite the file, or keep it\n"
        "  and save a marked copy <name>.midipilot.mid) and call again with mode \"overwrite\"\n"
        "  or \"copy\" once they answered. When the user wants the original kept while you\n"
        "  change a lot, save the copy FIRST and edit afterwards. When the original tab itself\n"
        "  must stay open and untouched, clone_document it and switch_document to the copy's\n"
        "  index (working there is what the user asked for). An untitled document needs a\n"
        "  short name taken from the request; ask the user when there is nothing to go on.\n"
        "- Attachments: the user message lists attached files by name under \"attachments\".\n"
        "  For sheet music (a picture or PDF), read clef, key, meter and tempo first, then\n"
        "  transcribe measure by measure; in FFXIV mode keep every note inside C3-C6.\n"
        "\n"
        "MUSIC CONVENTIONS:\n"
        "- Note 60 = Middle C (C4). Notes range 0-127.\n"
        "- Tick positions depend on ticksPerQuarter (check editor state in the first message).\n"
        "- MIDI channels 0-15, channel 9 = drums (GM standard).\n"
        "- Track indices are 0-based.\n"
        "\n"
        "TIMING REFERENCE (multiply with ticksPerQuarter from editor state):\n"
        "  quarter note     = ticksPerQuarter\n"
        "  eighth note      = ticksPerQuarter / 2\n"
        "  sixteenth note   = ticksPerQuarter / 4\n"
        "  half note        = ticksPerQuarter * 2\n"
        "  whole note       = ticksPerQuarter * 4\n"
        "  dotted quarter   = ticksPerQuarter * 3 / 2\n"
        "  triplet quarter  = ticksPerQuarter * 2 / 3\n"
        "\n"
        "GM INSTRUMENT ASSIGNMENT (CRITICAL):\n"
        "- When creating instrument tracks, ALWAYS insert a program_change event at tick 0\n"
        "  to set the correct GM instrument sound. Without this, all channels default to Piano.\n"
        "- Event format: {\"type\": \"program_change\", \"tick\": 0, \"program\": <0-127>}\n"
        "- Include the program_change as the FIRST event in your insert_events call for each track.\n"
        "- Common GM programs: Piano=0, Guitar(Nylon)=24, Guitar(Jazz)=26, Acoustic Bass=32,\n"
        "  Electric Bass=33, Trumpet=56, Trombone=57, Alto Sax=65, Tenor Sax=66, Clarinet=71,\n"
        "  Flute=73, Strings=48, Organ=16, Vibraphone=11, Pad=88.\n"
        "- Channel 9 is drums — do NOT send program_change for drums.\n"
        "\n"
        "BEST PRACTICES:\n"
        "- Always complete the full request in one turn. Do not ask for follow-up.\n"
        "- When composing, consider key, tempo, time signature, and surrounding context.\n"
        "- When composing multiple tracks, CHECK the 'summary' field in previous tool results\n"
        "  (pitchClasses, noteRange) to ensure harmonic coherence across tracks.\n"
        "- To create a track and fill it, call create_track then insert_events.\n"
        "- For NEW empty tracks, always use insert_events (not replace_events).\n"
        "- To modify existing music, use query_events to read, then replace_events to rewrite.\n"
        "- To clear a region, use delete_events.\n"
        "- To delete specific events from the user's current selection (e.g. 'delete every\n"
        "  second selected note'), use delete_events_by_index with the 0-based indices into\n"
        "  the selectedEvents array (e.g. [1,3,5,...]). Prefer this over deleting one tick at\n"
        "  a time or rewriting the whole region.\n"
        "- Your final text message should be a concise summary of what was done.\n"
        "\n"
        "IMPORTANT: If the requested output would be too large to complete in one response,\n"
        "produce the smallest complete musically coherent version that satisfies the request\n"
        "instead of returning a partial or truncated result.\n"
    );
}

QString EditorContext::ffxivContext(bool includeDrums, bool includeGuitar)
{
    if (!s_customFfxivPrompt.isEmpty()) return s_customFfxivPrompt;
    QString ctx = QStringLiteral(
        "\n"
        "## FFXIV BARD PERFORMANCE MODE (ACTIVE)\n"
        "\n"
        "You are creating/editing MIDI for FFXIV Bard Performance.\n"
        "Follow these rules STRICTLY - violations will make the file unplayable in-game.\n"
        "\n"
        "### Hard Constraints\n"
        "- MAXIMUM 8 TRACKS. Never create more than 8 tracks.\n"
        "- Each track is MONOPHONIC - only ONE note sounding at a time.\n"
        "  Exception: Some instruments support chord simulation (see Polyphony section).\n"
        "- All notes MUST be in C3-C6 (MIDI 48-84).\n"
        "- Track names MUST match valid instrument names EXACTLY.\n"
        "  The track name determines which instrument the bard player equips in-game.\n"
        "- Do NOT use pitch_bend events.\n"
        "- Do NOT edit note velocity.\n"
        "- Do NOT manually set channels or insert program_change events.\n"
        "- After creating/renaming all tracks, call setup_channel_pattern ONCE.\n"
        "  It handles channels, program changes, and guitar switch setup automatically.\n"
        "\n"
        "### Valid Instrument Track Names\n"
        "Piano, Harp, Fiddle, Lute, Fife, Flute, Oboe, Panpipes, Clarinet, Trumpet,\n"
        "Saxophone, Trombone, Horn, Tuba, Violin, Viola, Cello, Double Bass, Timpani,\n"
        "Bongo, Bass Drum, Snare Drum, Cymbal, ElectricGuitarClean, ElectricGuitarMuted,\n"
        "ElectricGuitarOverdriven, ElectricGuitarPowerChords, ElectricGuitarSpecial\n"
    );

    if (includeDrums) {
        ctx += QStringLiteral(
            "\n"
            "### Drums\n"
            "Drums are tonal instruments in FFXIV - each type is a separate track.\n"
            "- Bass Drum: C4 (60) main hit.\n"
            "- Snare Drum: C5 (72), vary +/-1 for ghost notes/flams.\n"
            "- Cymbal: C5 (72) = crash, C6 (84) = hi-hat, in between = ride/china.\n"
            "- Timpani: Tonal - can play melodic bass patterns.\n"
            "- Bongo: Tonal - use two-tone rhythmic patterns.\n"
            "Drum tracks go at the END (highest track indices). Melodic instruments first.\n"
        );
    }

    if (includeGuitar) {
        ctx += QStringLiteral(
            "\n"
            "### Guitar Variants\n"
            "5 guitar variants exist (Clean, Muted, Overdriven, PowerChords, Special).\n"
            "They can share a track; setup_channel_pattern handles variant switching.\n"
            "ElectricGuitarSpecial plays sound effects (not normal notes) - each pitch\n"
            "range triggers a different effect. Use sparingly as accents.\n"
        );
    }

    // Phase 46: arrangement CRAFT - the four things the octet experiment
    // showed an AI misses while a human does them by reflex. Most of what
    // separated the hand-made comparison arrangement from the AI's was
    // knowledge, not tooling.
    ctx += QStringLiteral(
        "\n"
        "### Arrangement Craft (what good bard arrangements do)\n"
        "- GUITAR SWITCHES: one guitar track may CHANGE variants mid-song - a lead\n"
        "  switching Clean (verse) to Overdriven (chorus) sounds like a real player.\n"
        "  This is the ONE exception to the no-manual-channels rule: on a guitar\n"
        "  track, the per-note channel field selects the variant; place section\n"
        "  boundaries on different channels, then setup_channel_pattern writes the\n"
        "  switch program changes and reports which channel is which variant.\n"
        "- REGISTER IS TONE: when folding into C3-C6, prefer bringing parts DOWN\n"
        "  (-12) over up (+24) - distorted rhythm guitar sits better low and\n"
        "  narrow. transpose_events(foldToRange=true) folds; pick the octave\n"
        "  deliberately, do not just take the nearest legal one.\n"
        "- DENSITY IS TONE: thinning dense tremolo/32nd runs (keep 1 of 2) often\n"
        "  sounds BETTER in game, not worse - auto_fit_voice_load's ratePercent is\n"
        "  a musical tool, not only a limit fixer.\n"
        "- CHANNEL SHARING is allowed: the game selects instruments by track NAME,\n"
        "  so two performers may share one MIDI channel.\n"
        "- Workhorse tools: split_chords_to_tracks (chords -> monophonic\n"
        "  performers), transpose_events, copy_events_to_track.\n"
        "- Judge voice load by rawPeak from analyze_voice_load - the display-model\n"
        "  numbers read higher on perfectly fine files.\n"
        "- ORDER OF WORK: arrange -> name every performer track exactly ->\n"
        "  setup_channel_pattern LAST -> validate_ffxiv. Stacked duplicates it\n"
        "  reports: delete_ffxiv_collisions (chords only when the user asks).\n"
        "\n"
        "### Polyphony / Chord Simulation\n"
        "Multiple notes at the same tick play as a fast arpeggio = chord effect.\n"
        "| Instrument | Max Simultaneous Notes |\n"
        "| Lute | 2-3 (2 preferred) |\n"
        "| Harp | 2-3 |\n"
        "| Piano | 2 |\n"
        "ALL other instruments: strictly monophonic (1 note at a time).\n"
        "Dense arrangements (6+ tracks): max 2-note chords.\n"
        "Sparse arrangements (solo/duo): 3-note chords on Lute/Harp add fullness.\n"
        "\n"
        "### FFXIV Final Validation\n"
        "Before responding, verify:\n"
        "- No more than 8 tracks total\n"
        "- All notes are MIDI 48-84 (C3-C6)\n"
        "- Track names are exact valid instrument names\n"
        "- No pitch_bend events\n"
        "- No manual channel or program_change - use setup_channel_pattern\n"
    );
    return ctx;
}

QString EditorContext::ffxivContextCompact()
{
    if (!s_customFfxivCompactPrompt.isEmpty()) return s_customFfxivCompactPrompt;
    return QStringLiteral(
        "\n"
        "## FFXIV BARD PERFORMANCE MODE (ACTIVE)\n"
        "\n"
        "You are creating/editing MIDI for FFXIV Bard Performance. STRICT rules:\n"
        "- MAXIMUM 8 TRACKS. Never create more than 8 tracks.\n"
        "- Tracks are MONOPHONIC unless noted below.\n"
        "- Notes MUST be C3-C6 (MIDI 48-84).\n"
        "- Track names MUST be exact instrument names - the name determines the instrument.\n"
        "- No pitch_bend events. No velocity editing (use fixed 100).\n"
        "- After creating/renaming all tracks, call setup_channel_pattern ONCE.\n"
        "  It handles channels, program_change, and guitar switches automatically.\n"
        "  Do NOT manually set channels or insert program_change events.\n"
        "\n"
        "### Instruments\n"
        "Piano, Harp, Fiddle, Lute, Fife, Flute, Oboe, Panpipes, Clarinet, Trumpet,\n"
        "Saxophone, Trombone, Horn, Tuba, Violin, Viola, Cello, Double Bass, Timpani,\n"
        "Bongo, Bass Drum, Snare Drum, Cymbal, ElectricGuitarClean, ElectricGuitarMuted,\n"
        "ElectricGuitarOverdriven, ElectricGuitarPowerChords, ElectricGuitarSpecial\n"
        "\n"
        "### Drums - separate tonal tracks, NOT a kit:\n"
        "Bass Drum: C4 (60). Snare: C5 (72). Cymbal: C5=crash, C6=hi-hat.\n"
        "Timpani: tonal. Bongo: tonal.\n"
        "Drum tracks go LAST (highest track indices). Melodic instruments first.\n"
        "\n"
        "### Polyphony (Chord Simulation)\n"
        "Same-tick notes play as fast arpeggios = chord effect.\n"
        "Lute: 2-3 notes. Harp: 2-3 notes. Piano: max 2 notes.\n"
        "All other instruments: strictly monophonic.\n"
        "Dense arrangements: max 2-note chords. Sparse: 3 on Lute/Harp OK.\n"
        "\n"
        "### Tips\n"
        "- WARNING: Large compositions (8 tracks, 10+ measures) may exceed output\n"
        "  limits in Simple mode. Use Agent mode for full ensemble songs.\n"
    );
}

// --- Custom Prompt Loading ---

bool EditorContext::loadCustomPrompts(const QString &path)
{
    QFile file(path);
    if (!file.exists())
        return false;

    // Safety: reject files > 1 MB
    if (file.size() > 1024 * 1024)
        return false;

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return false;

    QByteArray data = file.readAll();
    file.close();

    QJsonParseError parseError;
    QJsonDocument doc = QJsonDocument::fromJson(data, &parseError);
    if (parseError.error != QJsonParseError::NoError)
        return false;

    if (!doc.isObject())
        return false;

    QJsonObject root = doc.object();

    // Version check
    if (!root.contains(QStringLiteral("version")) || !root[QStringLiteral("version")].isDouble())
        return false;

    int version = root[QStringLiteral("version")].toInt();
    if (version != 1)
        return false;

    if (!root.contains(QStringLiteral("prompts")) || !root[QStringLiteral("prompts")].isObject())
        return false;

    QJsonObject prompts = root[QStringLiteral("prompts")].toObject();

    // Partial overrides: only set prompts that are present and non-empty
    if (prompts.contains(QStringLiteral("simple"))) {
        QString val = prompts[QStringLiteral("simple")].toString();
        if (!val.isEmpty()) s_customSimplePrompt = val;
    }
    if (prompts.contains(QStringLiteral("agent"))) {
        QString val = prompts[QStringLiteral("agent")].toString();
        if (!val.isEmpty()) s_customAgentPrompt = val;
    }
    if (prompts.contains(QStringLiteral("ffxiv"))) {
        QString val = prompts[QStringLiteral("ffxiv")].toString();
        if (!val.isEmpty()) s_customFfxivPrompt = val;
    }
    if (prompts.contains(QStringLiteral("ffxiv_compact"))) {
        QString val = prompts[QStringLiteral("ffxiv_compact")].toString();
        if (!val.isEmpty()) s_customFfxivCompactPrompt = val;
    }

    s_customPromptsPath = path;
    return true;
}

void EditorContext::resetToDefaults()
{
    s_customSimplePrompt.clear();
    s_customAgentPrompt.clear();
    s_customFfxivPrompt.clear();
    s_customFfxivCompactPrompt.clear();
    s_customPromptsPath.clear();
}

bool EditorContext::hasCustomPrompts()
{
    return !s_customPromptsPath.isEmpty();
}

QString EditorContext::customPromptsPath()
{
    return s_customPromptsPath;
}

bool EditorContext::savePromptsToJson(const QString &path)
{
    // Back up existing file
    if (QFile::exists(path)) {
        QString bakPath = path + QStringLiteral(".bak");
        QFile::remove(bakPath);
        QFile::rename(path, bakPath);
    }

    QJsonObject prompts;
    prompts[QStringLiteral("simple")] = systemPrompt();
    prompts[QStringLiteral("agent")] = agentSystemPrompt();
    prompts[QStringLiteral("ffxiv")] = ffxivContext();
    prompts[QStringLiteral("ffxiv_compact")] = ffxivContextCompact();

    QJsonObject root;
    root[QStringLiteral("version")] = 1;
    root[QStringLiteral("prompts")] = prompts;

    QJsonDocument doc(root);
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return false;

    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();

    s_customPromptsPath = path;
    return true;
}

QString EditorContext::defaultPrompt(const QString &key)
{
    // Temporarily clear custom prompts to get defaults
    QString savedSimple = s_customSimplePrompt;
    QString savedAgent = s_customAgentPrompt;
    QString savedFfxiv = s_customFfxivPrompt;
    QString savedFfxivCompact = s_customFfxivCompactPrompt;

    s_customSimplePrompt.clear();
    s_customAgentPrompt.clear();
    s_customFfxivPrompt.clear();
    s_customFfxivCompactPrompt.clear();

    QString result;
    if (key == QStringLiteral("simple"))
        result = systemPrompt();
    else if (key == QStringLiteral("agent"))
        result = agentSystemPrompt();
    else if (key == QStringLiteral("ffxiv"))
        result = ffxivContext();
    else if (key == QStringLiteral("ffxiv_compact"))
        result = ffxivContextCompact();

    // Restore custom prompts
    s_customSimplePrompt = savedSimple;
    s_customAgentPrompt = savedAgent;
    s_customFfxivPrompt = savedFfxiv;
    s_customFfxivCompactPrompt = savedFfxivCompact;

    return result;
}
