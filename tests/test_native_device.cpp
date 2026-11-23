/*
 * test_native_device
 *
 * Where the native models' graphics card libraries come from (NativeDevice),
 * its pure part - no graphics card, no CUDA install, nothing is loaded.
 *
 *  1. requiredDlls(): the DLLs ONNX Runtime's CUDA provider imports, in an
 *     order they can be loaded in one after the other (a DLL after the ones
 *     it imports) - the check loads each from the folder it was found in.
 *  2. isFullPath(): only a folder that is the same place whatever the current
 *     directory is counts as a source of DLLs.
 *  3. pathWithFolders(): the folders lead PATH - also when they were on it
 *     further back, where another entry would be asked first - a repeated
 *     check adds nothing, and what is on PATH already stays as it is,
 *     character for character.
 *  4. driverTooOld(): only a driver below CUDA 12 keeps the card off; the
 *     checks are counted (checkSerial).
 */

#include <QtTest/QtTest>
#include <QChar>
#include <QObject>
#include <QString>
#include <QStringList>

#include "../src/generator/NativeDevice.h"

class TestNativeDevice : public QObject {
    Q_OBJECT

private slots:
    void requiredDlls_inLoadOrder() {
        const QStringList dlls = NativeDevice::requiredDlls();
        // what onnxruntime_providers_cuda.dll imports by name
        const QStringList imported{QStringLiteral("cudart64_12.dll"), QStringLiteral("cublasLt64_12.dll"),
                                   QStringLiteral("cublas64_12.dll"), QStringLiteral("cufft64_11.dll"),
                                   QStringLiteral("cudnn64_9.dll")};
        QCOMPARE(dlls.size(), imported.size());
        for (const QString &name : imported) QVERIFY2(dlls.contains(name), qPrintable(name));
        // cuBLAS imports cuBLASLt: loaded the other way round, cuBLAS would
        // have to find it by name
        QVERIFY(dlls.indexOf(QStringLiteral("cublasLt64_12.dll")) < dlls.indexOf(QStringLiteral("cublas64_12.dll")));
    }

    void isFullPath_onlyWhatTheCurrentDirectoryCannotMove() {
        QVERIFY(NativeDevice::isFullPath(QStringLiteral("C:/CUDA/v12.9/bin")));
        QVERIFY(NativeDevice::isFullPath(QStringLiteral("C:\\Program Files\\NVIDIA\\CUDNN\\v9.11\\bin\\12.9")));
        QVERIFY(NativeDevice::isFullPath(QStringLiteral("d:\\")));
        QVERIFY(NativeDevice::isFullPath(QStringLiteral("\\\\server\\share\\cuda")));
        QVERIFY(NativeDevice::isFullPath(QStringLiteral("//server/share/cuda")));

        QVERIFY(!NativeDevice::isFullPath(QString()));
        QVERIFY(!NativeDevice::isFullPath(QStringLiteral(".")));
        QVERIFY(!NativeDevice::isFullPath(QStringLiteral("..\\tools")));
        QVERIFY(!NativeDevice::isFullPath(QStringLiteral("bin")));
        QVERIFY(!NativeDevice::isFullPath(QStringLiteral("tools/bin")));
        // completed from the current directory: the current drive's root, a drive's current folder
        QVERIFY(!NativeDevice::isFullPath(QStringLiteral("\\tools")));
        QVERIFY(!NativeDevice::isFullPath(QStringLiteral("/tools")));
        QVERIFY(!NativeDevice::isFullPath(QStringLiteral("C:tools")));
        QVERIFY(!NativeDevice::isFullPath(QStringLiteral("C:")));
        QVERIFY(!NativeDevice::isFullPath(QStringLiteral("//")));
    }

    void pathWithFolders_putsFoldersInFront() {
        const QString path = QStringLiteral("C:/Tools;C:/Windows");
        QCOMPARE(NativeDevice::pathWithFolders(path, {QStringLiteral("C:/CUDA/bin"), QStringLiteral("C:/cudnn/bin")}),
                 QStringLiteral("C:/CUDA/bin;C:/cudnn/bin;C:/Tools;C:/Windows"));
        // an empty PATH: the folders alone, no stray separator
        QCOMPARE(NativeDevice::pathWithFolders(QString(), {QStringLiteral("C:/CUDA/bin")}), QStringLiteral("C:/CUDA/bin"));
        // nothing to add
        QCOMPARE(NativeDevice::pathWithFolders(path, {}), path);
        // the same folder twice goes in once
        QCOMPARE(NativeDevice::pathWithFolders(path, {QStringLiteral("C:/CUDA/bin"), QStringLiteral("c:/cuda/BIN/")}),
                 QStringLiteral("C:/CUDA/bin;C:/Tools;C:/Windows"));
    }

    void pathWithFolders_leadsAlsoWhenOnPathFurtherBack() {
        // On PATH already, but behind another entry: a library loaded by name
        // would come from that entry first, so the folder still goes in front.
        // The old PATH follows as it was, its own entry for the folder included.
        const QString behind = QStringLiteral("C:/Tools;c:/cuda/BIN/;C:/Windows");
        QCOMPARE(NativeDevice::pathWithFolders(behind, {QStringLiteral("C:/CUDA/bin")}),
                 QStringLiteral("C:/CUDA/bin;C:/Tools;c:/cuda/BIN/;C:/Windows"));
        // two folders on PATH in the other order: the wanted order leads
        const QString swapped = QStringLiteral("C:/cudnn/bin;C:/CUDA/bin;C:/Windows");
        QCOMPARE(NativeDevice::pathWithFolders(swapped, {QStringLiteral("C:/CUDA/bin"), QStringLiteral("C:/cudnn/bin")}),
                 QStringLiteral("C:/CUDA/bin;C:/cudnn/bin;C:/cudnn/bin;C:/CUDA/bin;C:/Windows"));
        // only the first of two leads: both go in front, in their order
        const QString half = QStringLiteral("C:/CUDA/bin;C:/Tools;C:/cudnn/bin");
        QCOMPARE(NativeDevice::pathWithFolders(half, {QStringLiteral("C:/CUDA/bin"), QStringLiteral("C:/cudnn/bin")}),
                 QStringLiteral("C:/CUDA/bin;C:/cudnn/bin;C:/CUDA/bin;C:/Tools;C:/cudnn/bin"));
        // an empty entry in front of the folder is an entry in front of it
        const QString gap = QStringLiteral(";C:/CUDA/bin;C:/Windows");
        QCOMPARE(NativeDevice::pathWithFolders(gap, {QStringLiteral("C:/CUDA/bin")}),
                 QStringLiteral("C:/CUDA/bin;;C:/CUDA/bin;C:/Windows"));
    }

    void pathWithFolders_keepsWhatIsThere() {
        // leading already, written another way: PATH is not touched at all
        const QString path = QStringLiteral("c:/cuda/BIN/;C:/Tools;C:/Windows");
        QCOMPARE(NativeDevice::pathWithFolders(path, {QStringLiteral("C:/CUDA/bin")}), path);
#ifdef Q_OS_WIN
        // both separators name the same folder
        QCOMPARE(NativeDevice::pathWithFolders(path, {QStringLiteral("C:\\CUDA\\bin")}), path);
#endif
        // two folders leading in their order, and nothing else on PATH
        const QString both = QStringLiteral("C:/CUDA/bin;C:/cudnn/bin;C:/Tools");
        QCOMPARE(NativeDevice::pathWithFolders(both, {QStringLiteral("C:/CUDA/bin"), QStringLiteral("C:/cudnn/bin")}), both);
        const QString alone = QStringLiteral("C:/CUDA/bin");
        QCOMPARE(NativeDevice::pathWithFolders(alone, {QStringLiteral("C:/CUDA/bin")}), alone);

        // Entries nobody would write again the same way - characters outside
        // the ANSI code page, an empty entry, a trailing separator, quotes -
        // come out exactly as they went in.
        QString odd = QStringLiteral("C:\\Users\\");
        odd += QChar(0x0416);
        odd += QChar(0x4E2D);
        odd += QChar(0x00E9);
        odd += QStringLiteral("\\bin;;\"C:\\Program Files\\Tool\";C:\\Windows\\;");
        const QString extended = NativeDevice::pathWithFolders(odd, {QStringLiteral("C:\\CUDA\\bin")});
        QString expected = QStringLiteral("C:\\CUDA\\bin;");
        expected += odd;
        QCOMPARE(extended, expected);
        QVERIFY(extended.contains(QChar(0x0416)) && extended.contains(QChar(0x4E2D)));
        // a second pass adds nothing: the check may run again and again
        QCOMPARE(NativeDevice::pathWithFolders(extended, {QStringLiteral("C:\\CUDA\\bin")}), extended);
    }

    // A CUDA 12.x runtime newer than the driver's own 12.y still runs on it (CUDA's minor
    // version compatibility): only a driver below CUDA 12 keeps the graphics card off.
    void driverTooOld_onlyBelowCuda12() {
        QVERIFY(!NativeDevice::driverTooOld(12040));   // a 12.4 driver with a 12.9 runtime: the card is tried
        QVERIFY(!NativeDevice::driverTooOld(12090));
        QVERIFY(!NativeDevice::driverTooOld(13000));
        QVERIFY(NativeDevice::driverTooOld(11080));
        QVERIFY(!NativeDevice::driverTooOld(0));       // not known: no reason to refuse
    }

    // The checks are counted, so a model that fell back to the processor knows when to try
    // the card again.
    void checkSerial_countsEveryCheck() {
        const int before = NativeDevice::checkSerial();
        NativeDevice::check(true);
        QCOMPARE(NativeDevice::checkSerial(), before + 1);
        NativeDevice::check();   // the cached answer: no new check
        QCOMPARE(NativeDevice::checkSerial(), before + 1);
    }
};

QTEST_GUILESS_MAIN(TestNativeDevice)
#include "test_native_device.moc"
