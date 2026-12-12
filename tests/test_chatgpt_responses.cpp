// Unit tests for src/ai/ChatGptResponses - the wire format of the
// "ChatGPT plan" provider (requests that run on the user's ChatGPT plan).
//
// Pure JSON in / JSON out: request shaping, the SSE stream accumulator fed with
// recorded event sequences, and the error table. No network, no settings.

#include <QCoreApplication>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTest>

#include "../src/ai/ChatGptResponses.h"

namespace {

QJsonObject obj(const char *json)
{
    const QJsonDocument doc = QJsonDocument::fromJson(QByteArray(json));
    return doc.object();
}

QJsonObject msg(const QString &role, const QJsonValue &content)
{
    return QJsonObject{{QStringLiteral("role"), role}, {QStringLiteral("content"), content}};
}

QJsonArray chatTools()
{
    QJsonObject params{{QStringLiteral("type"), QStringLiteral("object")},
                       {QStringLiteral("properties"), QJsonObject()}};
    QJsonObject fn{{QStringLiteral("name"), QStringLiteral("insert_events")},
                   {QStringLiteral("description"), QStringLiteral("Insert MIDI events")},
                   {QStringLiteral("parameters"), params},
                   {QStringLiteral("strict"), true}};
    QJsonObject fn2{{QStringLiteral("name"), QStringLiteral("get_editor_state")},
                    {QStringLiteral("description"), QStringLiteral("Read the editor state")},
                    {QStringLiteral("parameters"), params}};
    return QJsonArray{QJsonObject{{QStringLiteral("type"), QStringLiteral("function")},
                                  {QStringLiteral("function"), fn}},
                      QJsonObject{{QStringLiteral("type"), QStringLiteral("function")},
                                  {QStringLiteral("function"), fn2}}};
}

ChatGptResponses::Options opts(const QString &model = QStringLiteral("gpt-5.5"))
{
    ChatGptResponses::Options o;
    o.model = model;
    return o;
}

// Feeds (eventType, json) pairs; returns every live event.
QList<ChatGptResponses::StreamEvent> feed(ChatGptResponses::StreamAccumulator &acc,
                                          const QList<QPair<const char *, const char *>> &events)
{
    QList<ChatGptResponses::StreamEvent> out;
    for (const auto &e : events)
        out += acc.consume(QString::fromLatin1(e.first), obj(e.second));
    return out;
}

} // namespace

class TestChatGptResponses : public QObject {
    Q_OBJECT

private slots:
    // ---- request shaping ---------------------------------------------------

    void requestBody_instructionsFromLeadingSystemMessages()
    {
        QJsonArray messages;
        messages.append(msg(QStringLiteral("system"), QStringLiteral("You are MidiPilot.")));
        messages.append(msg(QStringLiteral("developer"), QStringLiteral("Profile rules.")));
        messages.append(msg(QStringLiteral("user"), QStringLiteral("hi")));
        messages.append(msg(QStringLiteral("assistant"), QStringLiteral("hello")));
        messages.append(msg(QStringLiteral("system"), QStringLiteral("State: bar 4.")));
        messages.append(msg(QStringLiteral("developer"), QStringLiteral("FFXIV mode.")));

        const QJsonObject body = ChatGptResponses::requestBody(messages, QJsonArray(), opts());
        QCOMPARE(body.value(QStringLiteral("instructions")).toString(),
                 QStringLiteral("You are MidiPilot.\n\nProfile rules."));

        const QJsonArray input = body.value(QStringLiteral("input")).toArray();
        QCOMPARE(input.size(), 4);
        QCOMPARE(input[0].toObject().value(QStringLiteral("role")).toString(), QStringLiteral("user"));
        QCOMPARE(input[1].toObject().value(QStringLiteral("role")).toString(), QStringLiteral("assistant"));
        QCOMPARE(input[2].toObject().value(QStringLiteral("role")).toString(), QStringLiteral("developer"));
        QCOMPARE(input[2].toObject().value(QStringLiteral("content")).toString(),
                 QStringLiteral("State: bar 4."));
        QCOMPARE(input[3].toObject().value(QStringLiteral("role")).toString(), QStringLiteral("developer"));
        // A system item in "input" is rejected by the plan - never produced.
        for (const QJsonValue &v : input)
            QVERIFY(v.toObject().value(QStringLiteral("role")).toString() != QStringLiteral("system"));
    }

    void requestBody_noLeadingSystem_noInstructions()
    {
        QJsonArray messages{msg(QStringLiteral("user"), QStringLiteral("hi"))};
        const QJsonObject body = ChatGptResponses::requestBody(messages, QJsonArray(), opts());
        QVERIFY(!body.contains(QStringLiteral("instructions")));
        QCOMPARE(body.value(QStringLiteral("input")).toArray().size(), 1);
    }

    void requestBody_requiredFieldsSet_forbiddenFieldsAbsent()
    {
        QJsonArray messages{msg(QStringLiteral("system"), QStringLiteral("sys")),
                            msg(QStringLiteral("user"), QStringLiteral("hi"))};
        ChatGptResponses::Options o = opts();
        o.effort = QStringLiteral("high");
        o.sequentialTools = true;
        o.promptCacheKey = QStringLiteral("midieditor-ai:gpt-5:agent:v1");
        const QJsonObject body = ChatGptResponses::requestBody(messages, chatTools(), o);

        QCOMPARE(body.value(QStringLiteral("model")).toString(), QStringLiteral("gpt-5.5"));
        QVERIFY(body.value(QStringLiteral("stream")).isBool());
        QCOMPARE(body.value(QStringLiteral("stream")).toBool(), true);
        QVERIFY(body.value(QStringLiteral("store")).isBool());
        QCOMPARE(body.value(QStringLiteral("store")).toBool(), false);

        const char *forbidden[] = {
            "background", "conversation", "max_output_tokens", "max_tool_calls", "metadata",
            "moderation", "multi_agent", "prompt", "prompt_cache_retention", "safety_identifier",
            "temperature", "top_logprobs", "top_p", "truncation", "user", "previous_response_id",
            // Chat Completions leftovers must not leak in either.
            "messages", "max_completion_tokens", "max_tokens", "stream_options", "reasoning_effort"};
        for (const char *f : forbidden) {
            QVERIFY2(!body.contains(QLatin1String(f)),
                     qPrintable(QStringLiteral("forbidden field present: ") + QLatin1String(f)));
        }
    }

    void requestBody_toolsOnlyInsideTheNamespace()
    {
        QJsonArray messages{msg(QStringLiteral("user"), QStringLiteral("hi"))};
        ChatGptResponses::Options o = opts();
        o.sequentialTools = true;
        const QJsonObject body = ChatGptResponses::requestBody(messages, chatTools(), o);

        const QJsonArray tools = body.value(QStringLiteral("tools")).toArray();
        QCOMPARE(tools.size(), 1);
        const QJsonObject ns = tools[0].toObject();
        QCOMPARE(ns.value(QStringLiteral("type")).toString(), QStringLiteral("namespace"));
        QCOMPARE(ns.value(QStringLiteral("name")).toString(), ChatGptResponses::toolNamespace());
        const QJsonArray inner = ns.value(QStringLiteral("tools")).toArray();
        QCOMPARE(inner.size(), 2);
        const QJsonObject first = inner[0].toObject();
        QCOMPARE(first.value(QStringLiteral("type")).toString(), QStringLiteral("function"));
        QCOMPARE(first.value(QStringLiteral("name")).toString(), QStringLiteral("insert_events"));
        QCOMPARE(first.value(QStringLiteral("strict")).toBool(), true);
        QVERIFY(first.value(QStringLiteral("parameters")).isObject());
        QVERIFY(!first.contains(QStringLiteral("function")));
        QVERIFY(!inner[1].toObject().contains(QStringLiteral("strict")));
        // Sequential tools only make sense with tools.
        QCOMPARE(body.value(QStringLiteral("parallel_tool_calls")).toBool(true), false);

        const QJsonObject plain = ChatGptResponses::requestBody(messages, QJsonArray(), o);
        QVERIFY(!plain.contains(QStringLiteral("tools")));
        QVERIFY(!plain.contains(QStringLiteral("parallel_tool_calls")));

        o.sequentialTools = false;
        QVERIFY(!ChatGptResponses::requestBody(messages, chatTools(), o)
                     .contains(QStringLiteral("parallel_tool_calls")));
    }

    void requestBody_echoesFunctionCallsAndNamespaceOnlyWhenReceived()
    {
        QJsonObject fn1{{QStringLiteral("name"), QStringLiteral("insert_events")},
                        {QStringLiteral("arguments"), QStringLiteral("{\"track\":1}")}};
        QJsonObject tc1{{QStringLiteral("id"), QStringLiteral("call_1")},
                        {QStringLiteral("type"), QStringLiteral("function")},
                        {QStringLiteral("function"), fn1},
                        {ChatGptResponses::namespaceKey(), QStringLiteral("midieditor")},
                        {ChatGptResponses::rawNameKey(), QStringLiteral("midieditor.insert_events")}};
        QJsonObject fn2{{QStringLiteral("name"), QStringLiteral("get_editor_state")},
                        {QStringLiteral("arguments"), QStringLiteral("{}")}};
        QJsonObject tc2{{QStringLiteral("id"), QStringLiteral("call_2")},
                        {QStringLiteral("type"), QStringLiteral("function")},
                        {QStringLiteral("function"), fn2}};
        QJsonObject assistant{{QStringLiteral("role"), QStringLiteral("assistant")},
                              {QStringLiteral("content"), QStringLiteral("Working on it.")},
                              {QStringLiteral("tool_calls"), QJsonArray{tc1, tc2}}};
        QJsonObject tool1{{QStringLiteral("role"), QStringLiteral("tool")},
                          {QStringLiteral("tool_call_id"), QStringLiteral("call_1")},
                          {QStringLiteral("content"), QStringLiteral("{\"ok\":true}")}};
        QJsonObject tool2{{QStringLiteral("role"), QStringLiteral("tool")},
                          {QStringLiteral("tool_call_id"), QStringLiteral("call_2")},
                          {QStringLiteral("content"), QJsonObject{{QStringLiteral("bars"), 8}}}};
        QJsonArray messages{msg(QStringLiteral("system"), QStringLiteral("sys")),
                            msg(QStringLiteral("user"), QStringLiteral("write a melody")),
                            assistant, tool1, tool2};

        const QJsonArray input = ChatGptResponses::requestBody(messages, chatTools(), opts())
                                     .value(QStringLiteral("input")).toArray();
        QCOMPARE(input.size(), 6);
        QCOMPARE(input[1].toObject().value(QStringLiteral("role")).toString(), QStringLiteral("assistant"));
        QCOMPARE(input[1].toObject().value(QStringLiteral("content")).toString(),
                 QStringLiteral("Working on it."));

        const QJsonObject call1 = input[2].toObject();
        QCOMPARE(call1.value(QStringLiteral("type")).toString(), QStringLiteral("function_call"));
        QCOMPARE(call1.value(QStringLiteral("call_id")).toString(), QStringLiteral("call_1"));
        QCOMPARE(call1.value(QStringLiteral("name")).toString(), QStringLiteral("midieditor.insert_events"));
        QCOMPARE(call1.value(QStringLiteral("namespace")).toString(), QStringLiteral("midieditor"));
        QCOMPARE(call1.value(QStringLiteral("arguments")).toString(), QStringLiteral("{\"track\":1}"));
        // Internal bookkeeping keys never go on the wire.
        QVERIFY(!call1.contains(ChatGptResponses::namespaceKey()));
        QVERIFY(!call1.contains(ChatGptResponses::rawNameKey()));

        const QJsonObject call2 = input[3].toObject();
        QCOMPARE(call2.value(QStringLiteral("name")).toString(), QStringLiteral("get_editor_state"));
        QVERIFY(!call2.contains(QStringLiteral("namespace")));

        const QJsonObject out1 = input[4].toObject();
        QCOMPARE(out1.value(QStringLiteral("type")).toString(), QStringLiteral("function_call_output"));
        QCOMPARE(out1.value(QStringLiteral("call_id")).toString(), QStringLiteral("call_1"));
        QCOMPARE(out1.value(QStringLiteral("output")).toString(), QStringLiteral("{\"ok\":true}"));
        // A non-string tool result is sent as its JSON text.
        QCOMPARE(input[5].toObject().value(QStringLiteral("output")).toString(),
                 QStringLiteral("{\"bars\":8}"));
    }

    void requestBody_attachmentsBecomeResponsesParts()
    {
        const QByteArray png = QByteArray::fromHex("89504e470d0a1a0a");
        QJsonArray parts;
        parts.append(QJsonObject{{QStringLiteral("type"), QStringLiteral("text")},
                                 {QStringLiteral("text"), QStringLiteral("what is this?")}});
        parts.append(QJsonObject{
            {QStringLiteral("type"), QStringLiteral("image_url")},
            {QStringLiteral("image_url"),
             QJsonObject{{QStringLiteral("url"), QStringLiteral("data:image/png;base64,")
                                                     + QString::fromLatin1(png.toBase64())}}}});
        QJsonArray messages{msg(QStringLiteral("user"), parts)};
        const QJsonArray content = ChatGptResponses::requestBody(messages, QJsonArray(), opts())
                                       .value(QStringLiteral("input")).toArray()[0].toObject()
                                       .value(QStringLiteral("content")).toArray();
        QCOMPARE(content.size(), 2);
        QCOMPARE(content[0].toObject().value(QStringLiteral("type")).toString(), QStringLiteral("input_text"));
        QCOMPARE(content[1].toObject().value(QStringLiteral("type")).toString(), QStringLiteral("input_image"));
    }

    void requestBody_reasoningAndCacheKeyOnlyWhenGiven()
    {
        QJsonArray messages{msg(QStringLiteral("user"), QStringLiteral("hi"))};
        ChatGptResponses::Options o = opts();
        QJsonObject body = ChatGptResponses::requestBody(messages, QJsonArray(), o);
        QVERIFY(!body.contains(QStringLiteral("reasoning")));
        QVERIFY(!body.contains(QStringLiteral("prompt_cache_key")));

        o.effort = QStringLiteral("medium");
        o.promptCacheKey = QStringLiteral("k");
        body = ChatGptResponses::requestBody(messages, QJsonArray(), o);
        const QJsonObject reasoning = body.value(QStringLiteral("reasoning")).toObject();
        QCOMPARE(reasoning.value(QStringLiteral("effort")).toString(), QStringLiteral("medium"));
        QCOMPARE(reasoning.value(QStringLiteral("summary")).toString(), QStringLiteral("auto"));
        QCOMPARE(body.value(QStringLiteral("prompt_cache_key")).toString(), QStringLiteral("k"));

        o.reasoningSummary = false;
        body = ChatGptResponses::requestBody(messages, QJsonArray(), o);
        QVERIFY(!body.value(QStringLiteral("reasoning")).toObject().contains(QStringLiteral("summary")));
    }

    void connectionProbeBody_isAPlainStreamedTurn()
    {
        const QJsonObject body = ChatGptResponses::connectionProbeBody(QStringLiteral("gpt-5.5"));
        QCOMPARE(body.value(QStringLiteral("stream")).toBool(), true);
        QCOMPARE(body.value(QStringLiteral("store")).toBool(true), false);
        QVERIFY(!body.contains(QStringLiteral("tools")));
        QCOMPARE(body.value(QStringLiteral("input")).toArray().size(), 1);
    }

    void stripNamespace_acceptsEverySpelling()
    {
        QString ns;
        QCOMPARE(ChatGptResponses::stripNamespace(QStringLiteral("midieditor.insert_events"), &ns),
                 QStringLiteral("insert_events"));
        QCOMPARE(ns, QStringLiteral("midieditor"));
        QCOMPARE(ChatGptResponses::stripNamespace(QStringLiteral("midieditor__insert_events"), &ns),
                 QStringLiteral("insert_events"));
        QCOMPARE(ChatGptResponses::stripNamespace(QStringLiteral("midieditor/insert_events"), &ns),
                 QStringLiteral("insert_events"));
        QCOMPARE(ChatGptResponses::stripNamespace(QStringLiteral("midieditor:insert_events"), &ns),
                 QStringLiteral("insert_events"));
        QCOMPARE(ChatGptResponses::stripNamespace(QStringLiteral("insert_events"), &ns),
                 QStringLiteral("insert_events"));
        QVERIFY(ns.isEmpty());
        // Only our namespace, and only with a separator and a name after it.
        QCOMPARE(ChatGptResponses::stripNamespace(QStringLiteral("other.insert_events"), &ns),
                 QStringLiteral("other.insert_events"));
        QCOMPARE(ChatGptResponses::stripNamespace(QStringLiteral("midieditorx"), &ns),
                 QStringLiteral("midieditorx"));
        QCOMPARE(ChatGptResponses::stripNamespace(QStringLiteral("midieditor."), &ns),
                 QStringLiteral("midieditor."));
        QCOMPARE(ChatGptResponses::stripNamespace(QStringLiteral("midieditor.x")), QStringLiteral("x"));
    }

    void dropParam_onlyTheDocumentedOptionalFields()
    {
        QCOMPARE(ChatGptResponses::droppableParams(),
                 (QStringList{QStringLiteral("prompt_cache_key"), QStringLiteral("parallel_tool_calls"),
                              QStringLiteral("reasoning.summary")}));

        QJsonArray messages{msg(QStringLiteral("user"), QStringLiteral("hi"))};
        ChatGptResponses::Options o = opts();
        o.effort = QStringLiteral("low");
        o.sequentialTools = true;
        o.promptCacheKey = QStringLiteral("k");
        QJsonObject body = ChatGptResponses::requestBody(messages, chatTools(), o);

        QVERIFY(ChatGptResponses::dropParam(body, QStringLiteral("prompt_cache_key")));
        QVERIFY(!body.contains(QStringLiteral("prompt_cache_key")));
        QVERIFY(!ChatGptResponses::dropParam(body, QStringLiteral("prompt_cache_key"))); // already gone

        QVERIFY(ChatGptResponses::dropParam(body, QStringLiteral("parallel_tool_calls")));
        QVERIFY(!body.contains(QStringLiteral("parallel_tool_calls")));

        QVERIFY(ChatGptResponses::dropParam(body, QStringLiteral("reasoning.summary")));
        QVERIFY(body.contains(QStringLiteral("reasoning")));
        QCOMPARE(body.value(QStringLiteral("reasoning")).toObject().value(QStringLiteral("effort")).toString(),
                 QStringLiteral("low"));
        QVERIFY(!body.value(QStringLiteral("reasoning")).toObject().contains(QStringLiteral("summary")));

        // Never anything that changes what the request is.
        for (const char *p : {"model", "input", "tools", "stream", "store", "reasoning",
                              "instructions", "temperature"}) {
            QVERIFY2(!ChatGptResponses::dropParam(body, QLatin1String(p)), p);
        }
        QVERIFY(body.contains(QStringLiteral("tools")));
        QCOMPARE(body.value(QStringLiteral("stream")).toBool(), true);
    }

    // ---- stream ------------------------------------------------------------

    void stream_textReasoningCompletedWithUsage()
    {
        ChatGptResponses::StreamAccumulator acc;
        const auto events = feed(acc, {
            {"response.created", "{\"type\":\"response.created\",\"response\":{\"id\":\"resp_1\"}}"},
            {"response.reasoning_summary_text.delta", "{\"delta\":\"Thinking\"}"},
            {"response.reasoning_summary_text.done", "{}"},
            {"response.output_text.delta", "{\"delta\":\"Hel\"}"},
            {"response.output_text.delta", "{\"delta\":\"lo\"}"},
            {"response.completed",
             "{\"response\":{\"model\":\"gpt-5.5\",\"status\":\"completed\",\"usage\":"
             "{\"input_tokens\":120,\"output_tokens\":30,\"total_tokens\":150,"
             "\"input_tokens_details\":{\"cached_tokens\":100}}}}"}});

        QCOMPARE(events.size(), 4);
        QCOMPARE(events[0].kind, ChatGptResponses::StreamEvent::Reasoning);
        QCOMPARE(events[0].text, QStringLiteral("Thinking"));
        QCOMPARE(events[2].kind, ChatGptResponses::StreamEvent::Text);
        QVERIFY(acc.sawOutput());

        const ChatGptResponses::Result r = acc.finish();
        QVERIFY(r.completed);
        QVERIFY(!r.failed);
        QVERIFY(!r.incomplete);
        QCOMPARE(r.text, QStringLiteral("Hello"));
        QCOMPARE(r.reasoning, QStringLiteral("Thinking\n\n"));
        QCOMPARE(r.toolCalls, 0);
        QCOMPARE(r.usage.value(QStringLiteral("input_tokens")).toInt(), 120);

        const QJsonObject choice = r.response.value(QStringLiteral("choices")).toArray()[0].toObject();
        QCOMPARE(choice.value(QStringLiteral("finish_reason")).toString(), QStringLiteral("stop"));
        QCOMPARE(choice.value(QStringLiteral("message")).toObject().value(QStringLiteral("content")).toString(),
                 QStringLiteral("Hello"));
        const QJsonObject usage = r.response.value(QStringLiteral("usage")).toObject();
        QCOMPARE(usage.value(QStringLiteral("prompt_tokens")).toInt(), 120);
        QCOMPARE(usage.value(QStringLiteral("completion_tokens")).toInt(), 30);
        QCOMPARE(usage.value(QStringLiteral("total_tokens")).toInt(), 150);
        QCOMPARE(usage.value(QStringLiteral("prompt_tokens_details")).toObject()
                     .value(QStringLiteral("cached_tokens")).toInt(), 100);
    }

    void stream_namespacedFunctionCall()
    {
        ChatGptResponses::StreamAccumulator acc;
        const auto events = feed(acc, {
            {"response.output_item.added",
             "{\"output_index\":1,\"item\":{\"type\":\"function_call\",\"call_id\":\"call_9\","
             "\"name\":\"insert_events\",\"namespace\":\"midieditor\",\"arguments\":\"\"}}"},
            {"response.function_call_arguments.delta", "{\"output_index\":1,\"delta\":\"{\\\"tr\"}"},
            {"response.function_call_arguments.delta", "{\"output_index\":1,\"delta\":\"ack\\\":1}\"}"},
            {"response.output_item.done",
             "{\"output_index\":1,\"item\":{\"type\":\"function_call\",\"call_id\":\"call_9\","
             "\"name\":\"insert_events\",\"namespace\":\"midieditor\",\"arguments\":\"{\\\"track\\\":1}\"}}"},
            {"response.output_item.added",
             "{\"output_index\":2,\"item\":{\"type\":\"function_call\",\"call_id\":\"call_10\","
             "\"name\":\"midieditor.get_editor_state\"}}"},
            {"response.output_item.done",
             "{\"output_index\":2,\"item\":{\"type\":\"function_call\",\"call_id\":\"call_10\","
             "\"name\":\"midieditor.get_editor_state\",\"arguments\":\"{}\"}}"},
            {"response.completed", "{\"response\":{\"status\":\"completed\"}}"}});

        // Started (bare name), two fragments, done; then the second call.
        QVERIFY(events.size() >= 6);
        QCOMPARE(events[0].kind, ChatGptResponses::StreamEvent::ToolStarted);
        QCOMPARE(events[0].id, QStringLiteral("call_9"));
        QCOMPARE(events[0].text, QStringLiteral("insert_events"));
        QCOMPARE(events[1].kind, ChatGptResponses::StreamEvent::ToolArgs);
        QCOMPARE(events[3].kind, ChatGptResponses::StreamEvent::ToolDone);
        QCOMPARE(events[4].kind, ChatGptResponses::StreamEvent::ToolStarted);
        QCOMPARE(events[4].text, QStringLiteral("get_editor_state"));

        const ChatGptResponses::Result r = acc.finish();
        QVERIFY(r.completed);
        QCOMPARE(r.toolCalls, 2);
        const QJsonObject choice = r.response.value(QStringLiteral("choices")).toArray()[0].toObject();
        QCOMPARE(choice.value(QStringLiteral("finish_reason")).toString(), QStringLiteral("tool_calls"));
        const QJsonObject message = choice.value(QStringLiteral("message")).toObject();
        QVERIFY(message.value(QStringLiteral("content")).isNull());
        const QJsonArray calls = message.value(QStringLiteral("tool_calls")).toArray();
        const QJsonObject c1 = calls[0].toObject();
        QCOMPARE(c1.value(QStringLiteral("id")).toString(), QStringLiteral("call_9"));
        QCOMPARE(c1.value(QStringLiteral("function")).toObject().value(QStringLiteral("name")).toString(),
                 QStringLiteral("insert_events"));
        QCOMPARE(c1.value(QStringLiteral("function")).toObject().value(QStringLiteral("arguments")).toString(),
                 QStringLiteral("{\"track\":1}"));
        QCOMPARE(c1.value(ChatGptResponses::namespaceKey()).toString(), QStringLiteral("midieditor"));
        QVERIFY(!c1.contains(ChatGptResponses::rawNameKey()));
        const QJsonObject c2 = calls[1].toObject();
        QCOMPARE(c2.value(QStringLiteral("function")).toObject().value(QStringLiteral("name")).toString(),
                 QStringLiteral("get_editor_state"));
        QCOMPARE(c2.value(ChatGptResponses::rawNameKey()).toString(),
                 QStringLiteral("midieditor.get_editor_state"));
        QVERIFY(!c2.contains(ChatGptResponses::namespaceKey()));

        // The next request echoes exactly what the server sent.
        QJsonObject assistant = message;
        QJsonArray messages{msg(QStringLiteral("user"), QStringLiteral("go")), assistant};
        const QJsonArray input = ChatGptResponses::requestBody(messages, chatTools(), opts())
                                     .value(QStringLiteral("input")).toArray();
        QCOMPARE(input.size(), 3);
        QCOMPARE(input[1].toObject().value(QStringLiteral("namespace")).toString(), QStringLiteral("midieditor"));
        QCOMPARE(input[1].toObject().value(QStringLiteral("name")).toString(), QStringLiteral("insert_events"));
        QVERIFY(!input[2].toObject().contains(QStringLiteral("namespace")));
        QCOMPARE(input[2].toObject().value(QStringLiteral("name")).toString(),
                 QStringLiteral("midieditor.get_editor_state"));
    }

    void stream_incompleteIsNotSuccess()
    {
        ChatGptResponses::StreamAccumulator acc;
        feed(acc, {{"response.output_text.delta", "{\"delta\":\"partial\"}"},
                   {"response.incomplete",
                    "{\"response\":{\"status\":\"incomplete\",\"incomplete_details\":"
                    "{\"reason\":\"max_output_tokens\"},\"usage\":{\"input_tokens\":5,\"output_tokens\":9}}}"}});
        const ChatGptResponses::Result r = acc.finish();
        QVERIFY(!r.completed);
        QVERIFY(r.incomplete);
        QCOMPARE(r.incompleteReason, QStringLiteral("max_output_tokens"));
        QCOMPARE(r.text, QStringLiteral("partial"));
        QCOMPARE(r.response.value(QStringLiteral("choices")).toArray()[0].toObject()
                     .value(QStringLiteral("finish_reason")).toString(), QStringLiteral("length"));
    }

    void stream_usageLimitArrivesMidStreamAsFailed()
    {
        ChatGptResponses::StreamAccumulator acc;
        feed(acc, {{"response.output_text.delta", "{\"delta\":\"Sure, \"}"},
                   {"response.failed",
                    "{\"response\":{\"status\":\"failed\",\"error\":{\"code\":"
                    "\"subscription_sharing_usage_limit_exceeded\",\"message\":\"Usage limit reached.\"}}}"}});
        QVERIFY(acc.sawOutput());
        const ChatGptResponses::Result r = acc.finish();
        QVERIFY(r.failed);
        QVERIFY(!r.completed);
        QCOMPARE(r.failureCode, QStringLiteral("subscription_sharing_usage_limit_exceeded"));

        QJsonObject e{{QStringLiteral("code"), r.failureCode},
                      {QStringLiteral("message"), r.failureMessage}};
        const ChatGptResponses::ErrorInfo info = ChatGptResponses::classify(0, e);
        QCOMPARE(info.kind, ChatGptResponses::ErrorKind::PlanLimit);
        QVERIFY(!info.retriable);
    }

    void stream_errorEventFailsTheStream()
    {
        ChatGptResponses::StreamAccumulator acc;
        feed(acc, {{"error", "{\"type\":\"error\",\"code\":\"server_error\",\"message\":\"boom\",\"param\":null}"}});
        const ChatGptResponses::Result r = acc.finish();
        QVERIFY(r.failed);
        QCOMPARE(r.failureCode, QStringLiteral("server_error"));
        QCOMPARE(r.failureMessage, QStringLiteral("boom"));
        QCOMPARE(ChatGptResponses::classify(0, QJsonObject{{QStringLiteral("code"), r.failureCode}}).kind,
                 ChatGptResponses::ErrorKind::Transient);

        // The event type may come from the JSON when the event: line is missing.
        ChatGptResponses::StreamAccumulator acc2;
        acc2.consume(QString(), obj("{\"type\":\"error\",\"error\":{\"code\":\"x_code\",\"message\":\"m\"}}"));
        QCOMPARE(acc2.finish().failureCode, QStringLiteral("x_code"));
    }

    void stream_truncatedStreamIsNotCompleted()
    {
        ChatGptResponses::StreamAccumulator acc;
        feed(acc, {{"response.output_text.delta", "{\"delta\":\"Half an ans\"}"}});
        const ChatGptResponses::Result r = acc.finish();
        QVERIFY(!r.completed);
        QVERIFY(!r.failed);
        QVERIFY(!r.incomplete);
        QVERIFY(acc.sawOutput());

        ChatGptResponses::StreamAccumulator empty;
        QVERIFY(!empty.sawOutput());
        QVERIFY(!empty.finish().completed);
    }

    void stream_eventTypeFromDataWhenNoEventLine()
    {
        ChatGptResponses::StreamAccumulator acc;
        const auto ev = acc.consume(QString(), obj("{\"type\":\"response.output_text.delta\",\"delta\":\"x\"}"));
        QCOMPARE(ev.size(), 1);
        QCOMPARE(ev[0].kind, ChatGptResponses::StreamEvent::Text);
    }

    void stream_terminalResponseFillsWhatTheDeltasMissed()
    {
        ChatGptResponses::StreamAccumulator acc;
        feed(acc, {{"response.completed",
                    "{\"response\":{\"status\":\"completed\",\"output\":["
                    "{\"type\":\"reasoning\",\"summary\":[]},"
                    "{\"type\":\"message\",\"content\":[{\"type\":\"output_text\",\"text\":\"Done.\"}]},"
                    "{\"type\":\"function_call\",\"call_id\":\"c1\",\"name\":\"midieditor__get_editor_state\","
                    "\"arguments\":\"{}\"}]}}"}});
        const ChatGptResponses::Result r = acc.finish();
        QVERIFY(r.completed);
        QCOMPARE(r.text, QStringLiteral("Done."));
        QCOMPARE(r.toolCalls, 1);
        const QJsonObject call = r.response.value(QStringLiteral("choices")).toArray()[0].toObject()
                                     .value(QStringLiteral("message")).toObject()
                                     .value(QStringLiteral("tool_calls")).toArray()[0].toObject();
        QCOMPARE(call.value(QStringLiteral("function")).toObject().value(QStringLiteral("name")).toString(),
                 QStringLiteral("get_editor_state"));
    }

    // ---- errors ------------------------------------------------------------

    void classify_everyPlanCode()
    {
        using K = ChatGptResponses::ErrorKind;
        auto body = [](const char *code, const char *param = nullptr) {
            QJsonObject e{{QStringLiteral("code"), QLatin1String(code)},
                          {QStringLiteral("message"), QStringLiteral("server text")}};
            if (param)
                e[QStringLiteral("param")] = QLatin1String(param);
            return QJsonObject{{QStringLiteral("error"), e}}; // the whole HTTP body
        };
        const QString prefix = ChatGptResponses::planErrorPrefix();

        ChatGptResponses::ErrorInfo i = ChatGptResponses::classify(
            429, body("subscription_sharing_usage_limit_exceeded"));
        QCOMPARE(i.kind, K::PlanLimit);
        QVERIFY(!i.retriable);
        QCOMPARE(i.error.kind(), UiErrorKind::PlanError);
        QVERIFY(i.error.isTerminal());
        QVERIFY(i.error.message.english().startsWith(prefix));
        QVERIFY(i.error.message.english().contains(QStringLiteral("Manage usage")));
        QVERIFY(i.error.message.english().contains(QStringLiteral("API key")));
        // No reset time is ever invented.
        QVERIFY(!i.error.message.english().contains(QStringLiteral("minute")));
        QVERIFY(!i.error.message.english().contains(QStringLiteral("hour")));

        i = ChatGptResponses::classify(503, body("subscription_sharing_usage_unavailable"));
        QCOMPARE(i.kind, K::PlanUnavailable);
        QVERIFY(i.retriable);
        QCOMPARE(i.baseDelayMs, 1000);
        QVERIFY(!i.error.message.english().startsWith(prefix));
        // Reported only after AiClient's own backoff: nothing retries it again.
        QCOMPARE(i.error.kind(), UiErrorKind::Quota);
        QCOMPARE(AiErrors::retryKind(i.error), AiRetryKind::None);

        i = ChatGptResponses::classify(403, body("subscription_sharing_user_not_eligible"));
        QCOMPARE(i.kind, K::NotEligible);
        QVERIFY(!i.retriable);
        QCOMPARE(i.error.kind(), UiErrorKind::PlanError);
        QVERIFY(i.error.message.english().startsWith(prefix));

        i = ChatGptResponses::classify(400, body("subscription_sharing_unsupported_capability",
                                                 "input_file"));
        QCOMPARE(i.kind, K::Unsupported);
        QCOMPARE(i.param, QStringLiteral("input_file"));
        QCOMPARE(i.error.kind(), UiErrorKind::PlanError);
        // A plan error reports no status, so no attachment is taken out for it.
        QCOMPARE(i.error.httpStatus, 0);
        QVERIFY(i.error.message.english().startsWith(prefix));
        QVERIFY(i.error.message.english().contains(QStringLiteral("input_file")));
        QVERIFY(i.error.message.english().contains(QStringLiteral("attachment")));
        QVERIFY(i.error.message.display().contains(QStringLiteral("input_file")));
        QCOMPARE(i.error.message.english(),
                 prefix + QStringLiteral("not supported for this request: input_file. "
                                         "Remove the attachment and try again."));

        i = ChatGptResponses::classify(400, body("subscription_sharing_unsupported_capability", "model"));
        QVERIFY(i.error.message.english().contains(QStringLiteral("another model")));

        // The same codes mid-stream (status 0, the bare error object).
        QCOMPARE(ChatGptResponses::classify(0, QJsonObject{{QStringLiteral("code"),
                     QStringLiteral("subscription_sharing_user_not_eligible")}}).kind, K::NotEligible);
    }

    void classify_httpStatuses()
    {
        using K = ChatGptResponses::ErrorKind;
        const QString prefix = ChatGptResponses::planErrorPrefix();

        ChatGptResponses::ErrorInfo i = ChatGptResponses::classify(401, QJsonObject());
        QCOMPARE(i.kind, K::Unauthorized);
        QCOMPARE(i.error.kind(), UiErrorKind::PlanError);
        QVERIFY(i.error.message.english().startsWith(prefix));

        i = ChatGptResponses::classify(429, obj("{\"error\":{\"code\":\"rate_limit_exceeded\"}}"));
        QCOMPARE(i.kind, K::RateLimited);
        QVERIFY(i.retriable);
        QVERIFY(!i.error.message.english().startsWith(prefix));
        // A rate limit after AiClient's backoff reports no status: not retried again.
        QCOMPARE(i.error.kind(), UiErrorKind::Quota);
        QCOMPARE(i.error.httpStatus, 0);
        QCOMPARE(AiErrors::retryKind(i.error), AiRetryKind::None);

        i = ChatGptResponses::classify(503, QJsonObject());
        QCOMPARE(i.kind, K::Transient);
        QVERIFY(i.retriable);
        QVERIFY(i.error.message.english().contains(QStringLiteral("HTTP 503")));
        QCOMPARE(i.error.kind(), UiErrorKind::HttpStatus);
        QCOMPARE(i.error.httpStatus, 503);
        QCOMPARE(AiErrors::retryKind(i.error), AiRetryKind::Network);

        for (int s : {500, 502, 504}) {
            i = ChatGptResponses::classify(s, QJsonObject());
            QCOMPARE(i.kind, K::Transient);
            QCOMPARE(i.error.httpStatus, s);
        }
        // Mid-stream server_error: worded with HTTP 500, and retried as such.
        i = ChatGptResponses::classify(0, QJsonObject{{QStringLiteral("code"), QStringLiteral("server_error")}});
        QCOMPARE(i.kind, K::Transient);
        QCOMPARE(i.error.httpStatus, 500);
        QCOMPARE(AiErrors::retryKind(i.error), AiRetryKind::Network);

        i = ChatGptResponses::classify(400, obj("{\"error\":{\"message\":\"Unknown model x\",\"code\":\"model_not_found\"}}"));
        QCOMPARE(i.kind, K::Other);
        QVERIFY(!i.retriable);
        QVERIFY(i.error.message.english().contains(QStringLiteral("Unknown model x")));
        QVERIFY(!i.error.message.english().startsWith(prefix));
        QCOMPARE(i.error.httpStatus, 400);
        QCOMPARE(i.error.providerText, QStringLiteral("Unknown model x"));
        QCOMPARE(AiErrors::retryKind(i.error), AiRetryKind::None);
    }

    void classify_redactsTokensInServerText()
    {
        const ChatGptResponses::ErrorInfo i = ChatGptResponses::classify(
            400, obj("{\"error\":{\"message\":\"bad header Bearer eyJhbGciOi.eyJzdWIiOi.c2ln\"}}"));
        QVERIFY2(!i.error.message.english().contains(QStringLiteral("eyJhbGciOi")), qPrintable(i.error.message.english()));
        QVERIFY(!i.error.message.display().contains(QStringLiteral("eyJhbGciOi")));
        QVERIFY(!i.error.providerText.contains(QStringLiteral("eyJhbGciOi")));
    }

    void interruptedError_isTransientButNotTerminal()
    {
        const AiError e = ChatGptResponses::interruptedError();
        QCOMPARE(e.kind(), UiErrorKind::Network);
        QVERIFY(!e.isTerminal());
        QCOMPARE(AiErrors::retryKind(e), AiRetryKind::Network);
        QVERIFY(AiErrors::replayable(e));
        QVERIFY(e.message.english().toLower().contains(QStringLiteral("connection")));
        QVERIFY(!e.message.english().startsWith(ChatGptResponses::planErrorPrefix()));
    }
};

QTEST_GUILESS_MAIN(TestChatGptResponses)
#include "test_chatgpt_responses.moc"
