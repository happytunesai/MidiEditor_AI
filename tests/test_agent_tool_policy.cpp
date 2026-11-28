/*
 * test_agent_tool_policy
 *
 * Unit tests for the Phase 31 model-isolation policy table in
 * src/ai/AgentToolPolicy. The policy is a pure function from
 * (model, provider, isCompositionOrEdit) -> AgentToolPolicy struct, so
 * these tests link only AgentToolPolicy.cpp and do not need any other
 * project source.
 *
 * Hard requirement validated here:
 *   - Non-gpt-5.5 models always get the default-zero policy (no behavior
 *     change for Claude / Gemini / GPT-5.4 / etc.).
 *   - gpt-5.5 on the OpenAI-native provider gets the full mitigation set
 *     for composition / edit tasks; analysis / repair tasks keep
 *     pitch_bend in the schema (only sequential-tools + sanitize stay on).
 *   - gpt-5.5 on OpenRouter does NOT get the API-body fields
 *     (forceSequentialTools / overrideReasoningEffortLow) because those
 *     are Responses-API specific.
 */

#include <QtTest/QtTest>
#include <QObject>
#include <QString>

#include "../src/ai/AgentToolPolicy.h"

class TestAgentToolPolicy : public QObject {
    Q_OBJECT

private slots:

    // ---- isGpt55Model recognition ------------------------------------

    void isGpt55Model_recognizesCanonicalOpenAiId() {
        QVERIFY(AgentToolPolicyUtil::isGpt55Model(QStringLiteral("gpt-5.5"),
                                                  QStringLiteral("openai")));
        QVERIFY(AgentToolPolicyUtil::isGpt55Model(QStringLiteral("gpt-5.5-mini"),
                                                  QStringLiteral("openai")));
    }

    void isGpt55Model_recognizesOpenRouterPrefix() {
        QVERIFY(AgentToolPolicyUtil::isGpt55Model(QStringLiteral("openai/gpt-5.5"),
                                                  QStringLiteral("openrouter")));
    }

    void isGpt55Model_rejectsOtherGpt5Variants() {
        QVERIFY(!AgentToolPolicyUtil::isGpt55Model(QStringLiteral("gpt-5"),
                                                   QStringLiteral("openai")));
        QVERIFY(!AgentToolPolicyUtil::isGpt55Model(QStringLiteral("gpt-5.4"),
                                                   QStringLiteral("openai")));
        QVERIFY(!AgentToolPolicyUtil::isGpt55Model(QStringLiteral("gpt-4o"),
                                                   QStringLiteral("openai")));
    }

    void isGpt55Model_rejectsUntrustedProvider() {
        // A "custom" provider must not opt-in to the policy purely because
        // its model name happens to start with `gpt-5.5`.
        QVERIFY(!AgentToolPolicyUtil::isGpt55Model(QStringLiteral("gpt-5.5"),
                                                   QStringLiteral("custom")));
    }

    void isGpt55Model_rejectsEmptyModel() {
        QVERIFY(!AgentToolPolicyUtil::isGpt55Model(QString(),
                                                   QStringLiteral("openai")));
    }

    // ---- buildPolicyFor: non-gpt-5.5 models always default ----------

    void buildPolicyFor_otherModel_returnsAllDefaults() {
        AgentToolPolicy p = AgentToolPolicyUtil::buildPolicyFor(
            QStringLiteral("gpt-5.4"), QStringLiteral("openai"), true);
        QCOMPARE(p.allowPitchBendEvents, true);
        QCOMPARE(p.sanitizeRejectionGuidance, false);
        QCOMPARE(p.forceSequentialTools, false);
        QCOMPARE(p.overrideReasoningEffortLow, false);
        QCOMPARE(p.redactPolluedHistory, false);
        QCOMPARE(p.boundedIncompleteWriteStop, false);
    }

    void buildPolicyFor_claude_returnsAllDefaults() {
        AgentToolPolicy p = AgentToolPolicyUtil::buildPolicyFor(
            QStringLiteral("claude-3.5-sonnet"),
            QStringLiteral("openrouter"), true);
        QCOMPARE(p.allowPitchBendEvents, true);
        QCOMPARE(p.sanitizeRejectionGuidance, false);
        QCOMPARE(p.forceSequentialTools, false);
        QCOMPARE(p.overrideReasoningEffortLow, false);
        QCOMPARE(p.boundedIncompleteWriteStop, false);
    }

    // ---- buildPolicyFor: gpt-5.5 on OpenAI-native -------------------

    void buildPolicyFor_gpt55_openai_composition_appliesFullSet() {
        AgentToolPolicy p = AgentToolPolicyUtil::buildPolicyFor(
            QStringLiteral("gpt-5.5"), QStringLiteral("openai"), true);
        QCOMPARE(p.allowPitchBendEvents, false);
        QCOMPARE(p.sanitizeRejectionGuidance, true);
        QCOMPARE(p.boundedIncompleteWriteStop, true);
        QCOMPARE(p.forceSequentialTools, true);
        QCOMPARE(p.overrideReasoningEffortLow, true);
    }

    void buildPolicyFor_gpt55_openai_analysis_keepsPitchBend() {
        // Analysis / repair tasks do not need the schema-light variant
        // (no write side-effects), so pitch_bend stays in the schema.
        AgentToolPolicy p = AgentToolPolicyUtil::buildPolicyFor(
            QStringLiteral("gpt-5.5"), QStringLiteral("openai"), false);
        QCOMPARE(p.allowPitchBendEvents, true);
        QCOMPARE(p.sanitizeRejectionGuidance, true);
        QCOMPARE(p.boundedIncompleteWriteStop, true);
        // forceSequentialTools is OpenAI-native + gpt-5.5; we keep it on
        // for analysis too because it never harms a read-only run.
        QCOMPARE(p.forceSequentialTools, true);
        // Reasoning override is composition/edit only.
        QCOMPARE(p.overrideReasoningEffortLow, false);
    }

    // ---- buildPolicyFor: gpt-5.5 on OpenRouter (transport-safe) -----

    void buildPolicyFor_gpt55_openrouter_skipsApiBodyFields() {
        AgentToolPolicy p = AgentToolPolicyUtil::buildPolicyFor(
            QStringLiteral("openai/gpt-5.5"),
            QStringLiteral("openrouter"), true);
        // Schema + prompt mitigations apply (we control the content).
        QCOMPARE(p.allowPitchBendEvents, false);
        QCOMPARE(p.sanitizeRejectionGuidance, true);
        QCOMPARE(p.boundedIncompleteWriteStop, true);
        // API-body mitigations must stay off — OpenRouter does not
        // guarantee Responses-API field passthrough.
        QCOMPARE(p.forceSequentialTools, false);
        QCOMPARE(p.overrideReasoningEffortLow, false);
    }

    // ---- describe() smoke check -------------------------------------

    void describe_includesEnabledFlagNames() {
        AgentToolPolicy p = AgentToolPolicyUtil::buildPolicyFor(
            QStringLiteral("gpt-5.5"), QStringLiteral("openai"), true);
        const QString s = AgentToolPolicyUtil::describe(p);
        QVERIFY(s.contains(QStringLiteral("positive-rejection")));
        QVERIFY(s.contains(QStringLiteral("sequential-tools")));
    }

    // ---- the dispatch gate: only an offered tool runs ----------------

    // Both list formats give their names: what an agent run sends to a
    // provider ({function: {name}}) and what the MCP server answers to
    // tools/list ({name}).
    void toolNames_readsBothListFormats() {
        const QJsonArray openAi{
            QJsonObject{{QStringLiteral("type"), QStringLiteral("function")},
                        {QStringLiteral("function"),
                         QJsonObject{{QStringLiteral("name"), QStringLiteral("get_editor_state")}}}},
            QJsonObject{{QStringLiteral("type"), QStringLiteral("function")},
                        {QStringLiteral("function"),
                         QJsonObject{{QStringLiteral("name"), QStringLiteral("insert_events")}}}}};
        QCOMPARE(AgentToolPolicyUtil::toolNames(openAi),
                 QStringList({QStringLiteral("get_editor_state"), QStringLiteral("insert_events")}));

        const QJsonArray mcp{
            QJsonObject{{QStringLiteral("name"), QStringLiteral("get_editor_state")},
                        {QStringLiteral("inputSchema"), QJsonObject{}}},
            QJsonObject{{QStringLiteral("name"), QStringLiteral("switch_document")}},
            QJsonObject{{QStringLiteral("description"), QStringLiteral("nameless entry")}}};
        QCOMPARE(AgentToolPolicyUtil::toolNames(mcp),
                 QStringList({QStringLiteral("get_editor_state"), QStringLiteral("switch_document")}));
        QVERIFY(AgentToolPolicyUtil::toolNames(QJsonArray{}).isEmpty());
    }

    void unlistedToolRefusal_letsAnOfferedToolThrough() {
        const QStringList offered{QStringLiteral("get_editor_state"), QStringLiteral("write_passage")};
        for (ToolCaller caller : {ToolCaller::Agent, ToolCaller::Creator, ToolCaller::Mcp}) {
            QVERIFY(AgentToolPolicyUtil::unlistedToolRefusal(QStringLiteral("write_passage"),
                                                             offered, caller).isEmpty());
        }
    }

    // Each caller is refused in its own words: a Creator run is pointed at
    // the MIDI model's tool, an MCP client at tools/list - and none of them
    // gets a success or a silent pass.
    void unlistedToolRefusal_refusesPerCaller() {
        // what an MCP session is offered while the generator opt-in is off:
        // no generator tool, and never a Creator tool
        const QJsonArray mcpList{
            QJsonObject{{QStringLiteral("name"), QStringLiteral("get_editor_state")}},
            QJsonObject{{QStringLiteral("name"), QStringLiteral("insert_events")}},
            QJsonObject{{QStringLiteral("name"), QStringLiteral("switch_document")}}};
        const QStringList mcpNames = AgentToolPolicyUtil::toolNames(mcpList);
        for (const QString &tool : {QStringLiteral("write_passage"),
                                    QStringLiteral("add_instrument_track"),
                                    QStringLiteral("generate_midi"), QStringLiteral("build_song")}) {
            const QJsonObject r = AgentToolPolicyUtil::unlistedToolRefusal(tool, mcpNames,
                                                                           ToolCaller::Mcp);
            QCOMPARE(r.value(QStringLiteral("success")).toBool(true), false);
            QVERIFY(r.value(QStringLiteral("notOffered")).toBool());
            const QString error = r.value(QStringLiteral("error")).toString();
            QVERIFY2(error.contains(QStringLiteral("Tool '") + tool + QStringLiteral("'")),
                     qPrintable(error));
            QVERIFY2(error.contains(QStringLiteral("not offered to this session")), qPrintable(error));
            QVERIFY2(error.contains(QStringLiteral("tools/list")), qPrintable(error));
        }

        // a Creator run that returns an editing tool
        const QStringList creatorNames{QStringLiteral("get_editor_state"), QStringLiteral("write_passage"),
                                       QStringLiteral("add_instrument_track")};
        QJsonObject r = AgentToolPolicyUtil::unlistedToolRefusal(QStringLiteral("insert_events"),
                                                                 creatorNames, ToolCaller::Creator);
        QCOMPARE(r.value(QStringLiteral("success")).toBool(true), false);
        QString error = r.value(QStringLiteral("error")).toString();
        QVERIFY2(error.contains(QStringLiteral("not available in Creator mode")), qPrintable(error));
        QVERIFY2(error.contains(QStringLiteral("write_passage")), qPrintable(error));
        // it names no tool that is outside the Creator's list - but for the refused one
        QString rest = error;
        rest.remove(QStringLiteral("'insert_events'"));
        for (const QString &foreign : {QStringLiteral("insert_events"), QStringLiteral("replace_events"),
                                       QStringLiteral("switch_document"),
                                       QStringLiteral("generate_midi")}) {
            QVERIFY2(!rest.contains(foreign), qPrintable(error));
        }

        // an Agent run that returns a tool of another mode
        r = AgentToolPolicyUtil::unlistedToolRefusal(QStringLiteral("write_passage"),
                                                     QStringList{QStringLiteral("insert_events")},
                                                     ToolCaller::Agent);
        error = r.value(QStringLiteral("error")).toString();
        QVERIFY2(error.contains(QStringLiteral("not in this run's tool list")), qPrintable(error));
        QVERIFY(r.value(QStringLiteral("notOffered")).toBool());

        // nothing offered at all: nothing runs
        QVERIFY(!AgentToolPolicyUtil::unlistedToolRefusal(QStringLiteral("get_editor_state"),
                                                          QStringList(), ToolCaller::Agent).isEmpty());
        // the name is input and is quoted as it came, placeholders included
        r = AgentToolPolicyUtil::unlistedToolRefusal(QStringLiteral("tool%1"), QStringList(),
                                                     ToolCaller::Mcp);
        QVERIFY(r.value(QStringLiteral("error")).toString().contains(QStringLiteral("'tool%1'")));
    }

    // A refused name is quoted capped and without control characters: it is
    // arbitrary input and ends up in the tool result and the status bar.
    void safeToolName_capsAndCleans() {
        QCOMPARE(AgentToolPolicyUtil::safeToolName(QStringLiteral("get_editor_state")),
                 QStringLiteral("get_editor_state"));
        QCOMPARE(AgentToolPolicyUtil::safeToolName(QStringLiteral("a\nb\rc\td")),
                 QStringLiteral("a?b?c?d"));
        // a bidi override (U+202E) and a lone surrogate are replaced, a full pair is kept
        const QString tricky = QStringLiteral("x") + QChar(0x202E) + QStringLiteral("y")
                               + QChar(0xD800) + QStringLiteral("z") + QChar(0xD83C) + QChar(0xDFB5);
        QCOMPARE(AgentToolPolicyUtil::safeToolName(tricky),
                 QStringLiteral("x?y?z") + QChar(0xD83C) + QChar(0xDFB5));
        const QString longName(500, QLatin1Char('n'));
        const QString capped = AgentToolPolicyUtil::safeToolName(longName);
        QCOMPARE(capped, QString(80, QLatin1Char('n')) + QStringLiteral("..."));
        // the refusal quotes the cleaned form
        const QJsonObject r = AgentToolPolicyUtil::unlistedToolRefusal(
            longName + QStringLiteral("\n"), QStringList(), ToolCaller::Mcp);
        const QString error = r.value(QStringLiteral("error")).toString();
        QVERIFY(error.contains(QStringLiteral("'") + capped + QStringLiteral("'")));
        QVERIFY(!error.contains(QLatin1Char('\n')));
    }
};

QTEST_APPLESS_MAIN(TestAgentToolPolicy)
#include "test_agent_tool_policy.moc"
