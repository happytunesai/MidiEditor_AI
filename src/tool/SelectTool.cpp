/*
 * MidiEditor
 * Copyright (C) 2010  Markus Schwenk
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include "SelectTool.h"
#include "Selection.h"
#include "../MidiEvent/MidiEvent.h"
#include "../MidiEvent/OffEvent.h"
#include "../gui/MatrixWidget.h"
#include "../gui/Appearance.h"
#include "../midi/MidiFile.h"
#include "../protocol/Protocol.h"
#include "StandardTool.h"

SelectTool::SelectTool(int type)
    : EventTool() {
    stool_type = type;
    x_rect = 0;
    y_rect = 0;
    _pressed = false;
    switch (stool_type) {
        case SELECTION_TYPE_BOX: {
            setImage(":/run_environment/graphics/tool/select_box.png");
            setToolId(QStringLiteral("select_box")); // name: ToolNames
            break;
        }
        case SELECTION_TYPE_SINGLE: {
            setImage(":/run_environment/graphics/tool/select_single.png");
            setToolId(QStringLiteral("select_single")); // name: ToolNames
            break;
        }
        case SELECTION_TYPE_LEFT: {
            setImage(":/run_environment/graphics/tool/select_left.png");
            setToolId(QStringLiteral("select_left")); // name: ToolNames
            break;
        }
        case SELECTION_TYPE_RIGHT: {
            setImage(":/run_environment/graphics/tool/select_right.png");
            setToolId(QStringLiteral("select_right")); // name: ToolNames
            break;
        }
    }
}

SelectTool::SelectTool(SelectTool &other)
    : EventTool(other) {
    stool_type = other.stool_type;
    x_rect = 0;
    y_rect = 0;
    _pressed = false;
}

void SelectTool::draw(QPainter *painter) {
    paintSelectedEvents(painter);
    if (stool_type == SELECTION_TYPE_BOX && (x_rect || y_rect)) {
        painter->setPen(Appearance::borderColor());
        QColor selectionColor = Appearance::foregroundColor();
        selectionColor.setAlpha(100);
        painter->setBrush(selectionColor);
        painter->drawRect(x_rect, y_rect, mouseX - x_rect, mouseY - y_rect);
    } else if (stool_type == SELECTION_TYPE_RIGHT || stool_type == SELECTION_TYPE_LEFT) {
        if (mouseIn) {
            painter->setPen(Appearance::borderColor());
            QColor selectionColor = Appearance::foregroundColor();
            selectionColor.setAlpha(100);
            painter->setBrush(selectionColor);
            if (stool_type == SELECTION_TYPE_LEFT) {
                painter->drawRect(0, 0, mouseX, matrixWidget->height() - 1);
            } else {
                painter->drawRect(mouseX, 0, matrixWidget->width() - 1, matrixWidget->height() - 1);
            }
        }
    }
}

bool SelectTool::press(bool leftClick) {
    Q_UNUSED(leftClick);
    _pressed = true;
    if (stool_type == SELECTION_TYPE_BOX) {
        y_rect = mouseY;
        x_rect = mouseX;
    }
    return true;
}

bool SelectTool::release() {
    if (!file()) {
        // The gesture is over either way - a stale flag would let the next
        // press-less release (right-click) fall through into the main action.
        _pressed = false;
        return false;
    }
    file()->protocol()->startNewAction(UiText::translate("SelectTool", "Selection changed"), image());
    ProtocolEntry *toCopy = copy();

    if (!QApplication::keyboardModifiers().testFlag(Qt::ShiftModifier) && !QApplication::keyboardModifiers().testFlag(Qt::ControlModifier)) {
        clearSelection();
    }

    // Build selection list locally, then set once (selectedEvents() returns by value)
    QList<MidiEvent *> newSelection = Selection::instance()->selectedEvents();
    bool ctrlHeld = QApplication::keyboardModifiers().testFlag(Qt::ControlModifier);

    if (stool_type == SELECTION_TYPE_BOX || stool_type == SELECTION_TYPE_SINGLE) {
        int x_start, y_start, x_end, y_end;
        if (stool_type == SELECTION_TYPE_BOX) {
            x_start = x_rect;
            y_start = y_rect;
            x_end = mouseX;
            y_end = mouseY;
            if (x_start > x_end) {
                int tmp = x_start;
                x_start = x_end;
                x_end = tmp;
            }
            if (y_start > y_end) {
                int tmp = y_start;
                y_start = y_end;
                y_end = tmp;
            }
        } else if (stool_type == SELECTION_TYPE_SINGLE) {
            x_start = mouseX;
            y_start = mouseY;
            x_end = mouseX + 1;
            y_end = mouseY + 1;
        }
        foreach(MidiEvent* event, *(matrixWidget->activeEvents())) {
            if (inRect(event, x_start, y_start, x_end, y_end)) {
                if (dynamic_cast<OffEvent *>(event) || event->track()->hidden()) {
                    continue;
                }
                if (ctrlHeld) {
                    // Ctrl+drag: deselect events in box
                    newSelection.removeAll(event);
                } else if (!newSelection.contains(event)) {
                    newSelection.append(event);
                }
            }
        }
    } else if (stool_type == SELECTION_TYPE_RIGHT || stool_type == SELECTION_TYPE_LEFT) {
        int tick = file()->tick(matrixWidget->msOfXPos(mouseX));
        int start, end;
        if (stool_type == SELECTION_TYPE_LEFT) {
            start = 0;
            end = tick;
        } else if (stool_type == SELECTION_TYPE_RIGHT) {
            end = file()->endTick();
            start = tick;
        }
        // eventsBetween() heap-allocates the list and hands ownership over;
        // iterating the dereferenced pointer directly leaked it on every click.
        QList<MidiEvent *> *between = file()->eventsBetween(start, end);
        foreach(MidiEvent* event, *between) {
            if (dynamic_cast<OffEvent *>(event) || event->track()->hidden()) {
                continue;
            }
            if (ctrlHeld) {
                newSelection.removeAll(event);
            } else if (!newSelection.contains(event)) {
                newSelection.append(event);
            }
        }
        delete between;
    }

    Selection::instance()->setSelection(newSelection);

    x_rect = 0;
    y_rect = 0;
    _pressed = false;

    protocol(toCopy, this);
    file()->protocol()->endAction();
    if (_standardTool) {
        Tool::setCurrentTool(_standardTool);
        _standardTool->move(mouseX, mouseY);
        _standardTool->release();
    }
    return true;
}

bool SelectTool::inRect(MidiEvent *event, int x_start, int y_start, int x_end, int y_end) {
    return pointInRect(event->x(), event->y(), x_start, y_start, x_end, y_end) ||
           pointInRect(event->x(), event->y() + event->height(), x_start, y_start, x_end, y_end) ||
           pointInRect(event->x() + event->width(), event->y(), x_start, y_start, x_end, y_end) ||
           pointInRect(event->x() + event->width(), event->y() + event->height(), x_start, y_start, x_end, y_end) ||
           pointInRect(x_start, y_start, event->x(), event->y(), event->x() + event->width(), event->y() + event->height());
}

bool SelectTool::move(int mouseX, int mouseY) {
    EditorTool::move(mouseX, mouseY);
    return true;
}

ProtocolEntry *SelectTool::copy() {
    return new SelectTool(*this);
}

void SelectTool::reloadState(ProtocolEntry *entry) {
    SelectTool *other = dynamic_cast<SelectTool *>(entry);
    if (!other) {
        return;
    }
    EventTool::reloadState(entry);
    x_rect = 0;
    y_rect = 0;
    _pressed = false;
    stool_type = other->stool_type;
}

bool SelectTool::releaseOnly() {
    // releaseOnly() is the "do NOT run the main action" hook. MatrixWidget also
    // routes a plain right-click release here, and the matching press was
    // suppressed - running release() then wiped the selection and rebuilt it
    // from a box anchored at the widget origin, which the context menu that
    // follows would act on. Only a release that belongs to our own press may
    // finish the gesture (a box dragged out of the tool area still completes).
    if (!_pressed) {
        x_rect = 0;
        y_rect = 0;
        if (_standardTool) {
            Tool::setCurrentTool(_standardTool);
            _standardTool->move(mouseX, mouseY);
            _standardTool->release();
        }
        return true;
    }
    return release();
}

bool SelectTool::showsSelection() {
    return true;
}
