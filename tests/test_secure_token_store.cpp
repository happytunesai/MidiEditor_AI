/*
 * test_secure_token_store (Windows only)
 *
 * Protected storage of the ChatGPT session (src/ai/SecureTokenStore):
 *   - DPAPI protect / unprotect round trip; the ciphertext does not contain the
 *     plaintext; the wrong entropy (another installation's host id) fails;
 *   - save / load through a redirected file path, atomic overwrite (no temp files
 *     left behind), a different host id cannot load, a corrupted file loads as empty;
 *   - wipe removes the file, in both places a session may live; secureZero clears buffers.
 */

#include <QtTest/QtTest>

#include <QDir>
#include <QTemporaryDir>

#include "../src/ai/SecureTokenStore.h"

class TestSecureTokenStore : public QObject {
    Q_OBJECT

private:
    QTemporaryDir _dir;
    QString _path;

private slots:
    void initTestCase()
    {
        QVERIFY(_dir.isValid());
        _path = _dir.filePath(QStringLiteral("chatgpt_session.bin"));
        SecureTokenStore::setFilePathForTesting(_path);
        QCOMPARE(SecureTokenStore::filePath(), _path);
    }

    void cleanupTestCase() { SecureTokenStore::setFilePathForTesting(QString()); }

    void persistentOnWindows() { QVERIFY(SecureTokenStore::persistentAvailable()); }

    void protectRoundTrip()
    {
        const QByteArray plain = "{\"refresh_token\":\"rt-secret-value\"}";
        const QByteArray cipher = SecureTokenStore::protect(plain, "entropy-A");
        QVERIFY(!cipher.isEmpty());
        QVERIFY(!cipher.contains("rt-secret-value"));
        QCOMPARE(SecureTokenStore::unprotect(cipher, "entropy-A"), plain);
    }

    void wrongEntropyFails()
    {
        const QByteArray cipher = SecureTokenStore::protect("secret", "entropy-A");
        QVERIFY(SecureTokenStore::unprotect(cipher, "entropy-B").isEmpty());
        QVERIFY(SecureTokenStore::unprotect(cipher, QByteArray()).isEmpty());
        QVERIFY(SecureTokenStore::unprotect("garbage", "entropy-A").isEmpty());
    }

    void saveLoadAndOverwrite()
    {
        SecureTokenStore::wipe();
        QString err;
        QVERIFY2(SecureTokenStore::save("first", "urn:uuid:host-1", &err), qPrintable(err));
        QVERIFY(QFile::exists(_path));
        QCOMPARE(SecureTokenStore::load("urn:uuid:host-1"), QByteArray("first"));

        QVERIFY(SecureTokenStore::save("second-longer-value", "urn:uuid:host-1"));
        QCOMPARE(SecureTokenStore::load("urn:uuid:host-1"), QByteArray("second-longer-value"));
        QFile f(_path);
        QVERIFY(f.open(QIODevice::ReadOnly));
        QVERIFY(!f.readAll().contains("second-longer-value"));
        f.close();

        // Atomic replace leaves only the target file in the directory.
        QCOMPARE(QDir(_dir.path()).entryList(QDir::Files), QStringList{QStringLiteral("chatgpt_session.bin")});
    }

    void otherHostIdCannotLoad()
    {
        QVERIFY(SecureTokenStore::save("bound", "urn:uuid:host-1"));
        QString err;
        QVERIFY(SecureTokenStore::load("urn:uuid:host-2", &err).isEmpty());
        QVERIFY(!err.isEmpty());
        QVERIFY(!SecureTokenStore::save("x", QByteArray()));
    }

    void corruptedFileLoadsEmpty()
    {
        QVERIFY(SecureTokenStore::save("value", "urn:uuid:host-1"));
        QFile f(_path);
        QVERIFY(f.open(QIODevice::ReadWrite));
        QByteArray data = f.readAll();
        data[data.size() / 2] = static_cast<char>(data.at(data.size() / 2) ^ 0x5A);
        f.seek(0);
        f.write(data);
        f.close();
        QVERIFY(SecureTokenStore::load("urn:uuid:host-1").isEmpty());
    }

    void wipeRemovesFile()
    {
        QVERIFY(SecureTokenStore::save("value", "urn:uuid:host-1"));
        QVERIFY(SecureTokenStore::wipe());
        QVERIFY(!QFile::exists(_path));
        QVERIFY(SecureTokenStore::wipe()); // nothing left is success
        QVERIFY(SecureTokenStore::load("urn:uuid:host-1").isEmpty());
    }

    void wipeCleansBothLocations()
    {
        // A session left in the other mode's place (portable folder vs. local profile)
        // is removed by the same sign-out.
        const QString other = _dir.filePath(QStringLiteral("other/chatgpt_session.bin"));
        QVERIFY(QDir().mkpath(QFileInfo(other).absolutePath()));
        SecureTokenStore::setFilePathForTesting(_path, other);
        QCOMPARE(SecureTokenStore::allFilePaths(), (QStringList{_path, other}));
        QVERIFY(SecureTokenStore::save("value", "urn:uuid:host-1"));
        QFile stale(other);
        QVERIFY(stale.open(QIODevice::WriteOnly));
        stale.write("old blob");
        stale.close();
        QVERIFY(SecureTokenStore::wipe());
        QVERIFY(!QFile::exists(_path));
        QVERIFY(!QFile::exists(other));
        SecureTokenStore::setFilePathForTesting(_path);
        QCOMPARE(SecureTokenStore::allFilePaths(), QStringList{_path});
    }

    void secureZeroClears()
    {
        QByteArray a = "secret";
        const QByteArray shared = a;
        SecureTokenStore::secureZero(a);
        QVERIFY(a.isEmpty());
        QCOMPARE(shared, QByteArray("secret")); // a shared copy is never scribbled over
        QString s = QStringLiteral("token");
        SecureTokenStore::secureZero(s);
        QVERIFY(s.isEmpty());
    }
};

QTEST_GUILESS_MAIN(TestSecureTokenStore)
#include "test_secure_token_store.moc"
