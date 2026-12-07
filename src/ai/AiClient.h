#ifndef AICLIENT_H
#define AICLIENT_H

#include <QObject>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonValue>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QSettings>
#include <memory>
#include <QHash>
#include <QSet>

#include "AiError.h"
#include "AiProviderIds.h"
#include "AnthropicMessages.h"
#include "ChatGptResponses.h"

class TestStreamingFallback;

/**
 * \class AiClient
 *
 * \brief Handles communication with AI APIs for MidiPilot.
 *
 * AiClient sends chat completion requests to OpenAI-compatible APIs and emits
 * signals when responses are received or errors occur. It manages the
 * conversation history and constructs properly formatted API requests.
 * Supports multiple providers via configurable base URL.
 */
class AiClient : public QObject {
    Q_OBJECT
    // The unit test reaches the private guards that keep plan tokens and API
    // keys apart (auth header, streaming fallback, redaction).
    friend class TestStreamingFallback;

public:
    explicit AiClient(QObject *parent = nullptr);

    /**
     * \brief Sends a chat completion request to the OpenAI API.
     * \param systemPrompt The system prompt defining the AI's behavior
     * \param conversationHistory Previous messages in the conversation
     * \param userMessage The current user message (appended to history): a
     *        string, or - Phase 52, attachments - a content-part array built
     *        by ChatAttachments::chatContent()
     */
    void sendRequest(const QString &systemPrompt,
                     const QJsonArray &conversationHistory,
                     const QJsonValue &userMessage);

    /**
     * \brief Sends a raw messages array (with optional tools) to the API.
     * Used by AgentRunner for the tool-calling loop.
     * \param messages Complete messages array (system + user + assistant + tool)
     * \param tools Optional tools array in OpenAI format
     */
    void sendMessages(const QJsonArray &messages,
                      const QJsonArray &tools = QJsonArray());

    /**
     * \brief Checks whether an API key is configured.
     * \return true if an API key is set (or the endpoint is keyless). For the
     *         ChatGPT plan: an account is signed in with plan usage granted
     *         and a model is chosen - an API key never counts there.
     */
    bool isConfigured() const;

    /**
     * \brief Gets the currently configured model name.
     * \return Model identifier string (e.g. "gpt-4o-mini")
     */
    QString model() const;

    /**
     * \brief Sets the model to use for API requests.
     * \param model Model identifier string
     */
    void setModel(const QString &model);

    /**
     * \brief Gets the API key from settings.
     * \return The stored API key (may be empty)
     */
    QString apiKey() const;

    /**
     * \brief Stores the API key in settings.
     * \param key The OpenAI API key
     */
    void setApiKey(const QString &key);

    /**
     * \brief Gets the configured API base URL.
     * \return Base URL string (e.g. "https://api.openai.com/v1")
     */
    QString apiBaseUrl() const;

    /**
     * \brief Sets the API base URL.
     * \param url Base URL (e.g. "https://api.openai.com/v1")
     */
    void setApiBaseUrl(const QString &url);

    /**
     * \brief Gets the configured provider name.
     * \return Provider identifier (e.g. "openai", "gemini", "openrouter")
     */
    QString provider() const;

    /**
     * \brief Sets the provider name.
     * \param provider Provider identifier
     */
    void setProvider(const QString &provider);

    /**
     * \brief Gets whether thinking/reasoning is enabled.
     */
    bool thinkingEnabled() const;

    /**
     * \brief Sets whether thinking/reasoning is enabled.
     */
    void setThinkingEnabled(bool enabled);

    /**
     * \brief Gets the reasoning effort level.
     * \return "low", "medium", or "high"
     */
    QString reasoningEffort() const;

    /**
     * \brief Sets the reasoning effort level.
     * \param effort "low", "medium", or "high"
     */
    void setReasoningEffort(const QString &effort);

    /**
     * \brief Gets whether max output tokens limit is enabled.
     */
    bool maxTokensEnabled() const;

    /**
     * \brief Gets the max output tokens limit value.
     */
    int maxTokensLimit() const;

    /**
     * \brief Reloads all settings from QSettings (after settings dialog closes).
     *        Ends a transient connection (useTransientConnection()).
     */
    void reloadSettings();

    /**
     * \brief Uses another connection for THIS client only - nothing is written
     *        to the settings, unlike setProvider()/setApiKey()/setApiBaseUrl()/
     *        setModel(), which store MidiPilot's active connection. For a
     *        second client that talks to another stored provider profile
     *        (the Song Builder's planner). reloadSettings()
     *        returns to the stored connection.
     */
    void useTransientConnection(const QString &provider, const QString &baseUrl,
                                const QString &apiKey, const QString &model);

    /**
     * \brief Thinking, effort and the output limit for THIS client only -
     *        nothing is written to the settings, unlike setThinkingEnabled()
     *        and setReasoningEffort(), which store MidiPilot's values. For a
     *        second client whose requests are not MidiPilot's agent work (the
     *        Song Builder: a variant pick is one small answer, and a plan must
     *        not be cut by a limit chosen for chat answers). They hold on
     *        every provider path until reloadSettings() returns to the stored
     *        values.
     * \param thinking  Whether the model may think.
     * \param effort    "low", "medium", "high", ...; empty keeps the current one.
     * \param maxTokens -1 keeps the current output limit, 0 sends none (the
     *                  model's own maximum), a positive value is the limit.
     */
    void useTransientRequestSettings(bool thinking, const QString &effort, int maxTokens = -1);

    /**
     * \brief Checks whether the current model is a reasoning-native model.
     * \return true for o-series and GPT-5.x/6.x models, and for Claude models
     *         that take an effort level
     */
    bool isReasoningModel() const;
    bool isGeminiThinkingModel() const;

    /**
     * \brief True when the effort picker has an effect: a reasoning model, or
     *        a Hugging Face model whose list entry names reasoning levels.
     */
    bool takesReasoningEffort() const;

    /**
     * \brief Tests the API connection with a simple request.
     */
    void testConnection();

    /**
     * \brief Clears the API debug log file.
     */
    static void clearLog();

    /**
     * \brief Cancels any pending request.
     */
    void cancelRequest();

    /**
     * \brief Returns the context window size for the current or given model.
     * \param model Model name (uses current model if empty)
     * \return Context window in tokens, or 128000 as default
     */
    int contextWindowForModel(const QString &model = QString()) const;

    /**
     * \brief Returns whether a request is currently in progress.
     */
    bool isBusy() const;

    /**
     * \brief Sends a streaming chat completion request. Content arrives incrementally
     *        via the streamDelta signal. Only for Simple mode text responses (no tools).
     * \param systemPrompt The system prompt
     * \param conversationHistory Previous messages
     * \param userMessage Current user message: a string or a content-part
     *        array (Phase 52 attachments)
     */
    void sendStreamingRequest(const QString &systemPrompt,
                              const QJsonArray &conversationHistory,
                              const QJsonValue &userMessage);

    /**
     * \brief Streaming variant of sendMessages — used by AgentRunner.
     *
     * Sends a Chat-Completions request with `stream: true` and incrementally
     * parses both text content deltas and `tool_calls[].function.arguments`
     * deltas from the SSE stream. Emits live signals while the response is
     * being composed (\ref streamAssistantTextDelta,
     * \ref streamToolCallStarted, \ref streamToolCallArgsDelta,
     * \ref streamToolCallArgsDone) and finally emits the normal
     * \ref responseReceived signal with a fully reconstructed assistant
     * message — so AgentRunner can stay on the existing onApiResponse path.
     *
      * Uses the dedicated Responses API SSE handler for OpenAI GPT-5 + tools.
      * Falls back to non-streaming \ref sendMessages only when streaming is
      * disabled or auto-blocklisted for the current provider/model combination.
     */
    void sendStreamingMessages(const QJsonArray &messages,
                               const QJsonArray &tools = QJsonArray());

    /**
     * \brief Phase 31: Apply a one-shot per-request override before sending
     *        the next streaming/non-streaming request. Both fields are
     *        consumed (and reset) after the next outgoing request, so this
     *        must be called immediately before each `sendStreamingMessages`
     *        / `sendMessages` call when the override is desired.
     *
     * \param forceSequentialTools When true, set
     *        `parallel_tool_calls: false` on the OpenAI Responses API
     *        body. No effect on other providers/transports.
     * \param reasoningEffortOverride One of `""`, `"low"`, `"medium"`,
     *        `"high"`. When non-empty AND the model is on a path that
     *        sends `reasoning_effort`, this value overrides the user's
     *        configured effort for this single request.
     */
    void setNextRequestPolicyOverride(bool forceSequentialTools,
                                      const QString &reasoningEffortOverride);

    /**
     * \brief Whether agent-loop streaming is enabled in settings.
     * \return true if `AI/streaming_mode` != "off" (default true).
     */
    bool agentStreamingEnabled() const;

    /**
     * \brief True when the current provider/model has been auto-blocklisted
     *        from streaming after a previous failure (HTTP 4xx/5xx or a
        *        silent empty-stream response). Kept in memory for the current
        *        application session so a fresh launch tries streaming once again.
     */
    bool streamingDisabledForCurrentModel() const;

    /**
     * \brief Mode-aware variant. When \a withTools is true the check
     *        targets the Agent-mode (tools-enabled) transport; when false
     *        it targets the Simple-mode (no-tools) transport. The two
     *        modes are blocked independently because OpenAI's gpt-5*-pro
     *        family streams cleanly through one endpoint but not the
     *        other (Phase 31.1).
     */
    bool streamingDisabledForCurrentModel(bool withTools) const;

        /**
        * \brief True for OpenAI "pro" models (gpt-5-pro, gpt-5.5-pro, o3-pro, ...),
        *        which are served only by the Responses API - /v1/chat/completions
        *        returns HTTP 404 for them. Scoped to native OpenAI; other providers
        *        proxy via their own chat endpoint and are unaffected. Routes Simple
        *        and Agent mode (and the connection test) to /v1/responses.
        */
        static bool modelRequiresResponsesApi(const QString &provider,
                                              const QString &model);

        /**
        * \brief True for OpenAI's reasoning families whose FUNCTION TOOLS are
        *        served only by the Responses API: gpt-5* (gpt-5, 5.4, 5.5, the
        *        5.6 line) and gpt-6* (gpt-6-astra). /v1/chat/completions answers
        *        HTTP 400 "Function tools with reasoning_effort are not supported
        *        ... use /v1/responses" for them, while chat without tools still
        *        works. Native OpenAI only - other providers proxy through their
        *        own chat endpoint. Decides the Agent-mode transport in both the
        *        streaming and the non-streaming send.
        */
        static bool modelUsesResponsesApiForTools(const QString &provider,
                                                  const QString &model);

        /**
        * \brief The native Gemini request's `contents` and systemInstruction,
        *        converted from a Chat-Completions message array (system ->
        *        systemInstruction, assistant tool calls -> functionCall, tool
        *        results -> functionResponse, a user message with attachments ->
        *        text + inline_data parts). The conversion the Gemini agent path
        *        sends; public so its mapping is unit-tested.
        */
        static void geminiContentsFromMessages(const QJsonArray &messages,
                                               QJsonArray &outContents,
                                               QJsonObject &outSystemInstruction);

        /**
        * \brief True for the Anthropic (Claude) provider, which speaks the
        *        native Messages API (AnthropicMessages) instead of Chat
        *        Completions in every mode.
        *
        *        Defined INLINE for the same reason as
        *        errorIndicatesUnparsableToolCall(): AgentRunner needs it (Claude
        *        wants an append-only history) and its unit test does not link
        *        AiClient.cpp.
        */
        static bool isAnthropicProvider(const QString &provider)
        {
            return provider.trimmed().compare(QLatin1String("anthropic"),
                                              Qt::CaseInsensitive) == 0;
        }

        /**
        * \brief True for OpenAI through the signed-in ChatGPT plan ("chatgpt"),
        *        which speaks only the streamed Responses API with a bearer
        *        token from ChatGpt::credentials() - never Chat Completions,
        *        never the non-streamed fallback, never the configured base
        *        URL. Inline for the same reason as isAnthropicProvider().
        */
        static bool isChatGptProvider(const QString &provider)
        {
            return AiProviderIds::isChatGpt(provider.trimmed().toLower());
        }

        /**
        * \brief True for a ChatGPT plan error after which repeating the same
        *        request cannot help: the plan's usage limit, an account that
        *        is not eligible, an unsupported capability, a sign-in that has
        *        to be renewed or a sign-out. Decided on the kind
        *        (UiErrorKind::PlanError, set where the error is detected), never
        *        on the "ChatGPT plan - " the sentence starts with: a translation
        *        may move or drop it. AiErrors::retryKind() checks it FIRST.
        */
        static bool errorIsTerminalPlanError(const AiError &error)
        {
            return error.kind() == UiErrorKind::PlanError;
        }

        /**
        * \brief The most output tokens \a model can write in one answer, or 0
        *        when unknown: the refreshed model list when it states one
        *        (Anthropic, Gemini, OpenRouter, and Hugging Face when it is the
        *        given \a provider), else \ref outputTokenCeilingFromId.
        */
        static int outputTokenCeilingForModel(const QString &model,
                                              const QString &provider = QString());

        /**
        * \brief The error for an HTTP status that means something specific at
        *        Hugging Face: 402 (the credits are used up) and 403 (the token
        *        lacks the "Inference Providers" permission). Both are terminal.
        *        Empty for every other status and every other provider.
        */
        static AiError huggingFaceHttpError(const QString &provider, int status);

        /**
        * \brief The same limit from the model id alone (Claude by family and
        *        version, gpt-5 and gpt-6 128000, gpt-4.1 32768, gpt-4o 16384,
        *        Gemini 2.5 and 3.x 65536); 0 for an id it does not know.
        */
        static int outputTokenCeilingFromId(const QString &model);

        /**
        * \brief The output-token limit a request carries for the "Output
        *        limit" setting: 0 (send none) while the setting is on
        *        Automatic, else the chosen limit, lowered to \a ceiling when
        *        the model's limit is known - a value above it is an HTTP 400.
        */
        static int outputLimitToSend(bool enabled, int limit, int ceiling);

        /**
        * \brief The Chat Completions field that carries the limit. Native
        *        OpenAI takes `max_completion_tokens` (its reasoning models
        *        reject `max_tokens` with HTTP 400); every other provider the
        *        classic `max_tokens`.
        */
        static QString outputLimitField(const QString &provider);

        /**
        * \brief The error for an answer that hit the output token limit
        *        (Claude, and the ChatGPT plan's max_output_tokens), kind
        *        Truncated. In Simple mode it is terminal - MidiPilot does not
        *        replay it, the same request would hit the limit again; in Agent
        *        mode AgentRunner answers it with a hint to write smaller steps.
        */
        static AiError anthropicTokenLimitMessage(bool simpleMode);

        /**
        * \brief True for the OpenAI model families that reject sampling
        *        parameters (temperature, top_p) and take reasoning_effort and
        *        the developer role instead: o-series, gpt-5*, gpt-6*. The single
        *        definition behind isReasoningModel().
        */
        static bool isOpenAiReasoningFamily(const QString &model);

        /**
        * \brief The reasoning effort to actually send for \a model. gpt-6* is
        *        the only family that accepts "max" - every other model gets
        *        "xhigh" instead - and gpt-6* rejects "none" / "minimal", which
        *        become "low" there (OpenAI's own migration advice).
        */
        static QString reasoningEffortForModel(const QString &model,
                                               const QString &effort);

        /**
        * \brief True when \a provider needs an API key to talk to \a baseUrl.
        *
        *        The single definition of "is this endpoint keyless": Ollama
        *        never needs a key, and a Custom endpoint served from THIS
        *        machine (llama.cpp, LM Studio, a keyless provider profile)
        *        authenticates by locality. Everything else does need one.
        *        Exposed as a static so the settings page and the chat footer
        *        judge an endpoint exactly like the client does instead of
        *        re-implementing "only ollama is keyless".
        */
        static bool providerRequiresKey(const QString &provider,
                                        const QString &baseUrl);

        /**
        * \brief The base URL in the form every request builder can safely
        *        concatenate onto: trimmed, and carrying an explicit scheme.
        *
        *        A base URL typed without a scheme ("localhost:8080/v1") is
        *        parsed by QUrl as scheme "localhost" with an empty host, so
        *        every request died with ProtocolUnknownError while the UI
        *        reported the endpoint as configured. This is the single
        *        normalisation used by BOTH the keyless-loopback check and the
        *        request URLs: it is applied where the base URL ENTERS the
        *        client (setApiBaseUrl and the two settings reads), so
        *        \ref apiBaseUrl and the internal `_apiBaseUrl` that the
        *        builders concatenate always hold the normalised form.
        *        Empty in, empty out.
        */
        static QString normalizedBaseUrl(const QString &baseUrl);

        /**
        * \brief True when a provider/model was marked as streaming-broken in
        *        this application session (any mode). Kept for UI/legacy use.
        */
        static bool streamingBlockedForSession(const QString &provider,
                                       const QString &model);

        /**
        * \brief Mode-aware overload. \see streamingDisabledForCurrentModel(bool).
        */
        static bool streamingBlockedForSession(const QString &provider,
                                       const QString &model,
                                       bool withTools);

        /**
        * \brief Clears the in-memory streaming block for a provider/model.
        *        Empty provider+model clears all session blocks. Clears
        *        both Simple- and Agent-mode entries when both args are set.
        */
        static void clearStreamingBlockForSession(const QString &provider = QString(),
                                         const QString &model = QString());

    /**
     * \brief Mark the current provider/model as unable to stream so that
     *        future requests skip the streaming code path entirely.
     *        Uses the current request's tools state to scope the block.
     */
    void markStreamingUnsupportedForCurrentModel(const QString &reason);

    /**
     * \brief Clear the auto-streaming-blocklist for one provider/model pair
     *        (or all entries when both are empty). Exposed so a future
     *        Settings UI can offer a "reset" button.
     */
    void clearStreamingBlocklist(const QString &provider = QString(),
                                 const QString &model = QString());

    // === Tool-incapable model flag (Phase 28.2) ===
    //
    // OpenRouter (and other proxy providers) routes some models to upstream
    // backends that do not implement tool/function calling. Those return
    // HTTP 404 "No endpoints found that support tool use". Once observed
    // we remember the (provider, model) pair so that subsequent agent-mode
    // requests can short-circuit with a friendly message instead of
    // round-tripping the API.

    /**
     * \brief True when the current provider/model has been observed not to
     *        support tool calling, and that observation is not older than
     *        toolsIncapableExpiryDays(). Persisted in QSettings under
     *        `AI/incapable_tools/<provider>:<model>` as the ISO-8601 UTC
     *        timestamp of the observation. Legacy bool entries (written
     *        before the expiry existed) carry no time and count as expired.
     */
    bool toolsIncapableForCurrentModel() const;

    /**
     * \brief True when toolsIncapableForCurrentModel() refuses the model
     *        because the Hugging Face model list reports no provider with
     *        tool calling for it, not because of an observation. Such a
     *        refusal has no expiry: it follows the list and is lifted by a
     *        refreshed list or by clearToolsIncapableFlag().
     */
    bool toolsRefusalFromModelList() const;

    /**
     * \brief Mark the current provider/model as not supporting tool calling,
     *        stamped with the current UTC time so the flag can expire.
     */
    void markToolsIncapableForCurrentModel(const QString &reason);

    /**
     * \brief Clear the tools-incapable flag for one provider/model pair (or
     *        all entries when both are empty). Called by the MidiPilot gear
     *        menu ("Retry tool support for this model") and automatically
     *        whenever an Agent request carrying tools succeeds.
     */
    void clearToolsIncapableFlag(const QString &provider = QString(),
                                 const QString &model = QString());

    /**
     * \brief Days after which a tools-incapable observation expires and the
     *        model is re-probed (7).
     */
    static int toolsIncapableExpiryDays();

    /**
     * \brief Heuristic: returns true if `error` looks like the upstream
     *        rejected the request because the model does not support
     *        tool/function calling (i.e. permanent capability gap, NOT
     *        a retriable transient).
     */
    static bool errorIndicatesNoToolSupport(const QString &error);

    /**
     * \brief TIMEOUT-LOCAL-001: transfer timeout for one completion request.
     * \param longThinking True for reasoning / thinking models.
     * \return 10 minutes for reasoning models AND for local providers (a local
     *  14B needs minutes per turn on consumer hardware and does not report
     *  reasoning=true), 3 minutes otherwise.
     */
    int requestTimeoutMs(bool longThinking) const;

private:
    /**
     * \brief STREAMSILENT-001: surface a streaming transfer timeout.
     *
     * The four streaming finished-handlers used to log a CANCEL line and
     * return without emitting anything, so a stalled stream left the UI
     * spinning forever with no error and no retry. Reaching those handlers
     * ALWAYS means a genuine timeout: cancelRequest() disconnects the reply
     * before aborting it, so a user Stop never gets there. The _userCancelled
     * guard is kept as a belt-and-braces check.
     */
    void emitStreamTransferTimeout();

public:

    /**
     * \brief TOOLJSON-500: returns true if \a providerWords - a server's own
     *        message, never a sentence of ours - complain that the tool call
     *        the model produced could not be parsed.
     *
     * Local servers (llama.cpp, Ollama) answer HTTP 500 for this, which reads
     * exactly like a transient outage but is NOT one: the same prompt
     * reproduces it byte for byte. It happens when a single tool call tries to
     * write so much that generation runs out of context and the arguments JSON
     * is cut off mid-object. Blindly re-sending the identical request cannot
     * succeed - only a corrective retry that tells the model to write smaller
     * chunks can. (Timing from the reported session, so nobody over-dramatises
     * it later: the generation itself took ~22 min ONCE; the 17 repeat
     * failures then arrived inside 34 s with no further generation. The cost
     * is a wrong diagnosis and a wasted run, not hours of waiting.)
     *
     * The client reads the server's words with this where the failure is
     * detected and reports UiErrorKind::ToolCallCutOff; the retry classifiers
     * decide on that kind (AiErrors::retryKind()). The words themselves live in
     * AiErrors::wordsSayUnparsableToolCall() - inline, so the AgentRunner unit
     * test, which shims AiClient's out-of-line members, links nothing new.
     */
    static bool errorIndicatesUnparsableToolCall(const QString &providerWords)
    {
        return AiErrors::wordsSayUnparsableToolCall(providerWords);
    }

private:
    /**
     * \brief Internal: streams the agent loop against Google's native
     *        `:streamGenerateContent?alt=sse` endpoint instead of the
     *        OpenAI-compat one. Used because Google's compat endpoint
     *        rejects `stream: true` + `tools` in the same request, and
     *        because the native endpoint also gives us live
     *        thought-summary streaming (`thinkingConfig.includeThoughts`).
     *
     *        Converts OpenAI-shape messages → Gemini `contents`,
     *        OpenAI-shape tools → `tools[0].functionDeclarations`,
     *        parses Gemini SSE chunks live, then reassembles a
     *        synthetic Chat-Completions response and emits the normal
     *        \ref responseReceived signal so AgentRunner stays
     *        unchanged.
     */
    /**
    * \brief Streaming variant for OpenAI's `/v1/responses` endpoint.
    * Used for GPT-5 reasoning models + tools. Parses typed SSE events
     * (`response.output_text.delta`, `response.reasoning_summary_text.delta`,
     * `response.function_call_arguments.delta`, `response.completed`, ...)
     * and forwards thought / text deltas live, then builds a synthetic
     * Chat-Completions response so AgentRunner is unchanged.
     */
    void sendStreamingMessagesResponses(const QJsonArray &messages,
                                        const QJsonArray &tools);

    void sendStreamingMessagesGemini(const QJsonArray &messages,
                                     const QJsonArray &tools);

    /**
     * \brief Streams one request against Claude's `/v1/messages` (SSE).
     *        Used for both modes: \a simpleMode ends in streamFinished, the
     *        Agent mode in responseReceived with a synthetic Chat-Completions
     *        response (AnthropicMessages::StreamAccumulator). The caller has
     *        checked the configuration and armed the streaming-fallback
     *        retry for its mode.
     */
    void sendStreamingMessagesAnthropic(const QJsonArray &messages,
                                        const QJsonArray &tools,
                                        bool simpleMode);
    /// The "Output limit" setting for the current model (0: Automatic).
    int outputLimitToSend() const;
    /// Adds the limit to a Chat Completions body when one is set.
    void applyChatOutputLimit(QJsonObject &body) const;
    /// Model, thinking, effort and token limit of the next Claude request.
    AnthropicMessages::RequestOptions anthropicRequestOptions(bool stream) const;
    /// x-api-key, anthropic-version and (when the body needs one) anthropic-beta.
    void applyAnthropicHeaders(QNetworkRequest &request, const QJsonObject &body) const;

public:

signals:
    /**
     * \brief Emitted when a successful response is received.
     * \param content The assistant's response text
     * \param fullResponse The complete API response JSON
     */
    void responseReceived(const QString &content, const QJsonObject &fullResponse);

    /**
     * \brief Emitted when a request failed.
     * \param error The sentence for the chat with its kind (set where the
     *        failure was detected), the HTTP status it reports and the
     *        provider's own words it quotes. Decisions read the codes
     *        (AiErrors::retryKind(), errorIsTerminalPlanError()), never the
     *        sentence; logs take english(), the chat display().
     */
    void errorOccurred(const AiError &error);

    /**
     * \brief Emitted when a connection test completes.
     * \param success Whether the test was successful
     * \param message Description of the result
     */
    void connectionTestResult(bool success, const QString &message);

    /**
     * \brief Emitted when a streaming text delta arrives.
     * \param text The incremental text chunk
     */
    void streamDelta(const QString &text);

    /**
     * \brief Emitted from the agent-loop streaming path when an
     *        assistant text-content delta arrives.
     */
    void streamAssistantTextDelta(const QString &text);

    /**
     * \brief Emitted when the model starts emitting a tool call.
     *        Fires once per call when its name first becomes known.
     * \param callId Provider-assigned call id (used to correlate later deltas)
     * \param toolName The tool / function name (e.g. "insert_events")
     */
    void streamToolCallStarted(const QString &callId, const QString &toolName);

    /**
     * \brief Emitted while the model streams the JSON arguments for a tool call.
     *        Multiple fragments per call; reassemble in order.
     */
    void streamToolCallArgsDelta(const QString &callId, const QString &jsonFragment);

    /**
     * \brief Emitted when a tool call's arguments are fully assembled.
     */
    void streamToolCallArgsDone(const QString &callId);

    /**
     * \brief Emitted when a reasoning / "thought" delta arrives.
     *
     * Currently surfaced from the native Gemini streaming path
     * (`thinkingConfig.includeThoughts: true` — chunks carry
     * `parts[*].thought == true` text parts). UI can render this in
     * a collapsed "Thinking…" disclosure separate from the assistant
     * bubble. Empty / no thoughts → signal never fires.
     */
    void streamReasoningDelta(const QString &text);

    /**
     * \brief Emitted when streaming is complete.
     * \param fullContent The accumulated full response text
     * \param fullResponse A synthetic response object with usage info
     */
    void streamFinished(const QString &fullContent, const QJsonObject &fullResponse);

    /**
     * \brief Emitted when a request is being retried after a transient error.
     * \param message Description (e.g. "Retrying... (1/1)")
     */
    void retrying(const UiText &message);

    /**
     * \brief Something happened to the ChatGPT plan: the usage limit was
     *        reached, plan usage is unavailable, the account is not eligible,
     *        a capability is unsupported, or the sign-in must be renewed.
     *        Emitted BEFORE the matching errorOccurred, so the panel can show
     *        its banner (Manage usage, an explicit switch to the API key)
     *        next to the error. Never emitted for other providers.
     * \param kind  A ChatGpt::PlanEvent value.
     * \param detail Short machine detail (error code or param), never a token.
     */
    void planEvent(int kind, const QString &detail);

private slots:
    void onReplyFinished(QNetworkReply *reply);
    void onStreamDataAvailable();
    /**
     * \brief SSE parser for Google's native
     *        `:streamGenerateContent?alt=sse` endpoint. Different schema
     *        than OpenAI Chat Completions — chunks carry
     *        `candidates[0].content.parts[*]` which can be `text`,
     *        `thought`+`text`, or `functionCall` (whole, not delta).
     */
    void onGeminiStreamDataAvailable();
    /**
     * \brief SSE parser for OpenAI's `/v1/responses` endpoint. Each
     *        event has both an `event:` line and a `data:` JSON payload;
     *        we dispatch by event type to forward live thought/text deltas
     *        and accumulate function-call arguments.
     */
    void onResponsesStreamDataAvailable();
    /**
     * \brief SSE parser for Claude's `/v1/messages` stream: feeds every
     *        event to the StreamAccumulator and forwards its text, thinking
     *        and tool-call deltas live.
     */
    void onAnthropicStreamDataAvailable();

private:
    QNetworkAccessManager *_manager;
    QNetworkReply *_currentReply;
    // Phase 45 / PORTABLE-SPLIT-001: the store is decided by AppPaths at
    // construction (native scope normally, portable INI with the marker).
    // The old value member hard-wired the registry - in portable mode the
    // settings dialog then wrote API keys to the INI while requests kept
    // reading the stale registry key.
    std::unique_ptr<QSettings> _settings;
    QString _model;
    QString _apiBaseUrl;
    QString _provider;
    bool _transientConnection = false;  ///< useTransientConnection() active
    QString _transientApiKey;
    bool _isTestRequest;
    bool _useResponsesApi;
    // The non-streamed request in flight went to Claude's /v1/messages, so
    // onReplyFinished translates the answer (AnthropicMessages::fromMessage).
    bool _useAnthropicApi = false;
    // Claude streaming: which signal ends the stream, and the message being
    // rebuilt from its events.
    bool _anthropicSimpleMode = false;
    AnthropicMessages::StreamAccumulator _anthropicStream;
    bool _thinkingEnabled;
    QString _reasoningEffort;
    bool _maxTokensEnabled;
    int _maxTokensLimit;
    bool _hasToolsInRequest;
    bool _isStreaming;
    // Set by cancelRequest() so onReplyFinished's OperationCanceled branch can
    // stay silent for a user-initiated Stop (vs a real network timeout).
    bool _userCancelled = false;
    bool _streamHasTools;
    QByteArray _streamBuffer;
    QString _streamContent;
    // Accumulated reasoning/thought stream from the current SSE response.
    // Logged once at stream completion so the API log mirrors what the UI
    // showed live (chat shows it, but it's gone after the message renders).
    QString _streamReasoning;
    // Per-tool-call accumulators for the agent-loop streaming path.
    // Keyed by SSE chunk index (Chat Completions uses delta.tool_calls[i].index)
    // and resolved to provider call_id once the first chunk for that index
    // arrives.
    struct StreamToolCall {
        QString id;          // provider-assigned id (resolved on first chunk)
        QString name;        // function name (resolved on first chunk)
        QString arguments;   // accumulated JSON fragments
        bool started;        // true once name+id were emitted via signal
        // Gemini 3.x emits a `thoughtSignature` on each functionCall part.
        // Follow-up requests MUST echo the signature back in the `parts`
        // array of the assistant turn, or the API rejects with HTTP 400.
        // Stored per tool call so it can be plumbed through tool_calls[]
        // and re-serialised in buildGeminiContents().
        QString thoughtSignature;
        // Chat-Completions providers that report index 0 for every call
        // (Ollama OpenAI-compat, ollama#15457) would otherwise merge parallel
        // calls into one slot. When a new call is detected on an already used
        // wire index, this points at the freshly allocated slot so later
        // argument fragments for that index follow the chain.
        int nextSlot = -1;
    };
    QHash<int, StreamToolCall> _streamToolCalls;
    // Per-output-index map for the OpenAI Responses-API streaming path.
    // The `output_index` field on each event identifies which item in the
    // response's `output[]` array a delta belongs to. Function-call items
    // arrive as a sequence of `function_call_arguments.delta` events; once
    // `output_item.done` fires we have the full call_id + name + arguments.
    QHash<int, StreamToolCall> _responsesStreamItems;
    QJsonObject _responsesStreamUsage;
    // Synthetic call-id counter for the native Gemini streaming path.
    // Gemini's streamGenerateContent does not assign call ids — it just
    // emits whole `functionCall` parts — so we mint our own as
    // "gemini_<n>" so AgentRunner can correlate tool result messages.
    int _streamGeminiCallCounter;
    // Diagnostics for the native Gemini streaming path: count of thought-text
    // characters seen (not added to _streamContent) and last finishReason
    // value. Used to log empty-stream diagnostics and to surface
    // MALFORMED_FUNCTION_CALL / MAX_TOKENS / SAFETY as proper errors.
    int _streamGeminiThoughtChars = 0;
    QString _streamGeminiFinishReason;
    int _retryCount;

    // Monotonic send generation: bumped on every request initiation and on
    // cancelRequest(). A scheduled auto-retry captures the generation at
    // schedule time and bails when superseded, so a user cancel / new send /
    // switched request can never be re-posted as a stale duplicate (which
    // would double-process replies - e.g. execute agent tool calls twice).
    quint64 _sendGeneration = 0;
    QByteArray _lastRequestData;
    QNetworkRequest _lastRequest;

    // === Streaming-fallback retry context ===
    // Saved at the entry of every streaming send so that we can transparently
    // retry the request via the non-streaming code path if the stream fails
    // (HTTP error or empty 200) for a model that doesn't actually support
    // SSE. Populated by sendStreamingMessages / sendStreamingRequest, cleared
    // once the request completes successfully or the retry has been issued.
    bool _streamRetryArmed = false;
    bool _streamRetrySimpleMode = false; // true → retry via sendRequest;
                                          // false → retry via sendMessages
    QJsonArray _streamRetryMessages;
    QJsonArray _streamRetryTools;
    QString _streamRetrySystemPrompt;
    QJsonArray _streamRetryHistory;
    QJsonValue _streamRetryUserMessage;
    QString _streamRetryProvider;
    QString _streamRetryModel;
    QString _streamRetryApiBaseUrl;
    // The key the stream was sent with: the fallback rebuilds its request for
    // the snapshot endpoint, while apiKey() reads the CURRENT settings.
    QString _streamRetryApiKey;

    // === Phase 31 — one-shot per-request policy overrides ===
    // Populated by AgentRunner via setNextRequestPolicyOverride() right
    // before each outbound request. Consumed and cleared inside
    // sendMessagesInternal(). Streaming-fallback retries replay the same
    // override (re-armed by setNextRequestPolicyOverride callers as needed).
    bool _nextForceSequentialTools = false;
    QString _nextReasoningEffortOverride;

    /// True when the current provider needs an API key. Local providers
    /// (Ollama, a loopback Custom endpoint) accept requests without one, so
    /// the key is optional there. Thin wrapper around the static overload.
    bool providerRequiresKey() const;
    /// Set the Bearer Authorization header, but only when a key is present -
    /// avoids sending an empty "Bearer " to keyless local servers (Ollama).
    void applyAuthHeader(QNetworkRequest &request) const;

    /// v2.3 review H1: strip the API key (and any key=/token= query value)
    /// out of text on its way to the plaintext API log or to a chat error
    /// bubble. Gemini's native streaming URL carries the key in its query, so
    /// QNetworkReply::errorString() and several provider error bodies quote it
    /// verbatim. Also strips the live ChatGPT tokens (secretsForRedaction())
    /// and Bearer / JWT-shaped values. Output filter only - never applied to
    /// request payloads.
    QString redactForOutput(const QString &text) const;

    // Internal helpers for the streaming-fallback path.
    QString streamingBlocklistKey(const QString &provider, const QString &model) const;
    void markStreamingUnsupported(const QString &provider,
                                  const QString &model,
                                  const QString &reason);
    void markStreamingUnsupported(const QString &provider,
                                  const QString &model,
                                  bool withTools,
                                  const QString &reason,
                                  bool transient = false);
    void sendMessagesInternal(const QJsonArray &messages,
                              const QJsonArray &tools,
                              bool allowGeminiNativeToolsPath);
    void sendMessagesWithRequestSnapshot(const QJsonArray &messages,
                                         const QJsonArray &tools,
                                         const QString &provider,
                                         const QString &model,
                                         const QString &apiBaseUrl,
                                         bool allowGeminiNativeToolsPath);
    void armStreamingRetryAgent(const QJsonArray &messages, const QJsonArray &tools);
    void armStreamingRetrySimple(const QString &systemPrompt,
                                  const QJsonArray &history,
                                  const QJsonValue &userMessage);
    void clearStreamingRetryContext();
    // Returns true when the just-finished stream looks broken enough to
    // justify a one-shot non-streaming retry. `httpStatus` is 0 when the
    // reply finished cleanly, otherwise the HTTP status code from the reply.
    bool shouldFallbackToNonStreaming(int httpStatus,
                                      QNetworkReply::NetworkError netError,
                                      bool gotContent,
                                      bool gotToolCalls) const;
    // Issues the non-streaming retry using the previously-saved context.
    // Emits a `retrying(...)` signal first. Returns true when a retry was
    // dispatched.
    bool tryStreamingFallback(const QString &reason, bool transient = false);

    // === ChatGPT plan ("chatgpt") ===
    //
    // One logical request: the body is built once and replayed unchanged for a
    // refresh after HTTP 401, a backoff retry and the single drop-and-resend
    // of an unsupported optional field. The generation ties every asynchronous
    // step (token delivery, timers) to the request that started it; a cancel
    // or a new send bumps _sendGeneration and the step is dropped.
    enum class ChatGptEmit { ResponseReceived, StreamFinished };
    struct ChatGptRequest {
        bool active = false;
        quint64 generation = 0;
        QJsonObject body;
        ChatGptEmit mode = ChatGptEmit::ResponseReceived;
        bool liveSignals = false;  ///< stream deltas to the UI while they arrive
        bool hasTools = false;
        QString tokenUsed;         ///< for reportUnauthorized(); never logged
        bool did401Retry = false;
        bool dropRetryDone = false;
        int retryCount = 0;
    };
    ChatGptRequest _cg;
    ChatGptResponses::StreamAccumulator _cgStream;
    /// Waiting for an access token or a backoff timer: the request is still
    /// in progress although no reply is in flight (isBusy()).
    bool _awaitingChatGptToken = false;

    void sendChatGpt(const QJsonArray &messages, const QJsonArray &tools,
                     ChatGptEmit mode, bool liveSignals);
    void requestChatGptToken();
    void postChatGpt(const QString &accessToken);
    void onChatGptStreamData();
    void onChatGptFinished(QNetworkReply *sentReply);
    /// What an HTTP error or a mid-stream failure leads to: one refresh after
    /// 401, one drop-and-resend, a pause at the usage limit, a backoff retry,
    /// or the end of the request. Nothing is replayed once output was shown.
    void handleChatGptError(const ChatGptResponses::ErrorInfo &info, int retryAfterMs,
                            bool sawOutput);
    /// Retry with backoff when the budget allows; false when it is exhausted.
    bool scheduleChatGptRetry(int baseDelayMs, int retryAfterMs, const QString &why);
    /// Ends the request with an error (plan event first, when given).
    void failChatGpt(const AiError &error, int planEventKind = -1,
                     const QString &detail = QString());
    /// \a errorBody (an HTTP body or a bare error object) with its texts
    /// redacted (redactForOutput) - ChatGptResponses::classify() quotes them.
    QJsonObject redactedErrorObject(const QJsonObject &errorBody) const;
    void chatGptTestConnection();
    void chatGptProbeModels(const QString &accessToken, bool after401);
    /// The ChatGPT session ended (sign-out): stop a plan request in flight and report it.
    void onChatGptSignedOut();

    static const QString API_URL;
    static const QString RESPONSES_API_URL;
    static const QString DEFAULT_MODEL;
    static const QString DEFAULT_API_BASE_URL;
    static const QString SETTINGS_KEY_API_KEY;
    static const QString SETTINGS_KEY_MODEL;
    static const QString SETTINGS_KEY_THINKING;
    static const QString SETTINGS_KEY_REASONING_EFFORT;
    static const QString SETTINGS_KEY_API_BASE_URL;
    static const QString SETTINGS_KEY_PROVIDER;
};

#endif // AICLIENT_H
