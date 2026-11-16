#ifndef TRANSCRIBECOMPARE_H
#define TRANSCRIBECOMPARE_H

/*
 * Experimental audio transcription (playground): a document's notes against
 * what the model hears in a recording.
 *
 * The evidence is a number of readings of the recording (the same audio cut
 * into the model's 5 s chunks at different places, see TranscribeService).
 * One reading misses about half of the notes and makes some up; which ones
 * differs from reading to reading. So for every note of the document the
 * question is "how many readings have a note of this pitch starting here?" -
 * none is a strong hint that the note is not in the recording - and the other
 * way round: what did several readings hear that the document lacks?
 *
 * Only pitch and start count: the instrument a reading names and the length
 * of a note are too unsure to hold a note against.
 *
 * Pure (QtCore only).
 */

#include "MuScriptorTokens.h"

#include <QList>

namespace TranscribeCompare {

struct DocumentNote {
    bool drum = false;
    int pitch = 0;
    double onset = 0.0;   ///< seconds of the recording
};

struct Options {
    double tolerance = 0.08;   ///< seconds a start may be off
    /** A pitched note counts as heard in any octave (arrangements that moved a
     *  part up or down; a model that wrote a bass line an octave high). */
    bool anyOctave = false;
};

struct Result {
    int readings = 0;
    /** Per document note, in its order: how many readings have it (0 = none). */
    QList<int> heardBy;
    /** What the readings heard and the document lacks, by onset; Note::votes
     *  is the number of readings that have it. */
    QList<MuScriptorTokens::Note> missing;
};

Result compare(const QList<DocumentNote> &document, const QList<QList<MuScriptorTokens::Note>> &readings,
               const Options &options);

struct Offset {
    double seconds = 0.0;   ///< the document's notes are this much later than the readings'
    int pairs = 0;          ///< notes of the document that fit with it
    int pairsAtZero = 0;    ///< ... and without any shift
};

/** The shift between a document and the readings when nobody says what it is
 *  (a file written with bar lines on the downbeats starts the music a part of
 *  a bar late): the most common difference between starts of the same pitch,
 *  searched \a range seconds either way in steps of 10 ms. */
Offset likelyOffset(const QList<DocumentNote> &document, const QList<QList<MuScriptorTokens::Note>> &readings,
                    double range = 8.0);

} // namespace TranscribeCompare

#endif // TRANSCRIBECOMPARE_H
