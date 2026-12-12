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

#ifndef PROTOCOL_H_
#define PROTOCOL_H_

#include <QObject>

#include "../UiText.h"
#include "ProtocolOrigin.h"

// Forward declarations
class ProtocolItem;
class ProtocolStep;
class MidiFile;
class QImage;

/**
 * \class Protocol
 *
 * \brief Protocol uses two stacks to store the history of the program.
 *
 * Protocol stores the history of the program, using two Stacks (the Stacks
 * are implemented as Lists): the redo stack and the undo stack. Both save
 * ProtocolSteps, in the order they have to be released to reload the old
 * state of the program.
 *
 * To add a ProtocolItem, there has to be opened a ProtocolStep calling
 * startNewAction(). To use the Protocol, open a ProtocolStep,
 * add some ProtocolItems calling enterUndoStep() and call endAction() to put
 * the ProtocolStep onto the undoStack.
 *
 * Starting a new Action will clear the redo stack.
 */
class Protocol : public QObject {
    Q_OBJECT

public:
    /**
     * \brief Creates a new Protocol for the MidiFile f.
     * \param f The MidiFile to track changes for
     */
    Protocol(MidiFile *f);

    /**
     * \brief Destroys the Protocol and cleans up all undo/redo steps.
     */
    ~Protocol();

    /**
     * \brief Undoes the first ProtocolStep on the undo stack.
     * \param emitChanged If true, emits the protocolChanged() signal
     */
    void undo(bool emitChanged = true);

    /**
     * \brief Redoes the last ProtocolStep on the redo stack.
     * \param emitChanged If true, emits the protocolChanged() signal
     */
    void redo(bool emitChanged = true);

    /**
		 * \brief start a new Action.
		 *
		 * Needs to be called to enter undo steps. Creates a new ProtocolStep
		 * saving all items added with enterUndoStep() until calling
		 * endAction().
		 *
		 * the name and the Image are for the ProtocolList and should
		 * show the user which Tool created the Action and what it did.
		 *
		 * Clears the redo stack.
		 *
		 * Phase 54 (the display bridge): \a name has two renderings - the
		 * Protocol list shows display(), everything else (collaboration
		 * peers, the shared history file, comparisons) uses english(). Make
		 * it with UiText::translate(...) where the name is translatable.
		 * \a origin marks the steps the collaboration engine records itself;
		 * every other caller leaves it at Local.
		 */
    void startNewAction(const UiText &name, QImage *img = nullptr,
                        ProtocolOrigin origin = ProtocolOrigin::Local);

    /**
     * \brief start a new Action named by a finished text.
     *
     * The text is taken as it is for both renderings (UiText::verbatim) - for
     * the names that are plain English literals. A tr() text passed here
     * reaches peers and the shared history file in the interface language:
     * pass UiText::translate(...) instead.
     */
    void startNewAction(const QString &description, QImage *img = nullptr);

    /**
		 * \brief closes the current ProtocolStep.
		 */
    void endAction();

    /**
		 * \brief returns the number of ProtocolSteps on the undo stack.
		 */
    int stepsBack();

    /**
		 * \brief returns the number of ProtocolSteps on the redo stack.
		 */
    int stepsForward();

    /**
		 * \brief Stores the ProtocolItem item in the current ProtocolStep.
		 *
		 * You need to call startNewAction() to add a ProtocolItem.
		 */
    void enterUndoStep(ProtocolItem *item);

    /**
		 * \brief returns the ProtocolStep of the undo Stack at Position i.
		 */
    ProtocolStep *undoStep(int i);

    /**
		 * \brief returns the ProtocolStep of the redo Stack at Position i.
		 */
    ProtocolStep *redoStep(int i);

    /**
		 * \brief Goes to the given ProtocolStep.
		 *
		 * redoes/undoes as often as necessary to have toGo as last Action on
		 * undo Stack
		 */
    void goTo(ProtocolStep *toGo);

    /**
		 * \brief Adds an empty Action with the given description.
		 *
		 * This is useful to generate Actions like "File opened"
		 */
    void addEmptyAction(const UiText &name);
    /** \brief The same with a finished text (taken as it is, see above). */
    void addEmptyAction(const QString &name);

    /**
     * \brief Joins the last \a count steps of the undo stack into one step.
     *
     * For an action that had to be recorded as several steps (helpers that
     * each open their own action) but is one action for the user: the joined
     * step is undone and redone as a whole. It is named \a name and keeps the
     * last step's icon and origin; it is a new step with an id of its own
     * (ProtocolStep::id()). With \a count == 1 the last step is returned
     * as it is; nullptr when the stack holds fewer than \a count steps (or
     * \a count < 1) - nothing is changed then. Not while an action is open.
     */
    ProtocolStep *joinLastUndoSteps(int count, const UiText &name);
    /** \brief The same with a finished text (taken as it is, see above). */
    ProtocolStep *joinLastUndoSteps(int count, const QString &description);

    /**
     * \brief Forgets every step of the redo stack.
     *
     * For a caller that took a step of its own back (undo()) which must not
     * come back through Redo: every step still on the redo stack was recorded
     * on top of it, so none of them may be redone without it.
     */
    void clearRedoSteps();

    /**
     * \brief Forgets the \a count redo steps that would be redone last
     * (redoStep(0) to redoStep(count - 1)).
     *
     * For a step that was undone by hand and must not come back: it goes with
     * every step that was recorded on top of it (those were undone before it
     * and sit in front of it). The steps that were recorded before it stay
     * redoable. More than the stack holds forgets all of it.
     */
    void dropRedoSteps(int count);

signals:
    /**
		 * \brief This Signal will be emitted when there has been an undo/redo
		 */
    void protocolChanged();

    void actionFinished();

    /**
     * \brief Emitted only after undo(), redo(), or goTo() — NOT after endAction().
     */
    void undoRedoPerformed();

private:
    /**
		 * \brief currentStep is the actual opened Step.
		 *
		 * It will be 0 if there is no Action opened		 *
		 */
    ProtocolStep *_currentStep;

    /**
		 * \brief The two Stacks containing undo/redo Steps.
		 */
    QList<ProtocolStep *> *_undoSteps, *_redoSteps;

    /**
		 * \brief the MidiFile this Protocol is working with.
		 */
    MidiFile *_file;
};
#endif // PROTOCOL_H_
