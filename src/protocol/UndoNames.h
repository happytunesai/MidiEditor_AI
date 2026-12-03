/*
 * MidiEditor AI
 *
 * UndoNames - undo step names with a number or a field in them (Phase 54, the
 * display bridge).
 *
 * An undo step name is shown in the Protocol list (display()) and sent to
 * collaboration peers and into the shared history file (english(), see
 * LiveSession::actionLabelFor). A name with a value is therefore one UiText
 * with a placeholder or a count - never a translated fragment glued to a
 * number - so both renderings are whole sentences. The contexts are those of
 * the classes that start the steps.
 *
 * Header only (Qt Core and UiText), so the tests can build every name.
 */

#ifndef UNDONAMES_H_
#define UNDONAMES_H_

#include <QtGlobal>

#include "../UiText.h"

namespace UndoNames {

/** MainWindow: Remove all events from channel \a channel. */
inline UiText removeAllEventsFromChannel(int channel) {
    return UiText::translate("MainWindow", "Remove all events from channel %1").arg(channel);
}

/** MainWindow: Move selected events to channel \a channel. */
inline UiText moveEventsToChannel(int channel) {
    return UiText::translate("MainWindow", "Move selected events to channel %1").arg(channel);
}

/** MainWindow: Move selected events to track \a track. */
inline UiText moveEventsToTrack(int track) {
    return UiText::translate("MainWindow", "Move selected events to track %1").arg(track);
}

/** EventTool: paste of \a count events from the editor's own clipboard. */
inline UiText pasteEvents(int count) {
    return UiText::translate("EventTool", "Paste %n event(s)", nullptr, count);
}

/** EventTool: paste of \a count events from the clipboard shared between
 *  editor windows. */
inline UiText pasteSharedEvents(int count) {
    return UiText::translate("EventTool", "Paste %n event(s) from shared clipboard", nullptr, count);
}

/** EventWidget: an edit in the event table. \a fieldLabel is the field's
 *  English label as the table's source text has it ("On Tick", "Velocity",
 *  ...); every field has a whole name of its own. */
inline UiText editedField(const QString &fieldLabel) {
    struct Entry {
        const char *label;
        const char *name;
    };
    static const Entry kEntries[] = {
        {"On Tick", QT_TRANSLATE_NOOP("EventWidget", "Edited on tick")},
        {"Off Tick", QT_TRANSLATE_NOOP("EventWidget", "Edited off tick")},
        {"Duration", QT_TRANSLATE_NOOP("EventWidget", "Edited duration")},
        {"Value", QT_TRANSLATE_NOOP("EventWidget", "Edited value")},
        {"Channel", QT_TRANSLATE_NOOP("EventWidget", "Edited channel")},
        {"Control", QT_TRANSLATE_NOOP("EventWidget", "Edited control")},
        {"Note", QT_TRANSLATE_NOOP("EventWidget", "Edited note")},
        {"Key", QT_TRANSLATE_NOOP("EventWidget", "Edited key")},
        {"Velocity", QT_TRANSLATE_NOOP("EventWidget", "Edited velocity")},
        {"Program", QT_TRANSLATE_NOOP("EventWidget", "Edited program")},
        {"Data", QT_TRANSLATE_NOOP("EventWidget", "Edited data")},
        {"Tempo", QT_TRANSLATE_NOOP("EventWidget", "Edited tempo")},
        {"Type", QT_TRANSLATE_NOOP("EventWidget", "Edited type")},
        {"Text", QT_TRANSLATE_NOOP("EventWidget", "Edited text")},
        {"Numerator", QT_TRANSLATE_NOOP("EventWidget", "Edited numerator")},
        {"Denominator", QT_TRANSLATE_NOOP("EventWidget", "Edited denominator")},
        {"Track", QT_TRANSLATE_NOOP("EventWidget", "Edited track")},
    };
    for (const Entry &entry : kEntries) {
        if (fieldLabel == QLatin1String(entry.label)) {
            return UiText::translate("EventWidget", entry.name);
        }
    }
    return UiText::translate("EventWidget", "Edited event");
}

} // namespace UndoNames

#endif // UNDONAMES_H_
