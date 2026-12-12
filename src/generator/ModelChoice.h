#ifndef MODELCHOICE_H
#define MODELCHOICE_H

/*
 * MidiCreator (issue #16): which MIDI model a run uses - decided in ONE place.
 *
 * The user chooses a model in the MidiCreator tab (for generations) and in the
 * Song Plan tab (for song builds). A run that names no model of its own -
 * MidiPilot's Creator mode, generate_midi, build_song - uses that choice, so
 * what the tab shows is what runs.
 *
 * - The tabs report their choice whenever it changes (setChosen): it is held
 *   in this process and stored as the value the next session starts with. The
 *   stored value is only that start value: a second editor window saving its
 *   own choice does not change which model this one runs.
 * - A model on this PC hands nothing to a Space on its own. Orpheus only
 *   continues from pitched notes, so new material and drums-only bars are
 *   written by a midi-composer model: one installed on this PC when the
 *   chosen Orpheus model runs here - and without one the run is refused with
 *   a sentence that says what to install or choose (companionFor).
 */

#include "NativeModels.h"

#include <QList>
#include <QString>

#include "../UiText.h"

namespace ModelChoice {

enum class Purpose {
    Generate,  ///< the MidiCreator tab's model: generations, MidiPilot's Creator mode
    Build      ///< the Song Plan tab's model: song builds
};

/** A tab reports its choice. Empty = the tab's first entry: the midi-composer
 *  Space's default (MidiCreator), "as in the plan" (Song Plan). */
void setChosen(Purpose purpose, const QString &model);
/** The tab's choice: what it reported in this process, else the stored one. */
QString chosen(Purpose purpose);
/** The model a run uses: \a asked when it names one, else the tab's choice. */
QString resolve(Purpose purpose, const QString &asked);
/** Tests only: forgets what the tabs reported (the stored values count again). */
void forgetChosenForTests();

/** Does \a model run on this PC (a native model's name)? Where a model runs
 *  is named for the user by GeneratorService::backendName(). */
bool runsOnThisPc(const QString &model);

struct Companion {
    QString model;    ///< the model that runs; empty = the midi-composer Space's default
    UiText refusal;   ///< non-empty: nothing may run - the sentence (english() for a tool result)
    bool ok() const { return refusal.isEmpty(); }
};
/**
 * The model that writes what \a model cannot: new material (compose) and the
 * continuation of bars that hold drums only.
 * - \a model is not an Orpheus model: itself - it does both.
 * - Orpheus on its Space: midi-composer on its Space (the Space's default).
 * - Orpheus on this PC: the first midi-composer model of \a installed; with
 *   none installed the run is refused - a model chosen to run on this PC does
 *   not quietly take a Space instead.
 */
Companion companionFor(const QString &model, const QList<NativeModels::Model> &installed);
/** The same with the models that are installed now. */
Companion companionFor(const QString &model);

} // namespace ModelChoice

#endif // MODELCHOICE_H
