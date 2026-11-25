#ifndef SECURETOKENSTORE_H
#define SECURETOKENSTORE_H

#include <QByteArray>
#include <QString>
#include <QStringList>

/**
 * \class SecureTokenStore
 * \brief Protected on-disk storage of the ChatGPT session (refresh token and identity).
 *
 * Windows: the JSON blob is encrypted with DPAPI for the current user
 * (CryptProtectData, no UI). DPAPI is what keeps other Windows users and other
 * computers out: only this user's logon on this PC can decrypt it. It does NOT keep
 * out other programs running as the same user - they can read the host id from the
 * settings and decrypt the blob too; the extra entropy (an app constant plus the
 * installation's host id) only binds the blob to this installation and stops a plain
 * entropy-less CryptUnprotectData call. It is written atomically (QSaveFile) so a crash
 * during a token rotation never leaves a half-written session. A blob that does not
 * decrypt - a different user, a copied portable folder - simply means "signed out".
 *
 * Other systems: nothing is persisted (persistentAvailable() is false). Qt offers no
 * protected store there, and a plaintext token file is not acceptable; the session
 * lives in memory until the app quits.
 */
class SecureTokenStore {
public:
    static bool persistentAvailable();

    /// Encrypts and atomically replaces the session file. \a hostId binds it to this installation.
    static bool save(const QByteArray &plainJson, const QByteArray &hostId, QString *err = nullptr);
    /// The decrypted blob, or empty when it is missing or does not decrypt.
    static QByteArray load(const QByteArray &hostId, QString *err = nullptr);
    /// Deletes the session file in every place it may live (the portable folder and the
    /// user's local profile), so switching portable mode leaves no copy behind.
    /// True when no file remains.
    static bool wipe();

    /// Overwrites the buffer's bytes before releasing it.
    static void secureZero(QByteArray &buffer);
    static void secureZero(QString &text);

    /// Test seams: the raw DPAPI calls (empty result on failure or on other systems).
    static QByteArray protect(const QByteArray &plain, const QByteArray &entropy);
    static QByteArray unprotect(const QByteArray &cipher, const QByteArray &entropy);

    /// Redirects the session file (tests); \a otherLocation stands in for the second place
    /// wipe() cleans. An empty path restores the default.
    static void setFilePathForTesting(const QString &path, const QString &otherLocation = QString());
    static QString filePath();
    /// Every place a session file may exist: filePath() first, then the other mode's place.
    static QStringList allFilePaths();

private:
    static QByteArray entropyFor(const QByteArray &hostId);
};

#endif // SECURETOKENSTORE_H
