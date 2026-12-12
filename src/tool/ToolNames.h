/*
 * MidiEditor AI
 *
 * ToolNames - the editing tools by identifier (Phase 54, the display bridge).
 *
 * Every editing tool has a stable identifier ("select_box", "eraser", ...)
 * and a name with two renderings. The name is shown on the tool's button and
 * in its tooltip; a collaboration presenter sends the identifier (and the
 * English name for peers on older versions) in the view-state frame, and the
 * viewer shows its own name for the identifier - never the presenter's
 * interface language.
 *
 * Qt Core and UiText only, so tests can use it without the tool classes.
 */

#ifndef TOOLNAMES_H_
#define TOOLNAMES_H_

#include <QString>

#include "../UiText.h"

namespace ToolNames {

/** The name of the tool with the identifier \a id; an empty UiText for an
 *  unknown identifier (a tool of a newer version). */
UiText name(const QString &id);

/** What a viewer shows for the presenter's tool: its own name for \a id in
 *  the interface language, else \a fallback - the name the presenter sent
 *  (an older presenter sends no identifier). */
QString shown(const QString &id, const QString &fallback);

} // namespace ToolNames

#endif // TOOLNAMES_H_
