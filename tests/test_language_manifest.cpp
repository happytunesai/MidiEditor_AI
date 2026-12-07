// Tests for src/LanguageManifest (Phase 54): the languages a release offers for
// download - the URLs and redirects the download allows, the strict file
// names, every way a manifest can be wrong, the SHA-256 check and the state of
// a language against the files in the languages folder. No network, no GUI.

#include <QCryptographicHash>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QMap>
#include <QTemporaryDir>
#include <QTest>

#include <iterator>

#include "../src/LanguageManifest.h"

using namespace LanguageManifest;

namespace {

const QString kVersion = QStringLiteral("3.1.0");

QString sha(const QByteArray &data) {
    return QString::fromLatin1(QCryptographicHash::hash(data, QCryptographicHash::Sha256).toHex());
}

QJsonObject fileObject(const QString &name, qint64 size, const QString &sha256) {
    return QJsonObject{{QStringLiteral("name"), name}, {QStringLiteral("size"), double(size)},
                       {QStringLiteral("sha256"), sha256}};
}

const QByteArray kDeData("german editor texts");
const QByteArray kDeQtData("german qt texts");
const QByteArray kZhData("chinese editor texts");

QJsonObject goodRoot() {
    QJsonObject de{{QStringLiteral("locale"), QStringLiteral("de")},
                   {QStringLiteral("name"), QStringLiteral("Deutsch")},
                   {QStringLiteral("translated"), 3515},
                   {QStringLiteral("total"), 3739},
                   {QStringLiteral("files"), QJsonArray{
                        fileObject(QStringLiteral("midieditor_de.qm"), kDeData.size(), sha(kDeData)),
                        fileObject(QStringLiteral("qtbase_de.qm"), kDeQtData.size(), sha(kDeQtData))}}};
    // zh_CN first in the file, without Qt's file: the order is the parser's
    QJsonObject zh{{QStringLiteral("locale"), QStringLiteral("zh_CN")},
                   {QStringLiteral("name"), QString::fromUtf8("\xe7\xae\x80\xe4\xbd\x93\xe4\xb8\xad\xe6\x96\x87")},
                   {QStringLiteral("translated"), 3739},
                   {QStringLiteral("total"), 3739},
                   {QStringLiteral("files"), QJsonArray{
                        fileObject(QStringLiteral("midieditor_zh_CN.qm"), kZhData.size(), sha(kZhData))}}};
    return QJsonObject{{QStringLiteral("format"), 1},
                       {QStringLiteral("app_version"), kVersion},
                       {QStringLiteral("languages"), QJsonArray{zh, de}}};
}

QByteArray json(const QJsonObject &root) {
    return QJsonDocument(root).toJson(QJsonDocument::Compact);
}

// goodRoot() with the first language (zh_CN) changed by \a change
template <typename F>
QByteArray withLanguage(F change) {
    QJsonObject root = goodRoot();
    QJsonArray languages = root.value(QStringLiteral("languages")).toArray();
    QJsonObject first = languages.at(0).toObject();
    change(first);
    languages[0] = first;
    root[QStringLiteral("languages")] = languages;
    return json(root);
}

// ... with the first file of the second language (midieditor_de.qm) changed
template <typename F>
QByteArray withDeFile(F change) {
    QJsonObject root = goodRoot();
    QJsonArray languages = root.value(QStringLiteral("languages")).toArray();
    QJsonObject de = languages.at(1).toObject();
    QJsonArray files = de.value(QStringLiteral("files")).toArray();
    QJsonObject file = files.at(0).toObject();
    change(file);
    files[0] = file;
    de[QStringLiteral("files")] = files;
    languages[1] = de;
    root[QStringLiteral("languages")] = languages;
    return json(root);
}

bool writeFile(const QString &path, const QByteArray &data) {
    QFile f(path);
    return f.open(QIODevice::WriteOnly | QIODevice::Truncate) && f.write(data) == data.size();
}

InstalledFile installedFile(const QString &name, const QByteArray &data) {
    InstalledFile f;
    f.name = name;
    f.size = data.size();
    f.sha256 = sha(data).toLatin1();
    return f;
}

// Every entry of \a dir with its content ("<folder>" for a folder)
QMap<QString, QByteArray> folderContents(const QString &dir) {
    QMap<QString, QByteArray> result;
    const QDir d(dir);
    const QStringList names = d.entryList(QDir::Files | QDir::Dirs | QDir::Hidden | QDir::System
                                          | QDir::NoDotAndDotDot);
    for (const QString &name : names) {
        const QString path = d.filePath(name);
        if (QFileInfo(path).isDir()) {
            result.insert(name, QByteArray("<folder>"));
            continue;
        }
        QFile f(path);
        result.insert(name, f.open(QIODevice::ReadOnly) ? f.readAll() : QByteArray("<unreadable>"));
    }
    return result;
}

QMap<QString, QByteArray> withoutParts(QMap<QString, QByteArray> contents) {
    for (auto it = contents.begin(); it != contents.end();) {
        it = it.key().endsWith(QLatin1String(".part")) ? contents.erase(it) : std::next(it);
    }
    return contents;
}

const QStringList kDeNames{QStringLiteral("midieditor_de.qm"), QStringLiteral("qtbase_de.qm")};

} // namespace

class TestLanguageManifest : public QObject {
    Q_OBJECT

private slots:
    // --- versions, URLs, redirects -----------------------------------------------

    void releaseVersions() {
        QVERIFY(isReleaseVersion(QStringLiteral("3.1.0")));
        QVERIFY(isReleaseVersion(QStringLiteral("1.3.2.1")));
        QVERIFY(isReleaseVersion(QStringLiteral("3.1")));
        QVERIFY(!isReleaseVersion(QStringLiteral("0.0.0-dev")));
        QVERIFY(!isReleaseVersion(QStringLiteral("v3.1.0")));
        QVERIFY(!isReleaseVersion(QStringLiteral("3")));
        QVERIFY(!isReleaseVersion(QStringLiteral("3.1.0.0.0")));
        QVERIFY(!isReleaseVersion(QStringLiteral("3.1.0/../x")));
        QVERIFY(!isReleaseVersion(QString()));
    }

    void urls() {
        QCOMPARE(manifestUrl(kVersion).toString(),
                 QStringLiteral("https://github.com/happytunesai/MidiEditor_AI/releases/download/v3.1.0/languages.json"));
        QCOMPARE(assetUrl(kVersion, QStringLiteral("midieditor_pt_BR.qm")).toString(),
                 QStringLiteral("https://github.com/happytunesai/MidiEditor_AI/releases/download/v3.1.0/midieditor_pt_BR.qm"));
        QVERIFY(assetUrl(kVersion, QStringLiteral("qtbase_de.qm")).isValid());
        for (const char *bad : {"MidiEditorAI-v3.1.0-win64.zip", "midieditor_en.ts", "check_translations.py",
                                "../midieditor_de.qm", "x/midieditor_de.qm", "midieditor_de.qm?x=1",
                                "midieditor_en.qm", "midieditor_DE.qm", ""}) {
            QVERIFY2(!assetUrl(kVersion, QLatin1String(bad)).isValid(), bad);
        }
        QVERIFY(!manifestUrl(QStringLiteral("0.0.0-dev")).isValid());
    }

    void redirects() {
        QVERIFY(isAllowedRedirect(QUrl(QStringLiteral("https://objects.githubusercontent.com/github-production-release-asset/1/2?sig=x"))));
        QVERIFY(isAllowedRedirect(QUrl(QStringLiteral("https://release-assets.githubusercontent.com/github-production-release-asset/1/2"))));
        QVERIFY(isAllowedRedirect(QUrl(QStringLiteral("https://github.com/happytunesai/MidiEditor_AI/releases/download/v3.1.0/languages.json"))));
        QVERIFY(!isAllowedRedirect(QUrl(QStringLiteral("http://objects.githubusercontent.com/x"))));
        QVERIFY(!isAllowedRedirect(QUrl(QStringLiteral("https://evil.example/x"))));
        QVERIFY(!isAllowedRedirect(QUrl(QStringLiteral("https://objects.githubusercontent.com.evil.example/x"))));
        QVERIFY(!isAllowedRedirect(QUrl(QStringLiteral("https://user:pw@github.com/x"))));
        QVERIFY(!isAllowedRedirect(QUrl(QStringLiteral("https://github.com:8443/x"))));
        QVERIFY(!isAllowedRedirect(QUrl(QStringLiteral("file:///c:/x"))));
        QVERIFY(!isAllowedRedirect(QUrl()));
    }

    void fileNames() {
        QString locale;
        QCOMPARE(fileKind(QStringLiteral("midieditor_de.qm"), &locale), FileKind::Editor);
        QCOMPARE(locale, QStringLiteral("de"));
        QCOMPARE(fileKind(QStringLiteral("qtbase_sr_Latn_RS.qm"), &locale), FileKind::Qt);
        QCOMPARE(locale, QStringLiteral("sr_Latn_RS"));
        for (const char *bad : {"midieditor_en.qm", "qtbase_en.qm", "midieditor_de.qm.part", "midieditor_.qm",
                                "midieditor_de-DE.qm", "qt_de.qm", "midieditor_de.dll", "Midieditor_de.qm",
                                "midieditor_de/x.qm", "midieditor_de\\x.qm", "../midieditor_de.qm",
                                "midieditor_de_de.qm", " midieditor_de.qm"}) {
            QVERIFY2(fileKind(QLatin1String(bad)) == FileKind::None, bad);
        }
    }

    // --- the manifest ------------------------------------------------------------

    void parse_goodManifest() {
        Manifest m;
        QString error;
        QVERIFY2(parse(json(goodRoot()), kVersion, &m, &error), qPrintable(error));
        QVERIFY(error.isEmpty());
        QCOMPARE(m.format, 1);
        QCOMPARE(m.appVersion, kVersion);
        QCOMPARE(m.languages.size(), 2);
        QCOMPARE(m.languages.at(0).locale, QStringLiteral("de"));  // sorted
        const Language *de = m.find(QStringLiteral("de"));
        QVERIFY(de);
        QCOMPARE(de->name, QStringLiteral("Deutsch"));
        QCOMPARE(de->translated, 3515);
        QCOMPARE(de->total, 3739);
        QCOMPARE(de->files.size(), 2);
        QCOMPARE(de->files.at(0).name, QStringLiteral("midieditor_de.qm"));
        QCOMPARE(de->files.at(1).name, QStringLiteral("qtbase_de.qm"));
        QCOMPARE(de->files.at(0).sha256, sha(kDeData).toLatin1());
        QCOMPARE(de->totalSize(), qint64(kDeData.size() + kDeQtData.size()));
        const Language *zh = m.find(QStringLiteral("zh_CN"));
        QVERIFY(zh);
        QCOMPARE(zh->files.size(), 1);
        QVERIFY(!m.find(QStringLiteral("fr")));

        // Qt's file listed first: the editor's file still comes first
        QJsonObject root = goodRoot();
        QJsonArray languages = root.value(QStringLiteral("languages")).toArray();
        QJsonObject deObj = languages.at(1).toObject();
        QJsonArray files = deObj.value(QStringLiteral("files")).toArray();
        deObj[QStringLiteral("files")] = QJsonArray{files.at(1), files.at(0)};
        languages[1] = deObj;
        root[QStringLiteral("languages")] = languages;
        QVERIFY(parse(json(root), kVersion, &m, &error));
        QCOMPARE(m.find(QStringLiteral("de"))->files.at(0).name, QStringLiteral("midieditor_de.qm"));

        // no languages at all is a valid list
        root[QStringLiteral("languages")] = QJsonArray();
        QVERIFY(parse(json(root), kVersion, &m, &error));
        QVERIFY(m.languages.isEmpty());
    }

    void parse_refusesBadManifests_data() {
        QTest::addColumn<QByteArray>("data");
        QTest::addColumn<QString>("appVersion");
        QTest::addColumn<QString>("reason");
        const QString v = kVersion;

        QTest::newRow("not JSON") << QByteArray("<html>Not Found</html>") << v << QStringLiteral("not valid JSON");
        QTest::newRow("JSON array") << QByteArray("[]") << v << QStringLiteral("not valid JSON");
        QTest::newRow("too large") << QByteArray(int(kMaxManifestBytes) + 1, ' ') << v << QStringLiteral("larger than");
        {
            QJsonObject r = goodRoot();
            r[QStringLiteral("format")] = 2;
            QTest::newRow("format 2") << json(r) << v << QStringLiteral("format");
            r[QStringLiteral("format")] = QStringLiteral("1");
            QTest::newRow("format as text") << json(r) << v << QStringLiteral("format");
            r.remove(QStringLiteral("format"));
            QTest::newRow("format missing") << json(r) << v << QStringLiteral("format");
        }
        {
            QJsonObject r = goodRoot();
            r[QStringLiteral("app_version")] = QStringLiteral("3.0.0");
            QTest::newRow("other version") << json(r) << v << QStringLiteral("another version");
            r.remove(QStringLiteral("app_version"));
            QTest::newRow("version missing") << json(r) << v << QStringLiteral("another version");
        }
        QTest::newRow("development build") << json(goodRoot()) << QStringLiteral("0.0.0-dev")
                                           << QStringLiteral("not a release version");
        {
            QJsonObject r = goodRoot();
            r[QStringLiteral("languages")] = QStringLiteral("de");
            QTest::newRow("languages not an array") << json(r) << v << QStringLiteral("no languages array");
        }
        QTest::newRow("language not an object") << json(QJsonObject{{QStringLiteral("format"), 1},
                                                                    {QStringLiteral("app_version"), v},
                                                                    {QStringLiteral("languages"), QJsonArray{1}}})
                                                << v << QStringLiteral("not an object");
        for (const char *locale : {"de-DE", "../de", "de/x", "de\\x", "DE", "en", "", "pt_br"}) {
            QTest::newRow(qPrintable(QStringLiteral("bad locale '%1'").arg(QLatin1String(locale))))
                << withLanguage([locale](QJsonObject &l) { l[QStringLiteral("locale")] = QLatin1String(locale); })
                << v << QStringLiteral("not a locale");
        }
        QTest::newRow("locale missing")
            << withLanguage([](QJsonObject &l) { l.remove(QStringLiteral("locale")); }) << v
            << QStringLiteral("not a locale");
        QTest::newRow("duplicate locale")
            << withLanguage([](QJsonObject &l) {
                   l[QStringLiteral("locale")] = QStringLiteral("de");
                   l[QStringLiteral("files")] = QJsonArray{
                       fileObject(QStringLiteral("midieditor_de.qm"), kDeData.size(), sha(kDeData))};
               })
            << v << QStringLiteral("listed twice");
        QTest::newRow("name missing")
            << withLanguage([](QJsonObject &l) { l.remove(QStringLiteral("name")); }) << v << QStringLiteral("name");
        QTest::newRow("name empty")
            << withLanguage([](QJsonObject &l) { l[QStringLiteral("name")] = QStringLiteral("  "); }) << v
            << QStringLiteral("name");
        QTest::newRow("name too long")
            << withLanguage([](QJsonObject &l) { l[QStringLiteral("name")] = QString(65, QLatin1Char('x')); }) << v
            << QStringLiteral("name");
        QTest::newRow("name with a control character")
            << withLanguage([](QJsonObject &l) { l[QStringLiteral("name")] = QStringLiteral("Deu\ntsch"); }) << v
            << QStringLiteral("name");
        QTest::newRow("translated above total")
            << withLanguage([](QJsonObject &l) { l[QStringLiteral("translated")] = 4000; }) << v
            << QStringLiteral("counts");
        QTest::newRow("negative count")
            << withLanguage([](QJsonObject &l) { l[QStringLiteral("translated")] = -1; }) << v
            << QStringLiteral("counts");
        QTest::newRow("fractional count")
            << withLanguage([](QJsonObject &l) { l[QStringLiteral("total")] = 3739.5; }) << v
            << QStringLiteral("counts");
        QTest::newRow("no files")
            << withLanguage([](QJsonObject &l) { l[QStringLiteral("files")] = QJsonArray(); }) << v
            << QStringLiteral("one or two files");
        QTest::newRow("three files")
            << withLanguage([](QJsonObject &l) {
                   const QJsonObject f = fileObject(QStringLiteral("midieditor_zh_CN.qm"), 5, sha("abcde"));
                   l[QStringLiteral("files")] = QJsonArray{f, f, f};
               })
            << v << QStringLiteral("one or two files");
        QTest::newRow("editor file missing")
            << withLanguage([](QJsonObject &l) {
                   l[QStringLiteral("files")] = QJsonArray{fileObject(QStringLiteral("qtbase_zh_CN.qm"), 5, sha("abcde"))};
               })
            << v << QStringLiteral("midieditor_zh_CN.qm is missing");
        QTest::newRow("editor file twice")
            << withLanguage([](QJsonObject &l) {
                   const QJsonObject f = fileObject(QStringLiteral("midieditor_zh_CN.qm"), 5, sha("abcde"));
                   l[QStringLiteral("files")] = QJsonArray{f, f};
               })
            << v << QStringLiteral("listed twice");
        for (const char *name : {"midieditor_de_AT.qm", "../midieditor_de.qm", "sub/midieditor_de.qm",
                                 "sub\\midieditor_de.qm", "C:/midieditor_de.qm", "midieditor_de.dll",
                                 "MidiEditorAI.exe", "midieditor_de.qm.part", "languages.json", ""}) {
            QTest::newRow(qPrintable(QStringLiteral("file name '%1'").arg(QLatin1String(name))))
                << withDeFile([name](QJsonObject &f) { f[QStringLiteral("name")] = QLatin1String(name); })
                << v << QStringLiteral("file name not allowed");
        }
        QTest::newRow("size above 8 MB")
            << withDeFile([](QJsonObject &f) { f[QStringLiteral("size")] = double(kMaxFileBytes + 1); }) << v
            << QStringLiteral("size");
        QTest::newRow("size 0")
            << withDeFile([](QJsonObject &f) { f[QStringLiteral("size")] = 0; }) << v << QStringLiteral("size");
        QTest::newRow("size as text")
            << withDeFile([](QJsonObject &f) { f[QStringLiteral("size")] = QStringLiteral("19"); }) << v
            << QStringLiteral("size");
        QTest::newRow("size missing")
            << withDeFile([](QJsonObject &f) { f.remove(QStringLiteral("size")); }) << v << QStringLiteral("size");
        QTest::newRow("hash missing")
            << withDeFile([](QJsonObject &f) { f.remove(QStringLiteral("sha256")); }) << v
            << QStringLiteral("SHA-256");
        QTest::newRow("hash upper case")
            << withDeFile([](QJsonObject &f) { f[QStringLiteral("sha256")] = sha(kDeData).toUpper(); }) << v
            << QStringLiteral("SHA-256");
        QTest::newRow("hash too short")
            << withDeFile([](QJsonObject &f) { f[QStringLiteral("sha256")] = sha(kDeData).left(63); }) << v
            << QStringLiteral("SHA-256");
    }

    void parse_refusesBadManifests() {
        QFETCH(QByteArray, data);
        QFETCH(QString, appVersion);
        QFETCH(QString, reason);
        Manifest m;
        m.format = 99;
        QString error;
        QVERIFY(!parse(data, appVersion, &m, &error));
        QVERIFY2(error.contains(reason), qPrintable(error));
        QCOMPARE(m.format, 0);  // left empty
        QVERIFY(m.languages.isEmpty());
    }

    // --- files on disk -----------------------------------------------------------

    void verifyFile_sizeAndHash() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString path = dir.filePath(QStringLiteral("midieditor_de.qm"));
        QVERIFY(writeFile(path, kDeData));
        File expected{QStringLiteral("midieditor_de.qm"), kDeData.size(), sha(kDeData).toLatin1()};
        QString error;
        QVERIFY2(verifyFile(path, expected, &error), qPrintable(error));

        File wrongHash = expected;
        wrongHash.sha256 = sha("something else").toLatin1();
        QVERIFY(!verifyFile(path, wrongHash, &error));
        QVERIFY(error.contains(QStringLiteral("SHA-256")));

        File wrongSize = expected;
        wrongSize.size += 1;
        QVERIFY(!verifyFile(path, wrongSize, &error));
        QVERIFY(error.contains(QStringLiteral("bytes")));

        // same size, one byte changed
        QByteArray changed = kDeData;
        changed[0] = 'G';
        QVERIFY(writeFile(path, changed));
        QVERIFY(!verifyFile(path, expected, &error));

        QVERIFY(!verifyFile(dir.filePath(QStringLiteral("missing.qm")), expected, &error));
        QVERIFY(sha256OfFile(path, 3).isEmpty());  // above the cap
    }

    void scanInstalled_onlyLanguageFilesDirectlyInside() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        QVERIFY(writeFile(dir.filePath(QStringLiteral("midieditor_de.qm")), kDeData));
        QVERIFY(writeFile(dir.filePath(QStringLiteral("qtbase_de.qm")), kDeQtData));
        QVERIFY(writeFile(dir.filePath(QStringLiteral("midieditor_fr.qm.part")), "x"));
        QVERIFY(writeFile(dir.filePath(QStringLiteral("midieditor_en.qm")), "x"));
        QVERIFY(writeFile(dir.filePath(QStringLiteral("qt_de.qm")), "x"));
        QVERIFY(writeFile(dir.filePath(QStringLiteral("readme.txt")), "x"));
        QVERIFY(QDir(dir.path()).mkdir(QStringLiteral("midieditor_it.qm")));  // a folder with a file's name
        QVERIFY(QDir(dir.path()).mkdir(QStringLiteral("sub")));
        QVERIFY(writeFile(dir.filePath(QStringLiteral("sub/midieditor_es.qm")), "x"));

        const QList<InstalledFile> files = scanInstalled(dir.path());
        QCOMPARE(files.size(), 2);
        QCOMPARE(files.at(0).name, QStringLiteral("midieditor_de.qm"));
        QCOMPARE(files.at(0).size, qint64(kDeData.size()));
        QCOMPARE(files.at(0).sha256, sha(kDeData).toLatin1());
        QCOMPARE(files.at(1).name, QStringLiteral("qtbase_de.qm"));
        QVERIFY(scanInstalled(dir.filePath(QStringLiteral("missing"))).isEmpty());
        QVERIFY(scanInstalled(QString()).isEmpty());
    }

    // --- the state of each language ----------------------------------------------

    void states() {
        Manifest m;
        QVERIFY(parse(json(goodRoot()), kVersion, &m, nullptr));
        const Language *de = m.find(QStringLiteral("de"));
        const Language *zh = m.find(QStringLiteral("zh_CN"));

        const InstalledFile deFile = installedFile(QStringLiteral("midieditor_de.qm"), kDeData);
        const InstalledFile deQt = installedFile(QStringLiteral("qtbase_de.qm"), kDeQtData);
        const InstalledFile deOld = installedFile(QStringLiteral("midieditor_de.qm"), "older german texts");
        const InstalledFile frFile = installedFile(QStringLiteral("midieditor_fr.qm"), "french");

        // not installed
        QCOMPARE(stateOf(QStringLiteral("de"), de, true, {}), State::Available);
        // installed as offered
        QCOMPARE(stateOf(QStringLiteral("de"), de, true, {deFile, deQt}), State::Installed);
        // the editor's file differs from the offered one
        QCOMPARE(stateOf(QStringLiteral("de"), de, true, {deOld, deQt}), State::UpdateAvailable);
        // Qt's file offered but not there
        QCOMPARE(stateOf(QStringLiteral("de"), de, true, {deFile}), State::UpdateAvailable);
        // Qt's file only (no editor file) does not make a language installed
        QCOMPARE(stateOf(QStringLiteral("de"), de, true, {deQt}), State::Available);
        // a file put there by hand, not in the manifest
        QCOMPARE(stateOf(QStringLiteral("fr"), nullptr, true, {frFile}), State::InstalledByHand);
        // no manifest (offline, a development build): installed is installed
        QCOMPARE(stateOf(QStringLiteral("fr"), nullptr, false, {frFile}), State::Installed);
        QCOMPARE(stateOf(QStringLiteral("de"), nullptr, false, {deOld}), State::Installed);
        // an extra Qt file next to an offer without one changes nothing
        const InstalledFile zhFile = installedFile(QStringLiteral("midieditor_zh_CN.qm"), kZhData);
        const InstalledFile zhQt = installedFile(QStringLiteral("qtbase_zh_CN.qm"), "qt");
        QCOMPARE(stateOf(QStringLiteral("zh_CN"), zh, true, {zhFile, zhQt}), State::Installed);
    }

    void rows_offeredAndInstalled() {
        Manifest m;
        QVERIFY(parse(json(goodRoot()), kVersion, &m, nullptr));
        const QList<InstalledFile> installed{
            installedFile(QStringLiteral("midieditor_de.qm"), "older german texts"),
            installedFile(QStringLiteral("qtbase_de.qm"), kDeQtData),
            installedFile(QStringLiteral("midieditor_fr.qm"), "french"),
            installedFile(QStringLiteral("qtbase_fr.qm"), "qt french")};

        const QList<Row> r = rows(&m, installed);
        QCOMPARE(r.size(), 3);
        QCOMPARE(r.at(0).locale, QStringLiteral("de"));
        QCOMPARE(r.at(0).state, State::UpdateAvailable);
        QVERIFY(r.at(0).offered && r.at(0).installed);
        QCOMPARE(r.at(0).name, QStringLiteral("Deutsch"));
        QCOMPARE(r.at(0).translated, 3515);
        QCOMPARE(r.at(0).total, 3739);
        QCOMPARE(r.at(0).size, qint64(kDeData.size() + kDeQtData.size()));
        QCOMPARE(r.at(1).locale, QStringLiteral("fr"));
        QCOMPARE(r.at(1).state, State::InstalledByHand);
        QVERIFY(!r.at(1).offered && r.at(1).installed);
        QCOMPARE(r.at(1).translated, -1);
        QCOMPARE(r.at(1).size, qint64(QByteArray("french").size() + QByteArray("qt french").size()));
        QCOMPARE(r.at(2).locale, QStringLiteral("zh_CN"));
        QCOMPARE(r.at(2).state, State::Available);
        QVERIFY(r.at(2).offered && !r.at(2).installed);

        // without a manifest: only what is installed, as installed
        const QList<Row> offline = rows(nullptr, installed);
        QCOMPARE(offline.size(), 2);
        QCOMPARE(offline.at(0).state, State::Installed);
        QCOMPARE(offline.at(1).state, State::Installed);
        QVERIFY(!offline.at(0).offered);
    }

    void filesToRemove_keepsQtFileAVariantNeeds() {
        const InstalledFile de = installedFile(QStringLiteral("midieditor_de.qm"), "a");
        const InstalledFile deQt = installedFile(QStringLiteral("qtbase_de.qm"), "b");
        const InstalledFile deAt = installedFile(QStringLiteral("midieditor_de_AT.qm"), "c");
        const InstalledFile deAtQt = installedFile(QStringLiteral("qtbase_de_AT.qm"), "d");

        QCOMPARE(filesToRemove(QStringLiteral("de"), {de, deQt}),
                 QStringList({QStringLiteral("midieditor_de.qm"), QStringLiteral("qtbase_de.qm")}));
        // de_AT has no Qt file of its own and falls back to qtbase_de.qm: it stays
        QCOMPARE(filesToRemove(QStringLiteral("de"), {de, deQt, deAt}),
                 QStringList({QStringLiteral("midieditor_de.qm")}));
        // de_AT with its own Qt file: qtbase_de.qm goes with de
        QCOMPARE(filesToRemove(QStringLiteral("de"), {de, deQt, deAt, deAtQt}),
                 QStringList({QStringLiteral("midieditor_de.qm"), QStringLiteral("qtbase_de.qm")}));
        QCOMPARE(filesToRemove(QStringLiteral("de_AT"), {de, deQt, deAt, deAtQt}),
                 QStringList({QStringLiteral("midieditor_de_AT.qm"), QStringLiteral("qtbase_de_AT.qm")}));
        // only what is there; never anything for a name outside the pattern
        QCOMPARE(filesToRemove(QStringLiteral("fr"), {de, deQt}), QStringList());
        QCOMPARE(filesToRemove(QStringLiteral("../de"), {de, deQt}), QStringList());
        QCOMPARE(filesToRemove(QStringLiteral("en"), {de, deQt}), QStringList());
    }

    // --- putting downloaded files into place -------------------------------------

    void installDownloadedFiles_replacesEveryFile() {
        QTemporaryDir tmp;
        QVERIFY(tmp.isValid());
        const QDir d(tmp.path());
        // an update: the editor's file is installed, Qt's file is new
        QVERIFY(writeFile(d.filePath(QStringLiteral("midieditor_de.qm")), "old german"));
        QVERIFY(writeFile(d.filePath(QStringLiteral("midieditor_de.qm.part")), kDeData));
        QVERIFY(writeFile(d.filePath(QStringLiteral("qtbase_de.qm.part")), kDeQtData));

        const InstallResult result = installDownloadedFiles(tmp.path(), kDeNames);
        QVERIFY(result.ok());
        QCOMPARE(result.problem, InstallProblem::None);
        QMap<QString, QByteArray> expected;
        expected.insert(QStringLiteral("midieditor_de.qm"), kDeData);
        expected.insert(QStringLiteral("qtbase_de.qm"), kDeQtData);
        // no "<name>.part" and no "<name>.old" stays behind
        QCOMPARE(folderContents(tmp.path()), expected);
    }

    void installDownloadedFiles_staleOldFileFromAnEarlierRun() {
        QTemporaryDir tmp;
        QVERIFY(tmp.isValid());
        const QDir d(tmp.path());
        QVERIFY(writeFile(d.filePath(QStringLiteral("midieditor_de.qm")), "old german"));
        QVERIFY(writeFile(d.filePath(QStringLiteral("qtbase_de.qm")), "old qt"));
        QVERIFY(writeFile(d.filePath(QStringLiteral("midieditor_de.qm.old")), "left by a crash"));
        QVERIFY(writeFile(d.filePath(QStringLiteral("midieditor_de.qm.part")), kDeData));
        QVERIFY(writeFile(d.filePath(QStringLiteral("qtbase_de.qm.part")), kDeQtData));

        QVERIFY(installDownloadedFiles(tmp.path(), kDeNames).ok());
        QMap<QString, QByteArray> expected;
        expected.insert(QStringLiteral("midieditor_de.qm"), kDeData);
        expected.insert(QStringLiteral("qtbase_de.qm"), kDeQtData);
        QCOMPARE(folderContents(tmp.path()), expected);

        // a stale "<name>.old" that cannot be deleted (a folder): nothing changes
        QTemporaryDir tmp2;
        QVERIFY(tmp2.isValid());
        const QDir d2(tmp2.path());
        QVERIFY(writeFile(d2.filePath(QStringLiteral("midieditor_de.qm")), "old german"));
        QVERIFY(writeFile(d2.filePath(QStringLiteral("qtbase_de.qm")), "old qt"));
        QVERIFY(d2.mkdir(QStringLiteral("qtbase_de.qm.old")));
        QVERIFY(writeFile(d2.filePath(QStringLiteral("midieditor_de.qm.part")), kDeData));
        QVERIFY(writeFile(d2.filePath(QStringLiteral("qtbase_de.qm.part")), kDeQtData));
        const QMap<QString, QByteArray> before = folderContents(tmp2.path());
        const InstallResult result = installDownloadedFiles(tmp2.path(), kDeNames);
        QCOMPARE(result.problem, InstallProblem::CannotReplace);
        QCOMPARE(result.file, QStringLiteral("qtbase_de.qm"));
        QCOMPARE(folderContents(tmp2.path()), before);

        // a "<name>.old" without its "<name>" is the previous file: a failing
        // install leaves it back under its own name
        QTemporaryDir tmp3;
        QVERIFY(tmp3.isValid());
        const QDir d3(tmp3.path());
        QVERIFY(writeFile(d3.filePath(QStringLiteral("midieditor_de.qm")), "old german"));
        QVERIFY(writeFile(d3.filePath(QStringLiteral("qtbase_de.qm.old")), "old qt"));
        QVERIFY(writeFile(d3.filePath(QStringLiteral("midieditor_de.qm.part")), kDeData));
        const InstallResult missing = installDownloadedFiles(tmp3.path(), kDeNames);
        QCOMPARE(missing.problem, InstallProblem::CannotWrite);
        QCOMPARE(missing.file, QStringLiteral("qtbase_de.qm"));
        QMap<QString, QByteArray> restored;
        restored.insert(QStringLiteral("midieditor_de.qm"), QByteArray("old german"));
        restored.insert(QStringLiteral("qtbase_de.qm"), QByteArray("old qt"));
        QCOMPARE(withoutParts(folderContents(tmp3.path())), restored);
    }

    void installDownloadedFiles_folderInTheWayRestoresEverything() {
        QTemporaryDir tmp;
        QVERIFY(tmp.isValid());
        const QDir d(tmp.path());
        QVERIFY(writeFile(d.filePath(QStringLiteral("midieditor_de.qm")), "old german"));
        QVERIFY(d.mkdir(QStringLiteral("qtbase_de.qm")));
        QVERIFY(writeFile(d.filePath(QStringLiteral("midieditor_de.qm.part")), kDeData));
        QVERIFY(writeFile(d.filePath(QStringLiteral("qtbase_de.qm.part")), kDeQtData));
        const QMap<QString, QByteArray> before = folderContents(tmp.path());

        const InstallResult result = installDownloadedFiles(tmp.path(), kDeNames);
        QVERIFY(!result.ok());
        QCOMPARE(result.problem, InstallProblem::CannotReplace);
        QCOMPARE(result.file, QStringLiteral("qtbase_de.qm"));
        // the first file was moved aside and is back; the downloads wait for the caller
        QCOMPARE(folderContents(tmp.path()), before);
    }

    void installDownloadedFiles_lockedFileRestoresEverything() {
#ifdef Q_OS_WIN
        // On Windows a file another handle holds open cannot be renamed
        QTemporaryDir tmp;
        QVERIFY(tmp.isValid());
        const QDir d(tmp.path());
        QVERIFY(writeFile(d.filePath(QStringLiteral("midieditor_de.qm")), "old german"));
        QVERIFY(writeFile(d.filePath(QStringLiteral("qtbase_de.qm")), "old qt"));
        QVERIFY(writeFile(d.filePath(QStringLiteral("midieditor_de.qm.part")), kDeData));
        QVERIFY(writeFile(d.filePath(QStringLiteral("qtbase_de.qm.part")), kDeQtData));
        const QMap<QString, QByteArray> before = folderContents(tmp.path());

        QFile held(d.filePath(QStringLiteral("qtbase_de.qm")));
        QVERIFY(held.open(QIODevice::ReadOnly));
        const InstallResult result = installDownloadedFiles(tmp.path(), kDeNames);
        held.close();
        QCOMPARE(result.problem, InstallProblem::CannotReplace);
        QCOMPARE(result.file, QStringLiteral("qtbase_de.qm"));
        QCOMPARE(folderContents(tmp.path()), before);
#else
        QSKIP("an open file can be renamed on this system");
#endif
    }

    void installDownloadedFiles_missingDownloadRestoresEverything() {
        QTemporaryDir tmp;
        QVERIFY(tmp.isValid());
        const QDir d(tmp.path());
        QVERIFY(writeFile(d.filePath(QStringLiteral("midieditor_de.qm")), "old german"));
        QVERIFY(writeFile(d.filePath(QStringLiteral("qtbase_de.qm")), "old qt"));
        QVERIFY(writeFile(d.filePath(QStringLiteral("midieditor_de.qm.part")), kDeData));
        // qtbase_de.qm.part is missing: the second file cannot take its place
        const QMap<QString, QByteArray> before = folderContents(tmp.path());

        const InstallResult result = installDownloadedFiles(tmp.path(), kDeNames);
        QCOMPARE(result.problem, InstallProblem::CannotWrite);
        QCOMPARE(result.file, QStringLiteral("qtbase_de.qm"));
        // the first download was put into place and taken away again; the previous
        // files are back under their names and no "<name>.old" stays
        QCOMPARE(withoutParts(folderContents(tmp.path())), withoutParts(before));
        QCOMPARE(folderContents(tmp.path()).value(QStringLiteral("midieditor_de.qm")), QByteArray("old german"));
    }

    void installDownloadedFiles_readOnlyPreviousFile() {
        QTemporaryDir tmp;
        QVERIFY(tmp.isValid());
        const QDir d(tmp.path());
        QVERIFY(writeFile(d.filePath(QStringLiteral("midieditor_de.qm")), "old german"));
        QVERIFY(writeFile(d.filePath(QStringLiteral("qtbase_de.qm")), "old qt"));
        QVERIFY(QFile::setPermissions(d.filePath(QStringLiteral("qtbase_de.qm")),
                                      QFileDevice::ReadOwner | QFileDevice::ReadUser));
        QVERIFY(writeFile(d.filePath(QStringLiteral("midieditor_de.qm.part")), kDeData));
        QVERIFY(writeFile(d.filePath(QStringLiteral("qtbase_de.qm.part")), kDeQtData));
        const InstallResult first = installDownloadedFiles(tmp.path(), kDeNames);
        const QMap<QString, QByteArray> afterFirst = folderContents(tmp.path());
        // a second update of the same language
        QVERIFY(writeFile(d.filePath(QStringLiteral("midieditor_de.qm.part")), kDeData));
        QVERIFY(writeFile(d.filePath(QStringLiteral("qtbase_de.qm.part")), kDeQtData));
        const InstallResult second = installDownloadedFiles(tmp.path(), kDeNames);
        const QMap<QString, QByteArray> afterSecond = folderContents(tmp.path());
        // every file deletable again for QTemporaryDir
        const QStringList left = d.entryList(QDir::Files | QDir::Hidden | QDir::System);
        for (const QString &n : left) {
            QFile::setPermissions(d.filePath(n), QFileDevice::ReadOwner | QFileDevice::WriteOwner);
        }

        QMap<QString, QByteArray> expected;
        expected.insert(QStringLiteral("midieditor_de.qm"), kDeData);
        expected.insert(QStringLiteral("qtbase_de.qm"), kDeQtData);
        QVERIFY(first.ok());
        // the read-only previous file does not stay behind as "<name>.old"
        QCOMPARE(afterFirst, expected);
        QVERIFY(second.ok());
        QCOMPARE(afterSecond, expected);
    }

    void installDownloadedFiles_readOnlyStaleOldFile() {
        QTemporaryDir tmp;
        QVERIFY(tmp.isValid());
        const QDir d(tmp.path());
        QVERIFY(writeFile(d.filePath(QStringLiteral("midieditor_de.qm")), "old german"));
        QVERIFY(writeFile(d.filePath(QStringLiteral("qtbase_de.qm")), "old qt"));
        QVERIFY(writeFile(d.filePath(QStringLiteral("qtbase_de.qm.old")), "left by an earlier run"));
        QVERIFY(QFile::setPermissions(d.filePath(QStringLiteral("qtbase_de.qm.old")),
                                      QFileDevice::ReadOwner | QFileDevice::ReadUser));
        QVERIFY(writeFile(d.filePath(QStringLiteral("midieditor_de.qm.part")), kDeData));
        QVERIFY(writeFile(d.filePath(QStringLiteral("qtbase_de.qm.part")), kDeQtData));
        const InstallResult result = installDownloadedFiles(tmp.path(), kDeNames);
        const QMap<QString, QByteArray> after = folderContents(tmp.path());
        const QStringList left = d.entryList(QDir::Files | QDir::Hidden | QDir::System);
        for (const QString &n : left) {
            QFile::setPermissions(d.filePath(n), QFileDevice::ReadOwner | QFileDevice::WriteOwner);
        }

        QVERIFY(result.ok());
        QMap<QString, QByteArray> expected;
        expected.insert(QStringLiteral("midieditor_de.qm"), kDeData);
        expected.insert(QStringLiteral("qtbase_de.qm"), kDeQtData);
        QCOMPARE(after, expected);
    }
};

QTEST_GUILESS_MAIN(TestLanguageManifest)
#include "test_language_manifest.moc"
