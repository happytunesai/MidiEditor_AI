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

#include "Protocol.h"

#include <QImage>

#include "../midi/MidiFile.h"
#include "ProtocolStep.h"

Protocol::Protocol(MidiFile *f) {
    _currentStep = 0;

    _file = f;

    _undoSteps = new QList<ProtocolStep *>;
    _redoSteps = new QList<ProtocolStep *>;
}

Protocol::~Protocol() {
    delete _currentStep;
    qDeleteAll(*_undoSteps);
    delete _undoSteps;
    qDeleteAll(*_redoSteps);
    delete _redoSteps;
}

void Protocol::enterUndoStep(ProtocolItem *item) {
    if (_currentStep) {
        _currentStep->addItem(item);
    } else {
        delete item;
    }

    emit protocolChanged();
}

void Protocol::undo(bool emitChanged) {
    if (!_undoSteps->empty()) {
        // Take last undoStep from the Stack
        ProtocolStep *step = _undoSteps->last();
        _undoSteps->removeLast();

        // release it and copy it to the redo Stack
        ProtocolStep *redoAction = step->releaseStep();
        if (redoAction) {
            _redoSteps->append(redoAction);
        }

        // delete the old Step
        delete step;

        if (emitChanged) {
            emit protocolChanged();
            emit actionFinished();
            emit undoRedoPerformed();
        }
    }
}

void Protocol::redo(bool emitChanged) {
    if (!_redoSteps->empty()) {
        // Take last redoSteo from the Stack
        ProtocolStep *step = _redoSteps->last();
        _redoSteps->removeLast();

        // release it and copy it to the undoStack
        ProtocolStep *undoAction = step->releaseStep();
        if (undoAction) {
            _undoSteps->append(undoAction);
        }

        // delete the old Step
        delete step;

        if (emitChanged) {
            emit protocolChanged();
            emit actionFinished();
            emit undoRedoPerformed();
        }
    }
}

void Protocol::startNewAction(const UiText &name, QImage *img, ProtocolOrigin origin) {
    // When there is a new Action started the redoStack has to be cleared
    qDeleteAll(*_redoSteps);
    _redoSteps->clear();

    // Any old Action is ended
    endAction();

    // create a new Step
    _currentStep = new ProtocolStep(name, img, origin);
}

void Protocol::startNewAction(const QString &description, QImage *img) {
    startNewAction(UiText::verbatim(description), img, ProtocolOrigin::Local);
}

void Protocol::endAction() {
    // only create the Step when it exists and its size is bigger 0
    if (_currentStep && _currentStep->items() > 0) {
        _undoSteps->append(_currentStep);
    } else {
        delete _currentStep;
    }

    // the action is ended so there is no currentStep
    _currentStep = 0;

    // the file has been changed
    _file->setSaved(false);

    emit protocolChanged();
    emit actionFinished();
}

int Protocol::stepsBack() {
    return _undoSteps->count();
}

int Protocol::stepsForward() {
    return _redoSteps->count();
}

ProtocolStep *Protocol::undoStep(int i) {
    return _undoSteps->at(i);
}

ProtocolStep *Protocol::redoStep(int i) {
    return _redoSteps->at(i);
}

void Protocol::goTo(ProtocolStep *toGo) {
    if (_undoSteps->contains(toGo)) {
        // do undo() until toGo is the last Step on the undoStack
        while (_undoSteps->last() != toGo && _undoSteps->size() > 1) {
            undo(false);
        }
    } else if (_redoSteps->contains(toGo)) {
        // Count steps to redo — cannot use contains() after redo()
        // because redo() deletes the step (use-after-free)
        int count = _redoSteps->size() - _redoSteps->indexOf(toGo);
        for (int i = 0; i < count && !_redoSteps->isEmpty(); i++) {
            redo(false);
        }
    }

    emit protocolChanged();
    emit actionFinished();
    emit undoRedoPerformed();
}

void Protocol::addEmptyAction(const UiText &name) {
    _undoSteps->append(new ProtocolStep(name));
}

void Protocol::addEmptyAction(const QString &name) {
    addEmptyAction(UiText::verbatim(name));
}

ProtocolStep *Protocol::joinLastUndoSteps(int count, const QString &description) {
    return joinLastUndoSteps(count, UiText::verbatim(description));
}

ProtocolStep *Protocol::joinLastUndoSteps(int count, const UiText &name) {
    if (_currentStep || count < 1 || count > _undoSteps->size()) {
        return nullptr;
    }
    if (count == 1) {
        return _undoSteps->last();
    }
    const int first = int(_undoSteps->size()) - count;
    ProtocolStep *joined = new ProtocolStep(name, _undoSteps->last()->image(),
                                            _undoSteps->last()->origin());
    for (int i = first; i < _undoSteps->size(); i++) {
        // oldest first: released, the newest items are undone first
        joined->takeItems(_undoSteps->at(i));
        delete _undoSteps->at(i);
    }
    _undoSteps->erase(_undoSteps->begin() + first, _undoSteps->end());
    _undoSteps->append(joined);

    // the steps the list widgets show are gone
    emit protocolChanged();
    emit actionFinished();
    return joined;
}

void Protocol::clearRedoSteps() {
    dropRedoSteps(int(_redoSteps->size()));
}

void Protocol::dropRedoSteps(int count) {
    count = qMin(count, int(_redoSteps->size()));
    if (count < 1) {
        return;
    }
    // the front of the list was undone first: recorded last, redone last
    for (int i = 0; i < count; i++) {
        delete _redoSteps->at(i);
    }
    _redoSteps->erase(_redoSteps->begin(), _redoSteps->begin() + count);

    // the steps the list widgets show are gone
    emit protocolChanged();
    emit actionFinished();
}
