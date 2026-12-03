/*
 * MidiEditor AI
 *
 * UiTextJoin - two messages in a row as one UiText (Phase 54, the display
 * bridge; see UiText.h).
 *
 * Some producers put a whole sentence of their own after another one
 * ("Generating on this PC..." and a note about the run). Both parts are
 * UiText; the result has to stay one, so that english() and display() each
 * render BOTH parts in their language. The patterns are catalog entries: a
 * language can put sentences, list parts or lines together its own way. A
 * fragment glued to a sentence (" (track 3)") is no case for a join - it
 * belongs into the sentence as a placeholder.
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
    if (second.isEmpty()) {
        return first;
    }
    if (first.isEmpty()) {
        return second;
    }
    return UiText::translate("UiTextJoin", "%1 %2", "two sentences in a row").arg(first).arg(second)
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
    if (second.isEmpty()) {
        return first;
    }
    if (first.isEmpty()) {
        return second;
    }
    return UiText::translate("UiTextJoin", "%1\n%2", "two messages on two lines").arg(first).arg(second)
        .withKind(first.kind(), first.httpStatus());
}

} // namespace UiTextJoin

#endif // UITEXTJOIN_H_
