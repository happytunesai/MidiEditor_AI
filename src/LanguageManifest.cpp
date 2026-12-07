/*
 * MidiEditor AI
 *
 * LanguageManifest - see LanguageManifest.h.
 */

#include "LanguageManifest.h"

#include "AppLanguage.h"

#include <QCryptographicHash>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonValue>
#include <QRegularExpression>
#include <QSet>

#include <algorithm>
#include <cmath>
#include <utility>

namespace LanguageManifest {

namespace {

const QString kReleaseDownloadBase =
    QStringLiteral("https://github.com/happytunesai/MidiEditor_AI/releases/download/");
const QString kManifestName = QStringLiteral("languages.json");

// A JSON number that is a whole number within [min, max].
bool wholeNumber(const QJsonValue &value, qint64 min, qint64 max, qint64 *out) {
    if (!value.isDouble()) {
        return false;
    }
    const double d = value.toDouble();
    if (!std::isfinite(d) || d != std::floor(d) || d < double(min) || d > double(max)) {
        return false;
    }
    *out = qint64(d);
    return true;
}

bool hasControlCharacter(const QString &text) {
    for (const QChar c : text) {
        const ushort u = c.unicode();
        if (u < 0x20 || (u >= 0x7F && u <= 0x9F) || u == 0x2028 || u == 0x2029) {
            return true;
        }
    }
    return false;
}

bool isLowerHexSha256(const QString &text) {
    static const QRegularExpression re(QStringLiteral("\\A[0-9a-f]{64}\\z"));
    return re.match(text).hasMatch();
}

bool fail(QString *error, const QString &why) {
    if (error) {
        *error = why;
    }
    return false;
}

const InstalledFile *findInstalled(const QList<InstalledFile> &installed, const QString &name) {
    for (const InstalledFile &f : installed) {
        if (f.name == name) {
            return &f;
        }
    }
    return nullptr;
}

} // namespace

qint64 Language::totalSize() const {
    qint64 sum = 0;
    for (const File &f : files) {
        sum += f.size;
    }
    return sum;
}

const Language *Manifest::find(const QString &locale) const {
    for (const Language &l : languages) {
        if (l.locale == locale) {
            return &l;
        }
    }
    return nullptr;
}

bool isReleaseVersion(const QString &version) {
    static const QRegularExpression re(QStringLiteral("\\A[0-9]+(\\.[0-9]+){1,3}\\z"));
    return re.match(version).hasMatch();
}

QUrl assetUrl(const QString &appVersion, const QString &fileName) {
    if (!isReleaseVersion(appVersion)) {
        return QUrl();
    }
    if (fileName != kManifestName && fileKind(fileName) == FileKind::None) {
        return QUrl();
    }
    return QUrl(kReleaseDownloadBase + QLatin1Char('v') + appVersion + QLatin1Char('/') + fileName,
                QUrl::StrictMode);
}

QUrl manifestUrl(const QString &appVersion) {
    return assetUrl(appVersion, kManifestName);
}

bool isAllowedRedirect(const QUrl &target) {
    if (!target.isValid() || target.scheme() != QLatin1String("https") || !target.userInfo().isEmpty()) {
        return false;
    }
    if (target.port() != -1 && target.port() != 443) {
        return false;
    }
    const QString host = target.host().toLower();
    return host == QLatin1String("github.com")
           || host == QLatin1String("objects.githubusercontent.com")
           || host == QLatin1String("release-assets.githubusercontent.com");
}

FileKind fileKind(const QString &fileName, QString *locale) {
    static const QRegularExpression re(QStringLiteral("\\A(midieditor|qtbase)_([A-Za-z0-9_]+)\\.qm\\z"));
    const QRegularExpressionMatch m = re.match(fileName);
    if (!m.hasMatch()) {
        return FileKind::None;
    }
    const QString loc = m.captured(2);
    if (!AppLanguage::isValidLocaleName(loc) || loc == QLatin1String("en")) {
        return FileKind::None;
    }
    if (locale) {
        *locale = loc;
    }
    return m.captured(1) == QLatin1String("midieditor") ? FileKind::Editor : FileKind::Qt;
}

QString editorFileName(const QString &locale) {
    return QStringLiteral("midieditor_") + locale + QStringLiteral(".qm");
}

QString qtFileName(const QString &locale) {
    return QStringLiteral("qtbase_") + locale + QStringLiteral(".qm");
}

bool parse(const QByteArray &json, const QString &appVersion, Manifest *out, QString *error) {
    if (out) {
        *out = Manifest();
    }
    if (!isReleaseVersion(appVersion)) {
        return fail(error, QStringLiteral("%1 is not a release version").arg(appVersion));
    }
    if (json.size() > kMaxManifestBytes) {
        return fail(error, QStringLiteral("the list is larger than %1 KB").arg(kMaxManifestBytes / 1024));
    }
    QJsonParseError parseError;
    const QJsonDocument doc = QJsonDocument::fromJson(json, &parseError);
    if (parseError.error != QJsonParseError::NoError || !doc.isObject()) {
        return fail(error, QStringLiteral("the list is not valid JSON"));
    }
    const QJsonObject root = doc.object();
    qint64 format = 0;
    if (!wholeNumber(root.value(QStringLiteral("format")), 0, 1000, &format) || format != kFormat) {
        return fail(error, QStringLiteral("unknown list format"));
    }
    const QJsonValue version = root.value(QStringLiteral("app_version"));
    if (!version.isString() || version.toString() != appVersion) {
        return fail(error, QStringLiteral("the list is for another version (%1)").arg(version.toString()));
    }
    const QJsonValue languagesValue = root.value(QStringLiteral("languages"));
    if (!languagesValue.isArray()) {
        return fail(error, QStringLiteral("the list has no languages array"));
    }
    const QJsonArray languages = languagesValue.toArray();
    if (languages.size() > kMaxLanguages) {
        return fail(error, QStringLiteral("too many languages"));
    }

    Manifest result;
    result.format = int(format);
    result.appVersion = appVersion;
    QSet<QString> locales;
    for (const QJsonValue &entryValue : languages) {
        if (!entryValue.isObject()) {
            return fail(error, QStringLiteral("a language entry is not an object"));
        }
        const QJsonObject entry = entryValue.toObject();
        Language lang;
        lang.locale = entry.value(QStringLiteral("locale")).toString();
        if (!AppLanguage::isValidLocaleName(lang.locale) || lang.locale == QLatin1String("en")) {
            return fail(error, QStringLiteral("not a locale: \"%1\"").arg(lang.locale.left(40)));
        }
        if (locales.contains(lang.locale)) {
            return fail(error, QStringLiteral("%1 is listed twice").arg(lang.locale));
        }
        locales.insert(lang.locale);

        const QJsonValue nameValue = entry.value(QStringLiteral("name"));
        lang.name = nameValue.toString().trimmed();
        if (!nameValue.isString() || lang.name.isEmpty() || lang.name.size() > kMaxNameLength
            || hasControlCharacter(lang.name)) {
            return fail(error, QStringLiteral("%1: the name is missing or not allowed").arg(lang.locale));
        }
        qint64 translated = 0;
        qint64 total = 0;
        if (!wholeNumber(entry.value(QStringLiteral("translated")), 0, 1000000, &translated)
            || !wholeNumber(entry.value(QStringLiteral("total")), 0, 1000000, &total) || translated > total) {
            return fail(error, QStringLiteral("%1: the text counts are not valid").arg(lang.locale));
        }
        lang.translated = int(translated);
        lang.total = int(total);

        const QJsonValue filesValue = entry.value(QStringLiteral("files"));
        const QJsonArray files = filesValue.toArray();
        if (!filesValue.isArray() || files.isEmpty() || files.size() > 2) {
            return fail(error, QStringLiteral("%1: one or two files expected").arg(lang.locale));
        }
        File editorFile;
        File qtFile;
        bool haveEditor = false;
        bool haveQt = false;
        for (const QJsonValue &fileValue : files) {
            if (!fileValue.isObject()) {
                return fail(error, QStringLiteral("%1: a file entry is not an object").arg(lang.locale));
            }
            const QJsonObject fileObject = fileValue.toObject();
            File file;
            file.name = fileObject.value(QStringLiteral("name")).toString();
            QString fileLocale;
            const FileKind kind = fileKind(file.name, &fileLocale);
            if (kind == FileKind::None || fileLocale != lang.locale) {
                return fail(error, QStringLiteral("%1: file name not allowed: \"%2\"")
                                       .arg(lang.locale, file.name.left(80)));
            }
            if (!wholeNumber(fileObject.value(QStringLiteral("size")), 1, kMaxFileBytes, &file.size)) {
                return fail(error, QStringLiteral("%1: the size is missing or above %2 MB")
                                       .arg(file.name).arg(kMaxFileBytes / (1024 * 1024)));
            }
            const QString sha = fileObject.value(QStringLiteral("sha256")).toString();
            if (!isLowerHexSha256(sha)) {
                return fail(error, QStringLiteral("%1: the SHA-256 is missing or not valid").arg(file.name));
            }
            file.sha256 = sha.toLatin1();
            if (kind == FileKind::Editor) {
                if (haveEditor) {
                    return fail(error, QStringLiteral("%1 is listed twice").arg(file.name));
                }
                haveEditor = true;
                editorFile = file;
            } else {
                if (haveQt) {
                    return fail(error, QStringLiteral("%1 is listed twice").arg(file.name));
                }
                haveQt = true;
                qtFile = file;
            }
        }
        if (!haveEditor) {
            return fail(error, QStringLiteral("%1: %2 is missing").arg(lang.locale, editorFileName(lang.locale)));
        }
        lang.files << editorFile;
        if (haveQt) {
            lang.files << qtFile;
        }
        result.languages << lang;
    }
    std::sort(result.languages.begin(), result.languages.end(),
              [](const Language &a, const Language &b) { return a.locale < b.locale; });
    if (out) {
        *out = result;
    }
    if (error) {
        error->clear();
    }
    return true;
}

QByteArray sha256OfFile(const QString &path, qint64 maxBytes) {
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly) || f.size() > maxBytes) {
        return QByteArray();
    }
    QCryptographicHash hash(QCryptographicHash::Sha256);
    if (!hash.addData(&f)) {
        return QByteArray();
    }
    return hash.result().toHex();
}

bool verifyFile(const QString &path, const File &expected, QString *error) {
    const QFileInfo info(path);
    if (!info.isFile()) {
        return fail(error, QStringLiteral("the file is missing"));
    }
    if (info.size() != expected.size) {
        return fail(error, QStringLiteral("%1 bytes instead of %2").arg(info.size()).arg(expected.size));
    }
    const QByteArray sha = sha256OfFile(path, kMaxFileBytes);
    if (sha.isEmpty()) {
        return fail(error, QStringLiteral("the file cannot be read"));
    }
    if (sha != expected.sha256) {
        return fail(error, QStringLiteral("the SHA-256 does not match"));
    }
    if (error) {
        error->clear();
    }
    return true;
}

QList<InstalledFile> scanInstalled(const QString &dir) {
    QList<InstalledFile> result;
    if (dir.isEmpty()) {
        return result;
    }
    const QDir d(dir);
    if (!d.exists()) {
        return result;
    }
    const QFileInfoList entries = d.entryInfoList(QDir::Files | QDir::NoDotAndDotDot | QDir::NoSymLinks, QDir::Name);
    for (const QFileInfo &info : entries) {
        if (!info.isFile() || info.isSymLink() || fileKind(info.fileName()) == FileKind::None) {
            continue;
        }
        InstalledFile f;
        f.name = info.fileName();
        f.size = info.size();
        f.sha256 = sha256OfFile(info.absoluteFilePath(), kMaxFileBytes);
        result << f;
    }
    return result;
}

State stateOf(const QString &locale, const Language *offered, bool haveManifest,
              const QList<InstalledFile> &installed) {
    if (!findInstalled(installed, editorFileName(locale))) {
        return State::Available;
    }
    if (!haveManifest) {
        return State::Installed;
    }
    if (!offered) {
        return State::InstalledByHand;
    }
    for (const File &f : offered->files) {
        const InstalledFile *have = findInstalled(installed, f.name);
        if (!have || have->size != f.size || have->sha256 != f.sha256) {
            return State::UpdateAvailable;
        }
    }
    return State::Installed;
}

QList<Row> rows(const Manifest *manifest, const QList<InstalledFile> &installed) {
    QStringList locales;
    if (manifest) {
        for (const Language &l : manifest->languages) {
            locales << l.locale;
        }
    }
    for (const InstalledFile &f : installed) {
        QString locale;
        if (fileKind(f.name, &locale) == FileKind::Editor && !locales.contains(locale)) {
            locales << locale;
        }
    }
    locales.sort();

    QList<Row> result;
    for (const QString &locale : locales) {
        const Language *offered = manifest ? manifest->find(locale) : nullptr;
        Row row;
        row.locale = locale;
        row.offered = offered != nullptr;
        row.installed = findInstalled(installed, editorFileName(locale)) != nullptr;
        row.state = stateOf(locale, offered, manifest != nullptr, installed);
        if (offered) {
            row.name = offered->name;
            row.translated = offered->translated;
            row.total = offered->total;
            row.size = offered->totalSize();
        } else {
            for (const QString &name : {editorFileName(locale), qtFileName(locale)}) {
                if (const InstalledFile *f = findInstalled(installed, name)) {
                    row.size += f->size;
                }
            }
        }
        result << row;
    }
    return result;
}

QStringList filesToRemove(const QString &locale, const QList<InstalledFile> &installed) {
    QStringList result;
    if (!AppLanguage::isValidLocaleName(locale) || locale == QLatin1String("en")) {
        return result;
    }
    if (findInstalled(installed, editorFileName(locale))) {
        result << editorFileName(locale);
    }
    if (!findInstalled(installed, qtFileName(locale))) {
        return result;
    }
    bool neededByAVariant = false;
    if (!locale.contains(QLatin1Char('_'))) {
        for (const InstalledFile &f : installed) {
            QString other;
            if (fileKind(f.name, &other) == FileKind::Editor && other != locale
                && other.section(QLatin1Char('_'), 0, 0) == locale
                && !findInstalled(installed, qtFileName(other))) {
                neededByAVariant = true;
                break;
            }
        }
    }
    if (!neededByAVariant) {
        result << qtFileName(locale);
    }
    return result;
}

QString partSuffix() {
    return QStringLiteral(".part");
}

QString oldSuffix() {
    return QStringLiteral(".old");
}

InstallResult installDownloadedFiles(const QString &dir, const QStringList &names) {
    const QDir d(dir);
    InstallResult result;
    QStringList movedAside;  // names whose installed file is now "<name>.old"
    QStringList placed;      // names whose downloaded file is now in place

    // Deletes a file; a read-only one (Windows refuses to delete those) gets
    // its write permission and a second try.
    const auto removeFile = [](const QString &path) {
        if (QFile::remove(path)) {
            return true;
        }
        const QFileInfo info(path);
        if (!info.exists() && !info.isSymLink()) {
            return true;
        }
        if (info.isDir()) {
            return false;
        }
        QFile::setPermissions(path, QFile::permissions(path) | QFileDevice::WriteOwner | QFileDevice::WriteUser);
        return QFile::remove(path);
    };

    // A placed file that cannot be deleted stays, and so does its "<name>.old":
    // nothing is overwritten, and step 1 of the next run finds a complete,
    // checked download next to a stale "<name>.old" - it keeps the download.
    const auto rollBack = [&]() {
        QStringList kept;
        for (const QString &name : std::as_const(placed)) {
            if (!removeFile(d.filePath(name))) {
                kept << name;
            }
        }
        for (const QString &name : std::as_const(movedAside)) {
            if (!kept.contains(name)) {
                QFile::rename(d.filePath(name + oldSuffix()), d.filePath(name));
            }
        }
    };

    // 1. stale "<name>.old" files (an earlier run that stopped, or whose
    //    clean-up failed). Next to an existing "<name>" - the previous file, or
    //    a complete download a failed rollback kept - the "<name>.old" is
    //    deleted. One whose "<name>" is missing is the only copy of the previous
    //    file: it gets its name back instead. When neither works, nothing has
    //    changed and the install fails (step 2 needs the "<name>.old" name
    //    free); the next run tries again, so it works once the obstacle is gone.
    for (const QString &name : names) {
        const QString old = d.filePath(name + oldSuffix());
        const QString target = d.filePath(name);
        if (QFileInfo(old).exists() || QFileInfo(old).isSymLink()) {
            const bool targetThere = QFileInfo(target).exists() || QFileInfo(target).isSymLink();
            const bool cleared = !QFileInfo(old).isDir()
                && (targetThere ? removeFile(old) : QFile::rename(old, target));
            if (!cleared) {
                result.problem = InstallProblem::CannotReplace;
                result.file = name;
                return result;
            }
        }
    }
    // 2. the installed files step aside
    for (const QString &name : names) {
        const QString target = d.filePath(name);
        const QFileInfo info(target);
        if (!info.exists() && !info.isSymLink()) {
            continue;
        }
        if (info.isDir() || !QFile::rename(target, d.filePath(name + oldSuffix()))) {
            rollBack();
            result.problem = InstallProblem::CannotReplace;
            result.file = name;
            return result;
        }
        movedAside << name;
    }
    // 3. the downloaded files take their place
    for (const QString &name : names) {
        if (!QFile::rename(d.filePath(name + partSuffix()), d.filePath(name))) {
            rollBack();
            result.problem = InstallProblem::CannotWrite;
            result.file = name;
            return result;
        }
        placed << name;
    }
    // 4. the previous files are no longer needed. One that cannot be deleted
    //    does not fail the complete install: step 1 of the next run deletes it.
    for (const QString &name : std::as_const(movedAside)) {
        removeFile(d.filePath(name + oldSuffix()));
    }
    return result;
}

} // namespace LanguageManifest
