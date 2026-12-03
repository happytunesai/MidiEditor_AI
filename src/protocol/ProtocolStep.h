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

#ifndef PROTOCOLSTEP_H_
#define PROTOCOLSTEP_H_

// Qt includes
#include <QImage>
#include <QStack>

#include "../UiText.h"
#include "ProtocolOrigin.h"

// Forward declarations
class ProtocolItem;

/**
 * \class ProtocolStep
 *
 * \brief A complete undo/redo step containing multiple related actions.
 *
 * ProtocolStep represents a logical group of related actions that should be
 * undone or redone together as a single unit. It contains a stack of
 * ProtocolItems that represent individual state changes:
 *
 * - **Action grouping**: Multiple related changes in one undo/redo step
 * - **Stack management**: LIFO ordering for proper undo sequence
 * - **Bidirectional**: Can be released to create the reverse step
 * - **Visual identity**: Description and icon for UI display
 * - **Atomic operations**: All items in a step are processed together
 *
 * For example, moving multiple selected notes would create one ProtocolStep
 * containing multiple ProtocolItems (one for each moved note). When undone,
 * all notes return to their original positions in a single operation.
 *
 * Phase 54 (the display bridge): the name is a UiText. The Protocol list shows
 * name().display(); collaboration peers, the shared history file and every
 * comparison use the English rendering (description()). Code recognises a
 * step by its id() or its origin(), never by its name.
 */
class ProtocolStep {
public:
    /**
     * \brief Creates a new ProtocolStep with the given name.
     * \param name Name of this step (two renderings, see above)
     * \param img Optional icon image for UI display; copied (implicitly
     *            shared), the step never takes ownership of the pointer
     * \param origin Who recorded the step (see ProtocolOrigin.h)
     */
    ProtocolStep(const UiText &name, QImage *img = nullptr,
                 ProtocolOrigin origin = ProtocolOrigin::Local);

    /**
     * \brief Creates a new ProtocolStep named by a finished text (taken as
     *        it is for both renderings).
     */
    ProtocolStep(const QString &description, QImage *img = nullptr);

    /**
     * \brief Destroys the ProtocolStep and cleans up resources.
     */
    ~ProtocolStep();

    /**
     * \brief Adds a ProtocolItem to the step's stack.
     * \param item The ProtocolItem to add
     *
     * Every item added will be released when releaseStep() is called.
     */
    void addItem(ProtocolItem *item);

    /**
     * \brief Gets the number of items in the stack.
     * \return The number of ProtocolItems in this step
     */
    int items();

    /**
     * \brief Gets the step's name in English.
     * \return name().english() - for logic, the wire, files and tests; a
     *         widget shows name().display()
     */
    QString description();

    /** \brief The step's name with both renderings. */
    const UiText &name() const;

    /** \brief Who recorded the step. Kept through undo and redo. */
    ProtocolOrigin origin() const;

    /**
     * \brief An identifier of the step, unique in this process.
     *
     * Undo and redo build a new object for the same step (releaseStep());
     * that object keeps the id. A step made by joining others
     * (Protocol::joinLastUndoSteps) gets a new one. For code that has to find
     * its own step again - never compare names.
     */
    quint64 id() const;

    /**
     * \brief Gets the step's icon image.
     * \return Pointer to the QImage icon, or nullptr if none
     */
    QImage *image();

    /**
     * \brief Releases the ProtocolStep by executing all items.
     * \return A new ProtocolStep representing the reverse operation
     *
     * Every item in the stack will be released (undone) and the reverse
     * actions will be written to the returned ProtocolStep in reverse order.
     * This enables the undo operation to be placed on the redo stack.
     */
    ProtocolStep *releaseStep();

    /**
     * \brief Moves every item of \a from onto this step (on top, in order).
     * \param from The step that was recorded after this one; it is left empty
     *
     * Joins two steps that belong to one action for the user: released
     * together, the later step's items are undone first.
     */
    void takeItems(ProtocolStep *from);

private:
    /** \brief Name of this step (English and shown rendering) */
    UiText _name;

    /** \brief Who recorded the step */
    ProtocolOrigin _origin;

    /** \brief See id() */
    quint64 _id;

    /** \brief Optional icon image for UI display (own shared copy) */
    QImage _image;

    /** \brief True when an icon was supplied (image() then returns &_image) */
    bool _hasImage;

    /** \brief Stack of ProtocolItems representing individual actions */
    QStack<ProtocolItem *> *_itemStack;
};

#endif // PROTOCOLSTEP_H_
