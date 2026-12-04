#include "ModelListFetcher.h"

#include "AiProviderIds.h"
#include "ChatGptCredentials.h"
#include "HuggingFace.h"
#include "SecretRedactor.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonValue>
#include <QLocale>
#include <QNetworkRequest>
#include <QRegularExpression>
#include <QStringList>
#include <QUrl>
#include <QUrlQuery>

#include <algorithm>

ModelListFetcher::ModelListFetcher(QObject *parent)
    : QObject(parent), _manager(new QNetworkAccessManager(this)), _reply(nullptr)
{
}

QString ModelListFetcher::redactSecrets(const QString &text) const
{
    // Gemini carries the key as a URL query item, and Qt's errorString() (plus
    // some HTTP error bodies) quote the full URL - which put the key straight
    // into the settings page's status label. The rule itself now lives in
    // SecretRedactor.h so AiClient's log and chat-bubble paths apply exactly
    // the same filter (v2.3 review H1).
    return AiSecrets::redactSecrets(text, _apiKey);
}

// WHY: a base URL typed without a scheme ("localhost:8080/v1") is parsed by
// QUrl as scheme "localhost" with an empty host, so model refresh died with
// "Protocol \"localhost\" is unknown" for an endpoint chat was happily using -
// AiClient normalises at its own entry points, the fetcher never did. Same rule
// as AiClient::normalizedBaseUrl(), kept local because this TU is linked on its
// own by test_model_list_fetcher (calling AiClient would drag in its whole
// dependency chain). Empty in, empty out.
static QString normalizedBaseUrl(const QString &baseUrl)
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

void ModelListFetcher::fetch(const QString &provider,
                             const QString &apiKey,
                             const QString &baseUrl,
                             const QString &scope)
{
    _provider = provider;
    _apiKey = apiKey;
    // Default scope = the provider, i.e. exactly the pre-profile behaviour.
    _scope = scope.isEmpty() ? provider : scope;

    // The ChatGPT plan: without a token from the caller, ask the signed-in
    // account for one (refreshed there when due) and fetch once it arrives.
    if (AiProviderIds::isChatGpt(provider) && apiKey.isEmpty()) {
        ChatGpt::CredentialProvider *cred = ChatGpt::credentials();
        if (!cred || !cred->isSignedIn()) {
            emit failed(_scope, tr("Sign in with ChatGPT to load your plan's models"));
            deleteLater();
            return;
        }
        cred->requestAccessToken(this, [this, baseUrl](const ChatGpt::TokenResult &result) {
            if (result.accessToken.isEmpty()) {
                emit failed(_scope, result.reauthRequired
                                        ? tr("Your ChatGPT sign-in has expired. Sign in again.")
                                        : (result.error.isEmpty()
                                               ? tr("Couldn't reach the ChatGPT sign-in service")
                                               : redactSecrets(result.error.display())));
                deleteLater();
                return;
            }
            fetch(_provider, result.accessToken, baseUrl, _scope);
        });
        return;
    }

    QUrl url;
    QNetworkRequest req;

    if (AiProviderIds::isChatGpt(provider)) {
        // Always OpenAI's own API (never a configurable base URL), with the
        // account's access token. The plan's list is its own; the API-key
        // catalogue is never mixed in.
        url = QUrl(ChatGpt::apiBaseUrl() + QStringLiteral("/models"));
        req.setRawHeader("Authorization", QByteArray("Bearer ") + apiKey.toUtf8());
        // A redirect would carry the bearer to the host it names: never follow
        // one; onReplyFinished() reports the 3xx.
        req.setAttribute(QNetworkRequest::RedirectPolicyAttribute,
                         QNetworkRequest::ManualRedirectPolicy);
    } else if (provider == QStringLiteral("openai")) {
        url = QUrl(QStringLiteral("https://api.openai.com/v1/models"));
        req.setRawHeader("Authorization", QByteArray("Bearer ") + apiKey.toUtf8());
    } else if (provider == QStringLiteral("openrouter")) {
        url = QUrl(QStringLiteral("https://openrouter.ai/api/v1/models"));
        if (!apiKey.isEmpty())
            req.setRawHeader("Authorization", QByteArray("Bearer ") + apiKey.toUtf8());
    } else if (provider == QStringLiteral("gemini")) {
        url = QUrl(QStringLiteral("https://generativelanguage.googleapis.com/v1beta/models"));
        QUrlQuery q;
        q.addQueryItem(QStringLiteral("key"), apiKey);
        url.setQuery(q);
    } else if (provider == QStringLiteral("anthropic")) {
        // The list is paged (20 per page by default); one page of the
        // maximum size holds every model.
        url = QUrl(QStringLiteral("https://api.anthropic.com/v1/models"));
        QUrlQuery q;
        q.addQueryItem(QStringLiteral("limit"), QStringLiteral("1000"));
        url.setQuery(q);
        req.setRawHeader("x-api-key", apiKey.toUtf8());
        req.setRawHeader("anthropic-version", "2026-10-21");
    } else if (HuggingFace::isProvider(provider)) {
        // A public list: the token is not sent, so it also loads before one
        // is entered.
        url = QUrl(HuggingFace::apiBaseUrl() + QStringLiteral("/models"));
    } else if (provider == QStringLiteral("ollama")) {
        // Phase 26.2c: use Ollama's native /api/tags (NOT the OpenAI-compat
        // /v1/models, which returns only {id}). /api/tags lists the user's
        // installed models with size + details, so the picker can show real
        // download sizes and flag tool-capable models. The configured base URL
        // is the /v1 compat endpoint (e.g. http://localhost:11434/v1); strip the
        // /v1 suffix to reach the native API root.
        QString host = normalizedBaseUrl(baseUrl);
        if (host.isEmpty())
            host = QStringLiteral("http://localhost:11434");
        if (host.endsWith('/'))
            host.chop(1);
        if (host.endsWith(QStringLiteral("/v1")))
            host.chop(3);
        url = QUrl(host + QStringLiteral("/api/tags"));
        // Local server, normally keyless; forward a key only if the user set one.
        if (!apiKey.isEmpty())
            req.setRawHeader("Authorization", QByteArray("Bearer ") + apiKey.toUtf8());
    } else { // custom
        QString b = normalizedBaseUrl(baseUrl);
        if (b.isEmpty()) {
            emit failed(_scope, tr("No base URL configured for Custom provider"));
            deleteLater();
            return;
        }
        if (b.endsWith('/'))
            b.chop(1);
        url = QUrl(b + QStringLiteral("/models"));
        if (!apiKey.isEmpty())
            req.setRawHeader("Authorization", QByteArray("Bearer ") + apiKey.toUtf8());
    }

    req.setUrl(url);
    req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    _reply = _manager->get(req);
    connect(_reply, &QNetworkReply::finished, this, &ModelListFetcher::onReplyFinished);
}

void ModelListFetcher::onReplyFinished()
{
    if (!_reply) {
        deleteLater();
        return;
    }

    QByteArray body = _reply->readAll();
    QNetworkReply::NetworkError netErr = _reply->error();
    int httpStatus = _reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
    QString netErrStr = _reply->errorString();
    _reply->deleteLater();
    _reply = nullptr;

    if (netErr != QNetworkReply::NoError) {
        emit failed(_scope, tr("Network error: %1").arg(redactSecrets(netErrStr)));
        deleteLater();
        return;
    }
    if (httpStatus == 401 && AiProviderIds::isChatGpt(_provider)) {
        // The next attempt refreshes the token (only if it is still current).
        if (ChatGpt::CredentialProvider *cred = ChatGpt::credentials())
            cred->reportUnauthorized(_apiKey);
    }
    if (httpStatus >= 400) {
        emit failed(_scope, tr("HTTP %1: %2").arg(httpStatus)
                                .arg(redactSecrets(QString::fromUtf8(body.left(200)))));
        deleteLater();
        return;
    }
    if (httpStatus >= 300 && AiProviderIds::isChatGpt(_provider)) {
        // Not followed on purpose (the plan's bearer stays on the API host).
        emit failed(_scope, tr("HTTP %1: unexpected redirect, not followed").arg(httpStatus));
        deleteLater();
        return;
    }

    QJsonDocument doc = QJsonDocument::fromJson(body);
    if (!doc.isObject()) {
        emit failed(_scope, tr("Invalid JSON response"));
        deleteLater();
        return;
    }

    QJsonObject root = doc.object();
    QJsonArray rawArr;
    // The plan's list: { "models": [...] } (read first for it).
    if (AiProviderIds::isChatGpt(_provider) && root.contains(QStringLiteral("models")))
        rawArr = root.value(QStringLiteral("models")).toArray();
    // OpenAI / OpenRouter / Custom shape: { "data": [...] }
    else if (root.contains(QStringLiteral("data")))
        rawArr = root.value(QStringLiteral("data")).toArray();
    // Gemini shape: { "models": [...] }
    else if (root.contains(QStringLiteral("models")))
        rawArr = root.value(QStringLiteral("models")).toArray();

    QJsonArray normalised;
    if (AiProviderIds::isChatGpt(_provider))
        normalised = normaliseChatGpt(rawArr);
    else if (_provider == QStringLiteral("openai"))
        normalised = normaliseOpenAi(rawArr);
    else if (_provider == QStringLiteral("openrouter"))
        normalised = normaliseOpenRouter(rawArr);
    else if (_provider == QStringLiteral("gemini"))
        normalised = normaliseGemini(rawArr);
    else if (_provider == QStringLiteral("anthropic"))
        normalised = normaliseAnthropic(rawArr);
    else if (HuggingFace::isProvider(_provider))
        normalised = normaliseHuggingFace(rawArr);
    else if (_provider == QStringLiteral("ollama"))
        normalised = normaliseOllama(rawArr);
    else
        normalised = normaliseCustom(rawArr);

    if (normalised.isEmpty()) {
        emit failed(_scope, tr("No usable chat models in response"));
        deleteLater();
        return;
    }

    emit finished(_scope, normalised);
    deleteLater();
}

QJsonArray ModelListFetcher::normaliseOpenAi(const QJsonArray &raw) const
{
    static const QRegularExpression keep(
        QStringLiteral("^(gpt-|chatgpt-|o[1-9])"));
    static const QRegularExpression drop(
        QStringLiteral("(embedding|whisper|tts|audio|image|moderation|davinci|babbage|"
                       "dall-e|search|realtime|transcribe|preview-\\d{4}-\\d{2}-\\d{2})"));

    QJsonArray out;
    for (const QJsonValue &v : raw) {
        QJsonObject m = v.toObject();
        QString id = m.value(QStringLiteral("id")).toString();
        if (id.isEmpty())
            continue;
        if (!keep.match(id).hasMatch())
            continue;
        if (drop.match(id).hasMatch())
            continue;

        QJsonObject n;
        n.insert(QStringLiteral("id"), id);
        n.insert(QStringLiteral("displayName"), id);
        n.insert(QStringLiteral("contextWindow"), contextWindowFromId(id));
        n.insert(QStringLiteral("supportsTools"), true);
        n.insert(QStringLiteral("supportsReasoning"),
                 id.startsWith(QStringLiteral("o")) || id.startsWith(QStringLiteral("gpt-5"))
                     || id.startsWith(QStringLiteral("gpt-6")));
        out.append(n);
    }
    return out;
}

QJsonArray ModelListFetcher::normaliseChatGpt(const QJsonArray &raw)
{
    QJsonArray out;
    QStringList seen;
    // Server order is kept: it is the plan's own ordering of its models.
    for (const QJsonValue &v : raw) {
        const QJsonObject m = v.toObject();
        // Only the models the plan lists for apps; hidden ones stay out.
        if (m.value(QStringLiteral("visibility")).toString() != QStringLiteral("list"))
            continue;
        QString id = m.value(QStringLiteral("slug")).toString().trimmed();
        if (id.isEmpty())
            id = m.value(QStringLiteral("id")).toString().trimmed();
        if (id.isEmpty() || seen.contains(id))
            continue;
        seen << id;

        const QString display = m.value(QStringLiteral("display_name")).toString().trimmed();
        int cw = m.value(QStringLiteral("context_window")).toInt(0);
        if (cw <= 0)
            cw = contextWindowFromId(id);
        const QString lower = id.toLower();
        const bool reasoningFamily = lower.startsWith(QStringLiteral("o1"))
                                     || lower.startsWith(QStringLiteral("o3"))
                                     || lower.startsWith(QStringLiteral("o4"))
                                     || lower.startsWith(QStringLiteral("gpt-5"))
                                     || lower.startsWith(QStringLiteral("gpt-6"));

        QJsonObject n;
        n.insert(QStringLiteral("id"), id);
        n.insert(QStringLiteral("displayName"), display.isEmpty() ? id : display);
        n.insert(QStringLiteral("contextWindow"), cw);
        n.insert(QStringLiteral("supportsTools"), true);
        n.insert(QStringLiteral("supportsReasoning"), reasoningFamily);
        out.append(n);
    }
    return out;
}

QJsonArray ModelListFetcher::normaliseOpenRouter(const QJsonArray &raw) const
{
    QJsonArray out;
    for (const QJsonValue &v : raw) {
        QJsonObject m = v.toObject();
        QString id = m.value(QStringLiteral("id")).toString();
        if (id.isEmpty())
            continue;

        // Filter to text->text architectures only
        QJsonObject arch = m.value(QStringLiteral("architecture")).toObject();
        QJsonArray inMods = arch.value(QStringLiteral("input_modalities")).toArray();
        QJsonArray outMods = arch.value(QStringLiteral("output_modalities")).toArray();
        bool hasTextIn = inMods.isEmpty() || inMods.contains(QJsonValue(QStringLiteral("text")));
        bool hasTextOut = outMods.isEmpty() || outMods.contains(QJsonValue(QStringLiteral("text")));
        if (!hasTextIn || !hasTextOut)
            continue;

        QString name = m.value(QStringLiteral("name")).toString();
        int cw = m.value(QStringLiteral("context_length")).toInt(0);
        if (cw <= 0)
            cw = contextWindowFromId(id);

        QJsonObject n;
        n.insert(QStringLiteral("id"), id);
        n.insert(QStringLiteral("displayName"), name.isEmpty() ? id : name);
        n.insert(QStringLiteral("contextWindow"), cw);
        n.insert(QStringLiteral("maxOutputTokens"),
                 m.value(QStringLiteral("top_provider")).toObject()
                     .value(QStringLiteral("max_completion_tokens")).toInt(0));
        n.insert(QStringLiteral("supportsTools"),
                 m.value(QStringLiteral("supported_parameters"))
                     .toArray().contains(QJsonValue(QStringLiteral("tools"))));
        n.insert(QStringLiteral("supportsReasoning"),
                 m.value(QStringLiteral("supported_parameters"))
                     .toArray().contains(QJsonValue(QStringLiteral("reasoning"))));
        out.append(n);
    }
    return out;
}

QJsonArray ModelListFetcher::normaliseGemini(const QJsonArray &raw) const
{
    QJsonArray out;
    for (const QJsonValue &v : raw) {
        QJsonObject m = v.toObject();
        QString fullName = m.value(QStringLiteral("name")).toString(); // e.g. "models/gemini-2.5-pro"
        if (fullName.isEmpty())
            continue;
        QString id = fullName.startsWith(QStringLiteral("models/"))
                         ? fullName.mid(7)
                         : fullName;

        QJsonArray methods = m.value(QStringLiteral("supportedGenerationMethods")).toArray();
        if (!methods.contains(QJsonValue(QStringLiteral("generateContent"))))
            continue;
        if (id.contains(QStringLiteral("embedding"), Qt::CaseInsensitive))
            continue;
        if (id.contains(QStringLiteral("aqa"), Qt::CaseInsensitive))
            continue;

        QString display = m.value(QStringLiteral("displayName")).toString();
        int cw = m.value(QStringLiteral("inputTokenLimit")).toInt(0);
        if (cw <= 0)
            cw = contextWindowFromId(id);

        QJsonObject n;
        n.insert(QStringLiteral("id"), id);
        n.insert(QStringLiteral("displayName"), display.isEmpty() ? id : display);
        n.insert(QStringLiteral("contextWindow"), cw);
        n.insert(QStringLiteral("maxOutputTokens"),
                 m.value(QStringLiteral("outputTokenLimit")).toInt(0));
        n.insert(QStringLiteral("supportsTools"), true);
        n.insert(QStringLiteral("supportsReasoning"),
                 id.contains(QStringLiteral("thinking"), Qt::CaseInsensitive)
                     || id.startsWith(QStringLiteral("gemini-2.5"))
                     || id.startsWith(QStringLiteral("gemini-3")));
        out.append(n);
    }
    return out;
}

QJsonArray ModelListFetcher::normaliseAnthropic(const QJsonArray &raw)
{
    QJsonArray out;
    for (const QJsonValue &v : raw) {
        const QJsonObject m = v.toObject();
        const QString id = m.value(QStringLiteral("id")).toString();
        if (!id.startsWith(QStringLiteral("claude-")))
            continue;
        const QString display = m.value(QStringLiteral("display_name")).toString();
        // max_input_tokens is the context window (since March 2026).
        int cw = m.value(QStringLiteral("max_input_tokens")).toInt(0);
        if (cw <= 0)
            cw = contextWindowFromId(id);

        QJsonObject n;
        n.insert(QStringLiteral("id"), id);
        n.insert(QStringLiteral("displayName"), display.isEmpty() ? id : display);
        n.insert(QStringLiteral("contextWindow"), cw);
        // max_tokens is the model's output limit.
        n.insert(QStringLiteral("maxOutputTokens"), m.value(QStringLiteral("max_tokens")).toInt(0));
        n.insert(QStringLiteral("supportsTools"), true);
        // Thinking (adaptive or with a budget) from the 3.7 generation on;
        // the model ids of 3.5 and older start with "claude-3-".
        n.insert(QStringLiteral("supportsReasoning"),
                 !id.startsWith(QStringLiteral("claude-3-5"))
                     && !id.startsWith(QStringLiteral("claude-3-haiku"))
                     && !id.startsWith(QStringLiteral("claude-3-opus"))
                     && !id.startsWith(QStringLiteral("claude-3-sonnet")));
        out.append(n);
    }
    return out;
}

QJsonArray ModelListFetcher::normaliseOllama(const QJsonArray &raw)
{
    QJsonArray out;
    for (const QJsonValue &v : raw) {
        QJsonObject m = v.toObject();
        // /api/tags uses "name" (e.g. "qwen3.6:latest"); fall back to "model".
        QString id = m.value(QStringLiteral("name")).toString();
        if (id.isEmpty())
            id = m.value(QStringLiteral("model")).toString();
        if (id.isEmpty())
            continue;

        QJsonObject details = m.value(QStringLiteral("details")).toObject();

        // Capabilities may live at the top level or under details depending on
        // the Ollama version; older /api/tags omits them entirely. When absent,
        // default supportsTools=true so Agent Mode isn't falsely blocked (the
        // user can still pick the model; a non-tool model just won't tool-call).
        QJsonArray caps = m.value(QStringLiteral("capabilities")).toArray();
        if (caps.isEmpty())
            caps = details.value(QStringLiteral("capabilities")).toArray();
        bool hasCaps = !caps.isEmpty();

        // When capabilities are known, drop models that can't do chat completion
        // (e.g. embedding models like nomic-embed-text) so they don't clutter the
        // chat-model picker. Without capabilities we can't tell, so keep them.
        if (hasCaps && !caps.contains(QJsonValue(QStringLiteral("completion"))))
            continue;

        bool supportsTools = hasCaps
            ? caps.contains(QJsonValue(QStringLiteral("tools")))
            : true;
        bool supportsReasoning = hasCaps
            && caps.contains(QJsonValue(QStringLiteral("thinking")));

        // Build a readable label: "qwen3.6:latest (36.0B, 22.0 GB)". Use Qt's
        // data-size formatter (SI units, matching how Ollama itself reports size).
        QString paramSize = details.value(QStringLiteral("parameter_size")).toString();
        qint64 bytes = static_cast<qint64>(m.value(QStringLiteral("size")).toDouble());
        QStringList badges;
        if (!paramSize.isEmpty())
            badges << paramSize;
        if (bytes > 0)
            // the label is kept in the model list file: the same in every language
            badges << QLocale::c().formattedDataSize(bytes, 1, QLocale::DataSizeSIFormat);
        QString display = badges.isEmpty()
            ? id
            : QStringLiteral("%1 (%2)").arg(id, badges.join(QStringLiteral(", ")));

        // context_length is only present on some versions; 0 -> fall back to default.
        int cw = details.value(QStringLiteral("context_length")).toInt(0);

        QJsonObject n;
        n.insert(QStringLiteral("id"), id);
        n.insert(QStringLiteral("displayName"), display);
        n.insert(QStringLiteral("contextWindow"), cw);
        n.insert(QStringLiteral("supportsTools"), supportsTools);
        n.insert(QStringLiteral("supportsReasoning"), supportsReasoning);
        out.append(n);
    }
    return out;
}

// The middle value of the positive ones, the lower one of two; 0 without any.
static int lowerMedian(QList<int> values)
{
    values.removeIf([](int v) { return v <= 0; });
    if (values.isEmpty())
        return 0;
    std::sort(values.begin(), values.end());
    return values.at((values.size() - 1) / 2);
}

QJsonArray ModelListFetcher::normaliseHuggingFace(const QJsonArray &raw)
{
    const auto lacksText = [](const QJsonValue &modalities) {
        const QJsonArray arr = modalities.toArray();
        return !arr.isEmpty() && !arr.contains(QJsonValue(QStringLiteral("text")));
    };

    QJsonArray out;
    for (const QJsonValue &v : raw) {
        const QJsonObject m = v.toObject();
        const QString id = m.value(QStringLiteral("id")).toString();
        if (id.isEmpty())
            continue;
        const QJsonObject arch = m.value(QStringLiteral("architecture")).toObject();
        if (lacksText(arch.value(QStringLiteral("input_modalities")))
            || lacksText(arch.value(QStringLiteral("output_modalities"))))
            continue;

        // One entry per inference provider that serves the model. Their limits
        // differ, and the router picks the provider: take a middle value, from
        // the providers that can run the agent's tools when there are any.
        QList<int> contexts, outputs, toolContexts, toolOutputs;
        bool live = false;
        bool tools = false;
        for (const QJsonValue &pv : m.value(QStringLiteral("providers")).toArray()) {
            const QJsonObject p = pv.toObject();
            if (p.value(QStringLiteral("status")).toString() != QStringLiteral("live"))
                continue;
            live = true;
            const int context = p.value(QStringLiteral("context_length")).toInt(0);
            const int output = p.value(QStringLiteral("max_completion_tokens")).toInt(0);
            contexts << context;
            outputs << output;
            if (p.value(QStringLiteral("supports_tools")).toBool()) {
                tools = true;
                toolContexts << context;
                toolOutputs << output;
            }
        }
        if (!live)
            continue;

        const QJsonValue reasoning = m.value(QStringLiteral("reasoning"));
        QJsonObject n;
        n.insert(QStringLiteral("id"), id);
        n.insert(QStringLiteral("displayName"), id);
        // 0 = not stated: the general default applies, never a guess from the
        // name (these ids contain the names of other families).
        n.insert(QStringLiteral("contextWindow"), lowerMedian(tools ? toolContexts : contexts));
        n.insert(QStringLiteral("maxOutputTokens"), lowerMedian(tools ? toolOutputs : outputs));
        n.insert(QStringLiteral("supportsTools"), tools);
        n.insert(QStringLiteral("supportsReasoning"), reasoning.isObject());
        const QJsonArray efforts =
            reasoning.toObject().value(QStringLiteral("supported_efforts")).toArray();
        if (!efforts.isEmpty())
            n.insert(QStringLiteral("reasoningEfforts"), efforts);
        out.append(n);
    }
    return out;
}

QJsonArray ModelListFetcher::normaliseCustom(const QJsonArray &raw) const
{
    QJsonArray out;
    for (const QJsonValue &v : raw) {
        QJsonObject m = v.toObject();
        QString id = m.value(QStringLiteral("id")).toString();
        if (id.isEmpty())
            continue;
        QJsonObject n;
        n.insert(QStringLiteral("id"), id);
        n.insert(QStringLiteral("displayName"), id);
        // Local servers rarely declare context length; leave 0 → fall back to default
        n.insert(QStringLiteral("contextWindow"), 0);
        n.insert(QStringLiteral("supportsTools"), true);
        n.insert(QStringLiteral("supportsReasoning"), false);
        out.append(n);
    }
    return out;
}

int ModelListFetcher::contextWindowFromId(const QString &id)
{
    QString m = id.toLower();
    if (m.contains(QStringLiteral("gpt-6")))     return 1050000; // gpt-6-astra: 1.05M
    if (m.contains(QStringLiteral("gpt-5")))     return 1000000;
    if (m.contains(QStringLiteral("gpt-4o")))    return 128000;
    if (m.contains(QStringLiteral("gpt-4.1")))   return 1000000;
    if (m.contains(QStringLiteral("o4-mini")))   return 200000;
    if (m.contains(QStringLiteral("o3")))        return 200000;
    if (m.contains(QStringLiteral("o1")))        return 200000;
    // Claude: 1M tokens from the 4.6 generation on (and every Fable/Mythos),
    // 200K before. Ids are claude-<family>-<major>-<minor>.
    static const QRegularExpression claudeLong(QStringLiteral(
        "claude-(fable|mythos)|claude-(opus|sonnet|haiku)-([5-9]|4-[6-9])"));
    if (claudeLong.match(m).hasMatch())          return 1000000;
    if (m.contains(QStringLiteral("claude-")))   return 200000;
    if (m.contains(QStringLiteral("gemini-3")))  return 1000000;
    if (m.contains(QStringLiteral("gemini-2")))  return 1000000;
    if (m.contains(QStringLiteral("gemini-1.5"))) return 1000000;
    return 0;
}
