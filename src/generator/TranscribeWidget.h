#ifndef TRANSCRIBEWIDGET_H
#define TRANSCRIBEWIDGET_H

/*
 * Audio transcription: the "Transcribe" tab in the
 * MidiPilot dock - a recording in, a MIDI document out. Pick or drop an audio
 * file, choose the model and (optionally) the instruments to listen for, and
 * the result opens as a new tab. The work is TranscribeService's; this is its
 * panel.
 */

#include "TranscribeService.h"

#include <QString>
#include <QWidget>

class DropOverlay;
class KnobWidget;
class MainWindow;
class QCheckBox;
class QComboBox;
class QDoubleSpinBox;
class QLabel;
class QLineEdit;
class QListWidget;
class QProgressBar;
class QPushButton;
class QRadioButton;

class TranscribeWidget : public QWidget {
    Q_OBJECT

public:
    explicit TranscribeWidget(MainWindow *mainWindow, QWidget *parent = nullptr);

    /** Puts \a path into the file field (a dropped recording) - unless it is
     *  in a format this installation does not read: then the status says so
     *  and names the formats that work. */
    void setAudioFile(const QString &path);
    /** The file dialog; what is chosen there goes into the file field. */
    void browse();
    /** Selects the notes of the transcription's document not every reading had
     *  (its tab comes to the front first when it is not); returns what the tab's
     *  status line then says - for a caller that shows it elsewhere (the piano
     *  roll's right-click entry). */
    QString selectUnsure();

protected:
    /** The file field's tool tip is filled the first time it is asked for. */
    bool eventFilter(QObject *watched, QEvent *event) override;
    void showEvent(QShowEvent *event) override;
    void dragEnterEvent(QDragEnterEvent *event) override;
    void dragLeaveEvent(QDragLeaveEvent *event) override;
    void dropEvent(QDropEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    void buildUi();
    void loadSettings();
    /** A job a tool started (MidiPilot, an MCP client): the tab shows its recording,
     *  model and options, as if they had been chosen here - not saved as the
     *  tab's own settings unless Transcribe is pressed with them. */
    void showRequest(const TranscribeService::Request &request);
    void saveSettings();
    void rebuildModels();
    /** The guided first set-up: offers to download what a transcription
     *  needs (the runtime, the model to start with, the beat tracker) and
     *  does it. \a automatic: offered by the tab itself, once - not again
     *  after that, whatever the answer was. */
    void offerSetup(bool automatic);
    bool _setupAsking = false;  ///< the offer or the set-up is open
    /** The drop target over the whole tab while a file is dragged over it: the tab
     *  frosted behind it, the file's name, or why it cannot be read. */
    void showDropOverlay(const QString &path);
    void hideDropOverlay();
    DropOverlay *_dropOverlay = nullptr;
    void updateUi();
    void start();
    void onFinished();
    void openResult();
    void useFoundInstruments();
    void setStatus(const QString &text, bool error = false);
    QStringList checkedInstruments() const;
    /** Where the transcription runs, under the model row (only while the tab
     *  is visible: naming it can run the graphics card check). */
    void updateDeviceInfo();

    MainWindow *_mainWindow = nullptr;
    QLineEdit *_file = nullptr;
    QComboBox *_model = nullptr;
    /// Processor or graphics card, with a link to Settings > MIDI Models
    /// (where it is chosen, for all three tabs).
    QLabel *_deviceInfo = nullptr;
    QRadioButton *_auto = nullptr;
    QRadioButton *_only = nullptr;
    QListWidget *_instruments = nullptr;
    QPushButton *_useFound = nullptr;   ///< checks what the last free run found under "Only these"
    QRadioButton *_detect = nullptr;
    QRadioButton *_fixed = nullptr;
    QComboBox *_tempoMode = nullptr;
    QComboBox *_meter = nullptr;
    QComboBox *_beatScale = nullptr;   ///< the tracked beat as it is, at half or at twice the tempo
    QComboBox *_barShift = nullptr;    ///< the bar lines moved by whole beats
    KnobWidget *_snap = nullptr;
    QLabel *_noBeatTracker = nullptr;
    KnobWidget *_bpm = nullptr;
    KnobWidget *_readings = nullptr;
    QComboBox *_agreement = nullptr;
    QCheckBox *_markUnsure = nullptr;
    QCheckBox *_scout = nullptr;
    QPushButton *_start = nullptr;
    QPushButton *_cancel = nullptr;
    QPushButton *_open = nullptr;
    QPushButton *_selectUnsure = nullptr;
    QPushButton *_checkRecording = nullptr;   ///< "Check...": the check against the recording, without MidiPilot
    QProgressBar *_progress = nullptr;
    QLabel *_status = nullptr;
    QLabel *_noModel = nullptr;
    QPushButton *_models = nullptr;     ///< "Models...": off in a build that cannot run models
    QLabel *_noRuntime = nullptr;       ///< says so in such a build
};

#endif // TRANSCRIBEWIDGET_H
