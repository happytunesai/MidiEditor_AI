#include "AiClient.h"
#include "ChatAttachments.h"
#include "ChatGptCredentials.h"
#include "HuggingFace.h"
#include "ModelListCache.h"
#include "SecretRedactor.h"
#include "../AppPaths.h"

#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QHash>
#include <QHostAddress>
#include <QJsonDocument>
#include <QNetworkRequest>
#include <QPointer>
#include <QRandomGenerator>
#include <QRegularExpression>
#include <QSet>
#include <QTimer>
#include <QUrl>

const QString AiClient::API_URL = QStringLiteral("https://api.openai.com/v1/chat/completions");
const QString AiClient::RESPONSES_API_URL = QStringLiteral("https://api.openai.com/v1/responses");
const QString AiClient::DEFAULT_MODEL = QStringLiteral("gpt-5.4");
const QString AiClient::DEFAULT_API_BASE_URL = QStringLiteral("https://api.openai.com/v1");
const QString AiClient::SETTINGS_KEY_API_KEY = QStringLiteral("AI/api_key");
const QString AiClient::SETTINGS_KEY_MODEL = QStringLiteral("AI/model");
const QString AiClient::SETTINGS_KEY_THINKING = QStringLiteral("AI/thinking_enabled");
const QString AiClient::SETTINGS_KEY_REASONING_EFFORT = QStringLiteral("AI/reasoning_effort");
const QString AiClient::SETTINGS_KEY_API_BASE_URL = QStringLiteral("AI/api_base_url");
const QString AiClient::SETTINGS_KEY_PROVIDER = QStringLiteral("AI/provider");

// The failures every send path reports before a request goes out.
static AiError noApiKeyError()
{
    return AiError::make(UiText::translate("AiClient",
                                           "No API key configured. Please set your API key in Settings."),
                         UiErrorKind::Other);
}

static AiError requestInProgressError()
{
    return AiError::make(UiText::translate("AiClient", "A request is already in progress."),
                         UiErrorKind::Other);
}

// Phase 31.1: blocklist is keyed per (provider, model, mode) where mode is
// "tools=1" for Agent Mode and "tools=0" for Simple Mode. Some models
// (notably the gpt-5*-pro family) only accept one transport, so a streaming
// failure in one mode must not poison the other.
static QString sessionStreamingBlockKey(const QString &provider,
                                         const QString &model,
                                         bool withTools)
{
    QString p = provider.isEmpty() ? QStringLiteral("openai") : provider;
    return p + QStringLiteral(":") + model
             + QStringLiteral(":tools=") + (withTools ? QStringLiteral("1")
                                                       : QStringLiteral("0"));
}

static QSet<QString> &sessionStreamingBlocklist()
{
    static QSet<QString> blocked;
    return blocked;
}

// Transient streaming blocks (a 429 / 5xx hit while streaming) auto-expire after
// kTransientStreamBlockMs, so a brief rate limit makes ONE request fall back to
// non-streaming without disabling streaming for the rest of the session. Genuine
// "streaming unsupported" blocks (silent 200, schema mismatch) stay permanent.
// Keyed like the permanent blocklist; value = epoch ms when the block was set.
static constexpr qint64 kTransientStreamBlockMs = 60000;

static QHash<QString, qint64> &transientStreamingBlocks()
{
    static QHash<QString, qint64> blocks;
    return blocks;
}

// Transient HTTP statuses worth a one-request non-streaming fallback + retry
// rather than a permanent streaming block.
static bool isTransientHttpStatus(int status)
{
    return status == 429 || status == 408 || status == 425 || status == 500
        || status == 502 || status == 503 || status == 504 || status == 529;
}

// OpenAI "pro" models (gpt-5-pro, gpt-5.5-pro, o3-pro, o1-pro, ...) are served
// ONLY by the Responses API; /v1/chat/completions returns HTTP 404 for them.
// They must use /v1/responses in BOTH Simple and Agent mode. Scoped to native
// OpenAI - other providers (OpenRouter, custom) proxy via their own
// chat/completions endpoint and are unaffected. Exposed as a static member so
// the routing predicate is unit-testable (see tests/test_streaming_fallback.cpp).
bool AiClient::modelRequiresResponsesApi(const QString &provider, const QString &model)
{
    const bool openAiNative = provider.isEmpty()
                              || provider == QStringLiteral("openai");
    if (!openAiNative) {
        return false;
    }
    // Anchored to the pro model FAMILY (o1-pro, o3-pro, gpt-5-pro,
    // gpt-5.5-pro, dated snapshots like gpt-5-pro-2026-01-01) - a plain
    // "-pro" substring match would also hit fine-tune IDs and custom names
    // ("ft:gpt-4o...:midi-prompt:...", "-prod-...", "-project-..."), forcing
    // chat-only models onto /v1/responses where they 400 on every send.
    static const QRegularExpression proFamily(
        QStringLiteral("^(o\\d+|gpt-\\d+(\\.\\d+)?)-pro(-.+)?$"));
    return proFamily.match(model.toLower()).hasMatch();
}

bool AiClient::modelUsesResponsesApiForTools(const QString &provider, const QString &model)
{
    const bool openAiNative = provider.isEmpty()
                              || provider == QStringLiteral("openai");
    if (!openAiNative) {
        return false;
    }
    // gpt-5* and gpt-6* (gpt-6-astra, released 2026-09-03): function tools
    // only on /v1/responses. Matching the gpt-5 prefix alone sent Astra's
    // Agent requests to chat/completions, which answered HTTP 400 "Function
    // tools with reasoning_effort are not supported for gpt-6-astra in
    // /v1/chat/completions. To use function tools, use /v1/responses"
    // (ASTRA-001, midipilot_api.log 2026-09-07).
    const QString m = model.toLower();
    return m.startsWith(QStringLiteral("gpt-5"))
        || m.startsWith(QStringLiteral("gpt-6"));
}

bool AiClient::isOpenAiReasoningFamily(const QString &model)
{
    // Inherently reasoning-capable, no temperature / top_p, developer role.
    const QString m = model.toLower();
    return m.startsWith(QStringLiteral("o1"))
        || m.startsWith(QStringLiteral("o3"))
        || m.startsWith(QStringLiteral("o4"))
        || m.startsWith(QStringLiteral("gpt-5"))
        || m.startsWith(QStringLiteral("gpt-6"));
}

QString AiClient::reasoningEffortForModel(const QString &model, const QString &effort)
{
    const bool gpt6 = model.toLower().startsWith(QStringLiteral("gpt-6"));
    if (gpt6) {
        // gpt-6-astra: low / medium / high / xhigh / max; "none" and
        // "minimal" are rejected - OpenAI's migration guide says start at low.
        if (effort == QStringLiteral("none") || effort == QStringLiteral("minimal")) {
            return QStringLiteral("low");
        }
        return effort;
    }
    // "max" exists only on gpt-6*; older reasoning models top out at xhigh.
    if (effort == QStringLiteral("max")) {
        return QStringLiteral("xhigh");
    }
    return effort;
}

AiClient::AiClient(QObject *parent)
    : QObject(parent),
      _manager(new QNetworkAccessManager(this)),
      _currentReply(nullptr),
      _settings(AppPaths::settings()),
      _isTestRequest(false),
      _useResponsesApi(false),
      _thinkingEnabled(false),
      _reasoningEffort(QStringLiteral("medium")),
      _maxTokensEnabled(false),
      _maxTokensLimit(16384),
      _hasToolsInRequest(false),
      _isStreaming(false),
      _streamHasTools(false),
      _streamGeminiCallCounter(0),
      _retryCount(0)
{
    _model = _settings->value(SETTINGS_KEY_MODEL, DEFAULT_MODEL).toString();
    _thinkingEnabled = _settings->value(SETTINGS_KEY_THINKING, true).toBool();
    _reasoningEffort = _settings->value(SETTINGS_KEY_REASONING_EFFORT, QStringLiteral("medium")).toString();
    // M5: a value stored by an older build (or edited by hand) may lack a
    // scheme; normalise on the way in, not at each of the four URL builders.
    _apiBaseUrl = normalizedBaseUrl(
        _settings->value(SETTINGS_KEY_API_BASE_URL, DEFAULT_API_BASE_URL).toString());
    _provider = _settings->value(SETTINGS_KEY_PROVIDER, QStringLiteral("openai")).toString();
    _maxTokensEnabled = _settings->value(QStringLiteral("AI/max_token_enabled"), false).toBool();
    _maxTokensLimit = _settings->value(QStringLiteral("AI/max_token_limit"), 16384).toInt();
    connect(_manager, &QNetworkAccessManager::finished, this, &AiClient::onReplyFinished);

    // Every client - the panel's, Song Builder's, the Settings probe - stops its plan
    // request when the user signs out. Registered through the header-only contract, so
    // this class stays free of the sign-in code; removed again when the client dies.
    const QPointer<AiClient> self(this);
    const quint64 signOutId = ChatGpt::addSignOutListener([self]() {
        if (self)
            QMetaObject::invokeMethod(self.data(), [self]() {
                if (self)
                    self->onChatGptSignedOut();
            }, Qt::AutoConnection);
    });
    connect(this, &QObject::destroyed, [signOutId]() { ChatGpt::removeSignOutListener(signOutId); });
}

static QString logFilePath()
{
    return AppPaths::dataFilePath(QStringLiteral("midipilot_api.log"));
}

// Writes request BODIES and events only - never request headers. That is what
// keeps the API key and the ChatGPT bearer token out of this plaintext file:
// both travel only in the Authorization / x-api-key header. Keep it that way.
static void logApi(const QString &entry)
{
    QFile f(logFilePath());
    if (f.open(QIODevice::Append | QIODevice::Text)) {
        QTextStream s(&f);
        s << QDateTime::currentDateTime().toString(Qt::ISODate) << " " << entry << "\n";
    }
}

// Phase 52: one line per request that carries attachments - their names only.
// The body log next to it is cut at a few KB, so the base64 data never lands
// in the log, but a provider error about an unreadable file needs to be
// traceable to the files that were sent. Names concatenated, never
// .arg()-substituted (file-name input).
static void logAttachmentSummary(const QString &tag, const QJsonArray &messages)
{
    QStringList names;
    for (const QJsonValue &value : messages) {
        const QJsonValue content = value.toObject().value(QStringLiteral("content"));
        if (ChatAttachments::hasAttachments(content))
            names << ChatAttachments::attachmentNames(content);
    }
    if (names.isEmpty())
        return;
    logApi(QStringLiteral("[") + tag + QStringLiteral("-ATTACHMENTS] count=")
           + QString::number(names.size()) + QStringLiteral(" names=")
           + names.join(QStringLiteral(", ")));
}

static void logInstructionProfileState(const QString &tag, const QString &model,
                                       const QJsonArray &messages)
{
    for (const QJsonValue &value : messages) {
        const QJsonObject msg = value.toObject();
        const QString role = msg.value(QStringLiteral("role")).toString();
        if (role != QStringLiteral("system") && role != QStringLiteral("developer"))
            continue;
        const QString content = msg.value(QStringLiteral("content")).toString();
        const bool hasGpt55Profile = content.contains(
            QStringLiteral("## GPT-5.5 MIDI TOOL MODE"));
        logApi(QStringLiteral("[%1-INSTRUCTIONS] model=%2 role=%3 chars=%4 gpt55_profile=%5 tail=%6")
            .arg(tag, model, role, QString::number(content.size()),
                 hasGpt55Profile ? QStringLiteral("yes") : QStringLiteral("no"),
                 content.right(1200)));
        return;
    }
}

static QString promptCacheKeyForRequest(const QString &model, bool hasTools)
{
    QString family = QStringLiteral("generic");
    const QString lower = model.toLower();
    if (lower.startsWith(QStringLiteral("gpt-6")))
        family = QStringLiteral("gpt-6");
    else if (lower.startsWith(QStringLiteral("gpt-5")))
        family = QStringLiteral("gpt-5");
    else if (lower.startsWith(QStringLiteral("gpt-4.1")))
        family = QStringLiteral("gpt-4.1");

    return QStringLiteral("midieditor-ai:%1:%2:v1")
        .arg(family, hasTools ? QStringLiteral("agent") : QStringLiteral("simple"));
}

static QJsonObject normalizeResponsesUsage(const QJsonObject &rawUsage)
{
    QJsonObject usage;
    usage[QStringLiteral("prompt_tokens")] = rawUsage[QStringLiteral("input_tokens")];
    usage[QStringLiteral("completion_tokens")] = rawUsage[QStringLiteral("output_tokens")];
    usage[QStringLiteral("total_tokens")] = rawUsage[QStringLiteral("total_tokens")];

    QJsonObject inputDetails = rawUsage[QStringLiteral("input_tokens_details")].toObject();
    if (!inputDetails.isEmpty()) {
        QJsonObject promptDetails;
        promptDetails[QStringLiteral("cached_tokens")] = inputDetails[QStringLiteral("cached_tokens")];
        usage[QStringLiteral("prompt_tokens_details")] = promptDetails;
    }

    return usage;
}

void AiClient::clearLog()
{
    QFile f(logFilePath());
    if (f.exists()) {
        f.resize(0);
    }
}

bool AiClient::isConfigured() const
{
    // The ChatGPT plan has no key: it is configured while an account is
    // signed in with plan usage granted and a plan model is chosen.
    if (isChatGptProvider(_provider)) {
        const ChatGpt::CredentialProvider *cred = ChatGpt::credentials();
        return cred && cred->isSignedIn() && cred->hasPlanScope()
               && !_model.trimmed().isEmpty();
    }
    // Local providers (Ollama) need no API key; everyone else does.
    return !apiKey().isEmpty() || !providerRequiresKey();
}

// v2.3 review M5: the ONE place a base URL is brought into the shape both the
// loopback check and the request builders need. See the header for why a
// scheme-less base URL was fatal.
QString AiClient::normalizedBaseUrl(const QString &baseUrl)
{
    QString text = baseUrl.trimmed();
    if (text.isEmpty())
        return text;

    // Only a real "<scheme>://" counts; anything else gets http:// prepended.
    const int schemeEnd = text.indexOf(QStringLiteral("://"));
    bool hasScheme = schemeEnd > 0 && text.at(0).isLetter();
    for (int i = 0; hasScheme && i < schemeEnd; ++i) {
        const QChar c = text.at(i);
        if (!(c.isLetterOrNumber() || c == QLatin1Char('+') || c == QLatin1Char('-')
              || c == QLatin1Char('.')))
            hasScheme = false;
    }
    if (hasScheme)
        return text;

    // A scheme-relative "//host/v1" only lacks the scheme itself; prepending
    // the full "http://" would produce "http:////host/v1".
    text.prepend(text.startsWith(QStringLiteral("//"))
                     ? QStringLiteral("http:")
                     : QStringLiteral("http://"));
    return text;
}

QString AiClient::redactForOutput(const QString &text) const
{
    // The live ChatGPT tokens are redacted for every provider: a text that
    // reaches the log after a switch may still quote the previous request.
    if (const ChatGpt::CredentialProvider *cred = ChatGpt::credentials())
        return AiSecrets::redactSecrets(text, apiKey(), cred->secretsForRedaction());
    return AiSecrets::redactSecrets(text, apiKey());
}

// True when the base URL names this machine. Two traps this avoids:
//   * "127.0.0.1.evil.com" is a PUBLIC name that merely STARTS with "127." -
//     a string prefix would hand a keyless exemption to a remote server;
//   * a URL typed without a scheme ("localhost:8080/v1") parses as scheme
//     "localhost" with an EMPTY host, so the exemption would never apply
//     (normalizedBaseUrl fixes that for the check AND for the request).
static bool endpointIsLoopback(const QString &baseUrl)
{
    const QString text = AiClient::normalizedBaseUrl(baseUrl);
    if (text.isEmpty())
        return false;

    QString host = QUrl::fromUserInput(text).host().trimmed().toLower();
    // A trailing dot is the DNS root: "localhost." IS "localhost".
    while (host.endsWith(QLatin1Char('.')))
        host.chop(1);
    // Literal IPv6 hosts may arrive bracketed depending on the caller.
    if (host.size() > 1 && host.startsWith(QLatin1Char('['))
        && host.endsWith(QLatin1Char(']')))
        host = host.mid(1, host.size() - 2);
    if (host.isEmpty())
        return false;

    // Exactly "localhost" only. v2.3 review L1: "*.localhost" is reserved by
    // RFC 6761 but NOT resolved locally by Windows - "a.b.localhost" goes to
    // the configured DNS server like any other name and can answer from
    // off-box, so granting it the keyless exemption without resolving it was
    // a guess. A local server is reachable as "localhost" or as a loopback
    // literal; both still qualify below.
    if (host == QStringLiteral("localhost"))
        return true;

    // Numeric comparison, never a string prefix.
    const QHostAddress addr(host);
    return !addr.isNull() && addr.isLoopback();
}

bool AiClient::providerRequiresKey(const QString &provider, const QString &baseUrl)
{
    const QString p = provider.trimmed().toLower();
    if (p == QStringLiteral("ollama"))
        return false;
    // The ChatGPT plan authenticates with the signed-in account, never a key.
    if (isChatGptProvider(p))
        return false;
    // A custom endpoint on this machine (llama.cpp, LM Studio, a keyless
    // provider profile) authenticates by locality, not by key - treating it
    // like a cloud provider would flip MidiPilot to "Not configured" the
    // moment such a profile is applied.
    if (p == QStringLiteral("custom"))
        return !endpointIsLoopback(baseUrl);
    return true;
}

bool AiClient::providerRequiresKey() const
{
    return providerRequiresKey(_provider, apiBaseUrl());
}

void AiClient::applyAuthHeader(QNetworkRequest &request) const
{
    // Fail closed: the plan's bearer is set only by postChatGpt(), on a request
    // to ChatGpt::apiBaseUrl(). An API key (a stale AI/api_key) must never ride
    // along with a plan request, and no API-key builder may run for it.
    if (isChatGptProvider(_provider))
        return;
    const QString key = apiKey();
    if (key.isEmpty())
        return;
    if (isAnthropicProvider(_provider))
        request.setRawHeader("x-api-key", key.toUtf8());
    else
        request.setRawHeader("Authorization", QStringLiteral("Bearer %1").arg(key).toUtf8());
}

QString AiClient::model() const
{
    return _model;
}

void AiClient::setModel(const QString &model)
{
    _model = model;
    _settings->setValue(SETTINGS_KEY_MODEL, model);
}

QString AiClient::apiKey() const
{
    if (_transientConnection)
        return _transientApiKey;
    return _settings->value(SETTINGS_KEY_API_KEY).toString();
}

void AiClient::useTransientConnection(const QString &provider, const QString &baseUrl,
                                      const QString &apiKey, const QString &model)
{
    // Members only - the stored (MidiPilot) connection stays as it is.
    _transientConnection = true;
    _transientApiKey = apiKey;
    _provider = provider;
    _apiBaseUrl = normalizedBaseUrl(baseUrl);
    _model = model;
}

void AiClient::useTransientRequestSettings(bool thinking, const QString &effort, int maxTokens)
{
    // Members only - the stored (MidiPilot) values stay as they are, and
    // reloadSettings() reads them again.
    _thinkingEnabled = thinking;
    if (!effort.isEmpty())
        _reasoningEffort = effort;
    if (maxTokens == 0) {
        _maxTokensEnabled = false;
    } else if (maxTokens > 0) {
        _maxTokensEnabled = true;
        _maxTokensLimit = maxTokens;
    }
}

void AiClient::setApiKey(const QString &key)
{
    _settings->setValue(SETTINGS_KEY_API_KEY, key);
}

QString AiClient::apiBaseUrl() const
{
    return _apiBaseUrl;
}

void AiClient::setApiBaseUrl(const QString &url)
{
    // M5: normalise where the value ENTERS the client, so the loopback check,
    // apiBaseUrl() and every "_apiBaseUrl + /endpoint" builder agree. Storing
    // the normalised form too means the Settings field shows the URL that is
    // actually used instead of one that silently fails.
    _apiBaseUrl = normalizedBaseUrl(url);
    _settings->setValue(SETTINGS_KEY_API_BASE_URL, _apiBaseUrl);
}

QString AiClient::provider() const
{
    return _provider;
}

void AiClient::setProvider(const QString &provider)
{
    _provider = provider;
    _settings->setValue(SETTINGS_KEY_PROVIDER, provider);
}

bool AiClient::thinkingEnabled() const
{
    return _thinkingEnabled;
}

void AiClient::setThinkingEnabled(bool enabled)
{
    _thinkingEnabled = enabled;
    _settings->setValue(SETTINGS_KEY_THINKING, enabled);
}

QString AiClient::reasoningEffort() const
{
    return _reasoningEffort;
}

void AiClient::setReasoningEffort(const QString &effort)
{
    _reasoningEffort = effort;
    _settings->setValue(SETTINGS_KEY_REASONING_EFFORT, effort);
}

void AiClient::setNextRequestPolicyOverride(bool forceSequentialTools,
                                            const QString &reasoningEffortOverride)
{
    _nextForceSequentialTools = forceSequentialTools;
    _nextReasoningEffortOverride = reasoningEffortOverride;
}

void AiClient::reloadSettings()
{
    _transientConnection = false;
    _transientApiKey.clear();
    _model = _settings->value(SETTINGS_KEY_MODEL, DEFAULT_MODEL).toString();
    _thinkingEnabled = _settings->value(SETTINGS_KEY_THINKING, true).toBool();
    _reasoningEffort = _settings->value(SETTINGS_KEY_REASONING_EFFORT, QStringLiteral("medium")).toString();
    // M5: normalise on the way in - see setApiBaseUrl().
    _apiBaseUrl = normalizedBaseUrl(
        _settings->value(SETTINGS_KEY_API_BASE_URL, DEFAULT_API_BASE_URL).toString());
    _provider = _settings->value(SETTINGS_KEY_PROVIDER, QStringLiteral("openai")).toString();
    _maxTokensEnabled = _settings->value(QStringLiteral("AI/max_token_enabled"), false).toBool();
    _maxTokensLimit = _settings->value(QStringLiteral("AI/max_token_limit"), 16384).toInt();
}

bool AiClient::maxTokensEnabled() const
{
    return _maxTokensEnabled;
}

int AiClient::maxTokensLimit() const
{
    return _maxTokensLimit;
}

bool AiClient::isReasoningModel() const
{
    // Models that are inherently reasoning-capable and don't support temperature.
    // They require "developer" role instead of "system". One definition for
    // every family (o-series, gpt-5*, gpt-6*): isOpenAiReasoningFamily().
    // Claude: every model that takes an effort level (the footer shows the
    // effort picker for it); the Messages API treats both roles alike.
    if (isAnthropicProvider(_provider))
        return AnthropicMessages::traitsFor(_model).effort;
    // Hugging Face serves open models under names like "openai/gpt-oss-120b":
    // what they take comes from the model list (huggingFaceEfforts()).
    if (HuggingFace::isProvider(_provider))
        return false;
    return isOpenAiReasoningFamily(_model);
}

// The Hugging Face model list's entry for a model; empty for every other
// provider and while the list has not been loaded.
static QJsonObject huggingFaceEntry(const QString &provider, const QString &model)
{
    return HuggingFace::isProvider(provider)
               ? ModelListCache::entry(provider, HuggingFace::baseModelId(model))
               : QJsonObject();
}

// The reasoning levels that entry names.
static QStringList huggingFaceEfforts(const QString &provider, const QString &model)
{
    QStringList out;
    const QJsonArray efforts = huggingFaceEntry(provider, model)
                                   .value(QStringLiteral("reasoningEfforts")).toArray();
    for (const QJsonValue &v : efforts)
        out << v.toString();
    return out;
}

// Adds reasoning_effort for a Hugging Face model that takes it; does nothing
// for any other provider.
static void applyHuggingFaceEffort(QJsonObject &body, const QString &provider,
                                   const QString &model, bool thinking, const QString &effort)
{
    if (!HuggingFace::isProvider(provider))
        return;
    const QString level = HuggingFace::effortToSend(thinking, effort,
                                                    huggingFaceEfforts(provider, model));
    if (!level.isEmpty())
        body[QStringLiteral("reasoning_effort")] = level;
}

bool AiClient::takesReasoningEffort() const
{
    return isReasoningModel() || !huggingFaceEfforts(_provider, _model).isEmpty();
}

AiError AiClient::huggingFaceHttpError(const QString &provider, int status)
{
    if (!HuggingFace::isProvider(provider))
        return AiError();
    if (status == 402) {
        return AiError::http(
            UiText::translate("AiClient",
                              "Your Hugging Face credits are used up (HTTP 402). Wait until the next "
                              "month's free credits arrive, or add credits at %1")
                .arg(HuggingFace::billingPageUrl()),
            status).asTerminal();
    }
    if (status == 403) {
        return AiError::http(
            UiText::translate("AiClient",
                              "Hugging Face refused the access token (HTTP 403). It needs the permission "
                              "\"Make calls to Inference Providers\". Edit the token at %1 and try again.")
                .arg(HuggingFace::tokenPageUrl()),
            status).asTerminal();
    }
    return AiError();
}

bool AiClient::isGeminiThinkingModel() const
{
    // Gemini 2.5+ and 3.x models are "thinking" models that support
    // reasoning_effort but NOT temperature.  Sending temperature causes
    // the model to use its default (high) thinking level, leading to very
    // slow responses.  We detect these so we can send reasoning_effort: "low"
    // to keep responses fast.
    if (_provider != QStringLiteral("gemini"))
        return false;
    QString m = _model.toLower();
    return m.startsWith(QStringLiteral("gemini-2.5"))
        || m.startsWith(QStringLiteral("gemini-3"));
}

bool AiClient::isBusy() const
{
    // A plan request waiting for its access token (or a backoff) has no reply
    // in flight yet, but it is in progress.
    return _currentReply != nullptr || _awaitingChatGptToken;
}

void AiClient::cancelRequest()
{
    // Also invalidates any scheduled auto-retry (its lambda checks the
    // generation) - during a backoff wait _currentReply is null, so the
    // abort below alone would not stop the pending re-post.
    _sendGeneration++;
    _userCancelled = true; // silence the OperationCanceled "timed out" toast
    // A plan request waiting for its token or a backoff: the bumped generation
    // drops the pending step; this ends the request itself.
    _awaitingChatGptToken = false;
    if (_cg.active)
        _cg = ChatGptRequest();
    if (_currentReply) {
        QNetworkReply *reply = _currentReply;
        _currentReply = nullptr;
        reply->disconnect(this);
        reply->abort();
        reply->deleteLater(); // was leaked on the streaming path (its finished
                              // lambda, disconnected just above, never ran)
    }
    if (_isStreaming) {
        // The stream's own finished lambda restores this state, but we just
        // disconnected it, so it will never run. Without this, _isStreaming
        // stays true (onReplyFinished then bails for EVERY later reply) and the
        // manager-level finished handler stays disconnected -> the whole AI
        // subsystem is wedged after a Stop-during-stream.
        _isStreaming = false;
        _streamHasTools = false;
        _streamToolCalls.clear();
        clearStreamingRetryContext();
        connect(_manager, &QNetworkAccessManager::finished, this,
                &AiClient::onReplyFinished, Qt::UniqueConnection);
    }
}

int AiClient::contextWindowForModel(const QString &model) const
{
    QString idRaw = (model.isEmpty() ? _model : model);

    if (HuggingFace::isProvider(_provider)) {
        const int listed = huggingFaceEntry(_provider, idRaw)
                               .value(QStringLiteral("contextWindow")).toInt();
        if (listed > 0)
            return listed;
        idRaw = HuggingFace::baseModelId(idRaw);
    }

    // Phase 26: prefer the cached value from <userdata>/midipilot_models.json
    int cached = ModelListCache::contextWindowFor(idRaw);
    if (cached > 0)
        return cached;

    QString m = idRaw.toLower();

    // Claude ids carry family and version (claude-opus-5-5): 1M tokens from
    // the 4.6 generation on, 200K before.
    if (AnthropicMessages::traitsFor(m).known)
        return AnthropicMessages::traitsFor(m).contextWindow;

    // Match by prefix — handles version variants like gpt-4o-2024-08-06
    if (m.startsWith(QStringLiteral("gpt-6")))       return 1050000; // gpt-6-astra: 1.05M
    if (m.startsWith(QStringLiteral("gpt-5")))       return 1000000;
    if (m.startsWith(QStringLiteral("gpt-4o")))      return 128000;
    if (m.startsWith(QStringLiteral("gpt-4.1")))     return 1000000;
    if (m.startsWith(QStringLiteral("o4-mini")))      return 200000;
    if (m.startsWith(QStringLiteral("o3")))           return 200000;
    if (m.startsWith(QStringLiteral("o1")))           return 200000;
    if (m.startsWith(QStringLiteral("claude-4")))     return 200000;
    if (m.startsWith(QStringLiteral("claude-3")))     return 200000;
    if (m.startsWith(QStringLiteral("gemini-2.5")))   return 1000000;
    if (m.startsWith(QStringLiteral("gemini-2.0")))   return 1000000;
    if (m.startsWith(QStringLiteral("gemini-1.5")))   return 1000000;

    return 128000; // safe default
}

// === Output token limit ===
//
// What the models can write in one answer grew from 16384 (gpt-4o) to 128000
// (gpt-5 and later, Claude 4.6 and later) and 65536 (Gemini 2.5 and 3.x) -
// and thinking counts toward it. The setting is therefore "Automatic" (the
// provider's or the model's own maximum) or one of a few steps, and a step is
// never sent above what the model takes.

int AiClient::outputTokenCeilingFromId(const QString &model)
{
    QString m = model.trimmed().toLower();
    // "vendor/model" ids of OpenRouter-style catalogues.
    const int slash = m.lastIndexOf(QLatin1Char('/'));
    if (slash >= 0)
        m = m.mid(slash + 1);

    const AnthropicMessages::ModelTraits claude = AnthropicMessages::traitsFor(m);
    if (claude.known)
        return claude.maxOutputTokens;

    if (m.startsWith(QStringLiteral("gpt-5")) || m.startsWith(QStringLiteral("gpt-6"))) {
        // The "-chat" variants are the small-output ones (gpt-5.2-chat: 32000).
        return m.contains(QStringLiteral("chat")) ? 16384 : 128000;
    }
    if (m.startsWith(QStringLiteral("gpt-4.1")))  return 32768;
    if (m.startsWith(QStringLiteral("gpt-4o")) || m.startsWith(QStringLiteral("chatgpt-4o")))
        return 16384;
    if (m.startsWith(QStringLiteral("o3")) || m.startsWith(QStringLiteral("o4")))
        return 100000;
    if (m.startsWith(QStringLiteral("gemini-2.5")) || m.startsWith(QStringLiteral("gemini-3")))
        return 65536;
    return 0;
}

int AiClient::outputTokenCeilingForModel(const QString &model, const QString &provider)
{
    // Only what the list states: the ids carry names of other families.
    if (HuggingFace::isProvider(provider))
        return huggingFaceEntry(provider, model).value(QStringLiteral("maxOutputTokens")).toInt();
    const int cached = ModelListCache::maxOutputTokensFor(model);
    return cached > 0 ? cached : outputTokenCeilingFromId(model);
}

int AiClient::outputLimitToSend(bool enabled, int limit, int ceiling)
{
    if (!enabled || limit <= 0)
        return 0;
    return ceiling > 0 ? qMin(limit, ceiling) : limit;
}

QString AiClient::outputLimitField(const QString &provider)
{
    const QString p = provider.trimmed().toLower();
    return (p.isEmpty() || p == QStringLiteral("openai"))
               ? QStringLiteral("max_completion_tokens")
               : QStringLiteral("max_tokens");
}

int AiClient::outputLimitToSend() const
{
    return outputLimitToSend(_maxTokensEnabled, _maxTokensLimit,
                             outputTokenCeilingForModel(_model, _provider));
}

void AiClient::applyChatOutputLimit(QJsonObject &body) const
{
    const int limit = outputLimitToSend();
    if (limit > 0)
        body[outputLimitField(_provider)] = limit;
}

void AiClient::sendRequest(const QString &systemPrompt,
                            const QJsonArray &conversationHistory,
                            const QJsonValue &userMessage)
{
    // Build messages array
    QJsonArray messages;

    // System prompt: reasoning models require "developer" role, standard models use "system".
    // Gemini thinking models still use "system" per Google's docs.
    bool reasoning = isReasoningModel();
    QJsonObject systemMsg;
    systemMsg[QStringLiteral("role")] = (reasoning && _provider != QStringLiteral("gemini"))
        ? QStringLiteral("developer")
        : QStringLiteral("system");
    systemMsg[QStringLiteral("content")] = systemPrompt;
    messages.append(systemMsg);

    // Conversation history
    for (const QJsonValue &msg : conversationHistory) {
        messages.append(msg);
    }

    // Current user message
    QJsonObject userMsg;
    userMsg[QStringLiteral("role")] = QStringLiteral("user");
    userMsg[QStringLiteral("content")] = userMessage;
    messages.append(userMsg);

    sendMessages(messages);
}

void AiClient::sendMessages(const QJsonArray &messages, const QJsonArray &tools)
{
    sendMessagesInternal(messages, tools, true);
}

void AiClient::sendMessagesInternal(const QJsonArray &messages,
                                    const QJsonArray &tools,
                                    bool allowGeminiNativeToolsPath)
{
    // The ChatGPT plan first: it has its own configuration texts and its own
    // transport (always streamed, never Chat Completions). The answer still
    // arrives as one responseReceived, as callers of sendMessages expect.
    if (isChatGptProvider(_provider)) {
        sendChatGpt(messages, tools, ChatGptEmit::ResponseReceived, /*liveSignals=*/false);
        return;
    }

    if (!isConfigured()) {
        emit errorOccurred(noApiKeyError());
        return;
    }

    if (_currentReply) {
        emit errorOccurred(requestInProgressError());
        return;
    }

    // Google's Gemini OpenAI-compat endpoint
    // (generativelanguage.googleapis.com/v1beta/openai/chat/completions)
    // mishandles multi-turn tool loops: after we echo back the assistant's
    // tool_calls plus our `role: tool` results, Gemini frequently responds
    // with `finish_reason: function_call_filter: MALFORMED_FUNCTION_CALL`
    // and an empty body. Routing the entire Gemini agent loop through the
    // native `:streamGenerateContent` endpoint instead — even when the user
    // has live streaming disabled — works around the compat-layer bug. The
    // native helper buffers everything and emits a single
    // responseReceived at the end, so callers can't tell the difference.
    if (allowGeminiNativeToolsPath && !tools.isEmpty() && _provider == QStringLiteral("gemini")) {
        sendStreamingMessagesGemini(messages, tools);
        return;
    }

    _sendGeneration++; // supersedes any pending auto-retry
    _isTestRequest = false;
    _hasToolsInRequest = !tools.isEmpty();
    _retryCount = 0;

    // Claude: the native Messages API in every mode (no Chat-Completions
    // shim). onReplyFinished translates the answer back.
    _useAnthropicApi = isAnthropicProvider(_provider);
    if (_useAnthropicApi) {
        _useResponsesApi = false;
        const QJsonObject body = AnthropicMessages::requestBody(
            messages, tools, anthropicRequestOptions(false));
        const QByteArray data = QJsonDocument(body).toJson(QJsonDocument::Compact);
        QNetworkRequest request{QUrl(_apiBaseUrl + QStringLiteral("/messages"))};
        applyAnthropicHeaders(request, body);
        request.setTransferTimeout(requestTimeoutMs(true));

        logAttachmentSummary(QStringLiteral("CLAUDE-REQ"), messages);
        logApi(QStringLiteral("[CLAUDE-REQ] model=%1 stream=no tools=%2 beta=%3 body=%4")
               .arg(_model,
                    tools.isEmpty() ? QStringLiteral("none") : QString::number(tools.size()),
                    QString::fromLatin1(AnthropicMessages::betaHeader(body)),
                    QString::fromUtf8(data.left(4000))));

        _lastRequest = request;
        _lastRequestData = data;
        _userCancelled = false; // a new request supersedes any earlier Stop
        _currentReply = _manager->post(request, data);
        return;
    }

    bool reasoning = isReasoningModel();
    bool geminiThinking = isGeminiThinkingModel();

    // gpt-5* / gpt-6* do not support reasoning_effort + tools on
    // /v1/chat/completions; use /v1/responses for that combination
    // (OpenAI-native only). The family predicate keeps newly released
    // versions on the same transport automatically.
    _useResponsesApi = (!tools.isEmpty()
                        && modelUsesResponsesApiForTools(_provider, _model))
                       || modelRequiresResponsesApi(_provider, _model);

    QJsonObject body;
    body[QStringLiteral("model")] = _model;

    if (_useResponsesApi) {
        // --- Responses API format ---

        // Convert messages to Responses API input array
        QJsonArray input;
        for (const QJsonValue &msgVal : messages) {
            QJsonObject m = msgVal.toObject();
            QString role = m[QStringLiteral("role")].toString();

            if (role == QStringLiteral("system")) {
                QJsonObject item;
                item[QStringLiteral("role")] = QStringLiteral("developer");
                item[QStringLiteral("content")] = m[QStringLiteral("content")];
                input.append(item);
            } else if (role == QStringLiteral("assistant")) {
                if (m.contains(QStringLiteral("tool_calls"))) {
                    // Emit each tool_call as a function_call item
                    for (const QJsonValue &tcVal : m[QStringLiteral("tool_calls")].toArray()) {
                        QJsonObject tc = tcVal.toObject();
                        QJsonObject fn = tc[QStringLiteral("function")].toObject();
                        QJsonObject item;
                        item[QStringLiteral("type")] = QStringLiteral("function_call");
                        item[QStringLiteral("call_id")] = tc[QStringLiteral("id")];
                        item[QStringLiteral("name")] = fn[QStringLiteral("name")];
                        item[QStringLiteral("arguments")] = fn[QStringLiteral("arguments")];
                        input.append(item);
                    }
                } else {
                    input.append(m);
                }
            } else if (role == QStringLiteral("tool")) {
                QJsonObject item;
                item[QStringLiteral("type")] = QStringLiteral("function_call_output");
                item[QStringLiteral("call_id")] = m[QStringLiteral("tool_call_id")];
                item[QStringLiteral("output")] = m[QStringLiteral("content")];
                input.append(item);
            } else {
                // developer, user — pass through. Phase 52: a user message
                // with attachments carries Chat-shaped parts; the Responses
                // API wants input_text / input_image / input_file.
                if (m.value(QStringLiteral("content")).isArray())
                    m[QStringLiteral("content")] =
                        ChatAttachments::toResponsesContent(m.value(QStringLiteral("content")));
                input.append(m);
            }
        }
        body[QStringLiteral("input")] = input;

        // Convert tools: flatten {type, function:{...}} → {type, name, ...}
        QJsonArray responsesTools;
        for (const QJsonValue &toolVal : tools) {
            QJsonObject fn = toolVal.toObject()[QStringLiteral("function")].toObject();
            QJsonObject item;
            item[QStringLiteral("type")] = QStringLiteral("function");
            item[QStringLiteral("name")] = fn[QStringLiteral("name")];
            item[QStringLiteral("description")] = fn[QStringLiteral("description")];
            item[QStringLiteral("parameters")] = fn[QStringLiteral("parameters")];
            if (fn.contains(QStringLiteral("strict")))
                item[QStringLiteral("strict")] = fn[QStringLiteral("strict")];
            responsesTools.append(item);
        }
        body[QStringLiteral("tools")] = responsesTools;

        // Phase 31: when AgentRunner asked for sequential tools (gpt-5.5*
        // composition/edit on OpenAI-native), suppress parallel function
        // calls so the model has to commit to one well-formed tool call
        // instead of fanning out into multiple minimal placeholders.
        if (_nextForceSequentialTools) {
            body[QStringLiteral("parallel_tool_calls")] = false;
        }

        // Prompt caching is automatic, but a stable cache key helps OpenAI
        // route repeated MidiPilot requests with the same static prefix
        // (developer prompt + tool schemas) to the same cache shard. Keep the
        // key coarse and content-free: no file names, user text, or song data.
        body[QStringLiteral("prompt_cache_key")] = promptCacheKeyForRequest(_model, !tools.isEmpty());

        // Reasoning effort as nested object
        QJsonObject reasoningObj;
        QString effortToSend;
        if (!_nextReasoningEffortOverride.isEmpty()) {
            // Phase 31 one-shot override (e.g. "low" for gpt-5.5*
            // composition/edit) — wins over both `_thinkingEnabled` and
            // the user's configured `_reasoningEffort`.
            effortToSend = _nextReasoningEffortOverride;
            qInfo().noquote() << QStringLiteral(
                "[POLICY] reasoning_effort overridden: %1 -> %2 (per-request override)")
                .arg(_thinkingEnabled ? _reasoningEffort : QStringLiteral("medium"),
                     effortToSend);
        } else if (_thinkingEnabled) {
            effortToSend = _reasoningEffort;
        } else {
            effortToSend = QStringLiteral("medium");
        }
        reasoningObj[QStringLiteral("effort")] = reasoningEffortForModel(_model, effortToSend);
        // Ask the model to produce human-readable summaries of its
        // reasoning. These come back as `output[].type == "reasoning"`
        // items with a `summary[]` array of `{type:"summary_text", text:"..."}`
        // entries — we forward them to the UI via `streamReasoningDelta`
        // (see normalizeResponsesApiResponse + onReplyFinished).
        reasoningObj[QStringLiteral("summary")] = QStringLiteral("auto");
        body[QStringLiteral("reasoning")] = reasoningObj;

    } else {
        // --- Chat Completions API format ---
        body[QStringLiteral("messages")] = messages;

        if (!tools.isEmpty()) {
            body[QStringLiteral("tools")] = tools;
        }

        if (reasoning) {
            if (_thinkingEnabled) {
                body[QStringLiteral("reasoning_effort")] = reasoningEffortForModel(_model, _reasoningEffort);
            } else if (!tools.isEmpty()) {
                body[QStringLiteral("reasoning_effort")] = QStringLiteral("medium");
            } else {
                body[QStringLiteral("reasoning_effort")] = QStringLiteral("low");
            }
        } else if (geminiThinking) {
            // Gemini 2.5+ / 3.x are thinking models that support reasoning_effort
            // via OpenAI compat.  Without this, they default to high thinking
            // which makes responses extremely slow (40-200+ seconds).
            if (_thinkingEnabled) {
                body[QStringLiteral("reasoning_effort")] = reasoningEffortForModel(_model, _reasoningEffort);
            } else {
                body[QStringLiteral("reasoning_effort")] = QStringLiteral("low");
            }
        } else if (_provider == QStringLiteral("ollama")) {
            // Phase 26.2b: local "thinking" models (qwen3.x etc.) otherwise burn
            // minutes reasoning by default, which makes the Agent loop unusable.
            // isReasoningModel() only matches OpenAI families, so without this an
            // Ollama model gets no thinking control at all. Drive it through the
            // OpenAI-compat /v1 reasoning_effort lever, honouring the user's
            // thinking toggle and defaulting to "low" when thinking is off so the
            // loop stays responsive. Non-thinking models simply ignore the field.
            // (`think:false` is native to Ollama's /api/chat, not /v1 — adding
            // that transport is roadmap 26.4.)
            body[QStringLiteral("temperature")] = 0.3;
            body[QStringLiteral("reasoning_effort")] =
                _thinkingEnabled ? _reasoningEffort : QStringLiteral("low");
        } else {
            body[QStringLiteral("temperature")] = 0.3;
            applyHuggingFaceEffort(body, _provider, _model, _thinkingEnabled, _reasoningEffort);
        }

        // Only with an output limit chosen in Settings. On "Automatic" the
        // model uses its full output capacity.
        applyChatOutputLimit(body);
    }

    QJsonDocument doc(body);
    QByteArray data = doc.toJson(QJsonDocument::Compact);

    // Create HTTP request — use Responses API URL when needed
    QString url = _useResponsesApi
                  ? (_apiBaseUrl + QStringLiteral("/responses"))
                  : (_apiBaseUrl + QStringLiteral("/chat/completions"));
    QNetworkRequest request{QUrl(url)};
    request.setHeader(QNetworkRequest::ContentTypeHeader, QStringLiteral("application/json"));
    applyAuthHeader(request);
    // Generous timeouts: reasoning/thinking models can take minutes,
    // non-reasoning models still need time for large structured outputs.
    request.setTransferTimeout(requestTimeoutMs(reasoning || geminiThinking));

    logInstructionProfileState(QStringLiteral("REQUEST"), _model, messages);
    logAttachmentSummary(QStringLiteral("REQUEST"), messages);
    logApi(QStringLiteral("[REQUEST] model=%1 reasoning=%2 tools=%3 api=%4 body=%5")
           .arg(_model,
                reasoning ? QStringLiteral("yes") : QStringLiteral("no"),
                tools.isEmpty() ? QStringLiteral("none") : QString::number(tools.size()),
                _useResponsesApi ? QStringLiteral("responses") : QStringLiteral("completions"),
                QString::fromUtf8(data.left(4000))));

    _lastRequest = request;
    _lastRequestData = data;
    _userCancelled = false; // a new request supersedes any earlier Stop
    _currentReply = _manager->post(request, data);
}

void AiClient::sendMessagesWithRequestSnapshot(const QJsonArray &messages,
                                               const QJsonArray &tools,
                                               const QString &provider,
                                               const QString &model,
                                               const QString &apiBaseUrl,
                                               bool allowGeminiNativeToolsPath)
{
    const QString currentProvider = _provider;
    const QString currentModel = _model;
    const QString currentApiBaseUrl = _apiBaseUrl;

    _provider = provider;
    _model = model;
    // M5: the snapshot is another way a base URL enters the client.
    _apiBaseUrl = normalizedBaseUrl(apiBaseUrl);
    sendMessagesInternal(messages, tools, allowGeminiNativeToolsPath);

    _provider = currentProvider;
    _model = currentModel;
    _apiBaseUrl = currentApiBaseUrl;
}

void AiClient::testConnection()
{
    // The plan's test lists the models: it proves the sign-in and the plan
    // scope without spending any plan usage.
    if (isChatGptProvider(_provider)) {
        chatGptTestConnection();
        return;
    }

    if (!isConfigured()) {
        emit connectionTestResult(false, tr("No API key configured."));
        return;
    }

    if (_currentReply) {
        emit connectionTestResult(false, tr("A request is already in progress."));
        return;
    }

    _sendGeneration++; // supersedes any pending auto-retry
    _isTestRequest = true;
    _useAnthropicApi = isAnthropicProvider(_provider);

    bool reasoning = isReasoningModel();

    QJsonArray messages;
    QJsonObject msg;
    msg[QStringLiteral("role")] = QStringLiteral("user");
    msg[QStringLiteral("content")] = QStringLiteral("Reply with: OK");
    messages.append(msg);

    QByteArray data;
    QString endpointPath;

    if (_useAnthropicApi) {
        // Claude: one short Messages request. Models that always think do so
        // here too, so leave room for that thinking beyond the two words.
        QJsonObject body;
        body[QStringLiteral("model")] = _model;
        body[QStringLiteral("messages")] = messages;
        body[QStringLiteral("max_tokens")] = 512;
        if (AnthropicMessages::traitsFor(_model).effort)
            body[QStringLiteral("output_config")] =
                QJsonObject{{QStringLiteral("effort"), QStringLiteral("low")}};
        data = QJsonDocument(body).toJson(QJsonDocument::Compact);
        QNetworkRequest request{QUrl(_apiBaseUrl + QStringLiteral("/messages"))};
        applyAnthropicHeaders(request, body);
        request.setTransferTimeout(30000);
        logApi(QStringLiteral("[TEST-REQ] model=%1 body=%2").arg(_model, QString::fromUtf8(data)));
        _userCancelled = false; // a new request supersedes any earlier Stop
        _currentReply = _manager->post(request, data);
        return;
    }

    if (modelRequiresResponsesApi(_provider, _model)) {
        // "Pro" OpenAI models are served only by the Responses API; the chat
        // endpoint returns 404 ("not a chat model"). Probe /v1/responses instead
        // so the Test button matches how real requests are routed.
        QJsonObject body;
        body[QStringLiteral("model")] = _model;
        QJsonArray input;
        QJsonObject item;
        item[QStringLiteral("role")] = QStringLiteral("user");
        item[QStringLiteral("content")] = QStringLiteral("Reply with: OK");
        input.append(item);
        body[QStringLiteral("input")] = input;
        body[QStringLiteral("max_output_tokens")] = 64;
        if (reasoning) {
            QJsonObject r;
            r[QStringLiteral("effort")] = QStringLiteral("low");
            body[QStringLiteral("reasoning")] = r;
        }
        data = QJsonDocument(body).toJson(QJsonDocument::Compact);
        endpointPath = QStringLiteral("/responses");
    } else {
        QJsonObject body;
        body[QStringLiteral("model")] = _model;
        body[QStringLiteral("messages")] = messages;

        if (reasoning) {
            // Reasoning models: use top-level reasoning_effort string
            body[QStringLiteral("reasoning_effort")] = QStringLiteral("low");
            body[QStringLiteral("max_completion_tokens")] = 64;
        } else if (_provider == QStringLiteral("ollama")) {
            // Keep the test fast even if the user's default Ollama model is a heavy
            // "thinking" one (qwen3.x) — otherwise a "Reply with: OK" probe can spin
            // for minutes. Mirrors the reasoning_effort lever used for real requests
            // (Phase 26.2b).
            body[QStringLiteral("reasoning_effort")] = QStringLiteral("low");
            body[QStringLiteral("max_completion_tokens")] = 64;
        } else if (HuggingFace::isProvider(_provider)) {
            // Few of the inference providers take max_completion_tokens.
            body[outputLimitField(_provider)] = 64;
            applyHuggingFaceEffort(body, _provider, _model, false, QString());
        } else {
            body[QStringLiteral("max_completion_tokens")] = 16;
        }

        data = QJsonDocument(body).toJson(QJsonDocument::Compact);
        endpointPath = QStringLiteral("/chat/completions");
    }

    QNetworkRequest request{QUrl(_apiBaseUrl + endpointPath)};
    request.setHeader(QNetworkRequest::ContentTypeHeader, QStringLiteral("application/json"));
    applyAuthHeader(request);
    // TIMEOUT-LOCAL-001: the connection test asks for 16 tokens, so 15 s is
    // plenty against a cloud endpoint and keeps a wrong key/URL failing fast.
    // A local server has to LOAD the model into VRAM on the first request -
    // a 9 GB 14B routinely needs longer than that from cold, so the test would
    // report "cannot reach the server" for a setup that is perfectly fine.
    // Hugging Face first routes the request to an inference provider.
    request.setTransferTimeout(_provider == QStringLiteral("ollama") ? 120000
                               : HuggingFace::isProvider(_provider)  ? 30000
                                                                     : 15000);

    logApi(QStringLiteral("[TEST-REQ] model=%1 body=%2").arg(_model, QString::fromUtf8(data.left(4000))));

    _userCancelled = false; // a new request supersedes any earlier Stop
    _currentReply = _manager->post(request, data);
}

// Universal "thought / reasoning" extractor. Walks an arbitrary response
// object (full non-streaming response OR a single streaming chunk) and
// returns any human-readable thought text it can find, joined with blank
// lines. Recognises every shape we currently know about so we don't need
// per-provider emit code.
//
// Supported shapes:
//   * OpenAI Responses API (full):
//        output[].type == "reasoning" -> summary[].{type:"summary_text",text}
//        output[].type == "reasoning" -> content[].{type:"reasoning_text"|"text",text}
//   * OpenAI Chat Completions (full message OR streaming delta):
//        choices[0].message.reasoning_content   (string)
//        choices[0].message.reasoning           (string OR {content:string})
//        choices[0].delta.reasoning_content     (string)
//        choices[0].delta.reasoning             (string OR {content:string})
//   * Gemini (native streamGenerateContent OR full generateContent):
//        candidates[0].content.parts[].thought == true -> text
//   * Gemini OpenAI-compat: same as OpenAI Chat Completions (`reasoning` field)
//   * Anthropic Messages (full):
//        content[].type == "thinking" -> thinking
//   * Anthropic streaming events:
//        type == "content_block_delta" + delta.type == "thinking_delta" -> delta.thinking
//        type == "content_block_start" + content_block.type == "thinking" -> content_block.thinking
//   * Generic top-level fallbacks: "reasoning", "reasoning_content", "thought", "thinking"
static QString extractReasoningFromJson(const QJsonObject &obj)
{
    auto appendLine = [](QString &out, const QString &t) {
        if (t.isEmpty()) return;
        if (!out.isEmpty()) out += QStringLiteral("\n\n");
        out += t;
    };
    auto stringOrContent = [](const QJsonValue &v) -> QString {
        if (v.isString()) return v.toString();
        if (v.isObject()) {
            QJsonObject o = v.toObject();
            QString s = o.value(QStringLiteral("content")).toString();
            if (!s.isEmpty()) return s;
            s = o.value(QStringLiteral("text")).toString();
            if (!s.isEmpty()) return s;
            s = o.value(QStringLiteral("thinking")).toString();
            if (!s.isEmpty()) return s;
        }
        return QString();
    };

    QString out;

    // ---- OpenAI Responses API ---------------------------------------------
    if (obj.contains(QStringLiteral("output")) && obj.value(QStringLiteral("output")).isArray()) {
        for (const QJsonValue &item : obj.value(QStringLiteral("output")).toArray()) {
            QJsonObject itemObj = item.toObject();
            if (itemObj.value(QStringLiteral("type")).toString() != QStringLiteral("reasoning"))
                continue;
            for (const QJsonValue &s : itemObj.value(QStringLiteral("summary")).toArray()) {
                QJsonObject sObj = s.toObject();
                QString t = sObj.value(QStringLiteral("text")).toString();
                if (!t.isEmpty()) appendLine(out, t);
            }
            for (const QJsonValue &c : itemObj.value(QStringLiteral("content")).toArray()) {
                QJsonObject cObj = c.toObject();
                QString t = cObj.value(QStringLiteral("text")).toString();
                if (!t.isEmpty()) appendLine(out, t);
            }
        }
    }

    // ---- OpenAI Chat Completions (full + streaming) -----------------------
    if (obj.contains(QStringLiteral("choices")) && obj.value(QStringLiteral("choices")).isArray()) {
        for (const QJsonValue &cv : obj.value(QStringLiteral("choices")).toArray()) {
            QJsonObject choice = cv.toObject();
            for (const QString &key : { QStringLiteral("delta"), QStringLiteral("message") }) {
                QJsonObject m = choice.value(key).toObject();
                if (m.isEmpty()) continue;
                QString t = m.value(QStringLiteral("reasoning_content")).toString();
                if (!t.isEmpty()) appendLine(out, t);
                t = stringOrContent(m.value(QStringLiteral("reasoning")));
                if (!t.isEmpty()) appendLine(out, t);
                t = stringOrContent(m.value(QStringLiteral("thinking")));
                if (!t.isEmpty()) appendLine(out, t);
            }
        }
    }

    // ---- Gemini native (candidates[].content.parts[].thought) -------------
    if (obj.contains(QStringLiteral("candidates")) && obj.value(QStringLiteral("candidates")).isArray()) {
        for (const QJsonValue &cv : obj.value(QStringLiteral("candidates")).toArray()) {
            QJsonObject cand = cv.toObject();
            QJsonObject content = cand.value(QStringLiteral("content")).toObject();
            for (const QJsonValue &pv : content.value(QStringLiteral("parts")).toArray()) {
                QJsonObject part = pv.toObject();
                if (part.value(QStringLiteral("thought")).toBool()) {
                    QString t = part.value(QStringLiteral("text")).toString();
                    if (!t.isEmpty()) appendLine(out, t);
                }
            }
        }
    }

    // ---- Anthropic Messages (full content[]) ------------------------------
    if (obj.contains(QStringLiteral("content")) && obj.value(QStringLiteral("content")).isArray()) {
        for (const QJsonValue &cv : obj.value(QStringLiteral("content")).toArray()) {
            QJsonObject part = cv.toObject();
            if (part.value(QStringLiteral("type")).toString() == QStringLiteral("thinking")) {
                QString t = part.value(QStringLiteral("thinking")).toString();
                if (t.isEmpty()) t = part.value(QStringLiteral("text")).toString();
                if (!t.isEmpty()) appendLine(out, t);
            }
        }
    }

    // ---- Anthropic streaming events ---------------------------------------
    QString eventType = obj.value(QStringLiteral("type")).toString();
    if (eventType == QStringLiteral("content_block_delta")) {
        QJsonObject delta = obj.value(QStringLiteral("delta")).toObject();
        if (delta.value(QStringLiteral("type")).toString() == QStringLiteral("thinking_delta")) {
            QString t = delta.value(QStringLiteral("thinking")).toString();
            if (!t.isEmpty()) appendLine(out, t);
        }
    } else if (eventType == QStringLiteral("content_block_start")) {
        QJsonObject block = obj.value(QStringLiteral("content_block")).toObject();
        if (block.value(QStringLiteral("type")).toString() == QStringLiteral("thinking")) {
            QString t = block.value(QStringLiteral("thinking")).toString();
            if (!t.isEmpty()) appendLine(out, t);
        }
    }

    // ---- Generic top-level fallback ---------------------------------------
    if (out.isEmpty()) {
        for (const QString &k : { QStringLiteral("reasoning"),
                                  QStringLiteral("reasoning_content"),
                                  QStringLiteral("thought"),
                                  QStringLiteral("thinking") }) {
            QString t = stringOrContent(obj.value(k));
            if (!t.isEmpty()) { appendLine(out, t); break; }
        }
    }

    return out;
}

// Converts a /v1/responses response into the same shape as /v1/chat/completions
// so the rest of the code (AgentRunner, Simple mode) can stay unchanged.
// Also extracts any `reasoning.summary[]` text from `output[].type=="reasoning"`
// items into `outReasoningText` (joined with blank lines) so the caller can
// forward it to the UI via `streamReasoningDelta`.
static QJsonObject normalizeResponsesApiResponse(const QJsonObject &respObj,
                                                 QString *outReasoningText = nullptr)
{
    QJsonObject message;
    message[QStringLiteral("role")] = QStringLiteral("assistant");

    QString textContent;
    QJsonArray toolCalls;
    QString reasoningText;

    for (const QJsonValue &item : respObj[QStringLiteral("output")].toArray()) {
        QJsonObject itemObj = item.toObject();
        QString type = itemObj[QStringLiteral("type")].toString();

        if (type == QStringLiteral("message")) {
            for (const QJsonValue &c : itemObj[QStringLiteral("content")].toArray()) {
                if (c.toObject()[QStringLiteral("type")].toString() == QStringLiteral("output_text")) {
                    textContent += c.toObject()[QStringLiteral("text")].toString();
                }
            }
        } else if (type == QStringLiteral("function_call")) {
            QJsonObject tc;
            tc[QStringLiteral("id")] = itemObj[QStringLiteral("call_id")];
            tc[QStringLiteral("type")] = QStringLiteral("function");
            QJsonObject fn;
            fn[QStringLiteral("name")] = itemObj[QStringLiteral("name")];
            fn[QStringLiteral("arguments")] = itemObj[QStringLiteral("arguments")];
            tc[QStringLiteral("function")] = fn;
            toolCalls.append(tc);
        } else if (type == QStringLiteral("reasoning")) {
            // OpenAI thought summary: optional summary[] of {type:"summary_text", text:"..."}.
            for (const QJsonValue &s : itemObj[QStringLiteral("summary")].toArray()) {
                QJsonObject sObj = s.toObject();
                if (sObj[QStringLiteral("type")].toString() == QStringLiteral("summary_text")) {
                    QString t = sObj[QStringLiteral("text")].toString();
                    if (!t.isEmpty()) {
                        if (!reasoningText.isEmpty())
                            reasoningText += QStringLiteral("\n\n");
                        reasoningText += t;
                    }
                }
            }
        }
    }

    message[QStringLiteral("content")] = textContent.isEmpty()
        ? QJsonValue(QJsonValue::Null) : QJsonValue(textContent);
    if (!toolCalls.isEmpty()) {
        message[QStringLiteral("tool_calls")] = toolCalls;
    }

    // Map Responses API status to Chat Completions finish_reason
    QString status = respObj[QStringLiteral("status")].toString();
    QString finishReason;
    if (!toolCalls.isEmpty())
        finishReason = QStringLiteral("tool_calls");
    else if (status == QStringLiteral("incomplete"))
        finishReason = QStringLiteral("length");
    else
        finishReason = QStringLiteral("stop");

    QJsonObject choice;
    choice[QStringLiteral("message")] = message;
    choice[QStringLiteral("finish_reason")] = finishReason;

    QJsonArray choices;
    choices.append(choice);

    QJsonObject normalized;
    normalized[QStringLiteral("choices")] = choices;

    // Copy and remap Responses API usage field
    // Responses API uses "input_tokens"/"output_tokens" instead of "prompt_tokens"/"completion_tokens"
    if (respObj.contains(QStringLiteral("usage"))) {
        normalized[QStringLiteral("usage")] = normalizeResponsesUsage(
            respObj[QStringLiteral("usage")].toObject());
    }

    return normalized;
}

// Parse an HTTP Retry-After header into milliseconds. Supports the integer-seconds
// form (what AI providers almost always send) and the HTTP-date form. Returns -1
// when the header is absent or unparseable. Clamped to one hour.
static int parseRetryAfterMs(QNetworkReply *reply)
{
    if (!reply) return -1;
    const QByteArray raw = reply->rawHeader("Retry-After").trimmed();
    if (raw.isEmpty()) return -1;
    bool isInt = false;
    const long secs = raw.toLong(&isInt);
    if (isInt) {
        return secs > 0 ? static_cast<int>(qMin<long>(secs, 3600) * 1000) : 0;
    }
    const QDateTime when = QDateTime::fromString(QString::fromLatin1(raw), Qt::RFC2822Date);
    if (when.isValid()) {
        const qint64 ms = QDateTime::currentDateTimeUtc().msecsTo(when.toUTC());
        return ms > 0 ? static_cast<int>(qMin<qint64>(ms, 3600LL * 1000)) : 0;
    }
    return -1;
}

// Friendly provider name for user-facing error messages.
static QString providerDisplayName(const QString &id)
{
    if (id == QStringLiteral("openai"))     return QStringLiteral("OpenAI");
    if (id == QStringLiteral("chatgpt"))    return QStringLiteral("ChatGPT plan");
    if (id == QStringLiteral("openrouter")) return QStringLiteral("OpenRouter");
    if (id == QStringLiteral("gemini"))     return QStringLiteral("Google Gemini");
    if (id == QStringLiteral("anthropic"))  return QStringLiteral("Claude");
    if (id == QStringLiteral("ollama"))     return QStringLiteral("Ollama");
    if (HuggingFace::isProvider(id))        return HuggingFace::displayName();
    if (id.isEmpty() || id == QStringLiteral("custom")) return QStringLiteral("the API");
    return id;
}

void AiClient::onReplyFinished(QNetworkReply *reply)
{
    // Streaming requests handle their own finish — skip the normal handler
    if (_isStreaming) {
        reply->deleteLater();
        return;
    }

    _currentReply = nullptr;

    if (reply->error() == QNetworkReply::OperationCanceledError) {
        logApi(QStringLiteral("[TIMEOUT] Request timed out or was cancelled"));
        // A user Stop (cancelRequest set _userCancelled) is not an error - only
        // a genuine transfer timeout should surface the toast.
        if (_isTestRequest) {
            // TESTHANG-001: a timed-out connection test used to emit NOTHING, so
            // the settings page sat on "Testing connection..." with the button
            // disabled forever - and the temporary AiClient leaked, because its
            // deleteLater hangs off this very signal.
            if (!_userCancelled) {
                emit connectionTestResult(false,
                    tr("Connection test timed out. The server did not answer in time - "
                       "with a local model this can simply mean it is still loading."));
            }
        } else if (!_userCancelled) {
            emit errorOccurred(AiError::make(
                UiText::translate("AiClient",
                                  "Request timed out. The prompt may be too complex for this model, "
                                  "or the provider is slow. Try a simpler prompt or a different model."),
                UiErrorKind::Timeout));
        }
        _userCancelled = false;
        reply->deleteLater();
        return;
    }
    _userCancelled = false;

    QByteArray responseData = reply->readAll();
    int statusCode = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();

    logApi(QStringLiteral("[RESPONSE] HTTP %1 body=%2").arg(statusCode)
               .arg(redactForOutput(QString::fromUtf8(responseData.left(8000)))));

    if (reply->error() != QNetworkReply::NoError) {
        AiError errorMsg;

        bool retriable = false;
        int baseDelayMs = 0;
        const bool rateLimited = (statusCode == 429);

        // 429 covers two very different cases: a transient rate limit (a retry
        // helps) and "insufficient_quota" (the account is out of credits/budget -
        // retrying is pointless). Tell them apart by the provider's error code so
        // we don't sit through three useless retries on a hard billing error.
        bool insufficientQuota = false;
        QString apiErrorMessage;
        QString apiErrorType;
        {
            const QJsonDocument errDoc = QJsonDocument::fromJson(responseData);
            if (errDoc.isObject()) {
                const QJsonObject e = errDoc.object().value(QStringLiteral("error")).toObject();
                // H1: this message is echoed into the chat bubble below, and a
                // provider that quotes the failing request URL would carry the
                // key with it.
                apiErrorMessage = redactForOutput(
                    e.value(QStringLiteral("message")).toString().trimmed());
                apiErrorType = e.value(QStringLiteral("type")).toString();
                insufficientQuota =
                    e.value(QStringLiteral("code")).toString() == QStringLiteral("insufficient_quota")
                    || e.value(QStringLiteral("type")).toString() == QStringLiteral("insufficient_quota");
                // The Hugging Face router may send the message itself as "error".
                if (HuggingFace::isProvider(_provider) && apiErrorMessage.isEmpty())
                    apiErrorMessage = redactForOutput(
                        errDoc.object().value(QStringLiteral("error")).toString().trimmed());
            }
        }
        const AiError huggingFaceError = huggingFaceHttpError(_provider, statusCode);

        if (!huggingFaceError.isEmpty()) {
            errorMsg = huggingFaceError;
        } else if (statusCode == 401) {
            errorMsg = AiError::http(
                UiText::translate("AiClient", "Invalid API key. Please check your key in Settings."), 401);
        } else if (statusCode == 429 && insufficientQuota) {
            // Out of quota - pass the provider's own message straight through (it
            // already says to check plan/billing and links the docs).
            errorMsg = AiError::make(
                apiErrorMessage.isEmpty()
                    ? UiText::translate("AiClient",
                                        "You exceeded your current quota, please check your plan and billing details.")
                    : UiText::verbatim(apiErrorMessage),
                UiErrorKind::Quota, 0, apiErrorMessage);
            // Hard quota error - leave retriable = false so we surface it at once.
        } else if (statusCode == 429) {
            // A rate limit reports no status: once the backoff below is over,
            // nothing retries it again.
            errorMsg = AiError::make(
                UiText::translate("AiClient",
                                  "Rate limit reached for %1. Please wait a moment and try again - "
                                  "if it keeps happening, check your provider quota or switch model.")
                    .arg(providerDisplayName(_provider)),
                UiErrorKind::Quota);
            retriable = true;
            baseDelayMs = 2000;
        } else if (statusCode == 408 || statusCode == 425 || statusCode == 500
                   || statusCode == 502 || statusCode == 503 || statusCode == 504
                   || statusCode == 529) {
            if (errorIndicatesUnparsableToolCall(apiErrorMessage)) {
                // TOOLJSON-500: the server is fine - the MODEL produced a tool
                // call that could not be parsed, virtually always because one
                // call tried to write a whole song and generation ran out of
                // context mid-JSON. Re-sending the identical request cannot
                // succeed - it is deterministic. In the reported session the
                // server answered each repeat within a second (17 failures in
                // 34 s, with no new generation), so the cost is noise rather
                // than time; the damage is that the user is told the wrong
                // cause and the run ends with nothing learned. Leave
                // retriable = false so OUR blind retry stays out of it;
                // AgentRunner still retries, but with a corrective hint that
                // actually changes the model's behaviour.
                errorMsg = AiError::make(
                    UiText::translate("AiClient",
                                      "The model produced a tool call that %1 could not parse - "
                                      "usually because one call tried to write too much and ran out "
                                      "of context. Ask for a smaller step (one track, a few bars at "
                                      "a time), or give the model a larger context window. "
                                      "Server said: %2")
                        .arg(providerDisplayName(_provider))
                        .arg(apiErrorMessage.left(300)),
                    UiErrorKind::ToolCallCutOff, 0, apiErrorMessage.left(300));
                retriable = false;
            } else {
                errorMsg = AiError::http(
                    UiText::translate("AiClient",
                                      "%1 is busy or temporarily unavailable (HTTP %2). Please try again in a moment.")
                        .arg(providerDisplayName(_provider))
                        .arg(statusCode),
                    statusCode);
                retriable = true;
                baseDelayMs = 1000;
            }
        } else if (reply->error() == QNetworkReply::HostNotFoundError ||
                   reply->error() == QNetworkReply::ConnectionRefusedError) {
            if (_provider == QStringLiteral("ollama")) {
                // Phase 26.1: local server, not the internet. Point at the real
                // cause instead of the generic "check your connection".
                // A local server that is not running: a repeat cannot help.
                errorMsg = AiError::make(
                    UiText::translate("AiClient",
                                      "Can't reach the Ollama server at %1. Is Ollama installed and "
                                      "running? Start it (run \"ollama serve\" or launch the Ollama app), "
                                      "then try again. See the manual for local-AI setup.")
                        .arg(redactForOutput(_apiBaseUrl)),
                    UiErrorKind::Network).asTerminal();
            } else {
                errorMsg = AiError::make(
                    UiText::translate("AiClient",
                                      "Unable to connect to the API. Please check your internet connection."),
                    UiErrorKind::Network);
            }
        } else if (_useAnthropicApi && statusCode >= 400) {
            // Claude's error body names the cause (an unknown model, a
            // rejected attachment, an empty credit balance) - show it instead
            // of Qt's generic reply text.
            errorMsg = AnthropicMessages::httpErrorMessage(statusCode, apiErrorType,
                                                           apiErrorMessage);
        } else if (statusCode == 0 &&
                   (reply->error() == QNetworkReply::TimeoutError ||
                    reply->error() == QNetworkReply::TemporaryNetworkFailureError ||
                    reply->error() == QNetworkReply::ProxyTimeoutError)) {
            // Transient network blip with no HTTP status - worth a couple of retries.
            errorMsg = AiError::make(
                UiText::translate("AiClient", "Network hiccup talking to %1. Please try again.")
                    .arg(providerDisplayName(_provider)),
                UiErrorKind::Network);
            retriable = true;
            baseDelayMs = 1000;
        } else {
            // H1: errorString() quotes the full request URL, which carries the
            // key for Gemini and for any key-in-query custom endpoint.
            // Hugging Face names the cause in its body (an unknown model, a
            // model without tool support), which Qt's text does not repeat.
            const QString qtWords = HuggingFace::isProvider(_provider) && !apiErrorMessage.isEmpty()
                                        ? apiErrorMessage.left(500)
                                        : redactForOutput(reply->errorString());
            errorMsg = AiError::http(
                UiText::translate("AiClient", "API error (HTTP %1): %2").arg(statusCode).arg(qtWords),
                statusCode, qtWords);
        }

        // Retry transient errors with backoff. Honor the provider's Retry-After
        // header when present (the exact wait it asks for); otherwise exponential
        // backoff (base, x2, x4) with a little jitter. We do NOT sit and auto-wait
        // longer than kMaxAutoRetryDelayMs - a long Retry-After (e.g. an hourly
        // quota) is surfaced to the user instead of silently hanging the request.
        const int kMaxRetries = 3;
        const int kMaxAutoRetryDelayMs = 20000;
        int retryDelayMs = baseDelayMs << _retryCount;                 // base, 2x, 4x...
        const int retryAfterMs = parseRetryAfterMs(reply);
        if (retryAfterMs >= 0) {
            retryDelayMs = retryAfterMs;
        }
        retryDelayMs += static_cast<int>(QRandomGenerator::global()->bounded(400)); // jitter

        if (retriable && !_isTestRequest && _retryCount < kMaxRetries
            && !_lastRequestData.isEmpty() && retryDelayMs <= kMaxAutoRetryDelayMs) {
            _retryCount++;
            reply->deleteLater();
            const int waitSec = (retryDelayMs + 999) / 1000;
            logApi(QStringLiteral("[RETRY] Scheduling retry %1/%2 in %3ms for HTTP %4 (retry-after=%5ms)")
                       .arg(_retryCount).arg(kMaxRetries).arg(retryDelayMs).arg(statusCode).arg(retryAfterMs));
            emit retrying((rateLimited ? UiText::translate("AiClient", "Rate limited - retrying in %1 s (%2/%3)...")
                                       : UiText::translate("AiClient", "Service busy - retrying in %1 s (%2/%3)..."))
                              .arg(waitSec).arg(_retryCount).arg(kMaxRetries));
            const quint64 gen = _sendGeneration;
            QTimer::singleShot(retryDelayMs, this, [this, gen]() {
                // A cancel, a new send, or another in-flight request
                // supersedes this retry - never re-post a stale request
                // (a duplicate in-flight reply would be double-processed,
                // e.g. executing the same agent tool calls twice).
                if (gen != _sendGeneration || _currentReply) {
                    logApi(QStringLiteral("[RETRY] skipped - superseded by a newer request or cancel"));
                    return;
                }
                _currentReply = _manager->post(_lastRequest, _lastRequestData);
            });
            return;
        }

        // Retries exhausted (or the requested wait was too long to sit through):
        // if a rate-limit told us how long, fold it into the message so the user
        // understands it's their provider account's limit, not an app bug.
        if (rateLimited && retryAfterMs > 0) {
            errorMsg = AiError::make(
                UiText::translate("AiClient",
                                  "Rate limit reached for %1. Try again in about %2 s - this is your "
                                  "provider account's limit, not a bug. Check your quota or switch model "
                                  "if it persists.")
                    .arg(providerDisplayName(_provider))
                    .arg((retryAfterMs + 999) / 1000),
                UiErrorKind::Quota);
        }

        if (_isTestRequest) {
            emit connectionTestResult(false, errorMsg.message.display());
        } else {
            emit errorOccurred(errorMsg);
        }

        reply->deleteLater();
        return;
    }

    QJsonDocument doc = QJsonDocument::fromJson(responseData);
    if (doc.isNull() || !doc.isObject()) {
        const AiError msg = AiError::make(UiText::translate("AiClient", "Invalid response from API."),
                                          UiErrorKind::Other);
        if (_isTestRequest) {
            emit connectionTestResult(false, msg.message.display());
        } else {
            emit errorOccurred(msg);
        }
        reply->deleteLater();
        return;
    }

    QJsonObject responseObj = doc.object();

    if (_isTestRequest) {
        emit connectionTestResult(true, tr("Connection successful! Model: %1").arg(_model));
        reply->deleteLater();
        return;
    }

    // Universal "thought" extraction: works for OpenAI Responses, OpenAI
    // Chat Completions (with reasoning_content / reasoning), Gemini native
    // (parts[].thought), Anthropic (content[].type=="thinking"), and any
    // provider that exposes one of the common keys. Emits a single delta
    // with the full text — the UI streams it inline as gray italic.
    // Must run BEFORE normalize, because Responses API output[] is dropped
    // by the conversion to Chat Completions shape.
    {
        QString reasoningText = extractReasoningFromJson(responseObj);
        if (!reasoningText.isEmpty()) {
            logApi(QStringLiteral("[REASONING] %1 chars: %2")
                   .arg(reasoningText.size())
                   .arg(reasoningText.left(200)));
            emit streamReasoningDelta(reasoningText);
        }
    }

    // If Responses API was used, normalize to Chat Completions format
    // so AgentRunner and Simple mode don't need separate code paths.
    if (_useResponsesApi) {
        responseObj = normalizeResponsesApiResponse(responseObj);
    }

    // Claude: translate the Messages API answer the same way (its thinking
    // was already forwarded above).
    if (_useAnthropicApi) {
        const AnthropicMessages::Result claude = AnthropicMessages::fromMessage(responseObj);
        const QJsonObject u = claude.usage;
        logApi(QStringLiteral("[CLAUDE-DONE] model=%1 stop=%2 chars=%3 toolCalls=%4 "
                              "in=%5 cache_read=%6 cache_write=%7 out=%8 dropped=%9")
               .arg(claude.servedModel, claude.stopReason)
               .arg(claude.text.size()).arg(claude.toolCalls)
               .arg(u.value(QStringLiteral("input_tokens")).toInt())
               .arg(u.value(QStringLiteral("cache_read_input_tokens")).toInt())
               .arg(u.value(QStringLiteral("cache_creation_input_tokens")).toInt())
               .arg(u.value(QStringLiteral("output_tokens")).toInt())
               .arg(QString::fromUtf8(QJsonDocument(claude.inputTransformations)
                                          .toJson(QJsonDocument::Compact))));
        if (claude.stopReason == QStringLiteral("refusal")) {
            emit errorOccurred(AnthropicMessages::refusalMessage(claude));
            reply->deleteLater();
            return;
        }
        // Same outcomes as on the streamed path: the token limit, and an
        // answer with neither text nor a tool call (AgentRunner would
        // otherwise end the run with "Done.").
        if (claude.stopReason == QStringLiteral("max_tokens")) {
            emit errorOccurred(anthropicTokenLimitMessage(!_hasToolsInRequest));
            reply->deleteLater();
            return;
        }
        if (claude.text.isEmpty() && claude.toolCalls == 0) {
            emit errorOccurred(AiError::make(
                UiText::translate("AiClient",
                                  "Claude ended without output (stop_reason=%1) - "
                                  "the model returned no text and no tool call.")
                    .arg(claude.stopReason),
                UiErrorKind::EmptyAnswer, 0, claude.stopReason));
            reply->deleteLater();
            return;
        }
        responseObj = claude.response;
    }

    // Normalize provider-specific usage fields to canonical OpenAI format
    // (prompt_tokens, completion_tokens, total_tokens)
    if (!responseObj.contains(QStringLiteral("usage"))
        || responseObj[QStringLiteral("usage")].toObject().isEmpty()
        || !responseObj[QStringLiteral("usage")].toObject().contains(QStringLiteral("prompt_tokens"))) {

        QJsonObject usage;
        bool found = false;

        // Check for existing usage with non-standard field names (Anthropic: input_tokens/output_tokens)
        QJsonObject rawUsage = responseObj[QStringLiteral("usage")].toObject();
        if (rawUsage.contains(QStringLiteral("input_tokens"))) {
            usage[QStringLiteral("prompt_tokens")] = rawUsage[QStringLiteral("input_tokens")];
            usage[QStringLiteral("completion_tokens")] = rawUsage[QStringLiteral("output_tokens")];
            int total = rawUsage[QStringLiteral("input_tokens")].toInt()
                      + rawUsage[QStringLiteral("output_tokens")].toInt();
            usage[QStringLiteral("total_tokens")] = total;
            found = true;
        }

        // Check for Gemini usageMetadata format
        if (!found && responseObj.contains(QStringLiteral("usageMetadata"))) {
            QJsonObject meta = responseObj[QStringLiteral("usageMetadata")].toObject();
            usage[QStringLiteral("prompt_tokens")] = meta[QStringLiteral("promptTokenCount")];
            usage[QStringLiteral("completion_tokens")] = meta[QStringLiteral("candidatesTokenCount")];
            usage[QStringLiteral("total_tokens")] = meta[QStringLiteral("totalTokenCount")];
            found = true;
        }

        if (found) {
            responseObj[QStringLiteral("usage")] = usage;
        }
    }

    // Extract assistant message content
    QJsonArray choices = responseObj[QStringLiteral("choices")].toArray();
    if (choices.isEmpty()) {
        emit errorOccurred(AiError::make(UiText::translate("AiClient", "Empty response from API."),
                                         UiErrorKind::EmptyAnswer));
        reply->deleteLater();
        return;
    }

    QJsonObject firstChoice = choices[0].toObject();
    QString finishReason = firstChoice[QStringLiteral("finish_reason")].toString();
    QJsonObject message = firstChoice[QStringLiteral("message")].toObject();
    QString content = message[QStringLiteral("content")].toString();

    // Detect output truncation (model hit max output tokens)
    if (finishReason == QStringLiteral("length")) {
        // Log partial content for debugging (AI-004)
        logApi(QStringLiteral("[TRUNCATED] partial content (%1 chars): %2")
                   .arg(content.size())
                   .arg(content.left(500)));
        if (_hasToolsInRequest) {
            emit errorOccurred(AiError::make(
                UiText::translate("AiClient",
                                  "Response was truncated (output token limit reached). "
                                  "Try a simpler request, reduce the number of tracks/measures, "
                                  "or increase the token limit in Settings."),
                UiErrorKind::Truncated));
        } else {
            emit errorOccurred(AiError::make(
                UiText::translate("AiClient",
                                  "Response was truncated (output token limit reached). "
                                  "This request may be too complex for Simple mode. "
                                  "Switch to Agent mode for large compositions."),
                UiErrorKind::Truncated));
        }
        reply->deleteLater();
        return;
    }

    emit responseReceived(content, responseObj);
    reply->deleteLater();
}

// === Streaming (SSE) support — Simple mode + Agent loop ===

bool AiClient::agentStreamingEnabled() const
{
    return _settings->value(QStringLiteral("AI/streaming_mode"), QStringLiteral("on")).toString()
           != QStringLiteral("off");
}

// === Streaming-fallback helpers ===
//
// Some providers/models advertise SSE but mis-implement it: they answer
// `stream:true` requests with HTTP 4xx/5xx, or worse, return a clean HTTP 200
// with an empty body so we silently end up with no content and no tool calls.
// To stay usable across the long tail of OpenRouter/Anthropic/Gemini/Custom
// models we:
//   1. Save the original request payload at every streaming entry point.
//   2. After the stream finishes, decide whether the result looks broken.
//   3. If so, re-issue the request via the non-streaming code path AND
//      remember `<provider>:<model>` in QSettings so the next call skips
//      streaming entirely (no second user-visible delay).

QString AiClient::streamingBlocklistKey(const QString &provider,
                                         const QString &model) const
{
    QString p = provider.isEmpty() ? QStringLiteral("openai") : provider;
    return QStringLiteral("AI/streaming_blocklist_v2/") + p + QStringLiteral(":") + model;
}

bool AiClient::streamingDisabledForCurrentModel() const
{
    return streamingBlockedForSession(_provider, _model);
}

bool AiClient::streamingDisabledForCurrentModel(bool withTools) const
{
    return streamingBlockedForSession(_provider, _model, withTools);
}

bool AiClient::streamingBlockedForSession(const QString &provider, const QString &model)
{
    if (model.isEmpty()) return false;
    return streamingBlockedForSession(provider, model, false)
        || streamingBlockedForSession(provider, model, true);
}

bool AiClient::streamingBlockedForSession(const QString &provider,
                                          const QString &model,
                                          bool withTools)
{
    if (model.isEmpty()) return false;
    // The plan has no non-streamed transport to fall back to.
    if (isChatGptProvider(provider)) return false;
    const QString key = sessionStreamingBlockKey(provider, model, withTools);
    if (sessionStreamingBlocklist().contains(key)) return true;
    // Honor a transient block only while it is still fresh; an expired one means
    // the rate-limit window has passed, so streaming is allowed to try again.
    const auto it = transientStreamingBlocks().constFind(key);
    return it != transientStreamingBlocks().constEnd()
        && (QDateTime::currentMSecsSinceEpoch() - it.value()) < kTransientStreamBlockMs;
}

void AiClient::clearStreamingBlockForSession(const QString &provider, const QString &model)
{
    if (provider.isEmpty() && model.isEmpty()) {
        sessionStreamingBlocklist().clear();
        transientStreamingBlocks().clear();
        return;
    }
    if (model.isEmpty()) return;
    auto &bl = sessionStreamingBlocklist();
    bl.remove(sessionStreamingBlockKey(provider, model, false));
    bl.remove(sessionStreamingBlockKey(provider, model, true));
    auto &tb = transientStreamingBlocks();
    tb.remove(sessionStreamingBlockKey(provider, model, false));
    tb.remove(sessionStreamingBlockKey(provider, model, true));
}

void AiClient::markStreamingUnsupportedForCurrentModel(const QString &reason)
{
    // Infer the mode from the in-flight request. _hasToolsInRequest is set
    // by the agent-mode senders before issuing the request; the simple-mode
    // senders leave it false. _streamHasTools mirrors it for streaming.
    const bool withTools = _hasToolsInRequest || _streamHasTools;
    markStreamingUnsupported(_provider, _model, withTools, reason);
}

void AiClient::markStreamingUnsupported(const QString &provider,
                                        const QString &model,
                                        const QString &reason)
{
    // Legacy 3-arg overload: fall back to "any mode" by blocking both
    // entries so older callers continue to disable streaming entirely.
    markStreamingUnsupported(provider, model, false, reason);
    markStreamingUnsupported(provider, model, true, reason);
}

void AiClient::markStreamingUnsupported(const QString &provider,
                                        const QString &model,
                                        bool withTools,
                                        const QString &reason,
                                        bool transient)
{
    if (model.isEmpty()) return;
    // Plan requests must stream ("stream": true is required), so the plan is
    // never put on the streaming blocklist.
    if (isChatGptProvider(provider)) return;
    const QString key = sessionStreamingBlockKey(provider, model, withTools);
    if (transient) {
        // Brief throttle/outage: skip streaming for this one request but let it
        // resume once the window passes (don't poison the whole session).
        transientStreamingBlocks()[key] = QDateTime::currentMSecsSinceEpoch();
        logApi(QStringLiteral("[STREAM-FALLBACK] transient stream skip (~%1s) for %2:%3 mode=%4 (%5)")
               .arg(kTransientStreamBlockMs / 1000)
               .arg(provider, model,
                    withTools ? QStringLiteral("agent") : QStringLiteral("simple"),
                    reason));
        return;
    }
    sessionStreamingBlocklist().insert(key);
    logApi(QStringLiteral("[STREAM-FALLBACK] disabling stream for this session for %1:%2 mode=%3 (%4)")
           .arg(provider, model,
                withTools ? QStringLiteral("agent") : QStringLiteral("simple"),
                reason));
}

void AiClient::clearStreamingBlocklist(const QString &provider,
                                        const QString &model)
{
    if (provider.isEmpty() && model.isEmpty()) {
        clearStreamingBlockForSession();

        // Remove persisted legacy entries from builds that stored the
        // streaming fallback blocklist in QSettings.
        _settings->beginGroup(QStringLiteral("AI/streaming_blocklist_v2"));
        const QStringList keys = _settings->childKeys();
        for (const QString &k : keys) _settings->remove(k);
        _settings->endGroup();

        // Also remove legacy v1 entries so users can fully reset the
        // fallback cache after streaming parser fixes or provider changes.
        _settings->beginGroup(QStringLiteral("AI/streaming_blocklist"));
        const QStringList legacyKeys = _settings->childKeys();
        for (const QString &k : legacyKeys) _settings->remove(k);
        _settings->endGroup();
        return;
    }
    clearStreamingBlockForSession(provider, model);

    // Remove persisted legacy entries from builds that stored the streaming
    // fallback blocklist in QSettings.
    _settings->remove(streamingBlocklistKey(provider, model));

    QString p = provider.isEmpty() ? QStringLiteral("openai") : provider;
    _settings->remove(QStringLiteral("AI/streaming_blocklist/") + p + QStringLiteral(":") + model);
}

// === Tool-incapable model flag (Phase 28.2) ===

static QString toolsIncapableKey(const QString &provider, const QString &model)
{
    QString p = provider.isEmpty() ? QStringLiteral("openai") : provider;
    return QStringLiteral("AI/incapable_tools/") + p + QStringLiteral(":") + model;
}

// TOOLS-INCAPABLE-EXPIRY: the flag used to be a plain bool that NOTHING ever
// cleared, so a single observation - including a misclassified or transient
// upstream routing error, e.g. OpenRouter answering "No endpoints found that
// support tool use" while the only tool-capable backend is momentarily down -
// refused that model in Agent mode forever. The value is now the ISO-8601 UTC
// timestamp of the observation and the flag EXPIRES after this many days; the
// next Agent run then re-probes the model (and a real capability gap re-flags
// it immediately). Users can also reset it at once from the MidiPilot gear
// menu, and a successful tools request clears it automatically.
static const int kToolsIncapableExpiryDays = 7;

// True when the Hugging Face model list says that no inference provider of the
// model runs tools. Holds until something else is known: an observation, or
// the user's "Retry tool support for this model".
static bool listedWithoutTools(const QString &provider, const QString &model)
{
    const QJsonObject entry = huggingFaceEntry(provider, model);
    return !entry.isEmpty() && !entry.value(QStringLiteral("supportsTools")).toBool();
}

bool AiClient::toolsIncapableForCurrentModel() const
{
    if (_model.isEmpty()) return false;
    const QVariant stored = _settings->value(toolsIncapableKey(_provider, _model));
    if (!stored.isValid()) return listedWithoutTools(_provider, _model);

    const QDateTime seenAt = QDateTime::fromString(stored.toString(), Qt::ISODate);
    if (!seenAt.isValid()) {
        // Backward compatibility: entries written before the expiry existed
        // hold a bare bool ("true") and carry NO first-sight time, so their
        // age is unknowable. They are treated as ALREADY EXPIRED - a model
        // wrongly flagged by an older build gets one fresh probe right after
        // the update instead of staying refused for another week.
        return false;
    }
    const qint64 ageSecs = seenAt.secsTo(QDateTime::currentDateTimeUtc());
    // qAbs: a timestamp in the future (clock change, settings copied between
    // machines) must not latch the flag forever either.
    return qAbs(ageSecs) < qint64(kToolsIncapableExpiryDays) * 24 * 60 * 60;
}

bool AiClient::toolsRefusalFromModelList() const
{
    // the same order as toolsIncapableForCurrentModel(): a stored value of any
    // kind outranks the list
    if (_model.isEmpty()) return false;
    if (_settings->value(toolsIncapableKey(_provider, _model)).isValid()) return false;
    return listedWithoutTools(_provider, _model);
}

void AiClient::markToolsIncapableForCurrentModel(const QString &reason)
{
    if (_model.isEmpty()) return;
    _settings->setValue(toolsIncapableKey(_provider, _model),
                        QDateTime::currentDateTimeUtc().toString(Qt::ISODate));
    logApi(QStringLiteral("[TOOLS-INCAPABLE] flagging %1:%2 for %3 days (%4)")
           .arg(_provider, _model)
           .arg(kToolsIncapableExpiryDays)
           .arg(reason));
}

void AiClient::clearToolsIncapableFlag(const QString &provider,
                                        const QString &model)
{
    if (provider.isEmpty() && model.isEmpty()) {
        _settings->beginGroup(QStringLiteral("AI/incapable_tools"));
        // remove(QString()) drops the whole group - childKeys() alone would
        // miss vendor-qualified models ("openrouter:meta-llama/llama-3-8b"),
        // whose slash makes QSettings store them in a SUBGROUP.
        _settings->remove(QString());
        _settings->endGroup();
        return;
    }
    if (listedWithoutTools(provider, model)) {
        // No date, so it reads as "not flagged" and outranks the list entry.
        _settings->setValue(toolsIncapableKey(provider, model), QStringLiteral("retry"));
        return;
    }
    _settings->remove(toolsIncapableKey(provider, model));
}

int AiClient::toolsIncapableExpiryDays()
{
    return kToolsIncapableExpiryDays;
}

void AiClient::emitStreamTransferTimeout()
{
    if (_userCancelled) {
        _userCancelled = false;
        return;
    }
    emit errorOccurred(AiError::make(
        UiText::translate("AiClient",
                          "Request timed out - no more data arrived from the server. "
                          "With a local model the answer may simply need longer than the "
                          "current limit; with a remote provider the connection dropped."),
        UiErrorKind::Timeout));
}

// The HTTP status a fallback reason names ("HTTP 503", "Claude HTTP 529") - a
// code string of this file, never a shown text; 0 when it names none.
static int statusInFallbackReason(const QString &reason)
{
    static const QRegularExpression re(QStringLiteral("HTTP (\\d{3})$"));
    const QRegularExpressionMatch m = re.match(reason);
    return m.hasMatch() ? m.captured(1).toInt() : 0;
}

int AiClient::requestTimeoutMs(bool longThinking) const
{
    // TIMEOUT-LOCAL-001: a cloud model answers in seconds, so 3 minutes is a
    // generous ceiling there. A LOCAL model is a different machine class: it
    // runs on the user's own GPU and a 14B routinely needs minutes per turn -
    // and Qwen-style models think at length WITHOUT the provider reporting
    // reasoning=true, so they never qualified for the long timeout.
    //
    // Note WHY it bites: setTransferTimeout is an INACTIVITY timeout. A
    // streaming request never trips it because tokens keep arriving - but a
    // NON-streaming one sends nothing until the whole completion is done, so
    // the entire generation counts as idle. Measured in the field on a local
    // Qwen3-14B: rounds of 91-180 s, and the non-streaming rounds beyond the
    // limit died as "Request timed out" on a perfectly healthy setup.
    //
    // Local providers therefore get the same allowance as reasoning models.
    const bool localProvider = (_provider == QStringLiteral("ollama"));
    const bool listedReasoning = huggingFaceEntry(_provider, _model)
                                     .value(QStringLiteral("supportsReasoning")).toBool();
    return (longThinking || localProvider || listedReasoning) ? 600000 : 180000;
}

bool AiClient::errorIndicatesNoToolSupport(const QString &error)
{
    const QString l = error.toLower();
    // OpenRouter's typical message:
    //   "No endpoints found that support tool use. Try disabling
    //    \"get_editor_state\". To learn more about provider routing, ..."
    // plus generic variants we may see from other gateways.
    return l.contains(QStringLiteral("no endpoints found that support tool"))
        || l.contains(QStringLiteral("does not support tools"))
        || l.contains(QStringLiteral("does not support tool use"))
        || l.contains(QStringLiteral("does not support tool calling"))
        || l.contains(QStringLiteral("function calling is not supported"))
        || l.contains(QStringLiteral("tool use is not supported"))
        || l.contains(QStringLiteral("tools are not supported"));
}

void AiClient::armStreamingRetryAgent(const QJsonArray &messages,
                                       const QJsonArray &tools)
{
    // Never armed for the plan: there is no non-streamed plan request.
    if (isChatGptProvider(_provider)) {
        clearStreamingRetryContext();
        return;
    }
    _streamRetryArmed = true;
    _streamRetrySimpleMode = false;
    _streamRetryMessages = messages;
    _streamRetryTools = tools;
    _streamRetrySystemPrompt.clear();
    _streamRetryHistory = QJsonArray();
    _streamRetryUserMessage = QJsonValue();
    _streamRetryProvider = _provider;
    _streamRetryModel = _model;
    _streamRetryApiBaseUrl = _apiBaseUrl;
    _streamRetryApiKey = apiKey();
}

void AiClient::armStreamingRetrySimple(const QString &systemPrompt,
                                        const QJsonArray &history,
                                        const QJsonValue &userMessage)
{
    if (isChatGptProvider(_provider)) {
        clearStreamingRetryContext();
        return;
    }
    _streamRetryArmed = true;
    _streamRetrySimpleMode = true;
    _streamRetryMessages = QJsonArray();
    _streamRetryTools = QJsonArray();
    _streamRetrySystemPrompt = systemPrompt;
    _streamRetryHistory = history;
    _streamRetryUserMessage = userMessage;
    _streamRetryProvider = _provider;
    _streamRetryModel = _model;
    _streamRetryApiBaseUrl = _apiBaseUrl;
    _streamRetryApiKey = apiKey();
}

void AiClient::clearStreamingRetryContext()
{
    _streamRetryArmed = false;
    _streamRetrySimpleMode = false;
    _streamRetryMessages = QJsonArray();
    _streamRetryTools = QJsonArray();
    _streamRetrySystemPrompt.clear();
    _streamRetryHistory = QJsonArray();
    _streamRetryUserMessage = QJsonValue();
    _streamRetryProvider.clear();
    _streamRetryModel.clear();
    _streamRetryApiBaseUrl.clear();
    _streamRetryApiKey.clear();
}

bool AiClient::shouldFallbackToNonStreaming(int httpStatus,
                                             QNetworkReply::NetworkError netError,
                                             bool gotContent,
                                             bool gotToolCalls) const
{
    if (!_streamRetryArmed) return false;
    // User-cancelled → never retry.
    if (netError == QNetworkReply::OperationCanceledError) return false;
    // Hard network/HTTP failure on a streaming request → retry without stream.
    if (netError != QNetworkReply::NoError) return true;
    if (httpStatus >= 400) return true;
    // Silent failure: HTTP 200 OK but neither content nor tool calls were
    // emitted. That almost always means the SSE schema didn't match what we
    // parse (e.g. a Custom provider that uses a different event shape).
    if (!gotContent && !gotToolCalls) return true;
    return false;
}

bool AiClient::tryStreamingFallback(const QString &reason, bool transient)
{
    if (!_streamRetryArmed) return false;
    // The plan never falls back: a non-streamed request is not allowed for
    // it, and the fallback's Chat Completions route would carry the request
    // to the API-key transport. The context is never armed for the plan, so
    // this is a stream of another provider that failed after the connection
    // was switched to the plan. Callers ignore the return value once they
    // decided to fall back, so the request is ended here with an error -
    // returning without one would leave the UI waiting forever.
    if (isChatGptProvider(_provider) || isChatGptProvider(_streamRetryProvider)) {
        clearStreamingRetryContext();
        emit errorOccurred(AiError::make(
            UiText::translate("AiClient",
                              "Streaming failed (%1) and the AI connection changed to the "
                              "ChatGPT plan meanwhile. Please send the request again.")
                .arg(reason),
            UiErrorKind::Network, statusInFallbackReason(reason)));
        return true;
    }
    // Snapshot + clear context BEFORE re-dispatching: the non-streaming send
    // path may itself fail and we don't want to bounce around forever.
    bool wasSimple = _streamRetrySimpleMode;
    QJsonArray messages = _streamRetryMessages;
    QJsonArray tools = _streamRetryTools;
    QString systemPrompt = _streamRetrySystemPrompt;
    QJsonArray history = _streamRetryHistory;
    QJsonValue userMessage = _streamRetryUserMessage;
    QString retryProvider = _streamRetryProvider;
    QString retryModel = _streamRetryModel;
    QString retryApiBaseUrl = _streamRetryApiBaseUrl;
    const bool keyChanged = apiKey() != _streamRetryApiKey;
    clearStreamingRetryContext();

    markStreamingUnsupported(retryProvider, retryModel, !wasSimple, reason, transient);
    if (keyChanged) {
        // WHY: the retry goes to the endpoint the stream used, but the auth
        // header is built from the current settings. Another provider
        // confirmed in Settings meanwhile would send its key to the old
        // endpoint - end the request instead of re-posting it.
        emit errorOccurred(AiError::make(
            UiText::translate("AiClient",
                              "Streaming failed (%1) and the AI connection settings "
                              "changed meanwhile. Please send the request again.")
                .arg(reason),
            UiErrorKind::Network, statusInFallbackReason(reason)));
        return true;
    }
    emit retrying(UiText::translate("AiClient", "Streaming failed (%1) — retrying without streaming…").arg(reason));

    if (wasSimple) {
        const QString currentProvider = _provider;
        const QString currentModel = _model;
        const QString currentApiBaseUrl = _apiBaseUrl;
        _provider = retryProvider;
        _model = retryModel;
        _apiBaseUrl = retryApiBaseUrl;
        sendRequest(systemPrompt, history, userMessage);
        _provider = currentProvider;
        _model = currentModel;
        _apiBaseUrl = currentApiBaseUrl;
    } else {
        sendMessagesWithRequestSnapshot(messages, tools,
                                        retryProvider, retryModel, retryApiBaseUrl,
                                        false);
    }
    return true;
}

void AiClient::sendStreamingMessages(const QJsonArray &messages, const QJsonArray &tools)
{
    // The ChatGPT plan before the blocklist and every OpenAI route below: it
    // has exactly one transport (the streamed Responses API).
    if (isChatGptProvider(_provider)) {
        sendChatGpt(messages, tools, ChatGptEmit::ResponseReceived, /*liveSignals=*/true);
        return;
    }

    // Auto-blocklist: a previous streaming attempt for this provider/model in
    // Agent Mode failed silently or with HTTP error. Skip the streaming code
    // path so the user doesn't have to wait through it twice. Note: scoped
    // to mode=agent so a Simple-Mode failure does not poison this path.
    const bool withTools = !tools.isEmpty();
    if (streamingDisabledForCurrentModel(withTools)) {
        logApi(QStringLiteral("[STREAM-AGENT-SKIP] blocklisted %1:%2 — using non-streaming send")
               .arg(_provider, _model));
        sendMessages(messages, tools);
        return;
    }

    // "Pro" OpenAI models are Responses-API only AND do not stream - without
    // this early route the first Agent request of every session burned one
    // failed round-trip (chat/completions SSE -> 404 -> fallback toast).
    // Mirrors the Simple-Mode route in sendStreamingRequest; sendMessages
    // reaches /v1/responses via modelRequiresResponsesApi in
    // sendMessagesInternal.
    if (modelRequiresResponsesApi(_provider, _model)) {
        logApi(QStringLiteral("[STREAM-AGENT-SKIP] %1:%2 is Responses-API only - using non-streaming Responses send")
               .arg(_provider, _model));
        sendMessages(messages, tools);
        return;
    }

    // gpt-5* / gpt-6* + tools require the Responses API. We have a dedicated
    // SSE handler for it (sendStreamingMessagesResponses) so the user gets
    // live reasoning + text deltas just like Gemini. The family predicate
    // keeps new versions (gpt-6-astra) off the Chat Completions fallback.
    bool wouldUseResponses = !tools.isEmpty()
        && modelUsesResponsesApiForTools(_provider, _model);
    if (wouldUseResponses) {
        sendStreamingMessagesResponses(messages, tools);
        return;
    }

    // Google's Gemini OpenAI-compat endpoint
    // (generativelanguage.googleapis.com/v1beta/openai/chat/completions)
    // returns HTTP 400 for `stream: true` + `tools` — it streams text fine
    // and it accepts tools fine, but not both together. For Gemini we
    // therefore route the agent loop through Google's *native*
    // streamGenerateContent endpoint instead, which natively supports
    // streaming text + tool calls AND live thought summaries.
    if (!tools.isEmpty() && _provider == QStringLiteral("gemini")) {
        sendStreamingMessagesGemini(messages, tools);
        return;
    }

    if (!isConfigured()) {
        emit errorOccurred(noApiKeyError());
        return;
    }
    if (_currentReply) {
        emit errorOccurred(requestInProgressError());
        return;
    }

    // Claude streams text, thinking and tool calls through its own SSE
    // events on /v1/messages.
    if (isAnthropicProvider(_provider)) {
        armStreamingRetryAgent(messages, tools);
        sendStreamingMessagesAnthropic(messages, tools, /*simpleMode=*/false);
        return;
    }

    _sendGeneration++; // supersedes any pending auto-retry
    _isTestRequest = false;
    _isStreaming = true;
    _streamHasTools = !tools.isEmpty();
    _hasToolsInRequest = _streamHasTools;
    _useResponsesApi = false;
    _streamBuffer.clear();
    _streamContent.clear();
    _streamReasoning.clear();
    _streamToolCalls.clear();

    // Arm the streaming-fallback safety net BEFORE issuing the request so
    // that we can transparently re-issue it via sendMessages() if the SSE
    // stream errors out or returns an empty body.
    armStreamingRetryAgent(messages, tools);

    bool reasoning = isReasoningModel();
    bool geminiThinking = isGeminiThinkingModel();

    QJsonObject body;
    body[QStringLiteral("model")] = _model;
    body[QStringLiteral("messages")] = messages;
    body[QStringLiteral("stream")] = true;

    if (!tools.isEmpty())
        body[QStringLiteral("tools")] = tools;

    QJsonObject streamOpts;
    streamOpts[QStringLiteral("include_usage")] = true;
    body[QStringLiteral("stream_options")] = streamOpts;

    if (reasoning) {
        if (_thinkingEnabled)
            body[QStringLiteral("reasoning_effort")] = reasoningEffortForModel(_model, _reasoningEffort);
        else if (!tools.isEmpty())
            body[QStringLiteral("reasoning_effort")] = QStringLiteral("medium");
        else
            body[QStringLiteral("reasoning_effort")] = QStringLiteral("low");
    } else if (geminiThinking) {
        body[QStringLiteral("reasoning_effort")] = _thinkingEnabled
            ? reasoningEffortForModel(_model, _reasoningEffort) : QStringLiteral("low");
    } else if (_provider == QStringLiteral("ollama")) {
        // Phase 26.2b reasoning lever, mirrored from the non-streaming path
        // (sendMessagesInternal). Streaming is the DEFAULT transport, so without
        // this branch a local thinking model (qwen3.x) reasons unboundedly on
        // every real request and the toggle only worked in Test Connection.
        body[QStringLiteral("temperature")] = 0.3;
        body[QStringLiteral("reasoning_effort")] =
            _thinkingEnabled ? _reasoningEffort : QStringLiteral("low");
    } else {
        body[QStringLiteral("temperature")] = 0.3;
        applyHuggingFaceEffort(body, _provider, _model, _thinkingEnabled, _reasoningEffort);
    }

    applyChatOutputLimit(body);

    QByteArray data = QJsonDocument(body).toJson(QJsonDocument::Compact);

    QString url = _apiBaseUrl + QStringLiteral("/chat/completions");
    QNetworkRequest request{QUrl(url)};
    request.setHeader(QNetworkRequest::ContentTypeHeader, QStringLiteral("application/json"));
    applyAuthHeader(request);
    request.setTransferTimeout(requestTimeoutMs(reasoning || geminiThinking));

    logInstructionProfileState(QStringLiteral("STREAM-AGENT"), _model, messages);
    logAttachmentSummary(QStringLiteral("STREAM-AGENT-REQ"), messages);
    logApi(QStringLiteral("[STREAM-AGENT-REQ] model=%1 tools=%2 body=%3")
        .arg(_model, QString::number(tools.size()), QString::fromUtf8(data.left(2000))));

    _userCancelled = false; // a new request supersedes any earlier Stop
    _currentReply = _manager->post(request, data);
    disconnect(_manager, &QNetworkAccessManager::finished, this, &AiClient::onReplyFinished);
    connect(_currentReply, &QNetworkReply::readyRead, this, &AiClient::onStreamDataAvailable);
    connect(_currentReply, &QNetworkReply::finished, this, [this, sentReply = _currentReply]() {
        if (!_streamBuffer.isEmpty())
            onStreamDataAvailable();
        QNetworkReply *reply = _currentReply;
        // WHY: a slot reached from the last stream events can cancel this
        // request (cancelRequest() takes, disconnects and deletes the reply
        // and restores the stream state) or even start the next one. Then
        // there is nothing left to finish here, and the lines below would
        // dereference null or take over the new request.
        if (!reply || reply != sentReply)
            return;
        _currentReply = nullptr;
        _isStreaming = false;
        connect(_manager, &QNetworkAccessManager::finished, this, &AiClient::onReplyFinished);

        if (reply->error() == QNetworkReply::OperationCanceledError) {
            logApi(QStringLiteral("[STREAM-AGENT-CANCEL]"));
            emitStreamTransferTimeout(); // STREAMSILENT-001
            _streamHasTools = false;
            _streamToolCalls.clear();
            clearStreamingRetryContext();
            reply->deleteLater();
            return;
        }
        if (reply->error() != QNetworkReply::NoError) {
            int statusCode = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
            QString detail = redactForOutput(QString::fromUtf8(reply->readAll().left(500)));
            // Used-up credits or a missing permission fail without the stream
            // as well: no second request, and streaming stays on.
            const AiError huggingFaceError = huggingFaceHttpError(_streamRetryProvider, statusCode);
            if (!huggingFaceError.isEmpty()) {
                _streamHasTools = false;
                _streamToolCalls.clear();
                clearStreamingRetryContext();
                reply->deleteLater();
                emit errorOccurred(huggingFaceError);
                return;
            }
            // Streaming-fallback safety net: try once more without `stream:true`.
            if (shouldFallbackToNonStreaming(statusCode, reply->error(), false, false)) {
                _streamHasTools = false;
                _streamToolCalls.clear();
                reply->deleteLater();
                tryStreamingFallback(QStringLiteral("HTTP %1").arg(statusCode), isTransientHttpStatus(statusCode));
                return;
            }
            const QString qtWords = redactForOutput(reply->errorString());
            emit errorOccurred(AiError::http(
                UiText::translate("AiClient", "Streaming error (HTTP %1): %2 %3")
                    .arg(statusCode).arg(qtWords).arg(detail),
                statusCode, qtWords + QLatin1Char(' ') + detail));
            _streamHasTools = false;
            _streamToolCalls.clear();
            clearStreamingRetryContext();
            reply->deleteLater();
            return;
        }

        // Build synthetic Chat-Completions response for AgentRunner
        QJsonObject responseObj;
        QJsonObject message;
        message[QStringLiteral("role")] = QStringLiteral("assistant");

        QString finishReason = QStringLiteral("stop");
        QJsonArray toolCalls;
        if (!_streamToolCalls.isEmpty()) {
            QList<int> indices = _streamToolCalls.keys();
            std::sort(indices.begin(), indices.end());
            for (int idx : indices) {
                const StreamToolCall &acc = _streamToolCalls[idx];
                if (acc.id.isEmpty() || acc.name.isEmpty()) continue;
                QJsonObject tc;
                tc[QStringLiteral("id")] = acc.id;
                tc[QStringLiteral("type")] = QStringLiteral("function");
                QJsonObject fn;
                fn[QStringLiteral("name")] = acc.name;
                fn[QStringLiteral("arguments")] = acc.arguments;
                tc[QStringLiteral("function")] = fn;
                toolCalls.append(tc);
            }
        }

        if (!toolCalls.isEmpty()) {
            message[QStringLiteral("tool_calls")] = toolCalls;
            finishReason = QStringLiteral("tool_calls");
            message[QStringLiteral("content")] = _streamContent.isEmpty()
                ? QJsonValue(QJsonValue::Null) : QJsonValue(_streamContent);
        } else {
            message[QStringLiteral("content")] = _streamContent;
        }

        if (shouldFallbackToNonStreaming(0, QNetworkReply::NoError,
                                         !_streamContent.isEmpty(),
                                         !toolCalls.isEmpty())) {
            logApi(QStringLiteral("[STREAM-AGENT-EMPTY] no content/tool calls — falling back to non-streaming"));
            _streamHasTools = false;
            _streamToolCalls.clear();
            reply->deleteLater();
            tryStreamingFallback(QStringLiteral("empty stream"));
            return;
        }

        QJsonObject choice;
        choice[QStringLiteral("message")] = message;
        choice[QStringLiteral("finish_reason")] = finishReason;
        QJsonArray choices;
        choices.append(choice);
        responseObj[QStringLiteral("choices")] = choices;

        if (!_streamReasoning.isEmpty()) {
            logApi(QStringLiteral("[STREAM-AGENT-REASONING] %1 chars: %2")
                .arg(_streamReasoning.size())
                .arg(_streamReasoning));
        }
        for (const QJsonValue &tcVal : toolCalls) {
            QJsonObject tc = tcVal.toObject();
            QJsonObject fn = tc.value(QStringLiteral("function")).toObject();
            logApi(QStringLiteral("[STREAM-AGENT-TOOLCALL] id=%1 name=%2 args=%3")
                .arg(tc.value(QStringLiteral("id")).toString(),
                     fn.value(QStringLiteral("name")).toString(),
                     fn.value(QStringLiteral("arguments")).toString()));
        }
        logApi(QStringLiteral("[STREAM-AGENT-DONE] chars=%1 toolCalls=%2")
            .arg(_streamContent.size()).arg(toolCalls.size()));

        clearStreamingRetryContext();

        // WHY: responseReceived is a direct connection into AgentRunner, which
        // may start the next turn's request synchronously from inside this
        // emit. Reset the per-request stream state BEFORE emitting, or these
        // lines would clobber the already in-flight follow-up request (they
        // would switch its tool-call parsing off). _streamContent is copied
        // out for the same reason: the nested send clears the member.
        const QString finalContent = _streamContent;
        _streamHasTools = false;
        _streamToolCalls.clear();
        emit responseReceived(finalContent, responseObj);

        reply->deleteLater();
    });
}

void AiClient::sendStreamingRequest(const QString &systemPrompt,
                                     const QJsonArray &conversationHistory,
                                     const QJsonValue &userMessage)
{
    if (isChatGptProvider(_provider)) {
        // The leading system message becomes the request's "instructions".
        QJsonArray messages;
        messages.append(QJsonObject{{QStringLiteral("role"), QStringLiteral("system")},
                                    {QStringLiteral("content"), systemPrompt}});
        for (const QJsonValue &msg : conversationHistory)
            messages.append(msg);
        messages.append(QJsonObject{{QStringLiteral("role"), QStringLiteral("user")},
                                    {QStringLiteral("content"), userMessage}});
        sendChatGpt(messages, QJsonArray(), ChatGptEmit::StreamFinished, /*liveSignals=*/true);
        return;
    }

    if (!isConfigured()) {
        emit errorOccurred(noApiKeyError());
        return;
    }
    if (_currentReply) {
        emit errorOccurred(requestInProgressError());
        return;
    }

    // Auto-blocklist: skip the streaming round trip if a previous attempt
    // for this provider/model in Simple Mode failed silently or with HTTP
    // error. Scoped to mode=simple so an Agent-Mode failure does not
    // poison this path.
    if (streamingDisabledForCurrentModel(/*withTools=*/false)) {
        logApi(QStringLiteral("[STREAM-SKIP] blocklisted %1:%2 — using non-streaming send")
               .arg(_provider, _model));
        sendRequest(systemPrompt, conversationHistory, userMessage);
        return;
    }

    // "Pro" OpenAI models are Responses-API only - /v1/chat/completions (which
    // this streaming path uses) returns 404 for them. Route through the
    // non-streaming Responses path instead (sendRequest -> sendMessagesInternal
    // sets _useResponsesApi for these models), so Simple Mode works too.
    if (modelRequiresResponsesApi(_provider, _model)) {
        logApi(QStringLiteral("[STREAM-SKIP] %1:%2 is Responses-API only - using non-streaming Responses send")
               .arg(_provider, _model));
        sendRequest(systemPrompt, conversationHistory, userMessage);
        return;
    }

    if (isAnthropicProvider(_provider)) {
        armStreamingRetrySimple(systemPrompt, conversationHistory, userMessage);
        QJsonArray messages;
        messages.append(QJsonObject{{QStringLiteral("role"), QStringLiteral("system")},
                                    {QStringLiteral("content"), systemPrompt}});
        for (const QJsonValue &msg : conversationHistory)
            messages.append(msg);
        messages.append(QJsonObject{{QStringLiteral("role"), QStringLiteral("user")},
                                    {QStringLiteral("content"), userMessage}});
        sendStreamingMessagesAnthropic(messages, QJsonArray(), /*simpleMode=*/true);
        return;
    }

    _sendGeneration++; // supersedes any pending auto-retry
    _isTestRequest = false;
    _isStreaming = true;
    _streamHasTools = false;
    _streamBuffer.clear();
    _streamContent.clear();
    _streamReasoning.clear();
    _streamToolCalls.clear();
    _hasToolsInRequest = false;
    _useResponsesApi = false;

    // Arm the streaming-fallback safety net so a broken stream falls back to
    // the non-streaming sendRequest() path automatically.
    armStreamingRetrySimple(systemPrompt, conversationHistory, userMessage);

    bool reasoning = isReasoningModel();
    bool geminiThinking = isGeminiThinkingModel();

    // Build messages array
    QJsonArray messages;
    QJsonObject systemMsg;
    systemMsg[QStringLiteral("role")] = (reasoning && _provider != QStringLiteral("gemini"))
        ? QStringLiteral("developer")
        : QStringLiteral("system");
    systemMsg[QStringLiteral("content")] = systemPrompt;
    messages.append(systemMsg);
    for (const QJsonValue &msg : conversationHistory)
        messages.append(msg);
    QJsonObject userMsg;
    userMsg[QStringLiteral("role")] = QStringLiteral("user");
    userMsg[QStringLiteral("content")] = userMessage;
    messages.append(userMsg);

    QJsonObject body;
    body[QStringLiteral("model")] = _model;
    body[QStringLiteral("messages")] = messages;
    body[QStringLiteral("stream")] = true;

    // Request usage in the final streaming chunk (OpenAI)
    QJsonObject streamOpts;
    streamOpts[QStringLiteral("include_usage")] = true;
    body[QStringLiteral("stream_options")] = streamOpts;

    if (reasoning) {
        body[QStringLiteral("reasoning_effort")] = _thinkingEnabled
            ? reasoningEffortForModel(_model, _reasoningEffort) : QStringLiteral("low");
    } else if (geminiThinking) {
        body[QStringLiteral("reasoning_effort")] = _thinkingEnabled
            ? reasoningEffortForModel(_model, _reasoningEffort) : QStringLiteral("low");
    } else if (_provider == QStringLiteral("ollama")) {
        // Phase 26.2b reasoning lever, mirrored from the non-streaming path;
        // streaming is the default transport (see the agent streaming builder).
        body[QStringLiteral("temperature")] = 0.3;
        body[QStringLiteral("reasoning_effort")] = _thinkingEnabled ? _reasoningEffort : QStringLiteral("low");
    } else {
        body[QStringLiteral("temperature")] = 0.3;
        applyHuggingFaceEffort(body, _provider, _model, _thinkingEnabled, _reasoningEffort);
    }

    applyChatOutputLimit(body);

    QByteArray data = QJsonDocument(body).toJson(QJsonDocument::Compact);

    QString url = _apiBaseUrl + QStringLiteral("/chat/completions");
    QNetworkRequest request{QUrl(url)};
    request.setHeader(QNetworkRequest::ContentTypeHeader, QStringLiteral("application/json"));
    applyAuthHeader(request);
    request.setTransferTimeout(requestTimeoutMs(reasoning || geminiThinking));

    logAttachmentSummary(QStringLiteral("STREAM-REQ"), messages);
    logApi(QStringLiteral("[STREAM-REQ] model=%1 body=%2").arg(_model, QString::fromUtf8(data.left(2000))));

    _userCancelled = false; // a new request supersedes any earlier Stop
    _currentReply = _manager->post(request, data);
    // Don't use finished signal for streaming — use readyRead instead
    disconnect(_manager, &QNetworkAccessManager::finished, this, &AiClient::onReplyFinished);
    connect(_currentReply, &QNetworkReply::readyRead, this, &AiClient::onStreamDataAvailable);
    connect(_currentReply, &QNetworkReply::finished, this, [this, sentReply = _currentReply]() {
        // Process any remaining buffer
        if (!_streamBuffer.isEmpty()) {
            onStreamDataAvailable();
        }
        QNetworkReply *reply = _currentReply;
        // WHY: a slot reached from the last stream events can cancel this
        // request (cancelRequest() takes, disconnects and deletes the reply
        // and restores the stream state) or even start the next one. Then
        // there is nothing left to finish here, and the lines below would
        // dereference null or take over the new request.
        if (!reply || reply != sentReply)
            return;
        _currentReply = nullptr;
        _isStreaming = false;

        // Re-connect the normal finished handler
        connect(_manager, &QNetworkAccessManager::finished, this, &AiClient::onReplyFinished);

        if (reply->error() == QNetworkReply::OperationCanceledError) {
            logApi(QStringLiteral("[STREAM-CANCEL]"));
            emitStreamTransferTimeout(); // STREAMSILENT-001
            clearStreamingRetryContext();
            reply->deleteLater();
            return;
        }

        if (reply->error() != QNetworkReply::NoError) {
            int statusCode = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
            // See the agent stream: no second request for these two.
            const AiError huggingFaceError = huggingFaceHttpError(_streamRetryProvider, statusCode);
            if (!huggingFaceError.isEmpty()) {
                clearStreamingRetryContext();
                reply->deleteLater();
                emit errorOccurred(huggingFaceError);
                return;
            }
            if (shouldFallbackToNonStreaming(statusCode, reply->error(), false, false)) {
                reply->deleteLater();
                tryStreamingFallback(QStringLiteral("HTTP %1").arg(statusCode), isTransientHttpStatus(statusCode));
                return;
            }
            const QString qtWords = redactForOutput(reply->errorString());
            emit errorOccurred(AiError::http(
                UiText::translate("AiClient", "Streaming error (HTTP %1): %2").arg(statusCode).arg(qtWords),
                statusCode, qtWords));
            clearStreamingRetryContext();
            reply->deleteLater();
            return;
        }

        // Build a synthetic response object for token tracking
        QJsonObject responseObj;
        QJsonObject choice;
        QJsonObject message;
        message[QStringLiteral("role")] = QStringLiteral("assistant");
        message[QStringLiteral("content")] = _streamContent;

        // Reassemble tool_calls from the per-index accumulators (agent path)
        QString finishReason = QStringLiteral("stop");
        if (_streamHasTools && !_streamToolCalls.isEmpty()) {
            // Stable order by index
            QList<int> indices = _streamToolCalls.keys();
            std::sort(indices.begin(), indices.end());
            QJsonArray toolCalls;
            for (int idx : indices) {
                const StreamToolCall &acc = _streamToolCalls[idx];
                if (acc.id.isEmpty() || acc.name.isEmpty()) continue;
                QJsonObject tc;
                tc[QStringLiteral("id")] = acc.id;
                tc[QStringLiteral("type")] = QStringLiteral("function");
                QJsonObject fn;
                fn[QStringLiteral("name")] = acc.name;
                fn[QStringLiteral("arguments")] = acc.arguments;
                tc[QStringLiteral("function")] = fn;
                toolCalls.append(tc);
            }
            if (!toolCalls.isEmpty()) {
                message[QStringLiteral("tool_calls")] = toolCalls;
                finishReason = QStringLiteral("tool_calls");
                if (_streamContent.isEmpty())
                    message[QStringLiteral("content")] = QJsonValue(QJsonValue::Null);
            }
        }

        choice[QStringLiteral("message")] = message;
        choice[QStringLiteral("finish_reason")] = finishReason;
        QJsonArray choices;
        choices.append(choice);
        responseObj[QStringLiteral("choices")] = choices;

        // Usage was captured from the final SSE chunk if available
        if (!_streamReasoning.isEmpty()) {
            logApi(QStringLiteral("[STREAM-REASONING] %1 chars: %2")
                .arg(_streamReasoning.size())
                .arg(_streamReasoning));
        }
        logApi(QStringLiteral("[STREAM-DONE] chars=%1").arg(_streamContent.size()));

        if (_streamHasTools) {
            // Agent-loop path — feed reconstructed message into the normal
            // responseReceived handler so AgentRunner stays unchanged.
            QString textOnly = _streamContent;
            clearStreamingRetryContext();
            emit responseReceived(textOnly, responseObj);
            // Reset for next request
            _streamHasTools = false;
            _streamToolCalls.clear();
        } else {
            // Silent-empty stream on the simple-mode path → fall back to
            // a non-streaming sendRequest so the user actually gets an answer.
            if (_streamContent.isEmpty()
                && shouldFallbackToNonStreaming(0, QNetworkReply::NoError, false, false)) {
                reply->deleteLater();
                tryStreamingFallback(QStringLiteral("empty SSE response"));
                return;
            }
            clearStreamingRetryContext();
            emit streamFinished(_streamContent, responseObj);
        }
        reply->deleteLater();
    });
}

void AiClient::onStreamDataAvailable()
{
    if (!_currentReply) return;

    _streamBuffer += _currentReply->readAll();

    // Process complete SSE events (separated by a blank line).
    // WHY: be tolerant of \r\n vs \n like onResponsesStreamDataAvailable().
    // An endpoint that terminates SSE lines with CRLF never produces a bare
    // \n\n, so an LF-only split found no event and the whole response was
    // discarded as an "empty stream".
    while (true) {
        int idx = _streamBuffer.indexOf("\n\n");
        int sep = 2;
        int crIdx = _streamBuffer.indexOf("\r\n\r\n");
        if (crIdx >= 0 && (idx < 0 || crIdx < idx)) {
            idx = crIdx;
            sep = 4;
        }
        if (idx < 0) break;

        QByteArray chunk = _streamBuffer.left(idx);
        _streamBuffer.remove(0, idx + sep);

        // Parse SSE lines — may have multiple "data:" lines per event
        for (const QByteArray &line : chunk.split('\n')) {
            QByteArray trimmed = line.trimmed();
            // The space after "data:" is optional in the SSE grammar.
            if (!trimmed.startsWith("data:")) continue;

            QByteArray payload = trimmed.mid(5).trimmed();
            if (payload == "[DONE]") {
                // Stream complete — finished handler will fire
                continue;
            }

            QJsonDocument doc = QJsonDocument::fromJson(payload);
            if (!doc.isObject()) continue;

            QJsonObject obj = doc.object();

            // Universal thought extraction — handles `delta.reasoning_content`
            // (DeepSeek / Qwen / OpenAI o-series via Chat Completions),
            // `delta.reasoning` (OpenRouter / Gemini OpenAI-compat), and any
            // other shape the helper recognises. Each chunk emits its own
            // delta so the UI can stream the thought live.
            {
                QString rdelta = extractReasoningFromJson(obj);
                if (!rdelta.isEmpty()) {
                    _streamReasoning += rdelta;
                    emit streamReasoningDelta(rdelta);
                }
            }

            // Extract content delta
            QJsonArray choices = obj[QStringLiteral("choices")].toArray();
            if (!choices.isEmpty()) {
                QJsonObject delta = choices[0].toObject()[QStringLiteral("delta")].toObject();
                QString text = delta[QStringLiteral("content")].toString();
                if (!text.isEmpty()) {
                    _streamContent += text;
                    emit streamDelta(text);
                    if (_streamHasTools)
                        emit streamAssistantTextDelta(text);
                }

                // Extract tool_calls deltas (agent-loop streaming path)
                if (_streamHasTools && delta.contains(QStringLiteral("tool_calls"))) {
                    for (const QJsonValue &tcVal : delta[QStringLiteral("tool_calls")].toArray()) {
                        QJsonObject tc = tcVal.toObject();
                        // index identifies the call across deltas. The first
                        // chunk for an index carries id + function.name;
                        // subsequent chunks only carry function.arguments
                        // fragments.
                        const QString incomingId = tc[QStringLiteral("id")].toString();
                        QJsonObject fn = tc[QStringLiteral("function")].toObject();
                        const QString incomingName = fn[QStringLiteral("name")].toString();

                        int slot = tc[QStringLiteral("index")].toInt(0);
                        // WHY: some providers (Ollama OpenAI-compat, see
                        // ollama#15457) report index 0 for EVERY call, which
                        // merged parallel calls into one slot with
                        // concatenated, unparseable arguments. Follow the
                        // split chain for this wire index, then move to a
                        // fresh slot as soon as the delta contradicts the
                        // current one (different id, or a different function
                        // name after arguments already arrived).
                        while (_streamToolCalls.contains(slot)
                               && _streamToolCalls[slot].nextSlot >= 0)
                            slot = _streamToolCalls[slot].nextSlot;
                        if (_streamToolCalls.contains(slot)) {
                            const StreamToolCall &cur = _streamToolCalls[slot];
                            const bool isNewCall =
                                (!incomingId.isEmpty() && !cur.id.isEmpty()
                                 && incomingId != cur.id)
                                || (!incomingName.isEmpty() && !cur.name.isEmpty()
                                    && incomingName != cur.name
                                    && !cur.arguments.isEmpty());
                            if (isNewCall) {
                                int freeSlot = 0;
                                for (auto it = _streamToolCalls.constBegin();
                                     it != _streamToolCalls.constEnd(); ++it)
                                    freeSlot = qMax(freeSlot, it.key() + 1);
                                _streamToolCalls[slot].nextSlot = freeSlot;
                                slot = freeSlot;
                            }
                        }

                        StreamToolCall &acc = _streamToolCalls[slot];
                        if (!incomingId.isEmpty()) acc.id = incomingId;
                        if (!incomingName.isEmpty()) acc.name = incomingName;
                        if (!acc.started && !acc.id.isEmpty() && !acc.name.isEmpty()) {
                            acc.started = true;
                            emit streamToolCallStarted(acc.id, acc.name);
                        }
                        if (fn.contains(QStringLiteral("arguments"))) {
                            QString frag = fn[QStringLiteral("arguments")].toString();
                            if (!frag.isEmpty()) {
                                acc.arguments += frag;
                                if (acc.started)
                                    emit streamToolCallArgsDelta(acc.id, frag);
                            }
                        }
                    }
                }

                // finish_reason on the choice signals end-of-call for tool_calls
                QString finish = choices[0].toObject()[QStringLiteral("finish_reason")].toString();
                if (_streamHasTools && finish == QStringLiteral("tool_calls")) {
                    for (auto it = _streamToolCalls.begin(); it != _streamToolCalls.end(); ++it) {
                        if (it.value().started)
                            emit streamToolCallArgsDone(it.value().id);
                    }
                }
            }

            // Capture usage from the final chunk (OpenAI sends it with stream_options)
            if (obj.contains(QStringLiteral("usage"))) {
                const QJsonObject usage = obj[QStringLiteral("usage")].toObject();
                if (!usage.isEmpty()) {
                    // Store usage in _streamBuffer-adjacent member isn't practical,
                    // so we re-parse in the finished handler. Just log it.
                    logApi(QStringLiteral("[STREAM-USAGE] %1")
                        .arg(QString::fromUtf8(QJsonDocument(usage).toJson(QJsonDocument::Compact))));
                }
            }
        }
    }
}

// === Native Gemini streaming (streamGenerateContent?alt=sse) ============
//
// Google's OpenAI-compat endpoint rejects `stream: true` + `tools` in the
// same request, so when the user is on the Gemini provider AND we're in
// the agent loop (= tools present), we POST to the native endpoint
// instead. We additionally enable `thinkingConfig.includeThoughts: true`
// so we can emit live reasoning deltas via `streamReasoningDelta`.
//
// Once the stream finishes we synthesize a Chat-Completions-shaped
// response object so AgentRunner::onApiResponse stays unchanged.

namespace {

// Convert OpenAI Chat-Completions message array → Gemini contents array
// + systemInstruction. Returns the assembled body fragment.
//
// Mappings:
//   role=system    → systemInstruction.parts[].text
//   role=user      → contents[{role:"user",  parts:[{text}]}]
//   role=assistant → contents[{role:"model", parts:[{text} or {functionCall}]}]
//   role=tool      → contents[{role:"user",  parts:[{functionResponse}]}]
//
// We need to map tool_call_id → name to fill `functionResponse.name`,
// since Gemini wants the function name there (OpenAI uses an opaque id).
void buildGeminiContents(const QJsonArray &messages,
                         QJsonArray &outContents,
                         QJsonObject &outSystemInstruction)
{
    QHash<QString, QString> callIdToName;
    bool hasSystem = false;
    QString systemText;

    for (const QJsonValue &mv : messages) {
        QJsonObject m = mv.toObject();
        QString role = m.value(QStringLiteral("role")).toString();

        if (role == QStringLiteral("system")) {
            if (hasSystem)
                systemText += QStringLiteral("\n\n");
            systemText += m.value(QStringLiteral("content")).toString();
            hasSystem = true;
            continue;
        }

        if (role == QStringLiteral("assistant")) {
            QJsonArray parts;
            QString content = m.value(QStringLiteral("content")).toString();
            if (!content.isEmpty()) {
                QJsonObject p;
                p[QStringLiteral("text")] = content;
                parts.append(p);
            }
            if (m.contains(QStringLiteral("tool_calls"))) {
                for (const QJsonValue &tcv : m.value(QStringLiteral("tool_calls")).toArray()) {
                    QJsonObject tc = tcv.toObject();
                    QJsonObject fn = tc.value(QStringLiteral("function")).toObject();
                    QString name = fn.value(QStringLiteral("name")).toString();
                    QString argsStr = fn.value(QStringLiteral("arguments")).toString();
                    QString id = tc.value(QStringLiteral("id")).toString();
                    if (!id.isEmpty() && !name.isEmpty())
                        callIdToName.insert(id, name);
                    QJsonObject argsObj;
                    if (!argsStr.isEmpty()) {
                        QJsonDocument d = QJsonDocument::fromJson(argsStr.toUtf8());
                        if (d.isObject())
                            argsObj = d.object();
                    }
                    QJsonObject fc;
                    fc[QStringLiteral("name")] = name;
                    fc[QStringLiteral("args")] = argsObj;
                    QJsonObject p;
                    p[QStringLiteral("functionCall")] = fc;
                    // Gemini 3.x requires the thoughtSignature from the
                    // original streaming response to be echoed back on the
                    // `functionCall` part of the follow-up turn. Stored by
                    // onGeminiStreamDataAvailable() on the synthetic
                    // tool_call under `_gemini_thought_signature`.
                    QString sig = tc.value(
                        QStringLiteral("_gemini_thought_signature")).toString();
                    if (!sig.isEmpty())
                        p[QStringLiteral("thoughtSignature")] = sig;
                    parts.append(p);
                }
            }
            if (parts.isEmpty())
                continue;
            QJsonObject c;
            c[QStringLiteral("role")] = QStringLiteral("model");
            c[QStringLiteral("parts")] = parts;
            outContents.append(c);
            continue;
        }

        if (role == QStringLiteral("tool")) {
            QString id = m.value(QStringLiteral("tool_call_id")).toString();
            QString name = callIdToName.value(id);
            QString resultStr = m.value(QStringLiteral("content")).toString();
            QJsonObject responseObj;
            // Gemini wants the response field to be an object. Tool results
            // in MidiEditor are JSON strings; if it parses as object/array
            // wrap accordingly, otherwise stash it under "result".
            QJsonDocument d = QJsonDocument::fromJson(resultStr.toUtf8());
            if (d.isObject()) {
                responseObj = d.object();
            } else if (d.isArray()) {
                responseObj[QStringLiteral("result")] = d.array();
            } else {
                responseObj[QStringLiteral("result")] = resultStr;
            }
            QJsonObject fr;
            fr[QStringLiteral("name")] = name.isEmpty() ? QStringLiteral("unknown") : name;
            fr[QStringLiteral("response")] = responseObj;
            QJsonObject p;
            p[QStringLiteral("functionResponse")] = fr;
            QJsonObject c;
            c[QStringLiteral("role")] = QStringLiteral("user");
            c[QStringLiteral("parts")] = QJsonArray{ p };
            outContents.append(c);
            continue;
        }

        // role == "user" (default)
        const QJsonValue userContent = m.value(QStringLiteral("content"));
        QJsonArray userParts;
        if (userContent.isArray()) {
            // Phase 52: attachments become inline_data parts.
            userParts = ChatAttachments::toGeminiParts(userContent);
        }
        if (userParts.isEmpty()) {
            QJsonObject p;
            p[QStringLiteral("text")] = userContent.isArray()
                ? ChatAttachments::plainText(userContent) : userContent.toString();
            userParts.append(p);
        }
        QJsonObject c;
        c[QStringLiteral("role")] = QStringLiteral("user");
        c[QStringLiteral("parts")] = userParts;
        outContents.append(c);
    }

    // Gemini requires strictly alternating user/model turns. If the upstream
    // conversation contains consecutive same-role entries (e.g. user retried
    // after an empty assistant response, leaving two user turns in a row),
    // merge their parts into a single turn so the request is valid.
    QJsonArray coalesced;
    for (const QJsonValue &cv : outContents) {
        QJsonObject c = cv.toObject();
        if (!coalesced.isEmpty()) {
            QJsonObject prev = coalesced.last().toObject();
            if (prev.value(QStringLiteral("role")).toString()
                == c.value(QStringLiteral("role")).toString()) {
                QJsonArray prevParts = prev.value(QStringLiteral("parts")).toArray();
                for (const QJsonValue &pv : c.value(QStringLiteral("parts")).toArray())
                    prevParts.append(pv);
                prev[QStringLiteral("parts")] = prevParts;
                coalesced.replace(coalesced.size() - 1, prev);
                continue;
            }
        }
        coalesced.append(c);
    }
    outContents = coalesced;

    if (hasSystem) {
        QJsonObject p;
        p[QStringLiteral("text")] = systemText;
        outSystemInstruction[QStringLiteral("parts")] = QJsonArray{ p };
    }
}

// Recursively strip JSON-Schema fields that Gemini's `functionDeclarations`
// validator rejects (chiefly `additionalProperties`, `$schema`, `$id`,
// `$ref`, `definitions`). MidiEditor's tool schemas use these for OpenAI's
// strict-mode — Gemini only accepts the OpenAPI 3.0 schema subset.
void sanitizeSchemaForGemini(QJsonObject &schema)
{
    static const QStringList unsupported = {
        QStringLiteral("additionalProperties"),
        QStringLiteral("$schema"),
        QStringLiteral("$id"),
        QStringLiteral("$ref"),
        QStringLiteral("definitions"),
        QStringLiteral("strict"),
    };
    for (const QString &k : unsupported)
        schema.remove(k);

    // Gemini accepts `enum` only on string-typed schemas. OpenAI tolerates
    // numeric enums; Gemini rejects them with HTTP 400 "TYPE_STRING".
    // For non-string fields with a numeric enum we drop the enum (the
    // description usually already lists the allowed values).
    if (schema.contains(QStringLiteral("enum"))) {
        const QString t = schema.value(QStringLiteral("type")).toString();
        if (!t.isEmpty() && t != QStringLiteral("string")) {
            schema.remove(QStringLiteral("enum"));
        }
    }

    if (schema.contains(QStringLiteral("properties"))) {
        QJsonObject props = schema.value(QStringLiteral("properties")).toObject();
        for (const QString &propKey : props.keys()) {
            QJsonObject prop = props.value(propKey).toObject();
            sanitizeSchemaForGemini(prop);
            props[propKey] = prop;
        }
        schema[QStringLiteral("properties")] = props;
    }
    if (schema.contains(QStringLiteral("items"))) {
        QJsonValue items = schema.value(QStringLiteral("items"));
        if (items.isObject()) {
            QJsonObject inner = items.toObject();
            sanitizeSchemaForGemini(inner);
            schema[QStringLiteral("items")] = inner;
        }
    }
    // anyOf / oneOf / allOf children
    for (const QString &combiner : {QStringLiteral("anyOf"),
                                     QStringLiteral("oneOf"),
                                     QStringLiteral("allOf")}) {
        if (schema.contains(combiner)) {
            QJsonArray arr = schema.value(combiner).toArray();
            for (int i = 0; i < arr.size(); ++i) {
                QJsonObject child = arr[i].toObject();
                sanitizeSchemaForGemini(child);
                arr[i] = child;
            }
            schema[combiner] = arr;
        }
    }
}

// Convert OpenAI Chat-Completions tools → Gemini tools[0].functionDeclarations.
QJsonArray buildGeminiTools(const QJsonArray &tools)
{
    QJsonArray decls;
    for (const QJsonValue &tv : tools) {
        QJsonObject fn = tv.toObject().value(QStringLiteral("function")).toObject();
        if (fn.isEmpty()) continue;
        QJsonObject decl;
        decl[QStringLiteral("name")] = fn.value(QStringLiteral("name"));
        decl[QStringLiteral("description")] = fn.value(QStringLiteral("description"));
        if (fn.contains(QStringLiteral("parameters"))) {
            QJsonObject params = fn.value(QStringLiteral("parameters")).toObject();
            sanitizeSchemaForGemini(params);
            decl[QStringLiteral("parameters")] = params;
        }
        decls.append(decl);
    }
    QJsonObject toolGroup;
    toolGroup[QStringLiteral("functionDeclarations")] = decls;
    return QJsonArray{ toolGroup };
}

// Map our reasoning_effort string → Gemini thinkingBudget.
// -1 = auto/dynamic (Gemini picks), 0 = off, otherwise a token budget.
int geminiThinkingBudget(const QString &effort, bool thinkingEnabled)
{
    if (!thinkingEnabled) return 0;
    if (effort == QStringLiteral("low"))    return 2048;
    if (effort == QStringLiteral("medium")) return 8192;
    if (effort == QStringLiteral("high"))   return 24576;
    return -1; // auto
}

} // namespace

void AiClient::geminiContentsFromMessages(const QJsonArray &messages,
                                          QJsonArray &outContents,
                                          QJsonObject &outSystemInstruction)
{
    buildGeminiContents(messages, outContents, outSystemInstruction);
}

// =============================================================================
// OpenAI /v1/responses streaming
// =============================================================================
//
// The Responses API uses typed SSE events instead of Chat Completions' single
// `data: {choices:[{delta:...}]}` shape. Each event has:
//   event: <type>
//   data:  <json>
//   <blank line>
//
// Event types we care about:
//   * response.output_text.delta              — assistant text chunk
//   * response.reasoning_summary_text.delta   — thought summary chunk (LIVE)
//   * response.function_call_arguments.delta  — tool args fragment
//   * response.output_item.added              — new output item (gives item id)
//   * response.output_item.done               — item finished (full call/text)
//   * response.completed                      — final event with usage + full
//                                               response object
//   * response.failed / error                 — error
//
// We forward thought/text deltas to the UI live and accumulate function calls
// in `_responsesStreamItems`, then build a synthetic Chat-Completions response
// at the end so AgentRunner is unchanged.
void AiClient::sendStreamingMessagesResponses(const QJsonArray &messages,
                                              const QJsonArray &tools)
{
    if (!isConfigured()) {
        emit errorOccurred(noApiKeyError());
        return;
    }
    if (_currentReply) {
        emit errorOccurred(requestInProgressError());
        return;
    }

    _sendGeneration++; // supersedes any pending auto-retry
    _isTestRequest = false;
    _isStreaming = true;
    _useResponsesApi = true;
    _streamHasTools = !tools.isEmpty();
    _hasToolsInRequest = _streamHasTools;
    _streamBuffer.clear();
    _streamContent.clear();
    _streamReasoning.clear();
    _streamToolCalls.clear();
    _responsesStreamItems.clear();
    _responsesStreamUsage = QJsonObject();

    // Arm the streaming-fallback safety net for the Responses path too.
    armStreamingRetryAgent(messages, tools);

    // Build the Responses-API body (same as sendMessages, but stream:true).
    QJsonObject body;
    body[QStringLiteral("model")] = _model;
    body[QStringLiteral("stream")] = true;

    QJsonArray input;
    for (const QJsonValue &msgVal : messages) {
        QJsonObject m = msgVal.toObject();
        QString role = m[QStringLiteral("role")].toString();
        if (role == QStringLiteral("system")) {
            QJsonObject item;
            item[QStringLiteral("role")] = QStringLiteral("developer");
            item[QStringLiteral("content")] = m[QStringLiteral("content")];
            input.append(item);
        } else if (role == QStringLiteral("assistant")) {
            if (m.contains(QStringLiteral("tool_calls"))) {
                for (const QJsonValue &tcVal : m[QStringLiteral("tool_calls")].toArray()) {
                    QJsonObject tc = tcVal.toObject();
                    QJsonObject fn = tc[QStringLiteral("function")].toObject();
                    QJsonObject item;
                    item[QStringLiteral("type")] = QStringLiteral("function_call");
                    item[QStringLiteral("call_id")] = tc[QStringLiteral("id")];
                    item[QStringLiteral("name")] = fn[QStringLiteral("name")];
                    item[QStringLiteral("arguments")] = fn[QStringLiteral("arguments")];
                    input.append(item);
                }
            } else {
                input.append(m);
            }
        } else if (role == QStringLiteral("tool")) {
            QJsonObject item;
            item[QStringLiteral("type")] = QStringLiteral("function_call_output");
            item[QStringLiteral("call_id")] = m[QStringLiteral("tool_call_id")];
            item[QStringLiteral("output")] = m[QStringLiteral("content")];
            input.append(item);
        } else {
            // Phase 52: attachment parts in Responses form (see sendMessages).
            if (m.value(QStringLiteral("content")).isArray())
                m[QStringLiteral("content")] =
                    ChatAttachments::toResponsesContent(m.value(QStringLiteral("content")));
            input.append(m);
        }
    }
    body[QStringLiteral("input")] = input;

    QJsonArray responsesTools;
    for (const QJsonValue &toolVal : tools) {
        QJsonObject fn = toolVal.toObject()[QStringLiteral("function")].toObject();
        QJsonObject item;
        item[QStringLiteral("type")] = QStringLiteral("function");
        item[QStringLiteral("name")] = fn[QStringLiteral("name")];
        item[QStringLiteral("description")] = fn[QStringLiteral("description")];
        item[QStringLiteral("parameters")] = fn[QStringLiteral("parameters")];
        if (fn.contains(QStringLiteral("strict")))
            item[QStringLiteral("strict")] = fn[QStringLiteral("strict")];
        responsesTools.append(item);
    }
    body[QStringLiteral("tools")] = responsesTools;

    // WHY: streaming is the default transport for gpt-5.5 agent runs, so the
    // Phase 31 sequential-tools policy has to be applied here as well - it was
    // only honoured by the non-streaming Responses builder and therefore never
    // reached the request that actually goes out.
    if (_nextForceSequentialTools) {
        body[QStringLiteral("parallel_tool_calls")] = false;
    }

    // Same cache routing hint as the non-streaming Responses path. The
    // dynamic editor snapshot is at the end of the input, while the stable
    // developer prompt and tool schemas stay at the front for prefix hits.
    body[QStringLiteral("prompt_cache_key")] = promptCacheKeyForRequest(_model, !tools.isEmpty());

    QJsonObject reasoningObj;
    // WHY: same reason as parallel_tool_calls above - the Phase 31 one-shot
    // effort override wins over _thinkingEnabled and the configured effort,
    // and must be applied on the streaming path too.
    QString effortToSend;
    if (!_nextReasoningEffortOverride.isEmpty()) {
        effortToSend = _nextReasoningEffortOverride;
        qInfo().noquote() << QStringLiteral(
            "[POLICY] reasoning_effort overridden: %1 -> %2 (per-request override)")
            .arg(_thinkingEnabled ? _reasoningEffort : QStringLiteral("medium"),
                 effortToSend);
    } else {
        effortToSend = _thinkingEnabled ? _reasoningEffort : QStringLiteral("medium");
    }
    reasoningObj[QStringLiteral("effort")] = reasoningEffortForModel(_model, effortToSend);
    reasoningObj[QStringLiteral("summary")] = QStringLiteral("auto");
    body[QStringLiteral("reasoning")] = reasoningObj;

    QByteArray data = QJsonDocument(body).toJson(QJsonDocument::Compact);

    QString url = _apiBaseUrl + QStringLiteral("/responses");
    QNetworkRequest request{QUrl(url)};
    request.setHeader(QNetworkRequest::ContentTypeHeader, QStringLiteral("application/json"));
    applyAuthHeader(request);
    request.setTransferTimeout(600000); // reasoning models can take minutes

    logInstructionProfileState(QStringLiteral("STREAM-RESPONSES"), _model, messages);
    logAttachmentSummary(QStringLiteral("STREAM-RESPONSES-REQ"), messages);
    logApi(QStringLiteral("[STREAM-RESPONSES-REQ] model=%1 tools=%2 body=%3")
        .arg(_model, QString::number(tools.size()), QString::fromUtf8(data.left(2000))));

    _userCancelled = false; // a new request supersedes any earlier Stop
    _currentReply = _manager->post(request, data);
    disconnect(_manager, &QNetworkAccessManager::finished, this, &AiClient::onReplyFinished);
    connect(_currentReply, &QNetworkReply::readyRead, this, &AiClient::onResponsesStreamDataAvailable);
    connect(_currentReply, &QNetworkReply::finished, this, [this, sentReply = _currentReply]() {
        if (!_streamBuffer.isEmpty())
            onResponsesStreamDataAvailable();
        QNetworkReply *reply = _currentReply;
        // WHY: a slot reached from the last stream events can cancel this
        // request (cancelRequest() takes, disconnects and deletes the reply
        // and restores the stream state) or even start the next one. Then
        // there is nothing left to finish here, and the lines below would
        // dereference null or take over the new request.
        if (!reply || reply != sentReply)
            return;
        _currentReply = nullptr;
        _isStreaming = false;
        _useResponsesApi = false;
        connect(_manager, &QNetworkAccessManager::finished, this, &AiClient::onReplyFinished);

        if (reply->error() == QNetworkReply::OperationCanceledError) {
            logApi(QStringLiteral("[STREAM-RESPONSES-CANCEL]"));
            emitStreamTransferTimeout(); // STREAMSILENT-001
            _streamHasTools = false;
            _streamToolCalls.clear();
            _responsesStreamItems.clear();
            _responsesStreamUsage = QJsonObject();
            clearStreamingRetryContext();
            reply->deleteLater();
            return;
        }
        if (reply->error() != QNetworkReply::NoError) {
            int statusCode = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
            QString detail = redactForOutput(QString::fromUtf8(reply->readAll().left(500)));
            if (shouldFallbackToNonStreaming(statusCode, reply->error(), false, false)) {
                _streamHasTools = false;
                _streamToolCalls.clear();
                _responsesStreamItems.clear();
                _responsesStreamUsage = QJsonObject();
                reply->deleteLater();
                tryStreamingFallback(QStringLiteral("Responses HTTP %1").arg(statusCode), isTransientHttpStatus(statusCode));
                return;
            }
            const QString qtWords = redactForOutput(reply->errorString());
            emit errorOccurred(AiError::http(
                UiText::translate("AiClient", "Streaming error (HTTP %1): %2 %3")
                    .arg(statusCode).arg(qtWords).arg(detail),
                statusCode, qtWords + QLatin1Char(' ') + detail));
            _streamHasTools = false;
            _streamToolCalls.clear();
            _responsesStreamItems.clear();
            _responsesStreamUsage = QJsonObject();
            clearStreamingRetryContext();
            reply->deleteLater();
            return;
        }

        // Build synthetic Chat-Completions response from accumulated state.
        QJsonObject responseObj;
        QJsonObject message;
        message[QStringLiteral("role")] = QStringLiteral("assistant");

        QString finishReason = QStringLiteral("stop");
        QJsonArray toolCalls;
        QList<int> indices = _responsesStreamItems.keys();
        std::sort(indices.begin(), indices.end());
        for (int idx : indices) {
            const StreamToolCall &acc = _responsesStreamItems[idx];
            if (acc.id.isEmpty() || acc.name.isEmpty()) continue;
            QJsonObject tc;
            tc[QStringLiteral("id")] = acc.id;
            tc[QStringLiteral("type")] = QStringLiteral("function");
            QJsonObject fn;
            fn[QStringLiteral("name")] = acc.name;
            fn[QStringLiteral("arguments")] = acc.arguments;
            tc[QStringLiteral("function")] = fn;
            toolCalls.append(tc);
        }

        if (!toolCalls.isEmpty()) {
            message[QStringLiteral("tool_calls")] = toolCalls;
            finishReason = QStringLiteral("tool_calls");
            message[QStringLiteral("content")] = _streamContent.isEmpty()
                ? QJsonValue(QJsonValue::Null) : QJsonValue(_streamContent);
        } else {
            message[QStringLiteral("content")] = _streamContent;
        }

        QJsonObject choice;
        choice[QStringLiteral("message")] = message;
        choice[QStringLiteral("finish_reason")] = finishReason;
        QJsonArray choices;
        choices.append(choice);
        responseObj[QStringLiteral("choices")] = choices;
        if (!_responsesStreamUsage.isEmpty())
            responseObj[QStringLiteral("usage")] = normalizeResponsesUsage(_responsesStreamUsage);

        if (!_streamReasoning.isEmpty()) {
            logApi(QStringLiteral("[STREAM-RESPONSES-REASONING] %1 chars: %2")
                .arg(_streamReasoning.size())
                .arg(_streamReasoning));
        }
        for (const QJsonValue &tcVal : toolCalls) {
            QJsonObject tc = tcVal.toObject();
            QJsonObject fn = tc.value(QStringLiteral("function")).toObject();
            logApi(QStringLiteral("[STREAM-RESPONSES-TOOLCALL] id=%1 name=%2 args=%3")
                .arg(tc.value(QStringLiteral("id")).toString(),
                     fn.value(QStringLiteral("name")).toString(),
                     fn.value(QStringLiteral("arguments")).toString()));
        }
        logApi(QStringLiteral("[STREAM-RESPONSES-DONE] chars=%1 toolCalls=%2")
            .arg(_streamContent.size()).arg(toolCalls.size()));

        if (toolCalls.isEmpty() && _streamContent.isEmpty()
            && shouldFallbackToNonStreaming(0, QNetworkReply::NoError, false, false)) {
            _streamHasTools = false;
            _streamToolCalls.clear();
            _responsesStreamItems.clear();
            _responsesStreamUsage = QJsonObject();
            reply->deleteLater();
            tryStreamingFallback(QStringLiteral("empty Responses stream"));
            return;
        }

        clearStreamingRetryContext();

        // WHY: see sendStreamingMessages() - the emit re-enters AgentRunner,
        // which may send the next turn synchronously, so per-request stream
        // state must be reset (and the content copied out) before emitting.
        const QString finalContent = _streamContent;
        _streamHasTools = false;
        _streamToolCalls.clear();
        _responsesStreamItems.clear();
        _responsesStreamUsage = QJsonObject();
        emit responseReceived(finalContent, responseObj);

        reply->deleteLater();
    });
}

void AiClient::onResponsesStreamDataAvailable()
{
    if (!_currentReply) return;

    _streamBuffer += _currentReply->readAll();

    // SSE events are separated by a blank line. Be tolerant of \r\n vs \n.
    while (true) {
        int idx = _streamBuffer.indexOf("\n\n");
        int sep = 2;
        int crIdx = _streamBuffer.indexOf("\r\n\r\n");
        if (crIdx >= 0 && (idx < 0 || crIdx < idx)) {
            idx = crIdx;
            sep = 4;
        }
        if (idx < 0) break;

        QByteArray chunk = _streamBuffer.left(idx);
        _streamBuffer.remove(0, idx + sep);

        QString eventType;
        QByteArray dataLine;
        for (const QByteArray &line : chunk.split('\n')) {
            QByteArray t = line.trimmed();
            if (t.startsWith("event:")) {
                eventType = QString::fromUtf8(t.mid(6).trimmed());
            } else if (t.startsWith("data:")) {
                // Concatenate multi-line data (rare here; usually single line).
                if (!dataLine.isEmpty()) dataLine += '\n';
                dataLine += t.mid(5).trimmed();
            }
        }
        if (dataLine.isEmpty() || dataLine == "[DONE]") continue;

        QJsonDocument doc = QJsonDocument::fromJson(dataLine);
        if (!doc.isObject()) continue;
        QJsonObject obj = doc.object();

        // Fall back to the `type` field if no `event:` line was present
        // (some proxies strip event lines).
        if (eventType.isEmpty())
            eventType = obj.value(QStringLiteral("type")).toString();

        if (eventType == QStringLiteral("response.output_text.delta")) {
            QString delta = obj.value(QStringLiteral("delta")).toString();
            if (!delta.isEmpty()) {
                _streamContent += delta;
                emit streamDelta(delta);
                if (_streamHasTools)
                    emit streamAssistantTextDelta(delta);
            }
        }
        else if (eventType == QStringLiteral("response.reasoning_summary_text.delta")) {
            QString delta = obj.value(QStringLiteral("delta")).toString();
            if (!delta.isEmpty()) {
                _streamReasoning += delta;
                emit streamReasoningDelta(delta);
            }
        }
        else if (eventType == QStringLiteral("response.reasoning_summary_text.done")) {
            // Insert a paragraph break between successive thought summaries
            // so multi-summary responses aren't visually fused.
            _streamReasoning += QStringLiteral("\n\n");
            emit streamReasoningDelta(QStringLiteral("\n\n"));
        }
        else if (eventType == QStringLiteral("response.output_item.added")) {
            QJsonObject item = obj.value(QStringLiteral("item")).toObject();
            QString itemType = item.value(QStringLiteral("type")).toString();
            int outputIndex = obj.value(QStringLiteral("output_index")).toInt(-1);
            if (itemType == QStringLiteral("function_call") && outputIndex >= 0) {
                StreamToolCall &acc = _responsesStreamItems[outputIndex];
                acc.id = item.value(QStringLiteral("call_id")).toString();
                acc.name = item.value(QStringLiteral("name")).toString();
                acc.arguments.clear();
                acc.started = false;
            }
        }
        else if (eventType == QStringLiteral("response.function_call_arguments.delta")) {
            int outputIndex = obj.value(QStringLiteral("output_index")).toInt(-1);
            QString delta = obj.value(QStringLiteral("delta")).toString();
            if (outputIndex >= 0 && !delta.isEmpty()) {
                StreamToolCall &acc = _responsesStreamItems[outputIndex];
                acc.arguments += delta;
            }
        }
        else if (eventType == QStringLiteral("response.output_item.done")) {
            // Authoritative full item — overwrite our accumulator so we
            // don't ship a partial JSON to the tool router.
            QJsonObject item = obj.value(QStringLiteral("item")).toObject();
            QString itemType = item.value(QStringLiteral("type")).toString();
            int outputIndex = obj.value(QStringLiteral("output_index")).toInt(-1);
            if (itemType == QStringLiteral("function_call") && outputIndex >= 0) {
                StreamToolCall &acc = _responsesStreamItems[outputIndex];
                acc.id = item.value(QStringLiteral("call_id")).toString();
                acc.name = item.value(QStringLiteral("name")).toString();
                acc.arguments = item.value(QStringLiteral("arguments")).toString();
            }
        }
        else if (eventType == QStringLiteral("response.completed")) {
            QJsonObject response = obj.value(QStringLiteral("response")).toObject();
            QJsonObject usage = response.value(QStringLiteral("usage")).toObject();
            if (usage.isEmpty())
                usage = obj.value(QStringLiteral("usage")).toObject();
            if (!usage.isEmpty())
                _responsesStreamUsage = usage;
            logApi(QStringLiteral("[STREAM-RESPONSES-EVT] completed"));
        }
        else if (eventType == QStringLiteral("response.failed")
                 || eventType == QStringLiteral("error")) {
            QString errMsg = obj.value(QStringLiteral("message")).toString();
            if (errMsg.isEmpty())
                errMsg = obj.value(QStringLiteral("error")).toObject()
                            .value(QStringLiteral("message")).toString();
            logApi(QStringLiteral("[STREAM-RESPONSES-ERR] %1").arg(redactForOutput(errMsg)));
        }
    }
}

void AiClient::sendStreamingMessagesGemini(const QJsonArray &messages,
                                           const QJsonArray &tools)
{
    if (!isConfigured()) {
        emit errorOccurred(noApiKeyError());
        return;
    }
    if (_currentReply) {
        emit errorOccurred(requestInProgressError());
        return;
    }

    _sendGeneration++; // supersedes any pending auto-retry
    _isTestRequest = false;
    _isStreaming = true;
    _streamHasTools = !tools.isEmpty();
    _hasToolsInRequest = _streamHasTools;
    _useResponsesApi = false;
    _streamBuffer.clear();
    _streamContent.clear();
    _streamReasoning.clear();
    _streamToolCalls.clear();
    _streamGeminiCallCounter = 0;
    _streamGeminiThoughtChars = 0;
    _streamGeminiFinishReason.clear();

    // Arm the streaming-fallback safety net for the native Gemini path too.
    armStreamingRetryAgent(messages, tools);

    // Build native body
    QJsonArray contents;
    QJsonObject systemInstruction;
    buildGeminiContents(messages, contents, systemInstruction);

    QJsonObject body;
    body[QStringLiteral("contents")] = contents;
    if (!systemInstruction.isEmpty())
        body[QStringLiteral("systemInstruction")] = systemInstruction;
    if (!tools.isEmpty()) {
        body[QStringLiteral("tools")] = buildGeminiTools(tools);
        // Without an explicit toolConfig, gemini-2.5-pro with thinking enabled
        // has been observed to return finishReason=STOP with empty parts[] and
        // zero thought tokens — i.e. it doesn't even start. Forcing AUTO mode
        // makes the model commit to either answer or call a tool.
        QJsonObject fnCallCfg;
        fnCallCfg[QStringLiteral("mode")] = QStringLiteral("AUTO");
        QJsonObject toolCfg;
        toolCfg[QStringLiteral("functionCallingConfig")] = fnCallCfg;
        body[QStringLiteral("toolConfig")] = toolCfg;
    }

    QJsonObject genCfg;
    genCfg[QStringLiteral("temperature")] = 0.3;

    bool isThinkingModel = isGeminiThinkingModel();
    int thinkingBudget = 0;
    if (isThinkingModel && _thinkingEnabled) {
        QJsonObject thinkCfg;
        thinkCfg[QStringLiteral("includeThoughts")] = true;
        // Map our reasoning_effort → an explicit thinkingBudget. With tools,
        // gemini-2.5-pro at "high" (24576) has been observed to burn its
        // entire output budget on thinking and emit nothing. Cap the budget
        // when tools are present so output room remains.
        int budget = geminiThinkingBudget(_reasoningEffort, true);
        if (budget < 0) budget = 4096;          // "auto" → moderate
        if (!tools.isEmpty() && budget > 8192)  // cap when tool-calling
            budget = 8192;
        thinkCfg[QStringLiteral("thinkingBudget")] = budget;
        genCfg[QStringLiteral("thinkingConfig")] = thinkCfg;
        thinkingBudget = budget;
    }
    // Always set a generous maxOutputTokens so the model has room to actually
    // emit text/tool calls AFTER thinking. Gemini counts thinking tokens
    // separately but in practice exhausts the response budget too.
    // "Automatic": the model's own limit (65536 on Gemini 2.5 and 3.x - the
    // fixed 16384 this used to send left a thinking model little room for a
    // large tool call); 16384 for a model whose limit is unknown.
    const int ceiling = outputTokenCeilingForModel(_model);
    int maxOut = outputLimitToSend();
    if (maxOut <= 0) maxOut = ceiling > 0 ? ceiling : 16384;
    if (maxOut < thinkingBudget + 4096) maxOut = thinkingBudget + 4096;
    if (ceiling > 0 && maxOut > ceiling) maxOut = ceiling;
    genCfg[QStringLiteral("maxOutputTokens")] = maxOut;
    body[QStringLiteral("generationConfig")] = genCfg;

    QByteArray data = QJsonDocument(body).toJson(QJsonDocument::Compact);

    // Derive native base URL by stripping the "/openai" suffix that the
    // user has configured for the OpenAI-compat path. Default base is
    // "https://generativelanguage.googleapis.com/v1beta/openai" — strip
    // → "https://generativelanguage.googleapis.com/v1beta".
    QString nativeBase = _apiBaseUrl;
    if (nativeBase.endsWith(QStringLiteral("/openai")))
        nativeBase.chop(7);
    else if (nativeBase.endsWith(QStringLiteral("/openai/")))
        nativeBase.chop(8);

    QString url = QStringLiteral("%1/models/%2:streamGenerateContent?alt=sse&key=%3")
        .arg(nativeBase, _model, QString::fromUtf8(QUrl::toPercentEncoding(apiKey())));

    QNetworkRequest request{QUrl(url)};
    request.setHeader(QNetworkRequest::ContentTypeHeader,
                      QStringLiteral("application/json"));
    request.setTransferTimeout(600000);

    logAttachmentSummary(QStringLiteral("STREAM-GEMINI-REQ"), messages);
    logApi(QStringLiteral("[STREAM-GEMINI-REQ] model=%1 contents=%2 tools=%3 thinking=%4 body=%5")
        .arg(_model)
        .arg(contents.size())
        .arg(tools.size())
        .arg(isThinkingModel && _thinkingEnabled ? QStringLiteral("on") : QStringLiteral("off"),
             QString::fromUtf8(data.left(4000))));

    // WHY: every other sender clears this before posting. Without it a Stop
    // pressed during a stream leaves _userCancelled true forever (nothing
    // consumes it once the reply is disconnected), and emitStreamTransferTimeout()
    // then swallows the next genuine stall - the silent hang STREAMSILENT-001 fixed.
    _userCancelled = false; // a new request supersedes any earlier Stop
    _currentReply = _manager->post(request, data);
    disconnect(_manager, &QNetworkAccessManager::finished,
               this, &AiClient::onReplyFinished);
    connect(_currentReply, &QNetworkReply::readyRead,
            this, &AiClient::onGeminiStreamDataAvailable);
    connect(_currentReply, &QNetworkReply::finished, this, [this, sentReply = _currentReply]() {
        // Drain anything still on the socket (some Qt versions don't fire
        // readyRead before finished for short responses).
        if (_currentReply)
            _streamBuffer += _currentReply->readAll();
        logApi(QStringLiteral("[STREAM-GEMINI-RAW] bufferBytes=%1 head=%2")
            .arg(_streamBuffer.size())
            .arg(redactForOutput(QString::fromUtf8(_streamBuffer.left(2000)))));
        if (!_streamBuffer.isEmpty())
            onGeminiStreamDataAvailable();
        QNetworkReply *reply = _currentReply;
        // WHY: a slot reached from the last stream events can cancel this
        // request (cancelRequest() takes, disconnects and deletes the reply
        // and restores the stream state) or even start the next one. Then
        // there is nothing left to finish here, and the lines below would
        // dereference null or take over the new request.
        if (!reply || reply != sentReply)
            return;
        _currentReply = nullptr;
        _isStreaming = false;
        connect(_manager, &QNetworkAccessManager::finished,
                this, &AiClient::onReplyFinished);

        if (reply->error() == QNetworkReply::OperationCanceledError) {
            logApi(QStringLiteral("[STREAM-GEMINI-CANCEL]"));
            emitStreamTransferTimeout(); // STREAMSILENT-001
            _streamHasTools = false;
            _streamToolCalls.clear();
            clearStreamingRetryContext();
            reply->deleteLater();
            return;
        }
        if (reply->error() != QNetworkReply::NoError) {
            int statusCode = reply->attribute(
                QNetworkRequest::HttpStatusCodeAttribute).toInt();
            // For HTTP errors the body was eaten by readyRead and lives in
            // _streamBuffer (Gemini sends the error JSON the same way as a
            // single SSE event). Try _streamBuffer first, fall back to
            // anything still on the reply.
            QByteArray bodySnippet = _streamBuffer.left(800);
            if (bodySnippet.isEmpty())
                bodySnippet = reply->readAll().left(800);
            QString detail = QString::fromUtf8(bodySnippet).trimmed();
            // Strip leading "data: " if Gemini wrapped the error as SSE
            if (detail.startsWith(QStringLiteral("data: ")))
                detail = detail.mid(6).trimmed();
            // H1: this endpoint carries the API key in the query string, so
            // errorString() - which quotes the URL - and the error body must
            // be redacted before they reach the plaintext log or the chat.
            detail = redactForOutput(detail);
            const QString replyError = redactForOutput(reply->errorString());
            logApi(QStringLiteral("[STREAM-GEMINI-ERR] http=%1 reply=%2 body=%3")
                .arg(statusCode).arg(replyError, detail));
            // Streaming-fallback safety net for misbehaving Gemini-compat
            // endpoints. Note: when Gemini returns a real semantic error (e.g.
            // SAFETY/MAX_TOKENS) it does so over HTTP 200, so HTTP 4xx/5xx
            // here genuinely means "the streaming round trip itself broke".
            if (shouldFallbackToNonStreaming(statusCode, reply->error(), false, false)) {
                _streamBuffer.clear();
                _streamHasTools = false;
                _streamToolCalls.clear();
                reply->deleteLater();
                tryStreamingFallback(QStringLiteral("Gemini HTTP %1").arg(statusCode), isTransientHttpStatus(statusCode));
                return;
            }
            emit errorOccurred(AiError::http(
                UiText::translate("AiClient", "Gemini streaming error (HTTP %1): %2\n%3")
                    .arg(statusCode).arg(replyError).arg(detail),
                statusCode, replyError + QLatin1Char('\n') + detail));
            _streamBuffer.clear();
            _streamHasTools = false;
            _streamToolCalls.clear();
            clearStreamingRetryContext();
            reply->deleteLater();
            return;
        }

        // Reassemble synthetic Chat-Completions response for AgentRunner
        QJsonObject responseObj;
        QJsonObject message;
        message[QStringLiteral("role")] = QStringLiteral("assistant");

        QString finishReason = QStringLiteral("stop");
        QJsonArray toolCalls;
        if (!_streamToolCalls.isEmpty()) {
            QList<int> indices = _streamToolCalls.keys();
            std::sort(indices.begin(), indices.end());
            for (int idx : indices) {
                const StreamToolCall &acc = _streamToolCalls[idx];
                if (acc.id.isEmpty() || acc.name.isEmpty()) continue;
                QJsonObject tc;
                tc[QStringLiteral("id")] = acc.id;
                tc[QStringLiteral("type")] = QStringLiteral("function");
                QJsonObject fn;
                fn[QStringLiteral("name")] = acc.name;
                fn[QStringLiteral("arguments")] = acc.arguments;
                tc[QStringLiteral("function")] = fn;
                // Non-standard field — Gemini 3.x requires the opaque
                // thought signature to be echoed back on follow-up requests.
                // buildGeminiContents() reads this back out when converting
                // the assistant turn to Gemini's contents[] shape.
                if (!acc.thoughtSignature.isEmpty())
                    tc[QStringLiteral("_gemini_thought_signature")] = acc.thoughtSignature;
                toolCalls.append(tc);
            }
        }

        if (!toolCalls.isEmpty()) {
            message[QStringLiteral("tool_calls")] = toolCalls;
            finishReason = QStringLiteral("tool_calls");
            message[QStringLiteral("content")] = _streamContent.isEmpty()
                ? QJsonValue(QJsonValue::Null) : QJsonValue(_streamContent);
        } else {
            message[QStringLiteral("content")] = _streamContent;
        }

        QJsonObject choice;
        choice[QStringLiteral("message")] = message;
        choice[QStringLiteral("finish_reason")] = finishReason;
        QJsonArray choices;
        choices.append(choice);
        responseObj[QStringLiteral("choices")] = choices;

        if (!_streamReasoning.isEmpty()) {
            logApi(QStringLiteral("[STREAM-GEMINI-REASONING] %1 chars: %2")
                .arg(_streamReasoning.size())
                .arg(_streamReasoning));
        }
        for (const QJsonValue &tcVal : toolCalls) {
            QJsonObject tc = tcVal.toObject();
            QJsonObject fn = tc.value(QStringLiteral("function")).toObject();
            logApi(QStringLiteral("[STREAM-GEMINI-TOOLCALL] id=%1 name=%2 args=%3")
                .arg(tc.value(QStringLiteral("id")).toString(),
                     fn.value(QStringLiteral("name")).toString(),
                     fn.value(QStringLiteral("arguments")).toString()));
        }
        logApi(QStringLiteral("[STREAM-GEMINI-DONE] chars=%1 toolCalls=%2 thoughtChars=%3 finish=%4")
            .arg(_streamContent.size()).arg(toolCalls.size())
            .arg(_streamGeminiThoughtChars)
            .arg(_streamGeminiFinishReason.isEmpty()
                 ? QStringLiteral("STOP") : _streamGeminiFinishReason));

        // If Gemini finished with an error reason and produced no usable
        // output, surface it as an error so AgentRunner doesn't fall through
        // to "Done." with an empty assistant message.
        if (toolCalls.isEmpty() && _streamContent.isEmpty()) {
            const QString reason = _streamGeminiFinishReason.isEmpty()
                ? QStringLiteral("STOP") : _streamGeminiFinishReason;
            // Try the streaming-fallback safety net first — maybe the
            // streaming endpoint is broken but the regular endpoint works.
            // Skip for known semantic finishes where retrying won't help.
            bool semanticFinish = reason.contains(QStringLiteral("MALFORMED"), Qt::CaseInsensitive)
                || reason == QStringLiteral("SAFETY")
                || reason == QStringLiteral("RECITATION")
                || reason == QStringLiteral("MAX_TOKENS");
            if (!semanticFinish
                && shouldFallbackToNonStreaming(0, QNetworkReply::NoError, false, false)) {
                _streamHasTools = false;
                _streamToolCalls.clear();
                reply->deleteLater();
                tryStreamingFallback(QStringLiteral("empty Gemini stream (%1)").arg(reason));
                return;
            }
            // one whole text per finish reason (%1 = the reason)
            UiText text = UiText::translate("AiClient", "Gemini ended without output (finishReason=%1)");
            UiErrorKind kind = UiErrorKind::EmptyAnswer;
            if (reason.contains(QStringLiteral("MALFORMED"), Qt::CaseInsensitive)) {
                text = UiText::translate("AiClient", "Gemini ended without output (finishReason=%1) (Gemini produced an invalid "
                                                     "function call — try a different model or simpler prompt)");
                kind = UiErrorKind::MalformedToolCall;
            } else if (reason == QStringLiteral("MAX_TOKENS")) {
                text = UiText::translate("AiClient", "Gemini ended without output (finishReason=%1) (response cut off — "
                                                     "increase max tokens or reduce request size)");
                kind = UiErrorKind::Truncated;
            } else if (reason == QStringLiteral("SAFETY") || reason == QStringLiteral("RECITATION")) {
                text = UiText::translate("AiClient", "Gemini ended without output (finishReason=%1) (blocked by Gemini safety "
                                                     "filter)");
            } else if (reason == QStringLiteral("STOP") && _streamGeminiThoughtChars == 0
                       && _thinkingEnabled && isGeminiThinkingModel()) {
                text = UiText::translate("AiClient", "Gemini ended without output (finishReason=%1) (model spent its budget on "
                                                     "hidden thinking — try disabling thinking or lowering reasoning effort)");
            } else if (reason == QStringLiteral("STOP")) {
                text = UiText::translate("AiClient", "Gemini ended without output (finishReason=%1) (the model returned no text "
                                                     "and no tool call — try rephrasing the prompt)");
            }
            emit errorOccurred(AiError::make(text.arg(reason), kind, 0, reason));
            _streamHasTools = false;
            _streamToolCalls.clear();
            clearStreamingRetryContext();
            reply->deleteLater();
            return;
        }

        clearStreamingRetryContext();

        // WHY: see sendStreamingMessages() - the emit re-enters AgentRunner,
        // which may send the next turn synchronously, so per-request stream
        // state must be reset (and the content copied out) before emitting.
        const QString finalContent = _streamContent;
        _streamHasTools = false;
        _streamToolCalls.clear();
        emit responseReceived(finalContent, responseObj);

        reply->deleteLater();
    });
}

void AiClient::onGeminiStreamDataAvailable()
{
    if (!_currentReply) return;

    _streamBuffer += _currentReply->readAll();

    while (true) {
        int startIdx = _streamBuffer.indexOf("data: ");
        if (startIdx < 0) {
            if (_currentReply->isFinished())
                _streamBuffer.clear();
            break;
        }

        // Find the END of the current data block.
        int rnIdx = _streamBuffer.indexOf("\r\n\r\n", startIdx);
        int nnIdx = _streamBuffer.indexOf("\n\n", startIdx);
        
        int endIdx = -1;
        int sepLen = 0;
        if (nnIdx >= 0 && (rnIdx < 0 || nnIdx < rnIdx)) {
            endIdx = nnIdx;
            sepLen = 2;
        } else if (rnIdx >= 0) {
            endIdx = rnIdx;
            sepLen = 4;
        }

        QByteArray chunk;
        if (endIdx < 0) {
            if (_currentReply->isFinished()) {
                chunk = _streamBuffer.mid(startIdx);
                _streamBuffer.clear();
            } else {
                break;
            }
        } else {
            chunk = _streamBuffer.mid(startIdx, endIdx - startIdx);
            // Drop everything up to and including the separator
            _streamBuffer.remove(0, endIdx + sepLen);
        }

        QByteArray payload;
        for (const QByteArray &line : chunk.split('\n')) {
            QByteArray trimmed = line.trimmed();
            if (trimmed.startsWith("data: "))
                payload += trimmed.mid(6);
            else if (!trimmed.isEmpty())
                payload += trimmed;
        }
        if (payload.isEmpty() || payload == "[DONE]") continue;

        QJsonDocument doc = QJsonDocument::fromJson(payload);
        if (!doc.isObject()) continue;
        QJsonObject obj = doc.object();

        // Diagnostic: log raw chunk so we can see promptFeedback / blockReason
        // on otherwise-empty STOP responses.
        logApi(QStringLiteral("[STREAM-GEMINI-CHUNK] %1")
            .arg(redactForOutput(QString::fromUtf8(payload.left(2000)))));

        QJsonArray cands = obj.value(QStringLiteral("candidates")).toArray();
        if (cands.isEmpty()) continue;
        QJsonObject cand = cands[0].toObject();
        QJsonObject content = cand.value(QStringLiteral("content")).toObject();
        QJsonArray parts = content.value(QStringLiteral("parts")).toArray();

        // Surface non-stop finish reasons (MALFORMED_FUNCTION_CALL, MAX_TOKENS,
        // SAFETY, RECITATION, …). Gemini emits these on the final chunk along
        // with empty `parts`, which would otherwise silently produce an empty
        // assistant message that AgentRunner reports as "Done.".
        QString finish = cand.value(QStringLiteral("finishReason")).toString();
        if (!finish.isEmpty() && finish != QStringLiteral("STOP")
            && finish != QStringLiteral("FINISH_REASON_UNSPECIFIED")) {
            _streamGeminiFinishReason = finish;
            logApi(QStringLiteral("[STREAM-GEMINI-FINISH] %1").arg(finish));
        }

        for (const QJsonValue &pv : parts) {
            QJsonObject part = pv.toObject();

            // Function call — comes whole, not as deltas
            if (part.contains(QStringLiteral("functionCall"))) {
                QJsonObject fc = part.value(QStringLiteral("functionCall")).toObject();
                QString name = fc.value(QStringLiteral("name")).toString();
                if (name.isEmpty()) continue;
                QJsonObject args = fc.value(QStringLiteral("args")).toObject();
                QString argsJson = QString::fromUtf8(
                    QJsonDocument(args).toJson(QJsonDocument::Compact));

                int idx = _streamGeminiCallCounter++;
                StreamToolCall &acc = _streamToolCalls[idx];
                acc.id = QStringLiteral("gemini_%1").arg(idx);
                acc.name = name;
                acc.arguments = argsJson;
                acc.started = true;
                // Gemini 3.x: capture the signature so it can be echoed back
                // on the follow-up request (required by the API).
                acc.thoughtSignature = part.value(
                    QStringLiteral("thoughtSignature")).toString();

                emit streamToolCallStarted(acc.id, acc.name);
                emit streamToolCallArgsDelta(acc.id, argsJson);
                emit streamToolCallArgsDone(acc.id);
                continue;
            }

            // Text part — could be a thought or actual content
            if (part.contains(QStringLiteral("text"))) {
                QString text = part.value(QStringLiteral("text")).toString();
                if (text.isEmpty()) continue;
                bool isThought = part.value(QStringLiteral("thought")).toBool();
                if (isThought) {
                    _streamGeminiThoughtChars += text.size();
                    _streamReasoning += text;
                    emit streamReasoningDelta(text);
                } else {
                    _streamContent += text;
                    emit streamDelta(text);
                    if (_streamHasTools)
                        emit streamAssistantTextDelta(text);
                }
            }
        }

        // Usage metadata appears on the final chunk
        if (obj.contains(QStringLiteral("usageMetadata"))) {
            logApi(QStringLiteral("[STREAM-GEMINI-USAGE] %1")
                .arg(QString::fromUtf8(QJsonDocument(
                    obj.value(QStringLiteral("usageMetadata")).toObject()
                ).toJson(QJsonDocument::Compact))));
        }
    }
}

// =============================================================================
// Anthropic Claude - native Messages API (/v1/messages)
// =============================================================================
//
// The wire format lives in AnthropicMessages; this part only does the network
// side: headers, the SSE stream, retries and the signals. The stream events:
//   message_start -> content_block_start / _delta / _stop per block (text,
//   thinking, tool_use; deltas text_delta, thinking_delta, signature_delta,
//   input_json_delta) -> message_delta (stop_reason, final usage) ->
//   message_stop; `ping` while the model thinks; `error` when the stream
//   breaks off (overloaded_error).

AnthropicMessages::RequestOptions AiClient::anthropicRequestOptions(bool stream) const
{
    AnthropicMessages::RequestOptions options;
    options.model = _model;
    options.stream = stream;
    options.thinking = _thinkingEnabled;
    // Phase 31's one-shot override wins over the configured effort, as on
    // every other transport.
    options.effort = _nextReasoningEffortOverride.isEmpty() ? _reasoningEffort
                                                            : _nextReasoningEffortOverride;
    options.maxTokens = outputLimitToSend();
    options.sequentialTools = _nextForceSequentialTools;
    return options;
}

AiError AiClient::anthropicTokenLimitMessage(bool simpleMode)
{
    // Simple mode replays a failed request unchanged (MidiPilotWidget's
    // self-healing retry), and an answer that hit the limit would hit it
    // again - each time at the price of a full generation. In Simple mode the
    // failure is therefore terminal. Agent mode keeps it retryable:
    // AgentRunner answers it with a hint to write smaller steps, which
    // changes the next attempt.
    if (simpleMode) {
        return AiError::make(
                   UiText::translate("AiClient",
                                     "The answer reached the output token limit before it was complete. "
                                     "Ask for less at once, raise or switch off the token limit in Settings, "
                                     "or use Agent mode for large compositions."),
                   UiErrorKind::Truncated)
            .asTerminal();
    }
    return AiError::make(UiText::translate("AiClient",
                                           "Response was truncated (output token limit reached). "
                                           "Try a simpler request, reduce the number of tracks/measures, "
                                           "or increase the token limit in Settings."),
                         UiErrorKind::Truncated);
}

void AiClient::applyAnthropicHeaders(QNetworkRequest &request, const QJsonObject &body) const
{
    request.setHeader(QNetworkRequest::ContentTypeHeader, QStringLiteral("application/json"));
    applyAuthHeader(request); // x-api-key for this provider
    request.setRawHeader("anthropic-version", AnthropicMessages::apiVersion());
    const QByteArray beta = AnthropicMessages::betaHeader(body);
    if (!beta.isEmpty())
        request.setRawHeader("anthropic-beta", beta);
}

void AiClient::sendStreamingMessagesAnthropic(const QJsonArray &messages,
                                              const QJsonArray &tools,
                                              bool simpleMode)
{
    _sendGeneration++; // supersedes any pending auto-retry
    _isTestRequest = false;
    _isStreaming = true;
    _streamHasTools = !tools.isEmpty();
    _hasToolsInRequest = _streamHasTools;
    _useResponsesApi = false;
    _anthropicSimpleMode = simpleMode;
    _anthropicStream = AnthropicMessages::StreamAccumulator();
    _streamBuffer.clear();
    _streamContent.clear();
    _streamReasoning.clear();
    _streamToolCalls.clear();

    const QJsonObject body = AnthropicMessages::requestBody(
        messages, tools, anthropicRequestOptions(true));
    const QByteArray data = QJsonDocument(body).toJson(QJsonDocument::Compact);
    QNetworkRequest request{QUrl(_apiBaseUrl + QStringLiteral("/messages"))};
    applyAnthropicHeaders(request, body);
    // An inactivity timeout: the stream sends `ping` events while Claude thinks.
    request.setTransferTimeout(requestTimeoutMs(true));

    logAttachmentSummary(QStringLiteral("STREAM-CLAUDE-REQ"), messages);
    logApi(QStringLiteral("[STREAM-CLAUDE-REQ] model=%1 mode=%2 tools=%3 beta=%4 body=%5")
        .arg(_model,
             simpleMode ? QStringLiteral("simple") : QStringLiteral("agent"),
             QString::number(tools.size()),
             QString::fromLatin1(AnthropicMessages::betaHeader(body)),
             QString::fromUtf8(data.left(4000))));

    _userCancelled = false; // a new request supersedes any earlier Stop
    _currentReply = _manager->post(request, data);
    disconnect(_manager, &QNetworkAccessManager::finished,
               this, &AiClient::onReplyFinished);
    connect(_currentReply, &QNetworkReply::readyRead,
            this, &AiClient::onAnthropicStreamDataAvailable);
    connect(_currentReply, &QNetworkReply::finished, this, [this, sentReply = _currentReply]() {
        // Drain the socket and parse a last event that arrived without its
        // closing blank line.
        if (_currentReply)
            onAnthropicStreamDataAvailable();
        QNetworkReply *reply = _currentReply;
        // WHY: a slot reached from the last stream events can cancel this
        // request (cancelRequest() takes, disconnects and deletes the reply
        // and restores the stream state) or even start the next one. Then
        // there is nothing left to finish here, and the lines below would
        // dereference null or take over the new request.
        if (!reply || reply != sentReply)
            return;
        _currentReply = nullptr;
        _isStreaming = false;
        connect(_manager, &QNetworkAccessManager::finished,
                this, &AiClient::onReplyFinished);

        auto resetStreamState = [this]() {
            _streamHasTools = false;
            _streamToolCalls.clear();
            _streamBuffer.clear();
        };

        if (reply->error() == QNetworkReply::OperationCanceledError) {
            logApi(QStringLiteral("[STREAM-CLAUDE-CANCEL]"));
            emitStreamTransferTimeout(); // STREAMSILENT-001
            resetStreamState();
            clearStreamingRetryContext();
            reply->deleteLater();
            return;
        }

        if (reply->error() != QNetworkReply::NoError) {
            const int statusCode =
                reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
            // An HTTP error answers with one JSON object, not SSE; the
            // readyRead handler left it in the buffer.
            QByteArray raw = _streamBuffer;
            raw += reply->readAll();
            QString errorType;
            QString errorMessage;
            const QJsonDocument errDoc = QJsonDocument::fromJson(raw.trimmed());
            if (errDoc.isObject()) {
                const QJsonObject e = errDoc.object().value(QStringLiteral("error")).toObject();
                errorType = e.value(QStringLiteral("type")).toString();
                errorMessage = redactForOutput(e.value(QStringLiteral("message")).toString().trimmed());
            }
            logApi(QStringLiteral("[STREAM-CLAUDE-ERR] http=%1 type=%2 body=%3")
                   .arg(statusCode)
                   .arg(errorType, redactForOutput(QString::fromUtf8(raw.left(800)))));
            resetStreamState();
            // A rate limit or an overload says nothing against streaming:
            // retry this one request without it, through the backoff of the
            // non-streamed path (a transient skip, not a session block).
            if (isTransientHttpStatus(statusCode)
                && shouldFallbackToNonStreaming(statusCode, reply->error(), false, false)) {
                reply->deleteLater();
                tryStreamingFallback(QStringLiteral("Claude HTTP %1").arg(statusCode), true);
                return;
            }
            clearStreamingRetryContext();
            AiError message;
            if (statusCode == 401) {
                message = AiError::http(
                    UiText::translate("AiClient", "Invalid API key. Please check your key in Settings."), 401);
            } else if (statusCode >= 400) {
                message = AnthropicMessages::httpErrorMessage(statusCode, errorType, errorMessage);
            } else {
                const QString qtWords = redactForOutput(reply->errorString());
                message = AiError::make(UiText::translate("AiClient", "Streaming error: %1").arg(qtWords),
                                        UiErrorKind::Other, 0, qtWords);
            }
            emit errorOccurred(message);
            reply->deleteLater();
            return;
        }

        const AnthropicMessages::Result claude = _anthropicStream.finish();
        const QJsonObject u = claude.usage;
        if (!_streamReasoning.isEmpty()) {
            logApi(QStringLiteral("[STREAM-CLAUDE-REASONING] %1 chars: %2")
                   .arg(_streamReasoning.size())
                   .arg(_streamReasoning));
        }
        logApi(QStringLiteral("[STREAM-CLAUDE-DONE] model=%1 stop=%2 chars=%3 toolCalls=%4 "
                              "in=%5 cache_read=%6 cache_write=%7 out=%8 dropped=%9")
               .arg(claude.servedModel, claude.stopReason)
               .arg(claude.text.size()).arg(claude.toolCalls)
               .arg(u.value(QStringLiteral("input_tokens")).toInt())
               .arg(u.value(QStringLiteral("cache_read_input_tokens")).toInt())
               .arg(u.value(QStringLiteral("cache_creation_input_tokens")).toInt())
               .arg(u.value(QStringLiteral("output_tokens")).toInt())
               .arg(QString::fromUtf8(QJsonDocument(claude.inputTransformations)
                                          .toJson(QJsonDocument::Compact))));
        const QJsonObject message = claude.response.value(QStringLiteral("choices")).toArray()
                                        .first().toObject().value(QStringLiteral("message")).toObject();
        for (const QJsonValue &tcVal : message.value(QStringLiteral("tool_calls")).toArray()) {
            const QJsonObject fn = tcVal.toObject().value(QStringLiteral("function")).toObject();
            logApi(QStringLiteral("[STREAM-CLAUDE-TOOLCALL] id=%1 name=%2 args=%3")
                   .arg(tcVal.toObject().value(QStringLiteral("id")).toString(),
                        fn.value(QStringLiteral("name")).toString(),
                        fn.value(QStringLiteral("arguments")).toString()));
        }
        resetStreamState();

        // A tool call whose arguments did not parse: never run it.
        if (claude.errorType == QStringLiteral("invalid_tool_json")) {
            clearStreamingRetryContext();
            emit errorOccurred(AiError::make(claude.errorMessage, claude.errorMessage.kind()));
            reply->deleteLater();
            return;
        }

        // The stream broke off (an `error` event, typically overloaded_error).
        // Nothing usable yet: retry the request once without streaming,
        // through the backoff. Otherwise report it, worded with the HTTP
        // status so MidiPilot's and AgentRunner's retries recognise it.
        if (!claude.errorType.isEmpty() || !claude.errorMessage.isEmpty()) {
            const bool nothingYet = claude.text.isEmpty() && claude.toolCalls == 0;
            if (nothingYet && shouldFallbackToNonStreaming(0, QNetworkReply::NoError, false, false)) {
                reply->deleteLater();
                tryStreamingFallback(QStringLiteral("Claude stream %1").arg(claude.errorType), true);
                return;
            }
            clearStreamingRetryContext();
            int status = 0;
            if (claude.errorType == QStringLiteral("overloaded_error")) status = 529;
            else if (claude.errorType == QStringLiteral("rate_limit_error")) status = 429;
            else if (claude.errorType == QStringLiteral("api_error")) status = 500;
            // The API's own message comes without a kind; a sentence of
            // AnthropicMessages (the stream ended early) brings its own.
            const bool apiWords = claude.errorMessage.kind() == UiErrorKind::None;
            const QString providerWords = apiWords
                ? claude.errorType + QLatin1Char(' ') + claude.errorMessage.english()
                : claude.errorType;
            if (status > 0) {
                emit errorOccurred(AiError::http(
                    UiText::translate("AiClient", "Claude stopped mid-answer (%1, HTTP %2): %3 Please try again.")
                        .arg(claude.errorType).arg(status).arg(claude.errorMessage),
                    status, providerWords));
            } else {
                emit errorOccurred(AiError::make(
                    UiText::translate("AiClient", "Claude stopped mid-answer (%1): %2")
                        .arg(claude.errorType).arg(claude.errorMessage),
                    apiWords ? UiErrorKind::Other : claude.errorMessage.kind(), 0, providerWords));
            }
            reply->deleteLater();
            return;
        }

        clearStreamingRetryContext();

        if (claude.stopReason == QStringLiteral("refusal")) {
            emit errorOccurred(AnthropicMessages::refusalMessage(claude));
            reply->deleteLater();
            return;
        }
        // The output token limit cut the answer off - reported like on the
        // non-streamed path. A tool call cut off this way may still parse as
        // a valid, shorter object (never run it), and thinking counts toward
        // the limit, so a small limit can end before any text.
        if (claude.stopReason == QStringLiteral("max_tokens")) {
            emit errorOccurred(anthropicTokenLimitMessage(_anthropicSimpleMode));
            reply->deleteLater();
            return;
        }
        if (claude.text.isEmpty() && claude.toolCalls == 0) {
            emit errorOccurred(AiError::make(
                UiText::translate("AiClient",
                                  "Claude ended without output (stop_reason=%1) - "
                                  "the model returned no text and no tool call.")
                    .arg(claude.stopReason),
                UiErrorKind::EmptyAnswer, 0, claude.stopReason));
            reply->deleteLater();
            return;
        }

        // WHY: see sendStreamingMessages() - the emit re-enters AgentRunner,
        // which may send the next turn synchronously, so per-request state is
        // read out before emitting.
        const bool simple = _anthropicSimpleMode;
        const QString finalContent = claude.text;
        const QJsonObject responseObj = claude.response;
        if (simple)
            emit streamFinished(finalContent, responseObj);
        else
            emit responseReceived(finalContent, responseObj);
        reply->deleteLater();
    });
}

void AiClient::onAnthropicStreamDataAvailable()
{
    if (!_currentReply)
        return;

    _streamBuffer += _currentReply->readAll();
    // An HTTP error answers with one JSON object, not SSE - the finished
    // handler reads it from the buffer.
    if (_currentReply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt() >= 400)
        return;
    const bool finished = _currentReply->isFinished();

    while (true) {
        // Events end with a blank line; tolerate CRLF like the other parsers.
        int idx = _streamBuffer.indexOf("\n\n");
        int sep = 2;
        const int crIdx = _streamBuffer.indexOf("\r\n\r\n");
        if (crIdx >= 0 && (idx < 0 || crIdx < idx)) {
            idx = crIdx;
            sep = 4;
        }
        QByteArray chunk;
        if (idx < 0) {
            if (!finished || _streamBuffer.trimmed().isEmpty())
                break;
            chunk = _streamBuffer;
            _streamBuffer.clear();
        } else {
            chunk = _streamBuffer.left(idx);
            _streamBuffer.remove(0, idx + sep);
        }

        // The `event:` line repeats the type that the JSON carries - only
        // the data lines matter.
        QByteArray payload;
        for (const QByteArray &line : chunk.split('\n')) {
            const QByteArray trimmed = line.trimmed();
            if (!trimmed.startsWith("data:"))
                continue;
            if (!payload.isEmpty())
                payload += '\n';
            payload += trimmed.mid(5).trimmed();
        }
        if (payload.isEmpty())
            continue;
        const QJsonDocument doc = QJsonDocument::fromJson(payload);
        if (!doc.isObject())
            continue;

        const QList<AnthropicMessages::StreamEvent> events = _anthropicStream.consume(doc.object());
        for (const AnthropicMessages::StreamEvent &e : events) {
            switch (e.kind) {
            case AnthropicMessages::StreamEvent::Text:
                _streamContent += e.text;
                emit streamDelta(e.text);
                if (_streamHasTools)
                    emit streamAssistantTextDelta(e.text);
                break;
            case AnthropicMessages::StreamEvent::Reasoning:
                _streamReasoning += e.text;
                emit streamReasoningDelta(e.text);
                break;
            case AnthropicMessages::StreamEvent::ToolStarted:
                emit streamToolCallStarted(e.id, e.text);
                break;
            case AnthropicMessages::StreamEvent::ToolArgs:
                emit streamToolCallArgsDelta(e.id, e.text);
                break;
            case AnthropicMessages::StreamEvent::ToolDone:
                emit streamToolCallArgsDone(e.id);
                break;
            }
        }
    }
}

// =============================================================================
// ChatGPT plan ("chatgpt") - the streamed Responses API with the account's token
// =============================================================================
//
// The wire format lives in ChatGptResponses; this part does the network side.
// Rules that set it apart from the API-key OpenAI path:
//   * always POST <ChatGpt::apiBaseUrl()>/responses with "stream": true - the
//     configurable base URL is never used, so the bearer cannot reach another
//     host; no Chat Completions, no non-streamed fallback, no streaming
//     blocklist;
//   * the bearer comes from ChatGpt::credentials() for every attempt (refreshed
//     there when due); it is set only in the Authorization header and is never
//     logged;
//   * success only on response.completed; response.failed (also mid-stream),
//     response.incomplete and a stream without a terminal event are failures;
//   * HTTP 401 refreshes once and replays; the usage limit pauses the plan and
//     is never retried; nothing is replayed once output reached the UI.

void AiClient::sendChatGpt(const QJsonArray &messages, const QJsonArray &tools,
                           ChatGptEmit mode, bool liveSignals)
{
    if (_currentReply || _awaitingChatGptToken) {
        emit errorOccurred(requestInProgressError());
        return;
    }

    ChatGpt::CredentialProvider *cred = ChatGpt::credentials();
    if (!cred || !cred->isSignedIn()) {
        emit errorOccurred(ChatGptResponses::planError(UiText::translate(
            "AiClient", "ChatGPT plan - not signed in. Sign in with ChatGPT in Settings > MidiPilot AI.")));
        return;
    }
    if (!cred->hasPlanScope()) {
        emit errorOccurred(ChatGptResponses::planError(UiText::translate(
            "AiClient", "ChatGPT plan - plan usage was not granted for this sign-in. Grant access "
                        "in Settings > MidiPilot AI.")));
        return;
    }
    if (_model.trimmed().isEmpty()) {
        emit errorOccurred(AiError::make(
            UiText::translate("AiClient", "No model selected for the ChatGPT plan. Pick one of your "
                                          "plan's models in Settings > MidiPilot AI."),
            UiErrorKind::Other));
        return;
    }
    if (cred->planPaused()) {
        // Paused after the usage limit until the user resumes: no request
        // goes out, and the panel offers its actions again.
        const ChatGptResponses::ErrorInfo limit = ChatGptResponses::classify(
            429, QJsonObject{{QStringLiteral("code"),
                              QStringLiteral("subscription_sharing_usage_limit_exceeded")}});
        logApi(QStringLiteral("[CHATGPT-PAUSED] plan paused after the usage limit - not sent"));
        emit planEvent(static_cast<int>(ChatGpt::PlanEvent::LimitReached), QStringLiteral("paused"));
        emit errorOccurred(limit.error);
        return;
    }

    _sendGeneration++; // supersedes any pending auto-retry
    _isTestRequest = false;
    _useResponsesApi = false;
    _useAnthropicApi = false;
    _hasToolsInRequest = !tools.isEmpty();
    _retryCount = 0;
    _userCancelled = false;
    clearStreamingRetryContext();

    ChatGptResponses::Options options;
    options.model = _model;
    // Only families known to reason get a reasoning object; an unknown plan
    // slug gets none rather than a field it might reject.
    if (isOpenAiReasoningFamily(_model)) {
        QString effort;
        if (!_nextReasoningEffortOverride.isEmpty())
            effort = _nextReasoningEffortOverride; // Phase 31 one-shot override
        else if (_thinkingEnabled)
            effort = _reasoningEffort;
        else
            effort = tools.isEmpty() ? QStringLiteral("low") : QStringLiteral("medium");
        options.effort = reasoningEffortForModel(_model, effort);
    }
    options.sequentialTools = _nextForceSequentialTools;
    options.promptCacheKey = promptCacheKeyForRequest(_model, !tools.isEmpty());

    _cg = ChatGptRequest();
    _cg.active = true;
    _cg.generation = _sendGeneration;
    _cg.body = ChatGptResponses::requestBody(messages, tools, options);
    _cg.mode = mode;
    _cg.liveSignals = liveSignals;
    _cg.hasTools = !tools.isEmpty();

    logInstructionProfileState(QStringLiteral("CHATGPT"), _model, messages);
    logAttachmentSummary(QStringLiteral("CHATGPT-REQ"), messages);
    requestChatGptToken();
}

void AiClient::requestChatGptToken()
{
    ChatGpt::CredentialProvider *cred = ChatGpt::credentials();
    if (!cred) {
        failChatGpt(ChatGptResponses::planError(UiText::translate(
            "AiClient", "ChatGPT plan - not signed in. Sign in with ChatGPT in Settings > MidiPilot AI.")));
        return;
    }
    const quint64 gen = _cg.generation;
    _awaitingChatGptToken = true;
    // Delivered queued and dropped with this object; a cancel or a new send
    // meanwhile bumps the generation and the token is not used.
    cred->requestAccessToken(this, [this, gen](const ChatGpt::TokenResult &result) {
        if (!_cg.active || gen != _cg.generation || gen != _sendGeneration)
            return;
        _awaitingChatGptToken = false;
        if (result.accessToken.isEmpty()) {
            logApi(QStringLiteral("[CHATGPT-TOKEN] no access token (reauth=%1)")
                       .arg(result.reauthRequired ? QStringLiteral("yes") : QStringLiteral("no")));
            if (result.reauthRequired) {
                failChatGpt(ChatGptResponses::planError(UiText::translate(
                                "AiClient", "ChatGPT plan - your sign-in has expired. Sign in again in Settings > "
                                            "MidiPilot AI.")),
                            static_cast<int>(ChatGpt::PlanEvent::ReauthRequired),
                            QStringLiteral("token"));
            } else if (result.error.isEmpty()) {
                failChatGpt(AiError::make(
                    UiText::translate("AiClient", "Couldn't reach the ChatGPT sign-in service. Please check "
                                                  "your internet connection."),
                    UiErrorKind::Network));
            } else {
                // The credential provider sets the kind where it detects the failure.
                const UiErrorKind kind = result.error.kind() == UiErrorKind::None
                    ? UiErrorKind::Other : result.error.kind();
                failChatGpt(AiError::make(result.error, kind, result.error.httpStatus()));
            }
            return;
        }
        postChatGpt(result.accessToken);
    });
}

void AiClient::postChatGpt(const QString &accessToken)
{
    _cg.tokenUsed = accessToken;
    const QByteArray data = QJsonDocument(_cg.body).toJson(QJsonDocument::Compact);

    QNetworkRequest request{QUrl(ChatGpt::apiBaseUrl() + QStringLiteral("/responses"))};
    request.setHeader(QNetworkRequest::ContentTypeHeader, QStringLiteral("application/json"));
    request.setRawHeader("Accept", "text/event-stream");
    // The bearer lives only in this header - never in a URL, the log or a text.
    request.setRawHeader("Authorization", QByteArray("Bearer ") + accessToken.toUtf8());
    // An inactivity timeout: reasoning models can think for minutes between events.
    request.setTransferTimeout(600000);
    // Never follow a redirect: it would carry the bearer to whatever host the
    // Location names. A 3xx is reported as an error in onChatGptFinished().
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute,
                         QNetworkRequest::ManualRedirectPolicy);

    logApi(QStringLiteral("[CHATGPT-REQ] model=%1 tools=%2 retry=%3 refreshed=%4 degraded=%5 body=%6")
               .arg(_cg.body.value(QStringLiteral("model")).toString(),
                    _cg.hasTools ? QStringLiteral("yes") : QStringLiteral("no"),
                    QString::number(_cg.retryCount),
                    _cg.did401Retry ? QStringLiteral("yes") : QStringLiteral("no"),
                    _cg.dropRetryDone ? QStringLiteral("yes") : QStringLiteral("no"),
                    QString::fromUtf8(data.left(4000))));

    _isStreaming = true;
    _streamHasTools = _cg.hasTools;
    _streamBuffer.clear();
    _streamContent.clear();
    _streamReasoning.clear();
    _streamToolCalls.clear();
    _cgStream = ChatGptResponses::StreamAccumulator();
    _userCancelled = false; // a new request supersedes any earlier Stop

    _currentReply = _manager->post(request, data);
    disconnect(_manager, &QNetworkAccessManager::finished, this, &AiClient::onReplyFinished);
    QNetworkReply *reply = _currentReply;
    // Plain member functions behind lambdas (not slots): test targets that shim
    // AiClient's slots need no new shims.
    connect(reply, &QNetworkReply::readyRead, this, [this, reply]() {
        if (_currentReply == reply)
            onChatGptStreamData();
    });
    connect(reply, &QNetworkReply::finished, this, [this, reply]() { onChatGptFinished(reply); });
}

void AiClient::onChatGptStreamData()
{
    QNetworkReply *reply = _currentReply;
    if (!reply)
        return;

    _streamBuffer += reply->readAll();
    // An HTTP error answers with one JSON object, not SSE, and a redirect is
    // not followed - the finished handler reads either from the buffer.
    if (reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt() >= 300)
        return;
    const bool finished = reply->isFinished();

    while (true) {
        // Events end with a blank line; tolerate CRLF like the other parsers.
        int idx = _streamBuffer.indexOf("\n\n");
        int sep = 2;
        const int crIdx = _streamBuffer.indexOf("\r\n\r\n");
        if (crIdx >= 0 && (idx < 0 || crIdx < idx)) {
            idx = crIdx;
            sep = 4;
        }
        QByteArray chunk;
        if (idx < 0) {
            if (!finished || _streamBuffer.trimmed().isEmpty())
                break;
            chunk = _streamBuffer;
            _streamBuffer.clear();
        } else {
            chunk = _streamBuffer.left(idx);
            _streamBuffer.remove(0, idx + sep);
        }

        QString eventType;
        QByteArray payload;
        for (const QByteArray &line : chunk.split('\n')) {
            const QByteArray t = line.trimmed();
            if (t.startsWith("event:")) {
                eventType = QString::fromUtf8(t.mid(6).trimmed());
            } else if (t.startsWith("data:")) {
                if (!payload.isEmpty())
                    payload += '\n';
                payload += t.mid(5).trimmed();
            }
        }
        if (payload.isEmpty() || payload == "[DONE]")
            continue;
        const QJsonDocument doc = QJsonDocument::fromJson(payload);
        if (!doc.isObject())
            continue;

        const QList<ChatGptResponses::StreamEvent> events = _cgStream.consume(eventType, doc.object());
        for (const ChatGptResponses::StreamEvent &e : events) {
            switch (e.kind) {
            case ChatGptResponses::StreamEvent::Text:
                _streamContent += e.text;
                if (_cg.liveSignals) {
                    emit streamDelta(e.text);
                    if (_streamHasTools)
                        emit streamAssistantTextDelta(e.text);
                }
                break;
            case ChatGptResponses::StreamEvent::Reasoning:
                _streamReasoning += e.text;
                if (_cg.liveSignals)
                    emit streamReasoningDelta(e.text);
                break;
            case ChatGptResponses::StreamEvent::ToolStarted:
                if (_cg.liveSignals)
                    emit streamToolCallStarted(e.id, e.text);
                break;
            case ChatGptResponses::StreamEvent::ToolArgs:
                if (_cg.liveSignals)
                    emit streamToolCallArgsDelta(e.id, e.text);
                break;
            case ChatGptResponses::StreamEvent::ToolDone:
                if (_cg.liveSignals)
                    emit streamToolCallArgsDone(e.id);
                break;
            }
            // WHY: a slot reached from these signals can cancel this request
            // or start the next one; nothing more of this stream may reach it.
            if (_currentReply != reply)
                return;
        }
    }
}

void AiClient::onChatGptFinished(QNetworkReply *sentReply)
{
    // Drain the socket and parse a last event that arrived without its
    // closing blank line.
    if (_currentReply == sentReply)
        onChatGptStreamData();
    QNetworkReply *reply = _currentReply;
    // WHY: cancelRequest() takes, disconnects and deletes the reply; a slot
    // reached from the last events may even have started the next request.
    if (!reply || reply != sentReply)
        return;
    _currentReply = nullptr;
    _isStreaming = false;
    connect(_manager, &QNetworkAccessManager::finished, this, &AiClient::onReplyFinished,
            Qt::UniqueConnection);

    const int status = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
    const QNetworkReply::NetworkError netError = reply->error();
    const QString netErrorString = reply->errorString();
    const int retryAfterMs = parseRetryAfterMs(reply);
    QByteArray raw = _streamBuffer;
    raw += reply->readAll();
    _streamBuffer.clear();
    reply->deleteLater();

    if (netError == QNetworkReply::OperationCanceledError) {
        logApi(QStringLiteral("[CHATGPT-CANCEL]"));
        _cg = ChatGptRequest();
        _awaitingChatGptToken = false;
        _streamHasTools = false;
        emitStreamTransferTimeout(); // STREAMSILENT-001
        return;
    }

    if (status >= 400) {
        QJsonObject errorBody;
        const QJsonDocument errDoc = QJsonDocument::fromJson(raw.trimmed());
        if (errDoc.isObject())
            errorBody = errDoc.object();
        const ChatGptResponses::ErrorInfo info =
            ChatGptResponses::classify(status, redactedErrorObject(errorBody));
        logApi(QStringLiteral("[CHATGPT-ERR] http=%1 error_code=%2 param=%3 body=%4")
                   .arg(status)
                   .arg(redactForOutput(info.code), redactForOutput(info.param),
                        redactForOutput(QString::fromUtf8(raw.left(800)))));
        handleChatGptError(info, retryAfterMs, /*sawOutput=*/false);
        return;
    }
    if (status >= 300) {
        // Redirects are not followed (the bearer must stay on the API host),
        // and the API does not redirect: report it, never retry it.
        logApi(QStringLiteral("[CHATGPT-ERR] http=%1 redirect not followed").arg(status));
        failChatGpt(AiError::http(
            UiText::translate("AiClient", "The ChatGPT plan API answered with an unexpected redirect (HTTP %1). "
                                          "The request was not sent on.")
                .arg(status),
            status));
        return;
    }

    const bool sawOutput = _cgStream.sawOutput();
    if (netError != QNetworkReply::NoError) {
        logApi(QStringLiteral("[CHATGPT-NETERR] http=%1 output=%2 reply=%3")
                   .arg(status)
                   .arg(sawOutput ? QStringLiteral("yes") : QStringLiteral("no"),
                        redactForOutput(netErrorString)));
        if (sawOutput) {
            // Text or a tool call may already be on screen: the agent loop or
            // MidiPilot's self-heal decide about a replay, not this client.
            failChatGpt(ChatGptResponses::interruptedError());
            return;
        }
        const bool transientNet = netError == QNetworkReply::TimeoutError
                                  || netError == QNetworkReply::TemporaryNetworkFailureError
                                  || netError == QNetworkReply::ProxyTimeoutError
                                  || netError == QNetworkReply::RemoteHostClosedError
                                  || netError == QNetworkReply::NetworkSessionFailedError;
        if (transientNet && scheduleChatGptRetry(1000, -1, QStringLiteral("network")))
            return;
        if (netError == QNetworkReply::HostNotFoundError
            || netError == QNetworkReply::ConnectionRefusedError) {
            failChatGpt(AiError::make(
                UiText::translate("AiClient", "Unable to connect to the ChatGPT plan API. Please check your "
                                              "internet connection."),
                UiErrorKind::Network));
        } else {
            const QString qtWords = redactForOutput(netErrorString);
            failChatGpt(AiError::make(
                UiText::translate("AiClient", "Network error talking to the ChatGPT plan API: %1").arg(qtWords),
                UiErrorKind::Network, 0, qtWords));
        }
        return;
    }

    const ChatGptResponses::Result r = _cgStream.finish();
    if (!_streamReasoning.isEmpty()) {
        logApi(QStringLiteral("[CHATGPT-REASONING] %1 chars: %2")
                   .arg(_streamReasoning.size())
                   .arg(_streamReasoning));
    }
    logApi(QStringLiteral("[CHATGPT-DONE] completed=%1 failed=%2 incomplete=%3 chars=%4 "
                          "toolCalls=%5 in=%6 out=%7 error_code=%8 reason=%9")
               .arg(r.completed ? QStringLiteral("yes") : QStringLiteral("no"),
                    r.failed ? QStringLiteral("yes") : QStringLiteral("no"),
                    r.incomplete ? QStringLiteral("yes") : QStringLiteral("no"))
               .arg(r.text.size())
               .arg(r.toolCalls)
               .arg(r.usage.value(QStringLiteral("input_tokens")).toInt())
               .arg(r.usage.value(QStringLiteral("output_tokens")).toInt())
               .arg(redactForOutput(r.failureCode), r.incompleteReason));

    if (r.failed) {
        // response.failed or an error event - the usage limit may arrive this
        // way mid-stream.
        QJsonObject e;
        e[QStringLiteral("code")] = r.failureCode;
        e[QStringLiteral("message")] = r.failureMessage;
        if (!r.failureParam.isEmpty())
            e[QStringLiteral("param")] = r.failureParam;
        handleChatGptError(ChatGptResponses::classify(0, redactedErrorObject(e)), -1, sawOutput);
        return;
    }
    if (r.incomplete) {
        AiError error;
        if (r.incompleteReason == QStringLiteral("max_output_tokens")) {
            error = anthropicTokenLimitMessage(!_cg.hasTools);
        } else if (r.incompleteReason == QStringLiteral("content_filter")) {
            error = AiError::make(
                UiText::translate("AiClient", "The model stopped its answer (content filter)."),
                UiErrorKind::Other);
        } else {
            const QString reason = redactForOutput(r.incompleteReason);
            error = AiError::make(
                UiText::translate("AiClient", "The ChatGPT plan answer ended incomplete (%1).")
                    .arg(reason.isEmpty() ? UiText::translate("AiClient", "no reason given")
                                          : UiText::verbatim(reason)),
                UiErrorKind::Other, 0, reason);
        }
        failChatGpt(error);
        return;
    }
    if (!r.completed) {
        // Neither completed nor failed: the connection closed early.
        if (!sawOutput && scheduleChatGptRetry(1000, -1, QStringLiteral("interrupted")))
            return;
        failChatGpt(ChatGptResponses::interruptedError());
        return;
    }
    if (r.text.isEmpty() && r.toolCalls == 0) {
        failChatGpt(AiError::make(
            UiText::translate("AiClient", "The ChatGPT plan answer ended without output - the model returned "
                                          "no text and no tool call."),
            UiErrorKind::EmptyAnswer));
        return;
    }

    // Local counters of this app only (today / this week in the account card).
    if (ChatGpt::CredentialProvider *cred = ChatGpt::credentials()) {
        cred->recordUsage(r.usage.value(QStringLiteral("input_tokens")).toVariant().toLongLong(),
                          r.usage.value(QStringLiteral("output_tokens")).toVariant().toLongLong());
    }
    const QJsonObject message = r.response.value(QStringLiteral("choices")).toArray()
                                    .first().toObject().value(QStringLiteral("message")).toObject();
    for (const QJsonValue &tcVal : message.value(QStringLiteral("tool_calls")).toArray()) {
        const QJsonObject fn = tcVal.toObject().value(QStringLiteral("function")).toObject();
        logApi(QStringLiteral("[CHATGPT-TOOLCALL] id=%1 name=%2 args=%3")
                   .arg(tcVal.toObject().value(QStringLiteral("id")).toString(),
                        fn.value(QStringLiteral("name")).toString(),
                        fn.value(QStringLiteral("arguments")).toString()));
    }

    // WHY: see sendStreamingMessages() - the emit re-enters AgentRunner, which
    // may send the next turn synchronously, so the request state is reset and
    // everything needed is copied out before emitting.
    const ChatGptEmit mode = _cg.mode;
    const bool live = _cg.liveSignals;
    const QString finalContent = r.text;
    const QJsonObject responseObj = r.response;
    const QString reasoning = r.reasoning;
    _cg = ChatGptRequest();
    _awaitingChatGptToken = false;
    _streamHasTools = false;

    if (!live && !reasoning.isEmpty())
        emit streamReasoningDelta(reasoning); // as the non-streamed path does
    if (mode == ChatGptEmit::StreamFinished)
        emit streamFinished(finalContent, responseObj);
    else
        emit responseReceived(finalContent, responseObj);
}

void AiClient::handleChatGptError(const ChatGptResponses::ErrorInfo &info, int retryAfterMs,
                                  bool sawOutput)
{
    using Kind = ChatGptResponses::ErrorKind;
    ChatGpt::CredentialProvider *cred = ChatGpt::credentials();

    switch (info.kind) {
    case Kind::Unauthorized:
        // Several parallel 401s with the same token cause one refresh:
        // reportUnauthorized() invalidates only a token that is still current.
        if (!_cg.did401Retry && !sawOutput && cred) {
            _cg.did401Retry = true;
            cred->reportUnauthorized(_cg.tokenUsed);
            _cg.tokenUsed.clear();
            logApi(QStringLiteral("[CHATGPT-401] access token rejected - refreshing once"));
            requestChatGptToken();
            return;
        }
        if (cred)
            cred->reportPlanEvent(ChatGpt::PlanEvent::ReauthRequired, QStringLiteral("401"));
        failChatGpt(info.error, static_cast<int>(ChatGpt::PlanEvent::ReauthRequired),
                    QStringLiteral("401"));
        return;

    case Kind::Unsupported:
        // One logged drop-and-resend for an optional field the plan does not
        // take; anything else is reported.
        if (!_cg.dropRetryDone && !sawOutput && ChatGptResponses::dropParam(_cg.body, info.param)) {
            _cg.dropRetryDone = true;
            logApi(QStringLiteral("[CHATGPT-DEGRADE] dropping unsupported field \"%1\" and "
                                  "sending once more").arg(info.param));
            requestChatGptToken();
            return;
        }
        if (cred)
            cred->reportPlanEvent(ChatGpt::PlanEvent::Unsupported, info.param);
        failChatGpt(info.error, static_cast<int>(ChatGpt::PlanEvent::Unsupported), info.param);
        return;

    case Kind::PlanLimit:
        // Pause plan-funded requests until the user resumes; no reset time is
        // inferred and nothing switches to the API key on its own.
        if (cred) {
            // Report first: the account may pause itself on the event, and the
            // explicit pause then changes nothing (one state change, one signal).
            cred->reportPlanEvent(ChatGpt::PlanEvent::LimitReached, info.code);
            cred->setPlanPaused(true);
        }
        failChatGpt(info.error, static_cast<int>(ChatGpt::PlanEvent::LimitReached), info.code);
        return;

    case Kind::NotEligible:
        if (cred)
            cred->reportPlanEvent(ChatGpt::PlanEvent::NotEligible, info.code);
        failChatGpt(info.error, static_cast<int>(ChatGpt::PlanEvent::NotEligible), info.code);
        return;

    case Kind::PlanUnavailable:
    case Kind::RateLimited:
    case Kind::Transient:
        if (!sawOutput && scheduleChatGptRetry(info.baseDelayMs, retryAfterMs, info.code))
            return;
        if (info.kind == Kind::PlanUnavailable) {
            if (cred)
                cred->reportPlanEvent(ChatGpt::PlanEvent::Unavailable, info.code);
            failChatGpt(info.error, static_cast<int>(ChatGpt::PlanEvent::Unavailable), info.code);
            return;
        }
        failChatGpt(info.error);
        return;

    case Kind::Interrupted:
    case Kind::Incomplete:
    case Kind::Other:
        break;
    }
    failChatGpt(info.error);
}

bool AiClient::scheduleChatGptRetry(int baseDelayMs, int retryAfterMs, const QString &why)
{
    // Same budget as the non-streamed path: three retries, a Retry-After
    // honoured up to 20 s - a longer wait is reported instead of sat through.
    const int kMaxRetries = 3;
    const int kMaxAutoRetryDelayMs = 20000;
    if (_cg.retryCount >= kMaxRetries)
        return false;
    int delayMs = qMax(250, baseDelayMs) << _cg.retryCount;
    if (retryAfterMs >= 0)
        delayMs = retryAfterMs;
    if (delayMs > kMaxAutoRetryDelayMs)
        return false;
    delayMs += static_cast<int>(QRandomGenerator::global()->bounded(400)); // jitter

    _cg.retryCount++;
    _awaitingChatGptToken = true; // still in progress during the wait
    const int waitSec = (delayMs + 999) / 1000;
    logApi(QStringLiteral("[CHATGPT-RETRY] %1/%2 in %3ms (%4)")
               .arg(_cg.retryCount).arg(kMaxRetries).arg(delayMs)
               .arg(redactForOutput(why)));
    const quint64 gen = _cg.generation;
    QTimer::singleShot(delayMs, this, [this, gen]() {
        if (!_cg.active || gen != _cg.generation || gen != _sendGeneration)
            return;
        requestChatGptToken();
    });
    emit retrying(UiText::translate("AiClient", "ChatGPT plan busy - retrying in %1 s (%2/%3)...")
                      .arg(waitSec).arg(_cg.retryCount).arg(kMaxRetries));
    return true;
}

void AiClient::failChatGpt(const AiError &error, int planEventKind, const QString &detail)
{
    // Reset BEFORE emitting: a receiver may send the next request at once.
    _cg = ChatGptRequest();
    _awaitingChatGptToken = false;
    _streamHasTools = false;
    // The texts the error quotes were redacted where they came in
    // (redactedErrorObject(), the network error text, the finish reason).
    logApi(QStringLiteral("[CHATGPT-FAIL] ") + redactForOutput(error.message.english()));
    if (planEventKind >= 0)
        emit planEvent(planEventKind, redactForOutput(detail));
    emit errorOccurred(error);
}

QJsonObject AiClient::redactedErrorObject(const QJsonObject &errorBody) const
{
    auto redactFields = [this](QJsonObject object) {
        for (const char *field : {"message", "code", "param", "type"}) {
            const QString key = QLatin1String(field);
            if (object.value(key).isString())
                object[key] = redactForOutput(object.value(key).toString());
        }
        return object;
    };
    QJsonObject out = redactFields(errorBody);
    if (out.value(QStringLiteral("error")).isObject())
        out[QStringLiteral("error")] = redactFields(out.value(QStringLiteral("error")).toObject());
    return out;
}

void AiClient::onChatGptSignedOut()
{
    // Only a request that runs on the plan; anything else is not affected.
    const bool planRequest = _cg.active || (isChatGptProvider(_provider) && isBusy());
    if (!planRequest)
        return;
    const bool wasTest = _isTestRequest && !_cg.active;
    cancelRequest();
    logApi(QStringLiteral("[CHATGPT-SIGNOUT] request stopped - signed out"));
    // A plan error: terminal, nothing retries it.
    if (wasTest)
        emit connectionTestResult(false, tr("Signed out of ChatGPT - the test was stopped."));
    else
        emit errorOccurred(ChatGptResponses::planError(UiText::translate(
            "AiClient", "ChatGPT plan - the request was stopped because you signed out of ChatGPT.")));
}

void AiClient::chatGptTestConnection()
{
    ChatGpt::CredentialProvider *cred = ChatGpt::credentials();
    if (!cred || !cred->isSignedIn()) {
        emit connectionTestResult(false, tr("Not signed in with ChatGPT. Use \"Continue with "
                                            "ChatGPT\" first."));
        return;
    }
    if (!cred->hasPlanScope()) {
        emit connectionTestResult(false, tr("Signed in, but plan usage was not granted for "
                                            "MidiEditor AI. Grant access in the account card."));
        return;
    }
    if (_currentReply || _awaitingChatGptToken) {
        emit connectionTestResult(false, tr("A request is already in progress."));
        return;
    }

    _sendGeneration++; // supersedes any pending auto-retry
    _isTestRequest = true;
    _userCancelled = false;
    const quint64 gen = _sendGeneration;
    _awaitingChatGptToken = true;
    cred->requestAccessToken(this, [this, gen](const ChatGpt::TokenResult &result) {
        if (gen != _sendGeneration)
            return;
        _awaitingChatGptToken = false;
        if (result.accessToken.isEmpty()) {
            emit connectionTestResult(false, result.reauthRequired
                ? tr("Your ChatGPT sign-in has expired. Sign in again.")
                : (result.error.isEmpty() ? tr("Couldn't reach the ChatGPT sign-in service.")
                                          : redactForOutput(result.error.display())));
            return;
        }
        chatGptProbeModels(result.accessToken, false);
    });
}

void AiClient::chatGptProbeModels(const QString &accessToken, bool after401)
{
    QNetworkRequest request{QUrl(ChatGpt::apiBaseUrl() + QStringLiteral("/models"))};
    request.setRawHeader("Authorization", QByteArray("Bearer ") + accessToken.toUtf8());
    request.setTransferTimeout(15000);
    // The bearer must not follow a redirect to another host; a 3xx fails the test.
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute,
                         QNetworkRequest::ManualRedirectPolicy);
    logApi(QStringLiteral("[CHATGPT-TEST] listing the plan's models"));

    const quint64 gen = _sendGeneration;
    // Like the streamed paths: this reply is finished by its own handler, so
    // the manager-wide onReplyFinished stays out of it.
    _isStreaming = true;
    _userCancelled = false;
    _currentReply = _manager->get(request);
    disconnect(_manager, &QNetworkAccessManager::finished, this, &AiClient::onReplyFinished);
    QNetworkReply *reply = _currentReply;
    connect(reply, &QNetworkReply::finished, this, [this, reply, accessToken, after401, gen]() {
        if (_currentReply != reply)
            return; // cancelled: cancelRequest() restored the state
        _currentReply = nullptr;
        _isStreaming = false;
        connect(_manager, &QNetworkAccessManager::finished, this, &AiClient::onReplyFinished,
                Qt::UniqueConnection);
        const int status = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        const QNetworkReply::NetworkError netError = reply->error();
        const QString netErrorString = reply->errorString();
        const QByteArray body = reply->readAll();
        reply->deleteLater();

        if (netError == QNetworkReply::OperationCanceledError) {
            if (!_userCancelled)
                emit connectionTestResult(false, tr("Connection test timed out."));
            _userCancelled = false;
            return;
        }
        if (status == 401 && !after401) {
            if (ChatGpt::CredentialProvider *cred = ChatGpt::credentials()) {
                cred->reportUnauthorized(accessToken);
                _awaitingChatGptToken = true;
                cred->requestAccessToken(this, [this, gen](const ChatGpt::TokenResult &result) {
                    if (gen != _sendGeneration)
                        return;
                    _awaitingChatGptToken = false;
                    if (result.accessToken.isEmpty()) {
                        emit connectionTestResult(false,
                            tr("Your ChatGPT sign-in has expired. Sign in again."));
                        return;
                    }
                    chatGptProbeModels(result.accessToken, true);
                });
                return;
            }
        }
        if (status >= 400) {
            QJsonObject errorBody;
            const QJsonDocument doc = QJsonDocument::fromJson(body);
            if (doc.isObject())
                errorBody = doc.object();
            const ChatGptResponses::ErrorInfo info =
                ChatGptResponses::classify(status, redactedErrorObject(errorBody));
            logApi(QStringLiteral("[CHATGPT-TEST] http=%1 error_code=%2")
                       .arg(status).arg(redactForOutput(info.code)));
            emit connectionTestResult(false, redactForOutput(info.error.message.display()));
            return;
        }
        if (status >= 300) {
            logApi(QStringLiteral("[CHATGPT-TEST] http=%1 redirect not followed").arg(status));
            emit connectionTestResult(false, tr("The ChatGPT plan API answered with an unexpected "
                                                "redirect (HTTP %1).").arg(status));
            return;
        }
        if (netError != QNetworkReply::NoError) {
            emit connectionTestResult(false, tr("Unable to reach the ChatGPT plan API: %1")
                                                 .arg(redactForOutput(netErrorString)));
            return;
        }

        const QJsonObject root = QJsonDocument::fromJson(body).object();
        const QJsonArray models = root.contains(QStringLiteral("models"))
            ? root.value(QStringLiteral("models")).toArray()
            : root.value(QStringLiteral("data")).toArray();
        int listed = 0;
        for (const QJsonValue &v : models) {
            if (v.toObject().value(QStringLiteral("visibility")).toString() == QStringLiteral("list"))
                ++listed;
        }
        logApi(QStringLiteral("[CHATGPT-TEST] ok models=%1").arg(listed));
        emit connectionTestResult(true, listed > 0
            ? tr("Signed in - %n model(s) available on your plan.", nullptr, int(listed))
            : tr("Signed in, but your plan lists no models for MidiEditor AI."));
    });
}
