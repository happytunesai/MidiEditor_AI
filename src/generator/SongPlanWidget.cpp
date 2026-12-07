#include "SongPlanWidget.h"

#include "GeneratorAccount.h"
#include "GeneratorService.h"
#include "MidiModelsSettingsWidget.h"
#include "ModelChoice.h"
#include "NativeModels.h"
#include "NativeModelsDialog.h"
#include "SongBuilder.h"
#include "VariantPickDialog.h"
#include "VariantPreview.h"

#include "../AppPaths.h"
#include "../ai/ModelFavorites.h"
#include "../ai/ProviderProfileStore.h"
#include "../gui/Appearance.h"
#include "../gui/KnobWidget.h"
#include "../gui/MainWindow.h"
#include "../midi/MidiFile.h"

#include <QCheckBox>
#include <QComboBox>
#include <QCoreApplication>

#include "ComposeFrame.h"
#include <QDateTime>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QDoubleSpinBox>
#include <QFontDatabase>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QPointer>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPlainTextEdit>
#include <QProgressBar>
#include <QPushButton>
#include <QScrollArea>
#include <QScrollBar>
#include <QSettings>
#include <QSlider>
#include <QTimer>
#include <QToolButton>
#include <QTreeWidget>
#include <QVBoxLayout>

#include <cmath>

namespace {

QString key(const char *name) {
    return QStringLiteral("Generator/song_") + QLatin1String(name);
}

QString instrumentList(const QList<int> &programs);

// The band line of a plan (rich text): its instruments, the drums and the lead.
QString bandText(const SongPlan::Plan &plan) {
    const QString band = instrumentList(plan.band).toHtmlEscaped();
    const QString kit = ComposeFrame::drumKitDisplay(plan.drumKit).toHtmlEscaped();
    const QString lead = plan.lead >= 0 ? MidiFile::gmInstrumentName(plan.lead).toHtmlEscaped() : QString();
    if (plan.hasDrums() && plan.lead >= 0) return SongPlanWidget::tr("%1 + drums (%2) - lead: %3").arg(band, kit, lead);
    if (plan.hasDrums()) return SongPlanWidget::tr("%1 + drums (%2)").arg(band, kit);
    if (plan.lead >= 0) return SongPlanWidget::tr("%1 - lead: %2").arg(band, lead);
    return band;
}

QString instrumentList(const QList<int> &programs) {
    QStringList names;
    for (int p : programs) {
        names << MidiFile::gmInstrumentName(p);
    }
    return names.join(QStringLiteral(", "));
}

} // namespace

SongPlanWidget::SongPlanWidget(MainWindow *mainWindow, QWidget *parent)
    : QWidget(parent), _mainWindow(mainWindow) {
    buildUi();
    // From here on both model choices are this window's: the stored values
    // were only where they start (another editor window storing its own does
    // not change which models this one's builds and plans use).
    ModelChoice::setChosen(ModelChoice::Purpose::Build, ModelChoice::chosen(ModelChoice::Purpose::Build));
    SongBuilder::setLanguageModel(SongBuilder::languageModelProfile(), SongBuilder::languageModelModel());
    loadSettings();
    onPlanText();
    fillRecent();

    // What the user types, turns or edits is stored a second after the last
    // change (and when the editor closes) - not only when a plan is asked for
    // or built. Values a request from elsewhere puts into the fields are set
    // with the signals blocked: they show here, but stay the client's.
    _saveTimer = new QTimer(this);
    _saveTimer->setSingleShot(true);
    _saveTimer->setInterval(1000);
    connect(_saveTimer, &QTimer::timeout, this, &SongPlanWidget::saveSettings);
    auto scheduleSave = [this]() { _saveTimer->start(); };
    connect(_style, &QLineEdit::textChanged, this, scheduleSave);
    connect(_description, &QPlainTextEdit::textChanged, this, scheduleSave);
    connect(_exclude, &QLineEdit::textChanged, this, scheduleSave);
    for (KnobWidget *knob : {_minutes, _weirdness, _accuracy}) {
        connect(knob, &KnobWidget::valueChanged, this, scheduleSave);
    }
    connect(_picker, qOverload<int>(&QComboBox::currentIndexChanged), this, scheduleSave);
    connect(_planJson, &QPlainTextEdit::textChanged, this, scheduleSave);
    connect(QCoreApplication::instance(), &QCoreApplication::aboutToQuit, this, &SongPlanWidget::flushSettings);

    SongBuilder *builder = SongBuilder::instance();
    // the planner's conversation, live
    connect(builder, &SongBuilder::planRequested, this, &SongPlanWidget::plannerRequest);
    connect(builder, &SongBuilder::planWriting, this, [this](const QString &text) {
        _writing = text;
        if (!_writingTimer->isActive()) _writingTimer->start();
    });
    connect(builder, &SongBuilder::planThinking, this, &SongPlanWidget::plannerThinking);
    // a plan asked for by MidiPilot or an MCP client: the fields show what it asked
    // for, so a build from here runs with the same weirdness and accuracy
    connect(builder, &SongBuilder::planBrief, this, [this](const SongPlan::Brief &b, const QString &source) {
        if (source.isEmpty()) {
            return; // asked from here: the fields are what was sent
        }
        // A brief the user was writing (not sent yet) is kept: the note in
        // the conversation puts it back. (Fields that still show an earlier
        // client's brief are not the user's.)
        auto words = [](const SongPlan::Brief &x) {
            return QStringList{x.style.trimmed(), x.description.trimmed(), x.exclude.trimmed()};
        };
        const SongPlan::Brief mine = brief();
        const QStringList ownWords = words(mine);
        const bool ownText = !ownWords.join(QString()).isEmpty();
        if (ownText && ownWords != words(b) && ownWords != _mirroredWords) {
            flushSettings(); // what was typed so far is stored as the user's
            _ownBrief = mine;
            _hasOwnBrief = true;
            delete _restoreNote.data();
            _restoreNote = plannerBubble(QStringLiteral("note"), QString(),
                                         tr("The fields show what %1 asked for. <a href=\"restore\">Restore your "
                                            "description</a>").arg(source.toHtmlEscaped()));
            _restoreNote->setTextInteractionFlags(_restoreNote->textInteractionFlags() | Qt::LinksAccessibleByMouse);
            connect(_restoreNote.data(), &QLabel::linkActivated, this, [this]() { restoreBrief(); });
        }
        _mirroredWords = words(b);
        const QSignalBlocker s1(_style), s2(_description), s3(_exclude), s4(_minutes), s5(_weirdness),
            s6(_accuracy);
        _style->setText(b.style);
        _description->setPlainText(b.description);
        _exclude->setText(b.exclude);
        _minutes->setValue(b.minutes);
        _weirdness->setValue(int(std::lround(b.weirdness * 100.0)));
        _accuracy->setValue(int(std::lround(b.accuracy * 100.0)));
    });
    // A plan request's answer. While a song is being built the plan on screen
    // is the build's - its results are written into those rows - so a plan
    // that arrives then (asked for by MidiPilot or an MCP client) waits in the
    // recent plans, and a failure leaves the table and the status line alone.
    connect(builder, &SongBuilder::planReady, this,
            [this](int, const QString &json, const QList<UiText> &corrections) {
        _writingTimer->stop();
        SongPlan::Plan arrived = SongPlan::parse(json);
        arrived.warnings = corrections + arrived.warnings; // what was corrected in the planner's answer
        plannerAnnounce(arrived, QStringList(), true); // what the stream had not shown yet
        if (SongBuilder::instance()->isRunning()) {
            remember({json});
            plannerDone(true, QString(), arrived);
            plannerBubble(QStringLiteral("note"), QString(),
                          tr("A song is being built from the plan on screen - the new plan waits in "
                             "<b>Recent plans</b>; load it from there after the build."));
            log(tr("Planner: plan ready - %n section(s), %1; kept in the recent plans while the build runs.", nullptr,
                   int(arrived.sections.size()))
                    .arg(tr("%n bar(s)", "Planner: plan ready - %n section(s), %1", arrived.totalBars())));
            updateButtons();
            return;
        }
        _correctedJson = json;
        _corrections = corrections;
        replacePlan(json); // parsed right here, not after the debounce
        plannerDone(true, QString(), arrived);
        log(tr("Planner: plan ready - %n section(s), %1.", nullptr, int(_plan.sections.size()))
                .arg(tr("%n bar(s)", "Planner: plan ready - %n section(s), %1", _plan.totalBars())));
        setStatus(tr("Plan ready. Check it, change it in the chat line or the JSON, then build."));
        savePlan();
        updateButtons();
    });
    connect(builder, &SongBuilder::planFailed, this, [this](int, const UiText &error) {
        _writingTimer->stop();
        plannerDone(false, error.display(), _plan);
        log(tr("Planner failed: %1").arg(error.display()));
        if (!SongBuilder::instance()->isRunning()) {
            showPlan(); // the plan before, if the table showed a half-written one
            setStatus(error.display(), true);
        }
        updateButtons();
    });
    connect(builder, &SongBuilder::planCancelled, this, [this](int) {
        _writingTimer->stop();
        plannerDone(false, QString(), _plan, true);
        log(tr("Planner: the plan request was cancelled."));
        if (!SongBuilder::instance()->isRunning()) {
            showPlan();
            setStatus(tr("The plan request was cancelled - the plan on screen is unchanged."));
        }
        updateButtons();
    });
    connect(builder, &SongBuilder::planStatus, this, [this](int, const UiText &text) {
        log(text.display());
        if (!SongBuilder::instance()->isRunning()) {
            setStatus(text.display()); // during a build the status line is the build's
        }
        updateButtons();
    });
    // Every build shows here, also one that MidiPilot or an MCP client started.
    connect(builder, &SongBuilder::started, this, [this](const QString &planJson, const QString &source) {
        if (SongPlan::toJson(_plan) != planJson) {
            replacePlan(planJson);
            savePlan();
        }
        if (source != QLatin1String("the Song Plan tab")) {
            // a build MidiPilot or an MCP client started: its settings show here
            // (a build started here then runs with them) - but the user's own
            // knobs, picker and MIDI model stay the stored ones (the model's
            // change signal would store the build's model as the user's choice)
            const SongBuilder::Options &o = SongBuilder::instance()->options();
            const QSignalBlocker s1(_weirdness), s2(_accuracy), s3(_picker), s4(_midiModel);
            _weirdness->setValue(int(std::lround(o.weirdness * 100.0)));
            _accuracy->setValue(int(std::lround(o.accuracy * 100.0)));
            const int picker = o.userPicks ? (o.aiPicks ? 3 : 2) : (o.aiPicks ? 1 : 0);
            _picker->setCurrentIndex(qMax(0, _picker->findData(picker)));
            if (!o.midiModel.isEmpty() && _midiModel->findData(o.midiModel) >= 0) {
                _midiModel->setCurrentIndex(_midiModel->findData(o.midiModel));
            }
        }
        for (int i = 0; i < _sections->topLevelItemCount(); ++i) {
            _sections->topLevelItem(i)->setText(3, QString());
        }
        _progress->setRange(0, qMax(1, int(SongBuilder::instance()->plan().sections.size())));
        _progress->setValue(0);
        updateButtons();
        _scroll->ensureWidgetVisible(_log); // progress, status and log in view
    });
    connect(builder, &SongBuilder::status, this, [this](const UiText &text) {
        setStatus(text.display());
        log(text.display());
        updateButtons(); // e.g. no longer waiting for a pick
    });
    // the build waits for the user's pick: the pick window comes up
    connect(builder, &SongBuilder::pickWanted, this, [this]() {
        updateButtons();
        showPickDialog();
    });
    connect(builder, &SongBuilder::sectionDone, this, [this](int index, const UiText &text) {
        updateButtons();
        log(text.display());
        showResults();
        // the build's own plan: the one on screen may have been replaced by now
        _progress->setRange(0, qMax(1, int(SongBuilder::instance()->plan().sections.size())));
        _progress->setValue(index + 1);
    });
    connect(builder, &SongBuilder::finished, this, [this](const UiText &summary) {
        log(summary.display());
        setStatus(tr("%1 Play it - every section is one undo step.", "%1: what was built").arg(summary.display()));
        updateButtons();
    });
    connect(builder, &SongBuilder::failed, this, [this](const UiText &error) {
        log(tr("Stopped: %1").arg(error.display()));
        QString text = tr("Build stopped: %1").arg(error.display());
        // Resume works while the song's tab is open: nothing of the build is
        // stored with the song, so "later" is said with that limit.
        // decided on the kind of the error this signal carries, never on the
        // (translated) wording
        if (error.kind() == UiErrorKind::Quota) {
            text += GeneratorAccount::token().isEmpty()
                ? tr("\nFor your own GPU quota add a Hugging Face profile in Settings > MidiPilot AI "
                     "(base URL https://router.huggingface.co/v1) and choose it in Settings > MIDI "
                     "Models, then Resume - or choose a model on this PC as MIDI model and Resume.")
                : tr("\nThe GPU quota of your Hugging Face account is used up for now. Resume goes on "
                     "once it is back, or at once with a model on this PC chosen as MIDI model - while "
                     "the song's tab stays open (a build cannot be resumed after the editor restarts).");
        }
        setStatus(text, true);
        updateButtons();
    });
    connect(builder, &SongBuilder::stopped, this, [this]() {
        log(tr("Stopped by you."));
        setStatus(tr("Stopped. Resume goes on from there: a section that was being generated is generated "
                     "again, a waiting pick offers the same variants again."));
        updateButtons();
    });
    // What the MIDI model is doing right now.
    GeneratorService *service = GeneratorService::instance();
    // only the build's own runs: another caller's job is not this tab's to report
    connect(service, &GeneratorService::jobStatus, this, [this](int jobId, const UiText &text) {
        if (SongBuilder::instance()->isBuildJob(jobId)) {
            setStatus(text.display());
        }
    });
    connect(service, &GeneratorService::jobFinished, this, [this](int jobId) {
        if (!SongBuilder::instance()->isBuildJob(jobId)) {
            return;
        }
        const GeneratorService::Job *job = GeneratorService::instance()->job(jobId);
        if (job) {
            log(tr("MIDI model: %n variant(s) in %1 s (seed %2).", nullptr, int(job->variants.size()))
                    .arg(job->elapsedMs / 1000.0, 0, 'f', 1).arg(job->seed));
        }
    });
    updateButtons();
}

void SongPlanWidget::buildUi() {
    auto *outer = new QVBoxLayout(this);
    outer->setContentsMargins(0, 0, 0, 0);
    auto *scroll = new QScrollArea(this);
    _scroll = scroll;
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    outer->addWidget(scroll);
    auto *content = new QWidget(scroll);
    scroll->setWidget(content);
    auto *root = new QVBoxLayout(content);

    auto *intro = new QLabel(tr("Describe a song: a language model plans it, "
                                "the MIDI model composes it section by section."),
                             content);
    intro->setWordWrap(true);
    root->addWidget(intro);

    // ---- Brief ----
    auto *briefBox = new QGroupBox(tr("Song"), content);
    auto *bf = new QFormLayout(briefBox);
    _llm = new QComboBox(briefBox);
    _llm->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    _llm->setMinimumContentsLength(16);
    _llm->setToolTip(tr("The language model that plans the song, changes the plan and picks the "
                        "variants - independent of MidiPilot's. The list shows the provider "
                        "profiles of Settings > MidiPilot AI with their model and favourites; the "
                        "keys stay there."));
    bf->addRow(tr("Language model:"), _llm);
    fillLanguageModels();
    connect(_llm, qOverload<int>(&QComboBox::currentIndexChanged), this, [this](int) {
        const QStringList choice = _llm->currentData().toStringList();
        SongBuilder::setLanguageModel(choice.value(0), choice.value(1));
    });
    _style = new QLineEdit(briefBox);
    _style->setPlaceholderText(tr("pirate metal, accordion and fiddle, fast shanty feel"));
    bf->addRow(tr("Style:"), _style);
    _description = new QPlainTextEdit(briefBox);
    _description->setPlaceholderText(tr("An upbeat anthem about a storm at sea: a lonely accordion "
                                        "intro, a big singalong chorus, a heavy breakdown before "
                                        "the last chorus."));
    _description->setFixedHeight(72);
    bf->addRow(tr("Song:"), _description);
    _exclude = new QLineEdit(briefBox);
    _exclude->setPlaceholderText(tr("no synths, no slow ballad parts"));
    _exclude->setToolTip(tr("The planner leaves these out, and the variant picker avoids them. The "
                            "MIDI model itself reads no text."));
    bf->addRow(tr("Exclude:"), _exclude);
    // the song's three dials, as knobs: turn, or press Enter on one to type a value
    auto *knobRow = new QHBoxLayout();
    _minutes = new KnobWidget(tr("Length"), briefBox);
    _minutes->setRange(0.5, 8.0);
    _minutes->setSingleStep(0.5);
    _minutes->setDecimals(1);
    _minutes->setSuffix(tr(" min"));
    _minutes->setDefaultValue(3.0);
    _minutes->setValue(3.0);
    _minutes->setToolTip(tr("About how long the song should be.") + QLatin1Char('\n') + KnobWidget::usageHint());
    auto makeDial = [&](const QString &label, const QString &tip) {
        auto *knob = new KnobWidget(label, briefBox);
        knob->setRange(0, 100);
        knob->setSingleStep(1);
        knob->setSuffix(tr(" %"));
        knob->setDefaultValue(50);
        knob->setValue(50);
        knob->setToolTip(tip + QLatin1Char('\n') + KnobWidget::usageHint());
        return knob;
    };
    _weirdness = makeDial(tr("Weirdness"), tr("How adventurous the generator is: its temperature, top-p and top-k "
                                              "per section (and how unusual the planner may get)."));
    _accuracy = makeDial(tr("Accuracy"), tr("How strictly each section must have the wanted instruments, stay in key "
                                            "and fit the style when one of its variants is picked."));
    knobRow->addStretch(1);
    for (KnobWidget *knob : {_minutes, _weirdness, _accuracy}) {
        knob->setKnobSize(48);
        knobRow->addWidget(knob);
    }
    knobRow->addStretch(1);
    bf->addRow(knobRow);
    _planButton = new QPushButton(tr("Create plan"), briefBox);
    bf->addRow(_planButton);
    root->addWidget(briefBox);
    // while a plan is being written the button ends that request instead
    connect(_planButton, &QPushButton::clicked, this, [this]() {
        if (SongBuilder::instance()->isPlanning()) {
            SongBuilder::instance()->cancelPlan();
        } else {
            createPlan();
        }
    });

    // ---- Planner: what the language model is asked and answers, live ----
    auto *plannerRow = new QHBoxLayout();
    _plannerToggle = new QToolButton(content);
    _plannerToggle->setText(tr("Planner"));
    _plannerToggle->setCheckable(true);
    _plannerToggle->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    _plannerToggle->setAutoRaise(true);
    _plannerToggle->setToolTip(tr("What the language model is asked and what it answers: your request, its "
                                  "thinking (when the provider sends a summary) and every section as soon as it "
                                  "is written"));
    plannerRow->addWidget(_plannerToggle);
    plannerRow->addStretch(1);
    _clearButton = new QToolButton(content);
    _clearButton->setText(tr("Clear"));
    _clearButton->setAutoRaise(true);
    _clearButton->setToolTip(tr("Empties the planner's conversation (the plan stays) - not while the planner "
                                "writes"));
    plannerRow->addWidget(_clearButton);
    root->addLayout(plannerRow);
    _plannerPanel = new QWidget(content);
    auto *pp = new QVBoxLayout(_plannerPanel);
    pp->setContentsMargins(0, 0, 0, 0);
    _plannerScroll = new QScrollArea(_plannerPanel);
    _plannerScroll->setWidgetResizable(true);
    _plannerScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    _plannerScroll->setMinimumHeight(240);
    _plannerChat = new QWidget(_plannerScroll);
    _plannerLayout = new QVBoxLayout(_plannerChat);
    _plannerLayout->setContentsMargins(6, 6, 6, 6);
    _plannerLayout->setSpacing(3);
    _plannerLayout->addStretch(1); // the bubbles go in above it
    _plannerScroll->setWidget(_plannerChat);
    pp->addWidget(_plannerScroll);
    _plannerState = new QLabel(_plannerPanel);
    _plannerState->setWordWrap(true);
    _plannerState->setVisible(false);
    pp->addWidget(_plannerState);
    root->addWidget(_plannerPanel);
    connect(_plannerToggle, &QToolButton::toggled, this, [this](bool on) {
        _plannerPanel->setVisible(on);
        _plannerToggle->setArrowType(on ? Qt::DownArrow : Qt::RightArrow);
        AppPaths::settings()->setValue(key("planner_open"), on);
    });
    const bool plannerOpen = AppPaths::settings()->value(key("planner_open"), true).toBool();
    _plannerToggle->setChecked(plannerOpen);
    _plannerPanel->setVisible(plannerOpen);
    _plannerToggle->setArrowType(plannerOpen ? Qt::DownArrow : Qt::RightArrow);
    connect(_clearButton, &QToolButton::clicked, this, &SongPlanWidget::clearPlanner);
    clearPlanner(); // the hint how to start
    _plannerClock = new QTimer(this);
    _plannerClock->setInterval(1000);
    connect(_plannerClock, &QTimer::timeout, this, &SongPlanWidget::updatePlannerState);
    _writingTimer = new QTimer(this);
    _writingTimer->setSingleShot(true);
    _writingTimer->setInterval(120);
    connect(_writingTimer, &QTimer::timeout, this, &SongPlanWidget::plannerWriting);
    // the thinking streams in many small pieces: shown like the answer, a few
    // times a second, not laid out anew for every piece
    _thinkingTimer = new QTimer(this);
    _thinkingTimer->setSingleShot(true);
    _thinkingTimer->setInterval(120);
    connect(_thinkingTimer, &QTimer::timeout, this, &SongPlanWidget::renderThinking);

    // ---- Plan ----
    auto *planBox = new QGroupBox(tr("Plan"), content);
    auto *pl = new QVBoxLayout(planBox);
    _planHeader = new QLabel(planBox);
    _planHeader->setWordWrap(true);
    _planHeader->setTextInteractionFlags(Qt::TextSelectableByMouse);
    pl->addWidget(_planHeader);
    _sections = new QTreeWidget(planBox);
    _sections->setColumnCount(5);
    _sections->setHeaderLabels({tr("#"), tr("Section"), tr("Bars"),
                            //: column header: what a built section came out as (its bars and notes)
                            tr("Result"),
                            //: column header: how the plan makes a section (compose, continue, vary or repeat, with its instruments)
                            tr("How")});
    _sections->setRootIsDecorated(false);
    _sections->setAlternatingRowColors(true);
    _sections->setMinimumHeight(170);
    _sections->header()->setStretchLastSection(true);
    pl->addWidget(_sections);
    _warnings = new QLabel(planBox);
    _warnings->setWordWrap(true);
    _warnings->setVisible(false);
    pl->addWidget(_warnings);
    auto *refineRow = new QHBoxLayout();
    _refine = new QLineEdit(planBox);
    _refine->setPlaceholderText(tr("Change the plan, e.g. \"longer chorus, add a breakdown after "
                                   "chorus 2\""));
    _refineButton = new QPushButton(tr("Send"), planBox);
    refineRow->addWidget(_refine, 1);
    refineRow->addWidget(_refineButton);
    pl->addLayout(refineRow);
    _jsonToggle = new QToolButton(planBox);
    _jsonToggle->setText(tr("Plan as JSON (editable)"));
    _jsonToggle->setCheckable(true);
    _jsonToggle->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    _jsonToggle->setArrowType(Qt::RightArrow);
    _jsonToggle->setAutoRaise(true);
    auto *jsonRow = new QHBoxLayout();
    jsonRow->addWidget(_jsonToggle);
    jsonRow->addStretch();
    _recent = new QComboBox(planBox);
    _recent->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    _recent->setMinimumContentsLength(14);
    _recent->setToolTip(tr("The last plans - created, changed, built here or by MidiPilot or an MCP "
                           "client. Picking one loads it; the plan on screen is kept in the list, also "
                           "an edit that is not finished."));
    jsonRow->addWidget(_recent);
    pl->addLayout(jsonRow);
    connect(_recent, qOverload<int>(&QComboBox::activated), this, [this](int index) {
        const QString json = _recent->itemData(index).toString();
        if (!json.isEmpty()) {
            replacePlan(json);
            saveSettings();
            log(_plan.ok ? tr("Loaded the plan \"%1\" from the recent plans.").arg(_plan.title)
                         : tr("Loaded an unfinished edit from the recent plans."));
        }
        _recent->setCurrentIndex(0);
    });
    _planJson = new QPlainTextEdit(planBox);
    _planJson->setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));
    _planJson->setMinimumHeight(200);
    _planJson->setVisible(false);
    pl->addWidget(_planJson);
    root->addWidget(planBox);
    connect(_refineButton, &QPushButton::clicked, this, &SongPlanWidget::refinePlan);
    connect(_refine, &QLineEdit::returnPressed, this, &SongPlanWidget::refinePlan);
    connect(_jsonToggle, &QToolButton::toggled, this, [this](bool on) {
        _planJson->setVisible(on);
        _jsonToggle->setArrowType(on ? Qt::DownArrow : Qt::RightArrow);
    });
    auto *parseTimer = new QTimer(this);
    parseTimer->setSingleShot(true);
    parseTimer->setInterval(400);
    connect(_planJson, &QPlainTextEdit::textChanged, parseTimer, qOverload<>(&QTimer::start));
    connect(parseTimer, &QTimer::timeout, this, &SongPlanWidget::onPlanText);

    // ---- Build ----
    auto *buildBox = new QGroupBox(tr("Build"), content);
    auto *bl = new QVBoxLayout(buildBox);
    auto *pickRow = new QHBoxLayout();
    pickRow->addWidget(new QLabel(tr("Variant pick:"), buildBox));
    _picker = new QComboBox(buildBox);
    _picker->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    _picker->setMinimumContentsLength(16);
    _picker->addItem(tr("The score picks"), 0);
    _picker->addItem(tr("The language model picks"), 1);
    _picker->addItem(tr("You pick - listen first"), 2);
    _picker->addItem(tr("You pick - the language model suggests"), 3);
    _picker->setToolTip(tr("Who picks each section's variant from the ones the MIDI model wrote:\n"
                           "- the score: a heuristic (bars covered, instruments, drums, melodic lead, key) - "
                           "fast, no language-model calls;\n"
                           "- the language model: from the variants' summaries and the section's intent;\n"
                           "- you: the build waits after every section and a window lists the variants - each "
                           "one goes into the song for listening, on its own or with the song before it. The "
                           "next section is built on the one you use. With \"the language model suggests\" its "
                           "pick is marked."));
    pickRow->addWidget(_picker, 1);
    _pickButton = new QPushButton(tr("Pick Variant..."), buildBox);
    _pickButton->setToolTip(tr("Opens the pick window again - a section waits for your pick."));
    pickRow->addWidget(_pickButton);
    bl->addLayout(pickRow);
    connect(_pickButton, &QPushButton::clicked, this, &SongPlanWidget::showPickDialog);
    auto *modelRow = new QHBoxLayout();
    modelRow->addWidget(new QLabel(tr("MIDI model:"), buildBox));
    _midiModel = new QComboBox(buildBox);
    _midiModel->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    _midiModel->setMinimumContentsLength(16);
    _midiModel->setToolTip(tr("The model that writes the notes. With Orpheus (asigalov61) every "
                              "continue and variation comes from Orpheus (10 variants, the strongest "
                              "continuation) while new material (compose) comes from midi-composer "
                              "(skytnt), which takes tempo, meter, key and instruments natively. "
                              "\"As in the plan\" uses the plan's \"model\" field. Models marked "
                              "\"(native)\" run inside the editor - choose them with \"Models...\". "
                              "An Orpheus model on this PC composes with a midi-composer model on this "
                              "PC: install one too. The build's first line names the models and where "
                              "they run."));
    modelRow->addWidget(_midiModel, 1);
    if (NativeBackend::available()) {
        auto *models = new QPushButton(tr("Models..."), buildBox);
        models->setToolTip(tr("Models that run inside the editor: download, search Hugging Face, add "
                              "your own folder"));
        connect(models, &QPushButton::clicked, this, [this]() {
            NativeModelsDialog dialog(this, NativeModelsDialog::Purpose::Generate);
            dialog.exec();
            // a generator that was just installed is the one to build with
            dialog.chooseInstalled(_midiModel, {NativeModels::Family::MidiComposer, NativeModels::Family::Orpheus});
            // what was missing for the graphics card may be there now: looked
            // for again here, not on every visit of the tab
            MidiModelsSettings::recheckDevice();
        });
        modelRow->addWidget(models);
        // Processor or graphics card is one setting for all three tabs, on the
        // Settings page "MIDI Models": the tab names it and links there.
        _deviceInfo = new QLabel(buildBox);
        _deviceInfo->setTextFormat(Qt::RichText);  // updateDeviceInfo() escapes the device name
        _deviceInfo->setWordWrap(true);
        _deviceInfo->setStyleSheet(QStringLiteral("color: gray;"));
        connect(_deviceInfo, &QLabel::linkActivated, this, [this]() {
            if (_mainWindow) _mainWindow->openConfigOnMidiModelsTab();
        });
        connect(NativeModels::instance(), &NativeModels::changed, this, [this]() {
            fillMidiModels();
            updateDeviceInfo();  // the device may have changed
        });
        connect(MidiModelsSettings::instance(), &MidiModelsSettings::changed, this, [this]() { updateDeviceInfo(); });
    }
    bl->addLayout(modelRow);
    if (_deviceInfo) {
        bl->addWidget(_deviceInfo);
    }
    connect(_midiModel, qOverload<int>(&QComboBox::currentIndexChanged), this, [this](int) {
        // held for this window and stored (Generator/song_midi_model): a
        // build that names no model - build_song - runs with it
        ModelChoice::setChosen(ModelChoice::Purpose::Build, _midiModel->currentData().toString());
    });
    fillMidiModels();
    auto *buttons = new QHBoxLayout();
    _buildButton = new QPushButton(tr("Build song"), buildBox);
    _stopButton = new QPushButton(tr("Stop"), buildBox);
    _stopButton->setToolTip(tr("Ends the build at once: the section being generated is dropped (a run on a Space "
                               "still counts against its GPU quota). A section whose end is being filled keeps "
                               "what it has. With no build running it ends a plan request that is being "
                               "written."));
    _resumeButton = new QPushButton(tr("Resume"), buildBox);
    _resumeButton->setToolTip(tr("Goes on where the build stopped, with the build's own plan and the MIDI model, "
                                 "variant pick, weirdness and accuracy shown now: the section that was being "
                                 "generated is generated again; a waiting pick offers the same variants again. "
                                 "Works while the song's tab stays open - a build cannot be resumed after the "
                                 "editor restarts."));
    buttons->addWidget(_buildButton, 1);
    buttons->addWidget(_stopButton);
    buttons->addWidget(_resumeButton);
    bl->addLayout(buttons);
    _progress = new QProgressBar(buildBox);
    _progress->setTextVisible(true);
    _progress->setRange(0, 1);
    _progress->setValue(0);
    bl->addWidget(_progress);
    _status = new QLabel(buildBox);
    _status->setTextFormat(Qt::RichText);
    _status->setWordWrap(true);
    _status->setTextInteractionFlags(Qt::TextSelectableByMouse);
    bl->addWidget(_status);
    _log = new QListWidget(buildBox);
    _log->setMinimumHeight(150);
    _log->setWordWrap(true);
    bl->addWidget(_log);
    root->addWidget(buildBox);
    root->addStretch();
    connect(_buildButton, &QPushButton::clicked, this, &SongPlanWidget::build);
    connect(_resumeButton, &QPushButton::clicked, this, &SongPlanWidget::resume);
    connect(_stopButton, &QPushButton::clicked, this, []() {
        SongBuilder *builder = SongBuilder::instance();
        if (builder->isRunning()) {
            builder->stop();
        } else {
            builder->cancelPlan(); // never blocks: the reply is aborted
        }
    });
}

void SongPlanWidget::showEvent(QShowEvent *event) {
    QWidget::showEvent(event);
    // what the check found the first time; looked for again after
    // "Models..." - not on every visit of the tab
    updateDeviceInfo();
    fillLanguageModels(); // profiles and favourites may have changed in the Settings
    fillMidiModels();
    // (with a model on this PC chosen nothing asks a server unasked)
    const QString chosen = _midiModel->currentData().toString();
    if (!GeneratorService::instance()->backend()->schema().valid && !GeneratorService::instance()->isBusy()
            && !ModelChoice::runsOnThisPc(chosen.isEmpty() ? _plan.model : chosen)) {
        // midi-composer's variants come from its Space - read them once
        QPointer<SongPlanWidget> self(this);
        GeneratorService::instance()->backend()->loadSchema([self](bool ok, const UiText &) {
            if (self && ok) {
                self->fillMidiModels();
            }
        });
    }
}

void SongPlanWidget::replacePlan(const QString &planJson) {
    const QString before = _planJson->toPlainText();
    {
        const QSignalBlocker block(_planJson);
        _planJson->setPlainText(planJson);
    }
    onPlanText();
    remember({before, planJson}); // the text it replaces too, also a half-done edit
}

namespace {

// The name of a recent plan in the list, made when the list is shown (in the
// interface language of that moment). The setting keeps only the facts it is
// made of - title, sections, bars - so the list is not made by parsing every
// plan again and no shown text is stored.
QString recentLabel(const QString &title, int sections, int bars) {
    // one arg() for all: a "%2" in the title must stay text
    return SongPlanWidget::tr("%1 - %n section(s), %2", nullptr, sections)
        .arg(title, SongPlanWidget::tr("%n bar(s)", "%1 - %n section(s), %2", bars));
}

// Stores the facts of recentLabel() in a history entry (and drops a shown
// label an older version stored).
void storeLabelFacts(QJsonObject &entry, const SongPlan::Plan &plan) {
    entry.remove(QStringLiteral("label"));
    entry.insert(QStringLiteral("title"), plan.title);
    entry.insert(QStringLiteral("sections"), int(plan.sections.size()));
    entry.insert(QStringLiteral("bars"), plan.totalBars());
}

} // namespace

void SongPlanWidget::remember(const QStringList &texts) {
    const QString now = QDateTime::currentDateTime().toString(Qt::ISODate);
    QJsonArray added;  // newest first
    for (const QString &text : texts) {
        if (text.trimmed().isEmpty()) {
            continue;
        }
        const SongPlan::Plan plan = SongPlan::parse(text);
        QJsonObject entry;
        entry.insert(QStringLiteral("time"), now);
        if (plan.ok) {
            entry.insert(QStringLiteral("plan"), SongPlan::toJson(plan)); // one spelling, so duplicates are found
            storeLabelFacts(entry, plan);
        } else {
            // an edit that does not parse (yet) is kept as it was typed
            entry.insert(QStringLiteral("text"), text);
        }
        added.prepend(entry);
    }
    if (added.isEmpty()) {
        return;
    }
    auto sameAs = [](const QJsonObject &a, const QJsonObject &b) {
        return a.contains(QStringLiteral("plan"))
            ? a.value(QStringLiteral("plan")).toString() == b.value(QStringLiteral("plan")).toString()
            : a.value(QStringLiteral("text")).toString() == b.value(QStringLiteral("text")).toString()
                  && !b.contains(QStringLiteral("plan"));
    };
    auto s = AppPaths::settings();
    const QJsonArray old = QJsonDocument::fromJson(
        s->value(QStringLiteral("Generator/song_plan_history")).toString().toUtf8()).array();
    QJsonArray list;
    for (const QJsonValue &v : added) {
        const QJsonObject entry = v.toObject();
        bool known = false;
        for (const QJsonValue &w : list) {
            known = known || sameAs(entry, w.toObject());
        }
        if (!known) list.append(entry);
    }
    for (const QJsonValue &v : old) {
        if (list.size() >= 12) break;
        QJsonObject entry = v.toObject();
        bool known = false;
        for (const QJsonValue &w : list) {
            known = known || sameAs(entry, w.toObject());
        }
        if (known) continue;
        if (entry.contains(QStringLiteral("plan"))) {
            if (!entry.contains(QStringLiteral("sections"))) {
                // stored before the list kept the facts of its names: once, here
                const SongPlan::Plan plan = SongPlan::parse(entry.value(QStringLiteral("plan")).toString());
                if (!plan.ok) continue;
                storeLabelFacts(entry, plan);
            }
        } else {
            entry.remove(QStringLiteral("label")); // (a shown text an older version stored)
        }
        list.append(entry);
    }
    s->setValue(QStringLiteral("Generator/song_plan_history"),
                QString::fromUtf8(QJsonDocument(list).toJson(QJsonDocument::Compact)));
    fillRecent();
}

void SongPlanWidget::fillRecent() {
    if (!_recent) {
        return;
    }
    const QJsonArray list = QJsonDocument::fromJson(AppPaths::settings()
        ->value(QStringLiteral("Generator/song_plan_history")).toString().toUtf8()).array();
    const QSignalBlocker block(_recent);
    _recent->clear();
    _recent->addItem(tr("Recent plans (%1)").arg(list.size()), QString());
    for (const QJsonValue &v : list) {
        const QJsonObject o = v.toObject();
        const bool isPlan = o.contains(QStringLiteral("plan"));
        const QString text = o.value(isPlan ? QStringLiteral("plan") : QStringLiteral("text")).toString();
        if (text.trimmed().isEmpty()) continue;
        QString label;
        if (!isPlan) {
            label = tr("Unfinished edit (not a valid plan): %1").arg(text.simplified().left(40));
        } else if (o.contains(QStringLiteral("sections"))) {
            label = recentLabel(o.value(QStringLiteral("title")).toString(), o.value(QStringLiteral("sections")).toInt(),
                                o.value(QStringLiteral("bars")).toInt());
        } else {
            // (an entry stored before the list kept the facts of its names)
            const SongPlan::Plan plan = SongPlan::parse(text);
            if (!plan.ok) continue;
            label = recentLabel(plan.title, int(plan.sections.size()), plan.totalBars());
        }
        const QDateTime when = QDateTime::fromString(o.value(QStringLiteral("time")).toString(), Qt::ISODate);
        // (date and time of the interface language)
        _recent->addItem(tr("%1 (%2)").arg(label, QLocale().toString(when.toLocalTime(), QLocale::ShortFormat)), text);
    }
    _recent->setCurrentIndex(0);
}

void SongPlanWidget::fillMidiModels() {
    const QString saved = ModelChoice::chosen(ModelChoice::Purpose::Build);
    const QSignalBlocker block(_midiModel);
    _midiModel->clear();
    _midiModel->addItem(tr("As in the plan (midi-composer by default)"), QString());
    for (const QString &m : GeneratorService::instance()->allModels()) {
        _midiModel->addItem(NativeModels::shownName(m), m);
    }
    if (!saved.isEmpty() && _midiModel->findData(saved) < 0) {
        _midiModel->addItem(NativeModels::shownName(saved), saved); // a model the list does not know (yet)
    }
    _midiModel->setCurrentIndex(qMax(0, _midiModel->findData(saved)));
}

void SongPlanWidget::fillLanguageModels() {
    const QString profile = SongBuilder::languageModelProfile();
    const QString model = SongBuilder::languageModelModel();
    const QSignalBlocker block(_llm);
    _llm->clear();
    const QString pilotModel = AppPaths::settings()->value(QStringLiteral("AI/model")).toString();
    _llm->addItem(tr("MidiPilot's connection (%1)").arg(pilotModel), QStringList{QString(), QString()});
    int select = 0;
    for (const QString &name : ProviderProfileStore::profileNames()) {
        bool ok = false;
        const ProviderProfileStore::Profile p = ProviderProfileStore::load(name, &ok);
        if (!ok) {
            continue;
        }
        QStringList models;
        if (!p.model.isEmpty()) {
            models << p.model;
        }
        QStringList favourites =
            ModelFavorites::favorites(ProviderProfileStore::modelScopeIdForProfile(name)).values();
        favourites.sort(Qt::CaseInsensitive);
        for (const QString &f : favourites) {
            if (!models.contains(f)) models << f;
        }
        if (name == profile && !model.isEmpty() && !models.contains(model)) {
            models << model;
        }
        for (const QString &m : models) {
            _llm->addItem(QStringLiteral("%1: %2").arg(name, m), QStringList{name, m});
            if (name == profile && m == (model.isEmpty() ? p.model : model)) {
                select = _llm->count() - 1;
            }
        }
    }
    _llm->setCurrentIndex(select);
}

void SongPlanWidget::loadSettings() {
    auto s = AppPaths::settings();
    _style->setText(s->value(key("style")).toString());
    _description->setPlainText(s->value(key("description")).toString());
    _exclude->setText(s->value(key("exclude")).toString());
    _minutes->setValue(s->value(key("minutes"), 3.0).toDouble());
    _weirdness->setValue(s->value(key("weirdness"), 50).toInt());
    _accuracy->setValue(s->value(key("accuracy"), 50).toInt());
    // "picker" replaced the on/off "ai_picks" (the language model or the score)
    const int picker = s->contains(key("picker")) ? s->value(key("picker")).toInt()
                                                  : (s->value(key("ai_picks"), true).toBool() ? 1 : 0);
    _picker->setCurrentIndex(qMax(0, _picker->findData(picker)));
    _planJson->setPlainText(s->value(key("plan")).toString());
}

void SongPlanWidget::saveSettings() {
    if (_saveTimer) {
        _saveTimer->stop(); // stored now
    }
    auto s = AppPaths::settings();
    s->setValue(key("style"), _style->text());
    s->setValue(key("description"), _description->toPlainText());
    s->setValue(key("exclude"), _exclude->text());
    s->setValue(key("minutes"), _minutes->value());
    s->setValue(key("weirdness"), _weirdness->intValue());
    s->setValue(key("accuracy"), _accuracy->intValue());
    s->setValue(key("picker"), _picker->currentData().toInt());
    s->setValue(key("plan"), _planJson->toPlainText());
}

void SongPlanWidget::savePlan() {
    AppPaths::settings()->setValue(key("plan"), _planJson->toPlainText());
}

void SongPlanWidget::flushSettings() {
    if (_saveTimer && _saveTimer->isActive()) {
        saveSettings();
    }
}

SongPlanWidget::~SongPlanWidget() {
    // the editor closes within a second of the last edit
    flushSettings();
}

void SongPlanWidget::restoreBrief() {
    if (!_hasOwnBrief) {
        return;
    }
    _hasOwnBrief = false;
    // set like typing: stored as the user's again
    _style->setText(_ownBrief.style);
    _description->setPlainText(_ownBrief.description);
    _exclude->setText(_ownBrief.exclude);
    _minutes->setValue(_ownBrief.minutes);
    _weirdness->setValue(int(std::lround(_ownBrief.weirdness * 100.0)));
    _accuracy->setValue(int(std::lround(_ownBrief.accuracy * 100.0)));
    saveSettings();
    if (_restoreNote) {
        _restoreNote->setText(tr("Your description is back in the fields."));
    }
    log(tr("Restored your description."));
}

SongPlan::Brief SongPlanWidget::brief() const {
    SongPlan::Brief b;
    b.style = _style->text();
    b.description = _description->toPlainText();
    b.exclude = _exclude->text();
    b.minutes = _minutes->value();
    b.weirdness = _weirdness->value() / 100.0;
    b.accuracy = _accuracy->value() / 100.0;
    return b;
}

void SongPlanWidget::createPlan() {
    saveSettings();
    const QString planner = SongBuilder::instance()->plannerName();
    if (!planner.isEmpty()) {
        log(tr("Planner (%1): planning \"%2\"...")
                .arg(planner, (_style->text() + QStringLiteral(" ") + _description->toPlainText())
                                  .simplified().left(80)));
    }
    UiText error;
    if (!SongBuilder::instance()->requestPlan(brief(), QString(), &error)) {
        planRefused(error.display());
    }
    updateButtons();
}

void SongPlanWidget::refinePlan() {
    const QString instruction = _refine->text().trimmed();
    // Enter while the plan is still being written keeps the typed instruction
    if (instruction.isEmpty() || !_plan.ok || SongBuilder::instance()->isPlanning()) {
        return;
    }
    UiText error;
    if (!SongBuilder::instance()->refinePlan(SongPlan::toJson(_plan), instruction, QString(), &error)) {
        planRefused(error.display()); // the instruction stays in the line
        updateButtons();
        return;
    }
    log(tr("You: %1").arg(instruction));
    _refine->clear();
    updateButtons();
}

void SongPlanWidget::planRefused(const QString &error) {
    // nothing went out: no request bubble, no running time - only the reason
    delete _placeholder.data();
    plannerBubble(QStringLiteral("note"), QString(), tr("<b>Not sent:</b> %1").arg(error.toHtmlEscaped()));
    log(tr("Planner: %1").arg(error));
    setStatus(error, true);
}

SongBuilder::Options SongPlanWidget::buildOptions() const {
    SongBuilder::Options options;
    const int picker = _picker->currentData().toInt();
    options.aiPicks = picker == 1 || picker == 3;
    options.userPicks = picker == 2 || picker == 3;
    options.weirdness = _weirdness->value() / 100.0;
    options.accuracy = _accuracy->value() / 100.0;
    options.style = _style->text();
    options.exclude = _exclude->text();
    options.midiModel = _midiModel->currentData().toString();
    return options;
}

QStringList SongPlanWidget::shownWarnings() const {
    // the planner's corrections belong to its answer as it arrived: once the
    // text is edited they no longer describe it
    QList<UiText> warnings = _plan.warnings;
    if (!_correctedJson.isEmpty() && _planJson->toPlainText().trimmed() == _correctedJson.trimmed()) {
        warnings = _corrections + warnings;
    }
    return SongPlan::display(warnings);
}

void SongPlanWidget::showResults() {
    // Only onto the rows of the build's own plan: the Result column belongs to
    // the plan the build runs on, not to whatever plan is on screen.
    SongBuilder *builder = SongBuilder::instance();
    if (!_plan.ok || SongPlan::toJson(_plan) != SongPlan::toJson(builder->plan())) {
        return;
    }
    const QList<SongBuilder::SectionResult> results = builder->results();
    for (int i = 0; i < results.size(); ++i) {
        QTreeWidgetItem *item = _sections->topLevelItem(i);
        if (!item) {
            break;
        }
        const SongBuilder::SectionResult &r = results.at(i);
        item->setText(3, tr("bars %1-%2, %n note(s)", nullptr, r.notes).arg(r.firstBar).arg(r.firstBar + r.bars - 1));
        item->setToolTip(3, r.how.display());
    }
    _sections->resizeColumnToContents(3);
}

void SongPlanWidget::onPlanText() {
    const QString text = _planJson->toPlainText().trimmed();
    _plan = text.isEmpty() ? SongPlan::Plan() : SongPlan::parse(text);
    showPlan();
    updateButtons();
}

void SongPlanWidget::showPlan() {
    if (!_plan.ok) {
        _sections->clear();
        const QString text = _planJson->toPlainText().trimmed();
        _planHeader->setText(text.isEmpty()
            ? tr("No plan yet - describe the song and click Create plan (or write the JSON).")
            : tr("<b>The plan has an error:</b> %1").arg(_plan.error.display().toHtmlEscaped()));
        _warnings->setVisible(false);
        return;
    }
    showSections(_plan, false);
    // "How" is the last column: a long instrument list is elided there (the
    // tooltip has it), so the result stays in view in the narrow dock.
    const QStringList warnings = shownWarnings();
    _warnings->setVisible(!warnings.isEmpty());
    _warnings->setText(tr("Corrected: %1").arg(warnings.join(QStringLiteral("; "))));
    int generations = 0;
    for (const SongPlan::Section &s : _plan.sections) {
        if (s.source != SongPlan::Source::Repeat) ++generations;
    }
    _buildButton->setToolTip(tr("%n generator run(s) (one per compose, continue and vary section) - repeats "
                                "are copied.", nullptr, generations));
}

QString SongPlanWidget::sectionHow(const SongPlan::Plan &plan, const SongPlan::Section &s) const {
    // Section names, titles and the like come from the language model: they go
    // into one arg() call with everything else, so that a "%2" in them stays
    // text instead of being filled by the next arg().
    if (s.source == SongPlan::Source::Repeat) {
        // %2: the transposition in semitones with its sign ("+2", "-3")
        return s.transpose ? tr("repeat %1 (%2)").arg(s.repeatOf, (s.transpose > 0 ? QStringLiteral("+") : QString())
                                                                    + QString::number(s.transpose))
                           : tr("repeat %1").arg(s.repeatOf);
    }
    if (s.source == SongPlan::Source::Continue) {
        return s.instruments.isEmpty()
            ? tr("continue")
            : s.drums ? tr("continue: %1 + drums").arg(instrumentList(s.instruments))
                      : tr("continue: %1").arg(instrumentList(s.instruments));
    }
    if (s.source == SongPlan::Source::Vary) {
        return s.instruments.isEmpty()
            ? tr("vary %1 (first %n bar(s))", nullptr, s.keep).arg(s.repeatOf)
            : s.drums ? tr("vary %1 (first %n bar(s)): %2 + drums", nullptr, s.keep)
                            .arg(s.repeatOf, instrumentList(s.instruments))
                      : tr("vary %1 (first %n bar(s)): %2", nullptr, s.keep).arg(s.repeatOf, instrumentList(s.instruments));
    }
    const QString instruments = instrumentList(s.instruments.isEmpty() ? plan.band : s.instruments);
    return s.drums ? tr("compose: %1 + drums").arg(instruments) : tr("compose: %1").arg(instruments);
}

void SongPlanWidget::showSections(const SongPlan::Plan &plan, bool writing) {
    _sections->clear();
    const QString band = bandText(plan);
    if (writing) {
        _planHeader->setText(tr("<b>Writing the plan...</b> %1 - %2 BPM, %3, key %4, %n section(s) so far"
                                "<br>Band: %5", nullptr, int(plan.sections.size()))
                                 .arg(plan.title.toHtmlEscaped(), QString::number(plan.bpm), plan.timeSignature,
                                      plan.key, band));
        _warnings->setVisible(false);
    } else {
        const int seconds = int(std::lround(plan.seconds()));
        _planHeader->setText(tr("<b>%1</b> - %2 BPM, %3, key %4, %n bar(s), about %5:%6<br>Band: %7", nullptr,
                                plan.totalBars())
                                 .arg(plan.title.toHtmlEscaped(), QString::number(plan.bpm), plan.timeSignature,
                                      plan.key, QString::number(seconds / 60),
                                      QString::number(seconds % 60).rightJustified(2, QLatin1Char('0')), band));
    }
    for (int i = 0; i < plan.sections.size(); ++i) {
        const SongPlan::Section &s = plan.sections.at(i);
        const QString how = sectionHow(plan, s);
        auto *item = new QTreeWidgetItem(_sections);
        item->setText(0, QString::number(i + 1));
        item->setText(1, s.name);
        item->setText(2, QString::number(s.bars));
        item->setText(4, how);
        item->setToolTip(1, s.intent);
        item->setToolTip(4, s.intent.isEmpty() ? how : how + QStringLiteral("\n") + s.intent);
    }
    for (int c = 0; c < 4; ++c) {
        _sections->resizeColumnToContents(c);
    }
    if (writing && _sections->topLevelItemCount() > 0) {
        _sections->scrollToItem(_sections->topLevelItem(_sections->topLevelItemCount() - 1));
    }
}

// ---- the planner's conversation ---------------------------------------------------------------
// Chat bubbles as in MidiPilot: the request on the right, the model's thinking and the
// planner's answer (filled section by section while it streams) on the left, notes centred.

namespace {

QString timeCaption(const QString &who) {
    return QDateTime::currentDateTime().toString(QStringLiteral("HH:mm:ss")) + QStringLiteral("  ")
           + QChar(0x00B7) + QStringLiteral("  ") + who;
}

} // namespace

QLabel *SongPlanWidget::plannerBubble(const QString &role, const QString &caption, const QString &html) {
    const bool dark = Appearance::shouldUseDarkMode();
    const bool user = role == QLatin1String("user");
    if (!caption.isEmpty()) {
        auto *label = new QLabel(caption, _plannerChat);
        label->setTextFormat(Qt::PlainText);  // names a client and a model: text, never markup
        label->setStyleSheet(QStringLiteral("color: %1; font-size: 10px; padding: 0px 4px; background: transparent;")
                                 .arg(dark ? QStringLiteral("#AAA") : QStringLiteral("#888")));
        label->setAlignment(user ? Qt::AlignRight | Qt::AlignVCenter : Qt::AlignLeft | Qt::AlignVCenter);
        _plannerLayout->insertWidget(_plannerLayout->count() - 1, label);
    }
    auto *bubble = new QLabel(html, _plannerChat);
    bubble->setTextFormat(Qt::RichText);
    bubble->setWordWrap(true);
    bubble->setTextInteractionFlags(Qt::TextSelectableByMouse | Qt::TextSelectableByKeyboard);
    if (user) {
        bubble->setStyleSheet(QStringLiteral("background-color: %1; color: white; border-radius: 10px; "
                                             "padding: 8px 12px; margin-left: 28px;")
                                  .arg(dark ? QStringLiteral("#0063B1") : QStringLiteral("#0078D4")));
    } else if (role == QLatin1String("planner")) {
        bubble->setStyleSheet(QStringLiteral("background-color: %1; color: %2; border-radius: 10px; "
                                             "padding: 8px 12px; margin-right: 28px;")
                                  .arg(dark ? QStringLiteral("#2A2A2A") : QStringLiteral("#F0F0F0"),
                                       dark ? QStringLiteral("#DDD") : QStringLiteral("#222")));
    } else if (role == QLatin1String("thinking")) {
        bubble->setStyleSheet(QStringLiteral("color: %1; font-style: italic; border-left: 3px solid %2; "
                                             "padding: 4px 10px; margin-right: 28px; background: transparent;")
                                  .arg(dark ? QStringLiteral("#9A9A9A") : QStringLiteral("#777"),
                                       dark ? QStringLiteral("#555") : QStringLiteral("#BBB")));
    } else {
        // a note between the bubbles: ready, failed, how to start
        bubble->setStyleSheet(QStringLiteral("color: %1; font-style: italic; padding: 4px; background: transparent;")
                                  .arg(dark ? QStringLiteral("#999") : QStringLiteral("gray")));
        bubble->setAlignment(Qt::AlignCenter);
    }
    _plannerLayout->insertWidget(_plannerLayout->count() - 1, bubble);
    plannerFollow(true);
    return bubble;
}

void SongPlanWidget::plannerFollow(bool force) {
    QScrollBar *bar = _plannerScroll->verticalScrollBar();
    if (!force && bar->value() < bar->maximum() - 24) {
        return; // read further up: stay there
    }
    // after the layout took the new size
    QTimer::singleShot(40, this, [this]() {
        QScrollBar *b = _plannerScroll->verticalScrollBar();
        b->setValue(b->maximum());
    });
}

void SongPlanWidget::clearPlanner() {
    // Not while the planner writes: the next piece of its answer would bring
    // every bubble back below the note (the button is off then, too).
    if (SongBuilder::instance()->isPlanning()) {
        return;
    }
    while (_plannerLayout->count() > 1) { // the trailing stretch stays
        QLayoutItem *item = _plannerLayout->takeAt(0);
        delete item->widget();
        delete item;
    }
    _thinkingBubble = nullptr;
    _answerBubble = nullptr;
    _placeholder = plannerBubble(QStringLiteral("note"), QString(),
                                 tr("Create plan sends your description to the language model - its answer "
                                    "shows here while it is written."));
}

void SongPlanWidget::renderAnswer() {
    if (!_answerBubble) {
        _answerBubble = plannerBubble(QStringLiteral("planner"), timeCaption(tr("Planner")), QString());
    }
    QStringList parts;
    if (!_answerHead.isEmpty()) parts << _answerHead;
    if (!_answerLines.isEmpty()) parts << _answerLines.join(QStringLiteral("<br>"));
    if (!_answerFoot.isEmpty()) parts << _answerFoot;
    _answerBubble->setText(parts.join(QStringLiteral("<br><br>")));
    plannerFollow(false);
}

void SongPlanWidget::plannerRequest(const QString &model, const QString &request, bool change,
                                    const QString &source, const QString &basePlanJson) {
    _refining = change;
    // what changed is told against the plan that was sent (an MCP client may
    // send its own), not against the one this tab shows
    _planBefore = _refining ? SongPlan::parse(basePlanJson) : SongPlan::Plan();
    _announced = 0;
    _headerDecided = false;
    _headerAnnounced = false;
    _changedSections = 0;
    _thinkingOpen = false;
    _writing.clear();
    _thinkingTimer->stop();
    _thinkingText.clear();
    _answerHead.clear();
    _answerLines.clear();
    _answerFoot.clear();
    _thinkingBubble = nullptr;
    _answerBubble = nullptr;
    _plannerStarted = QDateTime::currentMSecsSinceEpoch();
    delete _placeholder.data();
    // the request of an MCP client or MidiPilot shows who sent it
    const QString who = source.isEmpty() ? tr("You") : source;
    plannerBubble(QStringLiteral("user"), timeCaption(tr("%1 %2 %3").arg(who, QString(QChar(0x2192)), model)),
                  request.toHtmlEscaped().replace(QLatin1Char('\n'), QStringLiteral("<br>")));
    _plannerState->setVisible(true);
    _plannerClock->start();
    updatePlannerState();
    if (_plannerToggle && !_plannerToggle->isChecked()) {
        _plannerToggle->setChecked(true);
    }
    if (!SongBuilder::instance()->isRunning()) {
        _scroll->ensureWidgetVisible(_plannerScroll); // (a running build keeps its log in view)
    }
    updateButtons(); // Clear is off while the planner writes
}

void SongPlanWidget::plannerThinking(const QString &delta) {
    if (delta.isEmpty()) {
        return;
    }
    if (!_thinkingBubble) {
        _thinkingBubble = plannerBubble(QStringLiteral("thinking"), timeCaption(tr("Thinking")), QString());
        _thinkingOpen = true;
    }
    _thinkingText += delta;
    if (!_thinkingTimer->isActive()) {
        _thinkingTimer->start();
    }
}

void SongPlanWidget::renderThinking() {
    if (!_thinkingBubble) {
        return;
    }
    _thinkingBubble->setText(_thinkingText.trimmed().toHtmlEscaped().replace(QLatin1Char('\n'), QStringLiteral("<br>")));
    plannerFollow(false);
    updatePlannerState();
}

void SongPlanWidget::plannerWriting() {
    QStringList fieldsRead;
    const SongPlan::Plan partial = SongPlan::parsePartial(_writing, &fieldsRead);
    if (!partial.band.isEmpty()) {
        plannerAnnounce(partial, fieldsRead, false);
        // the table fills while the plan is written - not while a build runs
        // on the plan on screen, whose rows get its results
        if (!_refining && partial.ok && !SongBuilder::instance()->isRunning()) {
            showSections(partial, true);
        }
    }
    updatePlannerState();
}

void SongPlanWidget::plannerAnnounce(const SongPlan::Plan &plan, const QStringList &fieldsRead, bool complete) {
    if (plan.band.isEmpty()) {
        return;
    }
    _thinkingOpen = false;
    bool changed = false;
    // The header once its fields were all read: a cut of the plan before then
    // holds defaults for the rest (no drums, no lead - for a change even
    // "Untitled song"), which would stand in the bubble for good and, for a
    // change, report a header change that is none.
    if (!_headerDecided && SongPlan::headerReadable(fieldsRead, complete)) {
        _headerDecided = true;
        if (!_refining || SongPlan::headerDiffers(plan, _planBefore)) {
            _headerAnnounced = true;
            _answerHead = tr("<b>%1</b> - %2 BPM, %3, key %4<br>Band: %5")
                              .arg(plan.title.toHtmlEscaped(), QString::number(plan.bpm), plan.timeSignature,
                                   plan.key, bandText(plan));
            changed = true;
        }
    }
    for (int i = _announced; i < plan.sections.size(); ++i) {
        const SongPlan::Section &s = plan.sections.at(i);
        const QString how = sectionHow(plan, s);
        QString mark;
        if (_refining) {
            const SongPlan::Section *before = nullptr;
            for (const SongPlan::Section &b : _planBefore.sections) {
                if (b.name.compare(s.name, Qt::CaseInsensitive) == 0) before = &b;
            }
            if (before && before->bars == s.bars && sectionHow(_planBefore, *before) == how
                && before->intent == s.intent) {
                continue; // unchanged: not repeated
            }
            mark = before ? QStringLiteral("changed") : QStringLiteral("new");
            ++_changedSections;
        }
        QString line = tr("%1. <b>%2</b> - %n bar(s), %3", nullptr, s.bars)
                           .arg(QString::number(i + 1), s.name.toHtmlEscaped(), how.toHtmlEscaped());
        if (mark == QLatin1String("changed")) {
            line = tr("changed: %1", "a section of the plan").arg(line);
        } else if (mark == QLatin1String("new")) {
            line = tr("new: %1", "a section of the plan").arg(line);
        }
        if (!s.intent.isEmpty()) {
            line += QStringLiteral("<br>&nbsp;&nbsp;&nbsp;&nbsp;<i>%1</i>").arg(s.intent.toHtmlEscaped());
        }
        _answerLines << line;
        changed = true;
    }
    _announced = qMax(_announced, int(plan.sections.size()));
    if (changed) {
        renderAnswer();
    }
}

void SongPlanWidget::plannerDone(bool ok, const QString &error, const SongPlan::Plan &plan, bool cancelled) {
    if (!SongBuilder::instance()->isPlanning()) {
        _plannerClock->stop();
        _plannerState->setVisible(false);
    }
    // the time only for an answer to a request that went out
    const qint64 ms = _plannerStarted > 0 ? QDateTime::currentMSecsSinceEpoch() - _plannerStarted : 0;
    const qint64 took = ms / 1000;  // said when the answer took a measured time (ms > 0)
    if (!SongBuilder::instance()->isPlanning()) {
        _plannerStarted = 0;
    }
    _thinkingOpen = false;
    if (cancelled) {
        delete _placeholder.data();
        plannerBubble(QStringLiteral("note"), QString(),
                      ms > 0 ? tr("<b>Cancelled</b> (%1 s)").arg(took) : tr("<b>Cancelled</b>"));
        return;
    }
    if (!ok) {
        delete _placeholder.data();
        plannerBubble(QStringLiteral("note"), QString(),
                      ms > 0 ? tr("<b>Failed:</b> %1 (%2 s)").arg(error.toHtmlEscaped()).arg(took)
                             : tr("<b>Failed:</b> %1").arg(error.toHtmlEscaped()));
        return;
    }
    const int seconds = int(std::lround(plan.seconds()));
    const QString bars = tr("%n bar(s)", "Plan ready - %n section(s), %1", plan.totalBars());
    QString text = ms > 0
        ? tr("<b>Plan ready</b> - %n section(s), %1, about %2:%3 (%4 s).", nullptr, int(plan.sections.size()))
              .arg(bars).arg(seconds / 60).arg(seconds % 60, 2, 10, QLatin1Char('0')).arg(took)
        : tr("<b>Plan ready</b> - %n section(s), %1, about %2:%3.", nullptr, int(plan.sections.size()))
              .arg(bars).arg(seconds / 60).arg(seconds % 60, 2, 10, QLatin1Char('0'));
    if (_refining) {
        QStringList removed;
        for (const SongPlan::Section &b : _planBefore.sections) {
            bool kept = false;
            for (const SongPlan::Section &s : plan.sections) {
                if (s.name.compare(b.name, Qt::CaseInsensitive) == 0) kept = true;
            }
            if (!kept) removed << b.name;
        }
        text += QLatin1Char(' ') + (_changedSections == 0 && removed.isEmpty() && !_headerAnnounced
                                        ? tr("Nothing changed.")
                                        : tr("%n section(s) changed or new.", nullptr, _changedSections));
        if (!removed.isEmpty()) {
            text += QLatin1Char(' ') + tr("Removed: %1.").arg(removed.join(QStringLiteral(", ")).toHtmlEscaped());
        }
    }
    if (!plan.warnings.isEmpty()) {
        text += QStringLiteral("<br>")
                + tr("Corrected: %1").arg(SongPlan::display(plan.warnings).join(QStringLiteral("; ")).toHtmlEscaped());
    }
    _answerFoot = text;
    renderAnswer();
}

void SongPlanWidget::updatePlannerState() {
    if (!SongBuilder::instance()->isPlanning()) {
        _plannerClock->stop();
        _plannerState->setVisible(false);
        return;
    }
    const qint64 seconds = (QDateTime::currentMSecsSinceEpoch() - _plannerStarted) / 1000;
    QString text;
    if (_announced > 0) {
        text = _refining ? tr("Writing the changed plan - %n section(s) so far... %1 s", nullptr, _announced).arg(seconds)
                         : tr("Writing the plan - %n section(s) so far... %1 s", nullptr, _announced).arg(seconds);
    } else if (!_writing.isEmpty()) {
        text = tr("Writing the plan... %1 s").arg(seconds);
    } else if (_thinkingOpen) {
        text = tr("Thinking... %1 s").arg(seconds);
    } else {
        text = tr("Waiting for the language model... %1 s (it may think a while before it writes)").arg(seconds);
    }
    _plannerState->setText(QStringLiteral("<i>%1</i>").arg(text.toHtmlEscaped()));
}

void SongPlanWidget::build() {
    // A build opens a tab of its own and brings it to the front for every
    // preview; a live collaboration session keeps the editor on one document.
    const UiText refusal = GeneratorService::instance()->liveSessionRefusal();
    if (!refusal.isEmpty()) {
        setStatus(refusal.display(), true);
        return;
    }
    onPlanText();
    if (!_plan.ok) {
        setStatus(tr("The plan is not valid: %1").arg(_plan.error.display()), true);
        return;
    }
    remember({_planJson->toPlainText()}); // a hand-edited plan is kept as built
    saveSettings();
    const SongBuilder::Options options = buildOptions();
    UiText error;
    // (the source is a key: GeneratorService::sourceText() shows it)
    if (!SongBuilder::instance()->start(_plan, _mainWindow, options, QStringLiteral("the Song Plan tab"), &error)) {
        setStatus(error.display(), true);
    }
    updateButtons();
}

void SongPlanWidget::showPickDialog() {
    if (!SongBuilder::instance()->isWaitingForPick()) {
        return;
    }
    if (!_pickDialog) {
        // over the main window, not the narrow dock
        SongBuilder *builder = SongBuilder::instance();
        _pickDialog = new VariantPickDialog(_mainWindow, builder,
                                            _mainWindow ? static_cast<QWidget *>(_mainWindow) : this);
        _pickDialog->setWindowTitle(tr("Pick a Variant - Song Plan"));
        VariantPickDialog *dialog = _pickDialog;
        // no edit under a playing preview of the song
        connect(builder, &SongBuilder::songAboutToChange, dialog, []() { VariantPreview::instance()->stop(); });
        connect(builder, &SongBuilder::sectionDone, dialog, [dialog](int, const UiText &text) {
            if (dialog->isVisible()) dialog->waitForNext(text.display());
        });
        connect(builder, &SongBuilder::status, dialog,
                [dialog](const UiText &text) { dialog->setStatusText(text.display()); });
        connect(builder, &SongBuilder::finished, dialog, &QWidget::hide);
        connect(builder, &SongBuilder::failed, dialog, &QWidget::hide);
        connect(builder, &SongBuilder::stopped, dialog, &QWidget::hide);
    }
    _pickDialog->showOffer();
}

void SongPlanWidget::resume() {
    // Stopped for a live collaboration session: it goes on after it.
    const UiText refusal = GeneratorService::instance()->liveSessionRefusal();
    if (!refusal.isEmpty()) {
        setStatus(refusal.display(), true);
        return;
    }
    // Resume goes on with what the tab shows now - the MIDI model (after a
    // quota stop, perhaps one on this PC), the picker and the knobs - but with
    // the build's own plan: the song's first sections were built from it.
    SongBuilder *builder = SongBuilder::instance();
    saveSettings();
    const SongBuilder::Options options = buildOptions();
    const QString builtPlan = SongPlan::toJson(builder->plan());
    const bool otherPlanShown = !_plan.ok || SongPlan::toJson(_plan) != builtPlan;
    UiText error;
    if (!builder->resume(&error, &options)) {
        setStatus(error.display(), true);
        updateButtons();
        return;
    }
    if (otherPlanShown) {
        replacePlan(builtPlan); // the plan that was on screen stays in the recent plans
        savePlan();
        log(tr("Resume continues the plan the build started with - the plan that was on screen is kept in "
               "Recent plans."));
    }
    showResults();
    log(tr("Resumed."));
    updateButtons();
}

void SongPlanWidget::updateButtons() {
    SongBuilder *builder = SongBuilder::instance();
    const bool building = builder->isRunning();
    const bool planning = builder->isPlanning();
    // while a plan is written "Create plan" ends that request (also one that
    // MidiPilot or an MCP client sent)
    _planButton->setEnabled(planning || !building);
    _planButton->setText(planning ? tr("Cancel plan") : tr("Create plan"));
    _planButton->setToolTip(planning ? tr("Ends the plan request that is being written - the plan on screen stays.")
                                     : tr("Sends the description to the language model."));
    _clearButton->setEnabled(!planning);
    _refineButton->setEnabled(!building && !planning && _plan.ok);
    _refine->setEnabled(!building && _plan.ok);
    // The build works on its own copy and writes its results into the rows
    // on screen: an edit or another plan now would only scramble the table.
    _planJson->setReadOnly(building);
    _recent->setEnabled(!building);
    // a plan being written does not block building the one on screen: it
    // waits in the recent plans when it arrives during the build
    _buildButton->setEnabled(!building && _plan.ok);
    _stopButton->setEnabled(building || planning);
    _resumeButton->setEnabled(!building && builder->canResume());
    _pickButton->setEnabled(builder->isWaitingForPick());
    _picker->setEnabled(!building); // a running build keeps its way of picking
    if (building) {
        // the build's progress, also when a plan request ended meanwhile
        const int total = qMax(1, int(builder->plan().sections.size()));
        if (_progress->maximum() != total) {
            _progress->setRange(0, total);
            _progress->setValue(qMin(total, int(builder->results().size())));
        }
    } else if (planning) {
        _progress->setRange(0, 0);
    } else if (_progress->maximum() == 0) {
        _progress->setRange(0, 1);
        _progress->setValue(0);
    }
}

void SongPlanWidget::log(const QString &text) {
    _log->addItem(QDateTime::currentDateTime().toString(QStringLiteral("HH:mm:ss  ")) + text);
    _log->scrollToBottom();
}

void SongPlanWidget::setStatus(const QString &text, bool error) {
    const QString html = text.toHtmlEscaped().replace(QLatin1Char('\n'), QStringLiteral("<br>"));
    _status->setText(error ? QStringLiteral("<b>%1</b>").arg(html) : html);
}

void SongPlanWidget::updateDeviceInfo() {
    // Only while visible: the device's name can run the graphics card check,
    // which loads the CUDA runtime - showEvent() asks again.
    if (!_deviceInfo || !isVisible()) {
        return;
    }
    _deviceInfo->setText(tr("Models on this PC run on the %1. <a href=\"settings\">Settings...</a>")
                             .arg(MidiModelsSettings::deviceName().toHtmlEscaped()));
    _deviceInfo->setToolTip(MidiModelsSettings::deviceToolTip());
}
