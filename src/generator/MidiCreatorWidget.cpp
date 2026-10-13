#include "MidiCreatorWidget.h"

#include "GeneratedSplice.h"
#include "GradioClient.h"

#include "../AppPaths.h"
#include "../gui/MainWindow.h"
#include "../midi/MidiChannel.h"
#include "../midi/MidiFile.h"
#include "../midi/TrackImport.h"
#include "../MidiEvent/NoteOnEvent.h"
#include "../MidiEvent/OffEvent.h"
#include "../tool/Selection.h"

#include <QButtonGroup>
#include <QComboBox>
#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QDoubleSpinBox>
#include <QFile>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QProgressBar>
#include <QPushButton>
#include <QRadioButton>
#include <QScrollArea>
#include <QSettings>
#include <QShowEvent>
#include <QSpinBox>
#include <QToolButton>
#include <QVBoxLayout>

namespace {

constexpr int kMaxInstruments = 15;
constexpr int kPromptEventBudget = 480; // below the Space's 512 for tokenizer slack

QString settingsKey(const char *name) {
    return QStringLiteral("Generator/") + QLatin1String(name);
}

// Writes \a bytes to a temp .mid and loads it. A failed MidiFile is NOT
// deleted (a load that failed early leaves its channels uninitialised, see
// MainWindow::aiOpenDocument).
MidiFile *loadMidi(const QByteArray &bytes, QString *error) {
    const QString path = QDir::temp().filePath(
        QStringLiteral("midieditor_midicreator_%1.mid").arg(QDateTime::currentMSecsSinceEpoch()));
    QFile f(path);
    if (!f.open(QIODevice::WriteOnly) || f.write(bytes) != bytes.size()) {
        *error = QCoreApplication::translate("MidiCreatorWidget", "Could not write a temporary file.");
        return nullptr;
    }
    f.close();
    bool ok = false;
    MidiFile *mf = new MidiFile(path, &ok);
    QFile::remove(path);
    if (!ok) {
        *error = QCoreApplication::translate("MidiCreatorWidget", "The variant is not a readable MIDI file.");
        return nullptr;
    }
    return mf;
}

} // namespace

MidiCreatorWidget::MidiCreatorWidget(MainWindow *mainWindow, QWidget *parent)
    : QWidget(parent), _mainWindow(mainWindow), _backend(new MidiComposerBackend(this)) {
    buildUi();
    loadSettings();
    applyConnection();
    updateModeUi();
    setBusy(false);

    connect(_backend, &MidiComposerBackend::statusChanged, this,
            [this](const QString &text) { setStatus(text); });
    connect(_backend, &MidiComposerBackend::progressChanged, this, [this](int percent) {
        if (percent < 0) {
            _progress->setRange(0, 0);
        } else {
            _progress->setRange(0, 100);
            _progress->setValue(percent);
        }
    });
    connect(_backend, &MidiComposerBackend::finished, this, &MidiCreatorWidget::onFinished);
    connect(_backend, &MidiComposerBackend::failed, this, &MidiCreatorWidget::onFailed);
}

MidiCreatorWidget::~MidiCreatorWidget() {
    _backend->cancel();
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

    auto *intro = new QLabel(tr("<b>Experimental.</b> Generates MIDI with the midi-composer "
                                "model (Hugging Face Space). Every run returns 8 variants."),
                             content);
    intro->setWordWrap(true);
    root->addWidget(intro);

    auto *spaceRow = new QHBoxLayout();
    _spaceStatus = new QLabel(tr("Space: not checked"), content);
    _spaceStatus->setWordWrap(true);
    auto *checkButton = new QPushButton(tr("Check"), content);
    checkButton->setToolTip(tr("Check whether the Space is running and read its models"));
    connect(checkButton, &QPushButton::clicked, this, &MidiCreatorWidget::checkSpace);
    spaceRow->addWidget(_spaceStatus, 1);
    spaceRow->addWidget(checkButton);
    root->addLayout(spaceRow);

    auto *modelForm = new QFormLayout();
    _model = new QComboBox(content);
    _model->addItem(tr("(Space default)"), QString());
    _model->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    _model->setMinimumContentsLength(12);
    modelForm->addRow(tr("Model:"), _model);
    root->addLayout(modelForm);

    auto *modeRow = new QHBoxLayout();
    _modeContinue = new QRadioButton(tr("Continue"), content);
    _modeCompose = new QRadioButton(tr("Compose new"), content);
    auto *modeGroup = new QButtonGroup(this);
    modeGroup->addButton(_modeContinue);
    modeGroup->addButton(_modeCompose);
    _modeContinue->setChecked(true);
    modeRow->addWidget(_modeContinue);
    modeRow->addWidget(_modeCompose);
    modeRow->addStretch();
    root->addLayout(modeRow);
    connect(_modeContinue, &QRadioButton::toggled, this, [this]() { updateModeUi(); });

    // ---- Continue ----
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

    // ---- Compose ----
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
    _bpm = new QSpinBox(_composeBox);
    _bpm->setRange(0, 255);
    _bpm->setSpecialValueText(tr("auto"));
    _meter = new QComboBox(_composeBox);
    _key = new QComboBox(_composeBox);
    composeForm->addRow(tr("Drums:"), _drumKit);
    composeForm->addRow(tr("BPM:"), _bpm);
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
    connect(_instruments, &QListWidget::itemChanged, this, [this]() { updateInstrumentCount(); });
    connect(fromDoc, &QPushButton::clicked, this, &MidiCreatorWidget::takeInstrumentsFromDocument);
    connect(clearInstruments, &QPushButton::clicked, this, [this]() {
        for (int i = 0; i < _instruments->count(); ++i) {
            _instruments->item(i)->setCheckState(Qt::Unchecked);
        }
    });

    // ---- Generation ----
    auto *genBox = new QGroupBox(tr("Generation"), content);
    auto *gf = new QFormLayout(genBox);
    _length = new QSpinBox(genBox);
    _length->setRange(16, 1024);
    _length->setSingleStep(64);
    _length->setValue(256);
    _length->setToolTip(tr("Number of MIDI events to generate (more events = longer result "
                           "and more GPU time)"));
    _temperature = new QDoubleSpinBox(genBox);
    _temperature->setRange(0.1, 1.2);
    _temperature->setSingleStep(0.05);
    _temperature->setValue(1.0);
    _topP = new QDoubleSpinBox(genBox);
    _topP->setRange(0.1, 1.0);
    _topP->setSingleStep(0.01);
    _topP->setValue(0.95);
    _topK = new QSpinBox(genBox);
    _topK->setRange(1, 128);
    _topK->setValue(20);
    _seed = new QSpinBox(genBox);
    _seed->setRange(-1, 2147483647);
    _seed->setSpecialValueText(tr("random"));
    _seed->setValue(-1);
    gf->addRow(tr("Length (events):"), _length);
    gf->addRow(tr("Temperature:"), _temperature);
    gf->addRow(tr("Top-p:"), _topP);
    gf->addRow(tr("Top-k:"), _topK);
    gf->addRow(tr("Seed:"), _seed);
    root->addWidget(genBox);

    auto *buttonRow = new QHBoxLayout();
    _generateButton = new QPushButton(tr("Generate"), content);
    _cancelButton = new QPushButton(tr("Cancel"), content);
    _cancelButton->setToolTip(tr("Stops waiting. The Space finishes the run anyway and "
                                 "it still counts against the GPU quota."));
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
    _variantList = new QListWidget(variantBox);
    _variantList->setMinimumHeight(120);
    vl->addWidget(_variantList);
    auto *variantButtons = new QHBoxLayout();
    _openButton = new QPushButton(tr("Open as tab"), variantBox);
    _openButton->setToolTip(tr("Open the variant as a new untitled document (double-click)"));
    _insertButton = new QPushButton(tr("Insert into source"), variantBox);
    _insertButton->setToolTip(tr("Add the variant's new notes to the source document as new "
                                 "tracks - one undo step"));
    variantButtons->addWidget(_openButton);
    variantButtons->addWidget(_insertButton);
    vl->addLayout(variantButtons);
    root->addWidget(variantBox);
    connect(_openButton, &QPushButton::clicked, this, [this]() { openVariant(currentVariant()); });
    connect(_insertButton, &QPushButton::clicked, this, [this]() { insertVariant(currentVariant()); });
    connect(_variantList, &QListWidget::itemDoubleClicked, this,
            [this]() { openVariant(currentVariant()); });
    connect(_variantList, &QListWidget::currentRowChanged, this, [this]() { setBusy(_backend->isRunning()); });

    // ---- Connection ----
    _connectionToggle = new QToolButton(content);
    _connectionToggle->setText(tr("Connection"));
    _connectionToggle->setCheckable(true);
    _connectionToggle->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    _connectionToggle->setArrowType(Qt::RightArrow);
    _connectionToggle->setAutoRaise(true);
    root->addWidget(_connectionToggle);
    _connectionPanel = new QWidget(content);
    auto *cf = new QFormLayout(_connectionPanel);
    cf->setContentsMargins(0, 0, 0, 0);
    auto *urlRow = new QHBoxLayout();
    _url = new QLineEdit(_connectionPanel);
    _url->setPlaceholderText(QString::fromLatin1(MidiComposerBackend::kDefaultUrl));
    auto *resetUrl = new QPushButton(tr("Default"), _connectionPanel);
    urlRow->addWidget(_url, 1);
    urlRow->addWidget(resetUrl);
    cf->addRow(tr("Server URL:"), urlRow);
    _token = new QLineEdit(_connectionPanel);
    _token->setEchoMode(QLineEdit::Password);
    _token->setPlaceholderText(tr("optional, hf_..."));
    _token->setToolTip(tr("A Hugging Face token makes the runs count against your own "
                          "account's GPU quota instead of the small anonymous one. It is "
                          "only sent to Hugging Face hosts."));
    cf->addRow(tr("HF token:"), _token);
    auto *privacy = new QLabel(tr("The prompt material (selection or bars) is sent to this "
                                  "server. Hugging Face Spaces run on shared GPUs with a daily "
                                  "quota; a local Gradio server works too."),
                               _connectionPanel);
    privacy->setWordWrap(true);
    cf->addRow(privacy);
    _connectionPanel->setVisible(false);
    root->addWidget(_connectionPanel);
    root->addStretch();
    connect(_connectionToggle, &QToolButton::toggled, this, [this](bool on) {
        _connectionPanel->setVisible(on);
        _connectionToggle->setArrowType(on ? Qt::DownArrow : Qt::RightArrow);
    });
    connect(resetUrl, &QPushButton::clicked, this, [this]() {
        _url->clear();
        applyConnection();
        saveSettings();
    });
    connect(_url, &QLineEdit::editingFinished, this, [this]() {
        applyConnection();
        saveSettings();
    });
    connect(_token, &QLineEdit::editingFinished, this, [this]() {
        applyConnection();
        saveSettings();
    });
}

void MidiCreatorWidget::loadSettings() {
    auto s = AppPaths::settings();
    _url->setText(s->value(settingsKey("space_url")).toString());
    _token->setText(s->value(settingsKey("hf_token")).toString());
    const bool compose = s->value(settingsKey("mode")).toString() == QLatin1String("compose");
    (compose ? _modeCompose : _modeContinue)->setChecked(true);
    _bars->setValue(s->value(settingsKey("bars"), 8).toInt());
    _length->setValue(s->value(settingsKey("gen_events"), 256).toInt());
    _temperature->setValue(s->value(settingsKey("temperature"), 1.0).toDouble());
    _topP->setValue(s->value(settingsKey("top_p"), 0.95).toDouble());
    _topK->setValue(s->value(settingsKey("top_k"), 20).toInt());
    _bpm->setValue(s->value(settingsKey("bpm"), 0).toInt());
}

void MidiCreatorWidget::saveSettings() {
    auto s = AppPaths::settings();
    s->setValue(settingsKey("space_url"), _url->text().trimmed());
    s->setValue(settingsKey("hf_token"), _token->text().trimmed());
    s->setValue(settingsKey("mode"), mode() == MidiComposerBackend::Mode::Compose
                                         ? QStringLiteral("compose") : QStringLiteral("continue"));
    s->setValue(settingsKey("bars"), _bars->value());
    s->setValue(settingsKey("gen_events"), _length->value());
    s->setValue(settingsKey("temperature"), _temperature->value());
    s->setValue(settingsKey("top_p"), _topP->value());
    s->setValue(settingsKey("top_k"), _topK->value());
    s->setValue(settingsKey("bpm"), _bpm->value());
    if (_model->count() > 1) {
        s->setValue(settingsKey("model"), _model->currentData().toString());
    }
    if (_drumKit->count() > 0) {
        s->setValue(settingsKey("drum_kit"), _drumKit->currentText());
        s->setValue(settingsKey("meter"), _meter->currentText());
        s->setValue(settingsKey("key"), _key->currentText());
        QStringList checked;
        for (int i = 0; i < _instruments->count(); ++i) {
            if (_instruments->item(i)->checkState() == Qt::Checked) {
                checked << _instruments->item(i)->text();
            }
        }
        s->setValue(settingsKey("instruments"), checked);
    }
}

void MidiCreatorWidget::applyConnection() {
    const QString url = _url->text().trimmed();
    _backend->setRootUrl(url.isEmpty() ? QUrl(QString::fromLatin1(MidiComposerBackend::kDefaultUrl))
                                       : QUrl::fromUserInput(url));
    _backend->setToken(_token->text());
}

void MidiCreatorWidget::showEvent(QShowEvent *event) {
    QWidget::showEvent(event);
    if (!_schemaRequested) {
        _schemaRequested = true;
        refreshSchema(false);
    }
    updateSourceInfo();
}

void MidiCreatorWidget::checkSpace() {
    applyConnection();
    const QString id = _backend->spaceId();
    if (id.isEmpty()) {
        _spaceStatus->setText(tr("Custom server - reading its configuration..."));
        refreshSchema(true);
        return;
    }
    _spaceStatus->setText(tr("Space: checking..."));
    _backend->client()->fetchSpaceInfo(id, [this](bool ok, const QJsonObject &info, const QString &error) {
        if (!ok) {
            _spaceStatus->setText(tr("Space: status unknown (%1)").arg(error));
            return;
        }
        const QString stage = info.value(QStringLiteral("runtime")).toObject()
                                  .value(QStringLiteral("stage")).toString();
        QString text = tr("Space: %1").arg(stage.isEmpty() ? tr("unknown") : stage);
        if (stage == QLatin1String("SLEEPING")) {
            text += tr(" - the first run wakes it up (can take a minute)");
        } else if (stage == QLatin1String("PAUSED") || stage == QLatin1String("STOPPED")) {
            text += tr(" - the owner has paused it, generation is not possible");
        }
        _spaceStatus->setText(text);
        if (stage == QLatin1String("RUNNING") || stage == QLatin1String("SLEEPING")) {
            refreshSchema(true);
        }
    });
}

void MidiCreatorWidget::refreshSchema(bool reportToUser) {
    if (_backend->isRunning()) {
        return;
    }
    _backend->loadSchema([this, reportToUser](bool ok, const QString &error) {
        if (!ok) {
            if (reportToUser) {
                setStatus(error, true);
            }
            return;
        }
        fillChoices();
        if (reportToUser) {
            setStatus(tr("Configuration read: %1 models, %2 instruments.")
                          .arg(_backend->schema().models.size())
                          .arg(_backend->schema().instruments.size()));
        }
    });
}

void MidiCreatorWidget::fillChoices() {
    const MidiComposerBackend::Schema &schema = _backend->schema();
    auto s = AppPaths::settings();

    const QString savedModel = s->value(settingsKey("model")).toString();
    _model->blockSignals(true);
    _model->clear();
    for (const QString &m : schema.models) {
        _model->addItem(m, m);
    }
    const int modelIndex = _model->findData(savedModel.isEmpty() ? schema.defaultModel : savedModel);
    _model->setCurrentIndex(qMax(0, modelIndex));
    _model->blockSignals(false);

    auto fillCombo = [](QComboBox *combo, const QStringList &items, const QString &wanted) {
        combo->clear();
        combo->addItems(items);
        const int i = combo->findText(wanted);
        combo->setCurrentIndex(qMax(0, i));
    };
    fillCombo(_drumKit, schema.drumKits, s->value(settingsKey("drum_kit"), QStringLiteral("None")).toString());
    fillCombo(_meter, schema.timeSignatures, s->value(settingsKey("meter"), QStringLiteral("auto")).toString());
    fillCombo(_key, schema.keySignatures, s->value(settingsKey("key"), QStringLiteral("auto")).toString());

    const QStringList checked = s->value(settingsKey("instruments")).toStringList();
    _instruments->blockSignals(true);
    _instruments->clear();
    for (const QString &name : schema.instruments) {
        auto *item = new QListWidgetItem(name, _instruments);
        item->setFlags(item->flags() | Qt::ItemIsUserCheckable);
        item->setCheckState(checked.contains(name) ? Qt::Checked : Qt::Unchecked);
    }
    _instruments->blockSignals(false);
    updateInstrumentCount();
}

MidiComposerBackend::Mode MidiCreatorWidget::mode() const {
    return _modeCompose->isChecked() ? MidiComposerBackend::Mode::Compose
                                     : MidiComposerBackend::Mode::Continue;
}

void MidiCreatorWidget::updateModeUi() {
    const bool compose = mode() == MidiComposerBackend::Mode::Compose;
    _continueBox->setVisible(!compose);
    _composeBox->setVisible(compose);
    updateSourceInfo();
}

void MidiCreatorWidget::onFileChanged(MidiFile *file) {
    _file = file;
    updateSourceInfo();
    setBusy(_backend->isRunning());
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
    if (!_sourceInfo) {
        return;
    }
    if (!_file) {
        _sourceInfo->setText(tr("No document is open."));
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
            ? tr("The %1 selected notes are the prompt; the model continues after them.").arg(notes)
            : tr("Select the notes to continue (the selection is read when you click Generate)."));
        return;
    }
    int barStart = 0, barEnd = 0;
    const int bar = _file->measure(_file->cursorTick(), &barStart, &barEnd);
    _sourceInfo->setText(tr("Cursor in bar %1: the %2 bars before it are the prompt (move the "
                            "cursor or right-click the ruler to choose the position).")
                             .arg(bar).arg(_bars->value()));
}

void MidiCreatorWidget::takeInstrumentsFromDocument() {
    if (!_file || _instruments->count() == 0) {
        setStatus(_instruments->count() == 0 ? tr("Click Check first to load the instrument list.")
                                             : tr("No document is open."),
                  true);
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
        // The Space lists the 128 GM instruments in program order.
        const bool on = programs.contains(i) && programs.indexOf(i) < kMaxInstruments;
        _instruments->item(i)->setCheckState(on ? Qt::Checked : Qt::Unchecked);
    }
    _instruments->blockSignals(false);
    if (drums && _drumKit->findText(QStringLiteral("Standard")) >= 0 && _drumKit->currentText() == QLatin1String("None")) {
        _drumKit->setCurrentText(QStringLiteral("Standard"));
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
                                     : tr("%1 of max. %2 instruments").arg(n).arg(kMaxInstruments));
}

bool MidiCreatorWidget::buildPrompt(MidiSnippet::Result *out, QString *error) {
    if (!_file) {
        *error = tr("No document is open.");
        return false;
    }
    MidiSnippet::Options options;
    options.maxEvents = kPromptEventBudget;
    if (_sourceSelection->isChecked()) {
        Selection *sel = Selection::forFile(_file);
        const QList<MidiEvent *> events = sel ? sel->selectedEvents() : QList<MidiEvent *>();
        int first = -1, last = -1;
        for (MidiEvent *ev : events) {
            NoteOnEvent *on = dynamic_cast<NoteOnEvent *>(ev);
            if (!on || !on->offEvent()) {
                continue;
            }
            first = first < 0 ? on->midiTime() : qMin(first, on->midiTime());
            last = qMax(last, on->offEvent()->midiTime());
        }
        if (first < 0) {
            *error = tr("Select some notes first.");
            return false;
        }
        options.startTick = first;
        options.endTick = last;
        options.onlyEvents = events;
    } else {
        const int cursor = _file->cursorTick();
        int barStart = 0, barEnd = 0;
        const int bar = _file->measure(cursor, &barStart, &barEnd);
        if (cursor <= 0) {
            *error = tr("Place the cursor after the music to continue.");
            return false;
        }
        options.startTick = _file->startTickOfMeasure(qMax(1, bar - _bars->value()));
        options.endTick = cursor;
    }
    *out = MidiSnippet::build(_file, options);
    if (!out->ok) {
        *error = out->error;
        return false;
    }
    return true;
}

void MidiCreatorWidget::generate() {
    if (_backend->isRunning()) {
        return;
    }
    applyConnection();
    saveSettings();

    MidiComposerBackend::Request request;
    request.mode = mode();
    request.model = _model->currentData().toString();
    request.generateEvents = _length->value();
    request.temperature = _temperature->value();
    request.topP = _topP->value();
    request.topK = _topK->value();
    request.seed = _seed->value();

    MidiSnippet::Result prompt;
    if (request.mode == MidiComposerBackend::Mode::Continue) {
        QString error;
        if (!buildPrompt(&prompt, &error)) {
            setStatus(error, true);
            return;
        }
        request.promptSmf = prompt.smf;
        request.promptEvents = 512;
    } else {
        for (int i = 0; i < _instruments->count(); ++i) {
            if (_instruments->item(i)->checkState() == Qt::Checked) {
                request.instruments << _instruments->item(i)->text();
            }
        }
        if (request.instruments.size() > kMaxInstruments) {
            setStatus(tr("At most %1 instruments.").arg(kMaxInstruments), true);
            return;
        }
        request.drumKit = _drumKit->count() ? _drumKit->currentText() : QStringLiteral("None");
        request.bpm = _bpm->value();
        request.timeSignature = _meter->count() ? _meter->currentText() : QStringLiteral("auto");
        request.keySignature = _key->count() ? _key->currentText() : QStringLiteral("auto");
    }

    _origin = _file;
    _jobMode = request.mode;
    _jobPrompt = prompt;
    _variants.clear();
    _variantList->clear();
    setBusy(true);
    if (request.mode == MidiComposerBackend::Mode::Continue && prompt.barsDropped > 0) {
        setStatus(tr("The prompt was shortened by %1 bar(s) to fit the model.").arg(prompt.barsDropped));
    }
    _backend->start(request);
}

void MidiCreatorWidget::cancel() {
    _backend->cancel();
    setBusy(false);
    setStatus(tr("Cancelled. The Space may still finish the run on its side."));
}

void MidiCreatorWidget::onFinished(const QList<QByteArray> &variants, qint64 elapsedMs) {
    _variants = variants;
    _variantList->clear();
    const bool continueMode = _jobMode == MidiComposerBackend::Mode::Continue;
    for (int i = 0; i < variants.size(); ++i) {
        const GeneratedSplice::Summary s = GeneratedSplice::summarize(variants[i]);
        const double beats = s.ticksPerQuarter > 0 ? double(s.lastNoteTick) / s.ticksPerQuarter : 0.0;
        QString text;
        if (continueMode) {
            text = tr("v%1 - about %2 new notes, %3 beats")
                       .arg(i + 1).arg(qMax(0, s.notes - int(_jobPrompt.notes.size())))
                       .arg(beats, 0, 'f', 0);
        } else {
            text = tr("v%1 - %2 notes, %3 beats").arg(i + 1).arg(s.notes).arg(beats, 0, 'f', 0);
        }
        _variantList->addItem(text);
    }
    if (!variants.isEmpty()) {
        _variantList->setCurrentRow(0);
    }
    setBusy(false);
    setStatus(continueMode
                  ? tr("%1 variants in %2 s. Insert one into the source (Ctrl+Z removes it again) "
                       "or open it as a tab.").arg(variants.size()).arg(elapsedMs / 1000.0, 0, 'f', 1)
                  : tr("%1 variants in %2 s. Open one as a tab.")
                        .arg(variants.size()).arg(elapsedMs / 1000.0, 0, 'f', 1));
}

void MidiCreatorWidget::onFailed(const QString &error) {
    setBusy(false);
    QString text = tr("Failed: %1").arg(error);
    if (error.contains(QLatin1String("quota"), Qt::CaseInsensitive) && _token->text().isEmpty()) {
        text += tr("\nAdd a Hugging Face token under Connection to use your account's GPU quota.");
    }
    setStatus(text, true);
}

int MidiCreatorWidget::currentVariant() const {
    return _variantList->currentRow();
}

void MidiCreatorWidget::openVariant(int index) {
    if (index < 0 || index >= _variants.size()) {
        return;
    }
    _mainWindow->openGeneratedDocument(_variants[index], tr("MidiCreator v%1").arg(index + 1));
}

void MidiCreatorWidget::insertVariant(int index) {
    if (index < 0 || index >= _variants.size()) {
        return;
    }
    if (_jobMode != MidiComposerBackend::Mode::Continue) {
        setStatus(tr("Insert is for Continue results. Open this variant as a tab and copy "
                     "what you like."), true);
        return;
    }
    MidiFile *origin = _origin;
    if (!origin) {
        setStatus(tr("The source document was closed - open the variant as a tab instead."), true);
        return;
    }
    if (origin != _mainWindow->getFile()) {
        // E.g. after "Open as tab": bring the source back (the tab-click path).
        const int index = _mainWindow->documentListIndexOf(origin);
        if (index < 0 || !_mainWindow->activateDocumentByListIndex(index)
                || _mainWindow->getFile() != origin) {
            setStatus(tr("Switch to the source document's tab first."), true);
            return;
        }
    }
    QString error;
    MidiFile *generated = loadMidi(_variants[index], &error);
    if (!generated) {
        setStatus(error, true);
        return;
    }
    const QString label = QStringLiteral("v%1").arg(index + 1);
    const GeneratedSplice::Plan plan = GeneratedSplice::plan(generated, _jobPrompt, label);
    if (!plan.ok) {
        delete generated;
        setStatus(plan.error, true);
        return;
    }
    const int windowStart = _jobPrompt.startTick;
    const int targetTpq = origin->ticksPerQuarter();
    const int generatedTpq = plan.generatedTpq;
    const QHash<MidiEvent *, int> channelOf = plan.channelOf;
    TrackImport::apply(
        origin, plan.tracks,
        QStringLiteral("MidiCreator: insert ") + label + QStringLiteral(" (")
            + QString::number(plan.newNotes) + QStringLiteral(" notes)"),
        [=](int tick) { return GeneratedSplice::targetTick(tick, generatedTpq, targetTpq, windowStart); },
        [channelOf](MidiEvent *ev) { return channelOf.value(ev, ev->channel()); });
    delete generated;

    int s = 0, e = 0;
    const int firstBar = origin->measure(
        GeneratedSplice::targetTick(plan.firstNewTick, generatedTpq, targetTpq, windowStart), &s, &e);
    const int lastBar = origin->measure(
        GeneratedSplice::targetTick(plan.lastNewTick, generatedTpq, targetTpq, windowStart), &s, &e);
    QString text = tr("Inserted %1: %2 notes in %3 new track(s), bars %4-%5. Ctrl+Z removes them "
                      "in one step.")
                       .arg(label).arg(plan.newNotes).arg(plan.tracks.size()).arg(firstBar).arg(lastBar);
    if (plan.droppedNotes > 0) {
        text += tr(" %1 notes on instruments the prompt does not have were left out.")
                    .arg(plan.droppedNotes);
    }
    setStatus(text);
}

void MidiCreatorWidget::setBusy(bool busy) {
    _generateButton->setEnabled(!busy);
    _cancelButton->setEnabled(busy);
    _progress->setVisible(busy);
    if (busy) {
        _progress->setRange(0, 0);
    }
    const bool hasVariant = !busy && currentVariant() >= 0 && currentVariant() < _variants.size();
    _openButton->setEnabled(hasVariant);
    _insertButton->setEnabled(hasVariant && _jobMode == MidiComposerBackend::Mode::Continue);
}

void MidiCreatorWidget::setStatus(const QString &text, bool error) {
    _status->setText(error ? QStringLiteral("<b>%1</b>").arg(text.toHtmlEscaped().replace('\n', QStringLiteral("<br>")))
                           : text.toHtmlEscaped().replace('\n', QStringLiteral("<br>")));
}
