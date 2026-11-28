#ifndef NATIVEMODELSDIALOG_H
#define NATIVEMODELSDIALOG_H

/*
 * MidiCreator (issue #16): the model manager of the
 * native generator. The user picks what runs on their PC: midi-composer-family
 * models on Hugging Face - a starting list, plus whatever the Hub search finds
 * or a repo id they enter (only compatible ones: both ONNX files, tokenizer
 * v2) - downloaded from the authors' repos into <data dir>/models; or a folder
 * of their own. Sizes, licenses and availability come live from the Hub API.
 * The exports made for the editor (Orpheus, MuScriptor, the beat tracker) are
 * in the same list; MuScriptor's conditions of use are confirmed before its
 * download.
 * The runtime the models run on (ONNX Runtime, NativeRuntime) is not shipped
 * with the editor: the row above the list offers it, and a model's download
 * asks for it first when it is missing.
 */

#include "NativeModels.h"
#include "NativeRuntime.h"

#include <QDialog>
#include <QHash>
#include <QPointer>
#include <QSet>
#include <QStringList>

#include <memory>

class QCheckBox;
class QComboBox;
class QFile;
class QLabel;
class QLockFile;
class QTimer;
class QLineEdit;
class QNetworkAccessManager;
class QNetworkReply;
class QProgressBar;
class QPushButton;
class QTreeWidget;

class NativeModelsDialog : public QDialog {
    Q_OBJECT

public:
    /** What the window was opened for: that use's models come first in the
     *  list, and the line above it names the ones to start with. */
    enum class Purpose { Any, Generate, Transcribe };
    explicit NativeModelsDialog(QWidget *parent = nullptr, Purpose purpose = Purpose::Any);
    ~NativeModelsDialog() override;

    void done(int result) override;
    /** A guided first set-up: fetches the runtime when it is missing and then
     *  the models \a ids of the starting list, one after the other, without
     *  the list - the window shows the steps and the progress under \a title
     *  and closes when everything is there. A model's conditions of use are
     *  asked first. False when there is nothing to fetch or the conditions
     *  were not accepted: the window is not to be shown then. */
    bool startSetup(const QStringList &ids, const QString &title);
    /** What such a set-up downloads now, one line per step ("name - what it
     *  is (size)"), and their megabytes together. Empty: nothing is missing. */
    static QStringList setupSteps(const QStringList &ids, int *megabytes = nullptr);

    /** Chooses in a panel's model list (items carry the model's name as their
     *  data) the last model of these families this dialog installed that the
     *  list still has; false when there is nothing to choose. */
    bool chooseInstalled(QComboBox *models, const QList<NativeModels::Family> &families) const;

    /** The "GPU" box next to a model list (MidiCreator, Song Plan): native
     *  models on the graphics card (CUDA) or the processor. Shows the stored
     *  choice; CUDA itself is checked by refreshDeviceBox() - call it when the
     *  panel is shown (not at start-up: the check loads the CUDA runtime). The
     *  boxes of both panels follow each other (NativeModels::changed). */
    static QCheckBox *deviceBox(QWidget *parent);
    static void refreshDeviceBox(QCheckBox *box, bool recheck = false);

private:
    struct Row {
        bool own = false;
        NativeModels::CatalogEntry entry;  ///< catalog/found rows
        QString folder;
        bool found = false;                ///< a search result, not yet in the list
    };

    void refresh();
    /** refresh() a moment later: the answers that arrive together rebuild the
     *  list once, and the view does not jump while the user scrolls. */
    void scheduleRefresh();
    /** The Refresh button: asks Hugging Face again about the rows it could not
     *  reach (or that it said were gone). */
    void askAgain();
    void updateButtons();
    const Row *currentRow() const;
    QString statusOf(const Row &row) const;
    void fetchInfo(const QString &repo);
    void search();
    void checkCandidate(const QString &repo, bool entered);
    /** A check of a search result or an entered id is done: the last one
     *  sums the search up. */
    void finishCandidate();
    /** Takes the download lock of \a folder for this window; false (and says
     *  so) when another window downloads into it. */
    bool takeLock(const QString &folder);
    void releaseLock();
    /** Removes a catalog row's folder that holds no usable model (a broken-off
     *  download, an unusable export), after asking. */
    void deletePartial(const NativeModels::CatalogEntry &entry);
    /** Something is running that may read a model's files (a generation, a
     *  transcription): nothing is deleted meanwhile. Says so when true. */
    bool modelsInUse(const QString &title);
    void download();
    /** Starts fetching a model's files (after the questions download() asks),
     *  by what the Hub says about them at that moment. */
    void startDownload(const NativeModels::CatalogEntry &entry, bool found);
    /** Is there room for what \a plan still has to fetch? Says so when not. */
    bool enoughSpace(const QString &folder, const QList<NativeModels::DownloadFile> &plan);
    /** The runtime row: what is installed, and what can be downloaded. */
    void updateRuntimeRow();
    /** Fetches the runtime's processor or graphics card package. */
    void downloadRuntime(NativeRuntime::Kind kind);
    /** Where the files of the running download go. */
    QString downloadFolder() const;
    /** The authors' conditions of use of a model that has some: shown, and
     *  true only when the user ticked that they accept them. Asked before
     *  every download of it; nothing is stored. */
    bool confirmTerms(const NativeModels::CatalogEntry &entry);
    /** Where an installed model shows up ("... in the Transcribe tab"). */
    static QString whereUsed(const NativeModels::CatalogEntry &entry);
    /** What a model of \a family is for, as the "For" column says it. */
    static QString useOf(NativeModels::Family family);
    /** The place of \a family in the list: the models the window was opened
     *  for first, and among those that compose the editor's own exports. */
    int rankOf(NativeModels::Family family) const;
    Purpose _purpose = Purpose::Any;

    // ---- the guided set-up (startSetup()) -----------------------------------
    /** The next step: the runtime, then the first model that is not there yet. */
    void advanceSetup();
    /** Ends the guided set-up and shows the whole window, with \a why. */
    void failSetup(const QString &why = QString());
    /** Only the steps and the progress (true), or the whole window. */
    void setCompact(bool compact);
    void updateSetupSteps();
    QWidget *_browseTop = nullptr;     ///< everything above the progress bar
    QWidget *_browseBottom = nullptr;  ///< the button rows
    QWidget *_setupPanel = nullptr;
    QWidget *_setupBottom = nullptr;
    QLabel *_setupHeadline = nullptr;
    QLabel *_setupSteps = nullptr;
    bool _setupMode = false;
    bool _setupCompact = false;
    bool _setupRuntime = false;       ///< the runtime is one of the steps
    bool _setupRuntimeAsked = false;
    QString _setupTitle;
    QStringList _setupAll;            ///< the models of the set-up, in order
    QStringList _setupLeft;           ///< those still to fetch
    QSet<QString> _setupTried;
    void downloadNext();
    /** Takes what the answer to the current file's request has brought so
     *  far: the file's own bytes go into the part, anything else (an error
     *  page, another range) is read and thrown away. \a expectedBytes is the
     *  file's size when it is known. False when the part could not be
     *  written. */
    bool takeBody(QNetworkReply *reply, qint64 expectedBytes);
    /** Every file is there: checks them (size, hash) in a worker thread. A
     *  file that fails loses its part; the files that pass keep theirs. */
    void checkDownload();
    /** The end of a download. \a keepParts: a download that broke off keeps
     *  what arrived, so the next Download continues there. */
    void finishDownload(const QString &error, bool keepParts = false);
    /** Fetches the files of \a plan into place (the shared part of a model's
     *  and the runtime's download). */
    void beginFiles(const QList<NativeModels::DownloadFile> &plan, const QString &status);
    /** The Cancel button: ends the download and removes what arrived. */
    void cancelDownload();
    /** Ends the running download on the user's word; \a keepParts as in
     *  finishDownload() (closing the window keeps, Cancel removes). */
    void endDownload(bool keepParts);
    void deleteModel();
    void addFolder();
    void removeFromList();
    void openPage();
    void openFolder();
    bool downloading() const;
    QNetworkReply *get(const QString &url);

    QList<Row> _rows;
    QTreeWidget *_list = nullptr;
    QLabel *_details = nullptr;
    QLabel *_runtimeLabel = nullptr;
    QPushButton *_runtimeButton = nullptr;     ///< the processor package
    QPushButton *_runtimeGpuButton = nullptr;  ///< the graphics card package
    QLineEdit *_search = nullptr;
    QPushButton *_searchButton = nullptr;
    QPushButton *_refreshButton = nullptr;
    QTimer *_refreshTimer = nullptr;
    QProgressBar *_progress = nullptr;
    QLabel *_status = nullptr;
    QPushButton *_downloadButton = nullptr;
    QPushButton *_cancelButton = nullptr;
    QPushButton *_deleteButton = nullptr;
    QPushButton *_addButton = nullptr;
    QPushButton *_removeButton = nullptr;
    QPushButton *_pageButton = nullptr;
    QPushButton *_folderButton = nullptr;

    QNetworkAccessManager *_network = nullptr;
    /// what the Hub said, by lower-case repo id; a missing key = not asked yet
    QHash<QString, NativeModels::RepoInfo> _info;
    QHash<QString, QString> _infoError;      ///< gone from the Hub, or an answer that cannot be read
    QHash<QString, QString> _infoTransient;  ///< the Hub could not be reached: asked again later / on Refresh
    QHash<QString, int> _transientTries;     ///< automatic second asks per repo
    QSet<QString> _asking;
    QStringList _found;                  ///< compatible search results this session
    QString _selectRepo;                 ///< select this repo's row at the next refresh
    int _searchPending = 0;
    // the search or entered id being checked: what its checks found
    bool _searchEntered = false;  ///< an entered repo id, not a search
    int _searchAccepted = 0;      ///< compatible results of this search
    int _searchUnchecked = 0;     ///< results whose check could not reach the Hub
    int _searchGated = 0;         ///< compatible results left out because they are gated
    QString _searchProblem;       ///< the error of the last unchecked one

    struct Installed {
        QString name;
        NativeModels::Family family;
    };
    QList<Installed> _installed;  ///< what this dialog installed, in order
    void noteInstalled(const QString &folder);

    NativeModels::CatalogEntry _downloading;  ///< empty id = none
    NativeRuntime::Package _runtime;          ///< valid while the runtime is what is being downloaded
    NativeModels::CatalogEntry _afterRuntime; ///< the model to fetch once the runtime is there
    bool _afterRuntimeFound = false;
    QList<NativeModels::DownloadFile> _queue;    ///< still to fetch; the first one is being fetched
    QList<NativeModels::DownloadFile> _fetched;  ///< complete .part files of this download
    QStringList _leftOut;                        ///< optional files of this download that failed
    bool dropOptional(const QString &why);
    QPointer<QNetworkReply> _reply;
    /// Held while this window downloads into a folder: another editor window
    /// of the same installation sees it and does not write into the same files.
    /// The check of a complete download holds it too: the lock goes when the
    /// last of the two lets go (a check that is still reading or removing parts
    /// keeps a new download out of the folder until it is done).
    std::shared_ptr<QLockFile> _lock;
    /// What the check of a complete download shares with its thread. The
    /// thread knows nothing else of the dialog, which may close meanwhile.
    struct CheckState;
    std::shared_ptr<CheckState> _check;  ///< set while a check runs
    QFile *_file = nullptr;
    qint64 _bytesBefore = 0;      ///< bytes of the files before the current one
    qint64 _fileOffset = 0;       ///< bytes of the current file that were there before this request
    qint64 _bytesTotal = 0;
    bool _writeFailed = false;
    bool _answerChecked = false;  ///< the answer to the current request was looked at
    NativeModels::BodyAction _bodyAction = NativeModels::BodyAction::Drop;  ///< what becomes of its body
    bool _userCancelled = false;
    bool _keepOnStop = false;     ///< the user's stop keeps what arrived (closing the window)
    int _retries = 0;             ///< attempts at the current file after a dropped connection
    int _serial = 0;              ///< one per download: late callbacks of an earlier one are ignored
    static constexpr int kMaxRetries = 4;
};

#endif // NATIVEMODELSDIALOG_H
