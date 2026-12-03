/*
 * MidiEditor AI
 *
 * ToolNames - see ToolNames.h.
 */

#include "ToolNames.h"

namespace ToolNames {

UiText name(const QString &id) {
    // The tools' texts were QObject::tr() in the tool classes: the context
    // stays "QObject", so the translations keep their entries.
    if (id == QLatin1String("standard")) return UiText::translate("QObject", "Standard Tool");
    if (id == QLatin1String("new_note")) return UiText::translate("QObject", "Create new Events");
    if (id == QLatin1String("eraser")) return UiText::translate("QObject", "Eraser (remove Events)");
    if (id == QLatin1String("select_single")) return UiText::translate("QObject", "Select single Events");
    if (id == QLatin1String("select_box")) return UiText::translate("QObject", "Select Events (Box)");
    if (id == QLatin1String("select_left"))
        return UiText::translate("QObject", "Select all Events on the left side");
    if (id == QLatin1String("select_right"))
        return UiText::translate("QObject", "Select all Events on the right side");
    if (id == QLatin1String("move_all")) return UiText::translate("QObject", "Move Events (all directions)");
    if (id == QLatin1String("move_up_down")) return UiText::translate("QObject", "Move Events (up and down)");
    if (id == QLatin1String("move_left_right"))
        return UiText::translate("QObject", "Move Events (left and right)");
    if (id == QLatin1String("change_size"))
        return UiText::translate("QObject", "Change the duration of the selected event");
    // Plain English names until the visible gaps are wrapped.
    if (id == QLatin1String("measure")) return UiText::verbatim(QStringLiteral("Insert or delete measures"));
    if (id == QLatin1String("time_signature")) return UiText::verbatim(QStringLiteral("Edit time signatures"));
    if (id == QLatin1String("tempo")) return UiText::verbatim(QStringLiteral("Edit tempo"));
    if (id == QLatin1String("glue")) return UiText::verbatim(QStringLiteral("Glue notes"));
    if (id == QLatin1String("scissors")) return UiText::verbatim(QStringLiteral("Split notes"));
    if (id == QLatin1String("delete_overlaps")) return UiText::verbatim(QStringLiteral("Delete overlapping notes"));
    if (id == QLatin1String("strummer")) return UiText::verbatim(QStringLiteral("Strummer"));
    return UiText();
}

QString shown(const QString &id, const QString &fallback) {
    const UiText own = id.isEmpty() ? UiText() : name(id);
    return own.isEmpty() ? fallback : own.display();
}

} // namespace ToolNames
