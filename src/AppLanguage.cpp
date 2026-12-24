/*
 * MidiEditor AI
 *
 * AppLanguage - see AppLanguage.h.
 */

#include "AppLanguage.h"

#include "AppPaths.h"
#include "UiText.h"

#include <QCoreApplication>
#include <QDebug>
#include <QDir>
#include <QFileInfo>
#include <QLocale>
#include <QPointer>
#include <QRegularExpression>
#include <QSettings>
#include <QTranslator>

namespace AppLanguage {

namespace {

const QString kPrefix = QStringLiteral("midieditor_");
const QString kSuffix = QStringLiteral(".qm");

// The translators install() put in place (owned by the application object).
QPointer<QTranslator> s_editorTranslator;
QPointer<QTranslator> s_qtTranslator;
QString s_installedLocale;
// The installed locale whose file failed to load in the last install()
QString s_failedLocale;

// The number and date formats before any language was installed (those of
// Windows): the default locale again when no language is in use.
QLocale formatsBeforeLanguage() {
    static const QLocale before = QLocale();
    return before;
}

// The file \a fileName directly inside \a dir, or an empty string when it is
// missing, not a regular file, or resolves to a place outside \a dir.
QString fileInside(const QString &dir, const QString &fileName) {
    const QFileInfo dirInfo(dir);
    const QString canonicalDir = dirInfo.canonicalFilePath();
    if (canonicalDir.isEmpty() || !dirInfo.isDir()) {
        return QString();
    }
    const QFileInfo info(QDir(canonicalDir).filePath(fileName));
    if (!info.exists() || !info.isFile() || info.isSymLink()) {
        return QString();
    }
    const QString canonicalFile = info.canonicalFilePath();
    if (canonicalFile.isEmpty()
        || QFileInfo(canonicalFile).absolutePath() != canonicalDir) {
        return QString();
    }
    return canonicalFile;
}

QTranslator *loadTranslator(QCoreApplication *app, const QString &path) {
    if (path.isEmpty()) {
        return nullptr;
    }
    auto *translator = new QTranslator(app);
    // Empty (not null) delimiters and suffix: exactly this file. The plain
    // load(path) would try "<path>.qm" first and, failing that, shorter names
    // ("midieditor.qm") - files outside the name pattern.
    if (!translator->load(path, QString(), QStringLiteral(""), QStringLiteral(""))) {
        delete translator;
        return nullptr;
    }
    return translator;
}

} // namespace

QString settingsKey() {
    return QStringLiteral("General/language");
}

bool isValidLocaleName(const QString &locale) {
    // Same pattern as CMakeLists.txt and scripts/check_translations.py.
    static const QRegularExpression re(QStringLiteral(
        "\\A[a-z]{2,3}(_[A-Z][a-z]{3})?(_(?:[A-Z]{2}|[0-9]{3}))?\\z"));
    return re.match(locale).hasMatch();
}

QString languagesDir() {
    // Next to the rest of the editor's data (models/, runtime/, soundfonts/):
    // the exe folder on Windows, portable mode included; the application data
    // folder on macOS and Linux.
    return QDir(AppPaths::dataDir()).filePath(QStringLiteral("languages"));
}

QStringList availableLocales(const QString &dir) {
    QStringList locales;
    const QDir d(dir);
    if (dir.isEmpty() || !d.exists()) {
        return locales;
    }
    const QStringList files = d.entryList({kPrefix + QStringLiteral("*") + kSuffix},
                                          QDir::Files | QDir::NoDotAndDotDot, QDir::Name);
    for (const QString &file : files) {
        if (!file.startsWith(kPrefix) || !file.endsWith(kSuffix)) {
            continue;
        }
        const QString locale = file.mid(kPrefix.size(), file.size() - kPrefix.size() - kSuffix.size());
        if (!isValidLocaleName(locale) || locale == QLatin1String("en")) {
            continue;
        }
        if (fileInside(dir, file).isEmpty()) {
            continue;
        }
        locales << locale;
    }
    locales.sort();
    return locales;
}

QStringList availableLocales() {
    return availableLocales(languagesDir());
}

QString configuredLanguage() {
    auto settings = AppPaths::settings();
    return settings->value(settingsKey()).toString().trimmed();
}

void setConfiguredLanguage(const QString &locale) {
    auto settings = AppPaths::settings();
    settings->setValue(settingsKey(), locale.trimmed());
}

QString resolveLocale(const QString &setting, const QStringList &available) {
    const QString value = setting.trimmed();
    if (value.isEmpty() || value == QLatin1String("en") || !isValidLocaleName(value)) {
        return QString();
    }
    return available.contains(value) ? value : QString();
}

void uninstall(QCoreApplication *app) {
    for (QPointer<QTranslator> *slot : {&s_editorTranslator, &s_qtTranslator}) {
        if (*slot) {
            if (app) {
                app->removeTranslator(*slot);
            }
            delete slot->data();
        }
        *slot = nullptr;
    }
    s_installedLocale.clear();
    s_failedLocale.clear();
    QLocale::setDefault(formatsBeforeLanguage());
}

QString install(QCoreApplication *app, const QString &setting, const QString &dir) {
    uninstall(app);
    if (!app) {
        return QString();
    }
    // The English singular/plural forms of the texts with a count, below the
    // language: English users read "1 note" / "2 notes", and a text the
    // language does not have falls back to correct English.
    EnglishPlurals::install(app);
    const QString value = setting.trimmed();
    const QString locale = resolveLocale(value, availableLocales(dir));
    if (locale.isEmpty()) {
        if (!value.isEmpty() && value != QLatin1String("en")) {
            qWarning().noquote() << "Interface language" << value
                                 << "is not installed - the interface stays in English";
        }
        return QString();
    }

    QTranslator *editor = loadTranslator(app, fileInside(dir, kPrefix + locale + kSuffix));
    if (!editor) {
        qWarning().noquote() << "Interface language" << locale
                             << "could not be loaded - the interface stays in English";
        s_failedLocale = locale;
        return QString();
    }
    app->installTranslator(editor);
    s_editorTranslator = editor;

    // Qt's own texts (standard buttons, file dialogs): the exact locale first,
    // then the language alone. Missing is fine - those stay in English.
    QStringList qtCandidates{QStringLiteral("qtbase_") + locale + kSuffix};
    const QString language = locale.section(QLatin1Char('_'), 0, 0);
    if (language != locale) {
        qtCandidates << QStringLiteral("qtbase_") + language + kSuffix;
    }
    for (const QString &candidate : qtCandidates) {
        if (QTranslator *qt = loadTranslator(app, fileInside(dir, candidate))) {
            app->installTranslator(qt);
            s_qtTranslator = qt;
            break;
        }
    }

    s_installedLocale = locale;
    // Number and date formats in the interface (QLocale(), "%L1") follow the
    // chosen language; without one they stay those of Windows, as before.
    // Files, settings, the wire, prompts and tool results use QLocale::c().
    QLocale::setDefault(QLocale(locale));
    qInfo().noquote() << "Interface language:" << locale
                      << (s_qtTranslator ? QString() : QStringLiteral("(Qt's own texts in English)"));
    return locale;
}

QString installFromSettings(QCoreApplication *app) {
    return install(app, configuredLanguage(), languagesDir());
}

QString installedLocale() {
    return s_installedLocale;
}

QString failedLocale() {
    return s_failedLocale;
}

void clearFailedLocale() {
    s_failedLocale.clear();
}

QString nativeName(const QString &locale) {
    if (!isValidLocaleName(locale)) {
        return locale;
    }
    if (locale == QLatin1String("zh_TW")) {
        return QStringLiteral("繁體中文（中國台灣）");
    }
    const QLocale loc(locale);
    if (loc.language() == QLocale::C) {
        return locale;
    }
    QString name = loc.nativeLanguageName();
    if (name.isEmpty()) {
        name = QLocale::languageToString(loc.language());
    }
    if (name.isEmpty()) {
        return locale;
    }
    name = loc.toUpper(name.left(1)) + name.mid(1);
    // A territory in the name ("pt_BR", "zh_TW") is shown, so two variants of
    // one language can be told apart.
    const QStringList parts = locale.split(QLatin1Char('_'));
    const bool hasTerritory = parts.size() > 1 && parts.last().size() != 4;
    const QString territory = loc.nativeTerritoryName();
    if (hasTerritory) {
        if (!territory.isEmpty()) {
            name += QStringLiteral(" (") + territory + QLatin1Char(')');
        }
    } else if (const QString of = QStringLiteral(" de ") + territory;
               !territory.isEmpty() && name.endsWith(of)) {
        // Qt names plain "es" after its default territory ("Español de España").
        name.chop(of.size());
    }
    return name;
}

} // namespace AppLanguage
