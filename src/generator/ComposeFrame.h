#ifndef COMPOSEFRAME_H
#define COMPOSEFRAME_H

/*
 * MidiCreator (issue #16): the frame a model composes from - instruments, drum
 * kit, meter and key - as lists the editor has by itself.
 *
 * The lists used to exist only after midi-composer's Space had answered
 * /config: offline, or with the Space asleep, a model on this PC had nothing
 * to choose from. The frame is built in instead:
 * - the 128 General MIDI instruments in program order (row = program),
 * - the drum kits, meters and keys midi-composer was trained with (the values
 *   its Space lists; a native model takes the same ones).
 * An instrument is identified by its GM program everywhere; a server's own
 * instrument names matter only for a run on that server, which maps the
 * programs to them itself (MidiComposerBackend::resolveRequest).
 */

#include <QList>
#include <QString>
#include <QStringList>

namespace ComposeFrame {

/** The 128 General MIDI instrument names in English; the index is the
 *  program number. The names programOf() matches against: stored names, names
 *  from the AI and a server's are English whatever the interface language. */
QStringList instruments();
/** The same 128 names in the interface language - for a list a person sees
 *  (it keeps the program in its item data, never the shown name). */
QStringList instrumentsDisplay();
/** "None" and the drum kits a model knows - identifiers (the request, the
 *  native drum programs and the stored setting take them as they are). */
QStringList drumKits();
/** The shown name of a kit id of drumKits() (display only - plans, settings,
 *  requests and the tools keep the id). An unknown id is shown as written. */
QString drumKitDisplay(const QString &id);
/** A value of meters() / keys() as shown: "auto" in the interface language,
 *  the others (4/4, C major's spelling) as written. Display only. */
QString valueDisplay(const QString &value);
/** "auto" and the meters a model knows ("4/4", "6/8", ...) - identifiers. */
QStringList meters();
/** "auto" and the 30 keys in the model's spelling ("C", "Am", "Bb", "F#m" -
 *  with the signs U+266D and U+266F in place of b and #). */
QStringList keys();

/**
 * The GM program an instrument name stands for, -1 when it is none.
 * Understood: a name of \a serverNames (a server's list in GM order - its
 * index is the program), an English name of instruments(), and a shorter spelling of a
 * General MIDI name ("Acoustic Grand" for "Acoustic Grand Piano") when exactly
 * one instrument begins that way. Case, spaces and punctuation do not count.
 */
int programOf(const QString &name, const QStringList &serverNames = QStringList());

/** The programs of \a names in their order, without doubles; names that stand
 *  for no instrument go to \a unknown (when given) instead of being dropped
 *  without a word. */
QList<int> programsOf(const QStringList &names, const QStringList &serverNames = QStringList(),
                      QStringList *unknown = nullptr);

} // namespace ComposeFrame

#endif // COMPOSEFRAME_H
