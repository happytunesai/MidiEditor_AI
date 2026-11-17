#ifndef MIDICREATORWIDGET_H
#define MIDICREATORWIDGET_H

/*
 * MidiCreator (issue #16): the generator panel, a
 * second tab inside the MidiPilot dock (the MidiPilot toggle opens and closes
 * both). Unlike MidiPilot (a language model that edits the
 * document through editor tools) the model here composes MIDI itself, so it
 * is a surface of its own:
 * - Continue: the selection, or the bars before the cursor, go to the model as
 *   the prompt; a variant is inserted as new tracks (one undo step).
 * - Compose: instruments, drums, tempo, meter and key; a variant opens as a
 *   new untitled tab.
 * Every run returns 8 variants. Settings live under Generator/*.
 * The jobs belong to GeneratorService - the tab also shows runs MidiPilot or
 * an MCP client started, and offers the opt-in that lets them start runs.
 */

#include "MidiComposerBackend.h"
#include "MidiSnippet.h"

#include <QList>
#include <QPointer>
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
class QToolButton;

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
    void applyConnection();
    void updateAccount();
    void checkSpace();
    void refreshSchema(bool reportToUser);
    void fillChoices();
    void fillChoicesAfterJob();
    /** The model list: the Space's (or its default), Orpheus, the installed
     *  native models; keeps the current choice unless \a preferSaved. */
    void rebuildModels(bool preferSaved);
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
    MidiComposerBackend::Mode mode() const;

    MainWindow *_mainWindow = nullptr;
    QPointer<MidiFile> _file;
    bool _schemaRequested = false;
    /// The job whose variants the list shows (GeneratorService keeps the data).
    int _shownJobId = 0;

    // UI
    QLabel *_spaceStatus = nullptr;
    QComboBox *_model = nullptr;
    QCheckBox *_gpu = nullptr;  ///< native models on the graphics card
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
    QListWidget *_variantList = nullptr;
    QPushButton *_openButton = nullptr;
    QPushButton *_insertButton = nullptr;
    QPushButton *_playButton = nullptr;
    QPushButton *_playNewButton = nullptr;
    QPushButton *_stopButton = nullptr;
    QToolButton *_connectionToggle = nullptr;
    QWidget *_connectionPanel = nullptr;
    QLineEdit *_url = nullptr;
    QLineEdit *_orpheusUrl = nullptr;
    QLabel *_account = nullptr;  ///< which token from the Settings the runs use (read-only)
    QCheckBox *_aiTools = nullptr;
};

#endif // MIDICREATORWIDGET_H
