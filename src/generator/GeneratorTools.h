#ifndef GENERATORTOOLS_H
#define GENERATORTOOLS_H

/*
 * MidiCreator (issue #16): the generator as tools for
 * MidiPilot's agent and MCP clients - generate_midi (asynchronous: a run takes
 * seconds), get_generated_variant, apply_generated_variant and build_song (a
 * whole song from a plan, minutes). Only present
 * while the user opted in (GeneratorService::aiToolsEnabled()); the steering
 * know-how is GeneratorGuide.
 */

#include "GeneratorService.h"

#include "../ai/AgentToolPolicy.h" // ToolCaller: who asks for a tool call

#include <QJsonArray>
#include <QJsonObject>
#include <QString>

#include <functional>

class MainWindow;
class MidiFile;

namespace GeneratorTools {

/** Compiled in AND opted in by the user. */
bool enabled();
bool handles(const QString &toolName);
bool isAsync(const QString &toolName);

/** A tool of MidiPilot's Creator mode (write_passage, add_instrument_track):
 *  CreatorTools runs them, the names live here so the access rule below needs
 *  nothing of the Creator's session. */
bool isCreatorTool(const QString &toolName);

/**
 * May \a caller run \a toolName? Empty = yes (also for a tool that is neither
 * the generator's nor the Creator's), else the reason for the refusal.
 *
 * - The generator's tools (and the ones hooked in behind the same opt-in)
 *   run only while the user allows them, and never in a Creator run.
 * - The Creator's tools run only in a Creator run. The opt-in does not open
 *   them to an Agent run or an MCP client: write_passage uploads bars, spends
 *   quota and opens the pick window in front of the user, who chose none of
 *   that by ticking a box for the generator tools.
 */
QString accessRefusal(const QString &toolName, ToolCaller caller);

/** Strict-mode schemas of the four tools (OpenAI function format). */
QJsonArray schemas();

/** The name of the agent's guide reader (ToolDefinitions offers it to Agent
 *  runs while the tools are enabled; GeneratorGuide has the text). */
QString guideToolName();

/**
 * The few lines on these tools that go into every Agent-mode system prompt
 * while they are offered: the rule that the MIDI model writes the notes, the
 * cost, where the full guide is read, and what a new tab means for the run.
 * Constant text - it sits at the end of a system prompt that providers cache
 * by prefix, and the whole guide (several thousand tokens on every step of
 * every run) is read on demand instead.
 */
QString primer();

/**
 * The note for a result that opened document \a documentIndex in a new tab:
 * the caller is still bound to the document it had, and each kind of caller
 * moves in its own way.
 */
QString bindingNote(int documentIndex);
/** The note for an insert that went into document \a documentIndex although
 *  the caller is bound to another one (a job always writes where it began). */
QString otherDocumentNote(int documentIndex);

/** get_generated_variant / apply_generated_variant. \a actor prefixes the
 *  Protocol entry of an insert ("MidiPilot", "MidiPilotMCP (...)"). */
QJsonObject execute(const QString &toolName, const QJsonObject &args, MidiFile *file,
                    MainWindow *mainWindow, const QString &actor);

/** generate_midi / build_song: \a done gets the result exactly once - never
 *  synchronously - unless the returned cancel function is called first. */
std::function<void()> executeAsync(const QString &toolName, const QJsonObject &args,
                                   MidiFile *file, MainWindow *mainWindow, const QString &actor,
                                   std::function<void(const QJsonObject &)> done);

/** More tools behind the same opt-in, hooked in at run time (the transcriber's:
 *  TranscribeTools) - so code that links the generator tools alone needs
 *  nothing of theirs. Every function is asked only for tools `handles` knows. */
struct Extension {
    std::function<bool(const QString &)> handles;
    std::function<bool(const QString &)> isAsync;
    std::function<QJsonArray()> schemas;
    std::function<QJsonObject(const QString &, const QJsonObject &, MidiFile *, MainWindow *, const QString &)> execute;
    std::function<std::function<void()>(const QString &, const QJsonObject &, MidiFile *, MainWindow *,
                                        const QString &, std::function<void(const QJsonObject &)>)>
        executeAsync;
};
void setExtension(const Extension &extension);

// ---- pure helpers (unit-tested) ---------------------------------------------

/** generate_midi arguments -> backend request (+ prompt spec for continue).
 *  Empty string = fine, else the error for the caller. */
QString requestFromArgs(const QJsonObject &args, MidiComposerBackend::Request *request,
                        GeneratorService::PromptSpec *spec);
/** The last bar write_passage may start at (passageRange). */
constexpr int kLastPassageBar = 9999;
/** write_passage's bars (MidiPilot's Creator mode): fromBar and bars from
 *  \a args, else the selected notes' bars (\a selectionFirstBar 0 = none
 *  selected), else the cursor's bar and 8 bars; 1-based, 1-32 bars. Returns
 *  why \a args cannot be used (a fromBar past kLastPassageBar), else empty. */
QString passageRange(const QJsonObject &args, int selectionFirstBar, int selectionLastBar, int cursorBar,
                     int *firstBar, int *bars);
/** What the user has selected in \a file, as the Creator's agent needs it:
 *  {notes, firstBar, lastBar, channels, tracks} - empty when no note is
 *  selected. The same selection write_passage reads for its default bars. The
 *  agent only chooses bars, channels and a temperature, so a Creator message
 *  carries this instead of every selected and surrounding event. */
QJsonObject selectionSummary(MidiFile *file);
/** "Bb" -> "B♭", "F#m" -> "F♯m" (the Space's spelling); other input unchanged. */
QString normalizeKey(const QString &key);

} // namespace GeneratorTools

#endif // GENERATORTOOLS_H
