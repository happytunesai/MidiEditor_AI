/*
 * MidiEditor AI
 *
 * ToolNames - see ToolNames.h.
 */

#include "ToolNames.h"

namespace ToolNames {

UiText name(const QString &id) {
    // One context for the tools' names: the tool buttons, the tool tips and
    // the presenter's tool in a live session show the same texts.
    if (id == QLatin1String("standard")) return UiText::translate("ToolNames", "Standard Tool");
    if (id == QLatin1String("new_note")) return UiText::translate("ToolNames", "Create new Events");
    if (id == QLatin1String("eraser")) return UiText::translate("ToolNames", "Eraser (remove Events)");
    if (id == QLatin1String("select_single")) return UiText::translate("ToolNames", "Select single Events");
    if (id == QLatin1String("select_box")) return UiText::translate("ToolNames", "Select Events (Box)");
    if (id == QLatin1String("select_left"))
        return UiText::translate("ToolNames", "Select all Events on the left side");
    if (id == QLatin1String("select_right"))
        return UiText::translate("ToolNames", "Select all Events on the right side");
    if (id == QLatin1String("move_all")) return UiText::translate("ToolNames", "Move Events (all directions)");
    if (id == QLatin1String("move_up_down")) return UiText::translate("ToolNames", "Move Events (up and down)");
    if (id == QLatin1String("move_left_right"))
        return UiText::translate("ToolNames", "Move Events (left and right)");
    if (id == QLatin1String("change_size"))
        return UiText::translate("ToolNames", "Change the duration of the selected event");
    if (id == QLatin1String("measure")) return UiText::translate("ToolNames", "Insert or delete measures");
    if (id == QLatin1String("time_signature")) return UiText::translate("ToolNames", "Edit time signatures");
    if (id == QLatin1String("tempo")) return UiText::translate("ToolNames", "Edit tempo");
    if (id == QLatin1String("glue")) return UiText::translate("ToolNames", "Glue notes");
    if (id == QLatin1String("scissors")) return UiText::translate("ToolNames", "Split notes");
    if (id == QLatin1String("delete_overlaps")) return UiText::translate("ToolNames", "Delete overlapping notes");
    //: the tool that spreads the notes of a chord like a strum on a guitar
    if (id == QLatin1String("strummer")) return UiText::translate("ToolNames", "Strummer");
    return UiText();
}

QString shown(const QString &id, const QString &fallback) {
    const UiText own = id.isEmpty() ? UiText() : name(id);
    return own.isEmpty() ? fallback : own.display();
}

} // namespace ToolNames
