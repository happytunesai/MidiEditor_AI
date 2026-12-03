/*
 * MidiEditor AI
 *
 * UiTextJoin - two messages in a row as one UiText (Phase 54, the display
 * bridge; see UiText.h).
 *
 * Some producers glue a sentence of their own to another one ("Waiting for
 * the GPU..." + " " + a note about the run). Both parts are UiText; the glued
 * result has to stay one, so that english() and display() each render BOTH
 * parts in their language. The patterns have no catalog entry (lupdate reads
 * string literals in calls only) - they are glue, not text. A glued pair is
 * kept only until its parts are rewritten as one sentence with placeholders.
 *
 * Header-only (Qt Core and UiText).
 */

#ifndef UITEXTJOIN_H_
#define UITEXTJOIN_H_

#include "UiText.h"

namespace UiTextJoin {

/** \a first and \a second separated by one space; either one alone when the
 *  other is empty. The result keeps \a first's kind. */
inline UiText spaced(const UiText &first, const UiText &second) {
    static const char kContext[] = "UiTextJoin";
    static const char kPattern[] = "%1 %2";
    if (second.isEmpty()) {
        return first;
    }
    if (first.isEmpty()) {
        return second;
    }
    return UiText::translate(kContext, kPattern).arg(first).arg(second)
        .withKind(first.kind(), first.httpStatus());
}

/** \a first directly followed by \a second (the second part brings its own
 *  leading space or punctuation). The result keeps \a first's kind. */
inline UiText adjoined(const UiText &first, const UiText &second) {
    static const char kContext[] = "UiTextJoin";
    static const char kPattern[] = "%1%2";
    if (second.isEmpty()) {
        return first;
    }
    if (first.isEmpty()) {
        return second;
    }
    return UiText::translate(kContext, kPattern).arg(first).arg(second)
        .withKind(first.kind(), first.httpStatus());
}

/** \a first and \a second as the parts of a list ("%1, %2" - a language
 *  can choose another separator); either one alone when the other is empty.
 *  The result keeps \a first's kind. */
inline UiText listed(const UiText &first, const UiText &second) {
    if (second.isEmpty()) {
        return first;
    }
    if (first.isEmpty()) {
        return second;
    }
    return UiText::translate("UiTextJoin", "%1, %2", "a list: the parts so far, the next part")
        .arg(first).arg(second)
        .withKind(first.kind(), first.httpStatus());
}

/** \a first and \a second on two lines; either one alone when the other is
 *  empty. The result keeps \a first's kind. */
inline UiText lines(const UiText &first, const UiText &second) {
    static const char kContext[] = "UiTextJoin";
    static const char kPattern[] = "%1\n%2";
    if (second.isEmpty()) {
        return first;
    }
    if (first.isEmpty()) {
        return second;
    }
    return UiText::translate(kContext, kPattern).arg(first).arg(second)
        .withKind(first.kind(), first.httpStatus());
}

} // namespace UiTextJoin

#endif // UITEXTJOIN_H_
