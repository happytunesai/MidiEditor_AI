/*
 * MidiEditor AI
 *
 * AppLanguage - the language of the interface (Phase 54).
 *
 * The editor's texts go through tr(); one compiled Qt translation per language
 * lies in <data dir>/languages as midieditor_<locale>.qm, next to Qt's own
 * texts for that language (qtbase_<locale>.qm or qtbase_<language>.qm).
 * English is built in; every other language is optional - downloaded from
 * Settings > Appearance > Languages... (see LanguageManifest and
 * gui/LanguagesDialog) or put into the folder by hand. The release package
 * carries no language file.
 *
 * Rules:
 *   - Only files named midieditor_<locale>.qm directly inside the languages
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

/** <data dir>/languages (AppPaths::dataDir(): the exe folder on Windows,
 *  portable mode included). Not created here. */
QString languagesDir();

/** The languages installed in \a dir (default: languagesDir()), sorted:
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
 *  Replaces translators an earlier call installed. The English plural forms
 *  built into the executable (EnglishPlurals in UiText.h) are installed below
 *  them, also for English, and stay installed. The default locale
 *  (QLocale::setDefault: number and date formats shown in the interface)
 *  follows the language; for English it stays the one the editor started
 *  with. Returns the locale now in use, or an empty string for English (also
 *  when a file fails to load). */
QString install(QCoreApplication *app, const QString &setting, const QString &dir);

/** install() with the stored setting and languagesDir(). */
QString installFromSettings(QCoreApplication *app);

/** Removes and deletes the translators install() put in place; the default
 *  locale is the one the editor started with again. */
void uninstall(QCoreApplication *app);

/** The locale install() put in place; empty for English. */
QString installedLocale();

/** The installed locale the last install() chose but whose file did not load
 *  (a damaged file: the interface stayed in English); empty otherwise - also
 *  for a language that is not installed. uninstall() clears it. */
QString failedLocale();

/** Forgets failedLocale() - after its file was replaced by a fresh copy. */
void clearFailedLocale();

/** The language's name in that language, e.g. "Deutsch",
 *  "Português (Brasil)"; the territory is added when the locale names one. */
QString nativeName(const QString &locale);

} // namespace AppLanguage

#endif // APPLANGUAGE_H_
