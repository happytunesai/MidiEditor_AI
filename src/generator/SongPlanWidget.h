#ifndef SONGPLANWIDGET_H
#define SONGPLANWIDGET_H

/*
 * MidiCreator (issue #16): the Song Plan tab - the
 * Suno-style surface between MidiPilot and the MidiCreator tab:
 * - a brief (style, song, exclude, length, weirdness, accuracy) the language
 *   model turns into a plan; a chat line changes the plan;
 * - the plan as a section table (and as editable JSON);
 * - the build with a live log: what the planner does, what the MIDI model
 *   generates and which variant was picked for which reason.
 * The MidiCreator tab stays the low-level tool with every knob.
 */

#include "SongPlan.h"

#include <QPointer>
#include <QWidget>

class KnobWidget;
class VariantPickDialog;
class MainWindow;
class QCheckBox;
class QComboBox;
class QDoubleSpinBox;
class QLabel;
class QLineEdit;
class QListWidget;
class QPlainTextEdit;
class QProgressBar;
class QPushButton;
class QScrollArea;
class QSlider;
class QToolButton;
class QTreeWidget;

class SongPlanWidget : public QWidget {
    Q_OBJECT

public:
    explicit SongPlanWidget(MainWindow *mainWindow, QWidget *parent = nullptr);

protected:
    void showEvent(QShowEvent *event) override;

private:
    void buildUi();
    /** The language-model choices: MidiPilot's connection, then every
     *  provider profile of the Settings with its model and its favourites. */
    void fillLanguageModels();
    /** The MIDI model: the plan's choice, midi-composer's variants (once its
     *  schema is read), Orpheus' models. */
    void fillMidiModels();
    /** Keeps \a planJson (when it parses) in the recent plans - a plan that
     *  a new one or a mirrored build replaces is never lost. */
    void remember(const QString &planJson);
    void fillRecent();
    /** Replaces the plan in the editor (the old one goes to the recent plans). */
    void replacePlan(const QString &planJson);
    void loadSettings();
    void saveSettings();
    SongPlan::Brief brief() const;
    void createPlan();
    void refinePlan();
    void onPlanText();
    void showPlan();
    void build();
    void resume();
    void updateButtons();
    void log(const QString &text);
    void setStatus(const QString &text, bool error = false);

    MainWindow *_mainWindow = nullptr;
    SongPlan::Plan _plan;

    QScrollArea *_scroll = nullptr;
    QComboBox *_llm = nullptr;
    QComboBox *_midiModel = nullptr;
    QCheckBox *_gpu = nullptr;  ///< native models on the graphics card
    QComboBox *_recent = nullptr;
    QLineEdit *_style = nullptr;
    QPlainTextEdit *_description = nullptr;
    QLineEdit *_exclude = nullptr;
    KnobWidget *_minutes = nullptr;
    KnobWidget *_weirdness = nullptr;
    KnobWidget *_accuracy = nullptr;
    QPushButton *_planButton = nullptr;
    QLabel *_planHeader = nullptr;
    QTreeWidget *_sections = nullptr;
    QLabel *_warnings = nullptr;
    QToolButton *_jsonToggle = nullptr;
    QPlainTextEdit *_planJson = nullptr;
    QLineEdit *_refine = nullptr;
    QPushButton *_refineButton = nullptr;
    QComboBox *_picker = nullptr;      ///< who picks each section's variant
    QPushButton *_pickButton = nullptr; ///< opens the pick window again while a section waits
    QPointer<VariantPickDialog> _pickDialog;
    void showPickDialog();
    QPushButton *_buildButton = nullptr;
    QPushButton *_stopButton = nullptr;
    QPushButton *_resumeButton = nullptr;
    QProgressBar *_progress = nullptr;
    QLabel *_status = nullptr;
    QListWidget *_log = nullptr;
};

#endif // SONGPLANWIDGET_H
