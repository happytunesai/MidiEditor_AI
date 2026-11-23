#ifndef SONGPLANWIDGET_H
#define SONGPLANWIDGET_H

/*
 * MidiCreator (issue #16): the Song Plan tab - the
 * Suno-style surface between MidiPilot and the MidiCreator tab:
 * - a brief (style, song, exclude, length, weirdness, accuracy) the language
 *   model turns into a plan; a chat line changes the plan;
 * - the planner's conversation, live: the request, its thinking summary (when
 *   the provider sends one) and every section as soon as it is written - the
 *   table fills while the plan streams in;
 * - the plan as a section table (and as editable JSON);
 * - the build with a live log: what the planner does, what the MIDI model
 *   generates and which variant was picked for which reason.
 * The MidiCreator tab stays the low-level tool with every knob.
 */

#include "SongBuilder.h"
#include "SongPlan.h"

#include <QPointer>
#include <QStringList>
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
class QTimer;
class QVBoxLayout;
class QToolButton;
class QTreeWidget;

class SongPlanWidget : public QWidget {
    Q_OBJECT

public:
    explicit SongPlanWidget(MainWindow *mainWindow, QWidget *parent = nullptr);
    ~SongPlanWidget() override;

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
    /** Keeps \a texts in the recent plans, the last one newest, in one write -
     *  a plan that a new one or a mirrored build replaces is never lost; a
     *  text that does not parse (an edit not finished) is kept as it is. */
    void remember(const QStringList &texts);
    void fillRecent();
    /** Replaces the plan in the editor (the old text goes to the recent plans). */
    void replacePlan(const QString &planJson);
    void loadSettings();
    /** Stores the brief, the knobs, the picker and the plan text. */
    void saveSettings();
    /** Stores the plan text only (a plan that came from elsewhere: the
     *  user's own brief and choices stay what is stored). */
    void savePlan();
    /** A change of the user's that waits for the save timer is stored now. */
    void flushSettings();
    /** Puts back the brief a request from MidiPilot or an MCP client replaced. */
    void restoreBrief();
    SongPlan::Brief brief() const;
    void createPlan();
    void refinePlan();
    /** A plan request of this tab that did not go out: the reason, as a note. */
    void planRefused(const QString &error);
    /** The build settings the tab shows (picker, knobs, MIDI model, style). */
    SongBuilder::Options buildOptions() const;
    /** What was corrected in the plan on screen: parse()'s own warnings and,
     *  while the text is still the planner's answer, what was corrected in
     *  that answer. */
    QStringList shownWarnings() const;
    /** The running or stopped build's section results into the Result column -
     *  only when the plan on screen is the build's own. */
    void showResults();
    void onPlanText();
    void showPlan();
    /** The plan's header and section table (\a writing: one still streaming in). */
    void showSections(const SongPlan::Plan &plan, bool writing);
    QString sectionHow(const SongPlan::Plan &plan, const SongPlan::Section &s) const;
    // ---- the planner's conversation ----
    void plannerRequest(const QString &model, const QString &request, bool change, const QString &source,
                        const QString &basePlanJson);
    void plannerWriting();
    void plannerThinking(const QString &delta);
    /** The thinking text into its bubble (at most every 120 ms). */
    void renderThinking();
    /** Lists the sections of \a plan not listed yet (a change: only what
     *  differs) and its header once its fields are all there
     *  (SongPlan::headerReadable: \a fieldsRead of a partial plan, or
     *  \a complete). */
    void plannerAnnounce(const SongPlan::Plan &plan, const QStringList &fieldsRead, bool complete);
    /** Adds a bubble: "user" (right), "planner", "thinking" (left) or "note" (centred). */
    QLabel *plannerBubble(const QString &role, const QString &caption, const QString &html);
    /** Keeps the newest in view (\a force: also when the user scrolled up). */
    void plannerFollow(bool force);
    void renderAnswer();
    void clearPlanner();
    /** The request ended: \a plan ready (\a ok), failed with \a error, or
     *  \a cancelled. */
    void plannerDone(bool ok, const QString &error, const SongPlan::Plan &plan, bool cancelled = false);
    void updatePlannerState();
    void build();
    void resume();
    void updateButtons();
    void log(const QString &text);
    void setStatus(const QString &text, bool error = false);
    /** Where the models on this PC run, under the model row (only while the
     *  tab is visible: naming it can run the graphics card check). */
    void updateDeviceInfo();

    MainWindow *_mainWindow = nullptr;
    SongPlan::Plan _plan;
    QString _correctedJson;             ///< the planner's last answer as it was put on screen
    QStringList _corrections;           ///< what was corrected in that answer

    QScrollArea *_scroll = nullptr;
    QComboBox *_llm = nullptr;
    QComboBox *_midiModel = nullptr;
    /// Where the models on this PC run, with a link to Settings > MIDI Models
    /// (where processor or graphics card is chosen).
    QLabel *_deviceInfo = nullptr;
    QComboBox *_recent = nullptr;
    QLineEdit *_style = nullptr;
    QPlainTextEdit *_description = nullptr;
    QLineEdit *_exclude = nullptr;
    KnobWidget *_minutes = nullptr;
    KnobWidget *_weirdness = nullptr;
    KnobWidget *_accuracy = nullptr;
    QPushButton *_planButton = nullptr;
    QToolButton *_plannerToggle = nullptr;
    QWidget *_plannerPanel = nullptr;
    QScrollArea *_plannerScroll = nullptr; ///< the planner's conversation, as chat bubbles
    QWidget *_plannerChat = nullptr;
    QVBoxLayout *_plannerLayout = nullptr;
    QPointer<QLabel> _placeholder;         ///< how to start, while nothing was asked
    QPointer<QLabel> _thinkingBubble;      ///< the model's thinking, while it comes
    QPointer<QLabel> _answerBubble;        ///< the planner's answer, filled section by section
    QString _thinkingText;
    QString _answerHead;
    QStringList _answerLines;
    QString _answerFoot;
    QLabel *_plannerState = nullptr;    ///< "Thinking... 12 s", "Writing: 6 sections"
    QToolButton *_clearButton = nullptr; ///< empties the conversation (not while the planner writes)
    QTimer *_plannerClock = nullptr;
    QTimer *_writingTimer = nullptr;    ///< the streamed text is read at most every 120 ms
    QTimer *_thinkingTimer = nullptr;   ///< the thinking text is shown at most every 120 ms
    qint64 _plannerStarted = 0;         ///< ms since epoch the request went out
    QString _writing;                   ///< the planner's answer so far
    SongPlan::Plan _planBefore;         ///< a change: the plan it starts from (the one that was sent)
    bool _refining = false;
    bool _thinkingOpen = false;
    int _announced = 0;                 ///< sections listed in the conversation so far
    bool _headerDecided = false;        ///< the header's fields were all read: shown or found unchanged
    bool _headerAnnounced = false;      ///< the header is shown (a change: it differs)
    int _changedSections = 0;
    SongPlan::Brief _ownBrief;          ///< the user's brief a request from elsewhere replaced
    bool _hasOwnBrief = false;
    QStringList _mirroredWords;         ///< style, song, exclude of the last brief from elsewhere
    QPointer<QLabel> _restoreNote;      ///< the note that offers it back
    QTimer *_saveTimer = nullptr;       ///< the user's edits are stored a second after the last one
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
