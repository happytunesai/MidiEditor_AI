/*
 * MidiEditor AI
 *
 * GmNames - the General MIDI name tables (Phase 54, the display bridge).
 *
 * One table per family, each name written once, in English, marked for
 * lupdate with the translation context "MidiFile" (the context these names
 * always had). Two renderings per name:
 *   - ...English(): the English name, independent of any translator - for
 *     file content (track names), the AI, stored settings and name matching.
 *   - ...Display(): the name in the interface language, for widgets only.
 *
 * MidiFile::gmInstrumentName()/instrumentName()/controlChangeName() return the
 * display rendering, MidiFile::...English() the English one; the latter two
 * also honour the user's instrument definitions (InstrumentDefinitions), which
 * are not translated. Qt Core only - usable from any thread and in tests.
 */

#ifndef GMNAMES_H_
#define GMNAMES_H_

#include <QString>

namespace GmNames {

/** The translation context of every name here: "MidiFile". */
const char *context();

/** GM program 0-127; "out of range" outside. */
const char *instrumentSource(int program);
QString instrumentEnglish(int program);
QString instrumentDisplay(int program);

/** Controller 0-127; "undefined" for a number without a GM name. */
const char *controlSource(int control);
QString controlEnglish(int control);
QString controlDisplay(int control);

/** GM percussion key (channel 10), notes 35-81; nullptr / an empty string
 *  outside that range. */
const char *drumSource(int note);
QString drumEnglish(int note);
QString drumDisplay(int note);

} // namespace GmNames

#endif // GMNAMES_H_
