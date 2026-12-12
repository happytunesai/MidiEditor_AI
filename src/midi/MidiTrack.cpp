/*
 * MidiEditor
 * Copyright (C) 2010  Markus Schwenk
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.+
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include "MidiTrack.h"

#include "../gui/Appearance.h"
#include "../MidiEvent/TextEvent.h"
#include "MidiChannel.h"
#include "MidiFile.h"
#include "TrackNames.h"

MidiTrack::MidiTrack(MidiFile *file)
    : ProtocolEntry() {
    _number = 0;
    _nameEvent = 0;
    _file = file;
    _hidden = false;
    _muted = false;
    _assignedChannel = -1;
}

MidiTrack::MidiTrack(MidiTrack &other)
    : QObject()
      , ProtocolEntry(other) {
    _number = other._number;
    _nameEvent = other._nameEvent;
    _file = other._file;
    _hidden = other._hidden;
    _muted = other._muted;
    _assignedChannel = other._assignedChannel; // TEST-001: was silently re-initialised to -1 on every undo/redo snapshot
}

MidiTrack::~MidiTrack() {
}

MidiFile *MidiTrack::file() {
    return _file;
}

QString MidiTrack::name() {
    if (_nameEvent) {
        return _nameEvent->text();
    }
    // English: the name is copied into other documents (copyToFile()), compared
    // and sent to the AI. Widgets show TrackNames::shown() instead.
    return TrackNames::untitled();
}

void MidiTrack::setName(QString name) {
    if (!_nameEvent) {
        _nameEvent = new TextEvent(16, this);
        _nameEvent->setType(TextEvent::TRACKNAME);
        _file->channel(16)->insertEvent(_nameEvent, 0);
    }

    _nameEvent->setText(name);
    emit trackChanged();
}

int MidiTrack::number() {
    return _number;
}

void MidiTrack::setNumber(int number) {
    ProtocolEntry *toCopy = copy();
    _number = number;
    protocol(toCopy, this);
}

void MidiTrack::setNameEvent(TextEvent *nameEvent) {
    if ((_nameEvent) && (_nameEvent->type() == TextEvent::TRACKNAME)) {
        _nameEvent->setType(TextEvent::TEXT);
    }
    ProtocolEntry *toCopy = copy();
    _nameEvent = nameEvent;
    if (_nameEvent) {
        _nameEvent->setType(TextEvent::TRACKNAME);
    }
    protocol(toCopy, this);
    emit trackChanged();
}

TextEvent *MidiTrack::nameEvent() {
    return _nameEvent;
}

ProtocolEntry *MidiTrack::copy() {
    return new MidiTrack(*this);
}

void MidiTrack::reloadState(ProtocolEntry *entry) {
    MidiTrack *other = dynamic_cast<MidiTrack *>(entry);
    if (!other) {
        return;
    }
    _number = other->_number;
    _nameEvent = other->_nameEvent;
    _file = other->_file;
    _hidden = other->_hidden;
    _muted = other->_muted;
    _assignedChannel = other->_assignedChannel; // TEST-001
}

void MidiTrack::setHidden(bool hidden) {
    ProtocolEntry *toCopy = copy();
    _hidden = hidden;
    // FOCUS-DEADEYE-001: an explicit visibility action ends the focus overlay
    // for this track. Otherwise setHidden(false) from the Tracks-panel eye or
    // the Track menu would leave the track invisible (hidden() still ORs the
    // overlay in) - a dead control that nevertheless pushes an undo step.
    // Not part of the snapshot above: the overlay is view state, so undoing
    // this step restores _hidden only, never the overlay.
    _focusHidden = false;
    protocol(toCopy, this);
    emit trackChanged();
}

bool MidiTrack::hidden() {
    // The focus overlay (workbench focus mode) hides on top of the
    // document state - view-only, never part of any undo snapshot.
    // Document-state readers want hiddenByUser() instead.
    return _hidden || _focusHidden;
}

void MidiTrack::setMuted(bool muted) {
    ProtocolEntry *toCopy = copy();
    _muted = muted;
    protocol(toCopy, this);
    emit trackChanged();
}

bool MidiTrack::muted() {
    return _muted;
}

QColor *MidiTrack::color() {
    return Appearance::trackColor(number());
}

MidiTrack *MidiTrack::copyToFile(MidiFile *file) {
    file->addTrack();
    MidiTrack *newTrack = file->tracks()->last();
    newTrack->setName(this->name());

    file->registerCopiedTrack(this, newTrack, this->file());

    return newTrack;
}

void MidiTrack::assignChannel(int ch) {
    _assignedChannel = ch;
}

int MidiTrack::assignedChannel() {
    return _assignedChannel;
}
