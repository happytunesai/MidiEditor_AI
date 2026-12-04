#include "NativeModelsDialog.h"

#include "GeneratorLog.h"
#include "GeneratorService.h"
#include "NativeDevice.h"
#include "TranscribeService.h"

#include "../AppPaths.h"

#include <QCheckBox>
#include <QComboBox>
#include <QDateTime>
#include <QDesktopServices>
#include <QGroupBox>
#include <QDialogButtonBox>
#include <QDir>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QLineEdit>
#include <QLocale>
#include <QLockFile>
#include <QMessageBox>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QProgressBar>
#include <QPushButton>
#include <QSettings>
#include <QStorageInfo>
#include <QThread>
#include <QTimer>
#include <QTextBrowser>
#include <QTreeWidget>
#include <QUrl>
#include <QVBoxLayout>

#include <algorithm>
#include <atomic>
#include <memory>

namespace {

// shown text: units and number format of the interface language
QString sizeText(qint64 megabytes) {
    if (megabytes <= 0) return QStringLiteral("?");
    return QLocale().formattedDataSize(megabytes << 20, megabytes >= 1024 ? 1 : 0, QLocale::DataSizeTraditionalFormat);
}

qint64 onnxMegabytes(const QString &folder) {
    qint64 bytes = 0;
    // *.data: the weights of a graph that keeps them in a file of their own (decoder.onnx.data)
    for (const QFileInfo &f : QDir(folder).entryInfoList({QStringLiteral("*.onnx"), QStringLiteral("*.data")}, QDir::Files)) {
        bytes += f.size();
    }
    return bytes / (1024 * 1024);
}

/** Everything in a model's folder, in MB: what deleting a broken-off download frees. */
qint64 folderMegabytes(const QString &folder) {
    qint64 bytes = 0;
    for (const QFileInfo &f : QDir(folder).entryInfoList(QDir::Files | QDir::Hidden | QDir::System)) bytes += f.size();
    return bytes / (1024 * 1024);
}

/** A folder with files in it (a lock file alone does not count). */
bool holdsFiles(const QString &folder) {
    const QStringList files = QDir(folder).entryList(QDir::Files | QDir::Hidden | QDir::System);
    for (const QString &f : files)
        if (f != QLatin1String(".download.lock")) return true;
    return false;
}

constexpr int kMaxCandidates = 30;  // search results checked per search
constexpr int kAutoAsks = 2;        // automatic second asks after the Hub could not be reached

} // namespace

struct NativeModelsDialog::CheckState {
    std::atomic_bool cancel{false};          ///< set by the dialog: stop at the next piece
    std::atomic_bool removeParts{false};     ///< with cancel: the thread removes the parts it was given
    QList<NativeModels::DownloadFile> bad;   ///< the files that are not what they should be
    QList<UiText> reasons;                   ///< why, one per bad file (shown on the window's thread)
};

namespace {
// the columns of the list
enum Column { ColModel, ColFor, ColAuthor, ColSize, ColLicense, ColSpace, ColStatus, ColCount };
} // namespace

NativeModelsDialog::NativeModelsDialog(QWidget *parent, Purpose purpose) : QDialog(parent), _purpose(purpose) {
    setWindowTitle(tr("Native models"));
    resize(1120, 780);
    _network = new QNetworkAccessManager(this);

    auto *outer = new QVBoxLayout(this);
    _setupPanel = new QWidget(this);
    {
        auto *sl = new QVBoxLayout(_setupPanel);
        sl->setContentsMargins(0, 0, 0, 0);
        _setupHeadline = new QLabel(_setupPanel);
        QFont big = _setupHeadline->font();
        big.setBold(true);
        big.setPointSizeF(big.pointSizeF() * 1.25);
        _setupHeadline->setFont(big);
        sl->addWidget(_setupHeadline);
        _setupSteps = new QLabel(_setupPanel);
        _setupSteps->setTextFormat(Qt::RichText);
        _setupSteps->setWordWrap(true);
        sl->addWidget(_setupSteps);
        auto *where = new QLabel(tr("Downloaded once from Hugging Face into %1. After that everything runs on "
                                    "this PC.")
                                     .arg(QDir::toNativeSeparators(AppPaths::dataDir())),
                                 _setupPanel);
        where->setWordWrap(true);
        sl->addWidget(where);
        sl->addStretch();
    }
    _setupPanel->setVisible(false);
    outer->addWidget(_setupPanel);
    _browseTop = new QWidget(this);
    auto *layout = new QVBoxLayout(_browseTop);
    layout->setContentsMargins(0, 0, 0, 0);
    outer->addWidget(_browseTop, 1);
    auto *intro = new QLabel(
        tr("Models that run inside the editor, on this PC (processor or graphics card) - no Python, no server, "
           "no quota, nothing leaves the PC. You choose which: they come from their authors' Hugging Face pages "
           "into %1, nothing is downloaded unasked. Sizes, licenses and availability are read live from "
           "Hugging Face. Any midi-composer ONNX export works: search for more, enter a repo id, or add "
           "a folder of your own.")
            .arg(QDir::toNativeSeparators(NativeModels::modelsRoot())),
        this);
    intro->setWordWrap(true);
    intro->setTextInteractionFlags(Qt::TextSelectableByMouse);
    layout->addWidget(intro);
    // Which of them to take: the list holds models for different things, and
    // a new user cannot tell from their names what the tab they came from needs.
    auto *startBox = new QGroupBox(tr("Where to start"), this);
    auto *startLayout = new QVBoxLayout(startBox);
    auto *guide = new QLabel(
        purpose == Purpose::Transcribe
            ? tr("For the Transcribe tab: \"MuScriptor medium\" turns a recording into MIDI (small is the "
                 "lighter one, for a slower PC), and \"Beat This!\" adds tempo, bars and time signature. The other "
                 "models compose - they are for MidiCreator and Song Plan.")
        : purpose == Purpose::Generate
            ? tr("For MidiCreator and Song Plan, to start with: \"midi-composer tv2o-medium\" composes and "
                 "continues in both, and \"Orpheus medium\" adds its own continuations and re-pitching (in Song "
                 "Plan it works together with a midi-composer model). MuScriptor and Beat This! are for the "
                 "Transcribe tab.")
            : tr("The column \"For\" says what a model is used for, and \"recommended\" marks the ones to start "
                 "with: \"Orpheus medium\" and \"midi-composer tv2o-medium\" for MidiCreator and Song Plan, "
                 "\"MuScriptor medium\" and \"Beat This!\" for the Transcribe tab."),
        startBox);
    guide->setWordWrap(true);
    QFont guideFont = guide->font();
    guideFont.setBold(true);
    guide->setFont(guideFont);
    startLayout->addWidget(guide);
    // The models on the project's own Hugging Face account: other authors'
    // models converted for the editor - named here, so that it is clear which
    // downloads come from there and which from their authors' pages.
    QStringList own;
    for (const NativeModels::CatalogEntry &e : NativeModels::catalog()) {
        if (e.repo.startsWith(NativeModels::projectAccount() + QLatin1Char('/'), Qt::CaseInsensitive)) {
            own << e.name.toHtmlEscaped();
        }
    }
    auto *hosted = new QLabel(
        tr("On the project's Hugging Face account <a href=\"https://huggingface.co/%1\">huggingface.co/%1</a>, "
           "converted for the editor: %2. The midi-composer models come from their authors' own pages.")
            .arg(NativeModels::projectAccount(), own.join(QStringLiteral(", "))),
        startBox);
    hosted->setTextFormat(Qt::RichText);
    hosted->setWordWrap(true);
    hosted->setOpenExternalLinks(true);
    startLayout->addWidget(hosted);
    layout->addWidget(startBox);

    auto *runtimeRow = new QHBoxLayout();
    _runtimeLabel = new QLabel(this);
    _runtimeLabel->setWordWrap(true);
    _runtimeButton = new QPushButton(this);
    _runtimeGpuButton = new QPushButton(this);
    _runtimeGpuButton->setToolTip(tr("For an NVIDIA graphics card: the runtime's GPU build with its CUDA provider. The "
                                     "card also needs a current driver, the CUDA Toolkit 12.x and cuDNN 9 - Settings > "
                                     "MIDI Models > Device says what is missing."));
    runtimeRow->addWidget(_runtimeLabel, 1);
    runtimeRow->addWidget(_runtimeButton);
    runtimeRow->addWidget(_runtimeGpuButton);
    layout->addLayout(runtimeRow);
    connect(_runtimeButton, &QPushButton::clicked, this, [this]() { downloadRuntime(NativeRuntime::Kind::Cpu); });
    connect(_runtimeGpuButton, &QPushButton::clicked, this, [this]() { downloadRuntime(NativeRuntime::Kind::Gpu); });

    auto *searchRow = new QHBoxLayout();
    _search = new QLineEdit(this);
    _search->setPlaceholderText(tr("Search Hugging Face (e.g. midi-model) or enter a repo id (user/name)"));
    _search->setText(QStringLiteral("midi-model"));
    _searchButton = new QPushButton(tr("Search"), this);
    _refreshButton = new QPushButton(tr("Refresh"), this);
    _refreshButton->setToolTip(tr("Asks Hugging Face again about the models it could not reach"));
    searchRow->addWidget(_search, 1);
    searchRow->addWidget(_searchButton);
    searchRow->addWidget(_refreshButton);
    layout->addLayout(searchRow);
    _refreshTimer = new QTimer(this);
    _refreshTimer->setSingleShot(true);
    _refreshTimer->setInterval(60);
    connect(_refreshTimer, &QTimer::timeout, this, &NativeModelsDialog::refresh);
    connect(_refreshButton, &QPushButton::clicked, this, &NativeModelsDialog::askAgain);

    _list = new QTreeWidget(this);
    _list->setColumnCount(ColCount);
    _list->setHeaderLabels({tr("Model"), tr("For"), tr("Author"), tr("Size"), tr("License"), tr("Also as Space"),
                            tr("Status")});
    _list->headerItem()->setToolTip(ColFor, tr("What the model is used for - the tab that lists it once it is "
                                               "downloaded. \"recommended\" marks the one to start with."));
    _list->headerItem()->setToolTip(ColSpace, tr("Every model in this list runs on this PC once it is downloaded. Some "
                                          "also run online on a Hugging Face Space - without a download, but the "
                                          "bars of the prompt are sent there and the Space's GPU quota applies."));
    _list->setRootIsDecorated(false);
    _list->setUniformRowHeights(true);
    // the texts above it take what they need: the list keeps room for some rows
    _list->setMinimumHeight(240);
    _list->header()->setStretchLastSection(true);
    layout->addWidget(_list, 1);

    _details = new QLabel(this);
    _details->setWordWrap(true);
    _details->setTextInteractionFlags(Qt::TextSelectableByMouse);
    layout->addWidget(_details);

    _progress = new QProgressBar(this);
    _progress->setRange(0, 1000);
    _progress->setTextVisible(false);
    _progress->setVisible(false);
    outer->addWidget(_progress);
    _status = new QLabel(this);
    _status->setWordWrap(true);
    outer->addWidget(_status);
    _browseBottom = new QWidget(this);
    auto *bottom = new QVBoxLayout(_browseBottom);
    bottom->setContentsMargins(0, 0, 0, 0);
    outer->addWidget(_browseBottom);
    _setupBottom = new QWidget(this);
    {
        auto *sb = new QHBoxLayout(_setupBottom);
        sb->setContentsMargins(0, 0, 0, 0);
        auto *more = new QLabel(QStringLiteral("<a href=\"https://midieditor-ai.de/native-models.html\">%1</a>")
                                    .arg(tr("More information").toHtmlEscaped()),
                                _setupBottom);
        more->setTextFormat(Qt::RichText);
        more->setOpenExternalLinks(true);
        auto *all = new QPushButton(tr("All models..."), _setupBottom);
        all->setToolTip(tr("Shows the whole model manager - the downloads go on"));
        auto *stop = new QPushButton(tr("Cancel"), _setupBottom);
        sb->addWidget(more);
        sb->addStretch();
        sb->addWidget(all);
        sb->addWidget(stop);
        connect(all, &QPushButton::clicked, this, [this]() { setCompact(false); });
        connect(stop, &QPushButton::clicked, this, &QDialog::reject);  // done() asks while a download runs
    }
    _setupBottom->setVisible(false);
    outer->addWidget(_setupBottom);

    auto *row1 = new QHBoxLayout();
    _downloadButton = new QPushButton(tr("Download"), this);
    _cancelButton = new QPushButton(tr("Cancel download"), this);
    _deleteButton = new QPushButton(tr("Delete"), this);
    _pageButton = new QPushButton(tr("Hugging Face page"), this);
    row1->addWidget(_downloadButton);
    row1->addWidget(_cancelButton);
    row1->addWidget(_deleteButton);
    row1->addWidget(_pageButton);
    row1->addStretch();
    bottom->addLayout(row1);
    auto *row2 = new QHBoxLayout();
    _addButton = new QPushButton(tr("Add folder..."), this);
    _addButton->setToolTip(tr("A folder of an ONNX model export: midi-composer (model_base.onnx, model_token.onnx, "
                              "config.json - e.g. a smaller quantised copy), Orpheus (orpheus.onnx), MuScriptor "
                              "(frontend.onnx, decoder.onnx, muscriptor.json) or the beat tracker Beat This! "
                              "(beat_frontend.onnx, beat_model.onnx, beat_this.json)"));
    _removeButton = new QPushButton(tr("Remove from list"), this);
    _removeButton->setToolTip(tr("Your own folder or a model you added - files on disk stay (a partial download "
                                 "is offered for deletion)"));
    _folderButton = new QPushButton(tr("Open folder"), this);
    auto *close = new QPushButton(tr("Close"), this);
    row2->addWidget(_addButton);
    row2->addWidget(_removeButton);
    row2->addWidget(_folderButton);
    row2->addStretch();
    row2->addWidget(close);
    bottom->addLayout(row2);

    connect(_list, &QTreeWidget::currentItemChanged, this, [this]() { updateButtons(); });
    connect(_searchButton, &QPushButton::clicked, this, &NativeModelsDialog::search);
    connect(_search, &QLineEdit::returnPressed, this, &NativeModelsDialog::search);
    connect(_downloadButton, &QPushButton::clicked, this, &NativeModelsDialog::download);
    connect(_cancelButton, &QPushButton::clicked, this, &NativeModelsDialog::cancelDownload);
    connect(_deleteButton, &QPushButton::clicked, this, &NativeModelsDialog::deleteModel);
    connect(_pageButton, &QPushButton::clicked, this, &NativeModelsDialog::openPage);
    connect(_addButton, &QPushButton::clicked, this, &NativeModelsDialog::addFolder);
    connect(_removeButton, &QPushButton::clicked, this, &NativeModelsDialog::removeFromList);
    connect(_folderButton, &QPushButton::clicked, this, &NativeModelsDialog::openFolder);
    connect(close, &QPushButton::clicked, this, &QDialog::accept);

    refresh();
}

NativeModelsDialog::~NativeModelsDialog() {
    if (_reply) {
        disconnect(_reply, nullptr, this, nullptr);
        _reply->abort();
    }
    // what arrived stays as .part: the next Download continues there (Cancel download removes it)
    if (_file) _file->close();
    // a running check is told to stop and left alone: its thread holds nothing of this window,
    // so nothing here waits for a large file to be read to its end
    if (_check) _check->cancel.store(true);
}

void NativeModelsDialog::done(int result) {
    if (downloading() && _userCancelled && !_keepOnStop) {
        // Cancel download is already under way (its check is stopping): closing completes that
        // cancel instead of turning it into a keep. The check thread removes the parts it may still
        // hold open; the window removes the rest.
        if (_check) _check->removeParts.store(true);
        if (_file) _file->close();   // an open part could not be removed
        finishDownload(tr("cancelled"), false);
    } else if (downloading()) {
        if (QMessageBox::question(this, tr("Download running"),
                                  tr("Stop the download? What has arrived stays - the next Download continues there."))
            != QMessageBox::Yes) {
            return;
        }
        endDownload(true);   // closing is not Cancel download: nothing that arrived is thrown away
    }
    // This window lists what is on the disk now, also what another editor window installed or
    // deleted meanwhile: the panels' lists follow it when it closes.
    NativeModels::instance()->noticeChangesElsewhere();
    QDialog::done(result);
}

void NativeModelsDialog::noteInstalled(const QString &folder) {
    const QString wanted = QDir::cleanPath(QDir(folder).absolutePath());
    for (const NativeModels::Model &m : NativeModels::installed()) {
        if (QDir::cleanPath(QDir(m.folder).absolutePath()).compare(wanted, Qt::CaseInsensitive) == 0) {
            _installed << Installed{m.name, m.family};
            return;
        }
    }
}

bool NativeModelsDialog::chooseInstalled(QComboBox *models, const QList<NativeModels::Family> &families) const {
    if (!models) return false;
    // the last one that is still there (one may have been deleted again in the same visit)
    for (int i = int(_installed.size()) - 1; i >= 0; --i) {
        if (!families.contains(_installed[i].family)) continue;
        const int at = models->findData(_installed[i].name);
        if (at < 0) continue;
        models->setCurrentIndex(at);
        return true;
    }
    return false;
}

bool NativeModelsDialog::downloading() const {
    return !_downloading.id.isEmpty();
}

QNetworkReply *NativeModelsDialog::get(const QString &url) {
    QNetworkRequest request{QUrl(url)};
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::NoLessSafeRedirectPolicy);
    request.setHeader(QNetworkRequest::UserAgentHeader, QStringLiteral("MidiEditor AI"));
    request.setTransferTimeout(30000);
    return _network->get(request);
}

const NativeModelsDialog::Row *NativeModelsDialog::currentRow() const {
    const int i = _list->indexOfTopLevelItem(_list->currentItem());
    return i >= 0 && i < _rows.size() ? &_rows[i] : nullptr;
}

QString NativeModelsDialog::statusOf(const Row &row) const {
    if (row.own) {
        const QString why = NativeModels::checkFolder(row.folder);
        return why.isEmpty() ? tr("installed") : tr("not usable: %1").arg(why);
    }
    const QString key = row.entry.repo.toLower();
    if (_downloading.id == row.entry.id) return tr("downloading...");
    if (NativeModels::isBeingDownloaded(row.folder)) return tr("being downloaded in another window");
    const bool installed = NativeModels::checkFolder(row.folder).isEmpty();
    if (_infoError.contains(key)) {
        return installed ? tr("installed (no longer on Hugging Face)") : _infoError.value(key);
    }
    if (_infoTransient.contains(key)) {
        // a connection problem says nothing about the model: it is asked about again
        return installed ? tr("installed (Hugging Face not reachable)")
                         : tr("Hugging Face not reachable (%1) - Refresh asks again").arg(_infoTransient.value(key));
    }
    if (installed) return tr("installed");
    if (!_info.contains(key)) return tr("checking...");
    const NativeModels::RepoInfo &info = _info[key];
    // the downloads carry no Hugging Face account, so being granted access changes nothing here
    if (info.gated) return tr("gated - needs a Hugging Face account, which downloads here do not use");
    if (!NativeModels::isAvailable(row.entry, info)) {
        return row.entry.files.isEmpty() ? tr("no ONNX export") : tr("not complete on Hugging Face");
    }
    if (!NativeModels::canDownload(row.entry, info)) return tr("Hugging Face names no size for its files");
    if (!QDir(row.folder).entryList({QStringLiteral("*.part")}, QDir::Files).isEmpty()) {
        return tr("partly downloaded - Download continues");
    }
    return row.found ? tr("found - Download adds it") : tr("available");
}

void NativeModelsDialog::refresh() {
    const Row *current = currentRow();
    const QString keep = current ? (current->own ? current->folder : current->entry.id) : QString();
    _list->clear();
    _rows.clear();
    QList<NativeModels::CatalogEntry> entries = NativeModels::catalog();
    for (const QString &repo : _found) {
        bool known = false;
        for (const auto &e : entries) known = known || e.repo.compare(repo, Qt::CaseInsensitive) == 0;
        if (!known) {
            Row row;
            row.entry = NativeModels::entryForRepo(repo);
            row.folder = NativeModels::folderOf(row.entry);
            row.found = true;
            _rows << row;
        }
    }
    QList<Row> listed;
    for (const auto &e : entries) {
        Row row;
        row.entry = e;
        row.folder = NativeModels::folderOf(e);
        listed << row;
    }
    // what the window was opened for comes first (the order inside a family stays)
    std::stable_sort(listed.begin(), listed.end(), [this](const Row &a, const Row &b) {
        const int ra = rankOf(a.entry.family), rb = rankOf(b.entry.family);
        // inside a kind: the one to start with first
        return ra != rb ? ra < rb : a.entry.recommended && !b.entry.recommended;
    });
    _rows = listed + _rows;
    const QList<NativeModels::Model> installedModels = NativeModels::installed();
    for (const QString &folder : NativeModels::customFolders()) {
        Row row;
        row.own = true;
        row.folder = folder;
        _rows << row;
    }
    for (const Row &row : _rows) {
        auto *item = new QTreeWidgetItem(_list);
        if (row.own) {
            item->setText(ColModel, QFileInfo(QDir::cleanPath(row.folder)).fileName());
            item->setText(ColFor, QStringLiteral("-"));
            for (const NativeModels::Model &m : installedModels) {
                // (a folder that holds a usable model: its files say which kind)
                if (m.catalogId.isEmpty() && QDir::cleanPath(m.folder) == QDir::cleanPath(row.folder)) {
                    item->setText(ColFor, useOf(m.family));
                }
            }
            item->setText(ColAuthor, tr("your folder"));
            item->setText(ColSize, sizeText(onnxMegabytes(row.folder)));
            item->setText(ColLicense, QStringLiteral("-"));
            item->setText(ColSpace, QStringLiteral("-"));
            item->setToolTip(ColModel, QDir::toNativeSeparators(row.folder));
        } else {
            const QString key = row.entry.repo.toLower();
            if (!_info.contains(key) && !_infoError.contains(key) && !_infoTransient.contains(key)) {
                // asked in an earlier opening of this window: the answer is good for a while
                NativeModels::RepoInfo cached;
                if (NativeModels::cachedRepoInfo(row.entry.repo, &cached)) _info.insert(key, cached);
            }
            const bool known = _info.contains(key);
            const NativeModels::RepoInfo info = _info.value(key);
            item->setText(ColModel, row.entry.name);
            item->setText(ColFor, row.entry.recommended ? tr("%1 - recommended").arg(useOf(row.entry.family))
                                                        : useOf(row.entry.family));
            if (row.entry.recommended) {
                QFont bold = item->font(ColModel);
                bold.setBold(true);
                item->setFont(ColModel, bold);
                item->setFont(ColFor, bold);
                item->setToolTip(ColFor, tr("The one to start with for this use."));
            }
            item->setText(ColAuthor, row.entry.author);
            item->setToolTip(ColAuthor, tr("Downloaded from huggingface.co/%1").arg(row.entry.repo));
            const qint64 bytes = NativeModels::downloadBytes(row.entry, info);
            item->setText(ColSize, sizeText(known && bytes > 0 ? bytes >> 20 : row.entry.sizeMB));
            item->setText(ColLicense,
                          known ? (info.license.isEmpty() ? tr("none stated") : info.license) : row.entry.license);
            item->setToolTip(ColModel, row.entry.description);
            if (row.entry.space.isEmpty()) {
                item->setText(ColSpace, QStringLiteral("-"));
                item->setToolTip(ColSpace, tr("Only on this PC - no Space runs this model."));
            } else {
                item->setText(ColSpace, tr("%1 Space").arg(row.entry.space));
                item->setToolTip(ColSpace, tr("Also runs online on the %1 Space as \"%2\" - choose it in the model "
                                       "list without downloading.").arg(row.entry.space, row.entry.spaceModel));
            }
            if (!known && !_infoError.contains(key) && !_infoTransient.contains(key) && !_asking.contains(key)) {
                fetchInfo(row.entry.repo);
            }
        }
        item->setText(ColStatus, statusOf(row));
    }
    for (int i = 0; i < _rows.size(); ++i) {
        const Row &r = _rows[i];
        if (!keep.isEmpty() && (r.own ? r.folder : r.entry.id) == keep) _list->setCurrentItem(_list->topLevelItem(i));
    }
    if (!_selectRepo.isEmpty()) {  // the repo the user just entered
        for (int i = 0; i < _rows.size(); ++i) {
            if (!_rows[i].own && _rows[i].entry.repo.compare(_selectRepo, Qt::CaseInsensitive) == 0) {
                _list->setCurrentItem(_list->topLevelItem(i));
            }
        }
        _selectRepo.clear();
    }
    if (!_list->currentItem() && _list->topLevelItemCount() > 0) _list->setCurrentItem(_list->topLevelItem(0));
    for (int c = 0; c < ColStatus; ++c) _list->resizeColumnToContents(c);
    updateButtons();
    if (_setupMode) {
        updateSetupSteps();
        // queued: this may be the end of a download, and the next one starts after it is over
        QTimer::singleShot(0, this, &NativeModelsDialog::advanceSetup);
    }
}

// ---- the guided set-up ------------------------------------------------------

namespace {
bool isInstalledEntry(const NativeModels::CatalogEntry &entry) {
    return NativeModels::checkFolder(NativeModels::folderOf(entry)).isEmpty();
}
bool runtimeMissing() {
    return NativeRuntime::built() && !NativeRuntime::installed()
           && NativeRuntime::package(NativeRuntime::Kind::Cpu).isValid();
}
} // namespace

QStringList NativeModelsDialog::setupSteps(const QStringList &ids, int *megabytes) {
    QStringList steps;
    int mb = 0;
    for (const QString &id : ids) {
        NativeModels::CatalogEntry entry;
        if (!NativeModels::catalogEntry(id, &entry) || isInstalledEntry(entry)) continue;
        const QString what = entry.family == NativeModels::Family::MuScriptor
                                 ? tr("the transcription model (%1, non-commercial use only)").arg(entry.license)
                             : entry.family == NativeModels::Family::BeatThis
                                 ? tr("finds tempo, bars and time signature")
                                 : tr("composes and continues");
        steps << tr("%1 - %2 (%3)").arg(entry.name, what, sizeText(entry.sizeMB));
        mb += entry.sizeMB;
    }
    if (steps.isEmpty()) return steps;
    if (runtimeMissing()) {
        const int runtimeMb = int(qMax<qint64>(1, NativeRuntime::package(NativeRuntime::Kind::Cpu).bytes() >> 20));
        steps.prepend(tr("ONNX Runtime %1 - what the models run on (%2)")
                          .arg(NativeRuntime::version(), sizeText(runtimeMb)));
        mb += runtimeMb;
    }
    if (megabytes) *megabytes = mb;
    return steps;
}

bool NativeModelsDialog::startSetup(const QStringList &ids, const QString &title) {
    if (!NativeRuntime::built() || downloading()) return false;
    _setupAll.clear();
    for (const QString &id : ids) {
        NativeModels::CatalogEntry entry;
        if (!NativeModels::catalogEntry(id, &entry) || isInstalledEntry(entry)) continue;
        // the authors' conditions first: nothing is fetched before they are accepted
        if (!entry.terms.isEmpty() && !confirmTerms(entry)) return false;
        _setupAll << id;
    }
    if (_setupAll.isEmpty()) return false;
    _setupLeft = _setupAll;
    _setupTried.clear();
    _setupRuntime = runtimeMissing();
    _setupRuntimeAsked = false;
    _setupTitle = title;
    _setupMode = true;
    setCompact(true);
    updateSetupSteps();
    QTimer::singleShot(0, this, &NativeModelsDialog::advanceSetup);
    return true;
}

void NativeModelsDialog::setCompact(bool compact) {
    _setupCompact = compact;
    _setupPanel->setVisible(compact);
    _setupBottom->setVisible(compact);
    _browseTop->setVisible(!compact);
    _browseBottom->setVisible(!compact);
    setWindowTitle(compact ? _setupTitle : tr("Native models"));
    _setupHeadline->setText(_setupTitle);
    if (compact) {
        resize(620, 300);
    } else {
        resize(1120, 780);
    }
}

void NativeModelsDialog::updateSetupSteps() {
    // done / running / still to come, one line each
    const QString done = QString(QChar(0x2713)) + QLatin1Char(' ');
    QStringList lines;
    const auto line = [&](const QString &text, bool isDone, bool running) {
        const QString t = text.toHtmlEscaped();
        lines << (isDone ? done + t : running ? QStringLiteral("<b>%1 ...</b>").arg(t)
                                                : QStringLiteral("<span style=\"color: gray;\">%1</span>").arg(t));
    };
    if (_setupRuntime) {
        line(tr("ONNX Runtime - what the models run on"), !runtimeMissing(), _runtime.isValid());
    }
    for (const QString &id : std::as_const(_setupAll)) {
        NativeModels::CatalogEntry entry;
        if (!NativeModels::catalogEntry(id, &entry)) continue;
        const NativeModels::RepoInfo info = _info.value(entry.repo.toLower());
        const qint64 bytes = NativeModels::downloadBytes(entry, info);
        line(tr("%1 (%2)").arg(entry.name, sizeText(bytes > 0 ? bytes >> 20 : entry.sizeMB)), isInstalledEntry(entry),
             !_runtime.isValid() && _downloading.id == id);
    }
    _setupSteps->setText(lines.join(QStringLiteral("<br>")));
}

void NativeModelsDialog::failSetup(const QString &why) {
    _setupMode = false;
    setCompact(false);   // the whole window: its status line says what happened, its buttons go on from there
    if (!why.isEmpty()) _status->setText(why);
}

void NativeModelsDialog::advanceSetup() {
    if (!_setupMode || downloading()) return;
    if (runtimeMissing()) {
        if (_setupRuntimeAsked) {   // its download did not end well: the status line says why
            failSetup();
            return;
        }
        _setupRuntimeAsked = true;
        downloadRuntime(NativeRuntime::Kind::Cpu);
        if (!downloading()) failSetup();
        updateSetupSteps();
        return;
    }
    while (!_setupLeft.isEmpty()) {
        const QString id = _setupLeft.first();
        NativeModels::CatalogEntry entry;
        if (!NativeModels::catalogEntry(id, &entry) || isInstalledEntry(entry)) {
            _setupLeft.removeFirst();
            continue;
        }
        const QString key = entry.repo.toLower();
        if (_infoError.contains(key) || _infoTransient.contains(key)) {
            failSetup(tr("%1 could not be downloaded: %2 \"Refresh\" asks Hugging Face again.")
                          .arg(entry.name, _infoError.contains(key) ? _infoError.value(key)
                                                                    : _infoTransient.value(key)));
            return;
        }
        if (!_info.contains(key)) {
            // its sizes and checksums come from Hugging Face: the answer brings the next refresh()
            _status->setText(tr("Asking Hugging Face about %1...").arg(entry.name));
            return;
        }
        if (_setupTried.contains(id)) {   // its download did not end well: the status line says why
            failSetup();
            return;
        }
        _setupTried.insert(id);
        startDownload(entry, false);
        if (!downloading()) failSetup();
        updateSetupSteps();
        return;
    }
    _setupMode = false;
    updateSetupSteps();
    _status->setText(tr("Everything is installed."));
    if (_setupCompact) accept();
}

void NativeModelsDialog::fetchInfo(const QString &repo) {
    const QString key = repo.toLower();
    _asking.insert(key);
    QNetworkReply *reply = get(NativeModels::hubModelUrl(repo));
    connect(reply, &QNetworkReply::finished, this, [this, reply, key, repo]() {
        reply->deleteLater();
        _asking.remove(key);
        const int status = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        if (status == 401 || status == 404 || status == 410) {
            // the Hub answers a removed (or private) repo like this
            _infoError.insert(key, tr("not on Hugging Face anymore"));
        } else if (reply->error() != QNetworkReply::NoError) {
            // Offline, a timeout, a busy Hub (429, 5xx), a refused certificate: nothing is
            // known about the model. Asked again by itself when the next try may well get
            // through (a Wi-Fi that is not up yet, a busy moment), and on Refresh.
            _infoTransient.insert(key, reply->errorString());
            const bool retryable = NativeModels::isRetryable(int(reply->error()), status);
            int &tries = _transientTries[key];
            if (retryable && tries < kAutoAsks) {
                ++tries;
                QTimer::singleShot(tries == 1 ? 5000 : 20000, this, [this, key, repo]() {
                    if (!_infoTransient.contains(key) || _asking.contains(key)) return;
                    _infoTransient.remove(key);
                    fetchInfo(repo);
                });
            }
        } else {
            const NativeModels::RepoInfo info =
                NativeModels::parseRepoInfo(QJsonDocument::fromJson(reply->readAll()).object());
            // an answer that cannot be read is no answer: it must not pass for a repo nothing is known about
            if (info.ok) {
                _info.insert(key, info);
                _transientTries.remove(key);
                NativeModels::rememberRepoInfo(repo, info);
            } else {
                _infoError.insert(key, tr("no readable answer from Hugging Face"));
            }
        }
        scheduleRefresh();
    });
}

void NativeModelsDialog::scheduleRefresh() {
    _refreshTimer->start();
}

void NativeModelsDialog::askAgain() {
    // what could not be asked, and what the Hub said was gone, are asked once more;
    // refresh() asks for every row that has no answer
    _infoTransient.clear();
    _infoError.clear();
    _transientTries.clear();
    refresh();
}

void NativeModelsDialog::search() {
    const QString text = _search->text().trimmed();
    // the button is off while a search runs - its listing included, which Enter in the search
    // field would otherwise start a second time
    if (text.isEmpty() || _searchPending > 0 || !_searchButton->isEnabled()) return;
    _searchAccepted = 0;
    _searchUnchecked = 0;
    _searchGated = 0;
    _searchProblem.clear();
    if (NativeModels::isRepoId(text)) {
        _searchEntered = true;
        _status->setText(tr("Checking %1...").arg(text));
        checkCandidate(text, true);
        return;
    }
    _searchEntered = false;
    _searchButton->setEnabled(false);
    _status->setText(tr("Searching Hugging Face for \"%1\"...").arg(text));
    QNetworkReply *reply = get(NativeModels::hubSearchUrl(text));
    connect(reply, &QNetworkReply::finished, this, [this, reply, text]() {
        reply->deleteLater();
        if (reply->error() != QNetworkReply::NoError) {
            _searchButton->setEnabled(true);
            _status->setText(tr("Search failed: %1").arg(reply->errorString()));
            return;
        }
        QStringList candidates;
        const QList<NativeModels::CatalogEntry> entries = NativeModels::catalog();
        // The listing names each result's files: one without the two ONNX files is ruled out
        // here, without a request of its own. A gated one could never be downloaded.
        for (const NativeModels::RepoInfo &listed : NativeModels::parseSearchInfos(reply->readAll())) {
            const QString &id = listed.repo;
            bool known = _found.contains(id, Qt::CaseInsensitive);
            for (const auto &e : entries) known = known || e.repo.compare(id, Qt::CaseInsensitive) == 0;
            if (known) continue;
            if (!listed.files.isEmpty() && !listed.compatible) continue;   // the files are known: no export
            if (listed.gated) {
                if (listed.compatible) ++_searchGated;
                continue;
            }
            candidates << id;
            if (candidates.size() >= kMaxCandidates) break;
        }
        if (candidates.isEmpty()) {
            _searchButton->setEnabled(true);
            _status->setText(_searchGated > 0
                                 ? tr("No other models for \"%1\" that can be downloaded (%n gated one(s) left out - "
                                      "they need a Hugging Face account).", nullptr, _searchGated).arg(text)
                                 : tr("No other models for \"%1\".").arg(text));
            return;
        }
        _status->setText(tr("Checking %n model(s) for an ONNX export...", nullptr, int(candidates.size())));
        for (const QString &id : candidates) checkCandidate(id, false);
    });
}

void NativeModelsDialog::finishCandidate() {
    if (--_searchPending > 0) return;
    _searchButton->setEnabled(true);
    if (!_searchEntered) {
        // what THIS search found - not what earlier searches of the visit added
        QString text = _searchAccepted > 0
            ? tr("%n compatible model(s) found - select one to download.", nullptr, _searchAccepted)
            : tr("No compatible model found (it needs onnx/model_base.onnx, onnx/model_token.onnx and the v2 "
                 "tokenizer).");
        if (_searchGated > 0) {
            text += QLatin1Char(' ')
                    + tr("%n gated one(s) left out - they need a Hugging Face account.", nullptr, _searchGated);
        }
        if (_searchUnchecked > 0) {
            text += QLatin1Char(' ')
                    + tr("%n could not be checked (%1).", nullptr, _searchUnchecked).arg(_searchProblem);
        }
        _status->setText(text);
    }
    scheduleRefresh();
}

void NativeModelsDialog::checkCandidate(const QString &repo, bool entered) {
    ++_searchPending;
    _searchButton->setEnabled(false);   // search() would not start another meanwhile
    QNetworkReply *reply = get(NativeModels::hubModelUrl(repo));
    connect(reply, &QNetworkReply::finished, this, [this, reply, repo, entered]() {
        reply->deleteLater();
        const int status = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        const bool gone = status == 401 || status == 404 || status == 410;
        if (reply->error() != QNetworkReply::NoError && !gone) {
            // the Hub was not reached: that says nothing about the model
            if (entered) {
                _status->setText(tr("%1 could not be checked: %2").arg(repo, reply->errorString()));
            } else {
                ++_searchUnchecked;
                _searchProblem = reply->errorString();
            }
            finishCandidate();
            return;
        }
        const NativeModels::RepoInfo info = reply->error() == QNetworkReply::NoError
            ? NativeModels::parseRepoInfo(QJsonDocument::fromJson(reply->readAll()).object())
            : NativeModels::RepoInfo();
        if (!info.ok || !info.compatible) {
            if (entered) {
                const QString why = info.ok ? tr("%1 has no ONNX export (onnx/model_base.onnx and "
                                                 "onnx/model_token.onnx).").arg(repo)
                                            : tr("%1 was not found on Hugging Face.").arg(repo);
                _status->setText(why);
                QMessageBox::information(this, tr("Not usable"), why);
            }
            finishCandidate();
            return;
        }
        if (info.gated) {
            // the downloads carry no Hugging Face account: access granted on the page would not help
            if (entered) {
                const QString why = tr("%1 is gated: it needs a Hugging Face account with access, which downloads "
                                       "here do not use.").arg(info.repo);
                _status->setText(why);
                QMessageBox::information(this, tr("Not usable"), why);
            } else {
                ++_searchGated;
            }
            finishCandidate();
            return;
        }
        auto accept = [this, info, entered]() {
            const QString key = info.repo.toLower();
            _info.insert(key, info);
            // a fresh answer replaces whatever an earlier ask ran into
            _infoError.remove(key);
            _infoTransient.remove(key);
            _transientTries.remove(key);
            NativeModels::rememberRepoInfo(info.repo, info);
            if (entered) {
                bool listed = false;
                for (const auto &e : NativeModels::catalog()) {
                    listed = listed || e.repo.compare(info.repo, Qt::CaseInsensitive) == 0;
                }
                if (!listed) NativeModels::instance()->addRepo(info.repo);
                _selectRepo = info.repo;  // ready to download
                _status->setText(listed ? tr("%1 is in the list - select it to download.").arg(info.repo)
                                        : tr("%1 added - Download fetches it.").arg(info.repo));
            } else {
                ++_searchAccepted;
                if (!_found.contains(info.repo, Qt::CaseInsensitive)) _found << info.repo;
            }
        };
        if (!info.hasConfig) {  // fine-tunes reuse their base's (v2) tokenizer
            accept();
            finishCandidate();
            return;
        }
        QNetworkReply *config = get(NativeModels::fileUrl(info.repo, QStringLiteral("config.json")));
        connect(config, &QNetworkReply::finished, this, [this, config, info, entered, accept]() {
            config->deleteLater();
            if (config->error() != QNetworkReply::NoError) {
                // Without its config the tokenizer is not known: a model of the older tokenizer
                // must not slip in as a v2 one because the request failed.
                if (entered) {
                    _status->setText(tr("%1 could not be checked: %2").arg(info.repo, config->errorString()));
                } else {
                    ++_searchUnchecked;
                    _searchProblem = config->errorString();
                }
                finishCandidate();
                return;
            }
            const QString version = NativeModels::tokenizerVersionOf(config->readAll());
            if (version.isEmpty() || version == QLatin1String("v2")) {
                accept();
            } else if (entered) {
                const QString why = tr("%1 uses tokenizer %2 - only v2 models run natively.").arg(info.repo, version);
                _status->setText(why);
                QMessageBox::information(this, tr("Not usable"), why);
            }
            finishCandidate();
        });
    });
}

void NativeModelsDialog::updateRuntimeRow() {
    const NativeRuntime::Status s = NativeRuntime::status();
    const bool busy = downloading();
    const NativeRuntime::Package cpu = NativeRuntime::package(NativeRuntime::Kind::Cpu);
    const NativeRuntime::Package gpu = NativeRuntime::package(NativeRuntime::Kind::Gpu);
    const QString v = NativeRuntime::version();
    QString text;
    bool offerCpu = false, offerGpu = false;
    if (!s.built) {
        text = tr("This build of the editor cannot run models on this PC.");
    } else if (s.installed == NativeRuntime::Kind::None) {
        if (cpu.isValid()) {
            text = tr("Models on this PC run on ONNX Runtime %1. It is not installed yet - a download of %2, once.")
                       .arg(v, sizeText(qMax<qint64>(1, cpu.bytes() >> 20)));
            offerCpu = true;
            offerGpu = gpu.isValid();
        } else {
            text = tr("Models on this PC need ONNX Runtime %1 next to the editor.").arg(v);
        }
    } else if (s.installed == NativeRuntime::Kind::Cpu) {
        text = tr("Runtime: ONNX Runtime %1, on the processor.").arg(v);
        offerGpu = gpu.isValid();
    } else {
        text = tr("Runtime: ONNX Runtime %1, on the processor and the graphics card.").arg(v);
    }
    // a runtime of the other kind is already in the process: the new one counts from the next start
    if (s.loaded && s.installed != NativeRuntime::Kind::None && s.loadedKind != s.installed) {
        text += QLatin1Char(' ') + tr("Restart the editor to use it.");
    }
    // A downloaded runtime that failed its check when a model was loaded (damaged on the disk
    // without a change in size): it does not count as installed, and the button for it offers
    // to fetch it again - the download replaces its files.
    const bool damagedCpu = s.damagedKind == NativeRuntime::Kind::Cpu && cpu.isValid();
    const bool damagedGpu = s.damagedKind == NativeRuntime::Kind::Gpu && gpu.isValid();
    if (s.built && s.damagedKind != NativeRuntime::Kind::None) {
        text += QLatin1Char(' ') + tr("The runtime in %1 did not pass its check (%2) - download it again.")
                                       .arg(QDir::toNativeSeparators(s.damagedFolder), s.damagedWhy.display());
        if (damagedCpu && s.installed == NativeRuntime::Kind::None) offerCpu = true;
        if (damagedGpu && s.installed != NativeRuntime::Kind::Gpu) offerGpu = true;
    }
    // another editor window of this installation fetches a runtime right now: its files are not touched
    const bool elsewhere = !busy
                           && (NativeModels::isBeingDownloaded(NativeRuntime::folderOf(NativeRuntime::Kind::Cpu))
                               || NativeModels::isBeingDownloaded(NativeRuntime::folderOf(NativeRuntime::Kind::Gpu)));
    if (elsewhere) text += QLatin1Char(' ') + tr("Another editor window is downloading the runtime.");
    _runtimeLabel->setText(text);
    _runtimeButton->setText(damagedCpu
                                ? tr("Download runtime again (%1)").arg(sizeText(qMax<qint64>(1, cpu.bytes() >> 20)))
                                : tr("Download runtime (%1)").arg(sizeText(qMax<qint64>(1, cpu.bytes() >> 20))));
    _runtimeGpuButton->setText(damagedGpu ? tr("Download graphics card support again (%1)").arg(sizeText(gpu.bytes() >> 20))
                               : s.installed == NativeRuntime::Kind::None
                                   ? tr("With graphics card support (%1)").arg(sizeText(gpu.bytes() >> 20))
                                   : tr("Add graphics card support (%1)").arg(sizeText(gpu.bytes() >> 20)));
    _runtimeButton->setVisible(offerCpu);
    _runtimeGpuButton->setVisible(offerGpu);
    _runtimeButton->setEnabled(!busy && !elsewhere);
    _runtimeGpuButton->setEnabled(!busy && !elsewhere);
}

QString NativeModelsDialog::downloadFolder() const {
    return _runtime.isValid() ? NativeRuntime::folderOf(_runtime.kind) : NativeModels::folderOf(_downloading);
}

void NativeModelsDialog::downloadRuntime(NativeRuntime::Kind kind) {
    if (downloading()) return;
    const NativeRuntime::Package package = NativeRuntime::package(kind);
    if (!package.isValid()) return;
    // What is on the disk now, not when the row was drawn: another editor window may have
    // installed this runtime meanwhile - and one that is loaded there cannot be replaced.
    const NativeRuntime::Status now = NativeRuntime::status();
    if (now.installed == kind || (kind == NativeRuntime::Kind::Cpu && now.installed == NativeRuntime::Kind::Gpu)) {
        _status->setText(tr("The runtime is installed already."));
        updateRuntimeRow();
        if (!_afterRuntime.id.isEmpty()) {
            const NativeModels::CatalogEntry next = _afterRuntime;
            _afterRuntime = NativeModels::CatalogEntry();
            startDownload(next, _afterRuntimeFound);
        }
        return;
    }
    const QString folder = NativeRuntime::folderOf(kind);
    if (!QDir().mkpath(folder)) {
        QMessageBox::warning(this, tr("Download"), tr("Could not create %1.").arg(QDir::toNativeSeparators(folder)));
        return;
    }
    QList<NativeModels::DownloadFile> plan;
    for (const NativeRuntime::File &f : package.files) {
        NativeModels::DownloadFile d;
        d.url = NativeRuntime::fileUrl(f);
        d.target = QDir(folder).filePath(f.name);
        d.bytes = f.bytes;
        d.sha256 = f.sha256;   // executable code: only the very file the editor was built to expect
        // a license text that cannot be fetched must not keep the runtime from being installed
        d.optional = f.notice;
        plan << d;
    }
    if (!enoughSpace(folder, plan)) return;
    if (!takeLock(folder)) return;
    _runtime = package;
    _downloading = NativeModels::CatalogEntry();
    _downloading.id = QStringLiteral("onnxruntime");
    _downloading.name = kind == NativeRuntime::Kind::Gpu ? tr("ONNX Runtime with graphics card support")
                                                         : tr("ONNX Runtime");
    beginFiles(plan, tr("Downloading %1...").arg(_downloading.name));
}

bool NativeModelsDialog::takeLock(const QString &folder) {
    releaseLock();
    auto lock = std::make_unique<QLockFile>(NativeModels::downloadLockPath(folder));
    // only an ended process frees it - a download runs far longer than any fixed time
    lock->setStaleLockTime(0);
    if (!lock->tryLock(0)) {
        qint64 pid = 0;
        QString host, app;
        const bool known = lock->error() == QLockFile::LockFailedError && lock->getLockInfo(&pid, &host, &app);
        QMessageBox::information(this, tr("Download"),
                                 known ? tr("Another MidiEditor AI window (process %1) is downloading into %2. Wait "
                                            "until it is done - the list shows the result when this window opens "
                                            "again.").arg(pid).arg(QDir::toNativeSeparators(folder))
                                       : tr("%1 cannot be locked for the download.").arg(QDir::toNativeSeparators(folder)));
        refresh();
        return false;
    }
    _lock = std::move(lock);
    return true;
}

void NativeModelsDialog::releaseLock() {
    // the last holder's QLockFile removes the lock file when it goes
    _lock.reset();
}

bool NativeModelsDialog::enoughSpace(const QString &folder, const QList<NativeModels::DownloadFile> &plan) {
    // only what is still to come has to fit: what the files' parts hold is on the disk already
    const qint64 needed = NativeModels::remainingBytes(plan) * 11 / 10;
    const QStorageInfo storage(folder);
    if (!storage.isValid() || storage.bytesAvailable() >= needed) return true;
    QMessageBox::warning(this, tr("Download"),
                         tr("Not enough disk space: %1 needed, %2 free.")
                             .arg(sizeText(qMax<qint64>(1, needed >> 20)), sizeText(storage.bytesAvailable() >> 20)));
    return false;
}

void NativeModelsDialog::beginFiles(const QList<NativeModels::DownloadFile> &plan, const QString &status) {
    ++_serial;
    _queue = plan;
    _fetched.clear();
    _leftOut.clear();
    _bytesBefore = 0;
    _bytesTotal = 0;
    for (const NativeModels::DownloadFile &f : plan) _bytesTotal += f.bytes;
    _retries = 0;
    _userCancelled = false;
    _keepOnStop = false;
    _progress->setRange(0, 1000);
    _progress->setValue(0);
    _progress->setVisible(true);
    _status->setText(status);
    refresh();
    downloadNext();
}

void NativeModelsDialog::updateButtons() {
    updateRuntimeRow();
    const Row *row = currentRow();
    const bool busy = downloading();
    const bool installed = row && NativeModels::checkFolder(row->folder).isEmpty();
    const NativeModels::RepoInfo info = row ? _info.value(row->entry.repo.toLower()) : NativeModels::RepoInfo();
    // another editor window downloads into the row's folder: its files are left alone
    const bool elsewhere = row && !row->own && !busy && NativeModels::isBeingDownloaded(row->folder);
    // only with the Hub's answer: it names the sizes and hashes the downloaded files are held to,
    // so a row that is still being asked about cannot be downloaded yet
    const bool downloadable = row && !row->own && !installed && !elsewhere
                              && !_infoError.contains(row->entry.repo.toLower())
                              && NativeModels::canDownload(row->entry, info);
    // a folder with files but no usable model (a broken-off download, an unusable export) can
    // be removed here too - also when the repo is gone or the PC is offline
    const bool partial = row && !row->own && !installed && QDir(row->folder).exists() && holdsFiles(row->folder);
    // A build without ONNX Runtime runs none of these: nothing is offered for download
    // (hundreds of megabytes that could never run), and no folder is added for it.
    const bool runnable = NativeRuntime::built();
    _downloadButton->setEnabled(runnable && !busy && downloadable);
    _downloadButton->setToolTip(runnable ? QString() : tr("This build of the editor cannot run models on this PC."));
    _cancelButton->setEnabled(busy);
    _deleteButton->setEnabled(!busy && !elsewhere && row && !row->own && (installed || partial));
    _deleteButton->setToolTip(partial ? tr("Deletes the partly downloaded files of this model") : QString());
    _pageButton->setEnabled(row && !row->own);
    _addButton->setEnabled(runnable && !busy);
    // not while a download runs: the model it fetches must stay in the list, or it would end up
    // installed where no list shows it
    _removeButton->setEnabled(!busy && row && (row->own || row->found || (!row->entry.builtIn && !installed)));
    _refreshButton->setEnabled(!_infoTransient.isEmpty() || !_infoError.isEmpty());
    if (!row) {
        _details->clear();
        return;
    }
    if (row->own) {
        _details->setText(tr("Your folder: %1").arg(QDir::toNativeSeparators(row->folder)));
        return;
    }
    QString text = row->entry.description + QLatin1Char(' ') + tr("Source: huggingface.co/%1.").arg(row->entry.repo)
                   + QLatin1Char(' ') + whereUsed(row->entry);
    if (!row->entry.space.isEmpty()) {
        text += QLatin1Char(' ') + tr("Also on the %1 Space as \"%2\" (online, no download).")
                                       .arg(row->entry.space, row->entry.spaceModel);
    }
    if (!row->entry.terms.isEmpty()) {
        text += QLatin1Char(' ') + tr("Its authors' conditions of use are shown before the download.");
    }
    if (info.ok && !info.lastModified.isEmpty()) {
        // the hub's ISO time, shown as a date of the interface language
        const QDateTime updated = QDateTime::fromString(info.lastModified, Qt::ISODateWithMs);
        text += QLatin1Char(' ') + tr("Updated %1.").arg(updated.isValid()
                                                         ? QLocale().toString(updated.toLocalTime().date(), QLocale::ShortFormat)
                                                         : info.lastModified.left(10));
    }
    if (installed) text += QLatin1Char(' ') + tr("Folder: %1").arg(QDir::toNativeSeparators(row->folder));
    if (!runnable)
        text += QLatin1Char(' ') + tr("This build of the editor cannot run models on this PC, so it downloads none.");
    _details->setText(text);
}

void NativeModelsDialog::download() {
    const Row *row = currentRow();
    if (!row || row->own || downloading() || !NativeRuntime::built()) return;   // the button is off then
    const NativeModels::CatalogEntry entry = row->entry;
    const bool found = row->found;   // the row is gone once a dialog has run
    if (!NativeModels::canDownload(entry, _info.value(entry.repo.toLower()))) return;   // the button is off then
    if (!entry.terms.isEmpty() && !confirmTerms(entry)) {
        _status->setText(tr("%1 was not downloaded.").arg(entry.name));
        return;
    }
    if (downloading()) return;
    // nothing runs without the runtime: fetch it first, then the model
    const NativeRuntime::Package runtime = NativeRuntime::package(NativeRuntime::Kind::Cpu);
    if (NativeRuntime::built() && !NativeRuntime::installed() && runtime.isValid()) {
        const auto answer = QMessageBox::question(
            this, tr("Runtime"),
            tr("Models on this PC run on ONNX Runtime %1, which is not installed yet (%2, downloaded once into the "
               "editor's data folder). Download it now, before %3?")
                .arg(NativeRuntime::version(), sizeText(qMax<qint64>(1, runtime.bytes() >> 20)), entry.name),
            QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel, QMessageBox::Yes);
        if (answer == QMessageBox::Cancel || downloading()) return;
        if (answer == QMessageBox::Yes) {
            _afterRuntime = entry;
            _afterRuntimeFound = found;
            downloadRuntime(NativeRuntime::Kind::Cpu);
            if (!downloading()) _afterRuntime = NativeModels::CatalogEntry();  // it did not start
            return;
        }
    }
    startDownload(entry, found);
}

void NativeModelsDialog::startDownload(const NativeModels::CatalogEntry &entry, bool found) {
    // What the Hub says now, not what it said when Download was clicked: the questions in between
    // and the runtime's download take their time. Without its answer nothing is fetched - the
    // answer names the sizes and hashes every file is held to.
    const NativeModels::RepoInfo info = _info.value(entry.repo.toLower());
    if (!NativeModels::canDownload(entry, info)) {
        _status->setText(tr("%1 was not downloaded: Hugging Face does not offer its files right now.").arg(entry.name));
        return;
    }
    const QString folder = NativeModels::folderOf(entry);
    // only ever inside the models folder, whatever an id from the Hub or the settings says
    if (!NativeModels::isInside(NativeModels::modelsRoot(), folder)) {
        _status->setText(tr("%1 was not downloaded: its folder would lie outside the models folder.").arg(entry.name));
        return;
    }
    if (!QDir().mkpath(folder)) {
        QMessageBox::warning(this, tr("Download"), tr("Could not create %1.").arg(QDir::toNativeSeparators(folder)));
        return;
    }
    NativeModels::CatalogEntry model = entry;
    model.hasConfig = info.hasConfig;
    const QList<NativeModels::DownloadFile> plan = NativeModels::downloadPlan(model, info, model.hasConfig, folder);
    if (!enoughSpace(folder, plan)) return;
    if (!takeLock(folder)) return;
    if (found || !entry.builtIn) NativeModels::instance()->addRepo(entry.repo);  // it stays in the list
    _downloading = model;
    beginFiles(plan, tr("Downloading %1 from huggingface.co/%2...").arg(entry.name, entry.repo));
}

QString NativeModelsDialog::useOf(NativeModels::Family family) {
    switch (family) {
    case NativeModels::Family::MuScriptor:
        return tr("Transcribe");
    case NativeModels::Family::BeatThis:
        return tr("Transcribe: tempo, bars");
    default:
        return tr("MidiCreator, Song Plan");
    }
}

int NativeModelsDialog::rankOf(NativeModels::Family family) const {
    const bool transcribes = family == NativeModels::Family::MuScriptor || family == NativeModels::Family::BeatThis;
    // inside a use: the transcriber before its helper, the editor's own exports before the others
    const int inUse = family == NativeModels::Family::MuScriptor || family == NativeModels::Family::Orpheus ? 0 : 1;
    const int use = transcribes == (_purpose == Purpose::Transcribe) ? 0 : 2;
    return use + inUse;
}

QString NativeModelsDialog::whereUsed(const NativeModels::CatalogEntry &entry) {
    switch (entry.family) {
    case NativeModels::Family::MuScriptor:
        return tr("It is \"%1\" in the Transcribe tab.").arg(NativeModels::listName(entry));
    case NativeModels::Family::BeatThis:
        return tr("The Transcribe tab uses it to find tempo and bars.");
    default:
        return tr("It is \"%1\" in the model lists.").arg(NativeModels::listName(entry));
    }
}

bool NativeModelsDialog::confirmTerms(const NativeModels::CatalogEntry &entry) {
    QDialog dialog(this);
    dialog.setWindowTitle(tr("Conditions of use - %1").arg(entry.name));
    dialog.resize(640, 520);
    auto *layout = new QVBoxLayout(&dialog);
    auto *intro = new QLabel(
        tr("%1 is the work of %2. Its weights are licensed %3 - <b>non-commercial use only</b> - and its authors "
           "add the conditions below. What you download is a copy converted for the editor "
           "(<a href=\"https://huggingface.co/%4\">huggingface.co/%4</a>); the same license and conditions apply "
           "to it. The authors' own page: <a href=\"%5\">%5</a>")
            .arg(entry.name.toHtmlEscaped(), entry.author.toHtmlEscaped(), entry.license.toHtmlEscaped(),
                 entry.repo.toHtmlEscaped(), entry.termsUrl.toHtmlEscaped()),
        &dialog);
    intro->setWordWrap(true);
    intro->setTextFormat(Qt::RichText);
    intro->setOpenExternalLinks(true);
    layout->addWidget(intro);
    auto *text = new QTextBrowser(&dialog);
    text->setOpenLinks(false);
    text->setPlainText(entry.terms);  // the authors' words, unchanged
    layout->addWidget(text, 1);
    auto *license = new QLabel(tr("The license: <a href=\"https://creativecommons.org/licenses/by-nc/4.0/\">"
                                  "creativecommons.org/licenses/by-nc/4.0</a>"),
                               &dialog);
    license->setTextFormat(Qt::RichText);
    license->setOpenExternalLinks(true);
    layout->addWidget(license);
    auto *accept = new QCheckBox(tr("I have read the license and these conditions and accept them."), &dialog);
    layout->addWidget(accept);
    auto *buttons = new QDialogButtonBox(QDialogButtonBox::Cancel, &dialog);
    QPushButton *go = buttons->addButton(tr("Download"), QDialogButtonBox::AcceptRole);
    go->setEnabled(false);
    layout->addWidget(buttons);
    connect(accept, &QCheckBox::toggled, go, &QPushButton::setEnabled);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    return dialog.exec() == QDialog::Accepted && accept->isChecked();
}

void NativeModelsDialog::downloadNext() {
    if (!downloading()) return;
    if (_queue.isEmpty()) {
        checkDownload();
        return;
    }
    const NativeModels::DownloadFile f = _queue.first();
    const QString part = f.target + QStringLiteral(".part");
    const qint64 offset = NativeModels::resumeOffset(QFileInfo(part).size(), f.bytes);
    if (offset < 0) {  // complete from an earlier attempt
        _bytesBefore += f.bytes;
        _fetched << _queue.takeFirst();
        _retries = 0;
        downloadNext();
        return;
    }
    _file = new QFile(part, this);
    const QIODevice::OpenMode mode = offset > 0 ? (QIODevice::WriteOnly | QIODevice::Append)
                                                : (QIODevice::WriteOnly | QIODevice::Truncate);
    if (!_file->open(mode)) {
        const QString error = _file->errorString();
        delete _file;
        _file = nullptr;
        finishDownload(tr("Could not write %1: %2").arg(QDir::toNativeSeparators(part), error), true);
        return;
    }
    _fileOffset = offset;
    _answerChecked = false;
    _bodyAction = NativeModels::BodyAction::Drop;
    _writeFailed = false;
    QNetworkRequest request{QUrl(f.url)};
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::NoLessSafeRedirectPolicy);
    request.setHeader(QNetworkRequest::UserAgentHeader, QStringLiteral("MidiEditor AI"));
    request.setTransferTimeout(120000);  // inactivity, not a cap: big files take minutes
    // what arrived before stays: ask for the rest
    if (offset > 0) request.setRawHeader("Range", "bytes=" + QByteArray::number(offset) + '-');
    QNetworkReply *reply = _network->get(request);
    _reply = reply;
    const int serial = _serial;
    const qint64 expected = f.bytes;
    connect(reply, &QNetworkReply::readyRead, this, [this, reply, expected]() {
        if (!_file || reply != _reply.data()) return;
        if (!takeBody(reply, expected)) {
            _writeFailed = true;
            reply->abort();
        }
    });
    connect(reply, &QNetworkReply::downloadProgress, this, [this, reply](qint64 received, qint64) {
        // only the file's own bytes are progress, not those of an error page
        if (reply != _reply.data() || !_answerChecked || _bodyAction != NativeModels::BodyAction::Append) return;
        const qint64 now = _bytesBefore + _fileOffset + received;
        _progress->setValue(int(qMin<qint64>(1000, now * 1000 / qMax<qint64>(1, _bytesTotal))));
        // sizeText() says "?" for an unknown size: less than a megabyte is known, just small
        const auto amount = [](qint64 bytes, bool known) {
            return known && bytes < (qint64(1) << 20)
                       ? tr("< %1", "less than a size").arg(sizeText(1))
                       : sizeText(bytes >> 20);
        };
        _status->setText(tr("Downloading %1: %2 of %3")
                             .arg(_downloading.name, amount(now, true), amount(_bytesTotal, _bytesTotal > 0)));
    });
    connect(reply, &QNetworkReply::finished, this, [this, reply, part, expected, serial]() {
        reply->deleteLater();
        if (serial != _serial) return;
        _reply = nullptr;
        if (_file) {
            // the rest of the answer - and the look at an answer that brought no bytes at all
            if (!_writeFailed && !takeBody(reply, expected)) _writeFailed = true;
            if (!_file->flush()) _writeFailed = true;
            _file->close();
            delete _file;
            _file = nullptr;
        }
        if (_userCancelled) {
            finishDownload(_keepOnStop ? tr("the window was closed") : tr("cancelled"), _keepOnStop);
            return;
        }
        if (_writeFailed) {
            finishDownload(tr("could not write to the disk"), true);
            return;
        }
        const int status = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        if (status == 416
            || (reply->error() == QNetworkReply::NoError && _bodyAction != NativeModels::BodyAction::Append)) {
            // the part does not fit the file on the server (it changed there), or the answer was not
            // the range asked for: the part is of no use, the file starts over
            QFile::remove(part);
            if (_retries < kMaxRetries) {
                ++_retries;
                downloadNext();
                return;
            }
            if (dropOptional(tr("the server did not send the file"))) return;
            finishDownload(tr("the server did not send the file"), true);
            return;
        }
        if (reply->error() != QNetworkReply::NoError) {
            qCWarning(generatorLog) << "download: HTTP" << status << "network error" << int(reply->error());
            if (NativeModels::isRetryable(int(reply->error()), status) && _retries < kMaxRetries) {
                ++_retries;
                _status->setText(tr("The connection broke off (%1) - trying again in %2 s (%3 of %4)...")
                                     .arg(reply->errorString()).arg(2 * _retries).arg(_retries).arg(kMaxRetries));
                QTimer::singleShot(2000 * _retries, this, [this, serial]() {
                    if (serial == _serial && downloading() && !_reply && !_userCancelled) downloadNext();
                });
                return;
            }
            if (dropOptional(reply->errorString())) return;
            finishDownload(reply->errorString(), true);
            return;
        }
        _retries = 0;
        _bytesBefore += QFileInfo(part).size();
        _fetched << _queue.takeFirst();
        downloadNext();
    });
}

bool NativeModelsDialog::takeBody(QNetworkReply *reply, qint64 expectedBytes) {
    if (!_answerChecked) {
        // Only a 200 and a 206 for the range asked for are the file. The page of a 404 or a 503
        // written into the part would be continued after on the next try, and the file could
        // never become right.
        _answerChecked = true;
        _bodyAction = NativeModels::bodyAction(reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt(),
                                               _fileOffset, reply->rawHeader("Content-Range"), expectedBytes);
        if (_bodyAction == NativeModels::BodyAction::Restart) {
            // a server that ignores the range sends the whole file: the part starts over
            if (!_file->resize(0)) return false;
            _fileOffset = 0;
            _bodyAction = NativeModels::BodyAction::Append;
        }
    }
    // an aborted answer is closed and has nothing left to read
    const QByteArray data = reply->isOpen() && reply->bytesAvailable() > 0 ? reply->readAll() : QByteArray();
    if (_bodyAction != NativeModels::BodyAction::Append) return true;   // read and thrown away
    return _file->write(data) == data.size();
}

bool NativeModelsDialog::dropOptional(const QString &why) {
    if (_queue.isEmpty() || !_queue.first().optional) return false;
    // A file that is not needed to run (a license text) is left out rather than failing the whole
    // download: a moved or missing text on the server must not keep anyone from the runtime.
    const NativeModels::DownloadFile f = _queue.takeFirst();
    QFile::remove(f.target + QStringLiteral(".part"));
    const QString name = QFileInfo(f.target).fileName();
    _leftOut << name;
    _bytesTotal = qMax<qint64>(0, _bytesTotal - f.bytes);
    _retries = 0;
    _status->setText(tr("%1 was left out: %2").arg(name, why));
    downloadNext();
    return true;
}

void NativeModelsDialog::checkDownload() {
    // Reading a few hundred MB once more takes seconds: not on the window's thread. The thread
    // gets its own list of what to check and a flag that stops it between two pieces of a file -
    // nothing of the window, which may be closed while it reads.
    const QList<NativeModels::DownloadFile> files = _fetched;
    const int serial = _serial;
    _status->setText(tr("Checking %1...").arg(_downloading.name));
    _progress->setRange(0, 0);  // busy
    const std::shared_ptr<CheckState> state = std::make_shared<CheckState>();
    _check = state;
    // The thread holds the folder's lock as well, until it has let go of every part: a window
    // that closes meanwhile releases only its own hold, and no new download can start writing
    // the parts this thread still reads or removes.
    std::shared_ptr<QLockFile> lock = _lock;
    QThread *checker = QThread::create([state, files, lock]() mutable {
        struct Release {
            std::shared_ptr<QLockFile> &lock;
            ~Release() { lock.reset(); }   // at every return, not when the thread object goes later
        } release{lock};
        // every file, not only up to the first bad one: the good ones are to be kept
        for (const NativeModels::DownloadFile &f : files) {
            const UiText why = NativeModels::checkDownloaded(f.target + QStringLiteral(".part"), f, &state->cancel);
            if (!state->cancel.load()) {
                if (!why.isEmpty()) qCWarning(generatorLog).noquote() << "download: check failed -" << why.english();
                else qCInfo(generatorLog).noquote() << "download: verified" << QFileInfo(f.target).fileName();
            }
            if (state->cancel.load()) {
                // A Cancel download whose window closed before this thread reported: nobody is left
                // to remove what arrived, and only here is no part held open any more.
                if (state->removeParts.load()) {
                    for (const NativeModels::DownloadFile &p : files) QFile::remove(p.target + QStringLiteral(".part"));
                }
                return;
            }
            if (!why.isEmpty()) {
                state->bad << f;
                state->reasons << why;
            }
        }
    });
    // finished() is sent from the thread after its last look at the files and arrives here on the
    // window's thread - or nowhere, when the window is gone
    connect(checker, &QThread::finished, this, [this, state, serial]() {
        if (_check != state) return;   // given up meanwhile
        _check.reset();
        if (serial != _serial || !downloading()) return;
        if (_userCancelled) {
            finishDownload(_keepOnStop ? tr("the window was closed") : tr("cancelled"), _keepOnStop);
            return;
        }
        // an optional file (a license text) that is not the expected one is left out: the rest installs
        QStringList reasons;
        bool required = false;
        for (int i = 0; i < state->bad.size(); ++i) {
            const NativeModels::DownloadFile &f = state->bad[i];
            if (!f.optional) {
                required = true;
                reasons << state->reasons.value(i).display();
                continue;
            }
            QFile::remove(f.target + QStringLiteral(".part"));
            _leftOut << QFileInfo(f.target).fileName();
            for (int k = int(_fetched.size()) - 1; k >= 0; --k) {
                if (_fetched[k].target == f.target) _fetched.removeAt(k);
            }
        }
        if (!required) {
            finishDownload(QString());
            return;
        }
        // Only a part that is not the file goes - it must not be continued. The files that passed
        // stay, so the next Download fetches the bad ones alone.
        for (const NativeModels::DownloadFile &f : state->bad) QFile::remove(f.target + QStringLiteral(".part"));
        // a model's file may be newer on the Hub than its description here: ask again before the next try
        if (!_runtime.isValid()) {
            _info.remove(_downloading.repo.toLower());
            NativeModels::forgetRepoInfo(_downloading.repo);
        }
        finishDownload(tr("not the expected file (%1) - it was removed, the checked files stay")
                           .arg(reasons.join(QStringLiteral(", "))),
                       true);
    });
    connect(checker, &QThread::finished, checker, &QObject::deleteLater);
    checker->start(QThread::LowPriority);
}

void NativeModelsDialog::finishDownload(const QString &failure, bool keepParts) {
    const NativeModels::CatalogEntry entry = _downloading;
    const NativeRuntime::Package runtime = _runtime;
    const QList<NativeModels::DownloadFile> fetched = _fetched;
    const QStringList leftOut = _leftOut;
    QString error = failure;
    const QString folder = downloadFolder();
    bool renamed = false;
    if (error.isEmpty()) {
        // complete and checked: the .part files become the model
        for (const NativeModels::DownloadFile &f : fetched) {
            const QString part = f.target + QStringLiteral(".part");
            QFile::remove(f.target);
            if (!QFile::rename(part, f.target)) {
                // the parts that are still there are checked files: they stay for the next try
                error = tr("could not rename %1").arg(QDir::toNativeSeparators(part));
                keepParts = true;
                break;
            }
            renamed = true;
        }
        if (error.isEmpty() && !runtime.isValid() && entry.files.isEmpty() && !entry.hasConfig) {
            // a fine-tune without config.json uses its base's tokenizer
            QFile config(QDir(folder).filePath(QStringLiteral("config.json")));
            if (config.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
                const QJsonObject tokenizer{{QStringLiteral("version"), QStringLiteral("v2")},
                                            {QStringLiteral("optimise_midi"), true}};
                config.write(QJsonDocument(QJsonObject{{QStringLiteral("tokenizer"), tokenizer}}).toJson());
            }
        }
    }
    if (!error.isEmpty()) {
        // The parts are this window's own: the lock kept every other window out of the folder.
        QDir dir(folder);
        for (const QString &part : dir.entryList({QStringLiteral("*.part")}, QDir::Files)) {
            // a part nothing arrived for is nothing to continue from
            if (!keepParts || QFileInfo(dir.filePath(part)).size() == 0) dir.remove(part);
        }
        releaseLock();   // its file would keep the folder from being empty
        if (dir.exists() && dir.isEmpty()) QDir().rmdir(folder);
    }
    if (error.isEmpty() && !runtime.isValid() && !entry.builtIn) {
        // A found or entered repo that left the list while it was downloaded (another window, or
        // an earlier visit) comes back: a model is never installed where no list shows it.
        NativeModels::instance()->addRepo(entry.repo);
    }
    releaseLock();
    ++_serial;
    _queue.clear();
    _fetched.clear();
    _leftOut.clear();
    _downloading = NativeModels::CatalogEntry();
    _runtime = NativeRuntime::Package();
    _userCancelled = false;
    _keepOnStop = false;
    _retries = 0;
    _progress->setRange(0, 1000);
    _progress->setVisible(false);
    const QString stopped = keepParts ? tr("Download of %1 stopped: %2. Download continues where it stopped.")
                                      : tr("Download of %1 stopped: %2");
    // some files are in place although the download did not end well: whoever lists models looks again
    if (!error.isEmpty() && renamed) NativeModels::instance()->notifyChanged();
    if (runtime.isValid()) {
        const NativeModels::CatalogEntry next = _afterRuntime;
        const bool nextFound = _afterRuntimeFound;
        _afterRuntime = NativeModels::CatalogEntry();
        if (!error.isEmpty()) {
            _status->setText(stopped.arg(entry.name, error));
            refresh();
            return;
        }
        NativeDevice::check(true);   // the graphics card may be usable now
        QString installedText = tr("%1 is installed.").arg(entry.name);
        if (!leftOut.isEmpty()) {
            installedText += QLatin1Char(' ')
                             + tr("Not downloaded (not needed to run): %1.").arg(leftOut.join(QStringLiteral(", ")));
        }
        _status->setText(installedText);
        NativeModels::instance()->notifyChanged();
        refresh();
        if (!next.id.isEmpty()) startDownload(next, nextFound);
        return;
    }
    if (error.isEmpty()) {
        _status->setText(tr("%1 is installed.").arg(entry.name) + QLatin1Char(' ') + whereUsed(entry));
        // first the word that the list changed: noteInstalled() looks the model up in the list of
        // installed ones, which is only read from the disk again after it
        NativeModels::instance()->notifyChanged();
        noteInstalled(folder);
    } else {
        _status->setText(stopped.arg(entry.name, error));
    }
    refresh();
}

void NativeModelsDialog::cancelDownload() {
    endDownload(false);
}

void NativeModelsDialog::endDownload(bool keepParts) {
    if (!downloading()) return;
    _userCancelled = true;
    _keepOnStop = keepParts;
    if (_reply) {
        _reply->abort();  // finished() ends it
        return;
    }
    if (_check) {
        _check->cancel.store(true);   // the check stops at its next piece
        if (!keepParts) {
            // its thread may still hold a part open: the download ends when it reports, a moment later
            _status->setText(tr("Stopping..."));
            return;
        }
        _check.reset();   // nothing is removed: no need to wait for it
    }
    finishDownload(keepParts ? tr("the window was closed") : tr("cancelled"), keepParts);
}

bool NativeModelsDialog::modelsInUse(const QString &title) {
    GeneratorService *generator = GeneratorService::instance();
    TranscribeService *transcriber = TranscribeService::instance();
    if (!generator->isBusy() && !generator->isWindingDown() && !transcriber->isBusy()
        && !transcriber->isWindingDown()) {
        return false;
    }
    QMessageBox::information(this, title,
                             tr("A generation or a transcription is running and may be reading the model's files - "
                                "try again when it is done."));
    return true;
}

void NativeModelsDialog::deleteModel() {
    const Row *row = currentRow();
    if (!row || row->own || downloading()) return;
    const NativeModels::CatalogEntry entry = row->entry;
    const QString folder = NativeModels::folderOf(entry);
    // only ever inside the models folder
    if (!NativeModels::isInside(NativeModels::modelsRoot(), folder)) return;
    if (!NativeModels::checkFolder(folder).isEmpty()) {
        deletePartial(entry);
        return;
    }
    if (NativeModels::isBeingDownloaded(folder)) return;   // the button is off then
    if (modelsInUse(tr("Delete model"))) return;
    if (QMessageBox::question(this, tr("Delete model"),
                              tr("Delete %1 (%2) from this PC? You can download it again later.")
                                  .arg(entry.name, sizeText(onnxMegabytes(folder))))
        != QMessageBox::Yes) {
        return;
    }
    // asked again: while the question was open, a run (a tool call) or another window's
    // download may have started on these files
    if (NativeModels::isBeingDownloaded(folder) || modelsInUse(tr("Delete model"))) return;
    // A model that ran keeps its files open and its memory in use until it is let go: the
    // models inside the editor are released first (they load again on their next run).
    GeneratorService::instance()->releaseModels();
    _status->setText(QDir(folder).removeRecursively()
                         ? tr("%1 deleted.").arg(entry.name)
                         : tr("Could not delete everything in %1 - is the model still in use (another editor "
                              "window)?").arg(QDir::toNativeSeparators(folder)));
    NativeModels::instance()->notifyChanged();
    refresh();
}

void NativeModelsDialog::deletePartial(const NativeModels::CatalogEntry &entry) {
    const QString folder = NativeModels::folderOf(entry);
    if (!NativeModels::isInside(NativeModels::modelsRoot(), folder) || !QDir(folder).exists()) return;
    if (NativeModels::isBeingDownloaded(folder)) return;   // the button is off then
    if (QMessageBox::question(this, tr("Delete partial download"),
                              tr("Delete the partly downloaded files of %1 (%2)? A later Download starts from the "
                                 "beginning.").arg(entry.name, sizeText(qMax<qint64>(1, folderMegabytes(folder)))))
        != QMessageBox::Yes) {
        return;
    }
    // another window may have taken the download up again while the question was open
    if (NativeModels::isBeingDownloaded(folder)) {
        _status->setText(tr("%1 is being downloaded by another window - nothing was deleted.").arg(entry.name));
        refresh();
        return;
    }
    _status->setText(QDir(folder).removeRecursively()
                         ? tr("The partial download of %1 was deleted.").arg(entry.name)
                         : tr("Could not delete everything in %1.").arg(QDir::toNativeSeparators(folder)));
    NativeModels::instance()->notifyChanged();
    refresh();
}

void NativeModelsDialog::addFolder() {
    if (!NativeRuntime::built()) return;   // the button is off then
    const QString dir = QFileDialog::getExistingDirectory(
        this, tr("Folder of an ONNX model (midi-composer, Orpheus, MuScriptor, Beat This!)"));
    if (dir.isEmpty()) return;
    const QString why = NativeModels::instance()->addCustomFolder(dir);
    if (!why.isEmpty()) {
        QMessageBox::warning(this, tr("Not a usable model"), why);
        return;
    }
    const NativeModels::Family family = NativeModels::familyOf(dir);
    noteInstalled(dir);
    // the name the lists give it (numbered when another folder of the same name came first)
    QString name = NativeModels::ownName(dir, {});
    const QString wanted = QDir::cleanPath(QDir(dir).absolutePath());
    for (const NativeModels::Model &m : NativeModels::installed()) {
        if (QDir::cleanPath(QDir(m.folder).absolutePath()).compare(wanted, Qt::CaseInsensitive) == 0) name = m.name;
    }
    _status->setText(family == NativeModels::Family::MuScriptor
                         ? tr("Added - it is \"%1\" in the Transcribe tab.").arg(name)
                     : family == NativeModels::Family::BeatThis
                         ? tr("Added - the Transcribe tab uses it to find tempo and bars.")
                         : tr("Added - it is \"%1\" in the model lists.").arg(name));
    refresh();
}

void NativeModelsDialog::removeFromList() {
    const Row *row = currentRow();
    if (!row || downloading()) return;   // the button is off then
    if (row->own) {
        NativeModels::instance()->removeCustomFolder(row->folder);
        refresh();
        return;
    }
    const NativeModels::CatalogEntry entry = row->entry;
    const bool found = row->found;
    if (!found && entry.builtIn) return;
    // A row that is not installed but holds a broken-off download: once the row is gone nothing
    // would show those files any more, so the user decides about them now.
    const QString folder = NativeModels::folderOf(entry);
    const bool installed = NativeModels::checkFolder(folder).isEmpty();
    if (!installed && NativeModels::isInside(NativeModels::modelsRoot(), folder) && QDir(folder).exists()
        && holdsFiles(folder) && !NativeModels::isBeingDownloaded(folder)) {
        const auto answer = QMessageBox::question(
            this, tr("Remove from list"),
            tr("%1 has a partial download (%2). Delete those files as well?")
                .arg(entry.name, sizeText(qMax<qint64>(1, folderMegabytes(folder)))),
            QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel, QMessageBox::Yes);
        if (answer == QMessageBox::Cancel) return;
        // (not when another window took the download up again while the question was open)
        if (answer == QMessageBox::Yes && !NativeModels::isBeingDownloaded(folder)) QDir(folder).removeRecursively();
    }
    // one click takes it out: a repo that was found and then saved would come back as a found row
    for (int i = int(_found.size()) - 1; i >= 0; --i)
        if (_found[i].compare(entry.repo, Qt::CaseInsensitive) == 0) _found.removeAt(i);
    if (!found) NativeModels::instance()->removeRepo(entry.repo);
    refresh();
}

void NativeModelsDialog::openPage() {
    const Row *row = currentRow();
    if (row && !row->own) QDesktopServices::openUrl(QUrl(QStringLiteral("https://huggingface.co/") + row->entry.repo));
}

void NativeModelsDialog::openFolder() {
    const Row *row = currentRow();
    const QString folder = row && QDir(row->folder).exists() ? row->folder : NativeModels::modelsRoot();
    QDir().mkpath(folder);
    QDesktopServices::openUrl(QUrl::fromLocalFile(folder));
}

QCheckBox *NativeModelsDialog::deviceBox(QWidget *parent) {
    auto *box = new QCheckBox(tr("GPU"), parent);
    box->setProperty("checkedOnce", false);
    {
        const QSignalBlocker block(box);
        box->setChecked(AppPaths::settings()->value(QStringLiteral("Generator/native_device")).toString()
                        == QLatin1String("cuda"));
    }
    box->setToolTip(tr("Native models on the graphics card (CUDA) instead of the processor."));
    connect(box, &QCheckBox::toggled, box, [box](bool on) {
        if (on) {
            const NativeDevice::CudaStatus status = NativeDevice::check(!box->property("checkedOnce").toBool());
            box->setProperty("checkedOnce", true);
            if (!status.usable) {
                const QSignalBlocker block(box);
                box->setChecked(false);
                refreshDeviceBox(box);
                QMessageBox::information(box->window(), tr("Graphics card"),
                                         status.summary() + QStringLiteral("\n\n") + NativeDevice::installHint());
                return;
            }
        }
        NativeDevice::setPreferred(on ? NativeDevice::Device::Cuda : NativeDevice::Device::Cpu);
    });
    connect(NativeModels::instance(), &NativeModels::changed, box, [box]() {
        if (box->property("checkedOnce").toBool()) refreshDeviceBox(box);
    });
    return box;
}

void NativeModelsDialog::refreshDeviceBox(QCheckBox *box, bool recheck) {
    if (!box) return;
    const NativeDevice::CudaStatus status = NativeDevice::check(recheck);
    box->setProperty("checkedOnce", true);
    const QSignalBlocker block(box);
    box->setChecked(NativeDevice::preferred() == NativeDevice::Device::Cuda);
    box->setEnabled(status.usable || box->isChecked());
    box->setToolTip(status.usable
                        ? tr("Native models on the graphics card: %1.\nOff: on the processor.").arg(status.summary())
                        : status.summary() + QStringLiteral("\n\n") + NativeDevice::installHint());
}
