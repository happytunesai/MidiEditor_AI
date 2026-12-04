#include "MidiModelsSettingsWidget.h"

#include "GeneratorAccount.h"
#include "GeneratorService.h"
#include "GradioClient.h"
#include "NativeDevice.h"
#include "NativeModels.h"
#include "NativeModelsDialog.h"
#include "NativeRuntime.h"

#include "../AppPaths.h"
#include "../ai/HuggingFace.h"
#include "../gui/AiSettingsWidget.h"
#include "../gui/SettingsDialog.h"

#include <QCheckBox>
#include <QComboBox>
#include <QCoreApplication>
#include <QDesktopServices>
#include <QDir>
#include <QGridLayout>
#include <QGuiApplication>
#include <QHBoxLayout>
#include <QIcon>
#include <QLabel>
#include <QLineEdit>
#include <QList>
#include <QPointer>
#include <QPushButton>
#include <QSettings>
#include <QShowEvent>
#include <QSignalBlocker>
#include <QUrl>
#include <QVBoxLayout>

namespace {

// The account list's entry for the token of MidiPilot's Hugging Face provider.
constexpr int kProviderTokenRole = Qt::UserRole + 1;

QString settingsKey(const char *name) {
    return QStringLiteral("Generator/") + QLatin1String(name);
}

// "name.hf.space" or "127.0.0.1:7861": the part of an address that tells two
// servers apart, for the tabs' one-line summary.
QString hostOf(const QString &text) {
    const QUrl url = GradioClient::rootFromUserInput(text);
    if (url.host().isEmpty()) {
        return text;
    }
    return url.port() > 0 ? QStringLiteral("%1:%2").arg(url.host()).arg(url.port()) : url.host();
}

// What is wrong with a server address as typed; empty when nothing is (an
// empty field is the public Space). The address is still stored as typed -
// the tab never refused one either - but the user learns now, not at the
// first run, that it cannot work.
QString serverProblem(const QString &label, const QString &text) {
    const QString trimmed = text.trimmed();
    if (trimmed.isEmpty()) {
        return QString();
    }
    const QUrl url = GradioClient::rootFromUserInput(trimmed);
    const QString scheme = url.scheme();
    if (!url.isValid() || url.host().isEmpty()
            || (scheme != QLatin1String("http") && scheme != QLatin1String("https"))) {
        return MidiModelsSettingsWidget::tr("%1: \"%2\" is not a server address.").arg(label, trimmed);
    }
    // the connection refuses it as well (GradioClient): plain http only on this PC
    if (scheme == QLatin1String("http") && !GradioClient::isLoopbackHost(url)) {
        return MidiModelsSettingsWidget::tr("%1: plain http works only for a server on this PC - a server on "
                                            "another machine needs an https address.")
            .arg(label);
    }
    return QString();
}

// The look of the other settings pages: a bold heading, a grey explanation.
QLabel *headerLabel(const QString &text, QWidget *parent) {
    return new QLabel(QStringLiteral("<b>%1</b>").arg(text.toHtmlEscaped()), parent);
}

QLabel *helpLabel(const QString &text, QWidget *parent) {
    auto *label = new QLabel(text, parent);
    label->setWordWrap(true);
    label->setStyleSheet(QStringLiteral("color: gray; font-size: 11px;"));
    return label;
}

} // namespace

// ---- MidiModelsSettings ---------------------------------------------------

MidiModelsSettings::MidiModelsSettings(QObject *parent) : QObject(parent) {
    _seen = storedSignature();
    _seenAiTools = GeneratorService::aiToolsEnabled();
    // Two editor windows share these settings, but a change in one is announced only in its
    // own process. Coming back to this window is when it matters: what it shows and runs
    // must be what is stored.
    if (auto *app = qobject_cast<QGuiApplication *>(QCoreApplication::instance())) {
        connect(app, &QGuiApplication::applicationStateChanged, this, [this](Qt::ApplicationState state) {
            if (state == Qt::ApplicationActive) noticeChangesElsewhere();
        });
    }
}

QString MidiModelsSettings::storedSignature() {
    auto s = AppPaths::settings();
    QStringList parts;
    for (const char *key : {"space_url", "orpheus_url", "ai_tools", "native_device", "fill_sections"}) {
        parts << s->value(settingsKey(key)).toString();
    }
    parts << GeneratorAccount::sharedProfile();   // the profile's name, not its token
    parts << (GeneratorAccount::providerShared() ? QStringLiteral("provider") : QString());
    return parts.join(QLatin1Char('\n'));
}

void MidiModelsSettings::noticeChangesElsewhere() {
    NativeModels::instance()->noticeChangesElsewhere();
    const QString now = storedSignature();
    if (now == _seen) {
        return;
    }
    _seen = now;
    // a running job keeps its server and token; the next start reads them anyway
    GeneratorService::instance()->reloadSettings();
    const bool aiTools = GeneratorService::aiToolsEnabled();
    if (aiTools != _seenAiTools) {
        _seenAiTools = aiTools;
        // The opt-in is read where it is used, so it is in force already; announced the way
        // the switch announces it, so this window's MCP clients get their tools/list_changed
        // and its tab shows the state that is in force.
        emit GeneratorService::instance()->aiToolsChanged(aiTools);
    }
    emit changed();
}

MidiModelsSettings *MidiModelsSettings::instance() {
    static QPointer<MidiModelsSettings> s;
    if (!s) {
        s = new MidiModelsSettings(QCoreApplication::instance());
    }
    return s;
}

bool MidiModelsSettings::graphicsCardWanted() {
    // the stored wish, not NativeDevice::preferred() - that one falls back to
    // the processor while the card cannot run the models
    return AppPaths::settings()->value(settingsKey("native_device")).toString() == QLatin1String("cuda");
}

QString MidiModelsSettings::deviceName() {
    if (!graphicsCardWanted()) {
        return NativeDevice::name(NativeDevice::Device::Cpu);
    }
    const NativeDevice::CudaStatus status = NativeDevice::check();
    if (!status.usable) {
        return tr("processor (the graphics card is not available)");
    }
    return status.gpu.isEmpty() ? NativeDevice::name(NativeDevice::Device::Cuda)
                                : tr("graphics card (%1)").arg(status.gpu);
}

QString MidiModelsSettings::deviceToolTip() {
    const QString where = tr("Settings > MIDI Models chooses between the processor and the graphics card.");
    if (!graphicsCardWanted()) {
        return where;
    }
    return NativeDevice::check().summary() + QLatin1Char('\n') + where;
}

QString MidiModelsSettings::serversText() {
    auto s = AppPaths::settings();
    const QString composer = s->value(settingsKey("space_url")).toString().trimmed();
    const QString orpheus = s->value(settingsKey("orpheus_url")).toString().trimmed();
    if (composer.isEmpty() && orpheus.isEmpty()) {
        return tr("public Spaces");
    }
    const QString space = tr("public Space");
    return tr("%1 (midi-composer), %2 (Orpheus)")
        .arg(composer.isEmpty() ? space : hostOf(composer), orpheus.isEmpty() ? space : hostOf(orpheus));
}

QString MidiModelsSettings::accountText() {
    if (GeneratorAccount::providerShared()) {
        return GeneratorAccount::hasProviderToken()
            ? HuggingFace::displayName()
            : tr("anonymous (%1 has no usable token)").arg(HuggingFace::displayName());
    }
    const QString shared = GeneratorAccount::sharedProfile();
    if (shared.isEmpty()) {
        return tr("anonymous");
    }
    if (GeneratorAccount::token().isEmpty()) {
        return tr("anonymous (profile \"%1\" has no usable token)").arg(shared);
    }
    return tr("profile \"%1\"").arg(shared);
}

void MidiModelsSettings::recheckDevice() {
    if (graphicsCardWanted() && !NativeDevice::check().usable) {
        NativeDevice::check(true);
        instance()->notifyChanged();
    }
}

void MidiModelsSettings::notifyChanged() {
    // what this window changed is not a change by another window later
    _seen = storedSignature();
    _seenAiTools = GeneratorService::aiToolsEnabled();
    emit changed();
}

// ---- MidiModelsSettingsWidget ---------------------------------------------

MidiModelsSettingsWidget::MidiModelsSettingsWidget(QWidget *parent)
    : SettingsWidget(tr("MIDI Models"), parent) {
    auto *outer = new QVBoxLayout(this);
    setLayout(outer);
    setMinimumSize(400, 300);
    auto s = AppPaths::settings();

    outer->addWidget(createInfoBox(
        tr("What the MidiCreator, Song Plan and Transcribe tabs use for every run: where the models run, "
           "whose Hugging Face account the Space runs count against, and whether MidiPilot and MCP clients "
           "may use the models. The model, the mode and the knobs of a run are chosen in the tabs. Every "
           "change here counts at once.")));
    outer->addWidget(separator());

    // ----- Hugging Face Spaces ------------------------------------------
    {
        auto *section = new QWidget(this);
        auto *grid = new QGridLayout(section);
        grid->setContentsMargins(0, 0, 0, 0);
        int row = 0;
        grid->addWidget(headerLabel(tr("Hugging Face Spaces"), section), row++, 0, 1, 3);
        grid->addWidget(helpLabel(tr("Models whose name does not end in \"(native)\" run on these servers: by "
                                     "default the public Hugging Face Spaces, or a local copy of a Space (for "
                                     "example http://127.0.0.1:7861). With such a model the prompt material - the "
                                     "selection or the bars - is sent to that server. A model running on this PC "
                                     "sends nothing anywhere."),
                                  section),
                        row++, 0, 1, 3);

        grid->addWidget(new QLabel(tr("midi-composer server:"), section), row, 0);
        _composerUrl = new QLineEdit(section);
        _composerUrl->setPlaceholderText(QString::fromLatin1(MidiComposerBackend::kDefaultUrl));
        _composerUrl->setToolTip(tr("Where the midi-composer models (skytnt) run: the Hugging Face Space, or a "
                                    "local copy of it (e.g. http://127.0.0.1:7860). Empty: the public Space."));
        _composerUrl->setText(s->value(settingsKey("space_url")).toString());
        grid->addWidget(_composerUrl, row, 1);
        _composerDefault = new QPushButton(tr("Default"), section);
        _composerDefault->setToolTip(tr("Back to the public Hugging Face Space"));
        grid->addWidget(_composerDefault, row, 2);
        row++;

        grid->addWidget(new QLabel(tr("Orpheus server:"), section), row, 0);
        _orpheusUrl = new QLineEdit(section);
        _orpheusUrl->setPlaceholderText(QString::fromLatin1(OrpheusBackend::kUrl));
        _orpheusUrl->setToolTip(tr("Where the Orpheus models run: the Hugging Face Space, or a local copy of it "
                                   "(e.g. http://127.0.0.1:7861). Empty: the public Space."));
        _orpheusUrl->setText(s->value(settingsKey("orpheus_url")).toString());
        grid->addWidget(_orpheusUrl, row, 1);
        _orpheusDefault = new QPushButton(tr("Default"), section);
        _orpheusDefault->setToolTip(tr("Back to the public Hugging Face Space"));
        grid->addWidget(_orpheusDefault, row, 2);
        row++;

        _serverWarning = new QLabel(section);
        _serverWarning->setWordWrap(true);
        _serverWarning->setTextFormat(Qt::PlainText);  // it repeats what was typed
        _serverWarning->setStyleSheet(QStringLiteral("color: red;"));
        grid->addWidget(_serverWarning, row++, 0, 1, 3);
        grid->setColumnStretch(1, 1);
        outer->addWidget(section);

        connect(_composerUrl, &QLineEdit::editingFinished, this, &MidiModelsSettingsWidget::storeServers);
        connect(_orpheusUrl, &QLineEdit::editingFinished, this, &MidiModelsSettingsWidget::storeServers);
        connect(_composerUrl, &QLineEdit::textChanged, this, &MidiModelsSettingsWidget::updateServerWarning);
        connect(_orpheusUrl, &QLineEdit::textChanged, this, &MidiModelsSettingsWidget::updateServerWarning);
        connect(_composerDefault, &QPushButton::clicked, this, [this]() {
            _composerUrl->clear();
            storeServers();
        });
        connect(_orpheusDefault, &QPushButton::clicked, this, [this]() {
            _orpheusUrl->clear();
            storeServers();
        });
    }

    outer->addWidget(separator());

    // ----- Hugging Face account -----------------------------------------
    {
        auto *section = new QWidget(this);
        auto *grid = new QGridLayout(section);
        grid->setContentsMargins(0, 0, 0, 0);
        int row = 0;
        grid->addWidget(headerLabel(tr("Hugging Face account"), section), row++, 0, 1, 2);
        grid->addWidget(helpLabel(tr("Runs on a Space use the GPU quota of a Hugging Face account. Without a token "
                                     "they share a small anonymous quota; with one they count against your own "
                                     "account. The token comes from a provider profile of the MidiPilot AI page "
                                     "with the base URL https://router.huggingface.co/v1 and a token that starts "
                                     "with hf_."),
                                  section),
                        row++, 0, 1, 2);
        grid->addWidget(helpLabel(tr("The token entered for the provider \"Hugging Face\" on that page can be used "
                                     "as well. It goes to a Space only after you choose it here."),
                                  section),
                        row++, 0, 1, 2);
        grid->addWidget(new QLabel(tr("Use the token of:"), section), row, 0);
        _account = new QComboBox(section);
        _account->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
        _account->setMinimumContentsLength(14);
        _account->setToolTip(tr("The provider profile whose Hugging Face token goes with the runs on the Spaces, "
                                "so they count against your account's GPU quota. The token is sent over https "
                                "only, to the Spaces set above and to huggingface.co - never to another server. "
                                "A Space is another author's program: a read-only token is enough and the "
                                "recommended choice.\nNobody: no token is sent and the runs are anonymous."));
        grid->addWidget(_account, row, 1);
        row++;
        _accountHint = new QLabel(section);
        _accountHint->setWordWrap(true);
        _accountHint->setTextFormat(Qt::RichText);
        _accountHint->setStyleSheet(QStringLiteral("color: gray; font-size: 11px;"));
        _accountHint->setText(tr("No provider profile with a Hugging Face token yet: save one on the "
                                 "<a href=\"ai\">MidiPilot AI</a> page."));
        _accountHint->setVisible(false);
        grid->addWidget(_accountHint, row++, 1);
        grid->setColumnStretch(1, 1);
        outer->addWidget(section);

        connect(_account, qOverload<int>(&QComboBox::currentIndexChanged), this, [this]() {
            if (_account->currentData(kProviderTokenRole).toBool()) {
                GeneratorAccount::shareProvider();
            } else {
                GeneratorAccount::setSharedProfile(_account->currentData().toString());
            }
            // a running job keeps its token; the next start reads it again
            GeneratorService::instance()->reloadSettings();
            notifyTabs();
        });
        connect(_accountHint, &QLabel::linkActivated, this, [this]() {
            // like a click on the list: the page that is left is accepted first
            if (auto *dialog = qobject_cast<SettingsDialog *>(window())) {
                dialog->goToPageByType<AiSettingsWidget>();
            }
        });
        fillAccounts();
    }

    outer->addWidget(separator());

    // ----- AI tools -----------------------------------------------------
    {
        auto *section = new QWidget(this);
        auto *box = new QVBoxLayout(section);
        box->setContentsMargins(0, 0, 0, 0);
        box->addWidget(headerLabel(tr("AI tools"), section));
        _aiTools = new QCheckBox(tr("Let MidiPilot and MCP clients use the generator and the transcriber"), section);
        _aiTools->setToolTip(tr("Adds the tools generate_midi, get_generated_variant, apply_generated_variant, "
                                "plan_song, change_song_plan (they use the Song Plan tab's language model) and "
                                "build_song, and for recordings transcribe_audio, compare_with_recording and "
                                "get_transcription_options, plus a steering guide for MidiPilot's agent mode and "
                                "MCP clients."));
        {
            const QSignalBlocker block(_aiTools);
            _aiTools->setChecked(GeneratorService::aiToolsEnabled());
        }
        box->addWidget(_aiTools);
        box->addWidget(helpLabel(tr("Every generation they start on a Space costs GPU quota; the guide tells them to "
                                    "ask before generating repeatedly. Transcribing and comparing run on this PC "
                                    "only."),
                                 section));
        outer->addWidget(section);

        connect(_aiTools, &QCheckBox::toggled, this, [this](bool on) {
            // the same switch as before: the MCP server lists its tools again
            GeneratorService::instance()->setAiToolsEnabled(on);
            notifyTabs();
        });
        connect(GeneratorService::instance(), &GeneratorService::aiToolsChanged, this, [this](bool on) {
            const QSignalBlocker block(_aiTools);
            _aiTools->setChecked(on);
        });
    }

    outer->addWidget(separator());

    // ----- Device -------------------------------------------------------
    {
        auto *section = new QWidget(this);
        auto *grid = new QGridLayout(section);
        grid->setContentsMargins(0, 0, 0, 0);
        int row = 0;
        grid->addWidget(headerLabel(tr("Device"), section), row++, 0, 1, 2);
        _gpu = new QCheckBox(tr("Run local models on the graphics card when one can"), section);
        _gpu->setToolTip(tr("The models on this PC - in the MidiCreator, Song Plan and Transcribe tabs - run on "
                            "an NVIDIA graphics card through CUDA instead of the processor. While the card cannot "
                            "run them, because something is missing or there is no such card, they run on the "
                            "processor."));
        {
            const QSignalBlocker block(_gpu);
            _gpu->setChecked(MidiModelsSettings::graphicsCardWanted());
        }
        grid->addWidget(_gpu, row++, 0, 1, 2);
        _deviceStatus = new QLabel(section);
        _deviceStatus->setWordWrap(true);
        _deviceStatus->setTextFormat(Qt::PlainText);
        _deviceStatus->setTextInteractionFlags(Qt::TextSelectableByMouse);
        grid->addWidget(_deviceStatus, row, 0);
        _recheck = new QPushButton(tr("Check again"), section);
        _recheck->setToolTip(tr("Looks for the graphics card and its libraries again - after installing a driver, "
                                "the CUDA Toolkit or cuDNN."));
        grid->addWidget(_recheck, row++, 1, Qt::AlignTop);
        _deviceHint = helpLabel(NativeDevice::installHint(), section);
        _deviceHint->setVisible(false);
        grid->addWidget(_deviceHint, row++, 0, 1, 2);
        grid->setColumnStretch(0, 1);
        outer->addWidget(section);

        connect(_gpu, &QCheckBox::toggled, this, [this](bool on) {
            // stores Generator/native_device and tells the model lists
            NativeDevice::setPreferred(on ? NativeDevice::Device::Cuda : NativeDevice::Device::Cpu);
            updateDevice();
            notifyTabs();
        });
        connect(_recheck, &QPushButton::clicked, this, [this]() {
            NativeDevice::check(true);
            _deviceChecked = true;
            updateDevice();
            notifyTabs();
        });
    }

    outer->addWidget(separator());

    // ----- Models on this PC --------------------------------------------
    {
        auto *section = new QWidget(this);
        auto *grid = new QGridLayout(section);
        grid->setContentsMargins(0, 0, 0, 0);
        int row = 0;
        grid->addWidget(headerLabel(tr("Models on this PC"), section), row++, 0, 1, 3);
        grid->addWidget(helpLabel(tr("The models that run inside the editor are stored in this folder. \"Models...\" "
                                     "downloads them, searches Hugging Face for more, or adds a folder of your own - "
                                     "nothing is downloaded unasked."),
                                  section),
                        row++, 0, 1, 3);
        grid->addWidget(new QLabel(tr("Folder:"), section), row, 0);
        _modelsFolder = new QLineEdit(section);
        _modelsFolder->setReadOnly(true);
        _modelsFolder->setText(QDir::toNativeSeparators(NativeModels::modelsRoot()));
        grid->addWidget(_modelsFolder, row, 1);
        auto *openFolder = new QPushButton(tr("Open folder"), section);
        grid->addWidget(openFolder, row, 2);
        row++;
        _runtime = new QLabel(section);
        _runtime->setWordWrap(true);
        grid->addWidget(_runtime, row++, 0, 1, 3);
        auto *buttons = new QHBoxLayout();
        auto *models = new QPushButton(tr("Models..."), section);
        models->setToolTip(tr("The model manager: download models and the runtime they run on, search Hugging "
                              "Face, add your own folder"));
        models->setEnabled(NativeRuntime::built());
        buttons->addWidget(models);
        buttons->addStretch(1);
        grid->addLayout(buttons, row++, 0, 1, 3);
        grid->setColumnStretch(1, 1);
        outer->addWidget(section);

        connect(openFolder, &QPushButton::clicked, this, []() {
            const QString folder = NativeModels::modelsRoot();
            QDir().mkpath(folder);
            QDesktopServices::openUrl(QUrl::fromLocalFile(folder));
        });
        connect(models, &QPushButton::clicked, this, &MidiModelsSettingsWidget::openModels);
    }

    outer->addWidget(separator());

    // ----- Song building ------------------------------------------------
    {
        auto *section = new QWidget(this);
        auto *box = new QVBoxLayout(section);
        box->setContentsMargins(0, 0, 0, 0);
        box->addWidget(headerLabel(tr("Song building"), section));
        _fillSections = new QCheckBox(tr("Fill sections to the end"), section);
        _fillSections->setToolTip(tr("When one run of the model does not reach a section's end, a second run "
                                     "continues the missing bars."));
        {
            const QSignalBlocker block(_fillSections);
            // read where the song builder reads it - default on
            _fillSections->setChecked(s->value(settingsKey("fill_sections"), true).toBool());
        }
        box->addWidget(_fillSections);
        outer->addWidget(section);

        connect(_fillSections, &QCheckBox::toggled, this, [this](bool on) {
            AppPaths::settings()->setValue(settingsKey("fill_sections"), on);
            notifyTabs();
        });
    }

    outer->addStretch(1);

    GeneratorService *service = GeneratorService::instance();
    connect(service, &GeneratorService::jobStarted, this, [this](int) { updateBusy(); });
    connect(service, &GeneratorService::jobFinished, this, [this](int) { updateBusy(); });
    connect(service, &GeneratorService::jobFailed, this, [this](int, const UiText &) { updateBusy(); });
    connect(service, &GeneratorService::jobCancelled, this, [this](int) { updateBusy(); });

    updateBusy();
    updateRuntime();
    updateDevice();  // "not checked yet" until the page is shown
}

QIcon MidiModelsSettingsWidget::icon() {
    return QIcon();
}

bool MidiModelsSettingsWidget::accept() {
    // an address typed without leaving the field still counts
    storeServers();
    return true;
}

void MidiModelsSettingsWidget::showEvent(QShowEvent *event) {
    SettingsWidget::showEvent(event);
    // Profiles may have been saved, renamed or deleted on the MidiPilot AI
    // page since this page was built.
    fillAccounts();
    updateBusy();
    updateRuntime();
    // The graphics card check loads the CUDA runtime: it runs when the page is
    // looked at (once, then cached), not when the Settings dialog opens.
    _deviceChecked = true;
    updateDevice();
}

void MidiModelsSettingsWidget::storeServers() {
    if (!_composerUrl || !_orpheusUrl) {
        return;
    }
    const QString composer = _composerUrl->text().trimmed();
    const QString orpheus = _orpheusUrl->text().trimmed();
    {
        auto s = AppPaths::settings();
        if (composer == s->value(settingsKey("space_url")).toString().trimmed()
                && orpheus == s->value(settingsKey("orpheus_url")).toString().trimmed()) {
            return;
        }
        s->setValue(settingsKey("space_url"), composer);
        s->setValue(settingsKey("orpheus_url"), orpheus);
    }
    // No-op while a job runs (it keeps its server); start() reads them again.
    GeneratorService::instance()->reloadSettings();
    notifyTabs();
}

void MidiModelsSettingsWidget::updateServerWarning() {
    if (!_serverWarning) {
        return;
    }
    QStringList lines;
    if (GeneratorService::instance()->isBusy()) {
        lines << tr("A generation is running and keeps its server - the addresses can be changed when it is done.");
    }
    for (const QString &problem : {serverProblem(tr("midi-composer server"), _composerUrl->text()),
                                   serverProblem(tr("Orpheus server"), _orpheusUrl->text())}) {
        if (!problem.isEmpty()) {
            lines << problem;
        }
    }
    _serverWarning->setText(lines.join(QLatin1Char('\n')));
    _serverWarning->setVisible(!lines.isEmpty());
}

void MidiModelsSettingsWidget::updateBusy() {
    const bool busy = GeneratorService::instance()->isBusy();
    const QList<QWidget *> fields{_composerUrl, _orpheusUrl, _composerDefault, _orpheusDefault};
    for (QWidget *field : fields) {
        if (field) {
            field->setEnabled(!busy);
        }
    }
    updateServerWarning();
}

void MidiModelsSettingsWidget::fillAccounts() {
    if (!_account) {
        return;
    }
    const QString shared = GeneratorAccount::sharedProfile();
    const QStringList candidates = GeneratorAccount::candidateProfiles();
    const QSignalBlocker block(_account);
    _account->clear();
    _account->addItem(tr("Nobody (anonymous runs)"), QString());
    // The provider entry is marked by a role of its own: its data stays empty,
    // so no profile name can be mistaken for it.
    const bool providerToken = GeneratorAccount::hasProviderToken();
    const bool providerShared = GeneratorAccount::providerShared();
    int providerIndex = -1;
    if (providerToken || providerShared) {
        providerIndex = _account->count();
        _account->addItem(providerToken ? HuggingFace::displayName()
                                        : tr("%1 (no usable Hugging Face token)").arg(HuggingFace::displayName()),
                          QString());
        _account->setItemData(providerIndex, true, kProviderTokenRole);
    }
    for (const QString &name : candidates) {
        _account->addItem(name, name);
    }
    if (!shared.isEmpty() && !candidates.contains(shared)) {
        // The stored choice stays visible, also while its profile has no
        // usable token (removed key, another base URL): shown as "Nobody"
        // the choice would be gone without a word at the next change.
        _account->addItem(tr("%1 (no usable Hugging Face token)").arg(shared), shared);
    }
    const int index = providerShared ? providerIndex : _account->findData(shared);
    _account->setCurrentIndex(index < 0 ? 0 : index);
    _accountHint->setVisible(candidates.isEmpty() && !providerToken);
}

void MidiModelsSettingsWidget::updateDevice() {
    if (!_deviceStatus) {
        return;
    }
    const bool built = NativeRuntime::built();
    _gpu->setEnabled(built);
    _recheck->setEnabled(built);
    if (!built) {
        _deviceStatus->setText(tr("This build of the editor cannot run models on this PC."));
        _deviceHint->setVisible(false);
        return;
    }
    if (!_deviceChecked) {
        _deviceStatus->setText(tr("The graphics card is looked for when this page is shown."));
        _deviceHint->setVisible(false);
        return;
    }
    const NativeDevice::CudaStatus status = NativeDevice::check();
    if (status.usable) {
        _deviceStatus->setText(MidiModelsSettings::graphicsCardWanted()
                                   ? tr("Models on this PC run on the graphics card: %1.").arg(status.summary())
                                   : tr("Graphics card ready (%1). Models on this PC run on the processor.")
                                         .arg(status.summary()));
    } else {
        _deviceStatus->setText(tr("Models on this PC run on the processor. %1").arg(status.summary()));
    }
    _deviceHint->setVisible(!status.usable);
}

void MidiModelsSettingsWidget::updateRuntime() {
    if (!_runtime) {
        return;
    }
    const NativeRuntime::Status s = NativeRuntime::status();
    const QString version = NativeRuntime::version();
    QString text;
    if (!s.built) {
        text = tr("This build of the editor cannot run models on this PC.");
    } else if (s.installed == NativeRuntime::Kind::None) {
        text = tr("Runtime: ONNX Runtime %1 is not installed yet - \"Models...\" downloads it.").arg(version);
    } else if (s.installed == NativeRuntime::Kind::Cpu) {
        text = tr("Runtime: ONNX Runtime %1, on the processor.").arg(version);
    } else {
        text = tr("Runtime: ONNX Runtime %1, on the processor and the graphics card.").arg(version);
    }
    // a runtime of the other kind is already in the process: the new one counts from the next start
    if (s.loaded && s.installed != NativeRuntime::Kind::None && s.loadedKind != s.installed) {
        text += QLatin1Char(' ') + tr("Restart the editor to use it.");
    }
    if (s.built && s.damagedKind != NativeRuntime::Kind::None) {
        text += QLatin1Char(' ') + tr("The runtime in %1 did not pass its check (%2) - \"Models...\" downloads it again.")
                                       .arg(QDir::toNativeSeparators(s.damagedFolder), s.damagedWhy.display());
    }
    _runtime->setText(text);
}

void MidiModelsSettingsWidget::openModels() {
    // On the heap and watched: the window is modal over the Settings dialog,
    // so the dialog cannot be closed meanwhile - and should the page go
    // anyway, the window goes with it instead of being deleted twice.
    QPointer<MidiModelsSettingsWidget> self(this);
    QPointer<NativeModelsDialog> dialog = new NativeModelsDialog(this);
    dialog->exec();
    if (!self) {
        return;
    }
    delete dialog.data();
    // What was missing for the graphics card may be there now (the runtime's
    // graphics card package is downloaded in that window).
    if (!NativeDevice::check().usable) {
        NativeDevice::check(true);
    }
    _deviceChecked = true;
    updateRuntime();
    updateDevice();
    notifyTabs();
}

void MidiModelsSettingsWidget::notifyTabs() {
    MidiModelsSettings::instance()->notifyChanged();
}
