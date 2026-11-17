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

/** Strict-mode schemas of the four tools (OpenAI function format). */
QJsonArray schemas();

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
/** write_passage's bars (MidiPilot's Creator mode): fromBar and bars from
 *  \a args, else the selected notes' bars (\a selectionFirstBar 0 = none
 *  selected), else the cursor's bar and 8 bars; 1-based, 1-32 bars. */
void passageRange(const QJsonObject &args, int selectionFirstBar, int selectionLastBar, int cursorBar,
                  int *firstBar, int *bars);
/** "Bb" -> "B♭", "F#m" -> "F♯m" (the Space's spelling); other input unchanged. */
QString normalizeKey(const QString &key);

} // namespace GeneratorTools

#endif // GENERATORTOOLS_H
