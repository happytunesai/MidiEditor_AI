#ifndef TRANSCRIBECHECK_H
#define TRANSCRIBECHECK_H

/*
 * Audio transcription: a document checked against a
 * recording - the document side of TranscribeCompare.
 *
 * run() reads the document's notes, puts them on the recording's time (the
 * tempo map, and the delay a transcription with bar lines on the downbeats
 * was written with), asks TranscribeCompare how many readings have each note,
 * and reports: totals, per track, the measures that fit worst, the notes no
 * reading has and the notes the readings heard that are not there. On request
 * it removes the former and adds the latter - one undo step. It does not edit
 * a document that plainly is not this recording's (too many of its notes in
 * no reading): that is what a caller bound to the wrong tab looks like - nor
 * one whose shift against the recording it can only guess at.
 *
 * Evidence it cannot judge by is left alone: a note of an instrument some of
 * the readings were not allowed to write (a reading limited to a list has no
 * drum hit unless drums were listed) is neither counted as unheard nor
 * removed. A snapped transcription's notes (the file's snap marker) may be off
 * by half a grid step, and the notes the check adds are snapped the same way.
 *
 * The readings come from TranscribeService (its evidence); the tool
 * compare_with_recording (TranscribeTools) puts the two together.
 */

#include "MuScriptorTokens.h"
#include "../UiText.h"

#include <QJsonObject>
#include <QList>
#include <QString>
#include <QStringList>

class MidiFile;

namespace TranscribeCheck {

struct Options {
    int fromMeasure = 0;   ///< 1-based; 0 = from the start
    int toMeasure = 0;     ///< 1-based, included; 0 = to the end
    int trackIndex = -1;   ///< -1 = every track
    double toleranceSeconds = 0.08;
    bool anyOctave = false;
    /** Seconds the document's music is later than the recording's. Not given:
     *  the file's own note of it (markedOffset), else what fits best. */
    bool hasOffset = false;
    double offsetSeconds = 0.0;
    int listNotes = 40;                ///< how many notes each list names at most
    int removeHeardByFewerThan = 0;    ///< > 0: remove the notes in scope fewer readings have
    int addHeardByAtLeast = 0;         ///< > 0: add the notes in scope at least that many readings heard
    /** Per reading (in the order of run()'s readings): the instruments it
     *  could write, empty = any (TranscribeService::Evidence::limits). A
     *  missing entry counts as free. */
    QList<QStringList> readingLimits;
};

/** How much later than the recording a transcription's notes were written: the
 *  delay that puts bar lines on the downbeats less the lag the notes were moved
 *  back by (the markers "muscriptor:bar_offset=" and "muscriptor:onset_delay="
 *  of the file); 0 and \a found false when the file has neither. */
double markedOffset(MidiFile *file, bool *found = nullptr);

/** The grid a transcription's notes were snapped to (its marker
 *  TranscribeMidi::snapMarker()): false when the file says nothing of it. */
bool markedSnap(MidiFile *file, int *subdivision, double *strength);

/** The check, and the edits when asked for. \a actor names who did it in the
 *  undo history. The numbers describe the document before the edits. The
 *  answer is written for the AI (English, tool parameter names); \a shown,
 *  when given, gets the text for a person (Phase 54): the error, or why
 *  nothing was changed - empty when there is neither. */
QJsonObject run(MidiFile *file, const QList<QList<MuScriptorTokens::Note>> &readings, const Options &options,
                const UiText &actor, UiText *shown = nullptr);
/** run() for a caller named by a name ("MidiPilot", an MCP client's). */
inline QJsonObject run(MidiFile *file, const QList<QList<MuScriptorTokens::Note>> &readings, const Options &options,
                       const QString &actor, UiText *shown = nullptr) {
    return run(file, readings, options, UiText::verbatim(actor), shown);
}

/** "C4" for 60, "F#2" for 42. */
QString noteName(int pitch);

} // namespace TranscribeCheck

#endif // TRANSCRIBECHECK_H
