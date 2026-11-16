#ifndef TRANSCRIBETOOLS_H
#define TRANSCRIBETOOLS_H

/*
 * Experimental audio transcription (playground): the transcriber as tools for
 * MidiPilot's agent and MCP clients, next to the generator's (GeneratorTools,
 * the same opt-in):
 *
 *   get_transcription_options - what is installed (models, the beat tracker),
 *                               the instrument names, whether a job runs;
 *   transcribe_audio          - asynchronous: a recording on this PC to MIDI,
 *                               opened as a new tab (minutes for a long one).
 *
 * They hook into GeneratorTools at run time (install()), so code that links
 * the generator tools alone - tests - needs none of this.
 */

#include "TranscribeService.h"

#include <QJsonArray>
#include <QJsonObject>
#include <QString>

#include <functional>

class MainWindow;

namespace TranscribeTools {

/** Makes GeneratorTools offer these tools as well. */
void install();

bool handles(const QString &toolName);
bool isAsync(const QString &toolName);
QJsonArray schemas();
QJsonObject execute(const QString &toolName, const QJsonObject &args);
std::function<void()> executeAsync(const QString &toolName, const QJsonObject &args, MainWindow *mainWindow,
                                   const QString &actor, std::function<void(const QJsonObject &)> done);

// ---- pure helpers (unit-tested) ---------------------------------------------

/** transcribe_audio's arguments as a request (the model's name is not
 *  resolved here). Empty string = fine, else the error for the caller. */
QString requestFromArgs(const QJsonObject &args, TranscribeService::Request *request, bool *openAsTab);
/** A finished job for a language model: tracks, tempo and bars, timings, hints. */
QJsonObject resultJson(const TranscribeService::Result &result);

} // namespace TranscribeTools

#endif // TRANSCRIBETOOLS_H
