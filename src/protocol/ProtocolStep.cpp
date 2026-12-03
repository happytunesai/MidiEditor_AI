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

#include "ProtocolStep.h"

#include <QImage>

#include "ProtocolItem.h"

#include <atomic>

namespace {
// Steps are made on the GUI thread; atomic anyway, it costs nothing.
std::atomic<quint64> s_nextStepId{1};
}

ProtocolStep::ProtocolStep(const QString &description, QImage *img)
    : ProtocolStep(UiText::verbatim(description), img, ProtocolOrigin::Local) {
}

ProtocolStep::ProtocolStep(const UiText &name, QImage *img, ProtocolOrigin origin)
    : _name(name), _origin(origin), _id(s_nextStepId.fetch_add(1)) {
    _itemStack = new QStack<ProtocolItem *>;
    // WHY: the pointer is borrowed at some call sites (a tool's own icon) and
    // heap-allocated at others, and releaseStep() handed the same raw pointer
    // to the reverse step, so the step could neither own nor free it. Copying
    // the (implicitly shared) image gives every step its own safe reference.
    _hasImage = (img != nullptr);
    if (_hasImage) {
        _image = *img;
    }
}

ProtocolStep::~ProtocolStep() {
    qDeleteAll(*_itemStack);
    delete _itemStack;
}

void ProtocolStep::addItem(ProtocolItem *item) {
    _itemStack->push(item);
}

ProtocolStep *ProtocolStep::releaseStep() {
    // create the invere Step
    ProtocolStep *step = new ProtocolStep(_name, _hasImage ? &_image : nullptr, _origin);
    step->_id = _id; // the same step, undone or redone

    // Copy the Single steps and release them
    while (!_itemStack->isEmpty()) {
        ProtocolItem *item = _itemStack->pop();
        step->addItem(item->release());
        delete item;
    }
    return step;
}

void ProtocolStep::takeItems(ProtocolStep *from) {
    if (!from || from == this) {
        return;
    }
    // bottom to top: the stack order of both steps is kept
    for (ProtocolItem *item : *from->_itemStack) {
        _itemStack->push(item);
    }
    from->_itemStack->clear();
}

int ProtocolStep::items() {
    return _itemStack->size();
}

QString ProtocolStep::description() {
    return _name.english();
}

const UiText &ProtocolStep::name() const {
    return _name;
}

ProtocolOrigin ProtocolStep::origin() const {
    return _origin;
}

quint64 ProtocolStep::id() const {
    return _id;
}

QImage *ProtocolStep::image() {
    return _hasImage ? &_image : nullptr;
}
