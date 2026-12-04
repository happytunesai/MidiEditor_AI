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

#include "NewNoteTool.h"

#include "../MidiEvent/ChannelPressureEvent.h"
#include "../MidiEvent/ControlChangeEvent.h"
#include "../MidiEvent/KeyPressureEvent.h"
#include "../MidiEvent/KeySignatureEvent.h"
#include "../MidiEvent/MidiEvent.h"
#include "../MidiEvent/NoteOnEvent.h"
#include "../MidiEvent/PitchBendEvent.h"
#include "../MidiEvent/ProgChangeEvent.h"
#include "../MidiEvent/SysExEvent.h"
#include "../MidiEvent/TempoChangeEvent.h"
#include "../MidiEvent/TextEvent.h"
#include "../MidiEvent/TimeSignatureEvent.h"
#include "../MidiEvent/UnknownEvent.h"
#include "../gui/MatrixWidget.h"
#include "../midi/MidiChannel.h"
#include "../midi/MidiFile.h"
#include "../protocol/Protocol.h"
#include "StandardTool.h"

int NewNoteTool::_channel = 0;
int NewNoteTool::_track = 0;
int NewNoteTool::_durationDivisor = 0;

NewNoteTool::NewNoteTool()
    : EventTool() {
    inDrag = false;
    line = 0;
    xPos = 0;
    setImage(":/run_environment/graphics/tool/newnote.png");
    setToolId(QStringLiteral("new_note")); // name: ToolNames
}

NewNoteTool::NewNoteTool(NewNoteTool &other)
    : EventTool(other) {
    return;
}

ProtocolEntry *NewNoteTool::copy() {
    return new NewNoteTool(*this);
}

void NewNoteTool::reloadState(ProtocolEntry *entry) {
    NewNoteTool *other = dynamic_cast<NewNoteTool *>(entry);
    if (!other) {
        return;
    }
    EventTool::reloadState(entry);
}

void NewNoteTool::draw(QPainter *painter) {
    int currentX = rasteredX(mouseX);
    int drawLine = -1;
    int drawX = 0;
    int drawCurrentX = 0;
    bool doDrawNote = false;

    if (inDrag) {
        drawLine = line;
        drawX = xPos;
        drawCurrentX = currentX;

        if (effectiveDurationDivisor() > 0 && line <= 127) {
            int startTick;
            rasteredX(xPos, &startTick);
            int durationTicks = (file()->ticksPerQuarter() * 4) / effectiveDurationDivisor();
            int endMs = file()->msOfTick(startTick + durationTicks);
            drawCurrentX = matrixWidget->xPosOfMs(endMs);
        }
        doDrawNote = true;
    } else if (effectiveDurationDivisor() > 0 && mouseY >= 0) {
        drawLine = matrixWidget->lineAtY(mouseY);
        if (drawLine >= 0 && drawLine <= 127) {
            doDrawNote = true;
            drawX = currentX;
            int startTick;
            rasteredX(drawX, &startTick);
            int durationTicks = (file()->ticksPerQuarter() * 4) / effectiveDurationDivisor();
            int endMs = file()->msOfTick(startTick + durationTicks);
            drawCurrentX = matrixWidget->xPosOfMs(endMs);
        }
    }

    if (doDrawNote) {
        if (!inDrag) {
            painter->setOpacity(0.3);
        }
        if (drawLine <= 127) {
            int y = matrixWidget->yPosOfLine(drawLine);
            painter->fillRect(drawX, y, drawCurrentX - drawX, matrixWidget->lineHeight(), Qt::black);
            painter->setPen(Qt::gray);
            painter->drawLine(drawX, 0, drawX, matrixWidget->height());
            painter->drawLine(drawCurrentX, 0, drawCurrentX, matrixWidget->height());
            painter->setPen(Qt::black);
        } else {
            int y = matrixWidget->yPosOfLine(drawLine);
            painter->fillRect(drawCurrentX, y, 15, matrixWidget->lineHeight(), Qt::black);
            painter->setPen(Qt::gray);
            painter->drawLine(drawCurrentX, 0, drawCurrentX, matrixWidget->height());
            painter->drawLine(drawCurrentX + 15, 0, drawCurrentX + 15, matrixWidget->height());
            painter->setPen(Qt::black);
        }
        if (!inDrag) {
            painter->setOpacity(1.0);
        }
    }
}

bool NewNoteTool::press(bool leftClick) {
    Q_UNUSED(leftClick);
    inDrag = true;
    line = matrixWidget->lineAtY(mouseY);
    xPos = rasteredX(mouseX);
    return true;
}

bool NewNoteTool::release() {
    int startTick, endTick;
    int currentX = rasteredX(mouseX);
    inDrag = false;
    if (currentX < xPos || line > 127) {
        int temp = currentX;
        currentX = xPos;
        xPos = temp;
    }

    // get start/end tick if magnet
    rasteredX(currentX, &endTick);
    rasteredX(xPos, &startTick);

    // Preset duration override
    if (line <= 127 && effectiveDurationDivisor() > 0) {
        int durationTicks = (file()->ticksPerQuarter() * 4) / effectiveDurationDivisor();
        endTick = startTick + durationTicks;
        currentX = matrixWidget->xPosOfMs(file()->msOfTick(endTick));
    }

    MidiTrack *track = file()->track(_track);
    if (currentX - xPos > 2 || line > 127) {
        // note
        if (line >= 0 && line <= 127) {
            currentProtocol()->startNewAction(UiText::translate("NewNoteTool", "Create note"), image());

            NoteOnEvent *on = file()->channel(_channel)->insertNote(127 - line,
                                                                    startTick, endTick, 100, track);
            selectEvent(on, true, true);
            currentProtocol()->endAction();

            if (_standardTool) {
                Tool::setCurrentTool(_standardTool);
                _standardTool->move(mouseX, mouseY);
                _standardTool->release();
            }

            return true;
        } else {
            MidiTrack *generalTrack = file()->track(0);

            MidiEvent *event;
            // prog
            if (line == MidiEvent::PROG_CHANGE_LINE) {
                currentProtocol()->startNewAction(UiText::translate("NewNoteTool", "Create Program Change Event"),
                                                  image());

                event = new ProgChangeEvent(_channel, 0, track);
                int startMs = matrixWidget->msOfXPos(xPos);
                int startTick = file()->tick(startMs);
                file()->channel(_channel)->insertEvent(event, startTick);
                selectEvent(event, true, true);
                currentProtocol()->endAction();
            } else if (line == MidiEvent::TIME_SIGNATURE_EVENT_LINE) {
                currentProtocol()->startNewAction(UiText::translate("NewNoteTool", "Create Time Signature Event"),
                                                  image());

                // 4/4
                event = new TimeSignatureEvent(18, 4, 2, 24, 8, generalTrack);
                int startMs = matrixWidget->msOfXPos(xPos);
                int startTick = file()->tick(startMs);
                file()->channel(18)->insertEvent(event, startTick);
                selectEvent(event, true, true);
                currentProtocol()->endAction();
            } else if (line == MidiEvent::TEMPO_CHANGE_EVENT_LINE) {
                currentProtocol()->startNewAction(UiText::translate("NewNoteTool", "Create Tempo Change Event"),
                                                  image());
                // quarter = 120
                event = new TempoChangeEvent(17, 500000, generalTrack);
                int startMs = matrixWidget->msOfXPos(xPos);
                int startTick = file()->tick(startMs);
                file()->channel(17)->insertEvent(event, startTick);
                selectEvent(event, true, true);
                currentProtocol()->endAction();
            } else if (line == MidiEvent::KEY_SIGNATURE_EVENT_LINE) {
                currentProtocol()->startNewAction(UiText::translate("NewNoteTool", "Create Key Signature Event"),
                                                  image());
                event = new KeySignatureEvent(16, 0, false, generalTrack);

                int startMs = matrixWidget->msOfXPos(xPos);
                int startTick = file()->tick(startMs);
                file()->channel(16)->insertEvent(event, startTick);
                selectEvent(event, true, true);
                currentProtocol()->endAction();
            } else if (line == MidiEvent::CONTROLLER_LINE) {
                currentProtocol()->startNewAction(UiText::translate("NewNoteTool", "Create Control Change Event"),
                                                  image());
                event = new ControlChangeEvent(_channel, 0, 0, track);
                int startMs = matrixWidget->msOfXPos(xPos);
                int startTick = file()->tick(startMs);
                file()->channel(_channel)->insertEvent(event, startTick);
                selectEvent(event, true, true);
                currentProtocol()->endAction();
            } else if (line == MidiEvent::KEY_PRESSURE_LINE) {
                currentProtocol()->startNewAction(UiText::translate("NewNoteTool", "Create Key Pressure Event"),
                                                  image());
                event = new KeyPressureEvent(_channel, 127, 100, track);
                int startMs = matrixWidget->msOfXPos(xPos);
                int startTick = file()->tick(startMs);
                file()->channel(_channel)->insertEvent(event, startTick);
                selectEvent(event, true, true);
                currentProtocol()->endAction();
            } else if (line == MidiEvent::CHANNEL_PRESSURE_LINE) {
                currentProtocol()->startNewAction(UiText::translate("NewNoteTool", "Create Channel Pressure Event"), image());
                event = new ChannelPressureEvent(_channel, 100, track);
                int startMs = matrixWidget->msOfXPos(xPos);
                int startTick = file()->tick(startMs);
                file()->channel(_channel)->insertEvent(event, startTick);
                selectEvent(event, true, true);
                currentProtocol()->endAction();
            } else if (line == MidiEvent::PITCH_BEND_LINE) {
                currentProtocol()->startNewAction(
                    UiText::translate("NewNoteTool", "Create Pitch Bend Event"), image());
                event = new PitchBendEvent(_channel, 8192, track);
                int startMs = matrixWidget->msOfXPos(xPos);
                int startTick = file()->tick(startMs);
                file()->channel(_channel)->insertEvent(event, startTick);
                selectEvent(event, true, true);
                currentProtocol()->endAction();
            } else if (line == MidiEvent::TEXT_EVENT_LINE) {
                currentProtocol()->startNewAction(UiText::translate("NewNoteTool", "Create Text Event"), image());
                event = new TextEvent(16, track);
                TextEvent *textEvent = (TextEvent *) event;
                textEvent->setText("New Text Event");
                textEvent->setType(TextEvent::getTypeForNewEvents());
                int startMs = matrixWidget->msOfXPos(xPos);
                int startTick = file()->tick(startMs);
                file()->channel(16)->insertEvent(event, startTick);
                selectEvent(event, true, true);
                currentProtocol()->endAction();
            } else if (line == MidiEvent::UNKNOWN_LINE) {
                currentProtocol()->startNewAction(UiText::translate("NewNoteTool", "Create Unknown Event"), image());
                event = new UnknownEvent(16, 0x52, QByteArray(), track);
                int startMs = matrixWidget->msOfXPos(xPos);
                int startTick = file()->tick(startMs);
                file()->channel(16)->insertEvent(event, startTick);
                selectEvent(event, true, true);
                currentProtocol()->endAction();
            } else if (line == MidiEvent::SYSEX_LINE) {
                currentProtocol()->startNewAction(UiText::translate("NewNoteTool", "Create SysEx Event"), image());
                event = new SysExEvent(16, QByteArray(), track);
                int startMs = matrixWidget->msOfXPos(xPos);
                int startTick = file()->tick(startMs);
                file()->channel(16)->insertEvent(event, startTick);
                selectEvent(event, true, true);
                currentProtocol()->endAction();
            } else {
                if (_standardTool) {
                    Tool::setCurrentTool(_standardTool);
                    _standardTool->move(mouseX, mouseY);
                    _standardTool->release();
                }
                return true;
            }
        }
    }
    if (_standardTool) {
        Tool::setCurrentTool(_standardTool);
        _standardTool->move(mouseX, mouseY);
        _standardTool->release();
    }
    return true;
}

bool NewNoteTool::move(int mouseX, int mouseY) {
    EventTool::move(mouseX, mouseY);
    if (!inDrag && effectiveDurationDivisor() > 0) {
        matrixWidget->update();
        return true;
    }
    return inDrag;
}

bool NewNoteTool::releaseOnly() {
    inDrag = false;
    xPos = 0;
    // WHY: as the standard tool's delegate the pencil is current only for the
    // one press that picked it. A release that arrives outside the tool area
    // (or a plain right-click release) lands here instead of in release(), and
    // without handing back the pencil stayed current - the next click in the
    // grid drew a note. The New Note tool chosen on its own has no standard
    // tool and stays current, as before.
    if (_standardTool) {
        Tool::setCurrentTool(_standardTool);
        _standardTool->move(mouseX, mouseY);
        _standardTool->release();
    }
    return true;
}

int NewNoteTool::editTrack() {
    return _track;
}

int NewNoteTool::editChannel() {
    return _channel;
}

void NewNoteTool::setEditTrack(int i) {
    _track = i;
}

void NewNoteTool::setEditChannel(int i) {
    _channel = i;
}

int NewNoteTool::durationDivisor() {
    return _durationDivisor;
}

void NewNoteTool::setDurationDivisor(int div) {
    _durationDivisor = div;
}

int NewNoteTool::effectiveDurationDivisor() const {
    return _standardTool ? 0 : _durationDivisor;
}
