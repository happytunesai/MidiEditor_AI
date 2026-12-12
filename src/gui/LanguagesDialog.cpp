/*
 * MidiEditor AI
 *
 * LanguagesDialog - see LanguagesDialog.h.
 */

#include "LanguagesDialog.h"

#include "../AppLanguage.h"

#include <QCoreApplication>
#include <QDesktopServices>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLocale>
#include <QMessageBox>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QProgressBar>
#include <QPushButton>
#include <QTreeWidget>
#include <QUrl>
#include <QVBoxLayout>

#include <utility>

using namespace LanguageManifest;

namespace {

enum Roles { LocaleRole = Qt::UserRole, StateRole, OfferedRole, InstalledRole };

constexpr int kTimeoutMs = 30000;
constexpr int kMaxRedirects = 5;

int httpStatus(QNetworkReply *reply) {
    return reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
}

} // namespace

LanguagesDialog::LanguagesDialog(QWidget *parent)
    : QDialog(parent) {
    setWindowTitle(tr("Languages"));
    setMinimumSize(600, 380);
    _version = QCoreApplication::applicationVersion();
    _dir = AppLanguage::languagesDir();
    _network = new QNetworkAccessManager(this);

    auto *layout = new QVBoxLayout(this);
    auto *intro = new QLabel(tr("English is built in. Other languages are downloaded here when you want them. "
                                "A downloaded language is chosen in the Language list and is used after a "
                                "restart of the editor."),
                             this);
    intro->setWordWrap(true);
    layout->addWidget(intro);

    _note = new QLabel(this);
    _note->setWordWrap(true);
    layout->addWidget(_note);

    _list = new QTreeWidget(this);
    _list->setColumnCount(4);
    _list->setHeaderLabels({tr("Language"), tr("Texts"), tr("Size"), tr("Status")});
    _list->setRootIsDecorated(false);
    _list->setSelectionMode(QAbstractItemView::SingleSelection);
    _list->setAllColumnsShowFocus(true);
    _list->header()->setStretchLastSection(false);
    _list->header()->setSectionResizeMode(0, QHeaderView::Stretch);
    for (int column = 1; column < 4; ++column) {
        _list->header()->setSectionResizeMode(column, QHeaderView::ResizeToContents);
    }
    layout->addWidget(_list, 1);

    _progress = new QProgressBar(this);
    _progress->setRange(0, 1000);
    _progress->setVisible(false);
    layout->addWidget(_progress);

    _status = new QLabel(this);
    _status->setWordWrap(true);
    layout->addWidget(_status);

    auto *buttons = new QHBoxLayout();
    _downloadButton = new QPushButton(tr("Download"), this);
    _removeButton = new QPushButton(tr("Remove"), this);
    _openFolderButton = new QPushButton(tr("Open folder"), this);
    _openFolderButton->setToolTip(QDir::toNativeSeparators(_dir));
    auto *closeButton = new QPushButton(tr("Close"), this);
    buttons->addWidget(_downloadButton);
    buttons->addWidget(_removeButton);
    buttons->addWidget(_openFolderButton);
    buttons->addStretch(1);
    buttons->addWidget(closeButton);
    layout->addLayout(buttons);

    connect(_list, &QTreeWidget::itemSelectionChanged, this, &LanguagesDialog::updateButtons);
    connect(_downloadButton, &QPushButton::clicked, this, &LanguagesDialog::startDownload);
    connect(_removeButton, &QPushButton::clicked, this, &LanguagesDialog::removeSelected);
    connect(_openFolderButton, &QPushButton::clicked, this, &LanguagesDialog::openFolder);
    connect(closeButton, &QPushButton::clicked, this, &LanguagesDialog::reject);

    refresh();
    fetchManifest();
}

LanguagesDialog::~LanguagesDialog() {
    // A download still running: nothing of it stays behind
    if (_reply) {
        QNetworkReply *reply = _reply;
        _reply = nullptr;
        reply->abort();
    }
    if (_file) {
        _file->close();
        delete _file;
        _file = nullptr;
    }
    removeParts();
}

void LanguagesDialog::reject() {
    if (_downloading) {
        finishDownload(tr("cancelled"));
    } else if (_reply) {
        QNetworkReply *reply = _reply;
        _reply = nullptr;
        reply->abort();
    }
    QDialog::reject();
}

// --- network ---------------------------------------------------------------------

QNetworkReply *LanguagesDialog::startGet(const QUrl &url, qint64 cap) {
    QNetworkRequest request(url);
    // Every redirect is looked at: GitHub sends a release download on to its
    // asset host, anything else is refused (LanguageManifest::isAllowedRedirect)
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::UserVerifiedRedirectPolicy);
    request.setMaximumRedirectsAllowed(kMaxRedirects);
    request.setHeader(QNetworkRequest::UserAgentHeader, QStringLiteral("MidiEditor AI"));
    request.setTransferTimeout(kTimeoutMs);

    _cap = cap;
    _received = 0;
    _overCap = false;
    _redirectRefused = false;
    _writeFailed = false;
    _buffer.clear();

    QNetworkReply *reply = _network->get(request);
    _reply = reply;
    connect(reply, &QNetworkReply::redirected, this, [this, reply](const QUrl &target) {
        if (reply != _reply) {
            return;
        }
        if (isAllowedRedirect(target)) {
            emit reply->redirectAllowed();
        } else {
            _redirectRefused = true;
            reply->abort();
        }
    });
    connect(reply, &QNetworkReply::metaDataChanged, this, [this, reply]() {
        if (reply != _reply || httpStatus(reply) != 200) {
            return;  // a redirect's own answer has its own length
        }
        const QVariant length = reply->header(QNetworkRequest::ContentLengthHeader);
        if (length.isValid() && length.toLongLong() > _cap) {
            _overCap = true;
            reply->abort();
        }
    });
    connect(reply, &QNetworkReply::readyRead, this, [this, reply]() { takeData(reply); });
    return reply;
}

void LanguagesDialog::takeData(QNetworkReply *reply) {
    if (reply != _reply || !reply->isOpen()) {
        return;
    }
    const QByteArray data = reply->readAll();
    // only a 200 answer is the content: the body of a redirect or of an error page is dropped
    if (data.isEmpty() || httpStatus(reply) != 200) {
        return;
    }
    _received += data.size();
    if (_received > _cap) {
        _overCap = true;
        reply->abort();
        return;
    }
    if (_file) {
        if (_file->write(data) != data.size()) {
            _writeFailed = true;
            reply->abort();
        }
    } else {
        _buffer += data;
    }
}

void LanguagesDialog::fetchManifest() {
    const QUrl url = manifestUrl(_version);
    if (!url.isValid()) {
        _note->setText(tr("This is a development build (version %1): languages are offered for released "
                          "versions only. Languages put into the languages folder by hand are listed below.")
                           .arg(_version));
        return;
    }
    _note->setText(tr("Asking which languages version %1 offers...").arg(_version));
    QNetworkReply *reply = startGet(url, kMaxManifestBytes);
    connect(reply, &QNetworkReply::finished, this, [this, reply]() { manifestFinished(reply); });
}

void LanguagesDialog::manifestFinished(QNetworkReply *reply) {
    reply->deleteLater();
    if (reply != _reply) {
        return;
    }
    takeData(reply);
    _reply = nullptr;
    const int status = httpStatus(reply);
    QString error;
    if (_overCap) {
        error = tr("the list is larger than allowed");
    } else if (_redirectRefused) {
        error = tr("the server sent the request on to a place that is not allowed");
    } else if (status == 404) {
        _note->setText(tr("No languages are offered for version %1 - a version that is not released, or a "
                          "release without languages. Languages put into the languages folder by hand are "
                          "listed below.")
                           .arg(_version));
        return;
    } else if (reply->error() != QNetworkReply::NoError) {
        error = reply->errorString();
    } else if (status != 200) {
        error = tr("the server answered %1").arg(status);
    }
    if (error.isEmpty()) {
        Manifest manifest;
        QString why;
        if (parse(_buffer, _version, &manifest, &why)) {
            _manifest = manifest;
            _haveManifest = true;
            _note->setText(manifest.languages.isEmpty()
                               ? tr("Version %1 offers no other language yet.").arg(_version)
                               : tr("Languages offered for version %1:").arg(_version));
            _buffer.clear();
            refresh();
            return;
        }
        error = tr("the list of languages is not valid (%1)").arg(why);
    }
    _buffer.clear();
    _note->setText(tr("The list of languages could not be loaded: %1. Languages that are installed are "
                      "listed below.")
                       .arg(error));
}

// --- the list ----------------------------------------------------------------------

QString LanguagesDialog::displayName(const QString &locale) const {
    if (_haveManifest) {
        if (const Language *offered = _manifest.find(locale)) {
            return offered->name;
        }
    }
    return AppLanguage::nativeName(locale);
}

void LanguagesDialog::refresh() {
    const QString keep = selectedLocale();
    _installed = scanInstalled(_dir);
    const QList<Row> allRows = rows(_haveManifest ? &_manifest : nullptr, _installed);
    const QString inUse = AppLanguage::installedLocale();

    _list->clear();
    QTreeWidgetItem *select = nullptr;
    for (const Row &row : allRows) {
        auto *item = new QTreeWidgetItem(_list);
        item->setText(0, row.name.isEmpty() ? AppLanguage::nativeName(row.locale) : row.name);
        item->setToolTip(0, row.locale);
        item->setText(1, row.offered ? tr("%L1 of %L2 texts").arg(row.translated).arg(row.total)
                                     : QStringLiteral("-"));
        item->setText(2, row.size > 0 ? QLocale().formattedDataSize(row.size) : QStringLiteral("-"));
        QString state;
        switch (row.state) {
        case State::Available: state = tr("available"); break;
        case State::Installed: state = tr("installed"); break;
        case State::UpdateAvailable: state = tr("update available"); break;
        case State::InstalledByHand: state = tr("installed by hand"); break;
        }
        if (row.installed && row.locale == inUse) {
            state = tr("%1, in use").arg(state);
        }
        item->setText(3, state);
        item->setData(0, LocaleRole, row.locale);
        item->setData(0, StateRole, int(row.state));
        item->setData(0, OfferedRole, row.offered);
        item->setData(0, InstalledRole, row.installed);
        if (row.locale == keep) {
            select = item;
        }
    }
    if (!select && _list->topLevelItemCount() > 0) {
        select = _list->topLevelItem(0);
    }
    if (select) {
        _list->setCurrentItem(select);
    }
    updateButtons();
}

QString LanguagesDialog::selectedLocale() const {
    const QTreeWidgetItem *item = _list ? _list->currentItem() : nullptr;
    return item ? item->data(0, LocaleRole).toString() : QString();
}

void LanguagesDialog::updateButtons() {
    const QTreeWidgetItem *item = _list->currentItem();
    const auto state = item ? State(item->data(0, StateRole).toInt()) : State::Available;
    const bool offered = item && item->data(0, OfferedRole).toBool();
    const bool installed = item && item->data(0, InstalledRole).toBool();
    _downloadButton->setText(state == State::UpdateAvailable ? tr("Update") : tr("Download"));
    _downloadButton->setEnabled(!_downloading && _haveManifest && offered
                                && (state == State::Available || state == State::UpdateAvailable));
    _removeButton->setEnabled(!_downloading && installed);
}

// --- download ----------------------------------------------------------------------

void LanguagesDialog::startDownload() {
    if (_downloading || !_haveManifest) {
        return;
    }
    const Language *offered = _manifest.find(selectedLocale());
    if (!offered) {
        return;
    }
    _target = *offered;
    _queue = offered->files;
    _parts.clear();
    _bytesBefore = 0;
    _downloading = true;
    _status->setText(tr("Downloading %1...").arg(_target.name));
    _progress->setValue(0);
    _progress->setVisible(true);
    updateButtons();
    if (!QDir().mkpath(_dir)) {
        finishDownload(tr("the languages folder %1 cannot be created").arg(QDir::toNativeSeparators(_dir)));
        return;
    }
    downloadNextFile();
}

void LanguagesDialog::downloadNextFile() {
    if (!_downloading) {
        return;
    }
    const QDir dir(_dir);
    if (_queue.isEmpty()) {
        // Every file arrived and passed its check: only now do they take their place,
        // all of them or none (a failure leaves the previous files as they were)
        QStringList names;
        for (const File &f : std::as_const(_target.files)) {
            names << f.name;
        }
        const InstallResult result = installDownloadedFiles(_dir, names);
        QString error;
        switch (result.problem) {
        case InstallProblem::None:
            _parts.clear();
            break;
        case InstallProblem::CannotReplace:
            error = tr("%1 cannot be replaced").arg(result.file);
            break;
        case InstallProblem::CannotWrite:
            error = tr("%1 cannot be written").arg(result.file);
            break;
        }
        finishDownload(error);
        return;
    }
    const File f = _queue.first();
    const QUrl url = assetUrl(_version, f.name);
    if (!url.isValid()) {
        finishDownload(tr("not an allowed file name: %1").arg(f.name));
        return;
    }
    const QString part = dir.filePath(f.name + QStringLiteral(".part"));
    _file = new QFile(part);
    if (!_file->open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        const QString why = _file->errorString();
        delete _file;
        _file = nullptr;
        finishDownload(tr("%1 cannot be written: %2").arg(QDir::toNativeSeparators(part), why));
        return;
    }
    _parts << part;
    QNetworkReply *reply = startGet(url, f.size);
    connect(reply, &QNetworkReply::downloadProgress, this, [this, reply](qint64 received, qint64) {
        if (reply != _reply || httpStatus(reply) != 200) {
            return;
        }
        const qint64 total = qMax<qint64>(1, _target.totalSize());
        _progress->setValue(int(qMin<qint64>(1000, (_bytesBefore + received) * 1000 / total)));
    });
    connect(reply, &QNetworkReply::finished, this, [this, reply]() { fileFinished(reply); });
}

void LanguagesDialog::fileFinished(QNetworkReply *reply) {
    reply->deleteLater();
    if (reply != _reply) {
        return;
    }
    takeData(reply);
    _reply = nullptr;
    if (_file) {
        if (!_file->flush()) {
            _writeFailed = true;
        }
        _file->close();
        delete _file;
        _file = nullptr;
    }
    if (!_downloading || _queue.isEmpty()) {
        return;
    }
    const File f = _queue.first();
    const int status = httpStatus(reply);
    QString error;
    QString why;
    if (_overCap) {
        error = tr("%1 is larger than the list says").arg(f.name);
    } else if (_redirectRefused) {
        error = tr("the server sent the request on to a place that is not allowed");
    } else if (reply->error() != QNetworkReply::NoError) {
        error = reply->errorString();
    } else if (status != 200) {
        error = tr("the server answered %1").arg(status);
    } else if (_writeFailed) {
        error = tr("could not write to the disk");
    } else if (!verifyFile(QDir(_dir).filePath(f.name + QStringLiteral(".part")), f, &why)) {
        error = tr("%1 is not the expected file (%2)").arg(f.name, why);
    }
    if (!error.isEmpty()) {
        finishDownload(error);
        return;
    }
    _bytesBefore += f.size;
    _queue.removeFirst();
    downloadNextFile();
}

void LanguagesDialog::finishDownload(const QString &error) {
    _downloading = false;
    if (_reply) {
        QNetworkReply *reply = _reply;
        _reply = nullptr;  // its finished() is not followed any more
        reply->abort();
    }
    if (_file) {
        _file->close();
        delete _file;
        _file = nullptr;
    }
    removeParts();
    _queue.clear();
    _progress->setVisible(false);
    if (error.isEmpty()) {
        _status->setText(tr("%1 is installed.").arg(_target.name));
        refresh();
        emit languageInstalled(_target.locale);
    } else {
        _status->setText(tr("%1 was not installed: %2").arg(_target.name, error));
        refresh();
    }
}

void LanguagesDialog::removeParts() {
    for (const QString &part : std::as_const(_parts)) {
        QFile::remove(part);
    }
    _parts.clear();
}

// --- remove, folder ------------------------------------------------------------------

void LanguagesDialog::removeSelected() {
    const QString locale = selectedLocale();
    if (locale.isEmpty() || _downloading) {
        return;
    }
    const QString name = displayName(locale);
    if (QMessageBox::question(this, tr("Remove language"), tr("Remove %1 from the languages folder?").arg(name))
        != QMessageBox::Yes) {
        return;
    }
    QStringList failed;
    const QDir dir(_dir);
    for (const QString &file : filesToRemove(locale, _installed)) {
        const QString path = dir.filePath(file);
        if (!QFile::remove(path) && QFileInfo::exists(path)) {
            failed << file;
        }
    }
    if (failed.isEmpty()) {
        _status->setText(tr("%1 was removed.").arg(name));
    } else {
        _status->setText(tr("%1 could not be removed completely: %2").arg(name, failed.join(QStringLiteral(", "))));
    }
    refresh();
    emit languageRemoved(locale);
}

void LanguagesDialog::openFolder() {
    if (!QDir().mkpath(_dir)) {
        _status->setText(tr("The languages folder %1 cannot be created.").arg(QDir::toNativeSeparators(_dir)));
        return;
    }
    QDesktopServices::openUrl(QUrl::fromLocalFile(_dir));
}
