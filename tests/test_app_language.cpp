// Tests for src/AppLanguage (Phase 54): which language files are listed, what
// install() loads and what it refuses. The .qm files are compiled at test time
// with Qt's lrelease (MIDIEDITOR_LRELEASE_PATH) from tiny .ts files written into
// a temporary folder - no file of the repository is needed.

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QProcess>
#include <QSettings>
#include <QTemporaryDir>
#include <QTest>

#include "../src/AppLanguage.h"
#include "../src/AppPaths.h"
#include "../src/UiText.h"
#include "PseudoLanguage.h"

namespace {

const char *kTestOrg = "MidiEditorTest";
const char *kTestApp = "AppLanguage";

QString tsText(const QString &language, const QString &context,
               const QList<QPair<QString, QString>> &messages) {
    QString ts = QStringLiteral("<?xml version=\"1.0\" encoding=\"utf-8\"?>\n<!DOCTYPE TS>\n");
    ts += QStringLiteral("<TS version=\"2.1\" language=\"%1\" sourcelanguage=\"en\">\n").arg(language);
    ts += QStringLiteral("<context>\n    <name>%1</name>\n").arg(context);
    for (const auto &m : messages) {
        ts += QStringLiteral("    <message>\n        <source>%1</source>\n"
                             "        <translation>%2</translation>\n    </message>\n")
                  .arg(m.first, m.second);
    }
    ts += QStringLiteral("</context>\n</TS>\n");
    return ts;
}

bool writeFile(const QString &path, const QByteArray &data) {
    QFile f(path);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        return false;
    }
    return f.write(data) == data.size();
}

// Compiles \a tsContent into \a qmPath with lrelease.
bool compile(const QString &tsContent, const QString &qmPath) {
    const QString tsPath = qmPath + QStringLiteral(".source.ts");
    if (!writeFile(tsPath, tsContent.toUtf8())) {
        return false;
    }
    QProcess p;
    p.start(QStringLiteral(MIDIEDITOR_LRELEASE_PATH),
            {QStringLiteral("-silent"), tsPath, QStringLiteral("-qm"), qmPath});
    const bool ok = p.waitForFinished(60000) && p.exitStatus() == QProcess::NormalExit
                    && p.exitCode() == 0 && QFile::exists(qmPath);
    QFile::remove(tsPath);
    return ok;
}

QString translated(const char *context, const char *text) {
    return QCoreApplication::translate(context, text);
}

} // namespace

class TestAppLanguage : public QObject {
    Q_OBJECT

private:
    QTemporaryDir _root;
    QString _dir; // <root>/languages

private slots:
    void initTestCase() {
        // This test installs real translators and checks the fallback to
        // English, so the pseudo language of the test run must step aside.
        TestPseudoLanguage::suspend();
        QVERIFY(_root.isValid());
        _dir = _root.filePath(QStringLiteral("languages"));
        QVERIFY(QDir().mkpath(_dir));

        const QString editorTs = tsText(QStringLiteral("de"), QStringLiteral("TestContext"),
            {{QStringLiteral("Open"), QStringLiteral("Öffnen")},
             {QStringLiteral("Save %1"), QStringLiteral("%1 speichern")},
             {QStringLiteral("Close"), QStringLiteral("Schließen")}});
        const QString qtTs = tsText(QStringLiteral("de"), QStringLiteral("QPlatformTheme"),
            {{QStringLiteral("Cancel"), QStringLiteral("Abbrechen")}});

        // Valid languages: de (with Qt's qtbase_de) and de_AT (Qt's file only
        // for the language: qtbase_de is used)
        QVERIFY(compile(editorTs, _dir + QStringLiteral("/midieditor_de.qm")));
        QVERIFY(QFile::copy(_dir + QStringLiteral("/midieditor_de.qm"),
                            _dir + QStringLiteral("/midieditor_de_AT.qm")));
        QVERIFY(compile(qtTs, _dir + QStringLiteral("/qtbase_de.qm")));

        // A file with a valid name and broken content
        QVERIFY(writeFile(_dir + QStringLiteral("/midieditor_fr.qm"), QByteArray("not a translation")));

        // Valid translations under names outside the pattern
        const QString good = _dir + QStringLiteral("/midieditor_de.qm");
        for (const char *name : {"midieditor_de-CH.qm", "midieditor_.qm",
                                 "midieditor.qm", "midieditor_en.qm", "midieditor_it.qm.qm",
                                 "midieditor_es_es.qm", "Midieditor_nl.qm"}) {
            QVERIFY2(QFile::copy(good, _dir + QLatin1Char('/') + QLatin1String(name)), name);
        }
        // ... and a valid name one folder up, outside the languages folder
        QVERIFY(QFile::copy(good, _root.filePath(QStringLiteral("midieditor_pt.qm"))));

        AppPaths::setSettingsScopeForTests(QLatin1String(kTestOrg), QLatin1String(kTestApp));
        AppPaths::settings()->clear();
    }

    void cleanupTestCase() {
        AppLanguage::uninstall(QCoreApplication::instance());
        QSettings(QLatin1String(kTestOrg), QLatin1String(kTestApp)).clear();
        AppPaths::setSettingsScopeForTests(QString(), QString());
        TestPseudoLanguage::resume();
    }

    void cleanup() {
        AppLanguage::uninstall(QCoreApplication::instance());
    }

    void localeNames_data() {
        QTest::addColumn<QString>("name");
        QTest::addColumn<bool>("valid");
        QTest::newRow("de") << QStringLiteral("de") << true;
        QTest::newRow("pt_BR") << QStringLiteral("pt_BR") << true;
        QTest::newRow("zh_CN") << QStringLiteral("zh_CN") << true;
        QTest::newRow("sr_Latn_RS") << QStringLiteral("sr_Latn_RS") << true;
        QTest::newRow("es_419") << QStringLiteral("es_419") << true;
        QTest::newRow("fil") << QStringLiteral("fil") << true;
        QTest::newRow("empty") << QStringLiteral("") << false;
        QTest::newRow("upper") << QStringLiteral("DE") << false;
        QTest::newRow("dash") << QStringLiteral("de-DE") << false;
        QTest::newRow("lower territory") << QStringLiteral("pt_br") << false;
        QTest::newRow("path up") << QStringLiteral("../de") << false;
        QTest::newRow("path down") << QStringLiteral("de/x") << false;
        QTest::newRow("backslash") << QStringLiteral("de\\x") << false;
        QTest::newRow("suffix") << QStringLiteral("de.qm") << false;
        QTest::newRow("space") << QStringLiteral("de ") << false;
        QTest::newRow("newline") << QStringLiteral("de\n") << false;
        QTest::newRow("too long") << QStringLiteral("deut") << false;
        QTest::newRow("extra part") << QStringLiteral("de_DE_x") << false;
    }

    void localeNames() {
        QFETCH(QString, name);
        QFETCH(bool, valid);
        QCOMPARE(AppLanguage::isValidLocaleName(name), valid);
    }

    void availableLocales_onlyValidNamesInTheFolder() {
        // fr is listed (its name is valid); whether it loads is install()'s test
        QCOMPARE(AppLanguage::availableLocales(_dir),
                 QStringList({QStringLiteral("de"), QStringLiteral("de_AT"), QStringLiteral("fr")}));
        QVERIFY(AppLanguage::availableLocales(_root.filePath(QStringLiteral("missing"))).isEmpty());
        QVERIFY(AppLanguage::availableLocales(QString()).isEmpty());
    }

    void install_translatesEditorAndQtTexts() {
        QCOMPARE(translated("TestContext", "Open"), QStringLiteral("Open"));
        QCOMPARE(AppLanguage::install(QCoreApplication::instance(), QStringLiteral("de"), _dir),
                 QStringLiteral("de"));
        QCOMPARE(AppLanguage::installedLocale(), QStringLiteral("de"));
        QCOMPARE(translated("TestContext", "Open"), QStringLiteral("Öffnen"));
        QCOMPARE(translated("TestContext", "Save %1"), QStringLiteral("%1 speichern"));
        QCOMPARE(translated("TestContext", "Not translated"), QStringLiteral("Not translated"));
        QCOMPARE(translated("QPlatformTheme", "Cancel"), QStringLiteral("Abbrechen"));

        AppLanguage::uninstall(QCoreApplication::instance());
        QCOMPARE(translated("TestContext", "Open"), QStringLiteral("Open"));
        QCOMPARE(translated("QPlatformTheme", "Cancel"), QStringLiteral("Cancel"));
        QVERIFY(AppLanguage::installedLocale().isEmpty());
    }

    void install_defaultLocaleFollowsTheLanguage() {
        const QLocale before = QLocale();
        QCOMPARE(AppLanguage::install(QCoreApplication::instance(), QStringLiteral("de_AT"), _dir),
                 QStringLiteral("de_AT"));
        QCOMPARE(QLocale().name(), QStringLiteral("de_AT"));
        QCOMPARE(QLocale().decimalPoint(), QStringLiteral(","));
        QCOMPARE(QLocale().toString(1234.5, 'f', 1), QLocale(QStringLiteral("de_AT")).toString(1234.5, 'f', 1));

        // English (or a language that fails) gives the formats back
        QVERIFY(AppLanguage::install(QCoreApplication::instance(), QStringLiteral("en"), _dir).isEmpty());
        QCOMPARE(QLocale().name(), before.name());
        QCOMPARE(AppLanguage::install(QCoreApplication::instance(), QStringLiteral("de"), _dir),
                 QStringLiteral("de"));
        AppLanguage::uninstall(QCoreApplication::instance());
        QCOMPARE(QLocale().name(), before.name());
    }

    // Under a German default locale: shown numbers use it, everything that is
    // data (UiText::english(), QString::number/arg, QString::toDouble, the C
    // locale) does not.
    void germanDefaultLocale_dataStaysInTheCLocale() {
        QCOMPARE(AppLanguage::install(QCoreApplication::instance(), QStringLiteral("de"), _dir),
                 QStringLiteral("de"));
        QCOMPARE(QLocale().decimalPoint(), QStringLiteral(","));

        const UiText text = UiText::translate("TestContext", "%L1 ms, %L2 events").arg(1234.5, 'f', 1).arg(12871);
        QCOMPARE(text.english(), QStringLiteral("1234.5 ms, 12871 events"));
        QCOMPARE(text.display(), QStringLiteral("1.234,5 ms, 12.871 events"));

        QCOMPARE(QString::number(0.25), QStringLiteral("0.25"));
        QCOMPARE(QStringLiteral("%1").arg(0.25), QStringLiteral("0.25"));
        bool ok = false;
        QCOMPARE(QStringLiteral("0.25").toDouble(&ok), 0.25);
        QVERIFY(ok);
        QCOMPARE(QLocale::c().toString(1234.5, 'f', 1), QStringLiteral("1234.5"));
        AppLanguage::uninstall(QCoreApplication::instance());
    }

    void install_territoryUsesQtFileOfTheLanguage() {
        QCOMPARE(AppLanguage::install(QCoreApplication::instance(), QStringLiteral("de_AT"), _dir),
                 QStringLiteral("de_AT"));
        QCOMPARE(translated("TestContext", "Close"), QStringLiteral("Schließen"));
        QCOMPARE(translated("QPlatformTheme", "Cancel"), QStringLiteral("Abbrechen"));
    }

    void install_replacesTheEarlierLanguage() {
        QCOMPARE(AppLanguage::install(QCoreApplication::instance(), QStringLiteral("de"), _dir),
                 QStringLiteral("de"));
        QVERIFY(AppLanguage::install(QCoreApplication::instance(), QStringLiteral("en"), _dir).isEmpty());
        QCOMPARE(translated("TestContext", "Open"), QStringLiteral("Open"));
    }

    void install_fallsBackToEnglish_data() {
        QTest::addColumn<QString>("setting");
        QTest::newRow("empty") << QStringLiteral("");
        QTest::newRow("en") << QStringLiteral("en");
        QTest::newRow("missing file") << QStringLiteral("it");           // only midieditor_it.qm.qm exists
        QTest::newRow("broken file") << QStringLiteral("fr");
        QTest::newRow("outside the folder") << QStringLiteral("pt");     // lies one folder up
        QTest::newRow("upper case") << QStringLiteral("DE");
        QTest::newRow("dash") << QStringLiteral("de-CH");
        QTest::newRow("path") << QStringLiteral("../languages/de");
        QTest::newRow("lower territory") << QStringLiteral("es_es");
        QTest::newRow("system") << QStringLiteral("system");
    }

    void install_fallsBackToEnglish() {
        QFETCH(QString, setting);
        QVERIFY(AppLanguage::install(QCoreApplication::instance(), setting, _dir).isEmpty());
        QVERIFY(AppLanguage::installedLocale().isEmpty());
        QCOMPARE(translated("TestContext", "Open"), QStringLiteral("Open"));
        QCOMPARE(translated("QPlatformTheme", "Cancel"), QStringLiteral("Cancel"));
    }

    void failedLocale_onlyForAnInstalledFileThatDoesNotLoad() {
        // the broken file: chosen, installed, not loaded
        QVERIFY(AppLanguage::install(QCoreApplication::instance(), QStringLiteral("fr"), _dir).isEmpty());
        QCOMPARE(AppLanguage::failedLocale(), QStringLiteral("fr"));
        QVERIFY(AppLanguage::installedLocale().isEmpty());
        AppLanguage::clearFailedLocale();
        QVERIFY(AppLanguage::failedLocale().isEmpty());

        // the next install() starts over
        QVERIFY(AppLanguage::install(QCoreApplication::instance(), QStringLiteral("fr"), _dir).isEmpty());
        QCOMPARE(AppLanguage::failedLocale(), QStringLiteral("fr"));
        QCOMPARE(AppLanguage::install(QCoreApplication::instance(), QStringLiteral("de"), _dir),
                 QStringLiteral("de"));
        QVERIFY(AppLanguage::failedLocale().isEmpty());

        // not installed, English, an invalid name: nothing failed to load
        for (const char *setting : {"it", "en", "", "../languages/de"}) {
            QVERIFY(AppLanguage::install(QCoreApplication::instance(), QLatin1String(setting), _dir).isEmpty());
            QVERIFY2(AppLanguage::failedLocale().isEmpty(), setting);
        }

        // uninstall() forgets it
        QVERIFY(AppLanguage::install(QCoreApplication::instance(), QStringLiteral("fr"), _dir).isEmpty());
        AppLanguage::uninstall(QCoreApplication::instance());
        QVERIFY(AppLanguage::failedLocale().isEmpty());
    }

    void resolveLocale_onlyInstalledLanguages() {
        const QStringList available{QStringLiteral("de"), QStringLiteral("zh_CN")};
        QCOMPARE(AppLanguage::resolveLocale(QStringLiteral("de"), available), QStringLiteral("de"));
        QCOMPARE(AppLanguage::resolveLocale(QStringLiteral(" zh_CN "), available), QStringLiteral("zh_CN"));
        QVERIFY(AppLanguage::resolveLocale(QStringLiteral("zh_TW"), available).isEmpty());
        QVERIFY(AppLanguage::resolveLocale(QStringLiteral("en"), available).isEmpty());
        QVERIFY(AppLanguage::resolveLocale(QString(), available).isEmpty());
    }

    void setting_roundTrip() {
        QVERIFY(AppLanguage::configuredLanguage().isEmpty()); // default: English
        AppLanguage::setConfiguredLanguage(QStringLiteral("de"));
        QCOMPARE(AppLanguage::configuredLanguage(), QStringLiteral("de"));
        QCOMPARE(AppPaths::settings()->value(QStringLiteral("General/language")).toString(),
                 QStringLiteral("de"));
        AppLanguage::setConfiguredLanguage(QStringLiteral("en"));
        QCOMPARE(AppLanguage::configuredLanguage(), QStringLiteral("en"));
    }

    void languagesDir_isTheLanguagesFolderInTheDataDir() {
        // "languages" next to models/ and runtime/ - not "translations" (the
        // name of the .ts source folder in the repository)
        QCOMPARE(AppLanguage::languagesDir(), QDir(AppPaths::dataDir()).filePath(QStringLiteral("languages")));
#ifdef Q_OS_WIN
        AppPaths::setExeDirForTests(_root.path());
        QCOMPARE(AppLanguage::languagesDir(), QDir(_root.path()).filePath(QStringLiteral("languages")));
        AppPaths::setExeDirForTests(QString());
#endif
    }

    void nativeName_inTheLanguageItself() {
        QCOMPARE(AppLanguage::nativeName(QStringLiteral("de")), QStringLiteral("Deutsch"));
    QCOMPARE(AppLanguage::nativeName(QStringLiteral("es")), QString::fromUtf8("Espa\xc3\xb1ol"));
        QVERIFY(AppLanguage::nativeName(QStringLiteral("pt_BR")).startsWith(QStringLiteral("Portugu")));
        QVERIFY(AppLanguage::nativeName(QStringLiteral("pt_BR")).contains(QLatin1Char('(')));
        QVERIFY(!AppLanguage::nativeName(QStringLiteral("zh_CN")).isEmpty());
        QCOMPARE(AppLanguage::nativeName(QStringLiteral("../x")), QStringLiteral("../x"));
    }
};

QTEST_GUILESS_MAIN(TestAppLanguage)
#include "test_app_language.moc"
