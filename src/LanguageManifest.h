/*
 * MidiEditor AI
 *
 * LanguageManifest - the languages a release offers for download (Phase 54).
 *
 * The release package is English only. Every other language is a set of
 * release assets: midieditor_<locale>.qm (the editor's texts), optionally
 * qtbase_<locale>.qm (Qt's own texts), described by languages.json, which
 * scripts/build_language_assets.py writes:
 *
 *   {"format": 1, "app_version": "3.1.0",
 *    "languages": [{"locale": "de", "name": "Deutsch", "translated": 3515,
 *                   "total": 3739,
 *                   "files": [{"name": "midieditor_de.qm", "size": 301234,
 *                              "sha256": "<64 lower-case hex digits>"}, ...]}]}
 *
 * This unit holds everything about it that needs neither a window nor the
 * network, so it can be tested: the URLs, which redirects are followed, the
 * strict file names, parsing and validating a manifest, the SHA-256 check and
 * the state of each language against what lies in the languages folder. The
 * download itself is gui/LanguagesDialog.
 *
 * Rules:
 *   - Only https://github.com/happytunesai/MidiEditor_AI/releases/download/
 *     v<this version>/<file> is asked for; a redirect is followed only over
 *     https to github.com or GitHub's asset hosts.
 *   - A manifest is used whole or not at all: one wrong entry refuses it.
 *   - File names: midieditor_<locale>.qm and qtbase_<locale>.qm of the entry's
 *     own locale, nothing else (no path, no other name).
 *   - Caps: 256 KB for the manifest, 8 MB per file (and the size the manifest
 *     names for the file).
 */

#ifndef LANGUAGEMANIFEST_H_
#define LANGUAGEMANIFEST_H_

#include <QByteArray>
#include <QList>
#include <QString>
#include <QStringList>
#include <QUrl>

namespace LanguageManifest {

constexpr int kFormat = 1;
constexpr qint64 kMaxManifestBytes = 256 * 1024;
constexpr qint64 kMaxFileBytes = 8 * 1024 * 1024;
constexpr int kMaxLanguages = 500;
constexpr int kMaxNameLength = 64;

struct File {
    QString name;
    qint64 size = 0;
    QByteArray sha256;  ///< 64 lower-case hex digits
};

struct Language {
    QString locale;
    QString name;       ///< the language's own name ("Deutsch")
    int translated = 0;
    int total = 0;
    QList<File> files;  ///< midieditor_<locale>.qm first, then qtbase_<locale>.qm when offered
    qint64 totalSize() const;
};

struct Manifest {
    int format = 0;
    QString appVersion;
    QList<Language> languages;
    /** The entry for \a locale, or nullptr. */
    const Language *find(const QString &locale) const;
};

// --- versions and URLs -------------------------------------------------------

/** "3.1.0", "1.3.2.1": digits and dots, 2 to 4 parts. "0.0.0-dev" is not. */
bool isReleaseVersion(const QString &version);

/** https://github.com/happytunesai/MidiEditor_AI/releases/download/v<version>/<fileName>;
 *  empty when the version is not a release version or the file name is
 *  neither languages.json nor a language file name. */
QUrl assetUrl(const QString &appVersion, const QString &fileName);

/** assetUrl(appVersion, "languages.json"). */
QUrl manifestUrl(const QString &appVersion);

/** A redirect the download follows: https to github.com or one of GitHub's
 *  release asset hosts (objects.githubusercontent.com,
 *  release-assets.githubusercontent.com), standard port, no user info. */
bool isAllowedRedirect(const QUrl &target);

// --- file names --------------------------------------------------------------

enum class FileKind { None, Editor, Qt };

/** Editor for midieditor_<locale>.qm, Qt for qtbase_<locale>.qm (valid
 *  locale, not "en"), None for anything else; \a locale gets the locale. */
FileKind fileKind(const QString &fileName, QString *locale = nullptr);

QString editorFileName(const QString &locale);
QString qtFileName(const QString &locale);

// --- the manifest ------------------------------------------------------------

/** Parses and validates \a json for the editor version \a appVersion. On any
 *  problem returns false with a short English reason in \a error and leaves
 *  \a out empty. */
bool parse(const QByteArray &json, const QString &appVersion, Manifest *out, QString *error);

// --- files on disk -----------------------------------------------------------

/** SHA-256 of the file as lower-case hex; empty when it cannot be read or is
 *  larger than \a maxBytes. */
QByteArray sha256OfFile(const QString &path, qint64 maxBytes = kMaxFileBytes);

/** True when the file at \a path has exactly the size and SHA-256 \a expected
 *  names; otherwise false with the reason in \a error. */
bool verifyFile(const QString &path, const File &expected, QString *error = nullptr);

struct InstalledFile {
    QString name;
    qint64 size = 0;
    QByteArray sha256;  ///< empty when not readable or above the cap
};

/** The language files directly inside \a dir (regular files with a name
 *  fileKind() accepts; links and everything else are left out), hashed. */
QList<InstalledFile> scanInstalled(const QString &dir);

// --- the state of each language ----------------------------------------------

enum class State {
    Available,        ///< offered, not installed
    Installed,        ///< installed; with a manifest: every file as offered
    UpdateAvailable,  ///< installed, but a file differs from the offered one (or is missing)
    InstalledByHand   ///< installed, not in the manifest
};

struct Row {
    QString locale;
    QString name;        ///< the manifest's name; empty when not offered
    State state = State::Available;
    bool offered = false;
    bool installed = false;
    int translated = -1; ///< -1 when not offered
    int total = -1;
    qint64 size = 0;     ///< offered: the download size; else the installed size
};

/** The state of \a locale: \a offered is its manifest entry (nullptr when not
 *  offered), \a haveManifest whether a manifest was read at all. Without one,
 *  an installed language is Installed. A language counts as installed when
 *  its midieditor_<locale>.qm is there. */
State stateOf(const QString &locale, const Language *offered, bool haveManifest,
              const QList<InstalledFile> &installed);

/** One row per language that is offered or installed, sorted by locale. */
QList<Row> rows(const Manifest *manifest, const QList<InstalledFile> &installed);

/** The files Remove deletes for \a locale: midieditor_<locale>.qm and
 *  qtbase_<locale>.qm. A language-only qtbase file (qtbase_de.qm for "de") is
 *  kept while another installed variant of the language (de_AT) has no Qt
 *  file of its own and falls back to it. Only names present in \a installed. */
QStringList filesToRemove(const QString &locale, const QList<InstalledFile> &installed);

// --- putting downloaded files into place -------------------------------------

/** The suffix of a downloaded file that waits for its check: "<name>.part". */
QString partSuffix();
/** The suffix an installed file carries while it is replaced: "<name>.old". */
QString oldSuffix();

enum class InstallProblem {
    None,
    CannotReplace,  ///< an installed file (or a stale "<name>.old") could not be moved away
    CannotWrite     ///< a downloaded "<name>.part" could not take its place
};

struct InstallResult {
    InstallProblem problem = InstallProblem::None;
    QString file;  ///< the file name the problem is about
    bool ok() const { return problem == InstallProblem::None; }
};

/**
 * Replaces the files \a names in \a dir with the downloaded "<name>.part"
 * files, all or nothing:
 *   1. a stale "<name>.old" (left by an interrupted earlier run) is deleted -
 *      or, when "<name>" is missing, it is the previous file and gets its
 *      name back;
 *   2. every installed "<name>" is renamed to "<name>.old";
 *   3. every "<name>.part" is renamed to "<name>";
 *   4. the "<name>.old" files are deleted; one that cannot be deleted does not
 *      fail the install (step 1 of the next run deletes it).
 * When step 1, 2 or 3 fails, what was done is undone - the files already put
 * into place are deleted and the "<name>.old" files get their names back - so
 * the folder holds the previous files as before; the "<name>.part" files that
 * were not moved stay for the caller to delete. A placed file that cannot be
 * deleted stays together with its "<name>.old" (nothing is overwritten); being
 * a complete, checked download, step 1 of the next run keeps it and deletes
 * the "<name>.old". Every delete clears a read-only state and tries again. A
 * "<name>" that is a folder counts as a file that cannot be replaced.
 */
InstallResult installDownloadedFiles(const QString &dir, const QStringList &names);

} // namespace LanguageManifest

#endif // LANGUAGEMANIFEST_H_
