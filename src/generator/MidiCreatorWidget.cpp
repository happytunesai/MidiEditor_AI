#include "MidiCreatorWidget.h"

#include "ComposeFrame.h"

#include <functional>
#include "GeneratorAccount.h"
#include "GeneratorService.h"
#include "GradioClient.h"
#include "MidiModelsSettingsWidget.h"
#include "ModelChoice.h"
#include "NativeModels.h"
#include "NativeModelsDialog.h"
#include "VariantPreview.h"

#include "../AppPaths.h"
#include "../gui/KnobWidget.h"
#include "../gui/MainWindow.h"
#include "../midi/MidiChannel.h"
#include "../midi/MidiFile.h"
#include "../MidiEvent/NoteOnEvent.h"
#include "../tool/Selection.h"

#include <QButtonGroup>
#include <QCheckBox>
#include <QComboBox>
#include <QDir>
#include <QDoubleSpinBox>
#include <QFileDialog>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QJsonArray>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPointer>
#include <QProgressBar>
#include <QPushButton>
#include <QSignalBlocker>
#include <QRadioButton>
#include <QScrollArea>
#include <QSettings>
#include <QShowEvent>
#include <QSpinBox>
#include <QVBoxLayout>

#include <algorithm>

namespace {

constexpr int kMaxInstruments = 15;
// between two automatic reads of a server's configuration while it fails
constexpr qint64 kSchemaRetryMs = 30000;
// model list: the item is a native Orpheus model
constexpr int kNativeOrpheusRole = Qt::UserRole + 1;

QString settingsKey(const char *name) {
    return QStringLiteral("Generator/") + QLatin1String(name);
}

/** The identifier of a compose-frame combo's choice (drum kit, meter, key):
 *  its item data - never the shown text (Phase 54, D5) - or \a fallback for an
 *  empty combo. */
QString comboValue(const QComboBox *combo, const QString &fallback) {
    if (!combo || combo->count() == 0) {
        return fallback;
    }
    const QString value = combo->currentData().toString();
    return value.isEmpty() ? fallback : value;
}

/** What Cancel does for a run of a model that runs on this PC or on a Space. */
QString cancelTip(bool onThisPc) {
    return onThisPc ? MidiCreatorWidget::tr("Stops the run on this PC at its next step.")
                    : MidiCreatorWidget::tr("Stops waiting. The Space finishes the run anyway and it still counts "
                                            "against the GPU quota.");
}

} // namespace

MidiCreatorWidget::MidiCreatorWidget(MainWindow *mainWindow, QWidget *parent)
    : QWidget(parent), _mainWindow(mainWindow) {
    buildUi();
    loadSettings();
    updateModeUi();
    updateModelUi();

    // The jobs belong to GeneratorService: this tab also follows the runs
    // MidiPilot or an MCP client starts.
    GeneratorService *service = GeneratorService::instance();
    connect(service, &GeneratorService::jobStarted, this, &MidiCreatorWidget::onJobStarted);
    connect(service, &GeneratorService::jobStatus, this, [this](int id, const UiText &text) {
        // with the model and where it runs: a run on a server is never taken
        // for one on this PC
        GeneratorService *s = GeneratorService::instance();
        const GeneratorService::Job *job = s->job(id);
        setStatus(job ? tr("%1\nModel: %2").arg(text.display(), s->describeModel(job->request.model).display())
                      : text.display());
    });
    connect(service, &GeneratorService::jobProgress, this, [this](int, int percent) {
        if (percent < 0) {
            _progress->setRange(0, 0);
        } else {
            _progress->setRange(0, 100);
            _progress->setValue(percent);
        }
    });
    connect(service, &GeneratorService::jobFinished, this, &MidiCreatorWidget::onJobFinished);
    connect(service, &GeneratorService::jobFailed, this, &MidiCreatorWidget::onJobFailed);
    connect(service, &GeneratorService::jobCancelled, this, [this](int id) {
        // the list keeps the variants it showed: a run cancelled by mistake
        // costs nothing that was already there
        setBusy(false);
        refreshJobPicker();
        const GeneratorService::Job *job = GeneratorService::instance()->job(id);
        setStatus(job && ModelChoice::runsOnThisPc(job->request.model)
                      ? tr("Cancelled.")
                      : tr("Cancelled. The Space may still finish the run on its side."));
    });
    // The servers, the account, the opt-in and the device are set on the
    // Settings page "MIDI Models": the summary line follows it.
    connect(MidiModelsSettings::instance(), &MidiModelsSettings::changed, this,
            &MidiCreatorWidget::onModelsSettingsChanged);
    connect(service, &GeneratorService::aiToolsChanged, this, [this]() { updateConnectionLine(); });
    setBusy(service->isBusy());
    updateConnectionLine();
    _storedState = settingsState();
}

MidiCreatorWidget::~MidiCreatorWidget() {
    // What was set without a run since (bars, knobs, kit, meter, key) stays for
    // the next start, as the instruments do. Only when something was set here:
    // a tab nobody touched would write what it read at its start over what a
    // second editor window stored since.
    if (settingsState() != _storedState) {
        saveSettings();
    }
}

void MidiCreatorWidget::buildUi() {
    auto *outer = new QVBoxLayout(this);
    outer->setContentsMargins(0, 0, 0, 0);
    auto *scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    outer->addWidget(scroll);
    auto *content = new QWidget(scroll);
    scroll->setWidget(content);
    auto *root = new QVBoxLayout(content);

    auto *intro = new QLabel(tr("Generates MIDI with a music-generation model: continue your music, compose something "
                                "new, or give a selection new pitches. Every run returns several variants."),
                             content);
    intro->setWordWrap(true);
    root->addWidget(intro);

    auto *spaceRow = new QHBoxLayout();
    _spaceStatus = new QLabel(tr("Space: not checked"), content);
    _spaceStatus->setTextFormat(Qt::PlainText);  // carries a server's error text: never markup
    _spaceStatus->setWordWrap(true);
    auto *checkButton = new QPushButton(tr("Check"), content);
    checkButton->setToolTip(tr("Check whether the Space is running and read its models"));
    connect(checkButton, &QPushButton::clicked, this, &MidiCreatorWidget::checkSpace);
    spaceRow->addWidget(_spaceStatus, 1);
    spaceRow->addWidget(checkButton);
    root->addLayout(spaceRow);

    auto *modelForm = new QFormLayout();
    _model = new QComboBox(content);
    _model->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    _model->setMinimumContentsLength(12);
    auto *modelRow = new QHBoxLayout();
    modelRow->addWidget(_model, 1);
    if (NativeBackend::available()) {
        // the user picks which models run in the editor
        auto *models = new QPushButton(tr("Models..."), content);
        models->setToolTip(tr("Models that run inside the editor: download, search Hugging Face, add "
                              "your own folder"));
        connect(models, &QPushButton::clicked, this, [this]() {
            NativeModelsDialog dialog(this, NativeModelsDialog::Purpose::Generate);
            dialog.exec();
            // a generator that was just installed is the one to use
            dialog.chooseInstalled(_model, {NativeModels::Family::MidiComposer, NativeModels::Family::Orpheus});
            // What was missing for the graphics card may be there now: looked
            // for again here, where things get installed - not on every visit
            // of the tab.
            MidiModelsSettings::recheckDevice();
        });
        modelRow->addWidget(models);
        // (processor or graphics card: Settings > MIDI Models, named in the summary line)
        connect(NativeModels::instance(), &NativeModels::changed, this, [this]() {
            rebuildModels(false);
            updateConnectionLine();  // the device may have changed
        });
    }
    rebuildModels(true);  // native models work without the Space's configuration
    // From here on the choice is this window's: the stored value was only
    // where it starts (another editor window storing its own does not change
    // which model this one runs).
    ModelChoice::setChosen(ModelChoice::Purpose::Generate, ModelChoice::chosen(ModelChoice::Purpose::Generate));
    modelForm->addRow(tr("Model:"), modelRow);
    connect(_model, qOverload<int>(&QComboBox::currentIndexChanged), this, [this]() {
        // Reported the moment it changes - not when this tab next generates:
        // MidiPilot's Creator mode and the generator tools run the model this
        // list shows.
        ModelChoice::setChosen(ModelChoice::Purpose::Generate, _model->currentData().toString());
        updateModelUi();
        updateSourceInfo();
    });
    root->addLayout(modelForm);

    auto *modeRow = new QHBoxLayout();
    //: a mode, as a verb: continue the music that is already there (the selection or the bars before the cursor)
    _modeContinue = new QRadioButton(tr("Continue"), content);
    _modeCompose = new QRadioButton(tr("Compose new"), content);
    _modeRepitch = new QRadioButton(tr("Re-pitch"), content);
    if (NativeBackend::available()) {
        _modeRepitch->setToolTip(tr("New pitches for the selected notes, chosen by Orpheus on this PC from "
                                    "the music around them: rhythm, lengths, velocities and instruments "
                                    "stay (a native Orpheus model)."));
    } else {
        // re-pitching runs only with a model on this PC
        _modeRepitch->setEnabled(false);
        _modeRepitch->setToolTip(tr("Re-pitching needs an Orpheus model running on this PC, and this build has no "
                                    "ONNX Runtime to run one."));
    }
    auto *modeGroup = new QButtonGroup(this);
    modeGroup->addButton(_modeContinue);
    modeGroup->addButton(_modeCompose);
    modeGroup->addButton(_modeRepitch);
    _modeContinue->setChecked(true);
    modeRow->addWidget(_modeContinue);
    modeRow->addWidget(_modeCompose);
    modeRow->addWidget(_modeRepitch);
    modeRow->addStretch();
    root->addLayout(modeRow);
    connect(_modeContinue, &QRadioButton::toggled, this, [this]() { updateModeUi(); });
    connect(_modeRepitch, &QRadioButton::toggled, this, [this]() { updateModeUi(); });

    // ---- Continue ----
    //: a mode, as a verb: continue the music that is already there (the selection or the bars before the cursor)
    _continueBox = new QGroupBox(tr("Continue"), content);
    auto *cl = new QVBoxLayout(_continueBox);
    _sourceSelection = new QRadioButton(tr("Selection"), _continueBox);
    _sourceBars = new QRadioButton(tr("Bars before the cursor:"), _continueBox);
    auto *sourceGroup = new QButtonGroup(this);
    sourceGroup->addButton(_sourceSelection);
    sourceGroup->addButton(_sourceBars);
    _sourceBars->setChecked(true);
    _bars = new QSpinBox(_continueBox);
    _bars->setRange(1, 64);
    _bars->setValue(8);
    auto *barsRow = new QHBoxLayout();
    barsRow->addWidget(_sourceBars);
    barsRow->addWidget(_bars);
    barsRow->addStretch();
    cl->addWidget(_sourceSelection);
    cl->addLayout(barsRow);
    _sourceInfo = new QLabel(_continueBox);
    _sourceInfo->setWordWrap(true);
    cl->addWidget(_sourceInfo);
    root->addWidget(_continueBox);
    connect(_sourceSelection, &QRadioButton::toggled, this, [this]() { updateSourceInfo(); });
    connect(_bars, QOverload<int>::of(&QSpinBox::valueChanged), this, [this]() { updateSourceInfo(); });

    // ---- Re-pitch ----
    _repitchBox = new QGroupBox(tr("Re-pitch"), content);
    auto *rl = new QVBoxLayout(_repitchBox);
    auto *contextRow = new QHBoxLayout();
    contextRow->addWidget(new QLabel(tr("Bars before the selection the model hears:"), _repitchBox));
    _contextBars = new QSpinBox(_repitchBox);
    _contextBars->setRange(0, 32);
    _contextBars->setValue(8);
    contextRow->addWidget(_contextBars);
    contextRow->addStretch();
    rl->addLayout(contextRow);
    _repitchInfo = new QLabel(_repitchBox);
    _repitchInfo->setWordWrap(true);
    rl->addWidget(_repitchInfo);
    root->addWidget(_repitchBox);
    connect(_contextBars, QOverload<int>::of(&QSpinBox::valueChanged), this, [this]() { updateSourceInfo(); });

    // ---- Compose ----
    //: the settings of the mode "Compose new", as a verb: write new music from scratch
    _composeBox = new QGroupBox(tr("Compose"), content);
    auto *pl = new QVBoxLayout(_composeBox);
    auto *instrumentHeader = new QHBoxLayout();
    _instrumentFilter = new QLineEdit(_composeBox);
    _instrumentFilter->setPlaceholderText(tr("Filter instruments..."));
    _instrumentFilter->setClearButtonEnabled(true);
    instrumentHeader->addWidget(_instrumentFilter, 1);
    auto *fromDoc = new QPushButton(tr("From document"), _composeBox);
    fromDoc->setToolTip(tr("Check the instruments the open document uses"));
    instrumentHeader->addWidget(fromDoc);
    pl->addLayout(instrumentHeader);
    _instruments = new QListWidget(_composeBox);
    _instruments->setMinimumHeight(110);
    _instruments->setMaximumHeight(160);
    pl->addWidget(_instruments);
    auto *countRow = new QHBoxLayout();
    _instrumentCount = new QLabel(_composeBox);
    auto *clearInstruments = new QPushButton(tr("Clear"), _composeBox);
    countRow->addWidget(_instrumentCount, 1);
    countRow->addWidget(clearInstruments);
    pl->addLayout(countRow);
    auto *composeForm = new QFormLayout();
    _drumKit = new QComboBox(_composeBox);
    _bpm = new KnobWidget(_composeBox);
    _bpm->setRange(0, 255);
    _bpm->setSuffix(tr(" BPM"));
    //: the tempo knob all the way down: the model chooses the tempo
    _bpm->setSpecialValueText(tr("auto"));
    _bpm->setToolTip(tr("The tempo the model is asked for; all the way down = it chooses.") + QLatin1Char('\n')
                     + KnobWidget::usageHint());
    _meter = new QComboBox(_composeBox);
    _key = new QComboBox(_composeBox);
    composeForm->addRow(tr("Drums:"), _drumKit);
    composeForm->addRow(tr("Tempo:"), _bpm);
    composeForm->addRow(tr("Meter:"), _meter);
    composeForm->addRow(tr("Key:"), _key);
    pl->addLayout(composeForm);
    root->addWidget(_composeBox);
    connect(_instrumentFilter, &QLineEdit::textChanged, this, [this](const QString &text) {
        for (int i = 0; i < _instruments->count(); ++i) {
            QListWidgetItem *item = _instruments->item(i);
            item->setHidden(!text.isEmpty() && !item->text().contains(text, Qt::CaseInsensitive));
        }
    });
    connect(_instruments, &QListWidget::itemChanged, this, [this]() {
        updateInstrumentCount();
        // Kept the moment it changes: the choice was only written by Generate or
        // Check, so instruments ticked and left were gone at the next start.
        // (loadSettings() fills the list with the signals blocked.)
        saveSettings();
    });
    connect(fromDoc, &QPushButton::clicked, this, &MidiCreatorWidget::takeInstrumentsFromDocument);
    connect(clearInstruments, &QPushButton::clicked, this, [this]() {
        {
            const QSignalBlocker block(_instruments);  // one save below, not one per item
            for (int i = 0; i < _instruments->count(); ++i) {
                _instruments->item(i)->setCheckState(Qt::Unchecked);
            }
        }
        updateInstrumentCount();
        saveSettings();
    });

    // ---- Generation ----
    auto *genBox = new QGroupBox(tr("Generation"), content);
    auto *gv = new QVBoxLayout(genBox);
    // the levers of a run, as knobs: turn, or press Enter on one to type a value
    auto *knobRow = new QHBoxLayout();
    _length = new KnobWidget(tr("Length"), genBox);
    _length->setRange(16, 1024);
    _length->setSingleStep(16);
    _length->setDefaultValue(256);
    _length->setValue(256);
    _length->setToolTip(tr("Number of MIDI events to generate (more events = longer result "
                           "and more GPU time)") + QLatin1Char('\n') + KnobWidget::usageHint());
    _temperature = new KnobWidget(tr("Temperature"), genBox);
    _temperature->setRange(0.1, 1.2);
    _temperature->setSingleStep(0.05);
    _temperature->setDecimals(2);
    _temperature->setDefaultValue(1.0);
    _temperature->setValue(1.0);
    _temperature->setToolTip(tr("How freely the model chooses: lower stays closer to the prompt and the "
                                "style, higher takes more chances.") + QLatin1Char('\n') + KnobWidget::usageHint());
    _topP = new KnobWidget(tr("Top-p"), genBox);
    _topP->setRange(0.1, 1.0);
    _topP->setSingleStep(0.01);
    _topP->setDecimals(2);
    _topP->setDefaultValue(0.95);
    _topP->setValue(0.95);
    _topP->setToolTip(tr("Only the most likely next events that together reach this share are "
                         "considered.") + QLatin1Char('\n') + KnobWidget::usageHint());
    _topK = new KnobWidget(tr("Top-k"), genBox);
    _topK->setRange(1, 128);
    _topK->setDefaultValue(20);
    _topK->setValue(20);
    _topK->setToolTip(tr("Only this many of the most likely next events are considered.") + QLatin1Char('\n')
                      + KnobWidget::usageHint());
    knobRow->addStretch(1);
    for (KnobWidget *knob : {_length, _temperature, _topP, _topK}) {
        knob->setKnobSize(48);
        knobRow->addWidget(knob);
    }
    knobRow->addStretch(1);
    gv->addLayout(knobRow);
    auto *gf = new QFormLayout();
    gv->addLayout(gf);
    _seed = new QSpinBox(genBox);
    _seed->setRange(-1, 2147483647);
    //: the seed field at its lowest value: each run uses a new random seed
    _seed->setSpecialValueText(tr("random"));
    _seed->setValue(-1);
    gf->addRow(tr("Seed:"), _seed);
    root->addWidget(genBox);

    auto *buttonRow = new QHBoxLayout();
    _generateButton = new QPushButton(tr("Generate"), content);
    _cancelButton = new QPushButton(tr("Cancel"), content);
    // (its tool tip follows the chosen model: updateModelUi())
    buttonRow->addWidget(_generateButton, 1);
    buttonRow->addWidget(_cancelButton);
    root->addLayout(buttonRow);
    connect(_generateButton, &QPushButton::clicked, this, &MidiCreatorWidget::generate);
    connect(_cancelButton, &QPushButton::clicked, this, &MidiCreatorWidget::cancel);

    _progress = new QProgressBar(content);
    _progress->setTextVisible(false);
    _progress->setMaximumHeight(8);
    root->addWidget(_progress);
    _status = new QLabel(content);
    _status->setTextFormat(Qt::RichText); // setStatus() always passes escaped HTML
    _status->setWordWrap(true);
    _status->setTextInteractionFlags(Qt::TextSelectableByMouse);
    root->addWidget(_status);

    // ---- Variants ----
    auto *variantBox = new QGroupBox(tr("Variants"), content);
    auto *vl = new QVBoxLayout(variantBox);
    // every kept run, whoever started it: the list below shows one of them
    _jobPicker = new QComboBox(variantBox);
    _jobPicker->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    _jobPicker->setMinimumContentsLength(16);
    _jobPicker->setToolTip(tr("The runs that are kept - this tab's, MidiPilot's, MCP clients', the Song Plan's. "
                              "The list below shows the selected one."));
    vl->addWidget(_jobPicker);
    connect(_jobPicker, qOverload<int>(&QComboBox::activated), this, [this](int index) {
        const int id = _jobPicker->itemData(index).toInt();
        if (id > 0 && id != _shownJobId) {
            showJob(id);
            setBusy(GeneratorService::instance()->isBusy());
        }
    });
    _variantList = new QListWidget(variantBox);
    _variantList->setMinimumHeight(120);
    vl->addWidget(_variantList);
    auto *variantButtons = new QHBoxLayout();
    _openButton = new QPushButton(tr("Open as tab"), variantBox);
    _openButton->setToolTip(tr("Open the variant as a new untitled document (double-click)"));
    _insertButton = new QPushButton(tr("Insert into source"), variantBox);
    _insertButton->setToolTip(tr("Add the variant's new notes to the source document, into the tracks that play "
                                 "those channels - one undo step"));
    _insertNewTracks = new QCheckBox(tr("As new tracks"), variantBox);
    _insertNewTracks->setToolTip(tr("Insert the new notes into one new track per channel instead of the tracks "
                                    "that play those channels."));
    variantButtons->addWidget(_openButton);
    variantButtons->addWidget(_insertButton);
    variantButtons->addWidget(_insertNewTracks);
    vl->addLayout(variantButtons);
    connect(_insertNewTracks, &QCheckBox::toggled, this,
            [](bool on) { AppPaths::settings()->setValue(settingsKey("insert_new_tracks"), on); });
    // listening before deciding: straight from the variant, the documents stay untouched
    auto *playButtons = new QHBoxLayout();
    _playButton = new QPushButton(tr("Play"), variantBox);
    _playButton->setToolTip(tr("Plays the variant on its own, with its own instruments - a continuation "
                               "together with the bars it continued from"));
    _playNewButton = new QPushButton(tr("Play New Part"), variantBox);
    _playNewButton->setToolTip(tr("Plays a continuation from where the source ended: only what is new"));
    _stopButton = new QPushButton(tr("Stop"), variantBox);
    playButtons->addWidget(_playButton);
    playButtons->addWidget(_playNewButton);
    playButtons->addWidget(_stopButton);
    vl->addLayout(playButtons);
    root->addWidget(variantBox);
    connect(_playButton, &QPushButton::clicked, this, [this]() { playVariant(currentVariant(), false); });
    connect(_playNewButton, &QPushButton::clicked, this, [this]() { playVariant(currentVariant(), true); });
    connect(_stopButton, &QPushButton::clicked, this, []() { VariantPreview::instance()->stop(); });
    connect(VariantPreview::instance(), &VariantPreview::playingChanged, this,
            [this]() { setBusy(GeneratorService::instance()->isBusy()); });
    connect(_openButton, &QPushButton::clicked, this, [this]() { openVariant(currentVariant()); });
    connect(_insertButton, &QPushButton::clicked, this, [this]() { insertVariant(currentVariant()); });
    connect(_variantList, &QListWidget::itemDoubleClicked, this,
            [this]() { openVariant(currentVariant()); });
    connect(_variantList, &QListWidget::currentRowChanged, this,
            [this]() { setBusy(GeneratorService::instance()->isBusy()); });

    // ---- Connection ----
    // What is set once lives on the Settings page "MIDI Models"; here it is
    // one line, so the panel keeps what is chosen per run.
    _connection = new QLabel(content);
    _connection->setTextFormat(Qt::RichText);  // updateConnectionLine() escapes every value
    _connection->setWordWrap(true);
    _connection->setStyleSheet(QStringLiteral("color: gray;"));
    _connection->setToolTip(tr("Where the runs go, whose GPU quota they use, whether MidiPilot and MCP clients may "
                               "generate, and where the models on this PC run - set in Settings > MIDI Models.\n"
                               "With a Space model the prompt material (the selection or the bars) is sent to "
                               "that server; with a model on this PC nothing leaves the machine."));
    root->addWidget(_connection);
    root->addStretch();
    connect(_connection, &QLabel::linkActivated, this, [this]() {
        if (_mainWindow) {
            _mainWindow->openConfigOnMidiModelsTab();
        }
    });
}

void MidiCreatorWidget::loadSettings() {
    auto s = AppPaths::settings();
    // (the server addresses are edited on the Settings page; GeneratorService reads them)
    _serverUrl = s->value(settingsKey("space_url")).toString().trimmed();
    const QString savedMode = s->value(settingsKey("mode")).toString();
    // (re-pitching is not there without the runtime for a model on this PC)
    (savedMode == QLatin1String("compose")                                     ? _modeCompose
     : savedMode == QLatin1String("repitch") && NativeBackend::available() ? _modeRepitch
                                                                               : _modeContinue)->setChecked(true);
    _contextBars->setValue(s->value(settingsKey("repitch_context_bars"), 8).toInt());
    _bars->setValue(s->value(settingsKey("bars"), 8).toInt());
    _insertNewTracks->setChecked(s->value(settingsKey("insert_new_tracks"), false).toBool());
    _length->setValue(s->value(settingsKey("gen_events"), 256).toInt());
    _temperature->setValue(s->value(settingsKey("temperature"), 1.0).toDouble());
    _topP->setValue(s->value(settingsKey("top_p"), 0.95).toDouble());
    _topK->setValue(s->value(settingsKey("top_k"), 20).toInt());
    _bpm->setValue(s->value(settingsKey("bpm"), 0).toInt());

    // The compose frame: the editor's own lists, there from the start - also
    // offline and with a model on this PC - with what was chosen last.
    // Each item keeps its identifier in the item data (what the request, the
    // stored setting and the comparisons use); the shown text is only a label.
    // the item data is the value (stored, sent); \a shown names it on screen
    auto fillCombo = [](QComboBox *combo, const QStringList &items, const QString &wanted,
                        const std::function<QString(const QString &)> &shown = {}) {
        combo->clear();
        for (const QString &item : items) {
            combo->addItem(shown ? shown(item) : item, item);
        }
        int i = combo->findData(wanted);
        if (i < 0 && !wanted.isEmpty()) {
            combo->addItem(wanted, wanted); // a value of a server of the user's own: kept, that server checks it
            i = combo->count() - 1;
        }
        combo->setCurrentIndex(qMax(0, i));
    };
    fillCombo(_drumKit, ComposeFrame::drumKits(),
              s->value(settingsKey("drum_kit"), QStringLiteral("None")).toString(), &ComposeFrame::drumKitDisplay);
    fillCombo(_meter, ComposeFrame::meters(), s->value(settingsKey("meter"), QStringLiteral("auto")).toString(),
              &ComposeFrame::valueDisplay);
    fillCombo(_key, ComposeFrame::keys(), s->value(settingsKey("key"), QStringLiteral("auto")).toString(),
              &ComposeFrame::valueDisplay);

    // shown in the interface language; each row keeps its program (the row
    // number and the item data), which is what a run gets and what is stored
    const QStringList names = ComposeFrame::instrumentsDisplay();
    _instruments->blockSignals(true);
    _instruments->clear();
    for (int program = 0; program < names.size(); ++program) {
        // General MIDI order: the row is the program, and the program is what a run gets
        auto *item = new QListWidgetItem(names.at(program), _instruments);
        item->setData(Qt::UserRole, program);
        item->setFlags(item->flags() | Qt::ItemIsUserCheckable);
        item->setCheckState(Qt::Unchecked);
    }
    for (const QString &number : s->value(settingsKey("instrument_programs")).toStringList()) {
        bool ok = false;
        const int program = number.toInt(&ok);
        if (QListWidgetItem *item = ok ? _instruments->item(program) : nullptr) {
            item->setCheckState(Qt::Checked);
        }
    }
    _instruments->blockSignals(false);
    // (saved by name before the programs were kept: read now or when the server's list is here)
    _pendingInstrumentNames = s->value(settingsKey("instruments")).toStringList();
    resolvePendingInstruments();
    updateInstrumentCount();
}

QList<int> MidiCreatorWidget::checkedPrograms() const {
    QList<int> programs;
    for (int i = 0; i < _instruments->count(); ++i) {
        const QListWidgetItem *item = _instruments->item(i);
        if (item->checkState() == Qt::Checked) {
            programs << item->data(Qt::UserRole).toInt();
        }
    }
    return programs;
}

void MidiCreatorWidget::resolvePendingInstruments() {
    const QStringList serverNames = GeneratorService::instance()->backend()->schema().instruments;
    QStringList unread;
    // filled with the signals blocked (each tick would save); one save at the end
    const QSignalBlocker block(_instruments);
    for (const QString &name : std::as_const(_pendingInstrumentNames)) {
        const int program = ComposeFrame::programOf(name, serverNames);
        if (QListWidgetItem *item = program >= 0 ? _instruments->item(program) : nullptr) {
            item->setCheckState(Qt::Checked);
        } else {
            unread << name;
        }
    }
    const bool resolved = unread.size() != _pendingInstrumentNames.size();
    _pendingInstrumentNames = unread;
    if (resolved) saveSettings();  // the names read now are kept as programs
}

QVariantList MidiCreatorWidget::settingsState() const {
    QVariantList programs;
    for (int program : checkedPrograms()) {
        programs << program;
    }
    return {int(mode()),           _contextBars->value(), _bars->value(),          _insertNewTracks->isChecked(),
            _length->intValue(),   _temperature->value(), _topP->value(),          _topK->intValue(),
            _bpm->intValue(),      comboValue(_drumKit, QString()), comboValue(_meter, QString()),
            comboValue(_key, QString()),
            QVariant(programs),    QVariant(_pendingInstrumentNames)};
}

void MidiCreatorWidget::saveSettings() {
    auto s = AppPaths::settings();
    // The server addresses are not written here: the Settings page "MIDI
    // Models" owns them, and a value this tab read earlier would overwrite a
    // newer one from there.
    s->remove(settingsKey("hf_token")); // the token lives in the Settings (MidiPilot AI) now
    // A saved re-pitch shows as Continue where re-pitching is not there (no runtime
    // for models on this PC): kept as it was unless another mode was chosen.
    const bool keptRepitch = mode() == MidiComposerBackend::Mode::Continue && !NativeBackend::available()
                             && s->value(settingsKey("mode")).toString() == QLatin1String("repitch");
    if (!keptRepitch) {
        s->setValue(settingsKey("mode"), mode() == MidiComposerBackend::Mode::Compose   ? QStringLiteral("compose")
                                         : mode() == MidiComposerBackend::Mode::Inpaint ? QStringLiteral("repitch")
                                                                                        : QStringLiteral("continue"));
    }
    s->setValue(settingsKey("repitch_context_bars"), _contextBars->value());
    s->setValue(settingsKey("bars"), _bars->value());
    s->setValue(settingsKey("insert_new_tracks"), _insertNewTracks->isChecked());
    s->setValue(settingsKey("gen_events"), _length->intValue());
    s->setValue(settingsKey("temperature"), _temperature->value());
    s->setValue(settingsKey("top_p"), _topP->value());
    s->setValue(settingsKey("top_k"), _topK->intValue());
    s->setValue(settingsKey("bpm"), _bpm->intValue());
    // (the model is stored the moment it changes: ModelChoice)
    s->setValue(settingsKey("drum_kit"), comboValue(_drumKit, QString()));
    s->setValue(settingsKey("meter"), comboValue(_meter, QString()));
    s->setValue(settingsKey("key"), comboValue(_key, QString()));
    // The instruments by GM program: a name means something only in the list
    // it was taken from. Names of a session before that cannot be read yet
    // stay under the old key until they can.
    QStringList programs;
    for (int program : checkedPrograms()) {
        programs << QString::number(program);
    }
    s->setValue(settingsKey("instrument_programs"), programs);
    if (_pendingInstrumentNames.isEmpty()) {
        s->remove(settingsKey("instruments"));
    } else {
        s->setValue(settingsKey("instruments"), _pendingInstrumentNames);
    }
    _storedState = settingsState();
}

void MidiCreatorWidget::applyConnection() {
    // GeneratorService reads Generator/* - the servers and the token come from
    // the Settings. A running job keeps its server; the next start reads the
    // settings again.
    saveSettings();
    if (!GeneratorService::instance()->isBusy()) {
        GeneratorService::instance()->reloadSettings();
    }
    updateConnectionLine();
}

void MidiCreatorWidget::updateConnectionLine() {
    if (!_connection) {
        return;
    }
    QStringList parts;
    parts << tr("Servers: %1").arg(MidiModelsSettings::serversText().toHtmlEscaped())
          << tr("Account: %1").arg(MidiModelsSettings::accountText().toHtmlEscaped())
          << tr("AI tools: %1")
                  .arg(GeneratorService::aiToolsEnabled() ?
                          //: a setting's state, inserted into "AI tools: %1"
                          tr("on") :
                          //: a setting's state, inserted into "AI tools: %1"
                          tr("off"));
    // The device only once the tab was shown: naming it can run the graphics
    // card check, which loads the CUDA runtime - nothing for the editor's start.
    if (_shownOnce && NativeBackend::available()) {
        parts << tr("Models on this PC: %1").arg(MidiModelsSettings::deviceName().toHtmlEscaped());
    }
    parts << QStringLiteral("<a href=\"settings\">%1</a>").arg(tr("Settings..."));
    _connection->setText(parts.join(QStringLiteral(" - ")));
}

void MidiCreatorWidget::onModelsSettingsChanged() {
    const QString url = AppPaths::settings()->value(settingsKey("space_url")).toString().trimmed();
    if (url != _serverUrl) {
        _serverUrl = url;
        afterServerEdit();
    }
    updateConnectionLine();
}

void MidiCreatorWidget::showEvent(QShowEvent *event) {
    QWidget::showEvent(event);
    _shownOnce = true;
    updateConnectionLine(); // the Settings may have changed since
    readSchemaIfWanted();
    updateSourceInfo();
}

void MidiCreatorWidget::readSchemaIfWanted() {
    GeneratorService *service = GeneratorService::instance();
    if (_schemaLoaded || service->isBusy()) {
        return;
    }
    if (service->backend()->schema().valid) {
        _schemaLoaded = true; // read meanwhile (a run, the Song Plan tab)
        fillChoices();
        return;
    }
    // The configuration only adds the server's model list (the compose frame
    // is built in). With a model on this PC chosen nothing asks a server
    // unasked - Check does.
    if (ModelChoice::runsOnThisPc(_model->currentData().toString())) {
        return;
    }
    // Read again while it failed (offline at the first look, a Space that was
    // asleep) - but not at every look at the tab.
    if (_schemaAsked.isValid() && _schemaAsked.elapsed() < kSchemaRetryMs) {
        return;
    }
    refreshSchema(false);
}

void MidiCreatorWidget::afterServerEdit() {
    if (_schemaLoaded && !GeneratorService::instance()->backend()->schema().valid) {
        // another server: the model list on screen is the old one's
        _schemaLoaded = false;
        _schemaAsked.invalidate();
    }
    // The address is changed in the Settings now, maybe with the tab hidden:
    // a hidden tab asks the new server when it is shown (showEvent), not
    // while nobody looks at it.
    if (isVisible()) {
        readSchemaIfWanted();
    }
}

void MidiCreatorWidget::checkSpace() {
    applyConnection();
    if (GeneratorService::instance()->isBusy()) {
        // the job shares the connection: its end would drop this lookup
        _spaceStatus->setText(tr("A generation is running - check again when it is done."));
        return;
    }
    MidiComposerBackend *backend = GeneratorService::instance()->backend();
    const QString id = backend->spaceId();
    if (id.isEmpty()) {
        _spaceStatus->setText(tr("Custom server - reading its configuration..."));
        refreshSchema(true);
        return;
    }
    _spaceStatus->setText(tr("Space: checking..."));
    QPointer<MidiCreatorWidget> self(this);
    backend->client()->fetchSpaceInfo(id, [self](bool ok, const QJsonObject &info, const UiText &error) {
        if (!self) {
            return;
        }
        MidiCreatorWidget *w = self;
        if (!ok) {
            w->_spaceStatus->setText(tr("Space: status unknown (%1)").arg(error.display()));
            return;
        }
        const QString stage = info.value(QStringLiteral("runtime")).toObject()
                                  .value(QStringLiteral("stage")).toString();
        QString text = tr("Space: %1").arg(stage.isEmpty() ? tr("unknown") : stage);
        if (stage == QLatin1String("SLEEPING")) {
            text = tr("Space: %1 - the first run wakes it up (can take a minute)").arg(stage);
        } else if (stage == QLatin1String("PAUSED") || stage == QLatin1String("STOPPED")) {
            text = tr("Space: %1 - the owner has paused it, generation is not possible").arg(stage);
        }
        w->_spaceStatus->setText(text);
        if (stage == QLatin1String("RUNNING") || stage == QLatin1String("SLEEPING")) {
            w->refreshSchema(true);
        }
    });
}

void MidiCreatorWidget::refreshSchema(bool reportToUser) {
    GeneratorService *service = GeneratorService::instance();
    if (service->isBusy()) {
        return; // the running job reads the schema itself
    }
    _schemaAsked.start();
    QPointer<MidiCreatorWidget> self(this);
    service->backend()->loadSchema([self, reportToUser](bool ok, const UiText &error) {
        if (!self) {
            return;
        }
        if (!ok) {
            if (reportToUser) {
                self->setStatus(error.display(), true);
            }
            return; // asked again later (readSchemaIfWanted)
        }
        self->_schemaLoaded = true;
        self->fillChoices();
        if (reportToUser) {
            const MidiComposerBackend::Schema &schema = GeneratorService::instance()->backend()->schema();
            self->setStatus(tr("Configuration read: %n model(s), %1.", nullptr, int(schema.models.size()))
                                .arg(tr("%n instrument(s)", "Configuration read: %n model(s), %1.",
                                        int(schema.instruments.size()))));
        }
    });
}

void MidiCreatorWidget::rebuildModels(bool preferSaved) {
    const MidiComposerBackend::Schema &schema = GeneratorService::instance()->backend()->schema();
    const QString saved = ModelChoice::chosen(ModelChoice::Purpose::Generate);
    const QString current = _model->count() > 0 ? _model->currentData().toString() : saved;
    const QSignalBlocker block(_model);
    _model->clear();
    if (schema.valid) {
        for (const QString &m : schema.models) _model->addItem(m, m);
    } else {
        _model->addItem(tr("(Space default)"), QString());
    }
    // the second backend: Orpheus continues from the song (compose = from a seed
    // on the chosen tempo, meter and key); 10 variants, no top-k, no seed
    for (const QString &m : OrpheusBackend::knownModels()) {
        _model->addItem(m, m);
        _model->setItemData(_model->count() - 1,
                            tr("Orpheus Music Transformer (asigalov61): 10 variants, the strongest "
                               "continuation; top-k and the seed do not apply."),
                            Qt::ToolTipRole);
    }
    // the models the user chose to run in the editor
    if (NativeBackend::available()) {
        for (const NativeModels::Model &m : NativeModels::generators()) {
            _model->addItem(NativeModels::shownName(m.name), m.name);
            // (processor or graphics card: the Settings page "MIDI Models" decides)
            const QString what = m.family == NativeModels::Family::Orpheus
                                     ? tr("Orpheus Music Transformer inside the editor on this PC (processor or "
                                          "graphics card, as set in Settings > MIDI Models): 10 variants, the "
                                          "strongest continuation; no Python, no server, no quota; top-k does not "
                                          "apply.")
                                     : tr("Runs inside the editor on this PC (processor or graphics card, as set in "
                                          "Settings > MIDI Models): 8 variants, no Python, no server, no quota.");
            _model->setItemData(_model->count() - 1, what + QLatin1Char('\n') + QDir::toNativeSeparators(m.folder),
                                Qt::ToolTipRole);
            _model->setItemData(_model->count() - 1, m.family == NativeModels::Family::Orpheus, kNativeOrpheusRole);
        }
    }
    const QString wanted = preferSaved ? (saved.isEmpty() && schema.valid ? schema.defaultModel : saved) : current;
    int index = _model->findData(wanted);
    if (index < 0 && !wanted.isEmpty()) {
        // The chosen model stays the chosen one, also when this list does not
        // have it: a server's model before that server's list is read, a
        // model on this PC that was removed. Replaced by the first entry, the
        // next run would go to a model - and a server - nobody chose. A run
        // with it says what is missing.
        const bool removed = NativeModels::isNativeName(wanted) && NativeModels::folderFor(wanted).isEmpty();
        _model->addItem(removed ? tr("%1 - not installed").arg(wanted) : wanted, wanted);
        index = _model->count() - 1;
        _model->setItemData(index,
                            removed ? tr("This model is not installed on this PC any more: \"Models...\" "
                                         "downloads it again, or choose another one.")
                                    : tr("The model chosen last. It is not in the list (yet): Check reads "
                                         "the server's models."),
                            Qt::ToolTipRole);
    }
    if (index < 0 && schema.valid) index = _model->findData(schema.defaultModel);
    _model->setCurrentIndex(qMax(0, index));
    updateModelUi(); // (the signal is blocked here)
}

void MidiCreatorWidget::updateModelUi() {
    if (!_model || !_temperature || !_topK || !_seed || !_cancelButton) {
        return; // the list is filled before the knobs exist
    }
    const QString model = _model->currentData().toString();
    const bool orpheus = OrpheusBackend::isOrpheusModel(model);
    const bool onThisPc = ModelChoice::runsOnThisPc(model);
    // Orpheus chooses from the likeliest events by top-p alone: top-k does
    // nothing there. Its Space takes no seed either; on this PC it does.
    _topK->setEnabled(!orpheus);
    _topK->setToolTip((orpheus ? tr("Orpheus does not use top-k: it chooses by top-p alone.")
                               : tr("Only this many of the most likely next events are considered."))
                      + QLatin1Char('\n') + KnobWidget::usageHint());
    const bool seedApplies = !orpheus || onThisPc;
    _seed->setEnabled(seedApplies);
    _seed->setToolTip(seedApplies ? tr("The same seed with the same settings and prompt repeats a run; random = a "
                                       "new one every time.")
                                  : tr("The Orpheus Space chooses its own seed: a run cannot be repeated with it."));
    // Orpheus takes temperatures up to 1.0 (Space and this PC alike): a knob
    // that went further would promise wilder runs that never come. A higher
    // value the user set comes back with a model that takes it.
    const double cap = orpheus ? 1.0 : 1.2;
    if (orpheus && _temperature->value() > cap + 1e-9) {
        _temperatureAboveCap = _temperature->value();
    }
    _temperature->setRange(0.1, cap);
    if (!orpheus && _temperatureAboveCap > 0.0) {
        if (qAbs(_temperature->value() - 1.0) < 1e-9) {
            _temperature->setValue(_temperatureAboveCap); // left where the cap put it
        }
        _temperatureAboveCap = -1.0;
    }
    QString temperatureTip = tr("How freely the model chooses: lower stays closer to the prompt and the style, "
                                "higher takes more chances.");
    if (orpheus) {
        temperatureTip += QLatin1Char(' ');
        temperatureTip += tr("Orpheus takes at most 1.0.");
    }
    _temperature->setToolTip(temperatureTip + QLatin1Char('\n') + KnobWidget::usageHint());
    if (!GeneratorService::instance()->isBusy()) {
        _cancelButton->setToolTip(cancelTip(onThisPc)); // (while a job runs, its model decides: onJobStarted)
    }
}

void MidiCreatorWidget::fillChoices() {
    rebuildModels(true);
    resolvePendingInstruments();
    updateInstrumentCount();
}

MidiComposerBackend::Mode MidiCreatorWidget::mode() const {
    return _modeCompose->isChecked()   ? MidiComposerBackend::Mode::Compose
           : _modeRepitch->isChecked() ? MidiComposerBackend::Mode::Inpaint
                                       : MidiComposerBackend::Mode::Continue;
}

void MidiCreatorWidget::updateModeUi() {
    const MidiComposerBackend::Mode m = mode();
    _continueBox->setVisible(m == MidiComposerBackend::Mode::Continue);
    _composeBox->setVisible(m == MidiComposerBackend::Mode::Compose);
    _repitchBox->setVisible(m == MidiComposerBackend::Mode::Inpaint);
    _length->setEnabled(m != MidiComposerBackend::Mode::Inpaint);  // the selection sets the length
    updateSourceInfo();
}

bool MidiCreatorWidget::currentIsNativeOrpheus() const {
    return _model->currentData(kNativeOrpheusRole).toBool();
}

bool MidiCreatorWidget::selectNativeOrpheus() {
    if (currentIsNativeOrpheus()) {
        return true;
    }
    for (int i = 0; i < _model->count(); ++i) {
        if (_model->itemData(i, kNativeOrpheusRole).toBool()) {
            _model->setCurrentIndex(i);
            return true;
        }
    }
    return false;
}

void MidiCreatorWidget::prepareRepitchSelection() {
    if (!NativeBackend::available()) {
        setStatus(_modeRepitch->toolTip(), true); // no model can run on this PC in this build
        return;
    }
    _modeRepitch->setChecked(true);
    const bool wasOrpheus = currentIsNativeOrpheus();
    if (!selectNativeOrpheus()) {
        setStatus(tr("Re-pitching needs a native Orpheus model: download one in "
                     "\"Models...\"."), true);
    } else if (!wasOrpheus) {
        // the model list changed under the user's hands: said, not left to be noticed
        setStatus(tr("Re-pitching runs with a native Orpheus model: \"%1\" is the chosen model now.")
                      .arg(_model->currentData().toString()));
    }
    updateModeUi();
}

void MidiCreatorWidget::onFileChanged(MidiFile *file) {
    _file = file;
    updateSourceInfo();
    setBusy(GeneratorService::instance()->isBusy());
}

void MidiCreatorWidget::prepareContinueSelection() {
    _modeContinue->setChecked(true);
    _sourceSelection->setChecked(true);
    updateSourceInfo();
}

void MidiCreatorWidget::prepareContinueFromTick(int tick) {
    _modeContinue->setChecked(true);
    _sourceBars->setChecked(true);
    if (_file) {
        // Snap to the nearest bar line: the prompt then ends on a bar and the
        // model starts the continuation on a downbeat.
        int barStart = 0, barEnd = 0;
        _file->measure(qMax(0, tick), &barStart, &barEnd);
        _file->setCursorTick(tick - barStart <= barEnd - tick ? barStart : barEnd);
    }
    updateSourceInfo();
}

void MidiCreatorWidget::updateSourceInfo() {
    if (!_sourceInfo || !_repitchInfo) {
        return;
    }
    if (!_file) {
        _sourceInfo->setText(tr("No document is open."));
        _repitchInfo->setText(tr("No document is open."));
        return;
    }
    if (mode() == MidiComposerBackend::Mode::Inpaint) {
        int notes = 0;
        if (Selection *sel = Selection::forFile(_file)) {
            for (MidiEvent *ev : sel->selectedEvents()) {
                if (dynamic_cast<NoteOnEvent *>(ev)) ++notes;
            }
        }
        QString text = notes > 0
            ? tr("The %n selected note(s) get new pitches; Orpheus hears %1 before them and "
                 "everything that plays along.", nullptr, notes)
                  //: inserted as %1 into "The %n selected note(s) get new pitches; Orpheus hears %1 before them and everything that plays along."
                  .arg(tr("%n bar(s)", "Orpheus hears %1 before them", _contextBars->value()))
            : tr("Select the notes that should get new pitches (read when you click Generate).");
        if (!currentIsNativeOrpheus()) {
            text += QLatin1Char('\n') + tr("Choose a native Orpheus model above (\"Models...\" adds one).");
        }
        _repitchInfo->setText(text);
        return;
    }
    if (_sourceSelection->isChecked()) {
        int notes = 0;
        if (Selection *sel = Selection::forFile(_file)) {
            for (MidiEvent *ev : sel->selectedEvents()) {
                if (dynamic_cast<NoteOnEvent *>(ev)) {
                    ++notes;
                }
            }
        }
        _sourceInfo->setText(notes > 0
            ? tr("The %n selected note(s) are the prompt; the model continues after them.", nullptr, notes)
            : tr("Select the notes to continue (the selection is read when you click Generate)."));
        return;
    }
    if (_file->cursorTick() <= 0) {
        // nothing before the very start: said now, not only after Generate
        _sourceInfo->setText(tr("The cursor is at the very start: there is nothing before it to continue. Move it "
                                "after the music (or right-click the ruler there)."));
        return;
    }
    int barStart = 0, barEnd = 0;
    const int bar = _file->measure(_file->cursorTick(), &barStart, &barEnd);
    _sourceInfo->setText(tr("Cursor in bar %1: the %n bar(s) before it are the prompt (move the "
                            "cursor or right-click the ruler to choose the position).", nullptr, _bars->value())
                             .arg(bar));
}

void MidiCreatorWidget::takeInstrumentsFromDocument() {
    if (!_file) {
        setStatus(tr("No document is open."), true);
        return;
    }
    QList<int> programs;
    bool drums = false;
    for (int ch = 0; ch < 16; ++ch) {
        QMultiMap<int, MidiEvent *> *map = _file->channel(ch)->eventMap();
        int firstNote = -1;
        for (auto it = map->begin(); it != map->end(); ++it) {
            if (dynamic_cast<NoteOnEvent *>(it.value())) {
                firstNote = it.key();
                break;
            }
        }
        if (firstNote < 0) {
            continue;
        }
        if (ch == 9) {
            drums = true;
            continue;
        }
        const int program = _file->channel(ch)->progAtTick(firstNote);
        if (!programs.contains(program)) {
            programs.append(program);
        }
    }
    _instruments->blockSignals(true);
    for (int i = 0; i < _instruments->count(); ++i) {
        // The list holds the 128 GM instruments in program order.
        const bool on = programs.contains(i) && programs.indexOf(i) < kMaxInstruments;
        _instruments->item(i)->setCheckState(on ? Qt::Checked : Qt::Unchecked);
    }
    _instruments->blockSignals(false);
    const int standardKit = _drumKit->findData(QStringLiteral("Standard"));
    if (drums && standardKit >= 0 && comboValue(_drumKit, QString()) == QLatin1String("None")) {
        _drumKit->setCurrentIndex(standardKit);
    }
    updateInstrumentCount();
}

void MidiCreatorWidget::updateInstrumentCount() {
    int n = 0;
    for (int i = 0; i < _instruments->count(); ++i) {
        if (_instruments->item(i)->checkState() == Qt::Checked) {
            ++n;
        }
    }
    _instrumentCount->setText(n == 0 ? tr("No instruments: the model chooses")
                                     : tr("%1 of max. %n instrument(s)", nullptr, kMaxInstruments).arg(n));
}

void MidiCreatorWidget::generate() {
    GeneratorService *service = GeneratorService::instance();
    if (service->isBusy()) {
        return;
    }
    // Refused during a live collaboration session - said before a prompt is
    // built from the document.
    const UiText refusal = service->liveSessionRefusal();
    if (!refusal.isEmpty()) {
        setStatus(refusal.display(), true);
        return;
    }
    applyConnection();

    MidiComposerBackend::Request request;
    request.mode = mode();
    request.model = _model->currentData().toString();
    request.generateEvents = _length->intValue();
    request.temperature = _temperature->value();
    request.topP = _topP->value();
    request.topK = _topK->intValue();
    request.seed = _seed->value();

    MidiSnippet::Result prompt;
    bool modelSwitched = false;
    if (request.mode == MidiComposerBackend::Mode::Inpaint) {
        if (!currentIsNativeOrpheus()) {
            if (!selectNativeOrpheus()) {
                setStatus(tr("Re-pitching needs a native Orpheus model: download one in "
                             "\"Models...\"."), true);
                return;
            }
            modelSwitched = true;
        }
        request.model = _model->currentData().toString();
        prompt = GeneratorService::buildRepitchPrompt(_file, _contextBars->value(),
                                                      GeneratorService::promptBudget(request.model),
                                                      &request.repitch);
        if (!prompt.ok) {
            setStatus(prompt.error.display(), true);
            return;
        }
    } else if (request.mode == MidiComposerBackend::Mode::Continue) {
        GeneratorService::PromptSpec spec;
        spec.source = _sourceSelection->isChecked() ? GeneratorService::PromptSpec::Source::Selection
                                                    : GeneratorService::PromptSpec::Source::BarsBefore;
        spec.bars = _bars->value();
        spec.maxEvents = GeneratorService::promptBudget(request.model);
        prompt = GeneratorService::buildPrompt(_file, spec);
        if (!prompt.ok) {
            setStatus(prompt.error.display(), true);
            return;
        }
    } else {
        // by GM program: every model takes those (a server maps them to its
        // own names itself), so no checked instrument depends on a list that
        // some server has to send first
        request.instrumentPrograms = checkedPrograms();
        if (request.instrumentPrograms.size() > kMaxInstruments) {
            setStatus(tr("At most %n instrument(s).", nullptr, kMaxInstruments), true);
            return;
        }
        request.drumKit = comboValue(_drumKit, QStringLiteral("None"));
        request.bpm = _bpm->intValue();
        request.timeSignature = comboValue(_meter, QStringLiteral("auto"));
        request.keySignature = comboValue(_key, QStringLiteral("auto"));
    }

    UiText error;
    // (the job's source is a key: GeneratorService::sourceText() shows it)
    const int jobId = service->start(request, prompt, _file, QStringLiteral("the MidiCreator tab"), nullptr, &error);
    if (!jobId) {
        setStatus(error.display(), true);
        return;
    }
    // What the run does differently than asked for. Said now and again with
    // the result: the run's own status lines replace this one within moments.
    QStringList notes;
    if (request.mode == MidiComposerBackend::Mode::Continue && prompt.barsDropped > 0) {
        notes << tr("The prompt was shortened by %n bar(s) to fit the model.", nullptr, prompt.barsDropped);
    }
    if (request.mode == MidiComposerBackend::Mode::Inpaint) {
        const GeneratorService::Job *job = service->job(jobId);
        const int sent = int(request.repitch.size());
        const int selected = job ? qMax(job->repitchSelected, sent) : sent;
        if (selected > sent) {
            notes << tr("Only %1 of the %n selected note(s) reach the model: the selection is longer than one "
                        "run reads, so the first %2 keep their pitches. Select fewer bars to re-pitch them too.",
                        nullptr, selected)
                         .arg(sent).arg(selected - sent);
        } else if (prompt.barsDropped > 0) {
            notes << tr("The model hears %n bar(s) less before the selection than asked for: more did not "
                        "fit into one run.", nullptr, prompt.barsDropped);
        }
        if (modelSwitched) {
            notes << tr("Re-pitching runs with a native Orpheus model: \"%1\" is the chosen model now.")
                         .arg(request.model);
        }
    }
    _startNote = notes.join(QLatin1Char(' '));
    _startNoteJob = jobId;
    // (a run that failed at once has said why - that stays)
    if (!_startNote.isEmpty() && service->runningJobId() == jobId) {
        setStatus(_startNote);
    }
}

void MidiCreatorWidget::cancel() {
    GeneratorService::instance()->cancel();
}

void MidiCreatorWidget::onJobStarted(int jobId) {
    // The list keeps what it shows: the user's variants stay until one of
    // this tab's own runs is done - whoever else starts a run meanwhile.
    GeneratorService *service = GeneratorService::instance();
    if (_shownJobId && !service->job(_shownJobId)) {
        _shownJobId = 0; // no longer kept
        _variantList->clear();
    }
    setBusy(true);
    refreshJobPicker();
    const GeneratorService::Job *job = service->job(jobId);
    if (job) {
        // what Cancel does depends on where this run is, whoever started it
        _cancelButton->setToolTip(cancelTip(ModelChoice::runsOnThisPc(job->request.model)));
    }
    if (job && job->source != QLatin1String("the MidiCreator tab")) {
        setStatus(tr("%1 started a generation (job #%2)...")
                      .arg(GeneratorService::sourceText(job->source).display(), QString::number(jobId)));
    }
}

void MidiCreatorWidget::onJobFinished(int jobId) {
    GeneratorService *service = GeneratorService::instance();
    const GeneratorService::Job *finished = service->job(jobId);
    // This tab's own run takes the list; a run of MidiPilot or an MCP client
    // only an empty one. The Song Plan's and the Creator's runs place their
    // variants themselves: they stay in the job list.
    const bool own = finished && finished->source == QLatin1String("the MidiCreator tab");
    const bool shownGone = !_shownJobId || !service->job(_shownJobId);
    if (finished && (own || (!finished->owner && shownGone))) {
        showJob(jobId);
    }
    setBusy(false);
    refreshJobPicker();
    fillChoicesAfterJob();
    const GeneratorService::Job *job = service->job(jobId);
    if (!job) {
        return;
    }
    if (_shownJobId != jobId) {
        setStatus(tr("Job #%1 (%2) is done: %n variant(s) - choose it in the job list to see them.", nullptr,
                     int(job->variants.size()))
                      .arg(QString::number(jobId), GeneratorService::sourceText(job->source).display()));
        return;
    }
    // the model that wrote them, and where it ran
    const QString model = GeneratorService::instance()->describeModel(job->modelName).display();
    const QString seconds = QString::number(job->elapsedMs / 1000.0, 'f', 1);
    const int variantCount = int(job->variants.size());
    QString text = job->seed >= 0
        ? tr("Job #%1: %n variant(s) in %2 s (seed %3) with %4.", nullptr, variantCount)
              .arg(QString::number(jobId), seconds, QString::number(job->seed), model)
        : tr("Job #%1: %n variant(s) in %2 s with %3.", nullptr, variantCount)
              .arg(QString::number(jobId), seconds, model);
    if (job->source != QLatin1String("the MidiCreator tab")) {
        text += QLatin1Char(' ') + tr("Started by %1.").arg(GeneratorService::sourceText(job->source).display());
    }
    text += QLatin1Char(' ');
    text += job->mode == MidiComposerBackend::Mode::Continue
                ? tr("Insert one into the source (Ctrl+Z removes it again) or open it as a tab.")
            : job->mode == MidiComposerBackend::Mode::Inpaint
                ? tr("Apply one to the source (Ctrl+Z restores the pitches) or open it as a tab to listen.")
                : tr("Open one as a tab.");
    if (jobId == _startNoteJob && !_startNote.isEmpty()) {
        text += QLatin1Char('\n') + _startNote;
    }
    setStatus(text);
}

void MidiCreatorWidget::onJobFailed(int jobId, const UiText &error) {
    setBusy(false); // the list keeps the variants it showed
    refreshJobPicker();
    fillChoicesAfterJob();
    QString text = tr("Failed: %1").arg(error.display());
    // decided on the error's kind, never on the (translated) wording of the error
    if (error.kind() == UiErrorKind::Quota) {
        text += GeneratorAccount::token().isEmpty()
            ? tr("\nFor your own account's GPU quota add a Hugging Face profile in Settings > "
                 "MidiPilot AI (base URL https://router.huggingface.co/v1) and choose it in Settings > "
                 "MIDI Models.")
            : tr("\nThe GPU quota of your Hugging Face account is used up for now.");
    }
    setStatus(text, true);
}

void MidiCreatorWidget::showJob(int jobId) {
    _variantList->clear();
    const GeneratorService::Job *job = GeneratorService::instance()->job(jobId);
    _shownJobId = job ? jobId : 0;
    if (!job) {
        return;
    }
    const bool continueJob = job->mode == MidiComposerBackend::Mode::Continue;
    const bool repitchJob = job->mode == MidiComposerBackend::Mode::Inpaint;
    const QJsonArray variants = GeneratorService::jobSummary(*job).value(QStringLiteral("variants")).toArray();
    for (const QJsonValue &value : variants) {
        const QJsonObject v = value.toObject();
        if (repitchJob) {
            _variantList->addItem(tr("v%1 - %2 of %n pitch(es) changed", nullptr,
                                     v.value(QStringLiteral("reached")).toInt())
                                      .arg(v.value(QStringLiteral("variant")).toInt())
                                      .arg(v.value(QStringLiteral("changedPitches")).toInt()));
            continue;
        }
        const int variantNumber = v.value(QStringLiteral("variant")).toInt();
        const int count = v.value(continueJob ? QStringLiteral("newNotes") : QStringLiteral("notes")).toInt();
        const int firstBar = v.value(QStringLiteral("firstBar")).toInt();
        const int lastBar = v.value(QStringLiteral("lastBar")).toInt();
        QString text;
        if (v.contains(QStringLiteral("firstBar"))) {
            text = continueJob
                ? tr("v%1 - %n new note(s), bars %2-%3", nullptr, count).arg(variantNumber).arg(firstBar).arg(lastBar)
                : tr("v%1 - %n note(s), bars %2-%3", nullptr, count).arg(variantNumber).arg(firstBar).arg(lastBar);
        } else {
            text = continueJob ? tr("v%1 - %n new note(s)", nullptr, count).arg(variantNumber)
                               : tr("v%1 - %n note(s)", nullptr, count).arg(variantNumber);
        }
        _variantList->addItem(text);
    }
    if (_variantList->count() > 0) {
        _variantList->setCurrentRow(0);
    }
    refreshJobPicker();
}

void MidiCreatorWidget::refreshJobPicker() {
    if (!_jobPicker) {
        return;
    }
    GeneratorService *service = GeneratorService::instance();
    const QSignalBlocker block(_jobPicker);
    _jobPicker->clear();
    QList<int> ids = service->jobIds();
    std::reverse(ids.begin(), ids.end()); // newest first
    for (int id : std::as_const(ids)) {
        const GeneratorService::Job *job = service->job(id);
        if (!job) continue;
        const QString mode = job->mode == MidiComposerBackend::Mode::Continue  ? tr("continue")
                             : job->mode == MidiComposerBackend::Mode::Inpaint ? tr("re-pitch")
                                                                               : tr("compose");
        const QString state = job->running        ? tr("running")
                              : !job->error.isEmpty() ? tr("failed")
                                                      : tr("%n variant(s)", nullptr, int(job->variants.size()));
        _jobPicker->addItem(tr("#%1 %2 - %3 (%4)")
                                .arg(QString::number(id), mode, GeneratorService::sourceText(job->source).display(), state),
                            id);
    }
    if (_jobPicker->count() == 0) {
        _jobPicker->addItem(tr("No runs yet"), 0);
    }
    const int index = _jobPicker->findData(_shownJobId);
    _jobPicker->setCurrentIndex(qMax(0, index));
}

bool MidiCreatorWidget::shownJobIsOwned() const {
    const GeneratorService::Job *job = GeneratorService::instance()->job(_shownJobId);
    return job && job->owner;
}

int MidiCreatorWidget::currentVariant() const {
    return _variantList->currentRow();
}

bool MidiCreatorWidget::shownJobIsContinue() const {
    const GeneratorService::Job *job = GeneratorService::instance()->job(_shownJobId);
    return job && job->mode == MidiComposerBackend::Mode::Continue;
}

bool MidiCreatorWidget::shownJobIsRepitch() const {
    const GeneratorService::Job *job = GeneratorService::instance()->job(_shownJobId);
    return job && job->mode == MidiComposerBackend::Mode::Inpaint;
}

void MidiCreatorWidget::openVariant(int index) {
    if (index < 0 || !_shownJobId) {
        return;
    }
    // A live collaboration session keeps the editor on one document: no new
    // tab. The variants stay in the list for after the session.
    const UiText refusal = GeneratorService::instance()->liveSessionRefusal();
    if (!refusal.isEmpty()) {
        setStatus(refusal.display(), true);
        return;
    }
    UiText error;
    const QJsonObject r = GeneratorService::instance()->openVariant(_shownJobId, index, _mainWindow, &error);
    if (!r.value(QStringLiteral("success")).toBool()) {
        setStatus(error.display(), true);  // (the result's "error" is English: for a tool)
        return;
    }
    setStatus(tr("Opened as \"%1\".").arg(r.value(QStringLiteral("title")).toString()));
}

void MidiCreatorWidget::insertVariant(int index) {
    GeneratorService *service = GeneratorService::instance();
    const GeneratorService::Job *job = service->job(_shownJobId);
    if (index < 0 || !job) {
        return;
    }
    // Not during a live collaboration session, whoever holds the editing
    // rights: a viewer's insert never reaches the others and the copies
    // differ from then on, and the source's tab cannot be brought to the
    // front while the tabs are locked.
    const UiText refusal = service->liveSessionRefusal();
    if (!refusal.isEmpty()) {
        setStatus(refusal.display(), true);
        return;
    }
    const bool repitch = job->mode == MidiComposerBackend::Mode::Inpaint;
    if (job->mode != MidiComposerBackend::Mode::Continue && !repitch) {
        setStatus(tr("Insert is for Continue results. Open this variant as a tab and copy "
                     "what you like."), true);
        return;
    }
    if (job->owner) {
        // a section the Song Plan placed, or a passage a Creator pick placed
        setStatus(tr("This run belongs to the Song Plan or MidiPilot's Creator, which placed its variant itself. "
                     "Open it as a tab to look at it."), true);
        return;
    }
    MidiFile *origin = job->origin;
    if (!origin) {
        setStatus(tr("The source document was closed - open the variant as a tab instead."), true);
        return;
    }
    if (origin != _mainWindow->getFile()) {
        // E.g. after "Open as tab": bring the source back (the tab-click path)
        // so the user sees where the notes land.
        const int docIndex = _mainWindow->documentListIndexOf(origin);
        if (docIndex < 0 || !_mainWindow->activateDocumentByListIndex(docIndex)
                || _mainWindow->getFile() != origin) {
            setStatus(tr("Switch to the source document's tab first."), true);
            return;
        }
    }
    UiText error;
    const QJsonObject r = service->insertVariant(_shownJobId, index, QString(), _insertNewTracks->isChecked(), &error);
    if (!r.value(QStringLiteral("success")).toBool()) {
        setStatus(error.display(), true);  // (the result's "error" is English: for a tool)
        return;
    }
    if (repitch) {
        QString text = tr("Applied v%1: %n note(s) got new pitches. Ctrl+Z restores them in one step.", nullptr,
                          r.value(QStringLiteral("changedNotes")).toInt())
                           .arg(index + 1);
        if (r.contains(QStringLiteral("missingNotes"))) {
            text += QLatin1Char(' ') + tr("%n note(s) were changed or removed since and were left alone.", nullptr,
                                          r.value(QStringLiteral("missingNotes")).toInt());
        }
        setStatus(text);
        return;
    }
    QStringList into;
    for (const QJsonValue &name : r.value(QStringLiteral("intoTracks")).toArray()) into << name.toString();
    const int created = r.value(QStringLiteral("tracksCreated")).toInt();
    QString where;
    if (!into.isEmpty() && created > 0) {
        where = tr("into %1 and %n new track(s)", nullptr, created).arg(into.join(QStringLiteral(", ")));
    } else if (!into.isEmpty()) {
        where = tr("into %1").arg(into.join(QStringLiteral(", ")));
    } else {
        where = tr("in %n new track(s)", nullptr, created);
    }
    // (all at once: a track name with a "%" in it is not a placeholder)
    QString text = tr("Inserted v%1: %n note(s) %2, bars %3-%4. Ctrl+Z removes them in one step.", nullptr,
                      r.value(QStringLiteral("insertedNotes")).toInt())
                       .arg(QString::number(index + 1), where,
                            QString::number(r.value(QStringLiteral("firstBar")).toInt()),
                            QString::number(r.value(QStringLiteral("lastBar")).toInt()));
    if (r.contains(QStringLiteral("droppedNotes"))) {
        text += QLatin1Char(' ') + tr("%n note(s) on instruments the prompt does not have were left out.", nullptr,
                                      r.value(QStringLiteral("droppedNotes")).toInt());
    }
    if (r.contains(QStringLiteral("duplicatesLeftOut"))) {
        text += QLatin1Char(' ') + tr("%n note(s) were left out: a note of the same key starts there already.",
                                      nullptr, r.value(QStringLiteral("duplicatesLeftOut")).toInt());
    }
    if (r.value(QStringLiteral("startsBeforePromptEnd")).toBool()) {
        text = tr("%1 %2", "two sentences in a row")
                   .arg(text, tr("The new part starts before bar %1, where the prompt ended.")
                                  .arg(r.value(QStringLiteral("promptEndBar")).toInt()));
    }
    setStatus(text);
}

void MidiCreatorWidget::playVariant(int index, bool newPart) {
    const GeneratorService::Job *job = GeneratorService::instance()->job(_shownJobId);
    if (!job || index < 0 || index >= job->variants.size()) {
        return;
    }
    double from = 0.0;
    if (newPart && job->mode == MidiComposerBackend::Mode::Continue) {
        // the variant holds the prompt first (its timing from tick 0), then the
        // new part - from where the prompt ended, or from its first new note
        // when the model began before that (nothing of it is skipped)
        from = double(job->prompt.endTick - job->prompt.startTick) / double(qMax(1, job->prompt.ticksPerQuarter));
        const GeneratedSplice::Analysis a = GeneratorService::analysis(*job, index);
        if (a.ok && !a.notes.isEmpty() && a.ticksPerQuarter > 0) {
            from = qMin(from, double(a.notes.first().tick) / double(a.ticksPerQuarter));
        }
    }
    QString error;
    if (!VariantPreview::instance()->playBytes(_mainWindow, job->variants.at(index), from, &error)) {
        setStatus(error, true);
        return;
    }
    setStatus(newPart ? tr("v%1 plays from its new part.").arg(index + 1) : tr("v%1 plays.").arg(index + 1));
}

void MidiCreatorWidget::fillChoicesAfterJob() {
    // A run on the midi-composer server read its configuration itself: its
    // model list is taken from there.
    if (!_schemaLoaded && GeneratorService::instance()->backend()->schema().valid) {
        _schemaLoaded = true;
        fillChoices();
    }
}

void MidiCreatorWidget::setBusy(bool busy) {
    _generateButton->setEnabled(!busy);
    _cancelButton->setEnabled(busy);
    if (!busy) {
        // nothing runs: Cancel would stop a run of the chosen model
        _cancelButton->setToolTip(cancelTip(ModelChoice::runsOnThisPc(_model->currentData().toString())));
    }
    _progress->setVisible(busy);
    if (busy) {
        _progress->setRange(0, 0);
    }
    // (the shown job is a finished one: another run going on does not take
    // its variants away)
    const GeneratorService::Job *job = GeneratorService::instance()->job(_shownJobId);
    const bool hasVariant = job && !job->running && currentVariant() >= 0
                            && currentVariant() < job->variants.size();
    _openButton->setEnabled(hasVariant);
    const bool repitch = shownJobIsRepitch();
    const bool owned = shownJobIsOwned();
    _insertButton->setText(repitch ? tr("Apply to source") : tr("Insert into source"));
    _insertButton->setToolTip(owned ? tr("The Song Plan or MidiPilot's Creator placed this run's variants itself - "
                                         "inserting one again would place it twice. Open it as a tab to look at it.")
                              : repitch ? tr("Give the selected notes of the source document this variant's "
                                             "pitches - one undo step")
                                        : tr("Add the variant's new notes to the source document, into the tracks "
                                             "that play those channels (or as new tracks) - one undo step"));
    _insertButton->setEnabled(hasVariant && !owned && (shownJobIsContinue() || repitch));
    _insertNewTracks->setEnabled(hasVariant && !owned && shownJobIsContinue());
    _playButton->setEnabled(hasVariant);
    _playNewButton->setEnabled(hasVariant && shownJobIsContinue());
    _stopButton->setEnabled(VariantPreview::instance()->isPlaying());
}

void MidiCreatorWidget::setStatus(const QString &text, bool error) {
    _status->setText(error ? QStringLiteral("<b>%1</b>").arg(text.toHtmlEscaped().replace('\n', QStringLiteral("<br>")))
                           : text.toHtmlEscaped().replace('\n', QStringLiteral("<br>")));
}
