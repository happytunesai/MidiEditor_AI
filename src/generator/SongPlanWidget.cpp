#include "SongPlanWidget.h"

#include "GeneratorAccount.h"
#include "GeneratorService.h"
#include "NativeModels.h"
#include "NativeDevice.h"
#include "NativeModelsDialog.h"
#include "SongBuilder.h"
#include "VariantPickDialog.h"

#include "../AppPaths.h"
#include "../ai/ModelFavorites.h"
#include "../ai/ProviderProfileStore.h"
#include "../gui/KnobWidget.h"
#include "../gui/MainWindow.h"
#include "../midi/MidiFile.h"

#include <QCheckBox>
#include <QComboBox>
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
    loadSettings();
    onPlanText();
    fillRecent();

    SongBuilder *builder = SongBuilder::instance();
    connect(builder, &SongBuilder::planReady, this, [this](const QString &json) {
        replacePlan(json); // parsed right here, not after the debounce
        log(tr("Planner: plan ready - %1 sections, %2 bars.").arg(_plan.sections.size())
                .arg(_plan.totalBars()));
        setStatus(tr("Plan ready. Check it, change it in the chat line or the JSON, then build."));
        saveSettings();
        updateButtons();
    });
    connect(builder, &SongBuilder::planFailed, this, [this](const QString &error) {
        log(tr("Planner failed: %1").arg(error));
        setStatus(error, true);
        updateButtons();
    });
    // Every build shows here, also one that MidiPilot or an MCP client started.
    connect(builder, &SongBuilder::started, this, [this](const QString &planJson, const QString &) {
        if (SongPlan::toJson(_plan) != planJson) {
            replacePlan(planJson);
            saveSettings();
        }
        for (int i = 0; i < _sections->topLevelItemCount(); ++i) {
            _sections->topLevelItem(i)->setText(3, QString());
        }
        _progress->setRange(0, _plan.sections.size());
        _progress->setValue(0);
        updateButtons();
        _scroll->ensureWidgetVisible(_log); // progress, status and log in view
    });
    connect(builder, &SongBuilder::status, this, [this](const QString &text) {
        setStatus(text);
        log(text);
        updateButtons(); // e.g. no longer waiting for a pick
    });
    // the build waits for the user's pick: the pick window comes up
    connect(builder, &SongBuilder::pickWanted, this, [this]() {
        updateButtons();
        showPickDialog();
    });
    connect(builder, &SongBuilder::sectionDone, this, [this](int index, const QString &text) {
        updateButtons();
        log(text);
        if (QTreeWidgetItem *item = _sections->topLevelItem(index)) {
            const SongBuilder::SectionResult r = SongBuilder::instance()->results().value(index);
            item->setText(3, tr("bars %1-%2, %3 notes").arg(r.firstBar).arg(r.firstBar + r.bars - 1)
                                 .arg(r.notes));
            item->setToolTip(3, r.how);
            _sections->resizeColumnToContents(3);
        }
        _progress->setRange(0, _plan.sections.size());
        _progress->setValue(index + 1);
    });
    connect(builder, &SongBuilder::finished, this, [this](const QString &summary) {
        log(summary);
        setStatus(summary + tr(" Play it - every section is one undo step (a variation two)."));
        updateButtons();
    });
    connect(builder, &SongBuilder::failed, this, [this](const QString &error) {
        log(tr("Stopped: %1").arg(error));
        QString text = tr("Build stopped: %1").arg(error);
        if (error.contains(QLatin1String("quota"), Qt::CaseInsensitive)) {
            text += GeneratorAccount::token().isEmpty()
                ? tr("\nAdd a Hugging Face profile in Settings > MidiPilot AI (base URL "
                     "https://router.huggingface.co/v1) for your own GPU quota, then Resume.")
                : tr("\nThe GPU quota of your Hugging Face account is used up for now - Resume "
                     "later.");
        }
        setStatus(text, true);
        updateButtons();
    });
    connect(builder, &SongBuilder::stopped, this, [this]() {
        log(tr("Stopped by you."));
        setStatus(tr("Stopped. Resume continues with the section that was being built."));
        updateButtons();
    });
    // What the MIDI model is doing right now.
    GeneratorService *service = GeneratorService::instance();
    connect(service, &GeneratorService::jobStatus, this, [this](int, const QString &text) {
        if (SongBuilder::instance()->isRunning()) {
            setStatus(text);
        }
    });
    connect(service, &GeneratorService::jobFinished, this, [this](int jobId) {
        if (!SongBuilder::instance()->isRunning()) {
            return;
        }
        const GeneratorService::Job *job = GeneratorService::instance()->job(jobId);
        if (job) {
            log(tr("MIDI model: %1 variants in %2 s (seed %3).").arg(job->variants.size())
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
                                            "and fit the style when one of the 8 variants is picked."));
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
    connect(_planButton, &QPushButton::clicked, this, &SongPlanWidget::createPlan);

    // ---- Plan ----
    auto *planBox = new QGroupBox(tr("Plan"), content);
    auto *pl = new QVBoxLayout(planBox);
    _planHeader = new QLabel(planBox);
    _planHeader->setWordWrap(true);
    _planHeader->setTextInteractionFlags(Qt::TextSelectableByMouse);
    pl->addWidget(_planHeader);
    _sections = new QTreeWidget(planBox);
    _sections->setColumnCount(5);
    _sections->setHeaderLabels({tr("#"), tr("Section"), tr("Bars"), tr("Result"), tr("How")});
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
                           "client. Picking one loads it; the plan on screen is kept in the list."));
    jsonRow->addWidget(_recent);
    pl->addLayout(jsonRow);
    connect(_recent, qOverload<int>(&QComboBox::activated), this, [this](int index) {
        const QString json = _recent->itemData(index).toString();
        if (!json.isEmpty()) {
            replacePlan(json);
            saveSettings();
            log(tr("Loaded the plan \"%1\" from the recent plans.").arg(_plan.title));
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
                              "\"(native)\" run inside the editor - choose them with \"Models...\"."));
    modelRow->addWidget(_midiModel, 1);
    if (NativeBackend::available()) {
        auto *models = new QPushButton(tr("Models..."), buildBox);
        models->setToolTip(tr("Models that run inside the editor: download, search Hugging Face, add "
                              "your own folder"));
        connect(models, &QPushButton::clicked, this, [this]() {
            NativeModelsDialog dialog(this);
            dialog.exec();
            // a generator that was just installed is the one to build with
            dialog.chooseInstalled(_midiModel, {NativeModels::Family::MidiComposer, NativeModels::Family::Orpheus});
        });
        modelRow->addWidget(models);
        _gpu = NativeModelsDialog::deviceBox(buildBox);  // CPU or graphics card for the native models
        modelRow->addWidget(_gpu);
        connect(NativeModels::instance(), &NativeModels::changed, this, [this]() { fillMidiModels(); });
    }
    bl->addLayout(modelRow);
    connect(_midiModel, qOverload<int>(&QComboBox::currentIndexChanged), this, [this](int) {
        AppPaths::settings()->setValue(QStringLiteral("Generator/song_midi_model"),
                                       _midiModel->currentData().toString());
    });
    fillMidiModels();
    auto *buttons = new QHBoxLayout();
    _buildButton = new QPushButton(tr("Build song"), buildBox);
    _stopButton = new QPushButton(tr("Stop"), buildBox);
    _resumeButton = new QPushButton(tr("Resume"), buildBox);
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
    connect(_stopButton, &QPushButton::clicked, this, []() { SongBuilder::instance()->stop(); });
}

void SongPlanWidget::showEvent(QShowEvent *event) {
    QWidget::showEvent(event);
    if (_gpu) {
        NativeModelsDialog::refreshDeviceBox(_gpu, _gpu->property("checkedOnce").toBool()
                                                       && !NativeDevice::check().usable);  // installed meanwhile?
    }
    fillLanguageModels(); // profiles and favourites may have changed in the Settings
    fillMidiModels();
    if (!GeneratorService::instance()->backend()->schema().valid && !GeneratorService::instance()->isBusy()) {
        // midi-composer's variants come from its Space - read them once
        QPointer<SongPlanWidget> self(this);
        GeneratorService::instance()->backend()->loadSchema([self](bool ok, const QString &) {
            if (self && ok) {
                self->fillMidiModels();
            }
        });
    }
}

void SongPlanWidget::replacePlan(const QString &planJson) {
    remember(_planJson->toPlainText());
    {
        const QSignalBlocker block(_planJson);
        _planJson->setPlainText(planJson);
    }
    onPlanText();
    remember(planJson);
}

void SongPlanWidget::remember(const QString &planJson) {
    const SongPlan::Plan plan = SongPlan::parse(planJson);
    if (!plan.ok) {
        return;
    }
    const QString json = SongPlan::toJson(plan); // one spelling, so duplicates are found
    auto s = AppPaths::settings();
    const QJsonArray old = QJsonDocument::fromJson(
        s->value(QStringLiteral("Generator/song_plan_history")).toString().toUtf8()).array();
    QJsonArray list;
    list.append(QJsonObject{{"time", QDateTime::currentDateTime().toString(Qt::ISODate)}, {"plan", json}});
    for (const QJsonValue &v : old) {
        if (list.size() >= 12) break;
        if (v.toObject().value(QStringLiteral("plan")).toString() != json) list.append(v);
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
        const SongPlan::Plan plan = SongPlan::parse(o.value(QStringLiteral("plan")).toString());
        if (!plan.ok) continue;
        const QDateTime when = QDateTime::fromString(o.value(QStringLiteral("time")).toString(), Qt::ISODate);
        _recent->addItem(tr("%1 - %2 sections, %3 bars (%4)").arg(plan.title).arg(plan.sections.size())
                             .arg(plan.totalBars()).arg(when.toString(QStringLiteral("dd.MM. HH:mm"))),
                         o.value(QStringLiteral("plan")).toString());
    }
    _recent->setCurrentIndex(0);
}

void SongPlanWidget::fillMidiModels() {
    const QString saved = AppPaths::settings()->value(QStringLiteral("Generator/song_midi_model")).toString();
    const QSignalBlocker block(_midiModel);
    _midiModel->clear();
    _midiModel->addItem(tr("As in the plan (midi-composer by default)"), QString());
    for (const QString &m : GeneratorService::instance()->allModels()) {
        _midiModel->addItem(m, m);
    }
    if (!saved.isEmpty() && _midiModel->findData(saved) < 0) {
        _midiModel->addItem(saved, saved); // a model the list does not know (yet)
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
    SongBuilder::instance()->requestPlan(brief());
    updateButtons();
}

void SongPlanWidget::refinePlan() {
    const QString instruction = _refine->text().trimmed();
    // Enter while the plan is still being written keeps the typed instruction
    if (instruction.isEmpty() || !_plan.ok || SongBuilder::instance()->isPlanning()) {
        return;
    }
    log(tr("You: %1").arg(instruction));
    _refine->clear();
    SongBuilder::instance()->refinePlan(SongPlan::toJson(_plan), instruction);
    updateButtons();
}

void SongPlanWidget::onPlanText() {
    const QString text = _planJson->toPlainText().trimmed();
    _plan = text.isEmpty() ? SongPlan::Plan() : SongPlan::parse(text);
    showPlan();
    updateButtons();
}

void SongPlanWidget::showPlan() {
    _sections->clear();
    if (!_plan.ok) {
        const QString text = _planJson->toPlainText().trimmed();
        _planHeader->setText(text.isEmpty()
            ? tr("No plan yet - describe the song and click Create plan (or write the JSON).")
            : tr("<b>The plan has an error:</b> %1").arg(_plan.error.toHtmlEscaped()));
        _warnings->setVisible(false);
        return;
    }
    const int seconds = int(std::lround(_plan.seconds()));
    _planHeader->setText(tr("<b>%1</b> - %2 BPM, %3, key %4, %5 bars, about %6:%7<br>Band: %8%9")
                             .arg(_plan.title.toHtmlEscaped()).arg(_plan.bpm)
                             .arg(_plan.timeSignature, _plan.key).arg(_plan.totalBars())
                             .arg(seconds / 60).arg(seconds % 60, 2, 10, QLatin1Char('0'))
                             .arg(instrumentList(_plan.band).toHtmlEscaped(),
                                  (_plan.hasDrums() ? tr(" + drums (%1)").arg(_plan.drumKit) : QString())
                                      + (_plan.lead >= 0 ? tr(" - lead: %1").arg(MidiFile::gmInstrumentName(_plan.lead))
                                                         : QString())));
    for (int i = 0; i < _plan.sections.size(); ++i) {
        const SongPlan::Section &s = _plan.sections.at(i);
        QString how;
        if (s.source == SongPlan::Source::Repeat) {
            how = s.transpose ? tr("repeat %1 (%2%3)").arg(s.repeatOf)
                                    .arg(s.transpose > 0 ? QStringLiteral("+") : QString()).arg(s.transpose)
                              : tr("repeat %1").arg(s.repeatOf);
        } else if (s.source == SongPlan::Source::Continue) {
            how = s.instruments.isEmpty()
                ? tr("continue")
                : tr("continue: %1%2").arg(instrumentList(s.instruments), s.drums ? tr(" + drums") : QString());
        } else if (s.source == SongPlan::Source::Vary) {
            how = tr("vary %1 (first %2 bars)").arg(s.repeatOf).arg(s.keep);
        } else {
            how = tr("compose: %1%2").arg(instrumentList(s.instruments.isEmpty() ? _plan.band : s.instruments),
                                          s.drums ? tr(" + drums") : QString());
        }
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
    // "How" is the last column: a long instrument list is elided there (the
    // tooltip has it), so the result stays in view in the narrow dock.
    _warnings->setVisible(!_plan.warnings.isEmpty());
    _warnings->setText(tr("Corrected: %1").arg(_plan.warnings.join(QStringLiteral("; "))));
    int generations = 0;
    for (const SongPlan::Section &s : _plan.sections) {
        if (s.source != SongPlan::Source::Repeat) ++generations;
    }
    _buildButton->setToolTip(tr("%1 generator runs (one per compose/continue section) - repeats "
                                "are copied.").arg(generations));
}

void SongPlanWidget::build() {
    onPlanText();
    if (!_plan.ok) {
        setStatus(tr("The plan is not valid: %1").arg(_plan.error), true);
        return;
    }
    remember(_planJson->toPlainText()); // a hand-edited plan is kept as built
    saveSettings();
    SongBuilder::Options options;
    const int picker = _picker->currentData().toInt();
    options.aiPicks = picker == 1 || picker == 3;
    options.userPicks = picker == 2 || picker == 3;
    options.weirdness = _weirdness->value() / 100.0;
    options.accuracy = _accuracy->value() / 100.0;
    options.style = _style->text();
    options.exclude = _exclude->text();
    options.midiModel = _midiModel->currentData().toString();
    QString error;
    if (!SongBuilder::instance()->start(_plan, _mainWindow, options, tr("the Song Plan tab"), &error)) {
        setStatus(error, true);
    }
    updateButtons();
}

void SongPlanWidget::showPickDialog() {
    if (!SongBuilder::instance()->isWaitingForPick()) {
        return;
    }
    if (!_pickDialog) {
        // over the main window, not the narrow dock
        _pickDialog = new VariantPickDialog(_mainWindow, _mainWindow ? static_cast<QWidget *>(_mainWindow) : this);
    }
    _pickDialog->showOffer();
}

void SongPlanWidget::resume() {
    QString error;
    if (!SongBuilder::instance()->resume(&error)) {
        setStatus(error, true);
    } else {
        log(tr("Resumed."));
    }
    updateButtons();
}

void SongPlanWidget::updateButtons() {
    SongBuilder *builder = SongBuilder::instance();
    const bool building = builder->isRunning();
    const bool planning = builder->isPlanning();
    _planButton->setEnabled(!building && !planning);
    _refineButton->setEnabled(!building && !planning && _plan.ok);
    _refine->setEnabled(!building && _plan.ok);
    // the build works on its own copy: an edit now would only scramble the table
    _planJson->setReadOnly(building);
    _buildButton->setEnabled(!building && !planning && _plan.ok);
    _stopButton->setEnabled(building);
    _resumeButton->setEnabled(!building && builder->canResume());
    _pickButton->setEnabled(builder->isWaitingForPick());
    _picker->setEnabled(!building); // a running build keeps its way of picking
    if (building || planning) {
        if (planning) {
            _progress->setRange(0, 0);
        }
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
