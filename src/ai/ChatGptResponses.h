/*
 * MidiEditor AI - the wire format of the "ChatGPT plan" provider.
 *
 * Requests that run on the user's ChatGPT plan may only use OpenAI's public
 * Responses API, with rules of their own: every request streams, nothing is
 * stored ("store": false), the system prompt travels as "instructions" (a
 * {role:"system"} input item is rejected), sampling and limit fields are not
 * accepted, and function tools have to sit inside a namespace. The plan also
 * has error codes of its own (usage limit, not eligible, unsupported
 * capability) that may arrive as an HTTP error or mid-stream as
 * response.failed.
 *
 * MidiPilot keeps every conversation in the Chat Completions shape. This
 * module is the one place that knows the plan's wire format, in both
 * directions, so the API-key OpenAI path in AiClient stays untouched:
 *
 *   - requestBody() turns Chat Completions messages and tools into the body;
 *   - StreamAccumulator rebuilds one streamed answer from its SSE events and
 *     translates it back into a synthetic Chat Completions response;
 *   - classify() maps an HTTP error or a response.failed error to what the
 *     client does next (refresh, retry, pause the plan, stop) and the text
 *     the user sees.
 *
 * Pure Qt Core (plus ChatAttachments for attachment parts) - unit-tested in
 * test_chatgpt_responses.
 */
#ifndef CHATGPTRESPONSES_H
#define CHATGPTRESPONSES_H

#include <QJsonArray>
#include <QJsonObject>
#include <QList>
#include <QMap>
#include <QString>
#include <QStringList>

#include "AiError.h"

namespace ChatGptResponses {

/// The namespace MidiEditor AI's function tools are grouped under.
inline QString toolNamespace() { return QStringLiteral("midieditor"); }

/// Field of a synthetic tool call (tool_calls[i]) that keeps the namespace the
/// server reported for it, so the next request echoes it. Set only when the
/// server sent one; read only by requestBody().
inline QString namespaceKey() { return QStringLiteral("_responses_namespace"); }

/// Field of a synthetic tool call that keeps the server's own spelling of the
/// function name when it was qualified ("midieditor.insert_events"). The tool
/// router gets the bare name; the next request echoes what the server sent.
inline QString rawNameKey() { return QStringLiteral("_responses_name"); }

struct Options {
    QString model;
    /// The reasoning effort to send; empty sends no "reasoning" object (a model
    /// whose family is not known to reason).
    QString effort;
    /// Ask for reasoning summaries ("reasoning.summary": "auto").
    bool reasoningSummary = true;
    /// "parallel_tool_calls": false (sent only when there are tools).
    bool sequentialTools = false;
    /// A coarse, content-free cache routing hint; empty sends none.
    QString promptCacheKey;
};

/// Body for POST <ChatGpt::apiBaseUrl()>/responses.
QJsonObject requestBody(const QJsonArray &chatMessages, const QJsonArray &chatTools,
                        const Options &options);

/// A minimal body (one "Reply with: OK" turn). Not used by the connection test,
/// which lists the models instead and so spends no plan usage.
QJsonObject connectionProbeBody(const QString &model);

/// Chat Completions tools -> one namespace entry holding them as function tools.
/// The ONE place to change if the namespace shape differs from the expectation.
QJsonArray wrapToolsInNamespace(const QJsonArray &chatTools);

/// The bare function name of \a name: strips a leading "midieditor." /
/// "midieditor__" / "midieditor/" / "midieditor:" and reports the namespace in
/// \a ns (empty when there was none).
QString stripNamespace(const QString &name, QString *ns = nullptr);

/// Fields that may be dropped once and the request sent again when the plan
/// answers subscription_sharing_unsupported_capability naming them in
/// error.param. Anything else is never retried.
QStringList droppableParams();

/// Removes \a param from \a body when it is one of droppableParams() and
/// present. Returns true when something was removed.
bool dropParam(QJsonObject &body, const QString &param);

/// One live delta of a streamed answer.
struct StreamEvent {
    enum Kind { Text, Reasoning, ToolStarted, ToolArgs, ToolDone };
    Kind kind = Text;
    QString id;    ///< call_id (tool events)
    QString text;  ///< text, reasoning, bare tool name (ToolStarted) or JSON fragment
};

/// One streamed answer, translated.
struct Result {
    QJsonObject response;          ///< synthetic Chat Completions response (usage normalised)
    QString text;
    QString reasoning;
    QString failureCode;           ///< response.failed / error event
    QString failureMessage;
    QString failureParam;
    QString incompleteReason;      ///< response.incomplete: incomplete_details.reason
    bool completed = false;        ///< response.completed arrived
    bool failed = false;
    bool incomplete = false;
    int toolCalls = 0;
    QJsonObject usage;             ///< the API's own usage object (input_tokens, output_tokens, ...)
};

/// Rebuilds one streamed answer from its SSE events. Only implicit special
/// members on purpose: AiClient holds one, and a test target that shims
/// AiClient's constructor links no ChatGptResponses.cpp.
class StreamAccumulator {
public:
    /// Feeds one event: its type (the `event:` line, else the JSON's "type")
    /// and the JSON of its `data:` line. Returns the live deltas it produced.
    QList<StreamEvent> consume(const QString &eventType, const QJsonObject &data);
    /// The answer so far, translated. Call once the stream has ended.
    Result finish() const;
    /// True once any text or tool call arrived (a replay could repeat it).
    bool sawOutput() const { return _sawOutput; }

private:
    struct Call {
        QString id;
        QString name;       ///< bare name
        QString rawName;    ///< server spelling when qualified
        QString ns;         ///< namespace the server reported
        QString arguments;
        bool started = false;
        bool argsStreamed = false;  ///< a ToolArgs event went out for it
        bool done = false;
    };
    Call &callAt(int outputIndex);
    void takeCall(Call &call, const QJsonObject &item);

    QMap<int, Call> _calls;   ///< by output_index
    QString _text;
    QString _reasoning;
    QJsonObject _response;    ///< response object of the terminal event
    QJsonObject _usage;
    QString _failureCode;
    QString _failureMessage;
    QString _failureParam;
    QString _incompleteReason;
    bool _completed = false;
    bool _failed = false;
    bool _incomplete = false;
    bool _sawOutput = false;
};

enum class ErrorKind {
    Unauthorized,    ///< 401: refresh once, then sign in again
    PlanLimit,       ///< the plan's usage for this app is used up (pause, Manage usage)
    PlanUnavailable, ///< plan usage temporarily unavailable (retry with backoff)
    NotEligible,     ///< account / workspace may not use its plan here (never loop)
    Unsupported,     ///< a capability of this request is not supported (see param)
    RateLimited,     ///< another 429 (retry with backoff)
    Transient,       ///< 5xx / server_error (retry with backoff)
    Interrupted,     ///< the stream ended without a terminal event
    Incomplete,      ///< response.incomplete
    Other
};

struct ErrorInfo {
    ErrorKind kind = ErrorKind::Other;
    /// What the chat shows, with the UiErrorKind the retry classifiers decide
    /// on: PlanError (terminal) for the usage limit, not eligible, an
    /// unsupported capability and an expired sign-in; Quota for a rate limit
    /// and unavailable plan usage; HttpStatus for a busy service or another
    /// HTTP error (the server's message as the provider's words).
    AiError error;
    bool retriable = false;
    int baseDelayMs = 0;
    QString param;          ///< error.param (Unsupported)
    QString code;           ///< error.code as sent
};

/// The words every plan error's sentence starts with in English. Shown text
/// only: that a failure is a plan error is its kind (UiErrorKind::PlanError).
inline QString planErrorPrefix() { return QStringLiteral("ChatGPT plan - "); }

/// A plan error: \a sentence is the whole text, in English starting with
/// planErrorPrefix() ("ChatGPT plan - your sign-in has expired. ..."), kind
/// PlanError.
inline AiError planError(const UiText &sentence)
{
    return AiError::planError(sentence);
}

/// Maps an HTTP error (status + the body's "error" object, or the whole body)
/// or a mid-stream failure (status 0 + the response's "error" object).
ErrorInfo classify(int httpStatus, const QJsonObject &errorObj);

/// The error for a stream that ended before response.completed: a dropped
/// connection (kind Network), which the self-heal retries treat as transient.
AiError interruptedError();

/// Usage in the Chat Completions shape (prompt_tokens, completion_tokens,
/// total_tokens, prompt_tokens_details.cached_tokens).
QJsonObject chatUsage(const QJsonObject &responsesUsage);

} // namespace ChatGptResponses

#endif // CHATGPTRESPONSES_H
