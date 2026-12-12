#ifndef NATIVEMODELS_H
#define NATIVEMODELS_H

/*
 * MidiCreator (issue #16): the models the native
 * generator can run - the user chooses. Every midi-composer-family export
 * (onnx/model_base.onnx + onnx/model_token.onnx, tokenizer v2) works:
 * - known models on Hugging Face: a built-in starting list plus the repos the
 *   user found with the Hub search or entered; their sizes, licenses and
 *   availability come live from the Hub API (models get renamed, removed,
 *   relicensed); each is downloaded on demand into <data dir>/models/<id>
 *   (NativeModelsDialog);
 * - folders of the user's own (any compatible export, e.g. a quantised copy).
 * In the model lists every installed one is "<name> (native)" - a found repo
 * whose name another model has as well "<name> (<author>) (native)" - or
 * "<folder> (native, own)", and no two have the same name: the lists, the
 * saved choices and the AI tools pick a model by it. Nothing is bundled;
 * nothing is downloaded unasked.
 *
 * Two families generate natively: midi-composer's (NativeBackend) and the
 * Orpheus Music Transformer (orpheus.onnx, an export made for the editor - the
 * OrpheusBackend runs it instead of the Space). A third kind transcribes
 * recordings: MuScriptor (frontend.onnx + decoder.onnx + muscriptor.json, an
 * export made for the editor) - it is listed in the Transcribe tab only. A
 * fourth is its helper: the beat tracker beat-this (beat_frontend.onnx +
 * beat_model.onnx + beat_this.json) finds tempo and bars for a transcription
 * and is in no list at all. A folder's files tell which.
 *
 * The exports made for the editor (Orpheus, MuScriptor, the beat tracker) are
 * in the starting list too: converted copies in the project's own Hugging Face
 * repos, each a fixed list of files. MuScriptor's authors attach conditions of
 * use to their weights - the model manager shows them and asks before that
 * download (CatalogEntry::terms).
 */

#include <QByteArray>
#include <QHash>
#include <QJsonObject>
#include <QList>
#include <QObject>
#include <QString>
#include <QStringList>

#include <atomic>

#include "../UiText.h"

class NativeModels : public QObject {
    Q_OBJECT

public:
    enum class Family { MidiComposer, Orpheus, MuScriptor, BeatThis };
    struct CatalogEntry {
        QString id;           ///< folder name under modelsRoot()
        QString name;         ///< shown name
        QString author;
        QString repo;         ///< Hugging Face model repo
        QString license;      ///< as last known ("none stated" when the repo states none)
        QString description;
        int sizeMB = 0;       ///< both .onnx files, as last known (0 = unknown)
        bool hasConfig = true;  ///< config.json in the repo (fine-tunes may reuse the base's tokenizer)
        bool builtIn = true;  ///< the starting list; else found/entered by the user
        Family family = Family::MidiComposer;
        /// An export made for the editor: exactly these files of the repo, all
        /// into the model's folder. Empty = the midi-composer layout
        /// (onnx/model_base.onnx, onnx/model_token.onnx).
        QStringList files;
        /// Conditions the weights' authors attach to their use, in their words:
        /// shown and to be accepted before the download. Empty = none.
        QString terms;
        QString termsUrl;     ///< where the authors state them
        /// The same model also runs online on a Hugging Face Space, without a
        /// download: which one ("midi-composer", "Orpheus"; empty = only here),
        /// and the name it has in that Space's model list.
        QString space;
        QString spaceModel;
        /// The one to start with for what it does (the model manager marks it).
        bool recommended = false;
    };
    struct Model {
        QString name;         ///< as in the model lists - unique among the installed models
        QString folder;
        QString catalogId;    ///< empty for the user's own
        Family family = Family::MidiComposer;
        /// Another name the model answers to: a found or entered repo's name
        /// with its author ("X (author) (native)"), whether or not the list
        /// needs it to tell two models apart - so a script or a saved choice
        /// that uses it keeps working when the other model goes. Empty for the
        /// starting list and the user's own folders.
        QString alias;
    };
    /** What the Hub says about a repo (GET /api/models/<repo>?blobs=true). */
    struct RepoInfo {
        bool ok = false;          ///< the answer could be read
        QString repo;             ///< its current id (a renamed repo redirects)
        bool compatible = false;  ///< both ONNX files present
        bool hasConfig = false;
        bool gated = false;       ///< needs an access request on Hugging Face
        qint64 onnxBytes = 0;
        QHash<QString, qint64> files;  ///< every file of the repo with its size
        QHash<QString, QByteArray> sha256;   ///< large (LFS) files: their SHA-256, lower-case hex
        QHash<QString, QByteArray> blobIds;  ///< small files: git's blob id (SHA-1), lower-case hex
        QString license;          ///< empty = none stated
        QString lastModified;
    };

    /** The first version's single model name - now the first installed model. */
    static constexpr const char *kLegacyName = "midi-composer (native, on this PC)";

    static NativeModels *instance();

    /** The starting list plus the repos the user added. */
    static QList<CatalogEntry> catalog();
    static bool catalogEntry(const QString &id, CatalogEntry *entry);
    /** An entry for a repo outside the starting list. */
    static CatalogEntry entryForRepo(const QString &repo);
    /** Remembers a found/entered repo (it stays in the list). */
    void addRepo(const QString &repo);
    void removeRepo(const QString &repo);
    static QStringList savedRepos();

    /** <data dir>/models (not created here). */
    static QString modelsRoot();
    static QString folderOf(const CatalogEntry &entry);
    /** "<name> (native)" - the plain form of a catalog model's name. */
    static QString displayName(const CatalogEntry &entry);
    /** "<name> (<author>) (native)". */
    static QString qualifiedName(const CatalogEntry &entry);
    /** The name \a entry has in the model lists among \a catalog: the plain
     *  form, unless it is a found or entered repo whose name another model of
     *  the catalog also has - then the form with its author. The starting
     *  list keeps the plain names, so a fork never takes over the name of the
     *  model it was forked from. */
    static QString listName(const CatalogEntry &entry, const QList<CatalogEntry> &catalog);
    /** The same against catalog(). */
    static QString listName(const CatalogEntry &entry);
    /** Does \a model go by \a name (its list name or its alias)? */
    static bool answersTo(const Model &model, const QString &name);
    /** A model's stable id: its catalog id, or "own:<folder>" for a folder of
     *  the user's own. Names are what the lists show and can change (a second
     *  model of the same name); the id stays. */
    static QString idOf(const Model &model);
    /** The list name of the installed model with id \a id, empty when none. */
    static QString nameForId(const QString &id);
    /** The id of the installed model a list name stands for, empty when none. */
    static QString idForName(const QString &name);
    /** Is \a folder inside \a root (not \a root itself)? Every folder the
     *  model manager writes into or deletes is held to the models folder. */
    static bool isInside(const QString &root, const QString &folder);
    /** The Hugging Face account the editor's own exports are published under. */
    static QString projectAccount();
    /** The repo paths a download of an entry fetches; hasConfig = the repo has
     *  a config.json (midi-composer layout only). */
    static QStringList downloadFiles(const CatalogEntry &entry, bool hasConfig);
    /** Their size as the Hub reports it; 0 when it is not known. */
    static qint64 downloadBytes(const CatalogEntry &entry, const RepoInfo &info);
    /** Does the repo hold what the entry needs (per the Hub's answer)? */
    static bool isAvailable(const CatalogEntry &entry, const RepoInfo &info);
    /** Download URL of a file of \a repo. */
    static QString fileUrl(const QString &repo, const QString &path);
    /** Hub API: a repo's files with sizes, license, gated; a model search. */
    static QString hubModelUrl(const QString &repo);
    static QString hubSearchUrl(const QString &text);

    /** Every usable model: downloaded catalog models, then the user's own.
     *  The folders are looked at once for a burst of questions (this list and
     *  every lookup by name below): the answer is kept until notifyChanged()
     *  and for a moment at most, so a folder removed outside the editor is
     *  still noticed. */
    static QList<Model> installed();
    /** installed() without the transcription models - what composes. */
    static QList<Model> generators();
    /** The installed transcription models (recording -> MIDI). */
    static QList<Model> transcribers();
    /** The folder of the installed beat tracker (tempo and bars for a
     *  transcription), empty when there is none. */
    static QString beatTrackerFolder();
    /** A model that does not compose (a transcriber or the beat tracker)? */
    static bool isHelperName(const QString &model);
    /** True for a native model's name (also the first version's single name). */
    static bool isNativeName(const QString &model);
    /** A model name as shown in a list, its "(native)" / "(native, own)" mark
     *  in the interface language. Display only: the name itself is the key
     *  (stored choices, tool arguments, comparisons) and stays as it is. */
    static QString shownName(const QString &model);
    /** The folder of \a model, empty when it is not installed. */
    static QString folderFor(const QString &model);
    /** A native model of the Orpheus family (installed)? */
    static bool isOrpheusName(const QString &model);
    /** A transcription model (installed)? */
    static bool isTranscriberName(const QString &model);

    static QStringList customFolders();
    /** Adds the user's own folder; returns the reason when it is not usable. */
    QString addCustomFolder(const QString &dir);
    void removeCustomFolder(const QString &dir);
    /** Moves the first version's single setting (Generator/native_model_dir)
     *  into the own folders. The setting stays until its folder could be
     *  looked at: a drive that is not there at this start loses nothing. */
    static void migrateLegacySetting();
    /** Tells the panels that the list changed (download, delete, own folder). */
    void notifyChanged();
    /** Looks whether the installed models differ from what this process last
     *  announced - another editor window may have downloaded, deleted or
     *  added one - and announces it then (changed()). Cheap enough for each
     *  time the editor becomes the active application; looks at most every
     *  few seconds. True when something changed. */
    bool noticeChangesElsewhere();

    /** What the Hub said about a repo, kept for this session so the model
     *  manager does not ask again each time it opens; forgotten after
     *  \a maxAgeMs and when a download of it failed its check (the files may
     *  have changed on the Hub). Lower or upper case of the id do not matter. */
    static void rememberRepoInfo(const QString &repo, const RepoInfo &info);
    static bool cachedRepoInfo(const QString &repo, RepoInfo *info, qint64 maxAgeMs = 15 * 60 * 1000);
    static void forgetRepoInfo(const QString &repo);

    /** The lock file a download into \a folder holds while it runs. */
    static QString downloadLockPath(const QString &folder);
    /** Is something downloading into \a folder right now - another editor
     *  window (or this one)? Its process id in \a pid when known. A lock left
     *  behind by a process that ended does not count (and is removed). */
    static bool isBeingDownloaded(const QString &folder, qint64 *pid = nullptr);

    // ---- pure helpers (unit-tested) ------------------------------------------
    /** Empty when \a dir holds a usable model; else why not. */
    static QString checkFolder(const QString &dir);
    /** Which family the model in \a dir belongs to (orpheus.onnx = Orpheus). */
    static Family familyOf(const QString &dir);
    /** The tokenizer version from \a dir's config.json, empty without one. */
    static QString tokenizerVersion(const QString &dir);
    /** The tokenizer version in a config.json's bytes, empty when none. */
    static QString tokenizerVersionOf(const QByteArray &configJson);
    /** "<folder name> (native, own)", numbered when \a taken has it. */
    static QString ownName(const QString &dir, const QStringList &taken);
    /** The names of the user's own \a folders, in their order: the name stored
     *  for a folder (\a stored, same order, empty = none) when no folder
     *  before it took it, else ownName() against the names before it. Every
     *  saved folder takes its name whether it is there right now or not, so
     *  an unplugged drive does not hand its name to the next folder. */
    static QStringList ownNames(const QStringList &folders, const QStringList &stored);
    static RepoInfo parseRepoInfo(const QJsonObject &json);

    /** One file of a download: where it comes from, where it goes, and what it
     *  must be. It is written to target + ".part" and renamed when the whole
     *  download is complete and checked. */
    struct DownloadFile {
        QString url;
        QString target;
        qint64 bytes = 0;    ///< 0 = not known
        QByteArray sha256;   ///< lower-case hex, empty = not known
        QByteArray gitSha1;  ///< the Hub's blob id of a small file, empty = not known
        bool optional = false;  ///< not needed to run (a license text): one that fails is left out
    };
    /** The files of an entry's download into \a folder, with what the Hub
     *  says about each (sizes, hashes; nothing when \a info is not known). */
    static QList<DownloadFile> downloadPlan(const CatalogEntry &entry, const RepoInfo &info, bool hasConfig,
                                            const QString &folder);
    /** A size or a hash of the file is known: its download can be checked. */
    static bool isCheckable(const DownloadFile &file);
    /** May the entry be downloaded, by the Hub's answer: the answer is there,
     *  the repo is open and holds every file, and each file can be checked
     *  afterwards? Without the answer nothing is fetched - a download nothing
     *  is known about could not be told from a broken one. */
    static bool canDownload(const CatalogEntry &entry, const RepoInfo &info);
    /** The bytes a download of \a plan still has to fetch: what is in the
     *  files' .part already does not have to fit on the disk once more. */
    static qint64 remainingBytes(const QList<DownloadFile> &plan);
    /** Where the download of a file continues, from its .part: -1 = the part
     *  is already complete, 0 = from the start, n = after the first n bytes. */
    static qint64 resumeOffset(qint64 partBytes, qint64 expectedBytes);
    /** What becomes of the body of an answer to a file request. */
    enum class BodyAction {
        Append,   ///< the bytes asked for: they go to the end of the part
        Restart,  ///< the whole file although the rest was asked for: the part starts over
        Drop      ///< not the file (an error page, another range): nothing of it is written
    };
    /** Decides that from the answer's status and Content-Range header.
     *  \a offset is where the request asked to continue (0 = from the start),
     *  \a expectedBytes the file's size when it is known (else 0). Only a 200
     *  and a 206 for exactly the range asked for carry bytes of the file. */
    static BodyAction bodyAction(int httpStatus, qint64 offset, const QByteArray &contentRange, qint64 expectedBytes);
    /** Reads "bytes <first>-<last>/<total>" (the total may be "*", then -1);
     *  false for anything else. */
    static bool parseContentRange(const QByteArray &header, qint64 *first, qint64 *total);
    /** Empty when the file at \a path is what \a file says - its size, then
     *  its SHA-256 or blob id; else why not. The file is read in pieces: when
     *  \a cancel becomes true in between, the check is given up (with a
     *  non-empty text that says so). A clause for the download's message: the
     *  model manager shows it, the log takes its english(). */
    static UiText checkDownloaded(const QString &path, const DownloadFile &file,
                                   const std::atomic_bool *cancel = nullptr);
    /** git's (and the Hub's) blob id of a file's content: SHA-1 of
     *  "blob <size>\0" followed by the content, lower-case hex. */
    static QByteArray gitBlobSha1(const QByteArray &content);
    /** Worth trying again (a dropped connection, a timeout, a busy server) -
     *  not a file that is missing or not allowed. \a networkError is a
     *  QNetworkReply::NetworkError, \a httpStatus 0 when there was none. */
    static bool isRetryable(int networkError, int httpStatus);
    /** The model ids of a search answer (a JSON array of models); an id that
     *  is not "user/name" is left out - it never becomes a folder name. */
    static QStringList parseSearch(const QByteArray &json);
    /** The same answer asked for with the files of each result (full=true):
     *  what the listing says about each - its files (names only, no sizes or
     *  hashes) and whether it is gated. Only good to rule results out; what a
     *  download is held to comes from the repo's own answer. */
    static QList<RepoInfo> parseSearchInfos(const QByteArray &json);
    /** "user/name" with the Hub's allowed characters? */
    static bool isRepoId(const QString &text);

signals:
    void changed();

private:
    explicit NativeModels(QObject *parent = nullptr);
    /** What the installed models are, in a form to compare. */
    static QString signatureOf(const QList<Model> &models);

    QString _announced;        ///< signatureOf() what changed() last told
    qint64 _lastLookMs = -1;   ///< when noticeChangesElsewhere() last looked (ms since the epoch)
};

#endif // NATIVEMODELS_H
