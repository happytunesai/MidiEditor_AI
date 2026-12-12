/*
 * MidiEditor AI - test support
 *
 * The pseudo-language guard (Phase 54, the display bridge).
 *
 * Every Qt test executable is built with PseudoLanguage.cpp (tests/
 * CMakeLists.txt adds it to every test_* target). When the environment
 * variable MIDIEDITOR_TEST_PSEUDO_LANGUAGE is set to 1, the executable installs
 * a translator at start-up that alters EVERY translatable text of every
 * context: vowels get accents and the text is wrapped in two markers, e.g.
 * "Open file" -> "⟦Öpén fîlé⟧". Placeholders (%1, %L1, %n), HTML tags
 * and entities stay intact. Logic that still compares, parses, stores or sends
 * a shown text then fails a test - without any window. A text with a count
 * (%n) is altered in its English singular or plural form.
 *
 * In both modes the helper installs the English plural forms built into the
 * executable (translations/english_plurals.ts, CMake target
 * MidiEditorEnglishPlurals) into every application first, as the editor does:
 * "%n note(s)" reads "1 note" / "2 notes" in the normal run too.
 *
 * Tests without an application object (QTEST_APPLESS_MAIN, a main() without
 * one) get a QCoreApplication from the helper in that mode, because Qt only
 * translates while one exists.
 *
 * A test executable listed in tests/pseudo_language_exclusions.txt runs
 * without the pseudo language and says so on stderr; the list names the
 * reason and the finding of the REV-I18N map for every entry.
 *
 * Run the whole suite in that mode (from a Visual Studio developer prompt):
 *   set MIDIEDITOR_TEST_PSEUDO_LANGUAGE=1&& ctest --test-dir build -j4 --output-on-failure
 */

#ifndef MIDIEDITOR_TEST_PSEUDO_LANGUAGE_H
#define MIDIEDITOR_TEST_PSEUDO_LANGUAGE_H

#include <QString>

namespace TestPseudoLanguage {

/** The environment variable that switches the mode on ("1"). */
const char *environmentVariable();

/** True when this process runs in the pseudo-language mode. */
bool requested();

/** True while the pseudo translator is installed in this process. */
bool active();

/** Removes the pseudo translator - for tests of the translation machinery
 *  itself, which install their own translators and check the fallback to
 *  English. resume() puts it back when the mode is requested. */
void suspend();
void resume();

/** The text the pseudo translator returns for \a source. */
QString alter(const QString &source);

} // namespace TestPseudoLanguage

#endif // MIDIEDITOR_TEST_PSEUDO_LANGUAGE_H
