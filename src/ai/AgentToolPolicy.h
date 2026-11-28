#ifndef AGENTTOOLPOLICY_H
#define AGENTTOOLPOLICY_H

#include <QJsonArray>
#include <QJsonObject>
#include <QString>
#include <QStringList>

/**
 * \enum ToolCaller
 *
 * \brief Who asks for a tool call. The tool list sent with a request (or
 *        answered to tools/list) is only an offer - a model or a client can
 *        send any name back - so every dispatcher passes its identity along
 *        and the call is checked against what THAT caller is offered.
 */
enum class ToolCaller {
    Agent,   ///< MidiPilot's Agent mode
    Creator, ///< MidiPilot's Creator mode: the reading tools and the Creator's own
    Mcp      ///< a client of the MCP server
};

/**
 * \struct AgentToolPolicy
 *
 * \brief Centralised model- and task-scoped flags for Agent-Mode behaviour.
 *
 * Phase 31 (GPT-5.5 token-anchor sanitation, see Planning/07_GPT_5.5.md).
 * Every model-specific workaround introduced for GPT-5.5 must read its
 * configuration from this struct so that the special handling cannot
 * accidentally drift across AiClient, AgentRunner, ToolDefinitions and
 * PromptProfileStore.
 *
 * All defaults preserve the pre-Phase-31 behaviour byte-for-byte. Models
 * other than gpt-5.5* observe an empty/default policy and therefore see
 * exactly the same code paths as before.
 */
struct AgentToolPolicy {
    /// Include `pitch_bend` in the `events.anyOf` schema for write tools.
    /// When false, the constrained-JSON decoder cannot fall back to a
    /// `pitch_bend` "no-op" placeholder during composition/edit tasks.
    bool allowPitchBendEvents = true;

    /// Use rejection guidance that never mentions `pitch_bend` / `8192` and
    /// instead steers the model towards the positive `note` anchor.
    bool sanitizeRejectionGuidance = false;

    /// Force `parallel_tool_calls: false` on the OpenAI Responses API path.
    bool forceSequentialTools = false;

    /// Override `reasoning_effort` to `"low"` for composition/edit even if
    /// the user picked `medium`/`high` in settings. Preserves output token
    /// budget for note-array generation.
    bool overrideReasoningEffortLow = false;

    /// Redact prior `pitch_bend`-only assistant tool-calls from the outbound
    /// transcript so the model does not self-prime on its own failure.
    /// (Phase 31 step 7 — second line of defence; off by default.)
    bool redactPolluedHistory = false;

    /// Apply a stricter bounded-failure stop: after two consecutive
    /// "incomplete write" rejections, terminate with a clear user message
    /// instead of burning further tool steps.
    bool boundedIncompleteWriteStop = false;
};

namespace AgentToolPolicyUtil {

/**
 * \brief True when (model, provider) identifies an OpenAI / OpenRouter
 *        gpt-5.5* deployment that needs the Phase 31 mitigations.
 */
bool isGpt55Model(const QString &model, const QString &provider);

/**
 * \brief True when the OpenAI-native Responses-API request body may carry
 *        Phase 31 fields such as `parallel_tool_calls: false` or a
 *        `reasoning_effort: low` override. These fields are not portable
 *        to OpenRouter and must therefore be gated separately from the
 *        prompt/schema mitigations.
 */
bool isOpenAiNative(const QString &provider);

/**
 * \brief Builds the per-run policy for the given model/provider/task tuple.
 *
 * Default-constructed (all flags false / safe defaults) for everything
 * that is not the gpt-5.5* family. Schema/prompt mitigations apply for
 * both OpenAI and OpenRouter; API-body mitigations (`forceSequentialTools`,
 * `overrideReasoningEffortLow`) only when the provider is OpenAI-native.
 */
AgentToolPolicy buildPolicyFor(const QString &model,
                               const QString &provider,
                               bool isCompositionOrEdit);

/// Compact human-readable summary of which flags are active. Used in the
/// `[POLICY]` log line emitted at the start of each agent run.
QString describe(const AgentToolPolicy &policy);

// The two helpers below are inline on purpose: the tool executor uses them
// too, and its schema-test build links no other project source.

/**
 * \brief The tool names of a tool list - the OpenAI function format
 *        ({function: {name}}) or the MCP format of tools/list ({name}).
 */
inline QStringList toolNames(const QJsonArray &tools)
{
    QStringList names;
    for (const QJsonValue &value : tools) {
        const QJsonObject tool = value.toObject();
        QString name = tool.value(QStringLiteral("function")).toObject()
                           .value(QStringLiteral("name")).toString();
        if (name.isEmpty())
            name = tool.value(QStringLiteral("name")).toString();
        if (!name.isEmpty())
            names << name;
    }
    return names;
}

/**
 * \brief A tool name that came from a model or a client, fit to be quoted in
 *        a text: at most about 80 characters, control and format characters
 *        (line breaks, bidi overrides, lone surrogates) replaced by '?'.
 *
 * A name that was not offered is arbitrary input: verbatim it could fill the
 * tool result and the status bar, or move a log line and hide text.
 */
inline QString safeToolName(const QString &toolName)
{
    constexpr qsizetype kMaxChars = 80;
    const qsizetype size = toolName.size();
    qsizetype end = qMin(size, kMaxChars);
    if (end < size && toolName.at(end - 1).isHighSurrogate())
        --end; // never cut a character in half
    QString out;
    out.reserve(end + 3);
    for (qsizetype i = 0; i < end; ++i) {
        const QChar ch = toolName.at(i);
        if (ch.isHighSurrogate() && i + 1 < end && toolName.at(i + 1).isLowSurrogate()) {
            out += ch;
            out += toolName.at(++i);
            continue;
        }
        const QChar::Category category = ch.category();
        const bool unsafe = ch.isSurrogate() || category == QChar::Other_Control
                            || category == QChar::Other_Format || category == QChar::Separator_Line
                            || category == QChar::Separator_Paragraph;
        out += unsafe ? QChar(u'?') : ch;
    }
    if (end < size)
        out += QStringLiteral("...");
    return out;
}

/**
 * \brief The dispatch gate: empty when \a toolName is one of the \a offered
 *        names, else the tool result that refuses the call.
 *
 * Which schemas were sent decides nothing by itself - a model can return a
 * name from an earlier turn, from its training or from a retry hint, and an
 * MCP client can call any name it knows. Without this check such a call ran:
 * a Creator run could write notes with insert_events, and a client could
 * start a generation although the user had not allowed it.
 */
inline QJsonObject unlistedToolRefusal(const QString &toolName,
                                       const QStringList &offered,
                                       ToolCaller caller)
{
    if (offered.contains(toolName))
        return QJsonObject();

    // The name is concatenated, never .arg()-substituted: it is input - and
    // capped and cleaned first, as it is quoted back to the caller.
    QString error = QStringLiteral("Tool '") + safeToolName(toolName) + QStringLiteral("' ");
    switch (caller) {
    case ToolCaller::Creator:
        error += QStringLiteral(
            "is not available in Creator mode and was not run. In this mode the "
            "MIDI model writes the notes: use write_passage (after "
            "add_instrument_track for a part the document does not have yet) "
            "or one of the reading tools you were given.");
        break;
    case ToolCaller::Mcp:
        error += QStringLiteral(
            "is not offered to this session and was not run. Call tools/list "
            "for the tools that are available now - the list follows the "
            "editor's settings.");
        break;
    case ToolCaller::Agent:
        error += QStringLiteral(
            "is not in this run's tool list and was not run. Use only the "
            "tools you were given.");
        break;
    }
    QJsonObject result;
    result[QStringLiteral("success")] = false;
    result[QStringLiteral("notOffered")] = true;
    result[QStringLiteral("error")] = error;
    return result;
}

} // namespace AgentToolPolicyUtil

#endif // AGENTTOOLPOLICY_H
