#ifndef TRANSCRIBECHECKDIALOG_H
#define TRANSCRIBECHECKDIALOG_H

/*
 * Audio transcription: "Check Against the Recording" - the comparison of a
 * document with a recording (TranscribeTools::startComparison, the same work
 * as the compare_with_recording tool) as a window of its own, so that it works
 * without an AI provider. Opened from the right-click menu of a transcription's
 * notes (with the clicked selection's measures and track as the scope) and
 * from the Transcribe tab.
 *
 * It reports how many readings have each note, the notes no reading has and
 * the notes several readings heard that are missing - and, when its boxes are
 * ticked, removes and adds them in one undo step. The document it was opened
 * for is the one it edits, whichever tab is in front when a long listening
 * ends. Closing it while it listens cancels the listening (without waiting).
 */

#include "../UiText.h"

#include <QDialog>
#include <QJsonObject>
#include <QList>
#include <QMetaObject>
#include <QPointer>

#include <functional>

class MainWindow;
class MidiFile;
class QCheckBox;
class QComboBox;
class QDoubleSpinBox;
class QLabel;
class QLineEdit;
class QProgressBar;
class QPushButton;
class QSpinBox;
class QTextBrowser;

class TranscribeCheckDialog : public QDialog {
    Q_OBJECT

public:
    TranscribeCheckDialog(MainWindow *mainWindow, QWidget *parent = nullptr);
    ~TranscribeCheckDialog() override;

    /** The document to check and the scope preset (measures 1-based, 0 = from
     *  the start / to the end; \a trackIndex -1 = every track). Ignored while
     *  a check runs: that one keeps its document. */
    void setTarget(MidiFile *document, int fromMeasure, int toMeasure, int trackIndex);
    bool isRunning() const { return static_cast<bool>(_cancel); }

public slots:
    void reject() override;

private:
    void buildUi();
    void fillTracks(int trackIndex);
    void browse();
    void start();
    /** \a shown: the error or why nothing was changed, for a person (the
     *  answer itself is written for a tool, in English). */
    void finish(const QJsonObject &result, const UiText &shown);
    void updateUi();
    void setStatus(const QString &text, bool error = false);
    /** The answer of TranscribeCheck::run() as text for people. */
    static QString reportHtml(const QJsonObject &r, const UiText &notEdited, bool untitled);

    MainWindow *_mainWindow = nullptr;
    QPointer<MidiFile> _document;
    QLabel *_documentLabel = nullptr;
    QLineEdit *_recording = nullptr;
    QSpinBox *_readings = nullptr;
    QSpinBox *_from = nullptr;
    QSpinBox *_to = nullptr;
    QComboBox *_track = nullptr;
    QSpinBox *_tolerance = nullptr;
    QCheckBox *_anyOctave = nullptr;
    QCheckBox *_shiftKnown = nullptr;
    QDoubleSpinBox *_shift = nullptr;
    QCheckBox *_remove = nullptr;
    QSpinBox *_removeBelow = nullptr;
    QCheckBox *_add = nullptr;
    QSpinBox *_addFrom = nullptr;
    QPushButton *_check = nullptr;
    QPushButton *_stop = nullptr;
    QProgressBar *_progress = nullptr;
    QLabel *_status = nullptr;
    QTextBrowser *_report = nullptr;
    /** Set while a check runs: cancels its listening (no-op once it is done). */
    std::function<void()> _cancel;
    /** The service's progress, followed while this dialog's listening runs. */
    QList<QMetaObject::Connection> _progressConnections;
};

#endif // TRANSCRIBECHECKDIALOG_H
