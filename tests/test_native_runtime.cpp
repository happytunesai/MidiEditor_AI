/*
 * test_native_runtime
 *
 * The runtime for models on this PC (NativeRuntime), what ties a build to the
 * files that are hosted for it - no network, no downloads.
 *
 *  1. The ONNX Runtime version the editor is built against has hosted files:
 *     without them the model manager has nothing to download.
 *  2. Each hosted package carries Microsoft's license and third-party
 *     notices, equal to the ones of the package the editor is built with.
 *  3. The notices are texts, not code: a runtime that lacks them, or holds
 *     one that was changed, is complete and passes the check; a DLL that is
 *     missing or different is refused as before.
 *  4. A runtime that failed its check is remembered as it is on the disk,
 *     until a file of it changes (a new download).
 */

#include <QtTest/QtTest>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QObject>
#include <QTemporaryDir>

#include "../src/generator/NativeRuntime.h"

class TestNativeRuntime : public QObject {
    Q_OBJECT

private:
    static void touch(const QString &path, const QByteArray &content) {
        QFile f(path);
        QVERIFY(f.open(QIODevice::WriteOnly));
        f.write(content);
    }

    /** The first notice of \a package that is not the file of the same name in
     *  the unpacked NuGet package \a folder; empty when all are. The package
     *  calls its license LICENSE, the download LICENSE.txt. */
    static QString differingNotice(const NativeRuntime::Package &package, const QString &folder) {
        for (const NativeRuntime::File &f : package.files) {
            if (!f.notice) continue;
            const QString name = f.name == QLatin1String("LICENSE.txt") ? QStringLiteral("LICENSE") : f.name;
            const QString path = QDir(folder).filePath(name);
            if (QFileInfo(path).size() != f.bytes || NativeRuntime::sha256Of(path) != f.sha256) return f.asset;
        }
        return QString();
    }

private slots:
    void builtVersion_isHosted() {
        using namespace NativeRuntime;
        QVERIFY(!package(Kind::None).isValid());
        if (version().isEmpty()) QSKIP("built without ONNX Runtime");
        // a build against a version without hosted files could never fetch a runtime
        QVERIFY2(package(Kind::Cpu).isValid(), qPrintable(version()));
        QVERIFY2(package(Kind::Gpu).isValid(), qPrintable(version()));
    }

    void packages_carryTheLicenseTexts() {
        using namespace NativeRuntime;
        if (version().isEmpty()) QSKIP("built without ONNX Runtime");
        for (const Kind kind : {Kind::Cpu, Kind::Gpu}) {
            const Package p = package(kind);
            QVERIFY(p.isValid());
            QStringList notices;
            for (const File &f : p.files) {
                // only texts may be left out of the check: everything that is loaded stays in it
                QCOMPARE(f.notice, !f.name.endsWith(QStringLiteral(".dll")));
                if (!f.notice) continue;
                notices << f.name;
                QVERIFY(f.bytes > 0);
                QCOMPARE(int(f.sha256.size()), 64);
                QCOMPARE(fileUrl(f), baseUrl() + f.asset);
            }
            notices.sort();
            QCOMPARE(notices, (QStringList{QStringLiteral("LICENSE.txt"), QStringLiteral("ThirdPartyNotices.txt")}));
        }
#ifdef MIDIEDITOR_ORT_CPU_PACKAGE
        // what is hosted is what came with the package the editor is built with
        QCOMPARE(differingNotice(package(Kind::Cpu), QStringLiteral(MIDIEDITOR_ORT_CPU_PACKAGE)), QString());
#endif
#ifdef MIDIEDITOR_ORT_GPU_PACKAGE
        QCOMPARE(differingNotice(package(Kind::Gpu), QStringLiteral(MIDIEDITOR_ORT_GPU_PACKAGE)), QString());
#endif
    }

    void runtime_withoutTheLicenseTextsStillCounts() {
        using namespace NativeRuntime;
        Package p;
        p.kind = Kind::Cpu;
        p.version = QStringLiteral("0");
        p.files << File{QStringLiteral("x-a.dll"), QStringLiteral("a.dll"), 5,
                        QByteArray("2cf24dba5fb0a30e26e83b2ac5b9e29e1b161e5c1fa7425e73043362938b9824")};   // "hello"
        File license{QStringLiteral("x-LICENSE.txt"), QStringLiteral("LICENSE.txt"), 6,
                     QByteArray("711e9609339e92b03ddc0a211827dba421f38f9ed8b9d806e1ffdd8c15ffa03d")};      // "world!"
        license.notice = true;
        p.files << license;
        // a download fetches the text with the rest
        QCOMPARE(p.bytes(), qint64(11));

        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString dll = dir.filePath(QStringLiteral("a.dll"));
        const QString text = dir.filePath(QStringLiteral("LICENSE.txt"));
        // nothing there: what is missing is the DLL, not the text
        QVERIFY(!isComplete(p, dir.path()));
        QVERIFY(verify(p, dir.path()).english().contains(QStringLiteral("a.dll is missing")));
        // the text alone is not a runtime
        touch(text, "world!");
        QVERIFY(!isComplete(p, dir.path()));
        QVERIFY(QFile::remove(text));
        // installed before the texts were part of the download: complete, and it passes the check
        touch(dll, "hello");
        QVERIFY(isComplete(p, dir.path()));
        QCOMPARE(verify(p, dir.path()).english(), QString());
        // with the text, as a download leaves it
        touch(text, "world!");
        QVERIFY(isComplete(p, dir.path()));
        QCOMPARE(verify(p, dir.path()).english(), QString());
        // a text that was changed, in content or in size, does not take the runtime away
        touch(text, "w0rld!");
        QCOMPARE(verify(p, dir.path()).english(), QString());
        touch(text, "shorter");
        QVERIFY(isComplete(p, dir.path()));
        QCOMPARE(verify(p, dir.path()).english(), QString());
        // the DLL is still held to its size and hash
        touch(dll, "hell0");
        QVERIFY(verify(p, dir.path()).english().contains(QStringLiteral("a.dll is not the expected file")));
        touch(dll, "hel");
        QVERIFY(!isComplete(p, dir.path()));
        QVERIFY(verify(p, dir.path()).english().contains(QStringLiteral("a.dll has the wrong size")));
    }

    // A runtime that failed its check when it was to be loaded (damaged without a change in
    // size) is remembered as it is: the model manager offers it again instead of calling it
    // installed. A new download changes the files, and the runtime counts again.
    void damagedRuntime_rememberedUntilItsFilesChange() {
        using namespace NativeRuntime;
        Package p;
        p.kind = Kind::Cpu;
        p.version = QStringLiteral("0");
        p.files << File{QStringLiteral("x-a.dll"), QStringLiteral("a.dll"), 5,
                        QByteArray("2cf24dba5fb0a30e26e83b2ac5b9e29e1b161e5c1fa7425e73043362938b9824")};   // "hello"
        File license{QStringLiteral("x-LICENSE.txt"), QStringLiteral("LICENSE.txt"), 6, QByteArray()};
        license.notice = true;
        p.files << license;
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString dll = dir.filePath(QStringLiteral("a.dll"));
        touch(dll, "hell0");   // the right size, another content
        QVERIFY(isComplete(p, dir.path()));
        const UiText why = verify(p, dir.path());
        QVERIFY(!why.isEmpty());
        QVERIFY(knownDamage(p, dir.path()).isEmpty());   // nothing remembered yet
        rememberDamaged(p, dir.path(), why);
        QCOMPARE(knownDamage(p, dir.path()).english(), why.english());
        // a license text that changes is no reason to look again: only what is loaded counts
        touch(dir.filePath(QStringLiteral("LICENSE.txt")), "notice");
        QCOMPARE(knownDamage(p, dir.path()).english(), why.english());
        // the file is downloaded again: another time of change, and it is looked at once more
        {
            QFile f(dll);
            QVERIFY(f.open(QIODevice::ReadWrite));
            QVERIFY(f.setFileTime(QFileInfo(dll).lastModified().addSecs(60), QFileDevice::FileModificationTime));
        }
        QVERIFY(knownDamage(p, dir.path()).isEmpty());
        // and a file of another size as well
        rememberDamaged(p, dir.path(), why);
        touch(dll, "hello!");
        QVERIFY(knownDamage(p, dir.path()).isEmpty());
    }
};

QTEST_GUILESS_MAIN(TestNativeRuntime)
#include "test_native_runtime.moc"
