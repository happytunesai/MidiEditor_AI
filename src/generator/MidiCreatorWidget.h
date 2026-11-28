#ifndef MIDICREATORWIDGET_H
#define MIDICREATORWIDGET_H

/*
 * MidiCreator (issue #16): the generator panel, a
 * second tab inside the MidiPilot dock (the MidiPilot toggle opens and closes
 * both). Unlike MidiPilot (a language model that edits the
 * document through editor tools) the model here composes MIDI itself, so it
 * is a surface of its own:
 * - Continue: the selection, or the bars before the cursor, go to the model as
 *   the prompt; a variant is inserted into the tracks that play its channels
 *   - or, with "As new tracks", into one new track per channel (one undo
 *   step either way).
 * - Compose: instruments, drums, tempo, meter and key; a variant opens as a
 *   new untitled tab.
 * Every run returns 8 variants. Settings live under Generator/*.
 * The model the list shows is reported to ModelChoice whenever it changes:
 * MidiPilot's Creator mode and the generator tools run with it. The compose
 * frame (instruments, drum kit, meter, key) is the editor's own
 * (ComposeFrame) - a server's configuration only adds that server's models.
 * The jobs belong to GeneratorService. The list keeps the job it shows until
 * one of this tab's own runs is done (a run that fails or is cancelled leaves
 * it); runs MidiPilot or an MCP client started are shown when the list is
 * empty and are always in the job list above it. The Song Plan's and
 * MidiPilot Creator's runs are listed too, but they place their variants
 * themselves: Insert and Apply are off for them.
 * What is set once - the servers, the Hugging Face account, the opt-in that
 * lets MidiPilot and MCP clients start runs, the device of the models on this
 * PC - lives on the Settings page "MIDI Models"; the tab shows it in one line
 * with a link there and follows its changes.
 */

#include "MidiComposerBackend.h"
#include "MidiSnippet.h"

#include <QElapsedTimer>
#include <QList>
#include <QPointer>
#include <QString>
#include <QStringList>
#include <QVariant>
#include <QWidget>

class MainWindow;
class MidiFile;
class QButtonGroup;
class QCheckBox;
class QComboBox;
class KnobWidget;
class QDoubleSpinBox;
class QGroupBox;
class QLabel;
class QLineEdit;
class QListWidget;
class QProgressBar;
class QPushButton;
class QRadioButton;
class QSpinBox;

class MidiCreatorWidget : public QWidget {
    Q_OBJECT

public:
    explicit MidiCreatorWidget(MainWindow *mainWindow, QWidget *parent = nullptr);
    ~MidiCreatorWidget() override;

    /** The active document changed (tab switch, open, close). */
    void onFileChanged(MidiFile *file);
    /** Right-click entry: continue the current selection. */
    void prepareContinueSelection();
    /** Right-click entry: continue from \a tick (moves the cursor there). */
    void prepareContinueFromTick(int tick);
    /** Right-click entry: new pitches for the selected notes (a native Orpheus
     *  model chooses them). */
    void prepareRepitchSelection();

protected:
    void showEvent(QShowEvent *event) override;

private:
    void buildUi();
    void loadSettings();
    void saveSettings();
    /** What saveSettings() writes, as the tab shows it now. */
    QVariantList settingsState() const;
    /** Stores the run's choices and lets the service read the servers and the
     *  token again (no-op while a job runs). */
    void applyConnection();
    /** The one-line summary of the "MIDI Models" settings. */
    void updateConnectionLine();
    /** A setting on the "MIDI Models" page changed. */
    void onModelsSettingsChanged();
    void checkSpace();
    void refreshSchema(bool reportToUser);
    /** Reads the midi-composer server's configuration when its model list is
     *  wanted and not here yet: not with a model on this PC chosen (nothing
     *  asks a server unasked then - Check does), and again after a while as
     *  long as it failed. */
    void readSchemaIfWanted();
    /** The server address changed in the Settings: another server's models
     *  are read anew (now when the tab is visible, else when it is shown). */
    void afterServerEdit();
    /** What a server's configuration adds: its models, and the meaning of
     *  instrument names that were saved from its list. */
    void fillChoices();
    void fillChoicesAfterJob();
    /** Instruments saved by name become their GM programs as soon as the
     *  names can be read; until then they stay saved as they are. */
    void resolvePendingInstruments();
    /** The GM programs of the checked instruments, in list order. */
    QList<int> checkedPrograms() const;
    /** The model list: the Space's (or its default), Orpheus, the installed
     *  native models; keeps the current choice unless \a preferSaved. */
    void rebuildModels(bool preferSaved);
    /** The controls and texts that depend on where and with what the chosen
     *  model runs: Orpheus has no top-k and takes temperatures up to 1.0, its
     *  Space no seed; Cancel stops a run on this PC but not on a Space. */
    void updateModelUi();
    void updateModeUi();
    void updateSourceInfo();
    void takeInstrumentsFromDocument();
    void updateInstrumentCount();
    void generate();
    void cancel();
    void onJobStarted(int jobId);
    void onJobFinished(int jobId);
    void onJobFailed(int jobId, const QString &error);
    void showJob(int jobId);
    /** The job list: every kept job, newest first, the shown one selected. */
    void refreshJobPicker();
    /** The shown job belongs to a caller that places its variants itself. */
    bool shownJobIsOwned() const;
    void openVariant(int index);
    void insertVariant(int index);
    /** Plays variant \a index on its own; \a newPart: a continuation from where
     *  the prompt ended (else with the bars it continued from). */
    void playVariant(int index, bool newPart);
    void setBusy(bool busy);
    void setStatus(const QString &text, bool error = false);
    int currentVariant() const;
    bool shownJobIsContinue() const;
    bool shownJobIsRepitch() const;
    /** Selects the first installed native Orpheus model; false when there is none. */
    bool selectNativeOrpheus();
    /** The chosen model is a native Orpheus model (as the list knew it when
     *  it was filled - asked on every update of the panel, so not from disk). */
    bool currentIsNativeOrpheus() const;
    MidiComposerBackend::Mode mode() const;

    MainWindow *_mainWindow = nullptr;
    QPointer<MidiFile> _file;
    bool _schemaLoaded = false;     ///< the server's model list is in the model box
    /// The midi-composer server address as the tab last read it, to notice a
    /// change on the Settings page.
    QString _serverUrl;
    /// The tab has been shown: from then on the summary names the device (its
    /// check loads the CUDA runtime - not at start-up).
    bool _shownOnce = false;
    QElapsedTimer _schemaAsked;     ///< when its configuration was last asked for
    /// Checked instruments of a session before, saved by name and not readable yet.
    QStringList _pendingInstrumentNames;
    /// The tab's settings as last read or written (see the destructor).
    QVariantList _storedState;
    /// What a run does differently than asked (fewer notes, another model):
    /// shown at its start and again with the result of job _startNoteJob.
    QString _startNote;
    int _startNoteJob = 0;
    /// The job whose variants the list shows (GeneratorService keeps the data).
    int _shownJobId = 0;
    /// The temperature the user set above Orpheus' 1.0, given back when a
    /// model that takes it is chosen again (-1 = none).
    double _temperatureAboveCap = -1.0;

    // UI
    QLabel *_spaceStatus = nullptr;
    QComboBox *_model = nullptr;
    QRadioButton *_modeContinue = nullptr;
    QRadioButton *_modeCompose = nullptr;
    QRadioButton *_modeRepitch = nullptr;
    QGroupBox *_repitchBox = nullptr;
    QSpinBox *_contextBars = nullptr;
    QLabel *_repitchInfo = nullptr;
    QGroupBox *_continueBox = nullptr;
    QRadioButton *_sourceSelection = nullptr;
    QRadioButton *_sourceBars = nullptr;
    QSpinBox *_bars = nullptr;
    QLabel *_sourceInfo = nullptr;
    QGroupBox *_composeBox = nullptr;
    QLineEdit *_instrumentFilter = nullptr;
    QListWidget *_instruments = nullptr;
    QLabel *_instrumentCount = nullptr;
    QComboBox *_drumKit = nullptr;
    KnobWidget *_bpm = nullptr;
    QComboBox *_meter = nullptr;
    QComboBox *_key = nullptr;
    KnobWidget *_length = nullptr;
    KnobWidget *_temperature = nullptr;
    KnobWidget *_topP = nullptr;
    KnobWidget *_topK = nullptr;
    QSpinBox *_seed = nullptr;
    QPushButton *_generateButton = nullptr;
    QPushButton *_cancelButton = nullptr;
    QProgressBar *_progress = nullptr;
    QLabel *_status = nullptr;
    QComboBox *_jobPicker = nullptr;
    QListWidget *_variantList = nullptr;
    QCheckBox *_insertNewTracks = nullptr;
    QPushButton *_openButton = nullptr;
    QPushButton *_insertButton = nullptr;
    QPushButton *_playButton = nullptr;
    QPushButton *_playNewButton = nullptr;
    QPushButton *_stopButton = nullptr;
    /// Servers, account, AI tools and device in one line, with a link to the
    /// Settings page where they are set.
    QLabel *_connection = nullptr;
};

#endif // MIDICREATORWIDGET_H
