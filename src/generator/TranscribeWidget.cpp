#include "TranscribeWidget.h"

#include "GeneratorService.h"
#include "MuScriptorGenerator.h"
#include "MuScriptorTokens.h"
#include "MidiModelsSettingsWidget.h"
#include "NativeModels.h"
#include "NativeModelsDialog.h"
#include "NativeRuntime.h"
#include "SongBuilder.h"
#include "TranscribeService.h"
#include "TranscribeTools.h"

#include "../AppPaths.h"
#include "../gui/ChannelVisibilityManager.h"
#include "../gui/DropOverlay.h"
#include "../gui/KnobWidget.h"
#include "../gui/MainWindow.h"
#include "../MidiEvent/NoteOnEvent.h"
#include "../midi/MidiChannel.h"
#include "../midi/MidiFile.h"
#include "../midi/MidiTrack.h"
#include "../protocol/Protocol.h"
#include "../tool/EventTool.h"

#include <QCheckBox>
#include <QComboBox>
#include <QDir>
#include <QDoubleSpinBox>
#include <QDragEnterEvent>
#include <QDragLeaveEvent>
#include <QResizeEvent>
#include <QDropEvent>
#include <QEvent>
#include <QFileDialog>
#include <QFileInfo>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QApplication>
#include <QMessageBox>
#include <QMimeData>
#include <QTimer>
#include <QProgressBar>
#include <QPushButton>
#include <QRadioButton>
#include <QScrollArea>
#include <QShowEvent>
#include <QSignalBlocker>
#include <QStandardItemModel>
#include <QUrl>
#include <QVBoxLayout>

namespace {

QString settingsKey(const char *name) {
    return QStringLiteral("Generator/transcribe_") + QLatin1String(name);
}

/** The first local file among dropped ones, whatever it is (empty: none). */
QString firstLocalFile(const QMimeData *mime) {
    if (!mime || !mime->hasUrls()) return QString();
    for (const QUrl &url : mime->urls())
        if (url.isLocalFile()) return url.toLocalFile();
    return QString();
}

/** The recording among dropped files: the first one this installation reads,
 *  else the first that is audio by its name (it is answered with the formats
 *  that work, setAudioFile()). */
QString firstAudioFile(const QMimeData *mime) {
    if (!mime || !mime->hasUrls()) return QString();
    QString other;
    for (const QUrl &url : mime->urls()) {
        if (!url.isLocalFile()) continue;
        const QString path = url.toLocalFile();
        if (TranscribeService::isReadableAudioFile(path)) return path;
        if (other.isEmpty() && TranscribeService::isAudioFile(path)) other = path;
    }
    return other;
}

} // namespace

TranscribeWidget::TranscribeWidget(MainWindow *mainWindow, QWidget *parent)
    : QWidget(parent), _mainWindow(mainWindow) {
    setAcceptDrops(true);
    buildUi();
    loadSettings();

    TranscribeService *service = TranscribeService::instance();
    // Only work on this PC shuts other work on this PC out (the session rule
    // and a song build's turns included): the rule lives with the generator,
    // so tools that reach the transcriber without this tab follow it too.
    GeneratorService::coordinateLocalJobs();
    TranscribeTools::install();   // transcribe_audio & co. for MidiPilot's agent and MCP clients
    connect(service, &TranscribeService::started, this, [this, service]() {
        const TranscribeService::Request &request = service->currentRequest();
        if (!request.source.isEmpty() && !request.listenOnly) showRequest(request);
        updateUi();
    });
    connect(service, &TranscribeService::statusChanged, this, [this](const UiText &text) { setStatus(text.display()); });
    connect(service, &TranscribeService::progressChanged, this, [this](int percent) { _progress->setValue(percent); });
    connect(service, &TranscribeService::finished, this, &TranscribeWidget::onFinished);
    // A tool opens its result after this tab has shown it (its handler is connected
    // later): "Select Unsure" follows the document whenever it is set or cleared.
    connect(service, &TranscribeService::resultDocumentChanged, this, [this]() { updateUi(); });
    connect(service, &TranscribeService::listened, this, [this, service]() {
        // a tool listened to a recording to compare a document with it: nothing to open
        // (one call: a "%2" in the file name would take the count of a chained arg())
        setStatus(tr("Listened to %1 (%n reading(s)) for a comparison.", nullptr,
                     int(service->evidence().readings.size()))
                      .arg(QFileInfo(service->evidence().audioPath).fileName()));
        updateUi();
    });
    connect(service, &TranscribeService::failed, this, [this](const UiText &error) {
        setStatus(error.display(), true);
        _progress->setValue(0);
        updateUi();
    });
    connect(service, &TranscribeService::cancelled, this, [this]() {
        setStatus(tr("Cancelled."));
        _progress->setValue(0);
        updateUi();
    });
    connect(NativeModels::instance(), &NativeModels::changed, this, [this]() { rebuildModels(); });
    updateUi();
}

void TranscribeWidget::buildUi() {
    auto *outer = new QVBoxLayout(this);
    outer->setContentsMargins(0, 0, 0, 0);
    auto *scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    outer->addWidget(scroll);
    auto *content = new QWidget(scroll);
    scroll->setWidget(content);
    auto *root = new QVBoxLayout(content);

    auto *intro = new QLabel(tr("Turns a recording into MIDI with the MuScriptor model, "
                                "on this PC. The result opens as a new tab, one track per instrument."),
                             content);
    intro->setWordWrap(true);
    root->addWidget(intro);
    // A build without ONNX Runtime (macOS, or Windows configured without it) cannot
    // run the transcriber: said at the top, and nothing offers to download hundreds
    // of megabytes of models that could never run.
    _noRuntime = new QLabel(tr("This build of the editor cannot run models on this PC (it was built without ONNX "
                               "Runtime): transcription is not available."),
                            content);
    _noRuntime->setWordWrap(true);
    _noRuntime->setStyleSheet(QStringLiteral("font-weight: bold;"));
    _noRuntime->setVisible(!NativeRuntime::built());
    root->addWidget(_noRuntime);

    auto *form = new QFormLayout();
    auto *fileRow = new QHBoxLayout();
    _file = new QLineEdit(content);
    _file->setPlaceholderText(tr("An audio file - or drop one here"));
    // a file dragged over the field goes to the tab (its drop target), not into the text
    _file->setAcceptDrops(false);
    // (its tool tip names the formats this installation reads: eventFilter(), on the
    // first hover)
    _file->installEventFilter(this);
    connect(_file, &QLineEdit::textChanged, this, [this]() {
        // the two corrections of the beat tracker belong to the recording they were set
        // for: another one starts with the beats and the bars as tracked
        if (_beatScale) _beatScale->setCurrentIndex(0);
        if (_barShift) _barShift->setCurrentIndex(0);
        updateUi();
    });
    auto *browseButton = new QPushButton(tr("Browse..."), content);
    connect(browseButton, &QPushButton::clicked, this, &TranscribeWidget::browse);
    fileRow->addWidget(_file, 1);
    fileRow->addWidget(browseButton);
    form->addRow(tr("Recording:"), fileRow);

    auto *modelRow = new QHBoxLayout();
    _model = new QComboBox(content);
    _model->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    _model->setMinimumContentsLength(12);
    _model->setPlaceholderText(tr("None installed yet - see \"Models...\""));
    // The tools transcribe with "the one chosen in the Transcribe tab": the one shown,
    // not the one of the last run - so the choice is kept the moment it changes.
    // (rebuildModels() refills the list with signals blocked: no choice is made there.)
    connect(_model, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this](int index) {
        if (index >= 0) AppPaths::settings()->setValue(settingsKey("model"), _model->itemData(index).toString());
    });
    modelRow->addWidget(_model, 1);
    auto *models = new QPushButton(tr("Models..."), content);
    _models = models;
    models->setToolTip(tr("Models that run inside the editor: download MuScriptor and the beat tracker, or add the "
                          "folder of an export of your own"));
    connect(models, &QPushButton::clicked, this, [this]() {
        NativeModelsDialog dialog(this, NativeModelsDialog::Purpose::Transcribe);
        dialog.exec();
        // a transcription model that was just installed is the one to use
        if (dialog.chooseInstalled(_model, {NativeModels::Family::MuScriptor})) updateUi();
        // what was missing for the graphics card may be there now
        MidiModelsSettings::recheckDevice();
    });
    modelRow->addWidget(models);
    form->addRow(tr("Model:"), modelRow);
    _noModel = new QLabel(tr("No transcription model is installed yet. <a href=\"setup\">Set it up for me</a> "
                             "downloads what a transcription needs: \"MuScriptor medium\" (about 600 MB; or the "
                             "lighter \"MuScriptor small\") and, for tempo and bars, \"Beat This!\" (80 MB). "
                             "\"Models...\" shows every model, or adds the folder of an export of your own."),
                          content);
    _noModel->setTextFormat(Qt::RichText);
    _noModel->setWordWrap(true);
    connect(_noModel, &QLabel::linkActivated, this, [this]() { offerSetup(false); });
    form->addRow(QString(), _noModel);
    // Processor or graphics card is one setting for all three tabs, on the
    // Settings page "MIDI Models": the tab names it and links there.
    _deviceInfo = new QLabel(content);
    _deviceInfo->setTextFormat(Qt::RichText);  // updateDeviceInfo() escapes the device name
    _deviceInfo->setWordWrap(true);
    _deviceInfo->setStyleSheet(QStringLiteral("color: gray;"));
    form->addRow(QString(), _deviceInfo);
    connect(_deviceInfo, &QLabel::linkActivated, this, [this]() {
        if (_mainWindow) _mainWindow->openConfigOnMidiModelsTab();
    });
    connect(NativeModels::instance(), &NativeModels::changed, this, [this]() { updateDeviceInfo(); });
    connect(MidiModelsSettings::instance(), &MidiModelsSettings::changed, this, [this]() { updateDeviceInfo(); });

    root->addLayout(form);

    // ---- tempo and bars ----
    auto *tempoBox = new QGroupBox(tr("Tempo and bars"), content);
    auto *tl = new QVBoxLayout(tempoBox);
    _detect = new QRadioButton(tr("Detect tempo, bars and time signature"), tempoBox);
    _detect->setToolTip(tr("A beat tracker listens for the beats: the file gets the song's tempo (a tempo map when "
                           "the band speeds up or slows down), a time signature, and bar lines on the downbeats. "
                           "For that the music is delayed by a part of a bar, and the notes are moved onto the "
                           "beats by the few milliseconds they lag. Where the downbeats move to another beat of "
                           "the bar later in the song, one bar gets another length so that the bar lines stay on "
                           "them - the summary names these bars."));
    _detect->setChecked(true);
    tl->addWidget(_detect);
    auto *detectRow = new QHBoxLayout();
    detectRow->setContentsMargins(22, 0, 0, 0);
    _tempoMode = new QComboBox(tempoBox);
    _tempoMode->addItem(tr("Tempo changes: automatic"), -1);
    _tempoMode->addItem(tr("Follow the performance"), 1);
    _tempoMode->addItem(tr("One tempo for the song"), 0);
    _tempoMode->setToolTip(tr("Automatic writes one tempo for a steady song and a tempo map for one that drifts."));
    _meter = new QComboBox(tempoBox);
    _meter->addItem(tr("Time signature: detect"), 0);
    for (int n : {2, 3, 4, 5, 6, 7}) _meter->addItem(tr("%1/4").arg(n), n);
    _meter->setToolTip(tr("Detected from where the downbeats fall. When the bars come out with the wrong length, "
                          "give the number of quarter beats in a bar here and transcribe again."));
    detectRow->addWidget(_tempoMode, 1);
    detectRow->addWidget(_meter, 1);
    tl->addLayout(detectRow);
    // what a beat tracker gets wrong in a recording: the beat at half or twice the tempo
    // the music is felt in, and the beat of the bar it takes for the first
    auto *correctRow = new QHBoxLayout();
    correctRow->setContentsMargins(22, 0, 0, 0);
    _beatScale = new QComboBox(tempoBox);
    _beatScale->addItem(tr("Beat: as tracked"), 1.0);
    _beatScale->addItem(tr("Beat: half as fast"), 0.5);
    _beatScale->addItem(tr("Beat: twice as fast"), 2.0);
    _beatScale->setToolTip(tr("A beat tracker can count a song at twice or at half the tempo it is felt in. \"Half "
                              "as fast\" takes every other tracked beat as the beat, \"twice as fast\" puts a beat "
                              "between every two. The notes stay where they are: the tempo, the beat lines and the "
                              "bars change. Set it when the tempo in the summary is twice or half the song's, and "
                              "transcribe again."));
    _barShift = new QComboBox(tempoBox);
    _barShift->addItem(tr("Bar lines: on the downbeats"), 0);
    for (int n = 1; n <= BeatGrid::kMaxBarShift; ++n) _barShift->addItem(tr("Bar lines: %n beat(s) later", nullptr, n), n);
    for (int n = 1; n <= BeatGrid::kMaxBarShift; ++n) _barShift->addItem(tr("Bar lines: %n beat(s) earlier", nullptr, n), -n);
    _barShift->setToolTip(tr("The bar lines go where the beat tracker hears the downbeats, through the whole song. "
                             "When every bar starts on the wrong beat, move the bar lines by whole beats here and "
                             "transcribe again."));
    correctRow->addWidget(_beatScale, 1);
    correctRow->addWidget(_barShift, 1);
    tl->addLayout(correctRow);
    _noBeatTracker = new QLabel(tr("No beat tracker is installed: \"Models...\" downloads \"Beat This!\" (80 MB), or "
                                   "adds the folder of an export of your own (beat_frontend.onnx, beat_model.onnx, "
                                   "beat_this.json)."),
                                tempoBox);
    _noBeatTracker->setWordWrap(true);
    tl->addWidget(_noBeatTracker);
    _fixed = new QRadioButton(tr("The recording's own time at one tempo"), tempoBox);
    _fixed->setToolTip(tr("Nothing is moved: a note at second 12.34 of the recording sits at second 12.34 of the "
                          "file. The tempo only decides where the bar lines fall."));
    tl->addWidget(_fixed);
    // the two dials, as knobs: turn, or press Enter on one to type a value
    auto *knobRow = new QHBoxLayout();
    _bpm = new KnobWidget(tr("Tempo"), tempoBox);
    _bpm->setRange(20.0, 400.0);
    _bpm->setSingleStep(0.5);
    _bpm->setDecimals(1);
    _bpm->setSuffix(tr(" BPM"));
    _bpm->setDefaultValue(120.0);
    _bpm->setValue(120.0);
    _snap = new KnobWidget(tr("Snap to grid"), tempoBox);
    _snap->setRange(0, 100);
    _snap->setSingleStep(5);
    _snap->setSuffix(tr(" %"));
    _snap->setSpecialValueText(tr("off"));
    _snap->setDefaultValue(0);
    _snap->setToolTip(tr("Moves note starts and ends towards the subdivision of the beat they sit on (eighths, "
                         "sixteenths, triplets - measured from the notes): 100 % all the way, 50 % halfway. Tidy "
                         "for editing and notation, less of the performance's feel.")
                      + QLatin1Char('\n') + KnobWidget::usageHint());
    _snap->setKnobSize(48);
    _bpm->setKnobSize(48);
    knobRow->addStretch(1);
    knobRow->addWidget(_snap);
    knobRow->addSpacing(12);
    knobRow->addWidget(_bpm);
    knobRow->addStretch(1);
    tl->addLayout(knobRow);
    connect(_detect, &QRadioButton::toggled, this, [this]() { updateUi(); });
    root->addWidget(tempoBox);

    // ---- several readings ----
    auto *readingBox = new QGroupBox(tr("Accuracy"), content);
    auto *rl = new QHBoxLayout(readingBox);
    _readings = new KnobWidget(tr("Readings"), readingBox);
    _readings->setRange(1, TranscribeService::kMaxReadings);
    _readings->setSingleStep(1);
    _readings->setDefaultValue(1);
    _readings->setValue(1);
    _readings->setKnobSize(48);
    _readings->setToolTip(tr("How often the model reads the recording. Every reading cuts the music into its 5 s "
                             "pieces at other places, so the readings miss and make up different notes - and a note "
                             "most of them have is far more often right. On the test songs two readings (the "
                             "first finding the instruments) found clearly more of the notes and far more of the "
                             "drum hits; three and four free readings gave fewer wrong notes. Each reading takes as "
                             "long as one transcription.")
                          + QLatin1Char('\n') + KnobWidget::usageHint());
    rl->addWidget(_readings);
    auto *readingSide = new QVBoxLayout();
    _agreement = new QComboBox(readingBox);
    _agreement->addItem(tr("Keep: automatic"), 0);
    _agreement->addItem(tr("Keep what any reading heard"), 1);
    _agreement->addItem(tr("Keep what two readings heard"), 2);
    _agreement->addItem(tr("Keep what three readings heard"), 3);
    _agreement->addItem(tr("Keep what all four heard"), 4);
    _agreement->setToolTip(tr("Automatic keeps a note that two of three or four readings have (with two readings: "
                              "that either has) and every drum hit any reading heard - drums are rarely made up and "
                              "often missed. Fewer readings asked for = more notes, more wrong ones among them; "
                              "more = fewer notes, nearly all of them right."));
    _markUnsure = new QCheckBox(tr("Unsure notes quieter"), readingBox);
    _markUnsure->setToolTip(tr("A note that not every reading had gets a lower velocity: the unsure ones show in the "
                               "velocity lane and can be picked out there."));
    _markUnsure->setChecked(true);
    _scout = new QCheckBox(tr("First find the instruments"), readingBox);
    _scout->setToolTip(tr("With two readings or more and \"Let the model decide\": the first reading finds out "
                          "which instruments play (those with at least 2 % of the notes), the others are limited "
                          "to them. Without it the model spreads notes over instruments that are not there. On "
                          "the test songs this was the strongest single lever - above all for the drums. Naming the "
                          "instruments under \"Only these\" is more accurate still: an instrument the first "
                          "reading missed cannot come back."));
    _scout->setChecked(true);
    readingSide->addStretch(1);
    readingSide->addWidget(_scout);
    readingSide->addWidget(_agreement);
    readingSide->addWidget(_markUnsure);
    readingSide->addStretch(1);
    rl->addLayout(readingSide, 1);
    connect(_readings, &KnobWidget::valueChanged, this, [this]() { updateUi(); });
    connect(_scout, &QCheckBox::toggled, this, [this]() { updateUi(); });
    root->addWidget(readingBox);

    auto *instrumentBox = new QGroupBox(tr("Instruments"), content);
    auto *il = new QVBoxLayout(instrumentBox);
    _auto = new QRadioButton(tr("Let the model decide"), instrumentBox);
    _only = new QRadioButton(tr("Only these:"), instrumentBox);
    _only->setToolTip(tr("A hard limit: no other instrument can come out. Naming the instruments that really "
                         "play helps a lot when the model hears everything as piano."));
    _auto->setChecked(true);
    il->addWidget(_auto);
    il->addWidget(_only);
    _instruments = new QListWidget(instrumentBox);
    _instruments->setMinimumHeight(140);
    for (const MuScriptorTokens::Instrument &i : MuScriptorTokens::instruments()) {
        auto *item = new QListWidgetItem(MuScriptorTokens::instrumentDisplay(i.id), _instruments);
        item->setData(Qt::UserRole, i.id);
        item->setFlags(Qt::ItemIsEnabled | Qt::ItemIsUserCheckable);
        item->setCheckState(Qt::Unchecked);
    }
    il->addWidget(_instruments);
    _useFound = new QPushButton(tr("Use Found Instruments"), instrumentBox);
    _useFound->setToolTip(tr("After a run in which the model chose the instruments: checks the ones it found "
                             "under \"Only these\". Add what it missed - it often hears wind and string melodies "
                             "as organ - and transcribe again: a list that names what plays gives the most "
                             "accurate result."));
    il->addWidget(_useFound);
    connect(_useFound, &QPushButton::clicked, this, &TranscribeWidget::useFoundInstruments);
    connect(_only, &QRadioButton::toggled, this, [this]() { updateUi(); });
    connect(_instruments, &QListWidget::itemChanged, this, [this]() { updateUi(); });
    root->addWidget(instrumentBox, 1);

    auto *buttons = new QHBoxLayout();
    _start = new QPushButton(tr("Transcribe"), content);
    _start->setDefault(true);
    connect(_start, &QPushButton::clicked, this, &TranscribeWidget::start);
    _cancel = new QPushButton(tr("Cancel"), content);
    connect(_cancel, &QPushButton::clicked, this, []() { TranscribeService::instance()->cancel(); });
    _open = new QPushButton(tr("Open Again"), content);
    _open->setToolTip(tr("Opens the last transcription as a new tab once more"));
    connect(_open, &QPushButton::clicked, this, &TranscribeWidget::openResult);
    _selectUnsure = new QPushButton(tr("Select Unsure"), content);
    _selectUnsure->setToolTip(tr("Selects the notes of the transcription that not every reading heard (the "
                                 "quieter ones) - to listen to them, check them in the velocity lane, or ask "
                                 "MidiPilot about \"the selected notes\". Needs several readings and \"Unsure "
                                 "notes quieter\"."));
    connect(_selectUnsure, &QPushButton::clicked, this, [this]() { selectUnsure(); });
    _checkRecording = new QPushButton(tr("Check..."), content);
    _checkRecording->setToolTip(tr("Checks the transcription (or, when its tab is closed, the document in front) "
                                   "against the recording: the notes no reading has and the notes several readings "
                                   "heard that are missing - and removes or adds them on request, one undo step. "
                                   "Needs no AI provider."));
    connect(_checkRecording, &QPushButton::clicked, this, [this]() {
        if (!_mainWindow) return;
        MidiFile *result = static_cast<MidiFile *>(TranscribeService::instance()->resultDocument());
        _mainWindow->checkAgainstRecording(result && _mainWindow->isDocumentOpen(result) ? result : nullptr);
    });
    buttons->addWidget(_start, 1);
    buttons->addWidget(_cancel);
    buttons->addWidget(_selectUnsure);
    buttons->addWidget(_checkRecording);
    buttons->addWidget(_open);
    root->addLayout(buttons);

    _progress = new QProgressBar(content);
    _progress->setRange(0, 100);
    _progress->setTextVisible(false);
    _progress->setMaximumHeight(8);
    root->addWidget(_progress);
    _status = new QLabel(content);
    _status->setTextFormat(Qt::RichText);  // setStatus() always passes escaped HTML
    _status->setWordWrap(true);
    _status->setTextInteractionFlags(Qt::TextSelectableByMouse);
    root->addWidget(_status);

    auto *terms = new QLabel(tr("MuScriptor's weights are free for non-commercial use (CC BY-NC 4.0, Mirelo and "
                                "Kyutai). Transcribe only recordings you have the rights to. The model hears "
                                "no dynamics: the velocities say nothing about how loud a note was played."),
                             content);
    terms->setWordWrap(true);
    terms->setEnabled(false);
    root->addWidget(terms);
    root->addStretch(0);

    rebuildModels();
}

void TranscribeWidget::rebuildModels() {
    const QString wanted = _model->count() > 0 ? _model->currentData().toString()
                                               : AppPaths::settings()->value(settingsKey("model")).toString();
    _model->blockSignals(true);
    _model->clear();
    for (const NativeModels::Model &m : NativeModels::transcribers()) _model->addItem(NativeModels::shownName(m.name), m.name);
    const int at = _model->findData(wanted);
    // A list with a placeholder text selects nothing on its own: without the saved
    // model (a first start with models already there, a model that was removed) the
    // first one is the choice - an empty choice made every job fail as "no model".
    _model->setCurrentIndex(at >= 0 ? at : (_model->count() > 0 ? 0 : -1));
    _model->blockSignals(false);
    if (_start) updateUi();
}

void TranscribeWidget::loadSettings() {
    auto s = AppPaths::settings();
    _bpm->setValue(s->value(settingsKey("bpm"), 120.0).toDouble());
    _fixed->setChecked(s->value(settingsKey("tempo")).toString() == QLatin1String("fixed"));
    _tempoMode->setCurrentIndex(qMax(0, _tempoMode->findData(s->value(settingsKey("tempo_map"), -1).toInt())));
    _snap->setValue(s->value(settingsKey("snap"), 0).toInt());
    _meter->setCurrentIndex(qMax(0, _meter->findData(s->value(settingsKey("beats_per_bar"), 0).toInt())));
    const QStringList checked = s->value(settingsKey("instruments")).toStringList();
    for (int i = 0; i < _instruments->count(); ++i) {
        QListWidgetItem *item = _instruments->item(i);
        item->setCheckState(checked.contains(item->data(Qt::UserRole).toString()) ? Qt::Checked : Qt::Unchecked);
    }
    _only->setChecked(s->value(settingsKey("only_listed"), false).toBool());
    _readings->setValue(qBound(1, s->value(settingsKey("readings"), 1).toInt(), TranscribeService::kMaxReadings));
    _agreement->setCurrentIndex(qMax(0, _agreement->findData(s->value(settingsKey("agreement"), 0).toInt())));
    _markUnsure->setChecked(s->value(settingsKey("mark_unsure"), true).toBool());
    _scout->setChecked(s->value(settingsKey("find_instruments"), true).toBool());
}

void TranscribeWidget::showRequest(const TranscribeService::Request &request) {
    _file->setText(QDir::toNativeSeparators(request.audioPath));
    if (!request.model.isEmpty()) {
        const int m = _model->findData(request.model);
        // (blocked: a change of the combo is saved as the tab's model at once)
        const QSignalBlocker block(_model);
        if (m >= 0) _model->setCurrentIndex(m);
    }
    const bool fixed = request.tempo == TranscribeService::Request::Tempo::Fixed;
    (fixed ? _fixed : _detect)->setChecked(true);
    _bpm->setValue(request.bpm);
    _tempoMode->setCurrentIndex(qMax(0, _tempoMode->findData(request.tempoMap)));
    _snap->setValue(request.quantize ? qRound(request.quantizeStrength * 100.0) : 0);
    _meter->setCurrentIndex(qMax(0, _meter->findData(request.beatsPerBar)));
    _beatScale->setCurrentIndex(qMax(0, _beatScale->findData(request.beatScale)));
    _barShift->setCurrentIndex(qMax(0, _barShift->findData(request.barShift)));
    _readings->setValue(request.readings);
    _agreement->setCurrentIndex(qMax(0, _agreement->findData(request.agreement)));
    _markUnsure->setChecked(request.markUnsure);
    _scout->setChecked(request.findInstruments);
    const bool only = !request.instruments.isEmpty();
    (only ? _only : _auto)->setChecked(true);
    if (only) {
        for (int i = 0; i < _instruments->count(); ++i) {
            QListWidgetItem *item = _instruments->item(i);
            item->setCheckState(request.instruments.contains(item->data(Qt::UserRole).toString()) ? Qt::Checked
                                                                                                    : Qt::Unchecked);
        }
    }
}

void TranscribeWidget::saveSettings() {
    auto s = AppPaths::settings();
    s->setValue(settingsKey("bpm"), _bpm->value());
    s->setValue(settingsKey("tempo"), _fixed->isChecked() ? QStringLiteral("fixed") : QStringLiteral("detect"));
    s->setValue(settingsKey("tempo_map"), _tempoMode->currentData().toInt());
    s->setValue(settingsKey("snap"), _snap->intValue());
    s->setValue(settingsKey("beats_per_bar"), _meter->currentData().toInt());
    // not the beat at half or twice the tempo and not the moved bar lines: they correct
    // what the tracker heard in one recording and would silently bend the next one
    s->setValue(settingsKey("instruments"), checkedInstruments());
    s->setValue(settingsKey("only_listed"), _only->isChecked());
    s->setValue(settingsKey("readings"), _readings->intValue());
    s->setValue(settingsKey("agreement"), _agreement->currentData().toInt());
    s->setValue(settingsKey("mark_unsure"), _markUnsure->isChecked());
    s->setValue(settingsKey("find_instruments"), _scout->isChecked());
    if (_model->count() > 0) s->setValue(settingsKey("model"), _model->currentData().toString());
}

QStringList TranscribeWidget::checkedInstruments() const {
    QStringList ids;
    for (int i = 0; i < _instruments->count(); ++i)
        if (_instruments->item(i)->checkState() == Qt::Checked) ids << _instruments->item(i)->data(Qt::UserRole).toString();
    return ids;
}

void TranscribeWidget::useFoundInstruments() {
    const QStringList ids = TranscribeService::foundInstruments(TranscribeService::instance()->lastResult());
    if (ids.isEmpty()) return;
    QStringList labels;
    {
        const QSignalBlocker block(_instruments);
        for (int i = 0; i < _instruments->count(); ++i) {
            QListWidgetItem *item = _instruments->item(i);
            const bool on = ids.contains(item->data(Qt::UserRole).toString());
            item->setCheckState(on ? Qt::Checked : Qt::Unchecked);
            if (on) labels << item->text();
        }
    }
    _only->setChecked(true);
    updateUi();
    setStatus(tr("Checked under \"Only these\": %1. Add the instruments that play but are missing - the model "
                 "often hears wind and string melodies as organ - and transcribe again.")
                  .arg(labels.join(QStringLiteral(", "))));
}

void TranscribeWidget::updateUi() {
    const bool busy = TranscribeService::instance()->isBusy();
    const bool runnable = NativeRuntime::built();
    const bool hasModel = _model->count() > 0;
    const bool listOk = !_only->isChecked() || !checkedInstruments().isEmpty();
    _noModel->setVisible(!hasModel && runnable);
    if (_models) {
        _models->setEnabled(runnable);
        if (!runnable) _models->setToolTip(tr("This build of the editor cannot run models on this PC."));
    }
    _instruments->setEnabled(_only->isChecked() && !busy);
    _useFound->setEnabled(!busy && !TranscribeService::foundInstruments(TranscribeService::instance()->lastResult()).isEmpty());
    _auto->setEnabled(!busy);
    _only->setEnabled(!busy);
    _file->setEnabled(!busy);
    _model->setEnabled(!busy && hasModel);
    const bool beatTracker = !NativeModels::beatTrackerFolder().isEmpty();
    _noBeatTracker->setVisible(!beatTracker && _detect->isChecked() && runnable);
    _detect->setEnabled(!busy);
    _fixed->setEnabled(!busy);
    _tempoMode->setEnabled(!busy && _detect->isChecked() && beatTracker);
    _snap->setEnabled(!busy && _detect->isChecked() && beatTracker);
    _meter->setEnabled(!busy && _detect->isChecked() && beatTracker);
    _beatScale->setEnabled(!busy && _detect->isChecked() && beatTracker);
    _barShift->setEnabled(!busy && _detect->isChecked() && beatTracker);
    _bpm->setEnabled(!busy);
    _readings->setEnabled(!busy);
    _scout->setEnabled(!busy && _readings->intValue() > 1 && _auto->isChecked());
    // the readings the notes come from: of two with a scout, the limited one alone
    const int readings = _readings->intValue() == 2 && _scout->isEnabled() && _scout->isChecked() ? 1 : _readings->intValue();
    _agreement->setEnabled(!busy && readings > 1);
    _markUnsure->setEnabled(!busy && readings > 1);
    // only the choices the number of readings allows
    if (auto *model = qobject_cast<QStandardItemModel *>(_agreement->model())) {
        for (int i = 1; i < _agreement->count(); ++i)
            if (QStandardItem *item = model->item(i)) item->setEnabled(_agreement->itemData(i).toInt() <= readings);
    }
    if (_agreement->currentData().toInt() > readings) _agreement->setCurrentIndex(0);
    _bpm->setToolTip((_detect->isChecked() ? tr("Used only when no beat can be found.")
                                           : tr("The tempo the notes are written at: with the song's real tempo they "
                                                "sit near the grid."))
                     + QLatin1Char('\n') + KnobWidget::usageHint());
    _start->setEnabled(runnable && !busy && hasModel && listOk && !_file->text().trimmed().isEmpty());
    _start->setToolTip(!runnable ? tr("This build of the editor cannot run models on this PC.")
                       : !listOk ? tr("Check at least one instrument, or let the model decide")
                                 : QString());
    _cancel->setEnabled(busy);
    _open->setEnabled(!busy && !TranscribeService::instance()->lastResult().midi.isEmpty());
    _selectUnsure->setEnabled(!busy && TranscribeService::unsureNotes(TranscribeService::instance()->lastResult()) > 0
                              && TranscribeService::instance()->resultDocument());
    // something to check, and readings to check it against or a model to make them
    _checkRecording->setEnabled(!busy && _mainWindow && _mainWindow->getFile()
                                && (!TranscribeService::instance()->evidence().readings.isEmpty()
                                    || (runnable && hasModel)));
}

void TranscribeWidget::setStatus(const QString &text, bool error) {
    const QString html = text.toHtmlEscaped().replace(QLatin1Char('\n'), QStringLiteral("<br>"));
    _status->setText(error ? QStringLiteral("<b>%1</b>").arg(html) : html);
}

void TranscribeWidget::setAudioFile(const QString &path) {
    // A recording that was dropped (here or on the editor window): one in a format this
    // installation has no decoder for is not taken, and the reason names the formats
    // that work. (Browse... and a typed path stay free to try any file.)
    const QString reason = TranscribeService::unreadableReason(path).display();
    if (!reason.isEmpty()) {
        setStatus(reason, true);
        return;
    }
    _file->setText(QDir::toNativeSeparators(path));
    // a recording, and nothing to transcribe it with yet
    QTimer::singleShot(0, this, [this]() { offerSetup(true); });
}

void TranscribeWidget::browse() {
    auto s = AppPaths::settings();
    const QString dir = s->value(settingsKey("last_dir")).toString();
    const QString path = QFileDialog::getOpenFileName(this, tr("Choose a Recording"), dir, TranscribeService::fileFilter());
    if (path.isEmpty()) return;
    s->setValue(settingsKey("last_dir"), QFileInfo(path).absolutePath());
    // chosen by hand - under "All files" too: the decoder gets to try it
    _file->setText(QDir::toNativeSeparators(path));
}

void TranscribeWidget::start() {
    // A transcription ends in a new tab; a live collaboration session keeps
    // the editor on one document. Said now rather than after minutes of work.
    const UiText refusal = GeneratorService::instance()->liveSessionRefusal();
    if (!refusal.isEmpty()) {
        setStatus(refusal.display(), true);
        return;
    }
    saveSettings();
    TranscribeService::Request request;
    request.audioPath = QDir::fromNativeSeparators(_file->text().trimmed());
    request.model = _model->currentData().toString();
    if (_only->isChecked()) request.instruments = checkedInstruments();
    request.bpm = _bpm->value();
    request.tempo = _fixed->isChecked() ? TranscribeService::Request::Tempo::Fixed
                                        : TranscribeService::Request::Tempo::Detect;
    request.tempoMap = _tempoMode->currentData().toInt();
    request.quantize = _snap->intValue() > 0;
    request.quantizeStrength = _snap->value() / 100.0;
    // only a time signature the tab offers: the combo keeps its value while it is off
    // (one tempo, or no beat tracker), and that one must not bend the file unseen
    request.beatsPerBar = _meter->isEnabled() ? _meter->currentData().toInt() : 0;
    request.beatScale = _beatScale->currentData().toDouble();
    request.barShift = _barShift->currentData().toInt();
    request.readings = _readings->intValue();
    request.agreement = _agreement->currentData().toInt();
    request.markUnsure = _markUnsure->isChecked();
    request.findInstruments = _scout->isChecked();
    UiText error;
    if (!TranscribeService::instance()->start(request, &error)) setStatus(error.display(), true);
    updateUi();
}

void TranscribeWidget::onFinished() {
    const TranscribeService::Result &r = TranscribeService::instance()->lastResult();
    QStringList names;
    for (const TranscribeMidi::Track &t : r.tracks) names << tr("%1 (%2)").arg(t.name, QString::number(t.notes));
    QString text = tr("%n note(s) on %1 in %2 s (%3 s of audio, %4): %5", nullptr, int(r.notes))
                       .arg(tr("%n track(s)", "%n note(s) on %1 in %2 s", int(r.tracks.size())))
                       .arg(r.elapsedSeconds, 0, 'f', 0)
                       .arg(r.audioSeconds, 0, 'f', 0)
                       .arg(r.gpu ? tr("graphics card") : tr("processor"))
                       .arg(names.join(QStringLiteral(", ")));
    if (r.tempoDetected) {
        const QString meter =
            r.beatsPerBar <= 0 ? tr("no clear time signature (give one under \"Time signature\" if the bars matter)")
            : r.meterSure      ? tr("%1/4").arg(r.beatsPerBar)
                               : tr("%1/4 (likely: %2 % of the bars agree - set it by hand if it is wrong)")
                                     .arg(r.beatsPerBar).arg(int(r.meterAgreement * 100.0 + 0.5));
        text += QLatin1Char('\n')
                + (r.steady ? tr("%1 BPM, %2.").arg(r.bpm, 0, 'f', 1).arg(meter)
                            : tr("%1 BPM on average, %2; the tempo follows the performance (%n change(s)).", nullptr,
                                int(r.tempoChanges))
                                  .arg(r.bpm, 0, 'f', 1).arg(meter));
        if (r.request.beatScale == 0.5)
            text += QLatin1Char(' ') + tr("Every other tracked beat is counted as a beat (half as fast).");
        else if (r.request.beatScale == 2.0)
            text += QLatin1Char(' ') + tr("A beat is counted between every two tracked beats (twice as fast).");
        if (r.barOffset > 0.0005)
            text += QLatin1Char(' ')
                    + (r.beatsPerBar > 0 ? tr("The music starts %1 s later than in the recording, so bar lines fall "
                                              "on the downbeats.")
                                         : tr("The music starts %1 s later than in the recording, so beat lines "
                                              "fall on the beats."))
                          .arg(r.barOffset, 0, 'f', 2);
        if (r.beatsPerBar > 0 && r.request.barShift > 0)
            text += QLatin1Char(' ') + tr("The bar lines are set %n beat(s) later than the tracked downbeats.", nullptr,
                                          r.request.barShift);
        else if (r.beatsPerBar > 0 && r.request.barShift < 0)
            text += QLatin1Char(' ') + tr("The bar lines are set %n beat(s) earlier than the tracked downbeats.", nullptr,
                                          -r.request.barShift);
        // every bar the grid gave another length, so that it does not come as a surprise in the score
        if (!r.barShifts.empty()) text += QLatin1Char('\n') + TranscribeService::barShiftSummary(r.barShifts);
        if (r.quantized)
            text += QLatin1Char(' ') + tr("Snapped %1 % of the way to 1/%2 of a beat.")
                                           .arg(int(r.request.quantizeStrength * 100.0 + 0.5)).arg(r.subdivision);
        else if (r.request.quantize) text += QLatin1Char(' ') + tr("Not snapped: the notes sit on no clear subdivision.");
        if (r.notesMergedBySnap > 0)
            text += QLatin1Char(' ') + tr("Snapping put %n note(s) onto the next one of the same key: they are one "
                                          "note in the file.", nullptr, r.notesMergedBySnap);
    } else if (!r.tempoNote.isEmpty()) {
        text += QLatin1Char('\n') + r.tempoNote.display();
        if (r.request.tempo == TranscribeService::Request::Tempo::Detect && r.request.beatsPerBar > 0)
            text += QLatin1Char(' ') + tr("The bars are %1/4, as asked.").arg(r.beatsPerBar);
    }
    // more instruments than channels: the ones with the fewest notes share a track
    for (const TranscribeMidi::Track &t : r.tracks) {
        if (t.programs.size() < 2) continue;
        QStringList shared;
        for (int program : t.programs) {
            const QString id = MuScriptorTokens::instrumentIdForProgram(program, false);
            shared << (id.isEmpty() ? tr("program %1").arg(program) : MuScriptorTokens::instrumentDisplay(id));
        }
        text += QLatin1Char('\n') + tr("More instruments than MIDI channels: %1 share the track \"%2\", which plays "
                                       "them all with one sound.").arg(shared.join(QStringLiteral(", ")), t.name);
    }
    if (!r.instrumentsFound.isEmpty()) {
        QStringList labels;
        for (const QString &id : r.instrumentsFound) labels << MuScriptorTokens::instrumentDisplay(id);
        text += QLatin1Char('\n')
                + tr("The first reading found %1; the other %n reading(s) were limited to them.", nullptr, r.readings - 1)
                      .arg(labels.join(QStringLiteral(", ")));
    }
    if (!TranscribeService::foundInstruments(r).isEmpty())
        text += QLatin1Char('\n') + tr("\"Use Found Instruments\" checks them under \"Only these\" - add what is "
                                        "missing and transcribe again for a more accurate result.");
    if (r.mergedReadings > 1) {
        QStringList shares;
        for (int v = r.mergedReadings; v >= 1; --v) {
            const int n = r.notesByVotes.value(v - 1);
            if (n > 0) shares << (v == r.mergedReadings ? tr("%1 in all %2").arg(n).arg(v) : tr("%1 in %2").arg(n).arg(v));
        }
        text += QLatin1Char('\n')
                + (r.drumAgreement == r.agreement
                       ? tr("%n reading(s) merged, kept what at least %1 of them heard: %2.", nullptr, int(r.mergedReadings))
                             .arg(r.agreement).arg(shares.join(QStringLiteral(", ")))
                       : tr("%n reading(s) merged, kept what at least %1 of them heard (drum hits: %2): %3.", nullptr,
                            int(r.mergedReadings))
                             .arg(r.agreement).arg(r.drumAgreement).arg(shares.join(QStringLiteral(", "))));
        const int unsure = TranscribeService::unsureNotes(r);
        if (unsure > 0)
            text += QLatin1Char(' ') + tr("The %n note(s) not every reading had are quieter - \"Select Unsure\" picks "
                                          "them out.", nullptr, unsure);
    }
    if (r.unfinishedChunks > 0)
        text += QLatin1Char('\n') + tr("%n passage(s) were too dense for the model to finish.", nullptr, r.unfinishedChunks);
    if (r.invalidChunks > 0)
        text += QLatin1Char('\n') + tr("%n passage(s) gave the model no usable numbers and have no notes - the audio "
                                       "file may be damaged there.", nullptr, r.invalidChunks);
    if (!r.deviceNote.isEmpty()) text += QLatin1Char('\n') + r.deviceNote.display();
    // everything on the piano although the model was free to choose: the list helps
    if (r.request.instruments.isEmpty() && r.tracks.size() == 1 && !r.tracks.first().drums && r.tracks.first().program == 0)
        text += QLatin1Char('\n') + tr("Everything came out as piano. If other instruments play, check them under "
                                       "\"Only these\" and transcribe again.");
    setStatus(text);
    updateUi();
    // a job a tool started (MidiPilot, an MCP client) is opened - or not - by that tool
    if (r.request.source.isEmpty()) openResult();
}

void TranscribeWidget::openResult() {
    const TranscribeService::Result &r = TranscribeService::instance()->lastResult();
    if (r.midi.isEmpty() || !_mainWindow) return;
    UiText refused;
    MidiFile *document = _mainWindow->openGeneratedDocument(r.midi, r.title, &refused, r.request.model);
    if (!document) {
        QString error = refused.display();
        // Refused for a live collaboration session that began while the
        // recording was transcribed: the result is kept.
        if (!GeneratorService::instance()->liveSessionRefusal().isEmpty()) {
            error += QLatin1Char('\n') + tr("The transcription is kept: \"Open Again\" opens it after the session.");
        }
        setStatus(error, true);
        return;
    }
    TranscribeService::instance()->setResultDocument(document);
    updateUi();
}

QString TranscribeWidget::selectUnsure() {
    const TranscribeService::Result &r = TranscribeService::instance()->lastResult();
    MidiFile *file = static_cast<MidiFile *>(TranscribeService::instance()->resultDocument());
    if (!file || !_mainWindow || !_mainWindow->isDocumentOpen(file)) {
        const QString closed = tr("The transcription's tab was closed - \"Open Again\" opens it once more.");
        setStatus(closed, true);
        updateUi();
        return closed;
    }
    // its tab in front: the selection is the active document's - activated only when it
    // is not in front already (activating again rebinds every panel for nothing)
    if (_mainWindow->getFile() != file) {
        const int index = _mainWindow->documentListIndexOf(file);
        if (index < 0 || !_mainWindow->activateDocumentByListIndex(index))
            return tr("The transcription's tab could not be brought to the front.");
    }
    TranscribeMidi::Options written;
    written.readings = r.mergedReadings;
    const int full = TranscribeMidi::velocityFor(r.mergedReadings, written);   // what every reading had
    // the unsure notes the editor can select: one on a hidden channel or track is skipped
    // by the selection (and said so), so it is not counted as selected
    QList<MidiEvent *> unsure;
    int hidden = 0;
    for (int channel = 0; channel < 16; ++channel) {
        const QMultiMap<int, MidiEvent *> *events = file->channel(channel)->eventMap();
        for (auto it = events->constBegin(); it != events->constEnd(); ++it) {
            NoteOnEvent *note = dynamic_cast<NoteOnEvent *>(it.value());
            if (!note || note->velocity() >= full) continue;
            if (!ChannelVisibilityManager::instance().isChannelVisible(note->channel())
                || (note->track() && note->track()->hidden())) {
                ++hidden;
                continue;
            }
            unsure << note;
        }
    }
    if (unsure.isEmpty()) {
        // nothing to select: no undo step either (a new one would drop the redo history
        // and mark the document changed for nothing)
        const QString none = hidden > 0 ? tr("The %n unsure note(s) are on hidden channels or tracks - show them to "
                                             "select them.", nullptr, hidden)
                                        : tr("No note of the transcription is below full velocity (%1) any more.")
                                              .arg(full);
        setStatus(none);
        return none;
    }
    file->protocol()->startNewAction(UiText::translate("TranscribeWidget", "Select unsure notes"));
    EventTool::batchSelectEvents(unsure);
    file->protocol()->endAction();
    QString text = tr("%n unsure note(s) selected (velocity below %1) - play them, look at them in the velocity "
                      "lane, or ask MidiPilot about \"the selected notes\".", nullptr, int(unsure.size())).arg(full);
    if (hidden > 0) text += QLatin1Char(' ') + tr("%n more on hidden channels or tracks were left out.", nullptr, hidden);
    setStatus(text);
    return text;
}

bool TranscribeWidget::eventFilter(QObject *watched, QEvent *event) {
    if (watched == _file && event->type() == QEvent::ToolTip && _file->toolTip().isEmpty()) {
        // The formats this installation has decoders for, not a fixed list - asked when
        // the tip is first wanted: the question loads Qt Multimedia's backend, which
        // neither the editor's start nor the first look at the tab should wait for.
        // (The event goes on: the tip shows on this very hover.)
        _file->setToolTip(tr("%1 - up to %n minute(s)", nullptr, TranscribeService::kMaxMinutes)
                              .arg(TranscribeService::readableEndings().join(QStringLiteral(", "))));
    }
    return QWidget::eventFilter(watched, event);
}

void TranscribeWidget::showEvent(QShowEvent *event) {
    QWidget::showEvent(event);
    // (the file field's tool tip is not filled here: eventFilter())
    // what the check found the first time; looked for again after "Models..."
    // and by "Check again" in the Settings - not on every visit of the tab
    updateDeviceInfo();
    // the buttons that depend on the open document: the tab was built before the first
    // one was loaded, and nothing here hears a document open or close
    updateUi();
    // A look at the tab without a model: the set-up is offered - once in all,
    // and only when nothing else asks something right now (it is tried again
    // with the next look otherwise).
    QTimer::singleShot(400, this, [this]() { offerSetup(true); });
}

void TranscribeWidget::offerSetup(bool automatic) {
    if (_setupAsking || !NativeRuntime::built() || !NativeModels::transcribers().isEmpty()
            || TranscribeService::instance()->isBusy()) {
        return;
    }
    if (automatic) {
        // not behind the user's back: the tab is in view and no other window asks something
        if (!isVisible() || !window()->isActiveWindow() || QApplication::activeModalWidget()) return;
        auto s = AppPaths::settings();
        if (s->value(settingsKey("setup_offered"), false).toBool()) return;
        s->setValue(settingsKey("setup_offered"), true);   // once, whatever the answer
    }
    // medium is the model to start with; small is offered for a PC that is too slow for it
    QStringList ids{QStringLiteral("muscriptor-medium"), QStringLiteral("beat-this")};
    const QStringList lightIds{QStringLiteral("muscriptor-small"), QStringLiteral("beat-this")};
    if (NativeModelsDialog::setupSteps(ids).isEmpty()) return;
    _setupAsking = true;
    const QPointer<TranscribeWidget> self(this);
    struct Done {
        QPointer<TranscribeWidget> widget;
        ~Done() { if (widget) widget->_setupAsking = false; }
    } done{self};
    QMessageBox box(this);
    box.setIcon(QMessageBox::Question);
    box.setWindowTitle(tr("Set up Transcribe"));
    box.setTextFormat(Qt::RichText);
    box.setText(tr("<b>Transcribe turns a recording into MIDI - with a model that runs on this PC.</b>"));
    auto *light = new QCheckBox(tr("Take the smaller model instead (MuScriptor small) - for an older PC"), &box);
    light->setToolTip(tr("A third of the size and clearly faster, a little less accurate. The larger one can be "
                         "added later with \"Models...\"."));
    box.setCheckBox(light);
    const auto describe = [&box, light, &ids, &lightIds]() {
        int megabytes = 0;
        QString list;
        for (const QString &step : NativeModelsDialog::setupSteps(light->isChecked() ? lightIds : ids, &megabytes)) {
            list += QStringLiteral("<li>%1</li>").arg(step.toHtmlEscaped());
        }
        box.setInformativeText(
            tr("The editor can set it up for you now:<ul>%1</ul>About %2 MB, downloaded once from Hugging Face. "
               "After that, transcribing needs no connection and no recording leaves this PC. Other models can be "
               "added or removed at any time with \"Models...\".<br><br><a href=\"%3\">More information</a>")
                .arg(list, QString::number(megabytes), QStringLiteral("https://midieditor-ai.de/transcribe.html")));
    };
    describe();
    connect(light, &QCheckBox::toggled, &box, describe);
    QPushButton *go = box.addButton(tr("Download"), QMessageBox::AcceptRole);
    box.addButton(tr("Not now"), QMessageBox::RejectRole);
    box.setDefaultButton(go);
    box.exec();
    if (!self || box.clickedButton() != go) return;
    if (light->isChecked()) ids = lightIds;

    NativeModelsDialog dialog(this, NativeModelsDialog::Purpose::Transcribe);
    if (dialog.startSetup(ids, tr("Setting up Transcribe"))) dialog.exec();
    if (!self) return;
    if (dialog.chooseInstalled(_model, {NativeModels::Family::MuScriptor})) updateUi();
    MidiModelsSettings::recheckDevice();
    if (!NativeModels::transcribers().isEmpty()) {
        setStatus(tr("Transcribe is ready: choose a recording - or drop one here - and press Transcribe."), false);
    }
}

void TranscribeWidget::updateDeviceInfo() {
    // Only while visible: the device's name can run the graphics card check,
    // which loads the CUDA runtime - showEvent() asks again.
    if (!_deviceInfo || !isVisible()) {
        return;
    }
    _deviceInfo->setText(tr("Runs on the %1. <a href=\"settings\">Settings...</a>")
                             .arg(MidiModelsSettings::deviceName().toHtmlEscaped()));
    _deviceInfo->setToolTip(MidiModelsSettings::deviceToolTip());
}

void TranscribeWidget::dragEnterEvent(QDragEnterEvent *event) {
    // Any file is taken here, so that one this tab cannot use is answered on the
    // card - it no longer travels on to the editor window, which tried to open it.
    QString path = firstAudioFile(event->mimeData());
    if (path.isEmpty()) path = firstLocalFile(event->mimeData());
    if (path.isEmpty()) return;
    event->acceptProposedAction();
    showDropOverlay(path);
}

void TranscribeWidget::dragLeaveEvent(QDragLeaveEvent *event) {
    hideDropOverlay();
    QWidget::dragLeaveEvent(event);
}

void TranscribeWidget::dropEvent(QDropEvent *event) {
    hideDropOverlay();
    QString path = firstAudioFile(event->mimeData());
    if (path.isEmpty()) {
        // not a recording: said in the status line, nothing else happens
        path = firstLocalFile(event->mimeData());
        if (path.isEmpty()) return;
        event->acceptProposedAction();
        setStatus(tr("%1 is not a recording - Transcribe takes audio files (%2).")
                      .arg(QFileInfo(path).fileName(), TranscribeService::readableEndings().join(QStringLiteral(", "))),
                  true);
        return;
    }
    setAudioFile(path);
    event->acceptProposedAction();
}

void TranscribeWidget::resizeEvent(QResizeEvent *event) {
    QWidget::resizeEvent(event);
    if (_dropOverlay && _dropOverlay->isVisible()) _dropOverlay->setGeometry(rect());
}

void TranscribeWidget::showDropOverlay(const QString &path) {
    if (!_dropOverlay) _dropOverlay = new DropOverlay(this);
    DropOverlay *overlay = _dropOverlay;
    // the tab as it is, before the overlay covers it
    const QPixmap snapshot = overlay->isVisible() ? QPixmap() : grab();
    const QString reason = TranscribeService::unreadableReason(path).display();
    const QString name = QFileInfo(path).fileName();
    if (!reason.isEmpty()) {
        const QString title = TranscribeService::isAudioFile(path) ? tr("This recording cannot be read")
                                                                   : tr("Not a recording");
        overlay->present(rect(), snapshot, title, name + QStringLiteral("\n\n") + reason, false);
        return;
    }
    QString detail = name;
    detail += QStringLiteral("\n\n");
    detail += TranscribeService::instance()->isBusy()
                  ? tr("A transcription is running - this recording is set for the next one.")
                  : tr("Release to set it as the recording, then click Transcribe.");
    overlay->present(rect(), snapshot, tr("Drop the recording here"), detail, true);
}

void TranscribeWidget::hideDropOverlay() {
    if (_dropOverlay) _dropOverlay->hide();
}
