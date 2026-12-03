#include "ChatGptResponses.h"

#include "ChatAttachments.h"
#include "SecretRedactor.h"

#include <QJsonDocument>
#include <QJsonValue>

namespace ChatGptResponses {

namespace {

QString contentText(const QJsonValue &content)
{
    if (content.isString())
        return content.toString();
    if (content.isArray())
        return ChatAttachments::plainText(content);
    if (content.isNull() || content.isUndefined())
        return QString();
    return QString::fromUtf8(QJsonDocument(content.toObject()).toJson(QJsonDocument::Compact));
}

bool isSystemLike(const QString &role)
{
    return role == QStringLiteral("system") || role == QStringLiteral("developer");
}

// A tool result may arrive as a string (the normal case) or as JSON a caller
// built by hand; the API wants a string.
QString toolOutputText(const QJsonValue &content)
{
    if (content.isString())
        return content.toString();
    if (content.isArray())
        return QString::fromUtf8(QJsonDocument(content.toArray()).toJson(QJsonDocument::Compact));
    if (content.isObject())
        return QString::fromUtf8(QJsonDocument(content.toObject()).toJson(QJsonDocument::Compact));
    return QString();
}

QString errorField(const QJsonObject &e, const char *name)
{
    const QJsonValue v = e.value(QLatin1String(name));
    if (v.isString())
        return v.toString();
    if (v.isDouble())
        return QString::number(v.toDouble());
    return QString();
}

} // namespace

// ---------------------------------------------------------------------------
// Request
// ---------------------------------------------------------------------------

QJsonArray wrapToolsInNamespace(const QJsonArray &chatTools)
{
    QJsonArray functions;
    for (const QJsonValue &toolVal : chatTools) {
        const QJsonObject tool = toolVal.toObject();
        // Chat Completions shape {type:"function", function:{...}}; a tool that
        // is already flat ({type:"function", name, ...}) is taken as it is.
        const QJsonObject fn = tool.contains(QStringLiteral("function"))
                                   ? tool.value(QStringLiteral("function")).toObject()
                                   : tool;
        const QString name = fn.value(QStringLiteral("name")).toString();
        if (name.isEmpty())
            continue;
        QJsonObject item;
        item[QStringLiteral("type")] = QStringLiteral("function");
        item[QStringLiteral("name")] = name;
        if (fn.contains(QStringLiteral("description")))
            item[QStringLiteral("description")] = fn.value(QStringLiteral("description"));
        if (fn.contains(QStringLiteral("parameters")))
            item[QStringLiteral("parameters")] = fn.value(QStringLiteral("parameters"));
        if (fn.contains(QStringLiteral("strict")))
            item[QStringLiteral("strict")] = fn.value(QStringLiteral("strict"));
        functions.append(item);
    }
    if (functions.isEmpty())
        return QJsonArray();

    QJsonObject ns;
    ns[QStringLiteral("type")] = QStringLiteral("namespace");
    ns[QStringLiteral("name")] = toolNamespace();
    ns[QStringLiteral("description")] = QStringLiteral("MidiEditor AI MIDI editing tools");
    ns[QStringLiteral("tools")] = functions;
    return QJsonArray{ns};
}

QString stripNamespace(const QString &name, QString *ns)
{
    if (ns)
        ns->clear();
    const QString prefix = toolNamespace();
    if (!name.startsWith(prefix))
        return name;
    const QString rest = name.mid(prefix.size());
    for (const QString &sep : {QStringLiteral("__"), QStringLiteral("."), QStringLiteral("/"),
                               QStringLiteral(":")}) {
        if (rest.startsWith(sep) && rest.size() > sep.size()) {
            if (ns)
                *ns = prefix;
            return rest.mid(sep.size());
        }
    }
    return name;
}

QJsonObject requestBody(const QJsonArray &chatMessages, const QJsonArray &chatTools,
                        const Options &options)
{
    QJsonObject body;
    body[QStringLiteral("model")] = options.model;
    // Both are required for plan requests.
    body[QStringLiteral("stream")] = true;
    body[QStringLiteral("store")] = false;

    // The leading system / developer messages become "instructions"; a later
    // one (the agent's state notes, a mode switch) stays where it is, as a
    // developer message - a system item in "input" is rejected.
    QStringList instructions;
    int i = 0;
    for (; i < chatMessages.size(); ++i) {
        const QJsonObject m = chatMessages.at(i).toObject();
        if (!isSystemLike(m.value(QStringLiteral("role")).toString()))
            break;
        const QString text = contentText(m.value(QStringLiteral("content")));
        if (!text.isEmpty())
            instructions << text;
    }
    if (!instructions.isEmpty())
        body[QStringLiteral("instructions")] = instructions.join(QStringLiteral("\n\n"));

    QJsonArray input;
    for (; i < chatMessages.size(); ++i) {
        const QJsonObject m = chatMessages.at(i).toObject();
        const QString role = m.value(QStringLiteral("role")).toString();

        if (isSystemLike(role)) {
            const QString text = contentText(m.value(QStringLiteral("content")));
            if (text.isEmpty())
                continue;
            input.append(QJsonObject{{QStringLiteral("role"), QStringLiteral("developer")},
                                     {QStringLiteral("content"), text}});
        } else if (role == QStringLiteral("assistant")) {
            const QString text = contentText(m.value(QStringLiteral("content")));
            if (!text.isEmpty()) {
                input.append(QJsonObject{{QStringLiteral("role"), QStringLiteral("assistant")},
                                         {QStringLiteral("content"), text}});
            }
            for (const QJsonValue &tcVal : m.value(QStringLiteral("tool_calls")).toArray()) {
                const QJsonObject tc = tcVal.toObject();
                const QJsonObject fn = tc.value(QStringLiteral("function")).toObject();
                QJsonObject item;
                item[QStringLiteral("type")] = QStringLiteral("function_call");
                item[QStringLiteral("call_id")] = tc.value(QStringLiteral("id")).toString();
                // Echo what the server sent: its own spelling of the name, and
                // the namespace only when it reported one.
                const QString rawName = tc.value(rawNameKey()).toString();
                item[QStringLiteral("name")] = rawName.isEmpty()
                    ? fn.value(QStringLiteral("name")).toString() : rawName;
                const QString ns = tc.value(namespaceKey()).toString();
                if (!ns.isEmpty())
                    item[QStringLiteral("namespace")] = ns;
                const QJsonValue args = fn.value(QStringLiteral("arguments"));
                item[QStringLiteral("arguments")] = args.isString() ? args.toString()
                                                                    : toolOutputText(args);
                input.append(item);
            }
        } else if (role == QStringLiteral("tool")) {
            QJsonObject item;
            item[QStringLiteral("type")] = QStringLiteral("function_call_output");
            item[QStringLiteral("call_id")] = m.value(QStringLiteral("tool_call_id")).toString();
            item[QStringLiteral("output")] = toolOutputText(m.value(QStringLiteral("content")));
            input.append(item);
        } else {
            // user (and anything unknown, which the API would treat as user).
            QJsonObject item;
            item[QStringLiteral("role")] = QStringLiteral("user");
            const QJsonValue content = m.value(QStringLiteral("content"));
            item[QStringLiteral("content")] = content.isArray()
                ? ChatAttachments::toResponsesContent(content)
                : QJsonValue(contentText(content));
            input.append(item);
        }
    }
    body[QStringLiteral("input")] = input;

    const QJsonArray tools = wrapToolsInNamespace(chatTools);
    if (!tools.isEmpty()) {
        body[QStringLiteral("tools")] = tools;
        if (options.sequentialTools)
            body[QStringLiteral("parallel_tool_calls")] = false;
    }

    if (!options.effort.isEmpty()) {
        QJsonObject reasoning;
        reasoning[QStringLiteral("effort")] = options.effort;
        if (options.reasoningSummary)
            reasoning[QStringLiteral("summary")] = QStringLiteral("auto");
        body[QStringLiteral("reasoning")] = reasoning;
    }

    if (!options.promptCacheKey.isEmpty())
        body[QStringLiteral("prompt_cache_key")] = options.promptCacheKey;

    return body;
}

QJsonObject connectionProbeBody(const QString &model)
{
    QJsonArray messages;
    messages.append(QJsonObject{{QStringLiteral("role"), QStringLiteral("user")},
                                {QStringLiteral("content"), QStringLiteral("Reply with: OK")}});
    Options options;
    options.model = model;
    return requestBody(messages, QJsonArray(), options);
}

QStringList droppableParams()
{
    return {QStringLiteral("prompt_cache_key"), QStringLiteral("parallel_tool_calls"),
            QStringLiteral("reasoning.summary")};
}

bool dropParam(QJsonObject &body, const QString &param)
{
    const QString p = param.trimmed();
    if (!droppableParams().contains(p))
        return false;
    if (p == QStringLiteral("reasoning.summary")) {
        QJsonObject reasoning = body.value(QStringLiteral("reasoning")).toObject();
        if (!reasoning.contains(QStringLiteral("summary")))
            return false;
        reasoning.remove(QStringLiteral("summary"));
        body[QStringLiteral("reasoning")] = reasoning;
        return true;
    }
    if (!body.contains(p))
        return false;
    body.remove(p);
    return true;
}

// ---------------------------------------------------------------------------
// Stream
// ---------------------------------------------------------------------------

StreamAccumulator::Call &StreamAccumulator::callAt(int outputIndex)
{
    return _calls[outputIndex];
}

void StreamAccumulator::takeCall(Call &call, const QJsonObject &item)
{
    const QString id = item.value(QStringLiteral("call_id")).toString();
    if (!id.isEmpty())
        call.id = id;
    const QString serverName = item.value(QStringLiteral("name")).toString();
    if (!serverName.isEmpty()) {
        QString nsFromName;
        call.name = stripNamespace(serverName, &nsFromName);
        call.rawName = (call.name != serverName) ? serverName : QString();
    }
    const QString ns = item.value(QStringLiteral("namespace")).toString();
    if (!ns.isEmpty())
        call.ns = ns;
}

QList<StreamEvent> StreamAccumulator::consume(const QString &eventTypeIn, const QJsonObject &data)
{
    QList<StreamEvent> out;
    const QString eventType = eventTypeIn.isEmpty()
        ? data.value(QStringLiteral("type")).toString() : eventTypeIn;
    const int outputIndex = data.value(QStringLiteral("output_index")).toInt(-1);

    auto startCall = [&out](Call &call) {
        if (call.started || call.id.isEmpty() || call.name.isEmpty())
            return;
        call.started = true;
        out.append(StreamEvent{StreamEvent::ToolStarted, call.id, call.name});
    };

    if (eventType == QStringLiteral("response.output_text.delta")
        || eventType == QStringLiteral("response.refusal.delta")) {
        const QString delta = data.value(QStringLiteral("delta")).toString();
        if (!delta.isEmpty()) {
            _text += delta;
            _sawOutput = true;
            out.append(StreamEvent{StreamEvent::Text, QString(), delta});
        }
    } else if (eventType == QStringLiteral("response.reasoning_summary_text.delta")
               || eventType == QStringLiteral("response.reasoning_text.delta")) {
        const QString delta = data.value(QStringLiteral("delta")).toString();
        if (!delta.isEmpty()) {
            _reasoning += delta;
            out.append(StreamEvent{StreamEvent::Reasoning, QString(), delta});
        }
    } else if (eventType == QStringLiteral("response.reasoning_summary_text.done")) {
        // A paragraph break between successive summaries, as on the API-key path.
        _reasoning += QStringLiteral("\n\n");
        out.append(StreamEvent{StreamEvent::Reasoning, QString(), QStringLiteral("\n\n")});
    } else if (eventType == QStringLiteral("response.output_item.added")) {
        const QJsonObject item = data.value(QStringLiteral("item")).toObject();
        if (item.value(QStringLiteral("type")).toString() == QStringLiteral("function_call")
            && outputIndex >= 0) {
            Call &call = callAt(outputIndex);
            takeCall(call, item);
            const QString args = item.value(QStringLiteral("arguments")).toString();
            if (!args.isEmpty())
                call.arguments = args;
            _sawOutput = true;
            startCall(call);
        }
    } else if (eventType == QStringLiteral("response.function_call_arguments.delta")) {
        const QString delta = data.value(QStringLiteral("delta")).toString();
        if (outputIndex >= 0 && !delta.isEmpty()) {
            Call &call = callAt(outputIndex);
            call.arguments += delta;
            _sawOutput = true;
            if (call.started) {
                call.argsStreamed = true;
                out.append(StreamEvent{StreamEvent::ToolArgs, call.id, delta});
            }
        }
    } else if (eventType == QStringLiteral("response.function_call_arguments.done")) {
        if (outputIndex >= 0 && data.contains(QStringLiteral("arguments"))) {
            Call &call = callAt(outputIndex);
            call.arguments = data.value(QStringLiteral("arguments")).toString();
        }
    } else if (eventType == QStringLiteral("response.output_item.done")) {
        const QJsonObject item = data.value(QStringLiteral("item")).toObject();
        if (item.value(QStringLiteral("type")).toString() == QStringLiteral("function_call")
            && outputIndex >= 0) {
            // Authoritative full item - never hand partial JSON to the router.
            Call &call = callAt(outputIndex);
            takeCall(call, item);
            if (item.contains(QStringLiteral("arguments")))
                call.arguments = item.value(QStringLiteral("arguments")).toString();
            _sawOutput = true;
            startCall(call);
            // A call whose arguments came only with this event (no deltas)
            // still shows them live.
            if (call.started && !call.argsStreamed && !call.arguments.isEmpty()) {
                call.argsStreamed = true;
                out.append(StreamEvent{StreamEvent::ToolArgs, call.id, call.arguments});
            }
            if (call.started && !call.done) {
                call.done = true;
                out.append(StreamEvent{StreamEvent::ToolDone, call.id, QString()});
            }
        }
    } else if (eventType == QStringLiteral("response.completed")) {
        _completed = true;
        _response = data.value(QStringLiteral("response")).toObject();
        QJsonObject usage = _response.value(QStringLiteral("usage")).toObject();
        if (usage.isEmpty())
            usage = data.value(QStringLiteral("usage")).toObject();
        if (!usage.isEmpty())
            _usage = usage;
    } else if (eventType == QStringLiteral("response.incomplete")) {
        _incomplete = true;
        _response = data.value(QStringLiteral("response")).toObject();
        _incompleteReason = _response.value(QStringLiteral("incomplete_details")).toObject()
                                .value(QStringLiteral("reason")).toString();
        const QJsonObject usage = _response.value(QStringLiteral("usage")).toObject();
        if (!usage.isEmpty())
            _usage = usage;
    } else if (eventType == QStringLiteral("response.failed")) {
        _failed = true;
        _response = data.value(QStringLiteral("response")).toObject();
        QJsonObject e = _response.value(QStringLiteral("error")).toObject();
        if (e.isEmpty())
            e = data.value(QStringLiteral("error")).toObject();
        _failureCode = errorField(e, "code");
        if (_failureCode.isEmpty())
            _failureCode = errorField(e, "type");
        _failureMessage = errorField(e, "message");
        _failureParam = errorField(e, "param");
    } else if (eventType == QStringLiteral("error")) {
        _failed = true;
        // The error event carries its fields at the top level; some servers
        // nest them under "error".
        QJsonObject e = data.value(QStringLiteral("error")).toObject();
        if (e.isEmpty())
            e = data;
        const QString code = errorField(e, "code");
        _failureCode = code.isEmpty() ? errorField(e, "type") : code;
        if (_failureCode == QStringLiteral("error"))
            _failureCode.clear(); // the event's own "type" field, not a code
        _failureMessage = errorField(e, "message");
        _failureParam = errorField(e, "param");
    }
    return out;
}

Result StreamAccumulator::finish() const
{
    Result r;
    r.completed = _completed && !_failed && !_incomplete;
    r.failed = _failed;
    r.incomplete = _incomplete;
    r.failureCode = _failureCode;
    r.failureMessage = _failureMessage;
    r.failureParam = _failureParam;
    r.incompleteReason = _incompleteReason;
    r.usage = _usage;
    r.reasoning = _reasoning;
    r.text = _text;

    QMap<int, Call> calls = _calls;
    // Fall back to the terminal response object for anything the deltas did
    // not carry (a server that sends only the final event).
    const QJsonArray output = _response.value(QStringLiteral("output")).toArray();
    if (r.text.isEmpty()) {
        for (const QJsonValue &v : output) {
            const QJsonObject item = v.toObject();
            if (item.value(QStringLiteral("type")).toString() != QStringLiteral("message"))
                continue;
            for (const QJsonValue &c : item.value(QStringLiteral("content")).toArray()) {
                const QJsonObject part = c.toObject();
                const QString t = part.value(QStringLiteral("type")).toString();
                if (t == QStringLiteral("output_text") || t == QStringLiteral("refusal")) {
                    r.text += part.value(t == QStringLiteral("refusal") ? QStringLiteral("refusal")
                                                                       : QStringLiteral("text"))
                                  .toString();
                }
            }
        }
    }
    if (calls.isEmpty()) {
        for (int idx = 0; idx < output.size(); ++idx) {
            const QJsonObject item = output.at(idx).toObject();
            if (item.value(QStringLiteral("type")).toString() != QStringLiteral("function_call"))
                continue;
            Call call;
            call.id = item.value(QStringLiteral("call_id")).toString();
            const QString serverName = item.value(QStringLiteral("name")).toString();
            call.name = stripNamespace(serverName);
            call.rawName = (call.name != serverName) ? serverName : QString();
            call.ns = item.value(QStringLiteral("namespace")).toString();
            call.arguments = item.value(QStringLiteral("arguments")).toString();
            calls.insert(idx, call);
        }
    }

    QJsonObject message;
    message[QStringLiteral("role")] = QStringLiteral("assistant");
    QJsonArray toolCalls;
    for (auto it = calls.constBegin(); it != calls.constEnd(); ++it) {
        const Call &call = it.value();
        if (call.id.isEmpty() || call.name.isEmpty())
            continue;
        QJsonObject fn;
        fn[QStringLiteral("name")] = call.name;
        fn[QStringLiteral("arguments")] = call.arguments;
        QJsonObject tc;
        tc[QStringLiteral("id")] = call.id;
        tc[QStringLiteral("type")] = QStringLiteral("function");
        tc[QStringLiteral("function")] = fn;
        if (!call.ns.isEmpty())
            tc[namespaceKey()] = call.ns;
        if (!call.rawName.isEmpty())
            tc[rawNameKey()] = call.rawName;
        toolCalls.append(tc);
    }
    r.toolCalls = toolCalls.size();

    QString finishReason = QStringLiteral("stop");
    if (!toolCalls.isEmpty()) {
        message[QStringLiteral("tool_calls")] = toolCalls;
        message[QStringLiteral("content")] = r.text.isEmpty() ? QJsonValue(QJsonValue::Null)
                                                              : QJsonValue(r.text);
        finishReason = QStringLiteral("tool_calls");
    } else {
        message[QStringLiteral("content")] = r.text;
        if (_incomplete)
            finishReason = QStringLiteral("length");
    }

    QJsonObject choice;
    choice[QStringLiteral("message")] = message;
    choice[QStringLiteral("finish_reason")] = finishReason;
    r.response[QStringLiteral("choices")] = QJsonArray{choice};
    if (!_usage.isEmpty())
        r.response[QStringLiteral("usage")] = chatUsage(_usage);
    const QString model = _response.value(QStringLiteral("model")).toString();
    if (!model.isEmpty())
        r.response[QStringLiteral("model")] = model;
    return r;
}

QJsonObject chatUsage(const QJsonObject &raw)
{
    QJsonObject usage;
    const int in = raw.value(QStringLiteral("input_tokens")).toInt();
    const int out = raw.value(QStringLiteral("output_tokens")).toInt();
    usage[QStringLiteral("prompt_tokens")] = in;
    usage[QStringLiteral("completion_tokens")] = out;
    usage[QStringLiteral("total_tokens")] = raw.contains(QStringLiteral("total_tokens"))
        ? raw.value(QStringLiteral("total_tokens")).toInt() : in + out;
    const QJsonObject details = raw.value(QStringLiteral("input_tokens_details")).toObject();
    if (!details.isEmpty()) {
        usage[QStringLiteral("prompt_tokens_details")] = QJsonObject{
            {QStringLiteral("cached_tokens"), details.value(QStringLiteral("cached_tokens")).toInt()}};
    }
    return usage;
}

// ---------------------------------------------------------------------------
// Errors
// ---------------------------------------------------------------------------

ErrorInfo classify(int httpStatus, const QJsonObject &errorObjIn)
{
    // Accept the whole HTTP body ({"error":{...}}) as well as the error object.
    QJsonObject e = errorObjIn;
    if (e.value(QStringLiteral("error")).isObject())
        e = e.value(QStringLiteral("error")).toObject();

    ErrorInfo info;
    info.code = errorField(e, "code");
    if (info.code.isEmpty())
        info.code = errorField(e, "type");
    info.param = errorField(e, "param");
    // Pattern-based redaction only: this module does not know the live
    // tokens (AiClient redacts those on top).
    const QString message = AiSecrets::redactSecrets(errorField(e, "message").trimmed());
    const QString code = info.code;

    if (code == QStringLiteral("subscription_sharing_usage_limit_exceeded")) {
        info.kind = ErrorKind::PlanLimit;
        info.error = planError(UiText::translate(
            "ChatGptResponses",
            "ChatGPT plan - the usage available to MidiEditor AI is used up for now. Manage usage in "
            "your ChatGPT settings, or switch MidiPilot to your OpenAI API key."));
        return info;
    }
    if (code == QStringLiteral("subscription_sharing_usage_unavailable")) {
        info.kind = ErrorKind::PlanUnavailable;
        info.retriable = true;
        info.baseDelayMs = 1000;
        // Reported once AiClient's own backoff is over: nothing retries it again.
        info.error = AiError::make(
            UiText::translate("ChatGptResponses",
                              "ChatGPT plan usage is temporarily unavailable. Please try again in a moment."),
            UiErrorKind::Quota);
        return info;
    }
    if (code == QStringLiteral("subscription_sharing_user_not_eligible")) {
        info.kind = ErrorKind::NotEligible;
        info.error = planError(UiText::translate(
            "ChatGptResponses",
            "ChatGPT plan - this account or workspace can't use its plan in MidiEditor AI (check your "
            "plan, or ask your workspace admin). You can switch to an OpenAI API key."));
        return info;
    }
    if (code == QStringLiteral("subscription_sharing_unsupported_capability")) {
        info.kind = ErrorKind::Unsupported;
        const QString what = info.param.isEmpty() ? message : info.param;
        const UiText capability = what.isEmpty() ? UiText::translate("ChatGptResponses", "unknown capability")
                                                 : UiText::verbatim(what);
        const QString p = info.param.toLower();
        UiText text;
        if (p.contains(QStringLiteral("image")) || p.contains(QStringLiteral("file"))
            || p.contains(QStringLiteral("attachment")) || p.contains(QStringLiteral("audio"))) {
            text = UiText::translate("ChatGptResponses", "ChatGPT plan - not supported for this request: %1. "
                                                         "Remove the attachment and try again.").arg(capability);
        } else if (p == QStringLiteral("model")) {
            text = UiText::translate("ChatGptResponses", "ChatGPT plan - not supported for this request: %1. "
                                                         "Pick another model.").arg(capability);
        } else {
            text = UiText::translate("ChatGptResponses", "ChatGPT plan - not supported for this request: %1.")
                       .arg(capability);
        }
        info.error = planError(text);
        info.error.providerText = what;
        return info;
    }

    if (httpStatus == 401) {
        info.kind = ErrorKind::Unauthorized;
        info.error = planError(UiText::translate(
            "ChatGptResponses", "ChatGPT plan - your sign-in has expired. Sign in again in Settings > MidiPilot AI."));
        return info;
    }
    if (httpStatus == 429 || code == QStringLiteral("rate_limit_exceeded")) {
        info.kind = ErrorKind::RateLimited;
        info.retriable = true;
        info.baseDelayMs = 2000;
        // A rate limit, reported without its status: AiClient has already
        // retried with backoff, and the agent loop must not retry again on
        // top (the API-key path reports it the same way).
        info.error = AiError::make(
            UiText::translate("ChatGptResponses",
                              "Rate limit reached for the ChatGPT plan. Please wait a moment and "
                              "try again."),
            UiErrorKind::Quota);
        return info;
    }
    if (httpStatus == 408 || httpStatus == 425 || httpStatus == 500 || httpStatus == 502
        || httpStatus == 503 || httpStatus == 504 || httpStatus == 529
        || (httpStatus == 0 && (code == QStringLiteral("server_error")
                                || code == QStringLiteral("server_is_overloaded")))) {
        info.kind = ErrorKind::Transient;
        info.retriable = true;
        info.baseDelayMs = 1000;
        info.error = httpStatus > 0
            ? AiError::http(UiText::translate("ChatGptResponses",
                                              "The ChatGPT plan service is busy or temporarily unavailable (HTTP %1). "
                                              "Please try again in a moment.")
                                .arg(httpStatus),
                            httpStatus)
            : AiError::make(UiText::translate("ChatGptResponses",
                                              "The ChatGPT plan service failed mid-answer (%1, HTTP 500). Please try again.")
                                .arg(code),
                            UiErrorKind::HttpStatus, 500, code);
        return info;
    }

    info.kind = ErrorKind::Other;
    QString detail = message;
    if (detail.isEmpty())
        detail = code;
    const QString quoted = detail.left(300);
    if (httpStatus > 0) {
        info.error = AiError::http(
            detail.isEmpty()
                ? UiText::translate("ChatGptResponses", "ChatGPT plan request failed (HTTP %1).").arg(httpStatus)
                : UiText::translate("ChatGptResponses", "ChatGPT plan request failed (HTTP %1): %2")
                      .arg(httpStatus)
                      .arg(quoted),
            httpStatus, quoted);
    } else {
        info.error = AiError::make(
            detail.isEmpty()
                ? UiText::translate("ChatGptResponses", "The ChatGPT plan answer failed.")
                : UiText::translate("ChatGptResponses", "The ChatGPT plan answer failed: %1").arg(quoted),
            UiErrorKind::Other, 0, quoted);
    }
    return info;
}

AiError interruptedError()
{
    return AiError::make(UiText::translate("ChatGptResponses",
                                           "The ChatGPT plan stream was interrupted before it completed "
                                           "(connection closed)."),
                         UiErrorKind::Network);
}

} // namespace ChatGptResponses
