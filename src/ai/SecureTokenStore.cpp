#include "SecureTokenStore.h"

#include "../AppPaths.h"

#include <QDir>
#include <QFile>
#include <QSaveFile>
#include <QStandardPaths>

#if defined(Q_OS_WIN)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <wincrypt.h>
#endif

namespace {
QString &testPath()
{
    static QString p;
    return p;
}

QString &testOtherPath()
{
    static QString p;
    return p;
}

QString sessionFileName()
{
    return QStringLiteral("chatgpt_session.bin");
}

#ifdef Q_OS_WIN
/// The session file's place outside portable mode (no directory is created here).
QString localProfilePath()
{
    const QString dir = QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation);
    return dir.isEmpty() ? QString() : dir + QLatin1Char('/') + sessionFileName();
}
#endif

void setErr(QString *err, const QString &text)
{
    if (err)
        *err = text;
}
} // namespace

bool SecureTokenStore::persistentAvailable()
{
#if defined(Q_OS_WIN)
    return true;
#else
    return false;
#endif
}

QString SecureTokenStore::filePath()
{
    if (!testPath().isEmpty())
        return testPath();
    const QString name = sessionFileName();
#ifdef Q_OS_WIN
    // On Windows the app's data lives next to the exe, a folder people zip and pass
    // on. A sign-in belongs to the Windows user, not to the install: outside portable
    // mode it goes to the user's own local profile, so a copied or shared folder never
    // carries it (DPAPI would keep it unreadable there anyway). Portable mode keeps
    // its promise of one folder; on another PC the session just cannot be decrypted.
    if (!AppPaths::isPortable()) {
        const QString dir = QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation);
        if (!dir.isEmpty() && QDir().mkpath(dir))
            return dir + QLatin1Char('/') + name;
    }
#endif
    return AppPaths::dataFilePath(name);
}

void SecureTokenStore::setFilePathForTesting(const QString &path, const QString &otherLocation)
{
    testPath() = path;
    testOtherPath() = path.isEmpty() ? QString() : otherLocation;
}

QStringList SecureTokenStore::allFilePaths()
{
    QStringList paths{filePath()};
    QString other;
    if (!testPath().isEmpty()) {
        other = testOtherPath();
    } else {
#ifdef Q_OS_WIN
        // Whichever mode is active now, the other one may still hold a session from
        // before portable mode was switched.
        other = AppPaths::isPortable() ? localProfilePath() : AppPaths::dataFilePath(sessionFileName());
#endif
    }
    if (!other.isEmpty() && QDir::cleanPath(other) != QDir::cleanPath(paths.first()))
        paths.append(other);
    return paths;
}

QByteArray SecureTokenStore::entropyFor(const QByteArray &hostId)
{
    // A fixed app constant plus the installation's host id. This binds the blob to this
    // installation and defeats a plain entropy-less CryptUnprotectData call - it is not a
    // barrier against another program of the same user, which can read the host id too.
    return QByteArrayLiteral("MidiEditorAI/ChatGPT-session/v1:") + hostId;
}

void SecureTokenStore::secureZero(QByteArray &buffer)
{
    if (buffer.isEmpty()) {
        buffer.clear();
        return;
    }
    char *p = buffer.data(); // detaches: never scribbles over a buffer shared with someone else
#if defined(Q_OS_WIN)
    SecureZeroMemory(p, static_cast<SIZE_T>(buffer.size()));
#else
    volatile char *vp = p;
    for (qsizetype i = 0; i < buffer.size(); ++i)
        vp[i] = 0;
#endif
    buffer.clear();
}

void SecureTokenStore::secureZero(QString &text)
{
    if (text.isEmpty()) {
        text.clear();
        return;
    }
    QChar *p = text.data();
    volatile ushort *vp = reinterpret_cast<volatile ushort *>(p);
    for (qsizetype i = 0; i < text.size(); ++i)
        vp[i] = 0;
    text.clear();
}

QByteArray SecureTokenStore::protect(const QByteArray &plain, const QByteArray &entropy)
{
#if defined(Q_OS_WIN)
    DATA_BLOB in{static_cast<DWORD>(plain.size()), reinterpret_cast<BYTE *>(const_cast<char *>(plain.constData()))};
    DATA_BLOB ent{static_cast<DWORD>(entropy.size()),
                  reinterpret_cast<BYTE *>(const_cast<char *>(entropy.constData()))};
    DATA_BLOB out{0, nullptr};
    if (!CryptProtectData(&in, L"MidiEditor AI ChatGPT session", entropy.isEmpty() ? nullptr : &ent, nullptr,
                          nullptr, CRYPTPROTECT_UI_FORBIDDEN, &out))
        return QByteArray();
    QByteArray result(reinterpret_cast<const char *>(out.pbData), static_cast<qsizetype>(out.cbData));
    LocalFree(out.pbData);
    return result;
#else
    Q_UNUSED(plain);
    Q_UNUSED(entropy);
    return QByteArray();
#endif
}

QByteArray SecureTokenStore::unprotect(const QByteArray &cipher, const QByteArray &entropy)
{
#if defined(Q_OS_WIN)
    if (cipher.isEmpty())
        return QByteArray();
    DATA_BLOB in{static_cast<DWORD>(cipher.size()),
                 reinterpret_cast<BYTE *>(const_cast<char *>(cipher.constData()))};
    DATA_BLOB ent{static_cast<DWORD>(entropy.size()),
                  reinterpret_cast<BYTE *>(const_cast<char *>(entropy.constData()))};
    DATA_BLOB out{0, nullptr};
    if (!CryptUnprotectData(&in, nullptr, entropy.isEmpty() ? nullptr : &ent, nullptr, nullptr,
                            CRYPTPROTECT_UI_FORBIDDEN, &out))
        return QByteArray();
    QByteArray result(reinterpret_cast<const char *>(out.pbData), static_cast<qsizetype>(out.cbData));
    SecureZeroMemory(out.pbData, out.cbData);
    LocalFree(out.pbData);
    return result;
#else
    Q_UNUSED(cipher);
    Q_UNUSED(entropy);
    return QByteArray();
#endif
}

bool SecureTokenStore::save(const QByteArray &plainJson, const QByteArray &hostId, QString *err)
{
    if (!persistentAvailable()) {
        setErr(err, QStringLiteral("no protected storage on this system"));
        return false;
    }
    if (hostId.isEmpty()) {
        setErr(err, QStringLiteral("no host id"));
        return false;
    }
    const QByteArray cipher = protect(plainJson, entropyFor(hostId));
    if (cipher.isEmpty()) {
        setErr(err, QStringLiteral("encryption failed"));
        return false;
    }
    QSaveFile f(filePath());
    if (!f.open(QIODevice::WriteOnly)) {
        setErr(err, f.errorString());
        return false;
    }
    if (f.write(cipher) != cipher.size()) {
        setErr(err, f.errorString());
        f.cancelWriting();
        return false;
    }
    if (!f.commit()) {
        setErr(err, f.errorString());
        return false;
    }
    QFile::setPermissions(filePath(), QFileDevice::ReadOwner | QFileDevice::WriteOwner);
    return true;
}

QByteArray SecureTokenStore::load(const QByteArray &hostId, QString *err)
{
    if (!persistentAvailable() || hostId.isEmpty())
        return QByteArray();
    QFile f(filePath());
    if (!f.exists())
        return QByteArray();
    if (!f.open(QIODevice::ReadOnly)) {
        setErr(err, f.errorString());
        return QByteArray();
    }
    const QByteArray cipher = f.readAll();
    f.close();
    const QByteArray plain = unprotect(cipher, entropyFor(hostId));
    if (plain.isEmpty())
        setErr(err, QStringLiteral("the stored sign-in could not be decrypted"));
    return plain;
}

bool SecureTokenStore::wipe()
{
    bool allGone = true;
    for (const QString &path : allFilePaths()) {
        if (QFile::exists(path) && !QFile::remove(path))
            allGone = false;
    }
    return allGone;
}
