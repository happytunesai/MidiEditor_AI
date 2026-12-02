/*
 * MidiEditor AI
 *
 * AppLanguage - the language of the interface (Phase 54).
 *
 * The editor's texts go through tr(); one compiled Qt translation per language
 * lies in <exe dir>/translations as midieditor_<locale>.qm, next to Qt's own
 * texts for that language (qtbase_<locale>.qm or qtbase_<language>.qm).
 *
 * Rules:
 *   - Only files named midieditor_<locale>.qm directly inside the translations
 *     folder are listed or loaded; <locale> must match a strict pattern
 *     (language, optional script, optional territory: de, pt_BR, zh_CN,
 *     sr_Latn_RS). Nothing outside that folder is ever loaded.
 *   - Setting General/language: empty or "en" = English (the default, so
 *     nothing changes for existing users); otherwise a locale.
 *   - A language that is not installed or whose file does not load falls back
 *     to English without a message box (one line in the log).
 *   - Installed once at start-up, after QApplication and before the first
 *     window; a change in Settings applies at the next start.
 */

#ifndef APPLANGUAGE_H_
#define APPLANGUAGE_H_

#include <QString>
#include <QStringList>

class QCoreApplication;

namespace AppLanguage {

/** The settings key: "General/language". */
QString settingsKey();

/** True for a locale name the editor accepts in a file name: "de", "pt_BR",
 *  "zh_CN", "sr_Latn_RS". Anything else - path separators, dots, other case,
 *  extra parts - is refused. */
bool isValidLocaleName(const QString &locale);

/** <exe dir>/translations. */
QString translationsDir();

/** The languages installed in \a dir (default: translationsDir()), sorted:
 *  the <locale> of every regular file midieditor_<locale>.qm with a valid
 *  name. English (the source language) is never listed. */
QStringList availableLocales(const QString &dir);
QStringList availableLocales();

/** The raw value of the setting (empty when never set). */
QString configuredLanguage();

/** Stores \a locale ("en" or empty for English). Applies at the next start. */
void setConfiguredLanguage(const QString &locale);

/** The locale \a setting stands for among \a available: empty (= English) for
 *  an empty value, "en", an invalid name or a language that is not installed. */
QString resolveLocale(const QString &setting, const QStringList &available);

/** Installs the editor's translation and Qt's for \a setting from \a dir.
 *  Replaces translators an earlier call installed. Returns the locale now in
 *  use, or an empty string for English (also when a file fails to load). */
QString install(QCoreApplication *app, const QString &setting, const QString &dir);

/** install() with the stored setting and translationsDir(). */
QString installFromSettings(QCoreApplication *app);

/** Removes and deletes the translators install() put in place. */
void uninstall(QCoreApplication *app);

/** The locale install() put in place; empty for English. */
QString installedLocale();

/** The language's name in that language, e.g. "Deutsch",
 *  "Português (Brasil)"; the territory is added when the locale names one. */
QString nativeName(const QString &locale);

} // namespace AppLanguage

#endif // APPLANGUAGE_H_
