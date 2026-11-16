#include "NativeModelsDialog.h"

#include "NativeDevice.h"

#include "../AppPaths.h"

#include <QCheckBox>
#include <QComboBox>
#include <QDesktopServices>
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

namespace {

QString sizeText(qint64 megabytes) {
    if (megabytes <= 0) return QStringLiteral("?");
    return megabytes >= 1024 ? QStringLiteral("%1 GB").arg(double(megabytes) / 1024.0, 0, 'f', 1)
                             : QStringLiteral("%1 MB").arg(megabytes);
}

qint64 onnxMegabytes(const QString &folder) {
    qint64 bytes = 0;
    // *.data: the weights of a graph that keeps them in a file of their own (decoder.onnx.data)
    for (const QFileInfo &f : QDir(folder).entryInfoList({QStringLiteral("*.onnx"), QStringLiteral("*.data")}, QDir::Files)) {
        bytes += f.size();
    }
    return bytes / (1024 * 1024);
}

constexpr int kMaxCandidates = 30;  // search results checked per search

} // namespace

NativeModelsDialog::NativeModelsDialog(QWidget *parent) : QDialog(parent) {
    setWindowTitle(tr("Native models"));
    resize(820, 520);
    _network = new QNetworkAccessManager(this);

    auto *layout = new QVBoxLayout(this);
    auto *intro = new QLabel(
        tr("Models that run inside the editor, on this PC's processor - no Python, no server, no quota, "
           "nothing leaves the PC. You choose which: they come from their authors' Hugging Face pages "
           "into %1, nothing is downloaded unasked. Sizes, licenses and availability are read live from "
           "Hugging Face. Any midi-composer ONNX export works: search for more, enter a repo id, or add "
           "a folder of your own. Orpheus, the transcription model MuScriptor and its beat tracker are "
           "copies converted for the editor.")
            .arg(QDir::toNativeSeparators(NativeModels::modelsRoot())),
        this);
    intro->setWordWrap(true);
    intro->setTextInteractionFlags(Qt::TextSelectableByMouse);
    layout->addWidget(intro);

    auto *runtimeRow = new QHBoxLayout();
    _runtimeLabel = new QLabel(this);
    _runtimeLabel->setWordWrap(true);
    _runtimeButton = new QPushButton(this);
    _runtimeGpuButton = new QPushButton(this);
    _runtimeGpuButton->setToolTip(tr("For an NVIDIA graphics card: the runtime's GPU build with its CUDA provider. The "
                                     "card also needs a current driver, the CUDA Toolkit 12.x and cuDNN 9 - the GPU box "
                                     "next to \"Models...\" says what is missing."));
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
    searchRow->addWidget(_search, 1);
    searchRow->addWidget(_searchButton);
    layout->addLayout(searchRow);

    _list = new QTreeWidget(this);
    _list->setColumnCount(5);
    _list->setHeaderLabels({tr("Model"), tr("Author"), tr("Size"), tr("License"), tr("Status")});
    _list->setRootIsDecorated(false);
    _list->setUniformRowHeights(true);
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
    layout->addWidget(_progress);
    _status = new QLabel(this);
    _status->setWordWrap(true);
    layout->addWidget(_status);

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
    layout->addLayout(row1);
    auto *row2 = new QHBoxLayout();
    _addButton = new QPushButton(tr("Add folder..."), this);
    _addButton->setToolTip(tr("A folder with model_base.onnx and model_token.onnx (and config.json) of a "
                              "midi-composer-family model - e.g. a smaller quantised copy"));
    _removeButton = new QPushButton(tr("Remove from list"), this);
    _removeButton->setToolTip(tr("Your own folder or a model you added - files on disk stay"));
    _folderButton = new QPushButton(tr("Open folder"), this);
    auto *close = new QPushButton(tr("Close"), this);
    row2->addWidget(_addButton);
    row2->addWidget(_removeButton);
    row2->addWidget(_folderButton);
    row2->addStretch();
    row2->addWidget(close);
    layout->addLayout(row2);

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
    // what arrived stays as .part: the next Download continues there (a cancel removes it)
    if (_file) _file->close();
    if (_checker) _checker->wait();   // it reports to this dialog
}

void NativeModelsDialog::done(int result) {
    if (downloading()) {
        if (QMessageBox::question(this, tr("Download running"), tr("Stop the download?")) != QMessageBox::Yes) {
            return;
        }
        cancelDownload();
    }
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
    const bool installed = NativeModels::checkFolder(row.folder).isEmpty();
    if (_infoError.contains(key)) {
        return installed ? tr("installed (no longer on Hugging Face)") : _infoError.value(key);
    }
    if (installed) return tr("installed");
    if (!_info.contains(key)) return tr("checking...");
    const NativeModels::RepoInfo &info = _info[key];
    if (info.gated) return tr("gated - request access on its page");
    if (!NativeModels::isAvailable(row.entry, info)) {
        return row.entry.files.isEmpty() ? tr("no ONNX export") : tr("not complete on Hugging Face");
    }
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
    _rows = listed + _rows;
    for (const QString &folder : NativeModels::customFolders()) {
        Row row;
        row.own = true;
        row.folder = folder;
        _rows << row;
    }
    for (const Row &row : _rows) {
        auto *item = new QTreeWidgetItem(_list);
        if (row.own) {
            item->setText(0, QFileInfo(QDir::cleanPath(row.folder)).fileName());
            item->setText(1, tr("your folder"));
            item->setText(2, sizeText(onnxMegabytes(row.folder)));
            item->setText(3, QStringLiteral("-"));
            item->setToolTip(0, QDir::toNativeSeparators(row.folder));
        } else {
            const QString key = row.entry.repo.toLower();
            const bool known = _info.contains(key);
            const NativeModels::RepoInfo info = _info.value(key);
            item->setText(0, row.entry.name);
            item->setText(1, row.entry.author);
            const qint64 bytes = NativeModels::downloadBytes(row.entry, info);
            item->setText(2, sizeText(known && bytes > 0 ? bytes >> 20 : row.entry.sizeMB));
            item->setText(3, known ? (info.license.isEmpty() ? tr("none stated") : info.license) : row.entry.license);
            item->setToolTip(0, row.entry.description);
            if (!known && !_infoError.contains(key) && !_asking.contains(key)) fetchInfo(row.entry.repo);
        }
        item->setText(4, statusOf(row));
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
    for (int c = 0; c < 4; ++c) _list->resizeColumnToContents(c);
    updateButtons();
}

void NativeModelsDialog::fetchInfo(const QString &repo) {
    const QString key = repo.toLower();
    _asking.insert(key);
    QNetworkReply *reply = get(NativeModels::hubModelUrl(repo));
    connect(reply, &QNetworkReply::finished, this, [this, reply, key]() {
        reply->deleteLater();
        _asking.remove(key);
        const int status = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        if (status == 401 || status == 404) {
            // the Hub answers a removed (or private) repo like this
            _infoError.insert(key, tr("not on Hugging Face anymore"));
        } else if (reply->error() != QNetworkReply::NoError) {
            _infoError.insert(key, tr("offline? (%1)").arg(reply->errorString()));
        } else {
            _info.insert(key, NativeModels::parseRepoInfo(QJsonDocument::fromJson(reply->readAll()).object()));
        }
        refresh();
    });
}

void NativeModelsDialog::search() {
    const QString text = _search->text().trimmed();
    if (text.isEmpty() || _searchPending > 0) return;
    if (NativeModels::isRepoId(text)) {
        _status->setText(tr("Checking %1...").arg(text));
        checkCandidate(text, true);
        return;
    }
    _searchButton->setEnabled(false);
    _status->setText(tr("Searching Hugging Face for \"%1\"...").arg(text));
    QNetworkReply *reply = get(NativeModels::hubSearchUrl(text));
    connect(reply, &QNetworkReply::finished, this, [this, reply, text]() {
        reply->deleteLater();
        _searchButton->setEnabled(true);
        if (reply->error() != QNetworkReply::NoError) {
            _status->setText(tr("Search failed: %1").arg(reply->errorString()));
            return;
        }
        QStringList candidates;
        const QList<NativeModels::CatalogEntry> entries = NativeModels::catalog();
        for (const QString &id : NativeModels::parseSearch(reply->readAll())) {
            bool known = _found.contains(id, Qt::CaseInsensitive);
            for (const auto &e : entries) known = known || e.repo.compare(id, Qt::CaseInsensitive) == 0;
            if (!known) candidates << id;
            if (candidates.size() >= kMaxCandidates) break;
        }
        if (candidates.isEmpty()) {
            _status->setText(tr("No other models for \"%1\".").arg(text));
            return;
        }
        _status->setText(tr("Checking %n model(s) for an ONNX export...", nullptr, int(candidates.size())));
        for (const QString &id : candidates) checkCandidate(id, false);
    });
}

void NativeModelsDialog::checkCandidate(const QString &repo, bool entered) {
    ++_searchPending;
    auto finishOne = [this]() {
        if (--_searchPending == 0) {
            _status->setText(_found.isEmpty() ? tr("No compatible model found (it needs onnx/model_base.onnx, "
                                                   "onnx/model_token.onnx and the v2 tokenizer).")
                                              : tr("%n compatible model(s) found - select one to download.",
                                                   nullptr, int(_found.size())));
            refresh();
        }
    };
    QNetworkReply *reply = get(NativeModels::hubModelUrl(repo));
    connect(reply, &QNetworkReply::finished, this, [this, reply, repo, entered, finishOne]() {
        reply->deleteLater();
        const NativeModels::RepoInfo info = reply->error() == QNetworkReply::NoError
            ? NativeModels::parseRepoInfo(QJsonDocument::fromJson(reply->readAll()).object())
            : NativeModels::RepoInfo();
        if (!info.ok || !info.compatible) {
            if (entered) {
                QMessageBox::information(this, tr("Not usable"),
                                         info.ok ? tr("%1 has no ONNX export (onnx/model_base.onnx and "
                                                      "onnx/model_token.onnx).").arg(repo)
                                                 : tr("%1 was not found on Hugging Face.").arg(repo));
            }
            finishOne();
            return;
        }
        auto accept = [this, info, entered]() {
            _info.insert(info.repo.toLower(), info);
            if (entered) {
                bool listed = false;
                for (const auto &e : NativeModels::catalog()) {
                    listed = listed || e.repo.compare(info.repo, Qt::CaseInsensitive) == 0;
                }
                if (!listed) NativeModels::instance()->addRepo(info.repo);
                _selectRepo = info.repo;  // ready to download
            } else if (!_found.contains(info.repo, Qt::CaseInsensitive)) {
                _found << info.repo;
            }
        };
        if (!info.hasConfig) {  // fine-tunes reuse their base's (v2) tokenizer
            accept();
            finishOne();
            return;
        }
        QNetworkReply *config = get(NativeModels::fileUrl(info.repo, QStringLiteral("config.json")));
        connect(config, &QNetworkReply::finished, this, [this, config, info, entered, accept, finishOne]() {
            config->deleteLater();
            const QString version = NativeModels::tokenizerVersionOf(config->readAll());
            if (version.isEmpty() || version == QLatin1String("v2")) {
                accept();
            } else if (entered) {
                QMessageBox::information(this, tr("Not usable"),
                                         tr("%1 uses tokenizer %2 - only v2 models run natively.").arg(info.repo, version));
            }
            finishOne();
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
    _runtimeLabel->setText(text);
    _runtimeButton->setText(tr("Download runtime (%1)").arg(sizeText(qMax<qint64>(1, cpu.bytes() >> 20))));
    _runtimeGpuButton->setText(s.installed == NativeRuntime::Kind::None
                                   ? tr("With graphics card support (%1)").arg(sizeText(gpu.bytes() >> 20))
                                   : tr("Add graphics card support (%1)").arg(sizeText(gpu.bytes() >> 20)));
    _runtimeButton->setVisible(offerCpu);
    _runtimeGpuButton->setVisible(offerGpu);
    _runtimeButton->setEnabled(!busy);
    _runtimeGpuButton->setEnabled(!busy);
}

QString NativeModelsDialog::downloadFolder() const {
    return _runtime.isValid() ? NativeRuntime::folderOf(_runtime.kind) : NativeModels::folderOf(_downloading);
}

void NativeModelsDialog::downloadRuntime(NativeRuntime::Kind kind) {
    if (downloading()) return;
    const NativeRuntime::Package package = NativeRuntime::package(kind);
    if (!package.isValid()) return;
    const QString folder = NativeRuntime::folderOf(kind);
    if (!QDir().mkpath(folder)) {
        QMessageBox::warning(this, tr("Download"), tr("Could not create %1.").arg(QDir::toNativeSeparators(folder)));
        return;
    }
    const QStorageInfo storage(folder);
    if (storage.isValid() && storage.bytesAvailable() < package.bytes() * 11 / 10) {
        QMessageBox::warning(this, tr("Download"),
                             tr("Not enough disk space: %1 needed, %2 free.")
                                 .arg(sizeText(package.bytes() * 11 / 10 >> 20), sizeText(storage.bytesAvailable() >> 20)));
        return;
    }
    _runtime = package;
    _downloading = NativeModels::CatalogEntry();
    _downloading.id = QStringLiteral("onnxruntime");
    _downloading.name = kind == NativeRuntime::Kind::Gpu ? tr("ONNX Runtime with graphics card support")
                                                         : tr("ONNX Runtime");
    QList<NativeModels::DownloadFile> plan;
    for (const NativeRuntime::File &f : package.files) {
        NativeModels::DownloadFile d;
        d.url = NativeRuntime::fileUrl(f);
        d.target = QDir(folder).filePath(f.name);
        d.bytes = f.bytes;
        d.sha256 = f.sha256;   // executable code: only the very file the editor was built to expect
        plan << d;
    }
    beginFiles(plan, package.bytes(), tr("Downloading %1...").arg(_downloading.name));
}

void NativeModelsDialog::beginFiles(const QList<NativeModels::DownloadFile> &plan, qint64 totalBytes,
                                    const QString &status) {
    ++_serial;
    _queue = plan;
    _fetched.clear();
    _bytesBefore = 0;
    _bytesTotal = totalBytes;
    _retries = 0;
    _userCancelled = false;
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
    const bool downloadable = row && !row->own && !installed && !info.gated
                              && !_infoError.contains(row->entry.repo.toLower())
                              && (!info.ok || NativeModels::isAvailable(row->entry, info));
    _downloadButton->setEnabled(!busy && downloadable);
    _cancelButton->setEnabled(busy);
    _deleteButton->setEnabled(!busy && row && !row->own && installed);
    _pageButton->setEnabled(row && !row->own);
    _addButton->setEnabled(!busy);
    _removeButton->setEnabled(row && (row->own || row->found || (!row->entry.builtIn && !installed)));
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
    if (!row->entry.terms.isEmpty()) {
        text += QLatin1Char(' ') + tr("Its authors' conditions of use are shown before the download.");
    }
    if (info.ok && !info.lastModified.isEmpty()) text += QLatin1Char(' ') + tr("Updated %1.").arg(info.lastModified.left(10));
    if (installed) text += QLatin1Char(' ') + tr("Folder: %1").arg(QDir::toNativeSeparators(row->folder));
    _details->setText(text);
}

void NativeModelsDialog::download() {
    const Row *row = currentRow();
    if (!row || row->own || downloading()) return;
    const NativeModels::CatalogEntry entry = row->entry;
    const NativeModels::RepoInfo info = _info.value(entry.repo.toLower());
    const bool found = row->found;   // the row is gone once a dialog has run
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
            _afterRuntimeInfo = info;
            _afterRuntimeFound = found;
            downloadRuntime(NativeRuntime::Kind::Cpu);
            if (!downloading()) _afterRuntime = NativeModels::CatalogEntry();  // it did not start
            return;
        }
    }
    startDownload(entry, info, found);
}

void NativeModelsDialog::startDownload(const NativeModels::CatalogEntry &entry, const NativeModels::RepoInfo &info,
                                       bool found) {
    const QString folder = NativeModels::folderOf(entry);
    if (!QDir().mkpath(folder)) {
        QMessageBox::warning(this, tr("Download"), tr("Could not create %1.").arg(QDir::toNativeSeparators(folder)));
        return;
    }
    const qint64 known = NativeModels::downloadBytes(entry, info);
    _bytesTotal = known > 0 ? known : qint64(entry.sizeMB) * 1024 * 1024;
    const QStorageInfo storage(folder);
    if (storage.isValid() && _bytesTotal > 0 && storage.bytesAvailable() < _bytesTotal * 11 / 10) {
        QMessageBox::warning(this, tr("Download"),
                             tr("Not enough disk space: %1 needed, %2 free.")
                                 .arg(sizeText(_bytesTotal * 11 / 10 >> 20), sizeText(storage.bytesAvailable() >> 20)));
        return;
    }
    if (found || !entry.builtIn) NativeModels::instance()->addRepo(entry.repo);  // it stays in the list
    _downloading = entry;
    _downloading.hasConfig = info.ok ? info.hasConfig : entry.hasConfig;
    beginFiles(NativeModels::downloadPlan(_downloading, info, _downloading.hasConfig, folder), _bytesTotal,
               tr("Downloading %1 from huggingface.co/%2...").arg(entry.name, entry.repo));
}

QString NativeModelsDialog::whereUsed(const NativeModels::CatalogEntry &entry) {
    switch (entry.family) {
    case NativeModels::Family::MuScriptor:
        return tr("It is \"%1\" in the Transcribe tab.").arg(NativeModels::displayName(entry));
    case NativeModels::Family::BeatThis:
        return tr("The Transcribe tab uses it to find tempo and bars.");
    default:
        return tr("It is \"%1\" in the model lists.").arg(NativeModels::displayName(entry));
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
    _rangeChecked = false;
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
    connect(reply, &QNetworkReply::readyRead, this, [this, reply]() {
        if (!_file) return;
        if (!_rangeChecked) {
            _rangeChecked = true;
            // a server that ignores the range sends the whole file: start the part over
            if (_fileOffset > 0 && reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt() == 200) {
                _file->resize(0);
                _fileOffset = 0;
            }
        }
        const QByteArray data = reply->readAll();
        if (_file->write(data) != data.size()) {
            _writeFailed = true;
            reply->abort();
        }
    });
    connect(reply, &QNetworkReply::downloadProgress, this, [this](qint64 received, qint64) {
        const qint64 now = _bytesBefore + _fileOffset + received;
        _progress->setValue(int(qMin<qint64>(1000, now * 1000 / qMax<qint64>(1, _bytesTotal))));
        _status->setText(tr("Downloading %1: %2 of %3").arg(_downloading.name, sizeText(now >> 20), sizeText(_bytesTotal >> 20)));
    });
    connect(reply, &QNetworkReply::finished, this, [this, reply, part, serial]() {
        reply->deleteLater();
        if (serial != _serial) return;
        _reply = nullptr;
        if (_file) {
            if (reply->bytesAvailable() > 0) {
                const QByteArray rest = reply->readAll();
                if (_file->write(rest) != rest.size()) _writeFailed = true;
            }
            if (!_file->flush()) _writeFailed = true;
            _file->close();
            delete _file;
            _file = nullptr;
        }
        if (_userCancelled) {
            finishDownload(tr("cancelled"));
            return;
        }
        if (_writeFailed) {
            finishDownload(tr("could not write to the disk"), true);
            return;
        }
        const int status = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        if (status == 416 && _retries < kMaxRetries) {
            // the part does not fit the file on the server (it changed): from the start
            ++_retries;
            QFile::remove(part);
            downloadNext();
            return;
        }
        if (reply->error() != QNetworkReply::NoError) {
            if (NativeModels::isRetryable(int(reply->error()), status) && _retries < kMaxRetries) {
                ++_retries;
                _status->setText(tr("The connection broke off (%1) - trying again in %2 s (%3 of %4)...")
                                     .arg(reply->errorString()).arg(2 * _retries).arg(_retries).arg(kMaxRetries));
                QTimer::singleShot(2000 * _retries, this, [this, serial]() {
                    if (serial == _serial && downloading() && !_reply && !_userCancelled) downloadNext();
                });
                return;
            }
            finishDownload(reply->errorString(), true);
            return;
        }
        _retries = 0;
        _bytesBefore += QFileInfo(part).size();
        _fetched << _queue.takeFirst();
        downloadNext();
    });
}

void NativeModelsDialog::checkDownload() {
    // reading a few hundred MB once more takes seconds: not on the window's thread
    const QList<NativeModels::DownloadFile> files = _fetched;
    const int serial = _serial;
    _status->setText(tr("Checking %1...").arg(_downloading.name));
    _progress->setRange(0, 0);  // busy
    QThread *checker = QThread::create([this, files, serial]() {
        QString bad;
        for (const NativeModels::DownloadFile &f : files) {
            bad = NativeModels::checkDownloaded(f.target + QStringLiteral(".part"), f);
            if (!bad.isEmpty()) break;
        }
        QMetaObject::invokeMethod(this, [this, bad, serial]() {
            if (serial != _serial || !downloading()) return;
            if (_userCancelled) {
                finishDownload(tr("cancelled"));
            } else if (!bad.isEmpty()) {
                // a part that is not the file must not stay for a continuation
                finishDownload(tr("the download is not the expected file (%1) - Download fetches it again").arg(bad));
            } else {
                finishDownload(QString());
            }
        }, Qt::QueuedConnection);
    });
    connect(checker, &QThread::finished, checker, &QObject::deleteLater);
    _checker = checker;
    checker->start(QThread::LowPriority);
}

void NativeModelsDialog::finishDownload(const QString &failure, bool keepParts) {
    const NativeModels::CatalogEntry entry = _downloading;
    const NativeRuntime::Package runtime = _runtime;
    const QList<NativeModels::DownloadFile> fetched = _fetched;
    QString error = failure;
    const QString folder = downloadFolder();
    if (error.isEmpty()) {
        // complete and checked: the .part files become the model
        for (const NativeModels::DownloadFile &f : fetched) {
            const QString part = f.target + QStringLiteral(".part");
            QFile::remove(f.target);
            if (!QFile::rename(part, f.target)) {
                error = tr("could not rename %1").arg(QDir::toNativeSeparators(part));
                break;
            }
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
        keepParts = false;
    }
    if (!error.isEmpty() && !keepParts) {
        QDir dir(folder);
        for (const QString &part : dir.entryList({QStringLiteral("*.part")}, QDir::Files)) dir.remove(part);
        if (dir.exists() && dir.isEmpty()) QDir().rmdir(folder);
    }
    ++_serial;
    _queue.clear();
    _fetched.clear();
    _downloading = NativeModels::CatalogEntry();
    _runtime = NativeRuntime::Package();
    _userCancelled = false;
    _retries = 0;
    _progress->setRange(0, 1000);
    _progress->setVisible(false);
    const QString stopped = keepParts ? tr("Download of %1 stopped: %2. Download continues where it stopped.")
                                      : tr("Download of %1 stopped: %2");
    if (runtime.isValid()) {
        const NativeModels::CatalogEntry next = _afterRuntime;
        _afterRuntime = NativeModels::CatalogEntry();
        if (!error.isEmpty()) {
            _status->setText(stopped.arg(entry.name, error));
            refresh();
            return;
        }
        NativeDevice::check(true);   // the graphics card may be usable now
        _status->setText(tr("%1 is installed.").arg(entry.name));
        NativeModels::instance()->notifyChanged();
        refresh();
        if (!next.id.isEmpty()) startDownload(next, _afterRuntimeInfo, _afterRuntimeFound);
        return;
    }
    if (error.isEmpty()) {
        _status->setText(tr("%1 is installed.").arg(entry.name) + QLatin1Char(' ') + whereUsed(entry));
        noteInstalled(folder);
        NativeModels::instance()->notifyChanged();
    } else {
        _status->setText(stopped.arg(entry.name, error));
    }
    refresh();
}

void NativeModelsDialog::cancelDownload() {
    if (!downloading()) return;
    _userCancelled = true;
    if (_reply) {
        _reply->abort();  // finished() ends it
    } else if (!_checker) {
        finishDownload(tr("cancelled"));  // waiting to try again
    }
    // a running check ends it when it reports
}

void NativeModelsDialog::deleteModel() {
    const Row *row = currentRow();
    if (!row || row->own) return;
    const NativeModels::CatalogEntry entry = row->entry;
    const QString folder = NativeModels::folderOf(entry);
    // only ever inside the models folder
    const QString root = QDir::cleanPath(NativeModels::modelsRoot()) + QLatin1Char('/');
    if (!QDir::cleanPath(folder).startsWith(root)) return;
    if (QMessageBox::question(this, tr("Delete model"),
                              tr("Delete %1 (%2) from this PC? You can download it again later.")
                                  .arg(entry.name, sizeText(onnxMegabytes(folder))))
        != QMessageBox::Yes) {
        return;
    }
    _status->setText(QDir(folder).removeRecursively()
                         ? tr("%1 deleted.").arg(entry.name)
                         : tr("Could not delete everything in %1 - is the model still in use?")
                               .arg(QDir::toNativeSeparators(folder)));
    NativeModels::instance()->notifyChanged();
    refresh();
}

void NativeModelsDialog::addFolder() {
    const QString dir = QFileDialog::getExistingDirectory(this, tr("Folder of a midi-composer ONNX model"));
    if (dir.isEmpty()) return;
    const QString why = NativeModels::instance()->addCustomFolder(dir);
    if (!why.isEmpty()) {
        QMessageBox::warning(this, tr("Not a usable model"), why);
        return;
    }
    const NativeModels::Family family = NativeModels::familyOf(dir);
    noteInstalled(dir);
    _status->setText(family == NativeModels::Family::MuScriptor
                         ? tr("Added - it is \"%1\" in the Transcribe tab.").arg(NativeModels::ownName(dir, {}))
                     : family == NativeModels::Family::BeatThis
                         ? tr("Added - the Transcribe tab uses it to find tempo and bars.")
                         : tr("Added - it is \"%1\" in the model lists.").arg(NativeModels::ownName(dir, {})));
    refresh();
}

void NativeModelsDialog::removeFromList() {
    const Row *row = currentRow();
    if (!row) return;
    if (row->own) {
        NativeModels::instance()->removeCustomFolder(row->folder);
    } else if (row->found) {
        _found.removeAll(row->entry.repo);
    } else if (!row->entry.builtIn) {
        NativeModels::instance()->removeRepo(row->entry.repo);
    }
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
