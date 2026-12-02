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

#include "UiLanguage.h"

#include "AppPaths.h"

#include <QCoreApplication>
#include <QDebug>
#include <QDir>
#include <QFileInfo>
#include <QLibraryInfo>
#include <QLocale>
#include <QScopedPointer>
#include <QSettings>
#include <QTranslator>

namespace {

const char *kFilePrefix = "midieditor_";

QString normalize(QString id) {
    return id.replace('-', '_').trimmed();
}

QString settingsValue() {
    auto settings = AppPaths::settings();
    return settings->value("ui_language", "system").toString().trimmed();
}

QString localeFromArguments(const QStringList &args) {
    for (int i = 0; i < args.size(); ++i) {
        const QString arg = args.at(i);
        if (arg.startsWith("--lang=")) {
            return arg.mid(7).trimmed();
        }
        if (arg == "--lang" && i + 1 < args.size()) {
            return args.at(i + 1).trimmed();
        }
    }
    return QString();
}

bool isEnglish(const QString &id) {
    const QString v = id.toLower();
    return v == "en" || v == "english" || v == "en_us" || v == "en_gb";
}

} // namespace

namespace UiLanguage {

QStringList translationDirs() {
    QStringList dirs;
    const QString exeDir = AppPaths::exeDir();
    if (!exeDir.isEmpty()) {
        dirs << exeDir + "/translations";
        dirs << QDir(exeDir).absoluteFilePath("../translations");
    }
    dirs.removeDuplicates();
    return dirs;
}

QStringList availableLocales() {
    QStringList locales;
    const QStringList dirs = translationDirs();
    for (const QString &dir : dirs) {
        QDir d(dir);
        const QStringList files = d.entryList(
            QStringList() << QString(kFilePrefix) + "*.qm", QDir::Files);
        for (const QString &file : files) {
            QString id = file.mid(int(qstrlen(kFilePrefix)));
            id.chop(3); // ".qm"
            id = normalize(id);
            if (!id.isEmpty() && !locales.contains(id)) {
                locales << id;
            }
        }
    }
    locales.sort();
    return locales;
}

QString displayName(const QString &locale) {
    const QLocale loc(locale);
    QString native = loc.nativeLanguageName();
    if (native.isEmpty()) {
        native = QLocale::languageToString(loc.language());
    }
    if (native.isEmpty()) {
        return locale;
    }
    return QString("%1 (%2)").arg(native, locale);
}

QString currentSetting() {
    return settingsValue();
}

void setSetting(const QString &value) {
    auto settings = AppPaths::settings();
    settings->setValue("ui_language", value);
    settings->sync();
}

QString resolveLocale() {
    const QStringList available = availableLocales();

    QString requested = localeFromArguments(QCoreApplication::arguments());
    if (requested.isEmpty()) {
        requested = qEnvironmentVariable("MIDIEDITOR_LANGUAGE").trimmed();
    }
    if (requested.isEmpty()) {
        requested = settingsValue();
    }
    if (requested.isEmpty() || requested.compare("system", Qt::CaseInsensitive) == 0
        || requested.compare("auto", Qt::CaseInsensitive) == 0) {
        // Follow the system UI language list; prefer an exact locale match,
        // then any locale of the same language (zh-CN -> zh_CN).
        const QStringList uiLanguages = QLocale::system().uiLanguages();
        for (const QString &candidate : uiLanguages) {
            const QString id = normalize(candidate);
            if (available.contains(id)) {
                return id;
            }
        }
        for (const QString &candidate : uiLanguages) {
            const QString id = normalize(candidate);
            const QString language = id.section('_', 0, 0);
            for (const QString &installed : available) {
                if (installed.section('_', 0, 0).compare(language, Qt::CaseInsensitive) == 0) {
                    return installed;
                }
            }
        }
        return QString();
    }

    if (isEnglish(requested)) {
        return QString();
    }

    const QString id = normalize(requested);
    if (available.contains(id)) {
        return id;
    }
    // Accept a bare language code when only a region variant is installed.
    const QString language = id.section('_', 0, 0);
    for (const QString &installed : available) {
        if (installed.section('_', 0, 0).compare(language, Qt::CaseInsensitive) == 0) {
            return installed;
        }
    }
    return QString();
}

bool install(QCoreApplication *app) {
    if (!app) {
        return false;
    }
    const QString locale = resolveLocale();
    if (locale.isEmpty()) {
        return false; // English: the source language needs no translator
    }

    bool loaded = false;
    const QStringList dirs = translationDirs();

    // Application strings.
    for (const QString &dir : dirs) {
        const QString file = dir + "/" + kFilePrefix + locale + ".qm";
        if (!QFileInfo::exists(file)) {
            continue;
        }
        QTranslator *translator = new QTranslator(app);
        if (translator->load(file)) {
            app->installTranslator(translator);
            qInfo() << "Loaded UI translation" << locale << "from" << file;
            loaded = true;
        } else {
            qWarning() << "Failed to load UI translation" << file;
            delete translator;
        }
        break;
    }

    // Qt's own strings (standard dialogs, file pickers, ...).
    const QString qtLocale = locale.section('_', 0, 0);
    QStringList qtDirs = dirs;
    const QString qtDir = QLibraryInfo::path(QLibraryInfo::TranslationsPath);
    if (!qtDir.isEmpty()) {
        qtDirs << qtDir;
    }
    for (const QString &dir : qtDirs) {
        const QString file = dir + "/qtbase_" + qtLocale + ".qm";
        if (!QFileInfo::exists(file)) {
            continue;
        }
        QTranslator *translator = new QTranslator(app);
        if (translator->load(file)) {
            app->installTranslator(translator);
            qInfo() << "Loaded Qt translation" << qtLocale << "from" << file;
        } else {
            delete translator;
        }
        break;
    }

    return loaded;
}

} // namespace UiLanguage
