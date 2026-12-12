#ifndef TRANSCRIBETOOLS_H
#define TRANSCRIBETOOLS_H

/*
 * Audio transcription: the transcriber as tools for
 * MidiPilot's agent and MCP clients, next to the generator's (GeneratorTools,
 * the same opt-in):
 *
 *   get_transcription_options - what is installed (models, the beat tracker),
 *                               the instrument names, whether a job runs;
 *   transcribe_audio          - asynchronous: a recording on this PC to MIDI,
 *                               opened as a new tab (minutes for a long one);
 *   compare_with_recording    - asynchronous: the open document's notes against
 *                               several readings of a recording (TranscribeCheck):
 *                               what no reading has, what is missing - and, on
 *                               request, the document cleaned up accordingly.
 *
 * They hook into GeneratorTools at run time (install()), so code that links
 * the generator tools alone - tests - needs none of this.
 */

#include "TranscribeCheck.h"
#include "TranscribeService.h"

#include <QJsonArray>
#include <QJsonObject>
#include <QString>

#include <functional>

class MainWindow;
class MidiFile;

namespace TranscribeTools {

/** Makes GeneratorTools offer these tools as well. */
void install();

bool handles(const QString &toolName);
bool isAsync(const QString &toolName);
QJsonArray schemas();
QJsonObject execute(const QString &toolName, const QJsonObject &args);
std::function<void()> executeAsync(const QString &toolName, const QJsonObject &args, MidiFile *file,
                                   MainWindow *mainWindow, const QString &actor,
                                   std::function<void(const QJsonObject &)> done);

// ---- pure helpers (unit-tested) ---------------------------------------------

/** transcribe_audio's arguments as a request (the model's name is not
 *  resolved here). Empty string = fine, else the error for the caller. */
QString requestFromArgs(const QJsonObject &args, TranscribeService::Request *request, bool *openAsTab);
/** A finished job for a language model: tracks, tempo and bars, timings, hints. */
QJsonObject resultJson(const TranscribeService::Result &result);

/** compare_with_recording's arguments. */
struct Comparison {
    QString audioPath;   ///< empty = the recording heard last
    QString model;       ///< empty = the Transcribe tab's
    int readings = 3;
    TranscribeCheck::Options options;
};
/** Empty string = fine, else the error for the caller. */
QString comparisonFromArgs(const QJsonObject &args, Comparison *comparison);

/** \a file checked against a recording - the tool's work, and the check
 *  dialog's: at once when readings of the recording exist (TranscribeService::
 *  evidence(), the free ones first), else after a listenOnly job that makes
 *  the missing ones. \a done gets TranscribeCheck::run()'s answer or an error,
 *  never inside this call - the answer in English for a tool, and with it the
 *  text for a person (Phase 54): the error, or why nothing was changed (empty
 *  when there is neither). The edits go to \a file alone, whichever tab is in
 *  front by then; a file closed meanwhile gets an error. Refused during a live
 *  collaboration session. \a actor names it in the undo history (english() is
 *  the job's source). Returns what cancels it - without waiting, a no-op once
 *  done. */
std::function<void()> startComparison(const Comparison &comparison, MidiFile *file, const UiText &actor,
                                      std::function<void(const QJsonObject &result, const UiText &shown)> done);

} // namespace TranscribeTools

#endif // TRANSCRIBETOOLS_H
