/*
 * MidiEditor AI
 *
 * LanguagesDialog - the interface languages offered for this editor version
 * (Phase 54), opened from Settings > Appearance > Languages...
 *
 * Lists what the release tagged v<this version> offers (its languages.json,
 * see LanguageManifest) and what lies in the languages folder: each language
 * by its own name, how complete it is, its size and whether it is installed,
 * available, has an update or was installed by hand. Download, Remove, Open
 * folder.
 *
 * The list is asked for when the dialog opens; a language is downloaded only
 * on Download. Each file goes to <name>.part, is checked against the size and
 * SHA-256 of the list and only then renamed; on any failure every .part of
 * that download is removed. Offline, or no list for this version: the dialog
 * says so and still shows what is installed.
 */

#ifndef LANGUAGESDIALOG_H_
#define LANGUAGESDIALOG_H_

#include <QDialog>
#include <QPointer>
#include <QStringList>

#include "../LanguageManifest.h"

class QFile;
class QLabel;
class QNetworkAccessManager;
class QNetworkReply;
class QProgressBar;
class QPushButton;
class QTreeWidget;

class LanguagesDialog : public QDialog {
    Q_OBJECT

public:
    explicit LanguagesDialog(QWidget *parent = nullptr);
    ~LanguagesDialog() override;

signals:
    /** A language was downloaded and is in the languages folder. */
    void languageInstalled(const QString &locale);
    /** A language's files were removed from the languages folder. */
    void languageRemoved(const QString &locale);

public slots:
    void reject() override;

private:
    QNetworkReply *startGet(const QUrl &url, qint64 cap);
    void takeData(QNetworkReply *reply);
    void fetchManifest();
    void manifestFinished(QNetworkReply *reply);
    void refresh();
    void updateButtons();
    QString selectedLocale() const;
    QString displayName(const QString &locale) const;

    void startDownload();
    void downloadNextFile();
    void fileFinished(QNetworkReply *reply);
    void finishDownload(const QString &error);
    void removeParts();

    void removeSelected();
    void openFolder();

    QNetworkAccessManager *_network = nullptr;
    QTreeWidget *_list = nullptr;
    QLabel *_note = nullptr;
    QLabel *_status = nullptr;
    QProgressBar *_progress = nullptr;
    QPushButton *_downloadButton = nullptr;
    QPushButton *_removeButton = nullptr;
    QPushButton *_openFolderButton = nullptr;

    QString _version;
    QString _dir;
    bool _haveManifest = false;
    LanguageManifest::Manifest _manifest;
    QList<LanguageManifest::InstalledFile> _installed;

    // the request in flight (the list or one file of a download)
    QPointer<QNetworkReply> _reply;
    QByteArray _buffer;          // the list
    qint64 _cap = 0;             // the most bytes the answer may have
    qint64 _received = 0;
    bool _overCap = false;
    bool _redirectRefused = false;
    bool _writeFailed = false;

    // the download in progress
    bool _downloading = false;
    LanguageManifest::Language _target;
    QList<LanguageManifest::File> _queue;
    QStringList _parts;          // every .part this download wrote (full paths)
    QFile *_file = nullptr;
    qint64 _bytesBefore = 0;
};

#endif // LANGUAGESDIALOG_H_
