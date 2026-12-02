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

#ifndef UILANGUAGE_H
#define UILANGUAGE_H

#include <QString>
#include <QStringList>

class QCoreApplication;

/**
 * Runtime UI localization.
 *
 * Translations are plain Qt .qm files named "midieditor_<locale>.qm" (for
 * example midieditor_zh_CN.qm) that live in a "translations" folder next to
 * the executable (or one level above it, for multi-config build trees).
 * Anybody can add a language by dropping a .qm file there - no rebuild and
 * no code change required; the settings page lists whatever is installed.
 *
 * Qt's own strings (standard dialogs, file pickers, ...) come from
 * "qtbase_<language>.qm" and are looked up in the same folders plus Qt's
 * own translations directory.
 */
namespace UiLanguage {

/** Folders that are scanned for midieditor_*.qm / qtbase_*.qm. */
QStringList translationDirs();

/** Locale ids that have a midieditor_<locale>.qm, e.g. {"zh_CN"}. */
QStringList availableLocales();

/** Human readable name, e.g. "中文 (zh_CN)". Falls back to the raw id. */
QString displayName(const QString &locale);

/** Raw "ui_language" setting: "system", "en" or a locale id. */
QString currentSetting();

/** Stores the "ui_language" setting (takes effect on the next start). */
void setSetting(const QString &value);

/**
 * Locale that should be loaded: command line --lang=xx, then the
 * MIDIEDITOR_LANGUAGE environment variable, then the stored setting,
 * then the system UI languages. Returns an empty string for English
 * (the untranslated source language).
 */
QString resolveLocale();

/** Installs the resolved translation(s). Returns true if one was loaded. */
bool install(QCoreApplication *app);

} // namespace UiLanguage

#endif // UILANGUAGE_H
