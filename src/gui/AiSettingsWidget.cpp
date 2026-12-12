#include "AiSettingsWidget.h"
#include "ChatGptAccountCard.h"
#include "SystemPromptDialog.h"
#include "ModelFavoritesDialog.h"
#include "PromptProfilesDialog.h"
#include "../ai/PromptProfileStore.h"
#include "../ai/ProviderProfileStore.h"
#include "../ai/AgentStepLimit.h"
#ifdef MIDIEDITOR_GENERATOR_ENABLED
#include "../generator/GeneratorAccount.h"
#include "../generator/MidiModelsSettingsWidget.h"
#include "SettingsDialog.h"
#endif
#include <QGridLayout>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QScopedValueRollback>
#include <QLabel>
#include <QLineEdit>
#include <QLocale>
#include <QComboBox>
#include <QCoreApplication>
#include <QPushButton>
#include <QStyle>
#include <QCheckBox>
#include <QSpinBox>
#include <QMessageBox>
#include <QClipboard>
#include <QGuiApplication>
#include <QJsonDocument>
#include <QJsonObject>
#include <QPointer>
#include <QRadioButton>
#include <QButtonGroup>
#include <QScrollArea>
#include <QTimer>

#include "../ai/AiClient.h"
#include "../ai/AiProviderIds.h"
#include "../ai/ChatGptAuth.h"
#include "../ai/ChatGptCredentials.h"
#include "../ai/EditorContext.h"
#include "../ai/HuggingFace.h"
#include "../ai/McpServer.h"
#include "../ai/ModelFavorites.h"
#include "../ai/ModelListCache.h"
#include "../ai/ModelListFetcher.h"

namespace {
// Qt::UserRole holds the PROVIDER ID on every provider-combo entry, including
// the stored-profile entries (which carry "custom"). The profile name lives
// here instead, so it can never leak into AI/provider or into a request.
constexpr int kProviderProfileRole = Qt::UserRole + 1;
// The LAST fixed entry of the provider combo; everything after it is the
// separator plus the stored profiles.
constexpr const char *kCustomProvider = "custom";

// The English name of a fixed provider entry, empty for another id. The combo
// shows it today; it is also the suggested name of a new provider profile,
// which is stored - so the suggestion never comes from the shown text.
QString fixedProviderName(const QString &id) {
    if (id == QLatin1String("openai")) return QStringLiteral("OpenAI");
    if (id == QLatin1String("openrouter")) return QStringLiteral("OpenRouter");
    if (id == QLatin1String("gemini")) return QStringLiteral("Google Gemini");
    if (id == QLatin1String("anthropic")) return QStringLiteral("Anthropic Claude");
    if (HuggingFace::isProvider(id)) return HuggingFace::displayName();
    if (id == QLatin1String("ollama")) return QStringLiteral("Ollama (local)");
    if (id == QLatin1String(kCustomProvider)) return QStringLiteral("Custom");
    return QString();
}

// The shown label of a fixed provider entry: the brand names stay as they
// are, the two descriptive entries are translated. Display only - the item
// data carries the id, and a stored name comes from fixedProviderName().
QString fixedProviderLabel(const QString &id) {
    if (id == QLatin1String("ollama"))
        return QCoreApplication::translate("AiSettingsWidget", "Ollama (local)");
    if (id == QLatin1String(kCustomProvider))
        return QCoreApplication::translate("AiSettingsWidget", "Custom");
    return fixedProviderName(id);
}
} // namespace

AiSettingsWidget::AiSettingsWidget(QSettings *settings, QWidget *parent)
    : SettingsWidget(tr("MidiPilot AI"), parent), _settings(settings), _keyVisible(false), _lastProvider() {

    QGridLayout *layout = new QGridLayout(this);
    setLayout(layout);
    setMinimumSize(400, 300);

    int row = 0;

    // Info box
    layout->addWidget(createInfoBox(tr("Configure the AI API connection for MidiPilot. "
                                       "Select your provider, enter an API key (if required), and choose a model.")),
                      row++, 0, 1, 3);

    layout->addWidget(separator(), row++, 0, 1, 3);

    // Phase 50: Provider profile - a named bundle of provider + base URL +
    // key + model. Lives directly above the fields it fills so the relation
    // is obvious. Deliberately NOT "Prompt Profiles" (further down): those
    // bind system prompts to models and never touch the connection.
    layout->addWidget(new QLabel(tr("Provider profile:")), row, 0);
    {
        QHBoxLayout *profileRow = new QHBoxLayout();
        profileRow->setContentsMargins(0, 0, 0, 0);
        profileRow->setSpacing(4);

        _providerProfileCombo = new QComboBox(this);
        _providerProfileCombo->setToolTip(
            tr("Named endpoint configurations: provider, base URL, API key and model.\n"
               "Selecting one fills the fields below - nothing is stored until you\n"
               "press OK. Editing a field afterwards switches back to (No profile).\n"
               "Not to be confused with Prompt Profiles, which bind system prompts\n"
               "to models."));
        _providerProfileCombo->setSizeAdjustPolicy(
            QComboBox::AdjustToMinimumContentsLengthWithIcon);
        _providerProfileCombo->setMinimumContentsLength(14);
        profileRow->addWidget(_providerProfileCombo, 1);

        _saveProfileButton = new QPushButton(tr("Save as…"), this);
        _saveProfileButton->setToolTip(
            tr("Store the current provider, base URL, API key and model under a name.\n"
               "This is also how a profile is edited: the name of the profile on\n"
               "screen is pre-filled - keep it to update that profile (you are\n"
               "asked first), or type a new one to save a copy or rename it."));
        connect(_saveProfileButton, &QPushButton::clicked,
                this, &AiSettingsWidget::onSaveProviderProfile);
        profileRow->addWidget(_saveProfileButton);

        _deleteProfileButton = new QPushButton(tr("Delete"), this);
        _deleteProfileButton->setToolTip(
            tr("Delete the selected provider profile. The fields keep their values."));
        _deleteProfileButton->setEnabled(false);
        connect(_deleteProfileButton, &QPushButton::clicked,
                this, &AiSettingsWidget::onDeleteProviderProfile);
        profileRow->addWidget(_deleteProfileButton);

        layout->addLayout(profileRow, row, 1, 1, 2);
    }
    row++;

#ifdef MIDIEDITOR_GENERATOR_ENABLED
    // The MIDI models' Space runs are on Hugging Face too, so a Hugging Face
    // profile can lend them its token - one key in the Settings for both.
    // Which profile does is chosen on the "MIDI Models" page (the one place
    // a token is handed to a Space, another author's program); this line
    // only says so under a profile that could, so the relation stays visible
    // where the token is entered.
    _creatorShareHint = new QLabel(this);
    _creatorShareHint->setWordWrap(true);
    _creatorShareHint->setTextFormat(Qt::RichText);
    _creatorShareHint->setStyleSheet("color: gray; font-size: 11px;");
    _creatorShareHint->setVisible(false);
    layout->addWidget(_creatorShareHint, row, 1, 1, 2);
    row++;
    connect(_creatorShareHint, &QLabel::linkActivated, this, [this]() {
        // like a click on the list: this page is accepted first
        if (auto *dialog = qobject_cast<SettingsDialog *>(window()))
            dialog->goToPageByType<MidiModelsSettingsWidget>();
    });
    connect(MidiModelsSettings::instance(), &MidiModelsSettings::changed,
            this, [this]() { updateCreatorShare(); });
#endif

    // Provider selection
    layout->addWidget(new QLabel(tr("Provider:")), row, 0);
    _providerCombo = new QComboBox(this);
    for (const char *id : {"openai", "openrouter", "gemini", "anthropic", "huggingface", "ollama", "custom"}) {
        _providerCombo->addItem(fixedProviderLabel(QLatin1String(id)), QLatin1String(id));
    }
    _providerCombo->setToolTip(
        tr("Where requests go. Below the separator, every saved provider profile\n"
           "appears as its own entry - picking one fills base URL, API key and\n"
           "model from that profile, exactly like picking it in the row above.\n"
           "The plain \"Custom\" entry is the unsaved, ad-hoc endpoint."));
    // Saved endpoints are first-class entries here, below a separator.
    populateProviderComboProfiles();
    QString currentProvider = _settings->value("AI/provider", "openai").toString();
    // The FIXED entry, never a profile entry that happens to carry the same
    // provider id: the profile the settings match is selected further down, by
    // updateProviderProfileSelection() reading the actual field values.
    // "chatgpt" has no entry of its own - it is the OpenAI entry in plan mode
    // (indexOfFixedProvider maps it).
    int provIdx = indexOfFixedProvider(currentProvider);
    if (provIdx >= 0) _providerCombo->setCurrentIndex(provIdx);
    layout->addWidget(_providerCombo, row, 1, 1, 2);
    row++;

    // OpenAI auth switch: one "OpenAI" entry, two ways to pay for it. Both can
    // be configured at the same time (the API key stays remembered under
    // AI/api_key/openai while the plan is in use); the choice is staged like
    // every other field and only accept() writes AI/provider.
    {
        //: label before the choice how OpenAI is paid for: "ChatGPT plan" or "API key"
        _authLabel = new QLabel(tr("Use:"), this);
        layout->addWidget(_authLabel, row, 0);
        _authRow = new QWidget(this);
        auto *authLayout = new QHBoxLayout(_authRow);
        authLayout->setContentsMargins(0, 0, 0, 0);
        authLayout->setSpacing(12);
        _authPlanRadio = new QRadioButton(tr("ChatGPT plan"), _authRow);
        _authKeyRadio = new QRadioButton(tr("API key"), _authRow);
        auto *authGroup = new QButtonGroup(_authRow);
        authGroup->setExclusive(true);
        authGroup->addButton(_authPlanRadio);
        authGroup->addButton(_authKeyRadio);
        _authPlanRadio->setToolTip(
            tr("Sign in with your ChatGPT account. Eligible usage counts toward your\n"
               "ChatGPT plan instead of being billed to an API key."));
        _authKeyRadio->setToolTip(
            tr("Use your OpenAI API key. Requests are billed to your OpenAI API account."));
        authLayout->addWidget(_authPlanRadio);
        authLayout->addWidget(_authKeyRadio);
        authLayout->addStretch(1);
        layout->addWidget(_authRow, row, 1, 1, 2);
        row++;

        const bool planSupported = ChatGptAuth::platformSupported();
        // The page opens on what is in force; for any other provider the
        // switch shows the mode the OpenAI entry was last used with, which is
        // what picking that entry will select.
        const bool planNow = AiProviderIds::isChatGpt(currentProvider)
                             || (currentProvider != AiProviderIds::openAi()
                                 && AiProviderIds::lastOpenAiMode(_settings)
                                        == AiProviderIds::planMode()
                                 && planSupported);
        (planNow ? _authPlanRadio : _authKeyRadio)->setChecked(true);
        if (!planSupported) {
            // A configuration that already says "chatgpt" stays visible as
            // such (so the user sees why nothing works and can switch), but
            // the plan cannot be chosen anew here.
            _authPlanRadio->setEnabled(AiProviderIds::isChatGpt(currentProvider));
            _authPlanRadio->setToolTip(
                tr("Not available on this system: signing in with ChatGPT needs a\n"
                   "system signature check that this platform does not provide."));
        }

        _accountLabel = new QLabel(tr("Account:"), this);
        layout->addWidget(_accountLabel, row, 0, Qt::AlignTop);
        _accountCard = new ChatGptAccountCard(_settings, this);
        layout->addWidget(_accountCard, row, 1, 1, 2);
        row++;
        _accountLabel->setVisible(false);
        _accountCard->setVisible(false);
    }

    // Base URL
    _baseUrlLabel = new QLabel(tr("Base URL:"), this);
    layout->addWidget(_baseUrlLabel, row, 0);
    _baseUrlEdit = new QLineEdit(this);
    _baseUrlEdit->setPlaceholderText("https://api.openai.com/v1");
    _baseUrlEdit->setText(_settings->value("AI/api_base_url", "https://api.openai.com/v1").toString());
    layout->addWidget(_baseUrlEdit, row, 1, 1, 2);
    row++;

    // API Key
    _apiKeyLabel = new QLabel(tr("API Key:"), this);
    layout->addWidget(_apiKeyLabel, row, 0);
    _apiKeyEdit = new QLineEdit(this);
    _apiKeyEdit->setEchoMode(QLineEdit::Password);
    _apiKeyEdit->setPlaceholderText("sk-...");
    // The ACTIVE key wins on the way in - see storedKeyForProvider(). The
    // per-provider memory is only consulted once the page really switches
    // provider.
    _apiKeyEdit->setText(storedKeyForProvider(currentProvider, /*initialLoad*/ true));
    // Dirty tracking for the per-provider key memory: textEdited() fires ONLY
    // on a user edit, so clearing the field by hand is distinguishable from the
    // setText() that a provider switch or a keyless profile performs. Without
    // that distinction an emptied key cannot be represented in the memory at
    // all - every writer skips the empty value - and it silently returns on the
    // next provider round-trip.
    connect(_apiKeyEdit, &QLineEdit::textEdited, this, [this](const QString &) {
        const QString shown = _lastProvider.isEmpty() && _providerCombo
                                  ? currentProviderId()
                                  : _lastProvider;
        if (!shown.isEmpty())
            _keyFieldEditedFor.insert(shown);
    });
    layout->addWidget(_apiKeyEdit, row, 1);

    //: button: show the API key in plain text
    _toggleKeyButton = new QPushButton(tr("Show"), this);
    _toggleKeyButton->setMinimumWidth(60);
    connect(_toggleKeyButton, &QPushButton::clicked, this, &AiSettingsWidget::onToggleKeyVisibility);
    layout->addWidget(_toggleKeyButton, row, 2);
    row++;

    // Where the Hugging Face token comes from; shown for that provider only
    // (updateKeyFieldHint).
    _huggingFaceHint = new QLabel(this);
    _huggingFaceHint->setWordWrap(true);
    _huggingFaceHint->setTextFormat(Qt::RichText);
    _huggingFaceHint->setOpenExternalLinks(true);
    _huggingFaceHint->setStyleSheet("color: gray; font-size: 11px;");
    _huggingFaceHint->setText(
        tr("Enter a Hugging Face access token. Create one at %1 and give it the permission "
           "\"Make calls to Inference Providers\".")
            .arg(QStringLiteral("<a href=\"%1\">huggingface.co/settings/tokens</a>")
                     .arg(HuggingFace::tokenPageUrl())));
    _huggingFaceHint->setVisible(HuggingFace::isProvider(currentProvider));
    layout->addWidget(_huggingFaceHint, row, 1, 1, 2);
    row++;

    // Model selection
    layout->addWidget(new QLabel(tr("Model:")), row, 0);
    _modelCombo = new QComboBox(this);
    _modelCombo->setEditable(true); // Allow custom model names

    // Populate models for current provider
    populateModelsForProvider(currentProvider);

    QString currentModel = _settings->value("AI/model", "gpt-5.4").toString();
    int idx = _modelCombo->findData(currentModel);
    if (idx >= 0) {
        _modelCombo->setCurrentIndex(idx);
    } else {
        _modelCombo->setEditText(currentModel);
    }
    layout->addWidget(_modelCombo, row, 1);

    _refreshModelsButton = new QPushButton(this);
    _refreshModelsButton->setIcon(style()->standardIcon(QStyle::SP_BrowserReload));
    _refreshModelsButton->setToolTip(tr("Refresh model list from provider"));
    _refreshModelsButton->setFixedWidth(32);
    connect(_refreshModelsButton, &QPushButton::clicked, this, &AiSettingsWidget::onRefreshModels);
    layout->addWidget(_refreshModelsButton, row, 2);
    row++;

        _forceStreamingButton = new QPushButton(tr("Streaming OK"), this);
        _forceStreamingButton->setToolTip(tr("Clears the temporary streaming fallback block for the selected model and tries live streaming again on the next request."));
        _forceStreamingButton->setEnabled(false);
        connect(_forceStreamingButton, &QPushButton::clicked,
            this, &AiSettingsWidget::onForceStreamingForCurrentModel);
        layout->addWidget(_forceStreamingButton, row, 1, 1, 2);
        row++;

    // ⭐ Favourites button
    auto *favBtn = new QPushButton(tr("Manage favourites\u2026"), this);
    favBtn->setToolTip(tr("Pick the models that should appear in the dropdowns.\n"
                          "Image / audio / video / embedding models are filtered out automatically."));
    connect(favBtn, &QPushButton::clicked, this, [this]() {
        ModelFavoritesDialog dlg(this);
        if (dlg.exec() == QDialog::Accepted) {
            const QString p = currentProviderId();
            // Remember the model ID, not the displayed label: findData()
            // below matches ids, so a favourite whose display name differs
            // from its id used to fall through to "first entry" and quietly
            // change the configured model.
            const QString keepModel = currentModelId();
            populateModelsForProvider(p);
            int idx = _modelCombo->findData(keepModel);
            if (idx >= 0) _modelCombo->setCurrentIndex(idx);
            else if (!keepModel.isEmpty()) _modelCombo->setEditText(keepModel);
            else if (_modelCombo->count() > 0) _modelCombo->setCurrentIndex(0);
            updateStreamingBlockStatus();
        }
    });
    layout->addWidget(favBtn, row, 1, 1, 2);
    row++;

    // Phase 29: Prompt profiles button.
    auto *promptBtn = new QPushButton(tr("Prompt Profiles\u2026"), this);
    promptBtn->setToolTip(tr("Bind a custom system prompt to specific models.\n"
                             "Useful when one model needs different rules than others\n"
                             "(e.g. the shipped 'GPT-5.5 Decisive' built-in)."));
    connect(promptBtn, &QPushButton::clicked, this, [this]() {
        PromptProfileStore store;
        PromptProfilesDialog dlg(&store, this);
        dlg.exec();
        refillTaskCombo(_taskCombo->currentData().toString());
    });
    layout->addWidget(promptBtn, row, 1, 1, 2);
    row++;

    // Phase 56: the same choice as in the MidiPilot panel.
    layout->addWidget(new QLabel(tr("Task:")), row, 0);
    _taskCombo = new QComboBox(this);
    _taskCombo->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    _taskCombo->setMinimumContentsLength(12);
    _taskCombo->setToolTip(tr("Instructions you write once for a recurring job. Choose a task, and from then on a\n"
                              "short request is enough - MidiPilot and connected MCP clients know the rest.\n"
                              "Tasks are written in the prompt profiles."));
    refillTaskCombo(PromptProfileStore().chosenTask().id);
    connect(_taskCombo, QOverload<int>::of(&QComboBox::activated), this, [this]() {
        // Shown at once, because OK writes this page's FFXIV box as well
        const QString id = _taskCombo->currentData().toString();
        const QList<PromptProfile> tasks = PromptProfileStore().tasks();
        for (const PromptProfile &task : tasks) {
            if (task.id == id && task.taskFfxivMode)
                _ffxivCheck->setChecked(true);
        }
    });
    layout->addWidget(_taskCombo, row, 1, 1, 2);
    row++;

    // Models status label (e.g. "updated 2 days ago" / "never refreshed")
    _modelsStatusLabel = new QLabel(this);
    _modelsStatusLabel->setStyleSheet("color: gray; font-size: 11px;");
    updateModelsStatusLabel(currentProvider);
    layout->addWidget(_modelsStatusLabel, row, 1, 1, 2);
    row++;

    // Output token limit: Automatic or a step. Stored as before in
    // AI/max_token_enabled + AI/max_token_limit, so a limit set with the old
    // free number field is kept and shown as its own entry.
    layout->addWidget(new QLabel(tr("Token Limit:")), row, 0);
    _tokenLimitCombo = new QComboBox(this);
    _tokenLimitCombo->addItem(tr("Automatic (the model's maximum)"), 0);
    for (int step : {8000, 16000, 32000, 64000, 128000})
        _tokenLimitCombo->addItem(tr("%Ln token(s)", nullptr, step), step);
    {
        const int stored = _settings->value("AI/max_token_limit", 16384).toInt();
        if (_settings->value("AI/max_token_enabled", false).toBool() && stored > 0) {
            int idx = _tokenLimitCombo->findData(stored);
            if (idx < 0) {
                _tokenLimitCombo->addItem(tr("%Ln token(s)", nullptr, stored), stored);
                idx = _tokenLimitCombo->count() - 1;
            }
            _tokenLimitCombo->setCurrentIndex(idx);
        }
    }
    _tokenLimitCombo->setToolTip(tr(
        "The most tokens one answer may use - thinking counts toward it.\n"
        "Automatic lets the model use its full output capacity (recommended).\n"
        "A step caps the cost of a single answer; a step above what the selected\n"
        "model can write is lowered to the model's maximum.\n"
        "Agent mode with OpenAI GPT-5 and GPT-6 models always runs on Automatic."));
    layout->addWidget(_tokenLimitCombo, row, 1);
    _tokenLimitHint = new QLabel(this);
    _tokenLimitHint->setStyleSheet("color: gray; font-size: 11px;");
    layout->addWidget(_tokenLimitHint, row, 2);
    row++;

    // Connect provider changes (after _modelCombo is created)
    connect(_providerCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &AiSettingsWidget::onProviderChanged);
        connect(_modelCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &AiSettingsWidget::updateStreamingBlockStatus);
    // The radios are an exclusive pair, so every change toggles the plan radio
    // (checked or unchecked) exactly once - one handler per change.
    connect(_authPlanRadio, &QRadioButton::toggled,
            this, &AiSettingsWidget::onAuthModeChanged);
    connect(_accountCard, &ChatGptAccountCard::refreshModelsRequested, this, [this]() {
        // Only while the page is in plan mode (the card is visible only then;
        // this guards a late click): another provider's list must never be
        // refreshed through the plan's token flow.
        if (AiProviderIds::isChatGpt(currentProviderId()))
            fetchChatGptModels(/*asConnectionTest*/ false);
    });
    if (ChatGptAuth *auth = ChatGptAuth::instance()) {
        // The account refreshes the plan's model list itself (after a sign-in,
        // for instance). Show the new list when the page is in plan mode.
        connect(auth, &ChatGptAuth::modelsRefreshed, this, [this](bool ok, const QString &error) {
            if (!AiProviderIds::isChatGpt(currentProviderId()))
                return;
            if (!ok) {
                if (_modelsStatusLabel && !error.isEmpty())
                    _modelsStatusLabel->setText(tr("Refresh failed: %1").arg(error));
                return;
            }
            const QString keepModel = currentModelId();
            populateModelsForProvider(AiProviderIds::chatGpt());
            const int idx = _modelCombo->findData(keepModel);
            if (idx >= 0)
                _modelCombo->setCurrentIndex(idx);
            else if (!keepModel.isEmpty())
                _modelCombo->setEditText(keepModel);
            else if (_modelCombo->count() > 0)
                _modelCombo->setCurrentIndex(0);
            updateModelsStatusLabel(AiProviderIds::chatGpt());
            updateStreamingBlockStatus();
            updateProviderProfileSelection();
        });
        // Keep the models line in step with the account (signed in, signed
        // out, sign-in expired).
        connect(auth, &ChatGptAuth::stateChanged, this, [this]() {
            if (AiProviderIds::isChatGpt(currentProviderId()))
                updateModelsStatusLabel(AiProviderIds::chatGpt());
        });
    }
    connect(_accountCard, &ChatGptAccountCard::useApiKeyRequested, this, [this]() {
        // Explicit, staged switch to the API key - never done silently. The
        // key field gets the focus so a missing key is obvious.
        revealOpenAiAuth(/*planMode*/ false);
    });
    // Apply current provider state (hides API key for local, sets URL)
    onProviderChanged(_providerCombo->currentIndex());
    // ... and put the model from the settings back: the call above repopulates
    // the list and lands on entry 0, which would show (and on OK save) a model
    // the user never picked - and would make every stored provider profile
    // look edited the moment the page opens.
    {
        int savedIdx = _modelCombo->findData(currentModel);
        if (savedIdx >= 0)
            _modelCombo->setCurrentIndex(savedIdx);
        else if (!currentModel.isEmpty())
            _modelCombo->setEditText(currentModel);
    }
        updateStreamingBlockStatus();

    // Phase 50: keep both pickers in sync with the fields. They show the
    // page's SELECTION STATE (see _selectedProviderProfile): an edit that
    // leaves the selected profile's endpoint drops it, and the profile row
    // additionally falls back to "(No profile)" on a model change.
    connect(_providerProfileCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &AiSettingsWidget::onProviderProfileSelected);
    connect(_providerCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &AiSettingsWidget::updateProviderProfileSelection);
    connect(_baseUrlEdit, &QLineEdit::textChanged,
            this, &AiSettingsWidget::updateProviderProfileSelection);
    // Typing a local URL under "Custom" makes the endpoint keyless - say so
    // while it is being typed, not only after a provider switch.
    connect(_baseUrlEdit, &QLineEdit::textChanged,
            this, &AiSettingsWidget::updateKeyFieldHint);
    connect(_apiKeyEdit, &QLineEdit::textChanged,
            this, &AiSettingsWidget::updateProviderProfileSelection);
    connect(_modelCombo, &QComboBox::currentTextChanged,
            this, &AiSettingsWidget::updateProviderProfileSelection);
    connect(_modelCombo, &QComboBox::currentTextChanged,
            this, &AiSettingsWidget::updateTokenLimitHint);
    connect(_tokenLimitCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &AiSettingsWidget::updateTokenLimitHint);
    updateTokenLimitHint();
    // The page is opening, so there is no local selection state yet - this is
    // one of the moments where it may be derived at all, and it is derived from
    // the VALIDATED global hint alone. Never by scanning the stored profiles
    // for one that fits: that scan is what made picking "OpenAI" come back as
    // a profile which merely shares OpenAI's endpoint. Judged against the
    // fields, which are final here (provider pass and model restore above), so
    // the state agrees with what the page actually shows from the first frame.
    _selectedProviderProfile = ProviderProfileStore::validatedActiveProfileName(
        currentProviderId(), _baseUrlEdit->text().trimmed(),
        _apiKeyEdit->text().trimmed());
    populateProviderProfiles();

    // Thinking / Reasoning toggle
    layout->addWidget(new QLabel(tr("Thinking:")), row, 0);
    _thinkingCheck = new QCheckBox(tr("Enable reasoning (for o-series and GPT-5.x models)"), this);
    _thinkingCheck->setChecked(_settings->value("AI/thinking_enabled", true).toBool());
    layout->addWidget(_thinkingCheck, row, 1, 1, 2);
    row++;

    // Reasoning effort
    _effortLabel = new QLabel(tr("Reasoning Effort:"), this);
    layout->addWidget(_effortLabel, row, 0);
    _effortCombo = new QComboBox(this);
    _effortCombo->addItem(tr("None (no reasoning, fastest)"), "none");
    _effortCombo->addItem(tr("Low (fast, less thorough)"), "low");
    _effortCombo->addItem(tr("Medium (balanced)"), "medium");
    _effortCombo->addItem(tr("High (thorough, slower)"), "high");
    _effortCombo->addItem(tr("Extra High (most thorough)"), "xhigh");
    // "max" is a gpt-6 (Astra) and Claude level; every other model is sent
    // Extra High instead (AiClient::reasoningEffortForModel,
    // AnthropicMessages::effortFor), so the choice is safe to keep when
    // switching models.
    _effortCombo->addItem(tr("Max (GPT-6 Astra, Claude; other models use Extra High)"), "max");
    QString currentEffort = _settings->value("AI/reasoning_effort", "medium").toString();
    int effortIdx = _effortCombo->findData(currentEffort);
    if (effortIdx >= 0) _effortCombo->setCurrentIndex(effortIdx);
    layout->addWidget(_effortCombo, row, 1, 1, 2);
    row++;

    // Show/hide effort based on thinking toggle
    auto updateEffortVisibility = [this]() {
        bool on = _thinkingCheck->isChecked();
        _effortLabel->setVisible(on);
        _effortCombo->setVisible(on);
    };
    connect(_thinkingCheck, &QCheckBox::toggled, this, updateEffortVisibility);
    updateEffortVisibility();

    // Live streaming for the agent loop (Phase 25.1)
    layout->addWidget(new QLabel(tr("Live Streaming:")), row, 0);
    _streamingCheck = new QCheckBox(
        tr("Stream agent responses live (text + tool-call arguments)"), this);
    _streamingCheck->setToolTip(
        tr("When enabled, MidiPilot streams the AI's response token-by-token "
           "instead of waiting for the full reply. Recommended; turn off only "
           "if your network is flaky or your provider's SSE implementation is "
           "buggy.\n"
           "The ChatGPT plan always streams - OpenAI requires it for plan "
           "requests - whatever this setting says."));
    QString streamMode = _settings->value("AI/streaming_mode", "on").toString();
    _streamingCheck->setChecked(streamMode != "off");
    layout->addWidget(_streamingCheck, row, 1, 1, 2);
    row++;

    layout->addWidget(separator(), row++, 0, 1, 3);

    // Context range (surrounding measures)
    layout->addWidget(new QLabel(tr("Context Range:")), row, 0);
    _contextMeasuresSpin = new QSpinBox(this);
    _contextMeasuresSpin->setRange(0, 50);
    _contextMeasuresSpin->setValue(_settings->value("AI/context_measures", 5).toInt());
    // The unit after the number follows the number (1 measure, 2 measures).
    auto updateMeasuresSuffix = [this](int measures) {
        //: spin box suffix after the number of measures (with its leading space)
        _contextMeasuresSpin->setSuffix(tr(" measure(s)", "spin box suffix", measures));
    };
    updateMeasuresSuffix(_contextMeasuresSpin->value());
    connect(_contextMeasuresSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, updateMeasuresSuffix);
    _contextMeasuresSpin->setSpecialValueText(tr("Off (no surrounding context)"));
    _contextMeasuresSpin->setToolTip(tr("Number of measures before and after the cursor to include as context.\n"
                                        "Higher values give the AI more musical context but cost more tokens.\n"
                                        "Set to 0 to disable surrounding context."));
    layout->addWidget(_contextMeasuresSpin, row, 1);

    _contextEstimateLabel = new QLabel(this);
    _contextEstimateLabel->setStyleSheet("color: gray; font-size: 11px;");
    layout->addWidget(_contextEstimateLabel, row, 2);
    row++;

    // FFXIV Bard Performance mode
    layout->addWidget(new QLabel(tr("FFXIV Mode:")), row, 0);
    _ffxivCheck = new QCheckBox(tr("Enable FFXIV Bard Performance mode"), this);
    _ffxivCheck->setChecked(_settings->value("AI/ffxiv_mode", false).toBool());
    _ffxivCheck->setToolTip(tr("When enabled, MidiPilot constrains output to FFXIV Bard Performance rules:\n"
                               "- All notes in C3-C6 (MIDI 48-84), player auto-transposes\n"
                               "- Monophonic per track (one note at a time)\n"
                               "- Track names must match valid instrument names\n"
                               "- Drums are separate tonal tracks (no GM drum kit)\n"
                               "- Each track needs its own channel with program_change at tick 0"));
    layout->addWidget(_ffxivCheck, row, 1, 1, 2);
    row++;

    // System Prompts
    layout->addWidget(new QLabel(tr("System Prompts:")), row, 0);
    _editPromptsButton = new QPushButton(tr("Edit System Prompts..."), this);
    _editPromptsButton->setToolTip(tr("Open the system prompt editor to customize AI behavior"));
    connect(_editPromptsButton, &QPushButton::clicked, this, &AiSettingsWidget::onEditSystemPrompts);
    layout->addWidget(_editPromptsButton, row, 1);
    _promptsStatusLabel = new QLabel(this);
    if (EditorContext::hasCustomPrompts()) {
        _promptsStatusLabel->setText(QString::fromUtf8("\xe2\x97\x8f ") + tr("Custom", "system prompts: customised"));
        _promptsStatusLabel->setStyleSheet("color: green;");
    } else {
        _promptsStatusLabel->setText(QString::fromUtf8("\xe2\x97\x8b ") + tr("Default", "system prompts: the built-in ones"));
        _promptsStatusLabel->setStyleSheet("color: gray;");
    }
    layout->addWidget(_promptsStatusLabel, row, 2);
    row++;

    layout->addWidget(separator(), row++, 0, 1, 3);

    // Agent step limit: off = the Agent works until it is done (or Stop)
    layout->addWidget(new QLabel(tr("Agent Max Steps:")), row, 0);
    {
        auto *box = new QWidget(this);
        auto *h = new QHBoxLayout(box);
        h->setContentsMargins(0, 0, 0, 0);
        _agentLimitStepsCheck = new QCheckBox(tr("Limit steps per request"), box);
        _agentLimitStepsCheck->setChecked(AgentStepLimit::enabled(*_settings));
        _agentLimitStepsCheck->setToolTip(tr("Off: the Agent keeps working until the task is done - Stop in the panel\n"
                                             "ends a run at any time. On: at the number set, the Agent asks whether\n"
                                             "to continue."));
        _agentMaxStepsSpin = new QSpinBox(box);
        _agentMaxStepsSpin->setRange(AgentStepLimit::kMinSteps, AgentStepLimit::kMaxSteps);
        _agentMaxStepsSpin->setValue(AgentStepLimit::steps(*_settings));
        _agentMaxStepsSpin->setToolTip(tr("Steps (rounds of tool calls) per request before the Agent asks whether\n"
                                          "to continue (1-999)."));
        _agentMaxStepsSpin->setEnabled(_agentLimitStepsCheck->isChecked());
        connect(_agentLimitStepsCheck, &QCheckBox::toggled, _agentMaxStepsSpin, &QWidget::setEnabled);
        h->addWidget(_agentLimitStepsCheck);
        h->addWidget(_agentMaxStepsSpin, 1);
        layout->addWidget(box, row, 1);
    }
    row++;

    // What an AI save does with a MIDI file the user opened (MidiPilot and MCP)
    layout->addWidget(new QLabel(tr("AI saves your file:")), row, 0);
    _existingFileSaveCombo = new QComboBox(this);
    _existingFileSaveCombo->addItem(tr("Ask each time"), QStringLiteral("ask"));
    _existingFileSaveCombo->addItem(tr("Always save a copy"), QStringLiteral("copy"));
    _existingFileSaveCombo->addItem(tr("Always overwrite"), QStringLiteral("overwrite"));
    {
        const int idx = _existingFileSaveCombo->findData(
            _settings->value("AI/existing_file_save", QStringLiteral("ask")).toString());
        _existingFileSaveCombo->setCurrentIndex(idx >= 0 ? idx : 0);
    }
    //: the three choices are the items of this list (Ask each time / Always save a copy / Always overwrite)
    _existingFileSaveCombo->setToolTip(
        tr("When MidiPilot or an MCP client saves a document you opened from a MIDI file:\n"
           "- Ask each time: the AI asks you whether to overwrite the file or save a copy\n"
           "  (<name>.midipilot.mid / <name>.mcp.mid); your answer counts for that tab.\n"
           "- Always save a copy: the file stays untouched, the tab continues on the copy.\n"
           "- Always overwrite: the file itself is saved, like Ctrl+S.\n"
           "Other files are never overwritten by the AI."));
    layout->addWidget(_existingFileSaveCombo, row, 1);
    row++;

    auto updateEstimate = [this]() {
        int m = _contextMeasuresSpin->value();
        if (m == 0) {
            _contextEstimateLabel->setText(tr("No extra context"));
        } else {
            // Rough estimate: ~10-30 tokens per event, ~4-16 events per measure per track
            // Conservative: ~15 tokens/event * 8 events/measure * N tracks * 2*M measures
            _contextEstimateLabel->setText(tr("\xc2\xb1%n measure(s) around cursor", nullptr, m));
        }
    };
    connect(_contextMeasuresSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, updateEstimate);
    updateEstimate();

    layout->addWidget(separator(), row++, 0, 1, 3);

    // --- MCP Server section ---
    layout->addWidget(new QLabel(tr("<b>MCP Server</b>")), row++, 0, 1, 3);

    layout->addWidget(new QLabel(tr("Enable:")), row, 0);
    _mcpEnableCheck = new QCheckBox(tr("Start MCP server on launch"), this);
    _mcpEnableCheck->setChecked(_settings->value("MCP/enabled", false).toBool());
    _mcpEnableCheck->setToolTip(tr("When enabled, MidiEditor exposes its MIDI editing tools via the\n"
                                   "Model Context Protocol (MCP). Any MCP-compatible AI client\n"
                                   "(Claude Desktop, VS Code Copilot, Cursor, etc.) can connect\n"
                                   "and use the tools to edit MIDI files."));
    connect(_mcpEnableCheck, &QCheckBox::toggled, this, [this](bool checked) {
        // Live start/stop the MCP server when checkbox changes
        if (!_mcpServer) return;
        if (checked) {
            quint16 port = static_cast<quint16>(_mcpPortSpin->value());
            QString token = _mcpTokenEdit->text().trimmed();
            _mcpServer->setAuthToken(token.isEmpty() ? QString() : token);
            if (!_mcpServer->isRunning() || _mcpServer->port() != port) {
                _mcpServer->stop();
                _mcpServer->start(port);
            }
        } else {
            _mcpServer->stop();
        }
        updateMcpStatus();
    });
    layout->addWidget(_mcpEnableCheck, row, 1, 1, 2);
    row++;

    layout->addWidget(new QLabel(tr("Port:")), row, 0);
    _mcpPortSpin = new QSpinBox(this);
    _mcpPortSpin->setRange(1024, 65535);
    _mcpPortSpin->setValue(_settings->value("MCP/port", 9420).toInt());
    _mcpPortSpin->setToolTip(tr("TCP port for the MCP server (localhost only)."));
    layout->addWidget(_mcpPortSpin, row, 1);

    _mcpStatusLabel = new QLabel(this);
    _mcpStatusLabel->setStyleSheet("color: gray;");
    _mcpStatusLabel->setText(tr("Stopped"));
    layout->addWidget(_mcpStatusLabel, row, 2);
    row++;

    layout->addWidget(new QLabel(tr("Auth Token:")), row, 0);
    _mcpTokenEdit = new QLineEdit(this);
    _mcpTokenEdit->setEchoMode(QLineEdit::Password);
    _mcpTokenEdit->setPlaceholderText(tr("(optional - leave empty for no auth)"));
    _mcpTokenEdit->setText(_settings->value("MCP/auth_token").toString());
    _mcpTokenEdit->setToolTip(tr("Optional Bearer token for authentication.\n"
                                 "If set, MCP clients must include it in the Authorization header."));
    layout->addWidget(_mcpTokenEdit, row, 1);

    QPushButton *generateTokenBtn = new QPushButton(tr("Generate"), this);
    generateTokenBtn->setMinimumWidth(80);
    connect(generateTokenBtn, &QPushButton::clicked, this, [this]() {
        _mcpTokenEdit->setText(McpServer::generateToken());
        _mcpTokenEdit->setEchoMode(QLineEdit::Normal);
    });
    layout->addWidget(generateTokenBtn, row, 2);
    row++;

    // Copy config button
    layout->addWidget(new QLabel(tr("Client Config:")), row, 0);
    _mcpCopyConfigButton = new QPushButton(tr("Copy MCP Config to Clipboard"), this);
    _mcpCopyConfigButton->setToolTip(tr("Copies the JSON config snippet that MCP clients need.\n"
                                        "Paste it into your client's MCP configuration file."));
    connect(_mcpCopyConfigButton, &QPushButton::clicked, this, [this]() {
        int port = _mcpPortSpin->value();
        QString token = _mcpTokenEdit->text().trimmed();

        QJsonObject config;
        config["url"] = QString("http://localhost:%1/mcp").arg(port);
        if (!token.isEmpty()) {
            QJsonObject headers;
            headers["Authorization"] = QString("Bearer %1").arg(token);
            config["headers"] = headers;
        }
        QJsonObject wrapper;
        wrapper["midieditor"] = config;
        QString json = QJsonDocument(wrapper).toJson(QJsonDocument::Indented);

        QGuiApplication::clipboard()->setText(json);
        _mcpCopyConfigButton->setText(tr("Copied!"));
        QTimer::singleShot(2000, this, [this]() {
            _mcpCopyConfigButton->setText(tr("Copy MCP Config to Clipboard"));
        });
    });
    layout->addWidget(_mcpCopyConfigButton, row, 1, 1, 2);
    row++;

    layout->addWidget(separator(), row++, 0, 1, 3);

    // Test connection button and status
    _testButton = new QPushButton(tr("Test Connection"), this);
    connect(_testButton, &QPushButton::clicked, this, &AiSettingsWidget::onTestConnection);
    layout->addWidget(_testButton, row, 0, 1, 1);

    _statusLabel = new QLabel("", this);
    _statusLabel->setWordWrap(true);
    layout->addWidget(_statusLabel, row, 1, 1, 2);
    row++;

    // Spacer
    layout->setRowStretch(row, 1);
}

void AiSettingsWidget::setMcpServer(McpServer *server) {
    _mcpServer = server;
    if (_mcpServer) {
        connect(_mcpServer, &McpServer::started, this, [this]() {
            _mcpEnableCheck->blockSignals(true);
            _mcpEnableCheck->setChecked(true);
            _mcpEnableCheck->blockSignals(false);
            updateMcpStatus();
        });
        connect(_mcpServer, &McpServer::stopped, this, [this]() {
            _mcpEnableCheck->blockSignals(true);
            _mcpEnableCheck->setChecked(false);
            _mcpEnableCheck->blockSignals(false);
            updateMcpStatus();
        });
    }
    updateMcpStatus();
}

void AiSettingsWidget::updateMcpStatus() {
    bool running = _mcpServer && _mcpServer->isRunning();

    // Sync checkbox with actual server state
    _mcpEnableCheck->blockSignals(true);
    _mcpEnableCheck->setChecked(running);
    _mcpEnableCheck->blockSignals(false);

    if (running) {
        _mcpStatusLabel->setText(tr("Running on port %1").arg(_mcpServer->port()));
        _mcpStatusLabel->setStyleSheet("color: green;");
    } else {
        _mcpStatusLabel->setText(tr("Stopped"));
        _mcpStatusLabel->setStyleSheet("color: gray;");
    }
}

void AiSettingsWidget::refillTaskCombo(const QString &selectId) {
    _taskCombo->clear();
    //: no task chosen
    _taskCombo->addItem(tr("None", "task"), QString());
    const QList<PromptProfile> tasks = PromptProfileStore().tasks();
    for (const PromptProfile &task : tasks)
        _taskCombo->addItem(task.name.isEmpty() ? tr("(unnamed)") : task.name, task.id);
    // A task that was deleted or disabled meanwhile: back to None
    _taskCombo->setCurrentIndex(qMax(0, _taskCombo->findData(selectId)));
}

bool AiSettingsWidget::accept() {
    // "chatgpt" when the OpenAI entry is on "ChatGPT plan". The key field is
    // empty in that mode (storedKeyForProvider), so AI/api_key below becomes
    // "" while the OpenAI API key stays in AI/api_key/openai - written by the
    // provider switch when the user left "API key" (rememberKeyFieldFor).
    QString provider = currentProviderId();
    _settings->setValue("AI/provider", provider);
    // The OpenAI entry's last mode, so the footer and the next visit offer the
    // same choice. A no-op for every other provider.
    AiProviderIds::rememberOpenAiMode(_settings, provider);
    // An empty Custom URL means "not entered yet", never "wipe my endpoint":
    // clicking the Custom entry out of curiosity and closing the dialog must
    // not stage an empty base URL over a working configuration.
    const QString baseUrlField = _baseUrlEdit->text().trimmed();
    const bool commitBaseUrl =
        provider != QLatin1String("custom") || !baseUrlField.isEmpty();
    if (commitBaseUrl)
        _settings->setValue("AI/api_base_url", baseUrlField);
    // The endpoint that is REALLY in force from here on: the field when it is
    // committed, otherwise the stored URL that stays active. Every judgement
    // below has to use this one - validating the profile hint against an empty
    // field we just refused to write would clear (or keep) the hint for an
    // endpoint the app is not on.
    const QString effectiveBaseUrl =
        commitBaseUrl ? baseUrlField
                      : _settings->value("AI/api_base_url").toString().trimmed();
    // Save API key per-provider and as active key. The ACTIVE key follows the
    // field exactly (an empty field really does mean "send no key"); the
    // per-provider MEMORY follows it only where the user was really on this
    // provider - same rule as the provider switch (\ref rememberKeyFieldFor),
    // so closing this page while a keyless local profile is applied cannot
    // destroy the remembered key of that provider, while a key the user cleared
    // here stays cleared instead of coming back on the next switch.
    QString key = _apiKeyEdit->text().trimmed();
    // ... and a key POURED from the selected profile is that profile's, never
    // the provider's: closing the page on a profile must not overwrite the key
    // the user keeps for the plain provider entry.
    rememberKeyFieldFor(provider, _selectedProviderProfile);
    // Same for the ad-hoc Custom endpoint: confirming the dialog on an unsaved
    // custom URL is what makes it THE ad-hoc endpoint the "Custom" entry offers
    // next time. A URL that belongs to a stored profile is skipped inside.
    // The EFFECTIVE URL, for the same reason as the hint: an empty field we
    // refused to commit must not drop the memory of the endpoint that stays
    // in force either.
    rememberAdHocCustomBaseUrl(provider, effectiveBaseUrl, key);
    _settings->setValue("AI/api_key", key);
    QString model = currentModelId();
    _settings->setValue("AI/model", model);
    // Phase 50: remember which provider profile this connection came from - the
    // page's own selection state, NOT a scan over the stored profiles. Picking
    // the fixed "OpenAI" entry while a profile happens to describe OpenAI's
    // default endpoint writes NO hint, so reopening the dialog shows OpenAI
    // again instead of that profile. A profile selection whose endpoint the
    // user then edited degrades to no hint the same way.
    ProviderProfileStore::setActiveProfileHint(
        ProviderProfileStore::hintForSelection(_selectedProviderProfile, provider,
                                               effectiveBaseUrl, key));
    _settings->setValue("AI/thinking_enabled", _thinkingCheck->isChecked());
    _settings->setValue("AI/reasoning_effort", _effortCombo->currentData().toString());
    _settings->setValue("AI/streaming_mode",
        _streamingCheck->isChecked() ? "on" : "off");
    _settings->setValue("AI/context_measures", _contextMeasuresSpin->value());
    _settings->setValue(AgentStepLimit::enabledKey(), _agentLimitStepsCheck->isChecked());
    _settings->setValue(AgentStepLimit::stepsKey(), _agentMaxStepsSpin->value());
    _settings->setValue("AI/existing_file_save", _existingFileSaveCombo->currentData().toString());
    // Before the FFXIV box: choosing a task can turn the mode on, and the box on
    // this page has the last word.
    {
        PromptProfileStore profiles;
        const QString task = _taskCombo->currentData().toString();
        if (task != profiles.chosenTask().id)
            profiles.setChosenTask(task);
    }
    _settings->setValue("AI/ffxiv_mode", _ffxivCheck->isChecked());
    // Automatic keeps the last chosen step in AI/max_token_limit.
    const int tokenLimit = _tokenLimitCombo->currentData().toInt();
    _settings->setValue("AI/max_token_enabled", tokenLimit > 0);
    if (tokenLimit > 0)
        _settings->setValue("AI/max_token_limit", tokenLimit);
    _settings->setValue("MCP/enabled", _mcpEnableCheck->isChecked());
    _settings->setValue("MCP/port", _mcpPortSpin->value());
    _settings->setValue("MCP/auth_token", _mcpTokenEdit->text().trimmed());
    return true;
}

QIcon AiSettingsWidget::icon() {
    return QIcon(":/run_environment/graphics/tool/ai_settings.png");
}

void AiSettingsWidget::onTestConnection() {
    QString provider = currentProviderId();
    if (AiProviderIds::isChatGpt(provider)) {
        // The plan check is the model-list GET: it proves the sign-in works
        // and spends no plan usage (a test prompt would).
        fetchChatGptModels(/*asConnectionTest*/ true);
        return;
    }
    QString key = _apiKeyEdit->text().trimmed();

    // Local endpoints (Ollama, a Custom server on this machine) need no API
    // key; everyone else does. One rule, defined by the client itself, so a
    // keyless local Custom profile is testable here too.
    const bool keyRequired =
        AiClient::providerRequiresKey(provider, _baseUrlEdit->text().trimmed());
    if (keyRequired && key.isEmpty()) {
        _statusLabel->setStyleSheet("color: red;");
        _statusLabel->setText(tr("Please enter an API key first."));
        return;
    }

    _testButton->setEnabled(false);
    _statusLabel->setStyleSheet("color: gray;");
    _statusLabel->setText(tr("Testing connection..."));

    // Every AiClient setter below PERSISTS into the shared store, and the
    // running client re-reads AI/api_key per request - so a mere test used to
    // put the tested provider/endpoint/key/model in force even when the page
    // was then closed with Cancel. Only accept() may commit a configuration:
    // snapshot those four keys and put them back once the request is built.
    // testConnection() reads everything it needs synchronously and a test
    // request is never auto-retried, so the restore cannot race the probe.
    const QStringList testedKeys{QStringLiteral("AI/provider"),
                                 QStringLiteral("AI/api_base_url"),
                                 QStringLiteral("AI/api_key"),
                                 QStringLiteral("AI/model")};
    QList<QVariant> savedValues;
    savedValues.reserve(testedKeys.size());
    for (const QString &k : testedKeys) {
        // An invalid QVariant records "key was not there" - restoring it as an
        // empty value would leave a written-but-blank setting behind.
        savedValues.append(_settings->contains(k) ? _settings->value(k) : QVariant());
    }

    AiClient *client = new AiClient(this);
    client->setProvider(provider);
    client->setApiBaseUrl(_baseUrlEdit->text().trimmed());
    client->setApiKey(key);
    // currentModelId(): the id, or what the user typed - never the text of
    // a placeholder entry such as "(enter model name)" (Phase 54, D5).
    client->setModel(currentModelId());
    connect(client, &AiClient::connectionTestResult, this, &AiSettingsWidget::onTestResult);
    connect(client, &AiClient::connectionTestResult, client, &QObject::deleteLater);
    client->testConnection();

    for (int i = 0; i < testedKeys.size(); ++i) {
        if (savedValues.at(i).isValid())
            _settings->setValue(testedKeys.at(i), savedValues.at(i));
        else
            _settings->remove(testedKeys.at(i));
    }
}

void AiSettingsWidget::onTestResult(bool success, const QString &message) {
    _testButton->setEnabled(true);
    if (success) {
        _statusLabel->setStyleSheet("color: green;");
    } else {
        _statusLabel->setStyleSheet("color: red;");
    }
    _statusLabel->setText(message);
}

void AiSettingsWidget::onToggleKeyVisibility() {
    _keyVisible = !_keyVisible;
    if (_keyVisible) {
        _apiKeyEdit->setEchoMode(QLineEdit::Normal);
        //: button: hide the API key again
        _toggleKeyButton->setText(tr("Hide"));
    } else {
        _apiKeyEdit->setEchoMode(QLineEdit::Password);
        //: button: show the API key in plain text
        _toggleKeyButton->setText(tr("Show"));
    }
}

void AiSettingsWidget::onProviderChanged(int /*index*/) {
    // While a profile is being poured into the fields we drive this combo
    // ourselves; applyProviderProfileToFields() runs applyProviderSwitch()
    // directly, so there is no nested signal to service here.
    if (_applyingProviderProfile)
        return;

    // A stored-profile entry is not a new provider id - resolve it to the
    // profile's OWN provider plus that profile's URL, key and model, through
    // the very same code path the profile combo uses. It sets the selection
    // state to Profile(name).
    const QString profileName = currentProviderComboProfile();
    if (!profileName.isEmpty()) {
        applyProviderProfileToFields(profileName);
        return;
    }

    if (_providerCombo->currentData().toString().isEmpty()) {
        // The separator between the fixed providers and the profiles. It is not
        // a selectable configuration; put the selection back where it was.
        selectProviderComboEntry(_lastProvider, _selectedProviderProfile);
        return;
    }
    // The OpenAI entry resolves through the auth switch ("chatgpt" in plan
    // mode), so picking OpenAI lands in the mode the switch shows.
    const QString provider = currentProviderId();
    // A FIXED entry is an explicit statement: this connection is "OpenAI", not
    // "the profile that also points at OpenAI". The selection state says so
    // from here on, and every sync below follows the state instead of guessing
    // from the endpoint - which is what used to snap the dropdown back.
    // The state we are LEAVING is captured first: the key currently in the
    // field may be that profile's, and the switch must not store it as the
    // provider's (\ref rememberKeyFieldFor).
    const QString leavingProfile = _selectedProviderProfile;
    _selectedProviderProfile.clear();
    applyProviderSwitch(provider, leavingProfile);
    // Settle both pickers once, from the finished field state. The switch above
    // ran signal-blocked on purpose, and the constructor calls this slot
    // directly (no signal follows it), so the settle has to happen here.
    updateProviderProfileSelection();
    updatePlanModeUi();
    // The Hugging Face list is public, so the first visit can load it at once.
    // Not from the constructor: the page is not shown yet.
    if (HuggingFace::isProvider(provider) && isVisible()
        && ModelListCache::models(provider).isEmpty())
        onRefreshModels();
}

void AiSettingsWidget::onAuthModeChanged()
{
    if (_applyingProviderProfile || !_providerCombo)
        return;
    // The switch only means something on the fixed OpenAI entry; anywhere else
    // it just remembers the mode for the next time OpenAI is picked.
    if (!isFixedOpenAiEntryCurrent()) {
        updatePlanModeUi();
        return;
    }
    // Same steps as picking a fixed provider entry: the plan and the API key
    // are two provider ids, so the key memory, the base URL, the model list
    // and the favourites scope all follow through applyProviderSwitch().
    const QString leavingProfile = _selectedProviderProfile;
    _selectedProviderProfile.clear();
    applyProviderSwitch(currentProviderId(), leavingProfile);
    updateProviderProfileSelection();
    updatePlanModeUi();
    updateTokenLimitHint();
}

QString AiSettingsWidget::currentProviderId() const
{
    if (!_providerCombo)
        return QString();
    return providerIdFor(_providerCombo->currentData().toString(),
                         !currentProviderComboProfile().isEmpty(),
                         _authPlanRadio && _authPlanRadio->isChecked());
}

bool AiSettingsWidget::isFixedOpenAiEntryCurrent() const
{
    return _providerCombo && currentProviderComboProfile().isEmpty()
           && _providerCombo->currentData().toString() == AiProviderIds::openAi();
}

void AiSettingsWidget::setAuthModeSilently(bool plan)
{
    if (!_authPlanRadio || !_authKeyRadio)
        return;
    const bool b1 = _authPlanRadio->blockSignals(true);
    const bool b2 = _authKeyRadio->blockSignals(true);
    (plan ? _authPlanRadio : _authKeyRadio)->setChecked(true);
    _authPlanRadio->blockSignals(b1);
    _authKeyRadio->blockSignals(b2);
}

void AiSettingsWidget::updatePlanModeUi()
{
    if (!_authRow || !_providerCombo)
        return;
    const bool openAiEntry = isFixedOpenAiEntryCurrent();
    const bool plan = AiProviderIds::isChatGpt(currentProviderId());
    _authLabel->setVisible(openAiEntry);
    _authRow->setVisible(openAiEntry);

    // Plan mode has no endpoint or key to edit: requests always go to OpenAI's
    // own API with the signed-in account. The card takes the rows' place.
    if (_baseUrlLabel)
        _baseUrlLabel->setVisible(!plan);
    if (_baseUrlEdit)
        _baseUrlEdit->setVisible(!plan);
    if (_apiKeyLabel)
        _apiKeyLabel->setVisible(!plan);
    if (_apiKeyEdit)
        _apiKeyEdit->setVisible(!plan);
    if (_toggleKeyButton)
        _toggleKeyButton->setVisible(!plan);
    if (_accountLabel)
        _accountLabel->setVisible(plan);
    if (_accountCard) {
        _accountCard->setVisible(plan);
        if (plan)
            _accountCard->refresh();
    }

    // An account is not an endpoint plus key; the store refuses it as well.
    if (_saveProfileButton) {
        _saveProfileButton->setEnabled(!plan);
        _saveProfileButton->setToolTip(
            plan ? tr("A ChatGPT sign-in can't be saved as a provider profile.")
                 : tr("Store the current provider, base URL, API key and model under a name.\n"
                      "This is also how a profile is edited: the name of the profile on\n"
                      "screen is pre-filled - keep it to update that profile (you are\n"
                      "asked first), or type a new one to save a copy or rename it."));
    }
}

void AiSettingsWidget::revealOpenAiAuth(bool planMode)
{
    if (!_providerCombo || !_authPlanRadio)
        return;
    const bool plan = planMode && _authPlanRadio->isEnabled();
    const int openAiIdx = indexOfFixedProvider(AiProviderIds::openAi());
    if (openAiIdx < 0)
        return;
    if (_providerCombo->currentIndex() != openAiIdx) {
        // Stage the mode first, then pick the entry: onProviderChanged()
        // resolves the entry through the switch, so the provider switch runs
        // once, straight into the requested mode.
        setAuthModeSilently(plan);
        _providerCombo->setCurrentIndex(openAiIdx);  // runs onProviderChanged
    } else if (_authPlanRadio->isChecked() != plan) {
        (plan ? _authPlanRadio : _authKeyRadio)->setChecked(true);  // runs onAuthModeChanged
    }
    updatePlanModeUi();

    QWidget *target = plan && _accountCard ? _accountCard->primaryActionWidget()
                                           : static_cast<QWidget *>(_apiKeyEdit);
    if (!target)
        return;
    // The page lives in the settings dialog's scroll area; bring the target
    // into view after the layout has settled the rows shown or hidden above.
    QPointer<QWidget> guard(target);
    QTimer::singleShot(0, this, [this, guard]() {
        if (!guard)
            return;
        for (QWidget *p = parentWidget(); p; p = p->parentWidget()) {
            if (auto *area = qobject_cast<QScrollArea *>(p)) {
                area->ensureWidgetVisible(guard, 20, 40);
                break;
            }
        }
        guard->setFocus(Qt::OtherFocusReason);
    });
}

void AiSettingsWidget::fetchChatGptModels(bool asConnectionTest)
{
    ChatGpt::CredentialProvider *cred = ChatGpt::credentials();
    auto report = [this, asConnectionTest](bool ok, const QString &text) {
        if (asConnectionTest) {
            onTestResult(ok, text);
        } else if (_modelsStatusLabel) {
            _modelsStatusLabel->setText(text);
        }
    };
    if (!cred || !cred->isSignedIn()) {
        report(false, tr("Sign in with ChatGPT first (Continue with ChatGPT above)."));
        return;
    }
    if (_chatGptFetchInFlight) {
        report(false, tr("Already loading your plan's models..."));
        return;
    }
    _chatGptFetchInFlight = true;
    if (_refreshModelsButton)
        _refreshModelsButton->setEnabled(false);
    if (asConnectionTest) {
        _testButton->setEnabled(false);
        _statusLabel->setStyleSheet("color: gray;");
        _statusLabel->setText(
            tr("Checking your ChatGPT sign-in (loads the model list, uses no plan usage)..."));
    } else if (_modelsStatusLabel) {
        _modelsStatusLabel->setText(tr("Loading your plan's models\xE2\x80\xA6"));
    }

    const QString scope = AiProviderIds::chatGpt();
    // The token callback is delivered queued and dropped if this page is gone
    // (ChatGptCredentials contract). The token itself only passes through to
    // the fetcher's Authorization header; it is never stored or shown here.
    cred->requestAccessToken(this, [this, asConnectionTest, scope, report](
                                       const ChatGpt::TokenResult &result) {
        if (result.accessToken.isEmpty()) {
            _chatGptFetchInFlight = false;
            if (_refreshModelsButton)
                _refreshModelsButton->setEnabled(true);
            QString why = result.error.display();
            if (why.isEmpty())
                why = result.reauthRequired
                          ? tr("Your ChatGPT sign-in has expired. Sign in again.")
                          : tr("Couldn't reach the ChatGPT sign-in service.");
            report(false, asConnectionTest ? tr("ChatGPT plan: %1").arg(why)
                                           : tr("Refresh failed: %1").arg(why));
            if (_accountCard)
                _accountCard->refresh();
            return;
        }
        auto *fetcher = new ModelListFetcher(this);
        connect(fetcher, &ModelListFetcher::finished, this,
                [this, asConnectionTest](const QString &s, const QJsonArray &models) {
                    _chatGptFetchInFlight = false;
                    onModelsFetched(s, models);  // stores, refills, re-enables refresh
                    if (_accountCard)
                        _accountCard->refresh();
                    if (!asConnectionTest)
                        return;
                    QString msg = tr("Signed in - %n model(s) available on your plan.", nullptr, int(models.size()));
                    ChatGpt::CredentialProvider *c = ChatGpt::credentials();
                    if (c && !c->hasPlanScope())
                        msg = tr("%1 %2", "two sentences in a row")
                                  .arg(msg, tr("Plan usage is not granted yet - use \"Grant access\" above."));
                    const QString model = currentModelId();
                    bool listed = model.isEmpty();
                    for (const QJsonValue &v : models) {
                        if (v.toObject().value(QStringLiteral("id")).toString() == model) {
                            listed = true;
                            break;
                        }
                    }
                    if (!listed)
                        msg = tr("%1 %2", "two sentences in a row")
                                  .arg(msg, tr("The selected model \"%1\" is not on your plan's list.").arg(model));
                    onTestResult(true, msg);
                });
        connect(fetcher, &ModelListFetcher::failed, this,
                [this, asConnectionTest](const QString &s, const QString &error) {
                    _chatGptFetchInFlight = false;
                    onModelsFetchFailed(s, error);  // re-enables refresh
                    if (asConnectionTest)
                        onTestResult(false, tr("ChatGPT plan check failed: %1").arg(error));
                });
        // Always OpenAI's own API, never the (hidden) base URL field: the
        // bearer of a plan sign-in must not reach a configurable endpoint.
        fetcher->fetch(AiProviderIds::chatGpt(), result.accessToken,
                       ChatGpt::apiBaseUrl(), scope);
    });
}

void AiSettingsWidget::applyProviderSwitch(const QString &provider,
                                           const QString &leavingProfile) {
    // The very first call comes from the constructor and does NOT switch
    // provider - it just paints the configured one. Only then may the active
    // AI/api_key outrank the per-provider memory.
    const bool initialLoad = _lastProvider.isEmpty();

    // Save current key for the previous provider before switching. A keyless
    // profile leaves AI/api_key/<provider> alone on purpose
    // (ProviderProfileStore::apply); wiping it here would lose the key the
    // store just protected - but a key the USER cleared has to disappear, or it
    // resurrects the moment the provider is selected again.
    // Deliberately WITHOUT a "!= provider" guard: picking a custom PROFILE
    // while on ad-hoc Custom is a custom -> custom transition, and the typed
    // ad-hoc key would otherwise be the one thing the switch forgot while its
    // URL sibling below is remembered. keyMemoryActionOnLeave() already keeps
    // this safe for every case the guard used to protect (a keyless profile's
    // empty, untouched field is Keep, never Erase) - and a key poured from the
    // profile being left is Keep too: it is that profile's, and storing it here
    // is what silently replaced the provider's own remembered key.
    if (!_lastProvider.isEmpty())
        rememberKeyFieldFor(_lastProvider, leavingProfile);
    // The endpoint we are LEAVING is the ad-hoc Custom one whenever the fields
    // still describe it - read them before anything below overwrites them.
    rememberAdHocCustomBaseUrl(_lastProvider, _baseUrlEdit->text().trimmed(),
                               _apiKeyEdit->text().trimmed());
    const QString leavingProvider = _lastProvider;
    _lastProvider = provider;

    // Every field change below would re-derive both pickers from a half-written
    // state: after the URL is set but before the key is, the endpoint can still
    // look like the profile we are leaving, and the provider combo would snap
    // back to it. Suppress that here; the caller settles the selection once.
    QScopedValueRollback<bool> noSelectionChurn(_applyingProviderProfile, true);

    // Set default base URL based on provider
    static const QMap<QString, QString> defaultUrls = {
        {"openai",     "https://api.openai.com/v1"},
        {"openrouter", "https://openrouter.ai/api/v1"},
        {"gemini",     "https://generativelanguage.googleapis.com/v1beta/openai"},
        {"anthropic",  "https://api.anthropic.com/v1"},
        {HuggingFace::providerId(), HuggingFace::apiBaseUrl()},
        {"ollama",     "http://localhost:11434/v1"},
        // Plan mode: fixed and read-only (the row is hidden). Plan requests
        // are pinned to ChatGpt::apiBaseUrl() in the client regardless.
        {"chatgpt",    ChatGpt::apiBaseUrl()},
    };

    if (provider == "custom") {
        // Fully user-defined - but a DEFINED state, not "whatever the previous
        // endpoint left in the field". Keeping the old URL made the endpoint
        // still resolve to the profile that had been active, and
        // updateProviderComboSelection() then snapped the selection straight
        // back to that profile: "Custom" could not be reached at all. The
        // remembered ad-hoc endpoint (empty when there is none) is what this
        // entry means. The initial load is not a switch - AI/api_base_url is
        // authoritative there and is already in the field.
        if (!initialLoad) {
            QString adhoc = rememberedAdHocCustomBaseUrl();
            if (adhoc.isEmpty()) {
                // Nothing remembered yet. Keep the URL already on screen when
                // it is genuinely ad-hoc material - not owned by a profile and
                // not merely a built-in provider's default (an Ollama on
                // another host, say). Wiping it would stage an empty endpoint
                // that OK then commits.
                const QString liveUrl = _baseUrlEdit->text().trimmed();
                const QString match = ProviderProfileStore::nameMatchingEndpoint(
                    leavingProvider, liveUrl, _apiKeyEdit->text().trimmed());
                if (ProviderProfileStore::shouldOfferAdHocCustomEntry(
                        leavingProvider, liveUrl, match, defaultUrls.values()))
                    adhoc = liveUrl;
            }
            _baseUrlEdit->setText(adhoc);
        }
        _baseUrlEdit->setReadOnly(false);
    } else if (provider == "ollama") {
        // Local server: default to the standard endpoint but keep it editable
        // (the host/port can differ). Only auto-fill when the field is empty or
        // still holds a cloud default, so a user-set local URL is preserved.
        const QString cur = _baseUrlEdit->text().trimmed();
        if (cur.isEmpty() || defaultUrls.value("openai") == cur ||
            defaultUrls.value("openrouter") == cur || defaultUrls.value("gemini") == cur ||
            defaultUrls.value("anthropic") == cur || HuggingFace::apiBaseUrl() == cur)
            _baseUrlEdit->setText(defaultUrls.value("ollama"));
        _baseUrlEdit->setReadOnly(false);
    } else {
        _baseUrlEdit->setText(defaultUrls.value(provider, "https://api.openai.com/v1"));
        _baseUrlEdit->setReadOnly(true);
    }

    // Load the key for the new provider AFTER the URL, never before: for Custom
    // storedKeyForProvider() judges the remembered key against the endpoint that
    // will be in force (keyMemoryOnEnter), and reading the field one line too
    // early would judge it against the endpoint we just left - re-attaching a
    // remembered cloud token to an ad-hoc endpoint on this machine.
    _apiKeyEdit->setText(storedKeyForProvider(provider, initialLoad));
    // This setText() is a pour, not a user edit - keyMemoryActionOnLeave()'s
    // contract counts only edits made while THIS provider is showing. Without
    // the reset, a flag left from an earlier visit turns the blank field a
    // key-less Custom state pours here into a deliberate clear, and the next
    // switch away erases the remembered AI/api_key/custom.
    _keyFieldEditedFor.remove(provider);

    // Ollama - and a Custom endpoint on this machine - needs no API key; make
    // that obvious in the field.
    updateKeyFieldHint();

    // A "Connection successful" from the endpoint we just left must not stand
    // next to the new one (parity: the profile paths overwrite this label too).
    if (_statusLabel) {
        _statusLabel->setStyleSheet("color: gray;");
        _statusLabel->clear();
    }

    // Update model list (guard: _modelCombo may not exist during initial call)
    if (_modelCombo) {
        populateModelsForProvider(provider);
        // Select first model for the new provider
        if (_modelCombo->count() > 0)
            _modelCombo->setCurrentIndex(0);
        updateModelsStatusLabel(provider);
    }
}

void AiSettingsWidget::populateModelsForProvider(const QString &provider) {
    // Phase 50: the combo emits currentTextChanged for every entry added, and
    // each one would re-derive the provider-profile selection from the stored
    // settings. Suppress that here; the caller settles the selection once.
    QScopedValueRollback<bool> noProfileChurn(_applyingProviderProfile, true);
    _modelCombo->clear();

    auto addModel = [this, &provider](const QString &label, const QString &id) {
        QString itemLabel = label.isEmpty() ? id : label;
        const bool simpleBlocked = AiClient::streamingBlockedForSession(provider, id, false);
        const bool agentBlocked  = AiClient::streamingBlockedForSession(provider, id, true);
        if (simpleBlocked || agentBlocked) {
            QString tip;
            if (simpleBlocked && agentBlocked) {
                itemLabel = tr("⚠ %1 (Simple+Agent)").arg(itemLabel);
                tip = tr("Live streaming failed for this model in both Simple and Agent mode this session. Select it and click Force Streaming to try again.");
            } else if (simpleBlocked) {
                itemLabel = tr("⚠ %1 (Simple)").arg(itemLabel);
                tip = tr("Live streaming failed in Simple Mode this session. Agent Mode still streams. Select it and click Force Streaming to retry Simple Mode.");
            } else {
                itemLabel = tr("⚠ %1 (Agent)").arg(itemLabel);
                tip = tr("Live streaming failed in Agent Mode this session. Simple Mode still streams. Select it and click Force Streaming to retry Agent Mode.");
            }
            _modelCombo->addItem(itemLabel, id);
            _modelCombo->setItemData(_modelCombo->count() - 1, tip, Qt::ToolTipRole);
        } else {
            _modelCombo->addItem(itemLabel, id);
        }
    };

    // Phase 26: prefer cached entries from <userdata>/midipilot_models.json
    // Phase 26.1: filter via ModelFavorites (drops non-LLM models, restricts
    // to favourites if any are set).
    // Phase 50 follow-up: both are keyed by scope, so a custom profile shows
    // its own endpoint's models and its own favourites.
    const QString scope = modelScopeFor(provider);
    QJsonArray cached = ModelListCache::models(scope);
    QJsonArray visible = ModelFavorites::visibleModels(scope, cached);
    if (!visible.isEmpty()) {
        for (const QJsonValue &v : visible) {
            QJsonObject m = v.toObject();
            QString id = m.value(QStringLiteral("id")).toString();
            QString display = m.value(QStringLiteral("displayName")).toString();
            if (id.isEmpty())
                continue;
            addModel(display, id);
        }
        updateStreamingBlockStatus();
        return;
    }

    // Fallback: built-in hardcoded list (kept as last-resort safety net so a
    // first-run/offline user still gets a usable model picker).
    if (provider == "openai") {
        addModel("gpt-4o-mini", "gpt-4o-mini");
        addModel("gpt-4o", "gpt-4o");
        addModel("gpt-4.1-nano", "gpt-4.1-nano");
        addModel("gpt-4.1-mini", "gpt-4.1-mini");
        addModel("gpt-4.1", "gpt-4.1");
        addModel("gpt-5", "gpt-5");
        addModel("gpt-5-mini", "gpt-5-mini");
        addModel("gpt-5.4", "gpt-5.4");
        addModel("gpt-5.4-mini", "gpt-5.4-mini");
        addModel("gpt-5.4-nano", "gpt-5.4-nano");
        addModel("o4-mini", "o4-mini");
    } else if (provider == "openrouter") {
        addModel("openai/gpt-5.4", "openai/gpt-5.4");
        addModel("openai/gpt-4.1", "openai/gpt-4.1");
        addModel("anthropic/claude-sonnet-4", "anthropic/claude-sonnet-4");
        addModel("anthropic/claude-3.5-sonnet", "anthropic/claude-3.5-sonnet");
        addModel("google/gemini-2.5-pro", "google/gemini-2.5-pro");
        addModel("google/gemini-2.5-flash", "google/gemini-2.5-flash");
        addModel("meta-llama/llama-4-maverick", "meta-llama/llama-4-maverick");
    } else if (provider == "gemini") {
        addModel("gemini-2.5-flash", "gemini-2.5-flash");
        addModel("gemini-2.5-flash-lite", "gemini-2.5-flash-lite");
        addModel("gemini-2.5-pro", "gemini-2.5-pro");
        addModel("gemini-3-flash", "gemini-3-flash-preview");
        addModel("gemini-3.1-flash-lite", "gemini-3.1-flash-lite-preview");
        addModel("gemini-3.1-pro", "gemini-3.1-pro-preview");
    } else if (provider == "anthropic") {
        addModel("Claude Opus 5.5", "claude-opus-5-5");
        addModel("Claude Sonnet 5.5", "claude-sonnet-5-5");
        addModel("Claude Haiku 5.5", "claude-haiku-5-5");
        addModel("Claude Fable 5.2", "claude-fable-5-2");
    } else if (HuggingFace::isProvider(provider)) {
        for (const QString &id : HuggingFace::builtInModels())
            addModel(id, id);
    } else if (AiProviderIds::isChatGpt(provider)) {
        // Never a built-in list: which models a plan offers comes only from
        // the plan itself (GET /v1/models). An id-less placeholder is an
        // instruction, so currentModelId() never commits it as a model.
        ChatGpt::CredentialProvider *cred = ChatGpt::credentials();
        addModel(cred && cred->isSignedIn()
                     ? tr("(click refresh to load your plan's models)")
                     : tr("(sign in to load your plan's models)"),
                 QString());
    } else {
        // Custom provider — no presets, user types the model
        addModel(tr("(enter model name)"), "");
    }
    updateStreamingBlockStatus();
}

void AiSettingsWidget::updateStreamingBlockStatus()
{
    if (!_forceStreamingButton || !_modelCombo || !_providerCombo)
        return;
    QString provider = currentProviderId();
    const QString model = currentModelId(); // never a placeholder's shown text
    const bool simpleBlocked = AiClient::streamingBlockedForSession(provider, model, false);
    const bool agentBlocked  = AiClient::streamingBlockedForSession(provider, model, true);
    const bool blocked = simpleBlocked || agentBlocked;
    _forceStreamingButton->setEnabled(blocked);
    if (!blocked) {
        _forceStreamingButton->setText(tr("Streaming OK"));
        _forceStreamingButton->setToolTip(QString());
    } else if (simpleBlocked && agentBlocked) {
        _forceStreamingButton->setText(tr("Force Streaming (Simple + Agent blocked)"));
        _forceStreamingButton->setToolTip(tr("Streaming was disabled for this model in both Simple and Agent mode this session."));
    } else if (simpleBlocked) {
        _forceStreamingButton->setText(tr("Force Streaming (Simple Mode blocked)"));
        _forceStreamingButton->setToolTip(tr("Streaming was disabled for Simple Mode this session. Agent Mode still streams."));
    } else {
        _forceStreamingButton->setText(tr("Force Streaming (Agent Mode blocked)"));
        _forceStreamingButton->setToolTip(tr("Streaming was disabled for Agent Mode this session. Simple Mode still streams."));
    }
}

void AiSettingsWidget::updateTokenLimitHint()
{
    if (!_tokenLimitHint || !_tokenLimitCombo || !_modelCombo)
        return;
    if (AiProviderIds::isChatGpt(currentProviderId())) {
        // Plan requests may not carry max_output_tokens, so the step has no
        // effect there; it still applies to the other providers.
        _tokenLimitHint->setText(tr("Not used with the ChatGPT plan"));
        return;
    }
    const int ceiling = AiClient::outputTokenCeilingForModel(currentModelId(), currentProviderId());
    if (ceiling <= 0) {
        _tokenLimitHint->clear();
        return;
    }
    const QString max = QLocale().toString(ceiling);
    _tokenLimitHint->setText(_tokenLimitCombo->currentData().toInt() > ceiling
                                 ? tr("This model: up to %1 - used instead").arg(max)
                                 : tr("This model: up to %1").arg(max));
}

void AiSettingsWidget::onForceStreamingForCurrentModel()
{
    QString provider = currentProviderId();
    const QString model = currentModelId(); // never a placeholder's shown text
    if (model.isEmpty())
        return;

    AiClient::clearStreamingBlockForSession(provider, model);
    populateModelsForProvider(provider);
    int idx = _modelCombo->findData(model);
    if (idx >= 0)
        _modelCombo->setCurrentIndex(idx);
    else
        _modelCombo->setEditText(model);
    updateStreamingBlockStatus();
}

void AiSettingsWidget::updateModelsStatusLabel(const QString &provider)
{
    if (!_modelsStatusLabel)
        return;
    const QString scope = modelScopeFor(provider);
    if (scope.isEmpty()) {
        // Ad-hoc Custom with no base URL: no endpoint, so no model list of its
        // own and nothing that could have been "updated". Reporting the shared
        // custom scope's fetch time here is what made a stale foreign catalogue
        // look like this connection's.
        _modelsStatusLabel->setText(
            tr("Models: enter a base URL, then click \xF0\x9F\x94\x84 to fetch them"));
        return;
    }
    QDateTime ts = ModelListCache::lastFetched(scope);
    const bool plan = AiProviderIds::isChatGpt(provider);
    if (!ts.isValid()) {
        _modelsStatusLabel->setText(
            plan ? tr("Models: sign in, then click \xF0\x9F\x94\x84 to load your plan's models")
                 : tr("Models: built-in list (click \xF0\x9F\x94\x84 to fetch from provider)"));
        return;
    }
    qint64 days = ts.daysTo(QDateTime::currentDateTimeUtc());
    QString rel;
    if (days <= 0) rel = tr("today");
    else if (days == 1) rel = tr("yesterday");
    else rel = tr("%n day(s) ago", nullptr, int(days));
    const bool stale = ModelListCache::isStale(scope);
    _modelsStatusLabel->setText(plan ? (stale ? tr("Models from your ChatGPT plan, updated %1 — refresh recommended")
                                              : tr("Models from your ChatGPT plan, updated %1")).arg(rel)
                                     : (stale ? tr("Models updated %1 — refresh recommended")
                                              : tr("Models updated %1")).arg(rel));
}

void AiSettingsWidget::onRefreshModels()
{
    QString provider = currentProviderId();
    if (AiProviderIds::isChatGpt(provider)) {
        // Token flow instead of the key field: the signed-in account's access
        // token, against OpenAI's API only.
        fetchChatGptModels(/*asConnectionTest*/ false);
        return;
    }
    QString apiKey = _apiKeyEdit->text().trimmed();
    QString baseUrl = _baseUrlEdit->text().trimmed();

    // No endpoint, nothing to ask: the scope is empty for ad-hoc Custom without
    // a URL, and a fetch would either fail obscurely or file its result under
    // the shared "custom" scope this state deliberately does not read.
    const QString scope = modelScopeFor(provider);
    if (scope.isEmpty()) {
        _modelsStatusLabel->setText(
            tr("Enter the endpoint's base URL first."));
        return;
    }

    _refreshModelsButton->setEnabled(false);
    _modelsStatusLabel->setText(tr("Fetching models from %1\xE2\x80\xA6").arg(provider));

    auto *fetcher = new ModelListFetcher(this);
    connect(fetcher, &ModelListFetcher::finished,
            this, &AiSettingsWidget::onModelsFetched);
    connect(fetcher, &ModelListFetcher::failed,
            this, &AiSettingsWidget::onModelsFetchFailed);
    // The result is filed under the scope of the endpoint in the fields, not
    // under the bare provider - two custom endpoints must not overwrite each
    // other's cached list.
    fetcher->fetch(provider, apiKey, baseUrl, scope);
}

void AiSettingsWidget::onModelsFetched(const QString &scope, const QJsonArray &models)
{
    ModelListCache::store(scope, models);
    _refreshModelsButton->setEnabled(true);

    const QString provider = currentProviderId();
    // Only refill when the fields still describe the endpoint we fetched for.
    if (modelScopeFor(provider) == scope) {
        // findData() matches item DATA (the model ID), so keep the ID, not the
        // display label: an Ollama/OpenRouter/streaming-blocked entry whose
        // label differs from its ID used to miss and land as raw label text in
        // the editable combo, which accept() then stored as AI/model.
        const QString keepModel = currentModelId();
        populateModelsForProvider(provider);
        int idx = _modelCombo->findData(keepModel);
        if (idx >= 0)
            _modelCombo->setCurrentIndex(idx);
        else if (!keepModel.isEmpty())
            _modelCombo->setEditText(keepModel);
        updateModelsStatusLabel(provider);
    }
}

void AiSettingsWidget::onModelsFetchFailed(const QString &scope, const QString &error)
{
    Q_UNUSED(scope);
    _refreshModelsButton->setEnabled(true);
    _modelsStatusLabel->setText(tr("Refresh failed: %1").arg(error));
}

QString AiSettingsWidget::currentModelId() const
{
    // The combo is editable, and several paths restore a model with
    // setEditText() while the current INDEX still points at entry 0 (a model
    // may be missing from the list, or only cached under another scope).
    // currentData() would then report entry 0's id and Close would silently
    // save a model the user never picked - so the line edit wins whenever it
    // no longer shows the current item.
    const QString typed = _modelCombo->currentText().trimmed();
    const int idx = _modelCombo->currentIndex();
    if (idx >= 0 && typed == _modelCombo->itemText(idx).trimmed()) {
        const QString id = _modelCombo->itemData(idx).toString();
        if (!id.isEmpty())
            return id;  // display name != id (favourites carry both)
        // An id-less entry is a placeholder ("(enter model name)") - an
        // instruction, not a model. Returning its text would commit the
        // literal placeholder to AI/model and store it into saved profiles.
        return QString();
    }
    return typed;
}

QString AiSettingsWidget::storedKeyForProvider(const QString &provider,
                                              bool initialLoad) const
{
    if (provider.isEmpty())
        return QString();
    // The plan has no API key: an empty field, so accept() writes AI/api_key
    // = "" and no key can ever travel with a plan request.
    if (AiProviderIds::isChatGpt(provider))
        return QString();
    if (initialLoad
        && _settings->value(QStringLiteral("AI/provider"),
                            QStringLiteral("openai")).toString() == provider
        && _settings->contains(QStringLiteral("AI/api_key"))) {
        // The active pair belongs together: accept() and
        // ProviderProfileStore::apply() always write AI/provider and
        // AI/api_key in one go. An EMPTY active key is a real answer here
        // ("this endpoint is keyless"), never a reason to fall back.
        return _settings->value(QStringLiteral("AI/api_key")).toString();
    }
    const QString remembered =
        _settings->value(QStringLiteral("AI/api_key/%1").arg(provider)).toString();
    // The URL that will be in force for the provider being entered. Every
    // caller sets the field FIRST (applyProviderSwitch loads the remembered
    // ad-hoc endpoint for Custom before this line), so what stands here IS the
    // endpoint the remembered key would be attached to - including the case
    // where there is none: an empty Custom URL is the blank ad-hoc state, and
    // the store answers it with an empty key instead of the last endpoint's.
    const QString url = _baseUrlEdit ? _baseUrlEdit->text().trimmed() : QString();
    return ProviderProfileStore::keyMemoryOnEnter(
        provider, remembered, AiClient::providerRequiresKey(provider, url), url);
}

bool AiSettingsWidget::keyFieldHoldsProfileKey(const QString &profileName) const
{
    if (profileName.isEmpty() || !_apiKeyEdit)
        return false;
    // Identity by VALUE: the pour is the only thing that puts a profile's key
    // into this field, and the store's rule additionally requires that the user
    // has not typed since (the dirty flag, cleared on every pour). A user who
    // types exactly the profile's key is therefore not caught here either way.
    return _apiKeyEdit->text().trimmed()
           == ProviderProfileStore::apiKeyFor(profileName).trimmed();
}

void AiSettingsWidget::rememberKeyFieldFor(const QString &provider,
                                           const QString &fromProfile)
{
    if (provider.isEmpty() || !_apiKeyEdit)
        return;
    // No key memory for the plan: its (hidden, empty) field must neither create
    // AI/api_key/chatgpt nor touch the OpenAI key kept under AI/api_key/openai.
    if (AiProviderIds::isChatGpt(provider))
        return;
    const QString memoryKey = QStringLiteral("AI/api_key/%1").arg(provider);
    const QString fieldKey = _apiKeyEdit->text().trimmed();
    switch (ProviderProfileStore::keyMemoryActionOnLeave(
        fieldKey, _keyFieldEditedFor.contains(provider),
        keyFieldHoldsProfileKey(fromProfile))) {
    case ProviderProfileStore::KeyMemoryAction::Store:
        _settings->setValue(memoryKey, fieldKey);
        break;
    case ProviderProfileStore::KeyMemoryAction::Erase:
        _settings->remove(memoryKey);
        break;
    case ProviderProfileStore::KeyMemoryAction::Keep:
        break;
    }
}

QString AiSettingsWidget::rememberedAdHocCustomBaseUrl() const
{
    return _settings->value(ProviderProfileStore::adHocCustomBaseUrlKey())
        .toString()
        .trimmed();
}

void AiSettingsWidget::rememberAdHocCustomBaseUrl(const QString &provider,
                                                  const QString &baseUrl,
                                                  const QString &apiKey)
{
    if (provider != QLatin1String(kCustomProvider))
        return;
    // An endpoint a stored profile describes is NOT the ad-hoc one: it is
    // reachable through its own entry, and remembering it here would turn
    // "Custom" into a duplicate of that profile - the exact snap-back this
    // memory exists to prevent.
    if (!ProviderProfileStore::nameMatchingEndpoint(provider, baseUrl, apiKey)
             .isEmpty())
        return;
    // An empty URL means "not entered", never "forget my endpoint" - the same
    // reading accept() applies before committing the active URL. The memory
    // is replaced by typing a different URL, never by leaving the field blank.
    if (!baseUrl.isEmpty())
        _settings->setValue(ProviderProfileStore::adHocCustomBaseUrlKey(), baseUrl);
}

void AiSettingsWidget::updateKeyFieldHint()
{
    if (!_apiKeyEdit || !_baseUrlEdit)
        return;
    QString provider = _providerCombo ? currentProviderId() : QString();
    if (provider.isEmpty())
        provider = _lastProvider;
    if (_huggingFaceHint)
        _huggingFaceHint->setVisible(HuggingFace::isProvider(provider));
    if (AiProviderIds::isChatGpt(provider)) {
        // Hidden in plan mode; the placeholder only matters if it ever shows.
        _apiKeyEdit->setPlaceholderText(tr("(not used with the ChatGPT plan)"));
    } else if (HuggingFace::isProvider(provider)) {
        _apiKeyEdit->setPlaceholderText(QStringLiteral("hf_..."));
    } else if (AiClient::providerRequiresKey(provider, _baseUrlEdit->text().trimmed())) {
        _apiKeyEdit->setPlaceholderText(QStringLiteral("sk-..."));
    } else if (provider == QStringLiteral("ollama")) {
        _apiKeyEdit->setPlaceholderText(tr("(not required for Ollama)"));
    } else {
        _apiKeyEdit->setPlaceholderText(tr("(not required for a local endpoint)"));
    }
}

QString AiSettingsWidget::modelScopeFor(const QString &provider) const
{
    // Deliberately endpoint-based (provider + base URL + key) and independent
    // of the selected model: picking another model in the combo must not move
    // the user to a different favourites/cache scope mid-edit.
    return ProviderProfileStore::modelScopeId(provider,
                                              _baseUrlEdit->text().trimmed(),
                                              _apiKeyEdit->text().trimmed());
}

void AiSettingsWidget::populateProviderComboProfiles()
{
    if (!_providerCombo)
        return;

    // Remember what is selected: removeItem() below shifts the current index.
    // The PROFILE half comes from the selection state, not from the entry that
    // happens to be current - the two must never diverge, and after a delete
    // the current entry may be the one that just disappeared.
    const QString keepProvider = _providerCombo->currentData().toString();
    const QString keepProfile = _selectedProviderProfile;

    const bool blocked = _providerCombo->blockSignals(true);
    // Found by entry, not by a count of the fixed providers: a count that was
    // not raised with a new provider cut "Custom" off the list.
    const int lastFixed = indexOfFixedProvider(QLatin1String(kCustomProvider));
    while (lastFixed >= 0 && _providerCombo->count() > lastFixed + 1)
        _providerCombo->removeItem(_providerCombo->count() - 1);

    bool separatorAdded = false;
    const QStringList names = ProviderProfileStore::profileNames();
    for (const QString &n : names) {
        bool ok = false;
        const ProviderProfileStore::Profile p = ProviderProfileStore::load(n, &ok);
        // EVERY saved profile gets an entry, whichever provider it was saved
        // with - the footer's rule. Filtering to Custom here made the page
        // contradict itself: an OpenAI profile picked in the "Provider profile"
        // row above correctly jumped to OpenAI, while this dropdown pretended
        // the profile did not exist. A profile is more than "another server":
        // it pins the API key and the model too (two accounts, one endpoint).
        if (!ok)
            continue;
        if (!separatorAdded) {
            _providerCombo->insertSeparator(_providerCombo->count());
            separatorAdded = true;
        }
        // Qt::UserRole carries the profile's OWN provider id, so accept() and
        // every other currentData() reader see the provider this entry really
        // connects with - never the display name.
        _providerCombo->addItem(p.name, p.provider);
        _providerCombo->setItemData(_providerCombo->count() - 1, p.name,
                                    kProviderProfileRole);
    }
    _providerCombo->blockSignals(blocked);

    selectProviderComboEntry(keepProvider, keepProfile);
}

int AiSettingsWidget::indexOfFixedProvider(const QString &providerId) const
{
    if (!_providerCombo || providerId.isEmpty())
        return -1;
    // "chatgpt" is shown as the OpenAI entry (in plan mode).
    const QString family = AiProviderIds::uiFamily(providerId);
    for (int i = 0; i < _providerCombo->count(); ++i) {
        // Profile entries carry a provider id in Qt::UserRole as well, so a
        // plain findData(provider) would hit one of them - reachable now that
        // profiles of the built-in providers are listed too.
        if (!_providerCombo->itemData(i, kProviderProfileRole).toString().isEmpty())
            continue;
        if (_providerCombo->itemData(i).toString() == family)
            return i;
    }
    return -1;
}

QString AiSettingsWidget::currentProviderComboProfile() const
{
    if (!_providerCombo)
        return QString();
    return _providerCombo->itemData(_providerCombo->currentIndex(),
                                    kProviderProfileRole).toString();
}

void AiSettingsWidget::selectProviderComboEntry(const QString &provider,
                                                const QString &profileName)
{
    if (!_providerCombo)
        return;
    int idx = -1;
    if (!profileName.isEmpty())
        idx = _providerCombo->findData(profileName, kProviderProfileRole);
    if (idx < 0 && !provider.isEmpty())
        idx = indexOfFixedProvider(provider);  // the fixed entry wins
    if (idx < 0 || idx == _providerCombo->currentIndex())
        return;
    const bool blocked = _providerCombo->blockSignals(true);
    _providerCombo->setCurrentIndex(idx);
    _providerCombo->blockSignals(blocked);
}

QString AiSettingsWidget::validatedProfileIntent()
{
    if (_selectedProviderProfile.isEmpty())
        return QString();
    const QString provider = _providerCombo ? currentProviderId() : QString();
    // Endpoint identity: provider, base URL and key. Editing any of them means
    // the fields no longer describe this profile, so the selection degrades to
    // the plain provider - honestly and once, instead of being re-guessed. A
    // profile that vanished (deleted here or elsewhere) fails this too, so the
    // pickers cannot keep naming it and cannot slide onto a sibling that shares
    // its endpoint either.
    if (!ProviderProfileStore::matchesEndpoint(
            _selectedProviderProfile, provider,
            _baseUrlEdit ? _baseUrlEdit->text().trimmed() : QString(),
            _apiKeyEdit ? _apiKeyEdit->text().trimmed() : QString())) {
        _selectedProviderProfile.clear();
    }
    return _selectedProviderProfile;
}

void AiSettingsWidget::updateProviderComboSelection()
{
    if (!_providerCombo || !_baseUrlEdit || !_apiKeyEdit)
        return;
    const QString provider = currentProviderId();
    if (provider.isEmpty())
        return;  // the separator - nothing to settle
    // The selection FOLLOWS the state; it is not re-derived from the endpoint.
    // While the state is a profile the entry stays put through model changes
    // (same server) and falls back to the fixed provider entry the moment the
    // endpoint itself is edited.
    selectProviderComboEntry(provider, validatedProfileIntent());
}

void AiSettingsWidget::populateProviderProfiles(const QString &selectName)
{
    // One spot, both pickers: the provider combo lists the same stored
    // profiles, so adding or deleting one updates them together.
    populateProviderComboProfiles();
    if (!_providerProfileCombo)
        return;
    const bool blocked = _providerProfileCombo->blockSignals(true);
    _providerProfileCombo->clear();
    _providerProfileCombo->addItem(tr("(No profile)"), QString());
    const QStringList names = ProviderProfileStore::profileNames();
    for (const QString &n : names)
        _providerProfileCombo->addItem(n, n);
    _providerProfileCombo->blockSignals(blocked);

    if (!selectName.isEmpty()) {
        // An explicit selection IS the new intent (the save path passes the
        // profile it just wrote), so both pickers stay on it afterwards.
        _selectedProviderProfile = selectName;
        int idx = _providerProfileCombo->findData(selectName);
        if (idx >= 0) {
            const bool b = _providerProfileCombo->blockSignals(true);
            _providerProfileCombo->setCurrentIndex(idx);
            _providerProfileCombo->blockSignals(b);
        }
        if (_deleteProfileButton)
            _deleteProfileButton->setEnabled(idx > 0);
        updateCreatorShare();
        return;
    }
    updateProviderProfileSelection();
}

void AiSettingsWidget::updateProviderProfileSelection()
{
    if (!_providerProfileCombo || _applyingProviderProfile)
        return;

    const QString provider = currentProviderId();
    const QString url = _baseUrlEdit->text().trimmed();
    const QString key = _apiKeyEdit->text().trimmed();
    const QString model = currentModelId();

    // This row is the model-sensitive view of the SAME selection state: it
    // names the selected profile only while the full quadruple still matches,
    // and "(No profile)" otherwise. It never scans - a profile nobody picked
    // must not appear here just because the fields happen to equal it.
    const QString intent = validatedProfileIntent();
    const QString match =
        (!intent.isEmpty()
         && ProviderProfileStore::matches(intent, provider, url, model, key))
            ? intent
            : QString();

    int idx = match.isEmpty() ? 0 : _providerProfileCombo->findData(match);
    if (idx < 0)
        idx = 0;
    const bool blocked = _providerProfileCombo->blockSignals(true);
    _providerProfileCombo->setCurrentIndex(idx);
    _providerProfileCombo->blockSignals(blocked);
    if (_deleteProfileButton)
        _deleteProfileButton->setEnabled(idx > 0);

    // Keep the two pickers mutually in sync. Both setters block signals, so
    // neither can re-enter the other's handler.
    updateProviderComboSelection();
    updateCreatorShare();
}

void AiSettingsWidget::onProviderProfileSelected(int /*index*/)
{
    const QString name = _providerProfileCombo->currentData().toString();
    if (name.isEmpty()) {
        // "(No profile)" keeps whatever is in the fields - picking it is not
        // a command to change anything, it just says "these are ad-hoc". It IS
        // a selection though: the state becomes the plain provider, so the
        // dropdown above stops naming a profile the user just deselected.
        _selectedProviderProfile.clear();
        if (_deleteProfileButton)
            _deleteProfileButton->setEnabled(false);
        updateProviderComboSelection();
        updateCreatorShare();
        return;
    }
    applyProviderProfileToFields(name);
    updateCreatorShare();
}

void AiSettingsWidget::updateCreatorShare()
{
#ifdef MIDIEDITOR_GENERATOR_ENABLED
    if (!_creatorShareHint || !_providerProfileCombo)
        return;
    const QString name = _providerProfileCombo->currentData().toString();
    bool ok = false;
    const ProviderProfileStore::Profile p =
        name.isEmpty() ? ProviderProfileStore::Profile() : ProviderProfileStore::load(name, &ok);
    // The plain Hugging Face entry keeps a token of its own that can be shared.
    const bool plainEntry = name.isEmpty() && HuggingFace::isProvider(currentProviderId());
    const bool eligible = plainEntry || (ok && GeneratorAccount::canShare(p.baseUrl));
    _creatorShareHint->setVisible(eligible);
    if (!eligible)
        return;
    const QString page = QStringLiteral("<a href=\"midi-models\">%1</a>").arg(tr("MIDI Models"));
    if (plainEntry) {
        _creatorShareHint->setText(
            GeneratorAccount::providerShared()
                ? tr("The MIDI models (MidiCreator, Song Plan) run on the Spaces with the token entered "
                     "below - chosen on the %1 page.").arg(page)
                : tr("The MIDI models (MidiCreator, Song Plan) can run on the Spaces with the token "
                     "entered below: choose it on the %1 page.").arg(page));
        return;
    }
    _creatorShareHint->setText(
        GeneratorAccount::sharedProfile() == name
            ? tr("The MIDI models (MidiCreator, Song Plan) run on the Spaces with this profile's "
                 "token - chosen on the %1 page.").arg(page)
            : tr("The MIDI models (MidiCreator, Song Plan) can run on the Spaces with this "
                 "profile's token: choose it on the %1 page.").arg(page));
#endif
}

void AiSettingsWidget::applyProviderProfileToFields(const QString &name)
{
    bool ok = false;
    const ProviderProfileStore::Profile p = ProviderProfileStore::load(name, &ok);
    if (!ok) {
        // Vanished behind our back (portable copy, hand-edited settings).
        populateProviderProfiles();
        return;
    }

    // Picking a profile - in either picker - IS the selection state. The name
    // is kept in the store's canonical spelling so every later comparison and
    // the hint accept() writes agree with it. The state being LEFT is captured
    // first: the key still in the field may belong to it.
    const QString leavingProfile = _selectedProviderProfile;
    _selectedProviderProfile = p.name;

    // Pour the profile into the visible fields. Nothing is persisted here -
    // accept() writes the four active keys as it always did (the settings pages
    // commit when the dialog closes; there is no Cancel that could roll this
    // back, which is why nothing below writes a setting).
    {
        QScopedValueRollback<bool> applying(_applyingProviderProfile, true);
        // An OpenAI profile is an API-key connection. Put the auth switch on
        // "API key" too, so that when an edit later degrades the selection to
        // the plain OpenAI entry the page stays on the key the profile poured
        // in, instead of flipping to the plan.
        if (AiProviderIds::uiFamily(p.provider) == AiProviderIds::openAi())
            setAuthModeSilently(/*plan*/ false);
        // Show the profile's own entry while we work, so every currentData()
        // read below already sees this endpoint's provider id.
        selectProviderComboEntry(p.provider, name);
        // Exactly the steps a fixed provider entry runs (remember the old key,
        // load the new provider's key, default URL, placeholder, model list) -
        // called directly instead of through the combo, so nothing re-enters.
        applyProviderSwitch(p.provider, leavingProfile);
        _baseUrlEdit->setText(p.baseUrl);
        _apiKeyEdit->setText(ProviderProfileStore::apiKeyFor(name));
        // The field now holds THIS profile's key, so any earlier user edit for
        // this provider is no longer on screen: the dirty flag has to go with
        // it, or the poured key would count as typed and be written into the
        // provider's key memory on the way out.
        _keyFieldEditedFor.remove(p.provider);
        // The provider switch above filled the model list from the OLD endpoint -
        // the URL and key only became this profile's a line ago. Refill now that
        // all three fields agree, so the combo shows this endpoint's cached models
        // and this endpoint's favourites.
        populateModelsForProvider(p.provider);
        if (!p.model.isEmpty()) {
            int mIdx = _modelCombo->findData(p.model);
            if (mIdx >= 0)
                _modelCombo->setCurrentIndex(mIdx);
            else
                _modelCombo->setEditText(p.model);
        } else if (_modelCombo->count() > 0) {
            _modelCombo->setCurrentIndex(0);
        }
    }

    updateStreamingBlockStatus();
    updateModelsStatusLabel(p.provider);
    updateProviderProfileSelection();  // also re-derives the provider combo
    updatePlanModeUi();
    updateTokenLimitHint();
    if (_statusLabel) {
        _statusLabel->setStyleSheet("color: gray;");
        _statusLabel->setText(
            tr("Provider profile \"%1\" loaded into the fields.").arg(p.name));
    }
}

void AiSettingsWidget::onSaveProviderProfile()
{
    const QString provider = currentProviderId();
    if (provider.isEmpty())
        return;
    // The button is disabled in plan mode; this guards any other route in. A
    // sign-in is an account, not an endpoint plus key, and the store refuses
    // it too.
    if (AiProviderIds::isChatGpt(provider)) {
        _statusLabel->setStyleSheet("color: gray;");
        _statusLabel->setText(tr("A ChatGPT sign-in can't be saved as a provider profile."));
        return;
    }

    // "Save as..." IS the edit function - there is no separate one - so it must
    // offer the profile that is SELECTED, not the provider's display name. The
    // selection state is that profile (both pickers are views of it); it is
    // deliberately not resolved by scanning for a profile the fields happen to
    // equal, because on a fixed provider entry the user is explicitly not on
    // that profile and would be offered to overwrite it.
    const QString url = _baseUrlEdit->text().trimmed();
    const QString key = _apiKeyEdit->text().trimmed();
    QString suggestion = _selectedProviderProfile;
    // The profile this save is an EDIT of, as far as the page can tell.
    const QString editing = suggestion;
    if (suggestion.isEmpty()) {
        // The suggested name becomes stored data (the profile's name, also
        // written into .midipilot.json presets): the fixed entry's English
        // name, not its shown label (Phase 54, D5).
        suggestion = fixedProviderName(_providerCombo->currentData().toString());
        if (suggestion.isEmpty())
            suggestion = _providerCombo->currentText(); // a profile entry: its own name
    }

    bool ok = false;
    QString name = QInputDialog::getText(
        this,
        editing.isEmpty() ? tr("Save provider profile")
                          : tr("Save or update provider profile"),
        tr("Name for this endpoint (provider, base URL, API key and model).\n"
           "Keep the name to update that profile, or type a new one to save a copy:"),
        QLineEdit::Normal, suggestion, &ok);
    if (!ok)
        return;

    name = ProviderProfileStore::normalizeName(name);
    if (name.isEmpty()) {
        QMessageBox::warning(this, tr("Save provider profile"),
                             tr("Please enter a name for the profile."));
        return;
    }
    // Saving under a name that is taken REPLACES that profile's endpoint, key
    // and model. Say what will happen and ask, instead of quietly overwriting.
    if (ProviderProfileStore::exists(name)
        && QMessageBox::question(
               this, tr("Update provider profile"),
               tr("Update the provider profile \"%1\"?\n\n"
                  "Its provider, base URL, API key and model are replaced by "
                  "what the fields show now.")
                   .arg(name),
               QMessageBox::Yes | QMessageBox::No, QMessageBox::Yes)
               != QMessageBox::Yes) {
        return;
    }

    ProviderProfileStore::Profile p;
    p.name = name;
    p.provider = provider;
    p.baseUrl = url;
    p.model = currentModelId();
    const QString apiKey = key;
    // Judged BEFORE the overwrite: does this name change which server it
    // points at? Its cached model list and favourites are keyed by NAME, so
    // they would otherwise survive the move and describe the old endpoint.
    const bool endpointChanged =
        ProviderProfileStore::exists(name)
        && !ProviderProfileStore::matchesEndpoint(name, provider, p.baseUrl, apiKey);
    // The scope the VISIBLE fields belong to right now - the model list and
    // the favourites the user is looking at while pressing Save.
    const QString scopeBefore = modelScopeFor(provider);
    // ... and their CONTENT, read here rather than further down: the migration
    // below empties the ad-hoc scope, so a later read would hand the transfer
    // an empty set and file it over the profile - deleting the very list the
    // migration had just moved in.
    const QJsonArray fieldsModels = ModelListCache::models(scopeBefore);
    const QSet<QString> fieldsFavorites = ModelFavorites::favorites(scopeBefore);
    // Read before the save, because saving is what stops this endpoint from
    // being ad-hoc: afterwards it belongs to the profile.
    const QString adHocBefore = rememberedAdHocCustomBaseUrl();
    if (!ProviderProfileStore::save(p, apiKey)) {
        QMessageBox::warning(this, tr("Save provider profile"),
                             tr("Could not store the profile."));
        return;
    }
    // Naming the ad-hoc endpoint moves its leftovers into the profile: the
    // remembered ad-hoc URL, the key remembered under AI/api_key/custom, and
    // the shared "custom" scope's model list and favourites. Left behind, they
    // are what a later blank "Custom" pick used to serve up - a key and a
    // catalogue belonging to a server that now has a name of its own.
    ProviderProfileStore::migrateAdHocStateIntoProfile(name, adHocBefore);
    // Hand the endpoint's model list and favourites over to the scope that is
    // in force from here on. Without this, re-pointing a profile at another
    // server keeps the OLD server's list and favourites. A profile whose
    // endpoint did NOT change keeps whatever it already had.
    //
    // Naming a FRESH endpoint is already done by migrateAdHocStateIntoProfile()
    // above, which also clears what it moved; this block then finds the target
    // scope filled and its condition does nothing. It carries the two cases the
    // migration does not: a profile re-pointed at another server (no ad-hoc
    // memory to go by), and an overwrite that hands an EXISTING profile the
    // ad-hoc endpoint - there the migration leaves the profile's own, now stale,
    // list in place and this block replaces it with what the fields showed.
    const QString scopeAfter = ProviderProfileStore::modelScopeIdForProfile(name);
    if (!scopeAfter.isEmpty() && scopeAfter != scopeBefore) {
        const bool targetHasCache = !ModelListCache::models(scopeAfter).isEmpty();
        // Take over when the target list is stale (endpoint moved) or absent -
        // and only write at all when that actually changes something, so an
        // untouched scope keeps its honest "never fetched" state.
        if ((endpointChanged || !targetHasCache)
            && (!fieldsModels.isEmpty() || targetHasCache))
            ModelListCache::store(scopeAfter, fieldsModels);
        if (endpointChanged || !ModelFavorites::hasFavorites(scopeAfter)) {
            // An empty list REMOVES the entry - exactly right for a stale
            // favourite set of the endpoint this name used to point at.
            ModelFavorites::setFavorites(
                scopeAfter,
                QStringList(fieldsFavorites.cbegin(), fieldsFavorites.cend()));
        }
    }
    // Parity with the footer's "Save connection as provider profile...": the
    // endpoint you just named IS the active one, so say so. Without the hint
    // two profiles sharing an endpoint would resolve to whichever sorts first.
    ProviderProfileStore::setActiveProfileHint(name);

    // Rename, honestly: saving an existing profile under a NEW name leaves the
    // old one behind, and there is no other way to rename. Offer the deletion
    // only when the old profile still describes exactly what was just saved -
    // then "keep both" really would be two names for one connection. Defaults
    // to keeping both, so a deliberate copy needs no thought.
    if (!editing.isEmpty() && editing != name
        && ProviderProfileStore::exists(editing)
        && ProviderProfileStore::matchesEndpoint(editing, provider, url, key)
        && QMessageBox::question(
               this, tr("Rename provider profile"),
               tr("\"%1\" was saved, and the profile \"%2\" still describes the "
                  "same endpoint.\n\nDelete \"%2\" as well, so \"%1\" simply "
                  "replaces it? Answer No to keep both.")
                   .arg(name, editing),
               QMessageBox::Yes | QMessageBox::No, QMessageBox::No)
               == QMessageBox::Yes) {
        ProviderProfileStore::remove(editing);
        // remove() clears the OLD name's scoped favourites and model list; the
        // new name took its own copy over a few lines above, so nothing the
        // user can see is lost.
#ifdef MIDIEDITOR_GENERATOR_ENABLED
        // The MIDI models' token choice names a profile: left on the old
        // name, the runs would turn anonymous, and a profile created later
        // under that name would be shared without anyone choosing it. The
        // new profile is the same endpoint (matchesEndpoint above), so the
        // choice moves with it.
        if (ProviderProfileStore::normalizeName(GeneratorAccount::sharedProfile())
            == ProviderProfileStore::normalizeName(editing)) {
            GeneratorAccount::setSharedProfile(name);
            MidiModelsSettings::instance()->notifyChanged();
        }
#endif
    }

    populateProviderProfiles(name);
    // A custom endpoint that had no profile lived in the shared ad-hoc "custom"
    // model-list / favourites scope; it now owns "custom:profile:<id>". Refill
    // so the combo and the status line show the scope that is in force from
    // here on, instead of waiting for the next edit to re-derive it.
    {
        const QString keepModel = currentModelId();
        QScopedValueRollback<bool> applying(_applyingProviderProfile, true);
        populateModelsForProvider(p.provider);
        int idx = _modelCombo->findData(keepModel);
        if (idx >= 0)
            _modelCombo->setCurrentIndex(idx);
        else if (!keepModel.isEmpty())
            _modelCombo->setEditText(keepModel);
    }
    updateModelsStatusLabel(p.provider);
    updateStreamingBlockStatus();
    updateProviderComboSelection();
    _statusLabel->setStyleSheet("color: green;");
    _statusLabel->setText(tr("Provider profile \"%1\" saved.").arg(name));
}

void AiSettingsWidget::onDeleteProviderProfile()
{
    const QString name = _providerProfileCombo->currentData().toString();
    if (name.isEmpty())
        return;
    if (QMessageBox::question(
            this, tr("Delete provider profile"),
            tr("Delete the provider profile \"%1\"? The fields keep their current values.")
                .arg(name))
        != QMessageBox::Yes) {
        return;
    }
    ProviderProfileStore::remove(name);
#ifdef MIDIEDITOR_GENERATOR_ENABLED
    if (ProviderProfileStore::normalizeName(GeneratorAccount::sharedProfile())
        == ProviderProfileStore::normalizeName(name)) {
        GeneratorAccount::setSharedProfile(QString());
        MidiModelsSettings::instance()->notifyChanged();
    }
#endif
    // The selection cannot point at a profile that is gone. It degrades to the
    // plain provider - never to a sibling profile that shares the endpoint,
    // which is exactly what a re-scan would have picked.
    if (ProviderProfileStore::normalizeName(_selectedProviderProfile)
        == ProviderProfileStore::normalizeName(name)) {
        _selectedProviderProfile.clear();
    }
    populateProviderProfiles();
    // Mirror of the save path: the endpoint just fell back to the shared ad-hoc
    // "custom" scope, so its model list and favourites changed under us.
    {
        const QString provider = currentProviderId();
        const QString keepModel = currentModelId();
        QScopedValueRollback<bool> applying(_applyingProviderProfile, true);
        populateModelsForProvider(provider);
        int idx = _modelCombo->findData(keepModel);
        if (idx >= 0)
            _modelCombo->setCurrentIndex(idx);
        else if (!keepModel.isEmpty())
            _modelCombo->setEditText(keepModel);
        updateModelsStatusLabel(provider);
    }
    updateStreamingBlockStatus();
    _statusLabel->setStyleSheet("color: gray;");
    _statusLabel->setText(tr("Provider profile \"%1\" deleted.").arg(name));
}

void AiSettingsWidget::onEditSystemPrompts()
{
    SystemPromptDialog dialog(this);
    dialog.exec();

    // Update status indicator after dialog closes
    if (EditorContext::hasCustomPrompts()) {
        _promptsStatusLabel->setText(QString::fromUtf8("\xe2\x97\x8f ") + tr("Custom", "system prompts: customised"));
        _promptsStatusLabel->setStyleSheet("color: green;");
    } else {
        _promptsStatusLabel->setText(QString::fromUtf8("\xe2\x97\x8b ") + tr("Default", "system prompts: the built-in ones"));
        _promptsStatusLabel->setStyleSheet("color: gray;");
    }
}
