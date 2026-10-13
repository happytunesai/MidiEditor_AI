#ifndef GENERATORTOOLS_H
#define GENERATORTOOLS_H

/*
 * Experimental MidiCreator (issue #16, playground): the generator as tools for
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

// ---- pure helpers (unit-tested) ---------------------------------------------

/** generate_midi arguments -> backend request (+ prompt spec for continue).
 *  Empty string = fine, else the error for the caller. */
QString requestFromArgs(const QJsonObject &args, MidiComposerBackend::Request *request,
                        GeneratorService::PromptSpec *spec);
/** "Bb" -> "B♭", "F#m" -> "F♯m" (the Space's spelling); other input unchanged. */
QString normalizeKey(const QString &key);

} // namespace GeneratorTools

#endif // GENERATORTOOLS_H
