#include <QtTest/QtTest>
#include <QApplication>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>
#include <QSettings>

#include "../src/AppPaths.h"
#include "../src/ai/AiClient.h"
#include "../src/ai/AgentRunner.h"
#include "../src/ai/EditorContext.h"
#include "../src/ai/ToolDefinitions.h"
#include "support/ScramblingTranslator.h"

class MidiFile;

// v2.4.0 cross-tab: AgentRunner::interceptSwitchDocument references three
// MidiPilotWidget members (this project's /OPT:REF configuration does not
// strip them - same root cause as the ODR shims in test_tool_definitions.cpp).
// The intercept itself needs a live widget and is not driven here; only the
// symbols are satisfied. Public non-virtual non-static, exactly like the real
// declarations in src/gui/MidiPilotWidget.h - MSVC mangling includes the
// access level and cv-qualifier, so the shim must match them.
class MidiPilotWidget {
public:
    MidiFile *documentFileByListIndex(int index) const;
    QString documentTitleForFile(MidiFile *f) const;
    void rebindAgentRun(MidiFile *target, const QString &title);
};
// What the stubbed widget resolves a switch_document call to (none by default).
static MidiFile *g_switchTarget = nullptr;
static QString g_switchTitle;
MidiFile *MidiPilotWidget::documentFileByListIndex(int) const { return g_switchTarget; }
QString MidiPilotWidget::documentTitleForFile(MidiFile *) const { return g_switchTitle; }
void MidiPilotWidget::rebindAgentRun(MidiFile *, const QString &) {}

// Recorded by the stubs so the run-loop tests can see what the runner did.
static int g_sendCount = 0;
static QJsonArray g_lastMessages;
static QStringList g_executedTools;
static bool g_asyncEnabled = false;
static ToolDefinitions::AsyncToolDone g_pendingDone;
static int g_asyncCancelCount = 0;
// What the stubbed ToolDefinitions offers: an Agent run gets g_agentTools
// (plus the FFXIV tool while the mode is on), a Creator run g_creatorTools.
// The runner checks every tool call against the list it was given.
static QStringList g_agentTools;
static QStringList g_creatorTools;
static QStringList g_asyncTools;
// Who the runner said it was, per dispatched call.
static QList<ToolCaller> g_callers;
// The model the stubbed client reports (gpt-5.5 switches the note policy on).
static QString g_model;

static QJsonArray toolList(const QStringList &names)
{
    QJsonArray tools;
    for (const QString &name : names) {
        tools.append(QJsonObject{
            {QStringLiteral("type"), QStringLiteral("function")},
            {QStringLiteral("function"), QJsonObject{{QStringLiteral("name"), name}}}});
    }
    return tools;
}

AiClient::AiClient(QObject *parent) : QObject(parent) {}
void AiClient::sendMessages(const QJsonArray &messages, const QJsonArray &)
{
    ++g_sendCount;
    g_lastMessages = messages;
}
void AiClient::sendStreamingMessages(const QJsonArray &, const QJsonArray &) {}
void AiClient::cancelRequest() {}
bool AiClient::isReasoningModel() const { return false; }
bool AiClient::agentStreamingEnabled() const { return false; }
void AiClient::markToolsIncapableForCurrentModel(const QString &) {}
void AiClient::clearToolsIncapableFlag(const QString &, const QString &) {}
bool AiClient::errorIndicatesNoToolSupport(const QString &) { return false; }
void AiClient::onReplyFinished(QNetworkReply *) {}
void AiClient::onStreamDataAvailable() {}
void AiClient::onGeminiStreamDataAvailable() {}
void AiClient::onResponsesStreamDataAvailable() {}
void AiClient::onAnthropicStreamDataAvailable() {}
QString AiClient::model() const { return g_model; }
QString AiClient::provider() const { return QString(); }
void AiClient::setNextRequestPolicyOverride(bool, const QString &) {}

// AgentRunner's mid-run FFXIV-mode notice quotes the FFXIV rule block. Stubbed
// like the AiClient/ToolDefinitions symbols above so this target keeps linking
// without dragging EditorContext.cpp (and the whole editor) into it.
QString EditorContext::ffxivContext(bool, bool) { return QString(); }

QJsonArray ToolDefinitions::toolSchemas() { return toolList(g_agentTools); }
QJsonArray ToolDefinitions::toolSchemas(const ToolDefinitions::ToolSchemaOptions &options)
{
    if (options.creator)
        return toolList(g_creatorTools);
    // Like the real list: the FFXIV tools follow the live setting.
    QStringList names = g_agentTools;
    if (AppPaths::settings()->value(QStringLiteral("AI/ffxiv_mode"), false).toBool())
        names << QStringLiteral("validate_ffxiv");
    return toolList(names);
}
bool ToolDefinitions::isPitchBendOnlyPayload(const QJsonArray &) { return false; }
QJsonObject ToolDefinitions::executeTool(const QString &toolName, const QJsonObject &args, MidiFile *,
                                         MidiPilotWidget *, const QString &, ToolCaller caller)
{
    g_executedTools << toolName;
    g_callers << caller;
    if (toolName == QStringLiteral("set_ffxiv_mode")) {
        // like the real tool: it writes the setting the tool list is gated on
        const bool on = args.value(QStringLiteral("enabled")).toBool(true);
        AppPaths::settings()->setValue(QStringLiteral("AI/ffxiv_mode"), on);
        return QJsonObject{{QStringLiteral("success"), true}, {QStringLiteral("ffxivMode"), on}};
    }
    return QJsonObject{{QStringLiteral("success"), true}};
}
// The simulated asynchronous tools (g_asyncTools, "slow_tool" by default): the
// test hands the result over later through g_pendingDone, like a finished
// network run.
bool ToolDefinitions::isAsyncTool(const QString &toolName, ToolCaller)
{
    return g_asyncEnabled && g_asyncTools.contains(toolName);
}
std::function<void()> ToolDefinitions::executeToolAsync(const QString &toolName, const QJsonObject &,
                                                        MidiFile *, MidiPilotWidget *,
                                                        const QString &, ToolCaller caller,
                                                        AsyncToolDone done)
{
    g_executedTools << toolName + QStringLiteral("(async)");
    g_callers << caller;
    g_pendingDone = done;
    return []() { ++g_asyncCancelCount; };
}

class TestAgentRunnerState : public QObject {
    Q_OBJECT

private:
    static constexpr const char *kTestOrg = "MidiEditorTest";
    static constexpr const char *kTestApp = "AgentRunnerState";

private slots:
    // AgentRunner reads AI/ffxiv_mode (and more) through AppPaths::settings(),
    // so without the central seam the assertions below depend on - and the code
    // under test reads - the developer's real configuration. Install the
    // throwaway scope before the first slot runs, so the prompt-building tests
    // see documented defaults instead of whatever this machine has configured.
    void initTestCase()
    {
        AppPaths::setSettingsScopeForTests(QLatin1String(kTestOrg),
                                          QLatin1String(kTestApp));
        AppPaths::settings()->clear();
    }

    void cleanupTestCase()
    {
        QSettings(QLatin1String(kTestOrg), QLatin1String(kTestApp)).clear();
        AppPaths::setSettingsScopeForTests(QString(), QString());
    }

    void classifyTask_detectsCompositionEditAnalysisRepair()
    {
        QCOMPARE(AgentRunner::classifyTask(QStringLiteral("Compose a two minute FFXIV lofi octet")),
                 AgentRunner::TaskType::Composition);
        QCOMPARE(AgentRunner::classifyTask(QStringLiteral("Compose a gentle lofi octet")),
                 AgentRunner::TaskType::Composition);
        QCOMPARE(AgentRunner::classifyTask(QStringLiteral("Transpose the selected melody up one octave")),
                 AgentRunner::TaskType::Edit);
        QCOMPARE(AgentRunner::classifyTask(QStringLiteral("What key and chords are in track 2?")),
                 AgentRunner::TaskType::Analysis);
        QCOMPARE(AgentRunner::classifyTask(QStringLiteral("Fix channel assignments and validate drums")),
                 AgentRunner::TaskType::Repair);
    }

    void workingState_tracksSuccessfulToolResultsCompactly()
    {
        AgentRunner::AgentWorkingState state = AgentRunner::initialWorkingState(
            QStringLiteral("Compose a lofi loop"));

        AgentRunner::updateWorkingStateFromToolResult(
            state,
            QStringLiteral("set_tempo"),
            QJsonObject{{QStringLiteral("bpm"), 82}, {QStringLiteral("tick"), 0}},
            QJsonObject{{QStringLiteral("success"), true}});

        QJsonArray events;
        events.append(QJsonObject{{QStringLiteral("type"), QStringLiteral("program_change")},
                                  {QStringLiteral("tick"), 0},
                                  {QStringLiteral("program"), 0}});
        events.append(QJsonObject{{QStringLiteral("type"), QStringLiteral("note")},
                                  {QStringLiteral("tick"), 120},
                                  {QStringLiteral("note"), 60},
                                  {QStringLiteral("velocity"), 88},
                                  {QStringLiteral("duration"), 240},
                                  {QStringLiteral("channel"), QJsonValue::Null}});

        AgentRunner::updateWorkingStateFromToolResult(
            state,
            QStringLiteral("insert_events"),
            QJsonObject{{QStringLiteral("trackIndex"), 3}, {QStringLiteral("events"), events}},
            QJsonObject{{QStringLiteral("success"), true}});

        const QString layer = AgentRunner::stateLayerContent(state);
        QVERIFY(layer.contains(QStringLiteral("Task type: composition")));
        QVERIFY(layer.contains(QStringLiteral("Tempo set to 82 BPM")));
        QVERIFY(layer.contains(QStringLiteral("insert_events ok track 3 count 2 ticks 0-360")));
        QVERIFY(layer.size() < 1401);
    }

    void workingState_saveQuestionIsHandedToTheUserNotTreatedAsFailure()
    {
        // save_document's "overwrite or copy" question comes back with
        // success:false. It must not count as a rejected step or steer the
        // model to "a different valid next action" - it has to ask the user.
        AgentRunner::AgentWorkingState state = AgentRunner::initialWorkingState(
            QStringLiteral("Save the song"));
        AgentRunner::updateWorkingStateFromToolResult(
            state, QStringLiteral("save_document"),
            QJsonObject{{QStringLiteral("name"), QJsonValue::Null},
                        {QStringLiteral("mode"), QJsonValue::Null}},
            QJsonObject{{QStringLiteral("success"), false},
                        {QStringLiteral("decisionNeeded"), QStringLiteral("overwrite_or_copy")},
                        {QStringLiteral("question"),
                         QStringLiteral("Overwrite mozart.mid with the changes, or keep it and "
                                        "save a copy as mozart.midipilot.mid?")}});
        QCOMPARE(state.repeatedFailureCount, 0);
        QVERIFY(!state.lastToolResult.contains(QStringLiteral("rejected")));
        QVERIFY(state.lastToolResult.contains(QStringLiteral("Overwrite mozart.mid")));
        QVERIFY(state.nextStepHint.contains(QStringLiteral("Ask the user")));
        QVERIFY(!state.nextStepHint.contains(QStringLiteral("different valid next action")));
    }

    void pitchBendOnlyRejectionBecomesNextStepSteering()
    {
        // Removed in Phase 31.2. The pre-Phase-31 working-state branch that
        // detected "pitch_bend ... only" in the rejection text and rewrote
        // both `nextStepHint` and `activeConstraints` was deleted because:
        //   * `gpt-5.5*` runs are already covered by `AgentToolPolicy`'s
        //     sanitized rejection guidance (Phase 31).
        //   * For non-5.5 models the branch echoed the literal "pitch_bend"
        //     token back into the working-state injection on every error
        //     whose text mentioned it — re-introducing exactly the leakage
        //     Phase 31 sanitises.
        // The generic failure path (increments `repeatedFailureCount`,
        // falls back to provider guidance) now handles this case for every
        // model. The dedicated assertion is no longer meaningful and was
        // dropped together with the branch.
        QSKIP("Phase 31.2: pitch_bend-only working-state branch removed; covered by generic failure path.");
    }

    void requestLocalStateInjectionDoesNotMutateCanonicalMessages()
    {
        AgentRunner::AgentWorkingState state = AgentRunner::initialWorkingState(
            QStringLiteral("Analyze the chords"));

        QJsonArray messages;
        messages.append(QJsonObject{{QStringLiteral("role"), QStringLiteral("developer")},
                                    {QStringLiteral("content"), QStringLiteral("System prompt")}});
        messages.append(QJsonObject{{QStringLiteral("role"), QStringLiteral("user")},
                                    {QStringLiteral("content"), QStringLiteral("Analyze the chords")}});

        const QJsonArray requestMessages = AgentRunner::messagesForNextRequest(messages, state);
        QCOMPARE(messages.size(), 2);
        QCOMPARE(requestMessages.size(), 3);
        QCOMPARE(requestMessages.at(1).toObject().value(QStringLiteral("role")).toString(),
                 QStringLiteral("developer"));
        QVERIFY(requestMessages.at(1).toObject().value(QStringLiteral("content")).toString()
                    .contains(QStringLiteral("Current Agent State")));
    }

    void claudeStateLayer_isAppendedAndKept()
    {
        // Claude binds each thinking block to the exact conversation before
        // it: the state must go at the END and stay there, so every request
        // only extends the previous one (never an insert at index 1 that is
        // rebuilt each step).
        AgentRunner::AgentWorkingState state = AgentRunner::initialWorkingState(
            QStringLiteral("Compose a lofi loop"));

        QJsonArray messages;
        messages.append(QJsonObject{{QStringLiteral("role"), QStringLiteral("developer")},
                                    {QStringLiteral("content"), QStringLiteral("System prompt")}});
        messages.append(QJsonObject{{QStringLiteral("role"), QStringLiteral("user")},
                                    {QStringLiteral("content"), QStringLiteral("Compose a lofi loop")}});

        const QJsonArray first = AgentRunner::withAppendedStateLayer(messages, state);
        QCOMPARE(first.size(), 3);
        QCOMPARE(first.at(0), messages.at(0));
        QCOMPARE(first.at(1), messages.at(1));
        QCOMPARE(first.at(2).toObject().value(QStringLiteral("role")).toString(),
                 QStringLiteral("developer"));
        QVERIFY(first.at(2).toObject().value(QStringLiteral("content")).toString()
                    .contains(QStringLiteral("Current Agent State")));

        AgentRunner::updateWorkingStateFromToolResult(
            state, QStringLiteral("set_tempo"),
            QJsonObject{{QStringLiteral("bpm"), 82}, {QStringLiteral("tick"), 0}},
            QJsonObject{{QStringLiteral("success"), true}});
        const QJsonArray second = AgentRunner::withAppendedStateLayer(first, state);
        QCOMPARE(second.size(), 4);
        for (int i = 0; i < first.size(); ++i)
            QCOMPARE(second.at(i), first.at(i)); // the earlier state stays as it was
        QVERIFY(second.at(3).toObject().value(QStringLiteral("content")).toString()
                    .contains(QStringLiteral("Tempo set to 82 BPM")));
    }

    void repeatedDuplicateWriteRejectionIncrementsFailureCount()
    {
        AgentRunner::AgentWorkingState state = AgentRunner::initialWorkingState(
            QStringLiteral("Change the bassline"));

        AgentRunner::updateWorkingStateFromToolResult(
            state,
            QStringLiteral("insert_events"),
            QJsonObject{{QStringLiteral("trackIndex"), 2}},
            QJsonObject{{QStringLiteral("success"), false},
                        {QStringLiteral("error"), QStringLiteral("Repeated identical write tool call rejected to prevent an infinite loop.")},
                        {QStringLiteral("guidance"), QStringLiteral("Do not repeat this call.")}});

        QCOMPARE(state.repeatedFailureCount, 1);
        QVERIFY(state.nextStepHint.contains(QStringLiteral("Do not repeat")));
    }

    // --- TOOLJSON-500 -----------------------------------------------------
    // A local server (llama.cpp / Ollama) answers HTTP 500 when the model
    // emitted a tool call it cannot parse - in the field, one song-length
    // insert_events call whose arguments JSON was cut off after 27,919
    // generated tokens. That reads like an outage but is deterministic, so it
    // used to be classified as Network, whose hint is empty - the model was
    // asked again with nothing changed and failed identically every time.

    void unparsableToolCall_isRecognisedRegardlessOfServerWording()
    {
        // llama.cpp's exact wording from the reported session.
        QVERIFY(AiClient::errorIndicatesUnparsableToolCall(QStringLiteral(
            "Failed to parse tool call arguments as JSON: "
            "[json.exception.parse_error.101] parse error at line 1, column 59246: "
            "syntax error while parsing value - unexpected end of input")));
        // Other servers word it differently - the substance is what matters.
        QVERIFY(AiClient::errorIndicatesUnparsableToolCall(
            QStringLiteral("invalid json in function call arguments")));
        QVERIFY(AiClient::errorIndicatesUnparsableToolCall(
            QStringLiteral("could not parse tool_call payload")));
    }

    void unparsableToolCall_doesNotSwallowOrdinaryOutages()
    {
        QVERIFY(!AiClient::errorIndicatesUnparsableToolCall(QString()));
        QVERIFY(!AiClient::errorIndicatesUnparsableToolCall(
            QStringLiteral("Ollama is busy or temporarily unavailable (HTTP 503)")));
        // Mentions a tool call but is a capability problem, not a parse failure.
        QVERIFY(!AiClient::errorIndicatesUnparsableToolCall(
            QStringLiteral("This model does not support tool call usage")));
        // Mentions parsing but is not about a tool call.
        QVERIFY(!AiClient::errorIndicatesUnparsableToolCall(
            QStringLiteral("failed to parse the response body")));
    }

    void cutOffToolCall_classifiesAwayFromTheSilentNetworkRetry()
    {
        // The error MUST report an HTTP 5xx status, otherwise it could never
        // have classified as Network in the first place and the ordering this
        // test claims to pin would be untested. This is the real shape of a
        // streamed request: the server's words arrive with the status code, and
        // only those words say that the tool call did not parse.
        const QString serverWords = QStringLiteral(
            "Internal Server Error {\"error\":{\"message\":\"Failed to parse tool call "
            "arguments as JSON: unexpected end of input\"}}");
        const AiError err = AiError::http(
            UiText::verbatim(QStringLiteral("Streaming error (HTTP 500): ") + serverWords), 500,
            serverWords);
        const AgentRunner::RetryKind kind = AgentRunner::classifyError(err);
        QCOMPARE(kind, AgentRunner::RetryKind::ToolCallCutOff);
        QVERIFY2(kind != AgentRunner::RetryKind::Network,
                 "a deterministic parse failure must not be retried silently");
        // The same failure detected by the client itself carries its kind.
        QCOMPARE(AgentRunner::classifyError(AiError::make(
                     UiText::verbatim(QStringLiteral("The model produced a tool call that Ollama "
                                                     "could not parse.")),
                     UiErrorKind::ToolCallCutOff)),
                 AgentRunner::RetryKind::ToolCallCutOff);

        // The whole point: this kind carries a hint, and it tells the model the
        // concrete rule that avoids the failure.
        const QString hint = AgentRunner::hintForRetry(kind, err.message.english());
        QVERIFY(!hint.isEmpty());
        // And the Network hint - the one that used to fire - is still empty, so
        // a regression that re-routes this error would be caught by the emptiness.
        QVERIFY(AgentRunner::hintForRetry(AgentRunner::RetryKind::Network, err.message.english()).isEmpty());
        QVERIFY(hint.contains(QStringLiteral("Do not repeat")));
        QVERIFY(hint.contains(QStringLiteral("ONE track per call")));
        QVERIFY(hint.contains(QStringLiteral("30 events")));
    }

    // Phase 47 — the gap the prompt-profile switch exists to close.
    //
    // The AND-composition itself lives inside AgentRunner::run(), which needs
    // a live AiClient, so it is not drivable here. What IS drivable, and what
    // actually matters, is the base policy it composes with: gpt-5.5* loses
    // pitch_bend on its own, every other model keeps it - including the local
    // ones that produce the placeholder bends. If this test ever flips to
    // "false" for the Ollama model, the profile flag has become redundant and
    // someone widened the model check instead.
    void buildPolicyFor_leavesPitchBendOnForEveryModelButGpt55()
    {
        const AgentToolPolicy gpt55 = AgentToolPolicyUtil::buildPolicyFor(
            QStringLiteral("gpt-5.5"), QStringLiteral("openai"), /*isCompositionOrEdit=*/true);
        QVERIFY2(!gpt55.allowPitchBendEvents,
                 "gpt-5.5 composition must keep its schema-light policy");
        QVERIFY(gpt55.sanitizeRejectionGuidance);

        const AgentToolPolicy local = AgentToolPolicyUtil::buildPolicyFor(
            QStringLiteral("hf.co/Qwen/Qwen3-14B-GGUF:Q4_K_M"),
            QStringLiteral("ollama"), /*isCompositionOrEdit=*/true);
        QVERIFY2(local.allowPitchBendEvents,
                 "a local model must keep pitch_bend unless a prompt profile opts out");
        // ...and it does NOT get the positive-only rejection guidance either,
        // which is why run() sets that flag alongside the AND.
        QVERIFY(!local.sanitizeRejectionGuidance);
    }

    // ChatGPT plan: a terminal plan error (usage limit, not eligible,
    // unsupported, expired sign-in) must never be retried, even when it reports
    // a status or quotes words the retry list reacts to. An interrupted plan
    // stream is a dropped connection and keeps the normal transient retry.
    void chatGptTerminalPlanErrorsAreNeverRetried()
    {
        QList<AiError> terminal = {
            ChatGptResponses::planError(UiText::verbatim(QStringLiteral(
                "ChatGPT plan - the usage available to MidiEditor AI is used up for now."))),
            ChatGptResponses::planError(UiText::verbatim(QStringLiteral(
                "ChatGPT plan - this account or workspace can't use its plan in MidiEditor AI."))),
            ChatGptResponses::planError(UiText::verbatim(QStringLiteral(
                "ChatGPT plan - your sign-in has expired. Sign in again in Settings > MidiPilot AI."))),
        };
        // Words and a status that alone would classify as Network / MaxTokens.
        AiError loud = ChatGptResponses::planError(UiText::verbatim(QStringLiteral(
            "ChatGPT plan - not supported for this request: input_file.")));
        loud.providerText = QStringLiteral("HTTP 429 connection network timeout truncated");
        loud.httpStatus = 429;
        terminal << loud;
        for (const AiError &t : terminal) {
            QVERIFY(AiClient::errorIsTerminalPlanError(t));
            QCOMPARE(AgentRunner::classifyError(t), AgentRunner::RetryKind::None);
        }

        QVERIFY(!AiClient::errorIsTerminalPlanError(AiError::make(
            UiText::verbatim(QStringLiteral("Rate limit reached for OpenAI.")), UiErrorKind::Quota)));
        QVERIFY(!AiClient::errorIsTerminalPlanError(AiError()));
        // ChatGptResponses::interruptedError(): a dropped connection.
        const AiError interrupted = AiError::make(
            UiText::verbatim(QStringLiteral("The ChatGPT plan stream was interrupted.")),
            UiErrorKind::Network);
        QVERIFY(!AiClient::errorIsTerminalPlanError(interrupted));
        QCOMPARE(AgentRunner::classifyError(interrupted), AgentRunner::RetryKind::Network);
        // A busy plan service after the client's own backoff keeps the usual path.
        QCOMPARE(AgentRunner::classifyError(AiError::http(
                     UiText::verbatim(QStringLiteral("The ChatGPT plan service is busy (HTTP 503).")),
                     503)),
                 AgentRunner::RetryKind::Network);
    }

    // The plan talks to OpenAI's native /v1/responses, so gpt-5.5 there gets
    // the same mitigations as on the API key, body fields included.
    void chatGptPlanGetsTheOpenAiNativePolicy()
    {
        QVERIFY(AiClient::isChatGptProvider(QStringLiteral("chatgpt")));
        QVERIFY(AiClient::isChatGptProvider(QStringLiteral(" ChatGPT ")));
        QVERIFY(!AiClient::isChatGptProvider(QStringLiteral("openai")));
        QVERIFY(AgentToolPolicyUtil::isOpenAiNative(QStringLiteral("chatgpt")));
        const AgentToolPolicy plan = AgentToolPolicyUtil::buildPolicyFor(
            QStringLiteral("gpt-5.5"), QStringLiteral("chatgpt"), /*isCompositionOrEdit=*/true);
        QVERIFY(plan.forceSequentialTools);
        QVERIFY(plan.overrideReasoningEffortLow);
        QVERIFY(!plan.allowPitchBendEvents);
        // OpenRouter still gets no body fields.
        QVERIFY(!AgentToolPolicyUtil::buildPolicyFor(QStringLiteral("openai/gpt-5.5"),
                                                     QStringLiteral("openrouter"), true)
                     .forceSequentialTools);
    }

    void genuineOutageStillRetriesSilently()
    {
        const AgentRunner::RetryKind kind = AgentRunner::classifyError(AiError::http(
            UiText::verbatim(QStringLiteral("Ollama is busy or temporarily unavailable (HTTP 503). "
                                            "Please try again in a moment.")),
            503));
        QCOMPARE(kind, AgentRunner::RetryKind::Network);
        QVERIFY(AgentRunner::hintForRetry(kind, QString()).isEmpty());
    }

    // --- v2.4.0 cross-tab tools: working-state semantics ------------------
    // The runner-side halves that ARE headlessly drivable: the model-facing
    // facts updateWorkingStateFromToolResult derives from the four new tools'
    // results. (interceptSwitchDocument / decorateStepLabel are private and
    // need a live MidiPilotWidget - covered only by the linked symbols above.)

    // An effective switch must leave two durable traces in the working state:
    // a confirmed fact saying reads/writes/undo now act elsewhere, and a next
    // step steering the model to re-read state before editing (the initial
    // editor state was captured for the ORIGIN document).
    void workingState_switchDocument_recordsRebindFactAndSteering()
    {
        AgentRunner::AgentWorkingState state = AgentRunner::initialWorkingState(
            QStringLiteral("Copy the drums over from the other tab"));

        // Title deliberately contains '%1': tab titles are file names, and the
        // fact must carry it VERBATIM - concatenation, never .arg()
        // substitution (which would swallow or replace the token).
        AgentRunner::updateWorkingStateFromToolResult(
            state,
            QStringLiteral("switch_document"),
            QJsonObject{{QStringLiteral("index"), 2}},
            QJsonObject{{QStringLiteral("success"), true},
                        {QStringLiteral("switched"), true},
                        {QStringLiteral("uiTabActivated"), false},
                        {QStringLiteral("title"), QStringLiteral("b%1.mid")}});

        QCOMPARE(state.confirmedFacts.size(), 1);
        const QString fact = state.confirmedFacts.first();
        QVERIFY2(fact.contains(QStringLiteral("Run re-bound to document 'b%1.mid'")),
                 qPrintable(fact));
        QVERIFY2(fact.contains(QStringLiteral("undo")), qPrintable(fact));
        QVERIFY2(state.nextStepHint.contains(QStringLiteral("get_editor_state")),
                 qPrintable(state.nextStepHint));
        // ...and both survive into the injected state layer the model reads.
        const QString layer = AgentRunner::stateLayerContent(state);
        QVERIFY2(layer.contains(QStringLiteral("b%1.mid")), qPrintable(layer));
    }

    // A redundant switch (already bound) must NOT pollute the fact list or
    // re-steer the model - it only notes itself as the last tool result.
    void workingState_switchDocument_alreadyBound_addsNoFactOrSteering()
    {
        AgentRunner::AgentWorkingState state = AgentRunner::initialWorkingState(
            QStringLiteral("Edit the bassline"));
        const QString hintBefore = state.nextStepHint;

        AgentRunner::updateWorkingStateFromToolResult(
            state,
            QStringLiteral("switch_document"),
            QJsonObject{{QStringLiteral("index"), 0}},
            QJsonObject{{QStringLiteral("success"), true},
                        {QStringLiteral("alreadyBound"), true},
                        {QStringLiteral("title"), QStringLiteral("a.mid")}});

        QVERIFY(state.confirmedFacts.isEmpty());
        QCOMPARE(state.nextStepHint, hintBefore);
        QVERIFY2(state.lastToolResult.contains(QStringLiteral("already bound")),
                 qPrintable(state.lastToolResult));
    }

    void workingState_listDocuments_reportsOpenDocumentCount()
    {
        AgentRunner::AgentWorkingState state = AgentRunner::initialWorkingState(
            QStringLiteral("What tabs are open?"));

        QJsonArray docs;
        docs.append(QJsonObject{{QStringLiteral("index"), 0}});
        docs.append(QJsonObject{{QStringLiteral("index"), 1}});
        docs.append(QJsonObject{{QStringLiteral("index"), 2}});
        AgentRunner::updateWorkingStateFromToolResult(
            state,
            QStringLiteral("list_documents"),
            QJsonObject{},
            QJsonObject{{QStringLiteral("success"), true},
                        {QStringLiteral("documents"), docs}});

        QCOMPARE(state.lastToolResult,
                 QStringLiteral("list_documents succeeded: 3 open document(s)"));
        // A read never earns a confirmed fact.
        QVERIFY(state.confirmedFacts.isEmpty());
    }

    void workingState_documentOverview_carriesTheSummary()
    {
        AgentRunner::AgentWorkingState state = AgentRunner::initialWorkingState(
            QStringLiteral("What is in the other tab?"));

        AgentRunner::updateWorkingStateFromToolResult(
            state,
            QStringLiteral("get_document_overview"),
            QJsonObject{{QStringLiteral("documentIndex"), 1}},
            QJsonObject{{QStringLiteral("success"), true},
                        {QStringLiteral("summary"), QStringLiteral(
                             "Document 1 ('b.mid'): 4 track(s), 2480 note(s), "
                             "64 measure(s), 128000 ms.")}});

        QVERIFY2(state.lastToolResult.contains(QStringLiteral("b.mid")),
                 qPrintable(state.lastToolResult));
        QVERIFY(state.confirmedFacts.isEmpty());

        // Result without a summary still yields a usable line.
        AgentRunner::updateWorkingStateFromToolResult(
            state,
            QStringLiteral("get_document_overview"),
            QJsonObject{{QStringLiteral("documentIndex"), 1}},
            QJsonObject{{QStringLiteral("success"), true}});
        QCOMPARE(state.lastToolResult,
                 QStringLiteral("get_document_overview succeeded"));
    }

    // The dry-run summary is what the user confirms; it must persist in the
    // CONFIRMED FACTS (not just lastToolResult, which the next tool call
    // overwrites) so the dryRun=false turn still knows the numbers - same
    // idiom as convert_tempo_preserve_duration / thin_tempo_map.
    void workingState_importTracks_keepsDryRunSummaryAsFact()
    {
        AgentRunner::AgentWorkingState state = AgentRunner::initialWorkingState(
            QStringLiteral("Import the strings from the other file"));

        AgentRunner::updateWorkingStateFromToolResult(
            state,
            QStringLiteral("import_tracks_from_document"),
            QJsonObject{{QStringLiteral("documentIndex"), 1}},
            QJsonObject{{QStringLiteral("success"), true},
                        {QStringLiteral("dryRun"), true},
                        {QStringLiteral("summary"), QStringLiteral(
                             "Would import 3 track(s). Channel collision(s): 0, 1. "
                             "Tempo maps differ.")}});

        QCOMPARE(state.confirmedFacts.size(), 1);
        const QString fact = state.confirmedFacts.first();
        QVERIFY2(fact.contains(QStringLiteral("Would import 3 track(s)")),
                 qPrintable(fact));
        QVERIFY2(fact.contains(QStringLiteral("collision")), qPrintable(fact));

        // Overwrite lastToolResult with a later read - the fact must survive
        // into the state layer regardless.
        AgentRunner::updateWorkingStateFromToolResult(
            state, QStringLiteral("get_editor_state"), QJsonObject{},
            QJsonObject{{QStringLiteral("success"), true}});
        const QString layer = AgentRunner::stateLayerContent(state);
        QVERIFY2(layer.contains(QStringLiteral("Would import 3 track(s)")),
                 qPrintable(layer));
    }

    // --- Creator mode: the MIDI model writes, the agent steers ------------

    // The Creator's prompt names "midi-composer" and the "Song Plan", which
    // classifyTask() reads as a composition - the state every step then
    // carried was an editing run's. The Creator has its own: its task type,
    // no order to write notes, and no tool that is not in its list.
    void creatorState_isItsOwnAndNamesOnlyCreatorTools()
    {
        const QString creatorPrompt = QStringLiteral(
            "You are MidiPilot in Creator mode. The notes come from a MIDI-generation model "
            "(midi-composer or Orpheus). Something new belongs to the Song Plan.");
        // what the general path makes of that prompt - the reason for the own state
        QCOMPARE(AgentRunner::classifyTask(QStringLiteral("redo these bars"), creatorPrompt),
                 AgentRunner::TaskType::Composition);

        AppPaths::settings()->setValue(QStringLiteral("AI/ffxiv_mode"), true);
        const AgentRunner::AgentWorkingState state =
            AgentRunner::creatorWorkingState(QStringLiteral("redo these bars"));
        AppPaths::settings()->remove(QStringLiteral("AI/ffxiv_mode"));

        QCOMPARE(state.taskType, AgentRunner::TaskType::Creator);
        const QString layer = AgentRunner::stateLayerContent(state);
        QVERIFY2(layer.contains(QStringLiteral("Task type: creator")), qPrintable(layer));
        QVERIFY2(layer.contains(QStringLiteral("write_passage")), qPrintable(layer));
        QVERIFY2(layer.contains(QStringLiteral("Never write notes yourself")), qPrintable(layer));
        for (const QString &foreign : {QStringLiteral("insert_events"), QStringLiteral("replace_events"),
                                       QStringLiteral("note object"), QStringLiteral("program_change"),
                                       QStringLiteral("analyze_voice_load"), QStringLiteral("set tempo")}) {
            QVERIFY2(!layer.contains(foreign, Qt::CaseInsensitive),
                     qPrintable(foreign + QStringLiteral(" in: ") + layer));
        }
    }

    // Phase 56: a chosen task may say "ask first". The state layer of the first
    // request must not order the writing over it. Once something was written,
    // the answers were there and the normal hints go on.
    void task_comesBeforeTheNextStepHint()
    {
        AgentRunner::AgentWorkingState state = AgentRunner::initialWorkingState(
            QStringLiteral("compose an intro"));
        const QString writeHint = state.nextStepHint;
        AgentRunner::putTaskFirst(state);
        QVERIFY2(state.nextStepHint.startsWith(QStringLiteral("Follow the user's standing instructions")),
                 qPrintable(state.nextStepHint));
        QVERIFY(state.nextStepHint.contains(QStringLiteral("questions only, without a tool call")));
        QVERIFY(state.nextStepHint.endsWith(writeHint));
        // the layer has a size limit: the hint is its last line and must survive
        QVERIFY(AgentRunner::stateLayerContent(state).contains(writeHint));

        AgentRunner::updateWorkingStateFromToolResult(
            state, QStringLiteral("insert_events"),
            QJsonObject{{QStringLiteral("trackIndex"), 0}}, QJsonObject{{QStringLiteral("success"), true}});
        QVERIFY(!state.nextStepHint.contains(QStringLiteral("questions only")));
    }

    // After the pick the state must stop saying "call write_passage": a kept
    // variant is answered briefly, "Keep None" is answered with a question -
    // a second generation unasked costs quota and opens the window again.
    void creatorState_followsTheUsersPick()
    {
        AgentRunner::AgentWorkingState state =
            AgentRunner::creatorWorkingState(QStringLiteral("bars 9-16 again, calmer"));
        AgentRunner::updateWorkingStateFromToolResult(
            state, QStringLiteral("write_passage"),
            QJsonObject{{QStringLiteral("fromBar"), 9}, {QStringLiteral("bars"), 8}},
            QJsonObject{{QStringLiteral("success"), true}, {QStringLiteral("kept"), QStringLiteral("v3")},
                        {QStringLiteral("firstBar"), 9}, {QStringLiteral("lastBar"), 16}});
        QString layer = AgentRunner::stateLayerContent(state);
        QVERIFY2(layer.contains(QStringLiteral("the user kept v3 for bars 9-16")), qPrintable(layer));
        QVERIFY2(state.nextStepHint.startsWith(QStringLiteral("Answer briefly")),
                 qPrintable(state.nextStepHint));
        QVERIFY2(!state.nextStepHint.startsWith(QStringLiteral("Call write_passage")),
                 qPrintable(state.nextStepHint));

        state = AgentRunner::creatorWorkingState(QStringLiteral("bars 9-16 again, calmer"));
        AgentRunner::updateWorkingStateFromToolResult(
            state, QStringLiteral("write_passage"), QJsonObject{},
            QJsonObject{{QStringLiteral("success"), true}, {QStringLiteral("kept"), QJsonValue()},
                        {QStringLiteral("firstBar"), 9}, {QStringLiteral("lastBar"), 16}});
        layer = AgentRunner::stateLayerContent(state);
        QVERIFY2(layer.contains(QStringLiteral("kept none of the variants")), qPrintable(layer));
        QVERIFY2(state.nextStepHint.startsWith(QStringLiteral("Ask briefly what should be different")),
                 qPrintable(state.nextStepHint));
        QVERIFY2(state.nextStepHint.contains(QStringLiteral("Do not call write_passage again")),
                 qPrintable(state.nextStepHint));

        // a new track is followed by the passage that fills it
        state = AgentRunner::creatorWorkingState(QStringLiteral("add strings to the intro"));
        AgentRunner::updateWorkingStateFromToolResult(
            state, QStringLiteral("add_instrument_track"),
            QJsonObject{{QStringLiteral("name"), QStringLiteral("Strings")}},
            QJsonObject{{QStringLiteral("success"), true}, {QStringLiteral("trackIndex"), 5},
                        {QStringLiteral("trackName"), QStringLiteral("Strings %1")},
                        {QStringLiteral("channel"), 4}});
        QVERIFY2(state.nextStepHint.contains(QStringLiteral("write_passage with channels: [4]")),
                 qPrintable(state.nextStepHint));
        // the name is kept verbatim, also with a '%1' in it
        QVERIFY2(state.confirmedFacts.first().contains(QStringLiteral("Strings %1")),
                 qPrintable(state.confirmedFacts.first()));
    }

    // A retry hint goes into the conversation as a user message. The general
    // ones teach how to split insert_events calls - to a Creator run that
    // names a writing tool it must never use.
    void creatorHints_nameNoEventWritingTool()
    {
        const QString raw = QStringLiteral("HTTP 500: failed to parse tool call arguments as JSON");
        for (AgentRunner::RetryKind kind : {AgentRunner::RetryKind::Malformed,
                                            AgentRunner::RetryKind::MaxTokens,
                                            AgentRunner::RetryKind::Empty,
                                            AgentRunner::RetryKind::ToolCallCutOff}) {
            const QString hint = AgentRunner::hintForRetry(kind, raw, /*creatorMode=*/true);
            QVERIFY(!hint.isEmpty());
            QVERIFY2(!hint.contains(QStringLiteral("insert_events")), qPrintable(hint));
            QVERIFY2(!hint.contains(QStringLiteral("replace_events")), qPrintable(hint));
            // the general hint for the same error does name it - the difference is the point
            if (kind != AgentRunner::RetryKind::Empty)
                QVERIFY(AgentRunner::hintForRetry(kind, raw).contains(QStringLiteral("insert_events")));
        }
        QVERIFY(AgentRunner::hintForRetry(AgentRunner::RetryKind::ToolCallCutOff, raw, true)
                    .contains(QStringLiteral("write_passage")));
        QVERIFY(AgentRunner::hintForRetry(AgentRunner::RetryKind::Network, raw, true).isEmpty());
    }

    // --- A generator result in another tab --------------------------------
    // build_song, apply_generated_variant(new_document) and transcribe_audio
    // open a new tab, and an insert can land in another document than the
    // run's: the run follows neither by itself, so the state says where the
    // result is and how to get there.
    void workingState_generatorResultInAnotherTab_saysHowToMoveThere()
    {
        AgentRunner::AgentWorkingState state = AgentRunner::initialWorkingState(
            QStringLiteral("Build me a pirate song and tighten the drums"));
        AgentRunner::updateWorkingStateFromToolResult(
            state, QStringLiteral("build_song"),
            QJsonObject{{QStringLiteral("plan"), QStringLiteral("{}")}},
            QJsonObject{{QStringLiteral("success"), true}, {QStringLiteral("documentIndex"), 2}});
        QVERIFY2(state.confirmedFacts.last().contains(QStringLiteral("build_song opened document #2")),
                 qPrintable(state.confirmedFacts.last()));
        QVERIFY2(state.confirmedFacts.last().contains(QStringLiteral("still bound to its previous document")),
                 qPrintable(state.confirmedFacts.last()));
        QVERIFY2(state.nextStepHint.contains(QStringLiteral("switch_document with index 2")),
                 qPrintable(state.nextStepHint));

        state = AgentRunner::initialWorkingState(QStringLiteral("Transcribe song.mp3"));
        AgentRunner::updateWorkingStateFromToolResult(
            state, QStringLiteral("transcribe_audio"),
            QJsonObject{{QStringLiteral("audioPath"), QStringLiteral("song.mp3")}},
            QJsonObject{{QStringLiteral("success"), true}, {QStringLiteral("documentIndex"), 3}});
        QVERIFY2(state.nextStepHint.contains(QStringLiteral("switch_document with index 3")),
                 qPrintable(state.nextStepHint));

        state = AgentRunner::initialWorkingState(QStringLiteral("Open variant 2 as a new piece"));
        AgentRunner::updateWorkingStateFromToolResult(
            state, QStringLiteral("apply_generated_variant"),
            QJsonObject{{QStringLiteral("jobId"), 4}, {QStringLiteral("variant"), 2},
                        {QStringLiteral("mode"), QStringLiteral("new_document")}},
            QJsonObject{{QStringLiteral("success"), true}, {QStringLiteral("documentIndex"), 1}});
        QVERIFY2(state.nextStepHint.contains(QStringLiteral("switch_document with index 1")),
                 qPrintable(state.nextStepHint));

        // an insert into the run's own document needs no move ...
        state = AgentRunner::initialWorkingState(QStringLiteral("Insert variant 3"));
        const QString hintBefore = state.nextStepHint;
        AgentRunner::updateWorkingStateFromToolResult(
            state, QStringLiteral("apply_generated_variant"),
            QJsonObject{{QStringLiteral("jobId"), 4}, {QStringLiteral("variant"), 3},
                        {QStringLiteral("mode"), QStringLiteral("insert")}},
            QJsonObject{{QStringLiteral("success"), true}, {QStringLiteral("documentIndex"), 0}});
        QVERIFY(state.confirmedFacts.isEmpty());
        QCOMPARE(state.nextStepHint, hintBefore);
        // ... one into another document does
        AgentRunner::updateWorkingStateFromToolResult(
            state, QStringLiteral("apply_generated_variant"),
            QJsonObject{{QStringLiteral("jobId"), 4}, {QStringLiteral("variant"), 3},
                        {QStringLiteral("mode"), QStringLiteral("insert")}},
            QJsonObject{{QStringLiteral("success"), true}, {QStringLiteral("documentIndex"), 2},
                        {QStringLiteral("otherDocument"), true}});
        QVERIFY2(state.confirmedFacts.last().contains(QStringLiteral("wrote into document #2")),
                 qPrintable(state.confirmedFacts.last()));
        QVERIFY2(state.nextStepHint.contains(QStringLiteral("switch_document")),
                 qPrintable(state.nextStepHint));
    }

    // --- clone_document ----------------------------------------------------
    // The copy exists to be worked on while the original stays as it is: the
    // state says the original is unchanged and how to move to the copy.
    void workingState_cloneDocument_saysOriginalUnchangedAndHowToMove()
    {
        AgentRunner::AgentWorkingState state = AgentRunner::initialWorkingState(
            QStringLiteral("Keep the original tab untouched and work in a copy"));
        AgentRunner::updateWorkingStateFromToolResult(
            state, QStringLiteral("clone_document"), QJsonObject{},
            QJsonObject{{QStringLiteral("success"), true}, {QStringLiteral("documentIndex"), 2},
                        {QStringLiteral("title"), QStringLiteral("song.mid (copy)")}});
        QVERIFY2(state.confirmedFacts.last().contains(QStringLiteral("copy as document #2")),
                 qPrintable(state.confirmedFacts.last()));
        QVERIFY2(state.confirmedFacts.last().contains(QStringLiteral("original is unchanged")),
                 qPrintable(state.confirmedFacts.last()));
        QVERIFY2(state.nextStepHint.contains(QStringLiteral("switch_document with index 2")),
                 qPrintable(state.nextStepHint));
    }
};

// The run loop with an asynchronous tool (MidiCreator's
// generate_midi): the batch pauses at the async call - the event loop keeps
// running, nothing is sent - and resumes with the result in call order.
class TestAgentRunnerAsyncBatch : public QObject {
    Q_OBJECT

private:
    static QJsonObject response(const QStringList &tools) {
        QJsonArray calls;
        int n = 0;
        for (const QString &t : tools) {
            calls.append(QJsonObject{
                {QStringLiteral("id"), QStringLiteral("call%1").arg(++n)},
                {QStringLiteral("type"), QStringLiteral("function")},
                {QStringLiteral("function"), QJsonObject{{QStringLiteral("name"), t},
                                                         {QStringLiteral("arguments"), QStringLiteral("{}")}}}});
        }
        QJsonObject message{{QStringLiteral("role"), QStringLiteral("assistant")},
                            {QStringLiteral("content"), QString()},
                            {QStringLiteral("tool_calls"), calls}};
        return QJsonObject{{QStringLiteral("choices"),
                            QJsonArray{QJsonObject{{QStringLiteral("message"), message}}}}};
    }
    static QStringList toolResultIds(const QJsonArray &messages) {
        QStringList ids;
        for (const QJsonValue &m : messages) {
            if (m.toObject().value(QStringLiteral("role")).toString() == QLatin1String("tool"))
                ids << m.toObject().value(QStringLiteral("tool_call_id")).toString();
        }
        return ids;
    }
    // The request's state layer: the message right after the system prompt.
    static QString stateLayer(const QJsonArray &messages) {
        return messages.at(1).toObject().value(QStringLiteral("content")).toString();
    }
    static QJsonObject toolResult(const QJsonArray &messages, const QString &callId) {
        for (const QJsonValue &m : messages) {
            const QJsonObject o = m.toObject();
            if (o.value(QStringLiteral("role")).toString() == QLatin1String("tool")
                && o.value(QStringLiteral("tool_call_id")).toString() == callId) {
                return QJsonDocument::fromJson(o.value(QStringLiteral("content")).toString().toUtf8())
                    .object();
            }
        }
        return QJsonObject();
    }

private slots:
    void initTestCase()
    {
        AppPaths::setSettingsScopeForTests(QStringLiteral("MidiEditorTest"),
                                          QStringLiteral("AgentRunnerAsync"));
        AppPaths::settings()->clear();
    }
    void cleanupTestCase()
    {
        QSettings(QStringLiteral("MidiEditorTest"), QStringLiteral("AgentRunnerAsync")).clear();
        AppPaths::setSettingsScopeForTests(QString(), QString());
    }
    void init()
    {
        g_sendCount = 0;
        g_lastMessages = QJsonArray();
        g_executedTools.clear();
        g_asyncEnabled = true;
        g_pendingDone = nullptr;
        g_asyncCancelCount = 0;
        g_agentTools = {QStringLiteral("slow_tool"), QStringLiteral("fast_tool"),
                        QStringLiteral("a_tool"), QStringLiteral("b_tool")};
        g_creatorTools.clear();
        g_asyncTools = {QStringLiteral("slow_tool")};
        g_callers.clear();
        g_model.clear();
        g_switchTarget = nullptr;
        g_switchTitle.clear();
        AppPaths::settings()->remove(QStringLiteral("AI/ffxiv_mode"));
    }
    void cleanup()
    {
        g_model.clear();
        AppPaths::settings()->remove(QStringLiteral("AI/ffxiv_mode"));
    }

    void asyncTool_pausesTheBatchAndResumesInOrder()
    {
        AiClient client;
        AgentRunner runner(&client);
        QSignalSpy completed(&runner, &AgentRunner::stepCompleted);
        runner.run(QStringLiteral("system"), QJsonArray(), QStringLiteral("generate something"),
                   nullptr, nullptr);
        QCOMPARE(g_sendCount, 1);

        emit client.responseReceived(QString(), response({QStringLiteral("slow_tool"),
                                                          QStringLiteral("fast_tool")}));
        // paused at the async call: the next tool did not run, nothing was sent
        QCOMPARE(g_executedTools, QStringList({QStringLiteral("slow_tool(async)")}));
        QCOMPARE(g_sendCount, 1);
        QVERIFY(runner.isRunning());
        QCOMPARE(completed.count(), 0);
        QVERIFY(g_pendingDone);

        g_pendingDone(QJsonObject{{QStringLiteral("success"), true}, {QStringLiteral("jobId"), 7}});
        // resumed: the rest of the batch ran, then ONE request with both results in order
        QCOMPARE(g_executedTools, QStringList({QStringLiteral("slow_tool(async)"),
                                               QStringLiteral("fast_tool")}));
        QCOMPARE(completed.count(), 2);
        QCOMPARE(completed.at(0).at(1).toString(), QStringLiteral("slow_tool"));
        QCOMPARE(completed.at(0).at(2).toJsonObject().value(QStringLiteral("jobId")).toInt(), 7);
        QCOMPARE(g_sendCount, 2);
        QCOMPARE(toolResultIds(g_lastMessages), QStringList({QStringLiteral("call1"),
                                                             QStringLiteral("call2")}));
        QCOMPARE(g_asyncCancelCount, 0);
        runner.cancel();
    }

    void asyncTool_cancelStopsTheToolAndDropsTheResult()
    {
        AiClient client;
        AgentRunner runner(&client);
        QSignalSpy completed(&runner, &AgentRunner::stepCompleted);
        runner.run(QStringLiteral("system"), QJsonArray(), QStringLiteral("generate something"),
                   nullptr, nullptr);
        emit client.responseReceived(QString(), response({QStringLiteral("slow_tool")}));
        QVERIFY(g_pendingDone);
        runner.cancel();
        QCOMPARE(g_asyncCancelCount, 1);
        QVERIFY(!runner.isRunning());
        // a late result is dropped - no step, no request, no crash
        g_pendingDone(QJsonObject{{QStringLiteral("success"), true}});
        QCOMPARE(completed.count(), 0);
        QCOMPARE(g_sendCount, 1);
    }

    void syncTools_unchanged()
    {
        g_asyncEnabled = false;
        AiClient client;
        AgentRunner runner(&client);
        runner.run(QStringLiteral("system"), QJsonArray(), QStringLiteral("edit something"),
                   nullptr, nullptr);
        emit client.responseReceived(QString(), response({QStringLiteral("a_tool"),
                                                          QStringLiteral("b_tool")}));
        QCOMPARE(g_executedTools, QStringList({QStringLiteral("a_tool"), QStringLiteral("b_tool")}));
        QCOMPARE(g_sendCount, 2);
        QCOMPARE(toolResultIds(g_lastMessages), QStringList({QStringLiteral("call1"),
                                                             QStringLiteral("call2")}));
        // an Agent run says so to the executor
        QCOMPARE(g_callers.size(), 2);
        QVERIFY(g_callers.at(0) == ToolCaller::Agent);
        QVERIFY(g_callers.at(1) == ToolCaller::Agent);
        runner.cancel();
    }

    // --- The dispatch gate ------------------------------------------------
    // The tool list sent with a request is an offer. A model can still return
    // any name - from an earlier turn, from training, from a hint - and every
    // tool exists in the executor. Only a tool of the run's own list may run.

    void unlistedTool_isRefusedAndNeverRuns()
    {
        g_asyncEnabled = false;
        AiClient client;
        AgentRunner runner(&client);
        QSignalSpy completed(&runner, &AgentRunner::stepCompleted);
        runner.run(QStringLiteral("system"), QJsonArray(), QStringLiteral("edit something"),
                   nullptr, nullptr);
        // validate_ffxiv exists in the editor but is not in this run's list (FFXIV mode is off)
        emit client.responseReceived(QString(), response({QStringLiteral("validate_ffxiv"),
                                                          QStringLiteral("a_tool")}));
        QCOMPARE(g_executedTools, QStringList({QStringLiteral("a_tool")}));
        QCOMPARE(completed.count(), 2);
        const QJsonObject refused = completed.at(0).at(2).toJsonObject();
        QCOMPARE(refused.value(QStringLiteral("success")).toBool(true), false);
        QVERIFY(refused.value(QStringLiteral("notOffered")).toBool());
        const QString error = refused.value(QStringLiteral("error")).toString();
        QVERIFY2(error.contains(QStringLiteral("'validate_ffxiv'")), qPrintable(error));
        QVERIFY2(error.contains(QStringLiteral("not in this run's tool list")), qPrintable(error));
        // the run goes on: every call has its result, the refusal included
        QCOMPARE(g_sendCount, 2);
        QCOMPARE(toolResultIds(g_lastMessages), QStringList({QStringLiteral("call1"),
                                                             QStringLiteral("call2")}));
        QVERIFY(toolResult(g_lastMessages, QStringLiteral("call1"))
                    .value(QStringLiteral("notOffered")).toBool());
        runner.cancel();
    }

    // A call cut off at the output limit has arguments that are no JSON
    // object: it must not run with {} (all-optional tools would act on their
    // defaults). An empty argument string is a call without arguments.
    void truncatedArguments_areRefusedAndNeverRun()
    {
        g_asyncEnabled = false;
        AiClient client;
        AgentRunner runner(&client);
        QSignalSpy completed(&runner, &AgentRunner::stepCompleted);
        runner.run(QStringLiteral("system"), QJsonArray(), QStringLiteral("edit something"),
                   nullptr, nullptr);
        QJsonObject reply = response({QStringLiteral("a_tool"), QStringLiteral("b_tool")});
        QJsonObject message = reply.value(QStringLiteral("choices")).toArray().at(0).toObject()
                                  .value(QStringLiteral("message")).toObject();
        QJsonArray calls = message.value(QStringLiteral("tool_calls")).toArray();
        const QStringList argTexts{QStringLiteral("{\"name\": \"Lead"), QString()};
        for (int i = 0; i < calls.size(); ++i) {
            QJsonObject call = calls.at(i).toObject();
            QJsonObject fn = call.value(QStringLiteral("function")).toObject();
            fn[QStringLiteral("arguments")] = argTexts.at(i);
            call[QStringLiteral("function")] = fn;
            calls[i] = call;
        }
        message[QStringLiteral("tool_calls")] = calls;
        reply[QStringLiteral("choices")] = QJsonArray{QJsonObject{{QStringLiteral("message"), message}}};
        emit client.responseReceived(QString(), reply);

        QCOMPARE(g_executedTools, QStringList({QStringLiteral("b_tool")}));
        QCOMPARE(completed.count(), 2);
        const QJsonObject refused = completed.at(0).at(2).toJsonObject();
        QCOMPARE(refused.value(QStringLiteral("success")).toBool(true), false);
        QVERIFY(refused.value(QStringLiteral("error")).toString()
                    .contains(QStringLiteral("not a valid JSON object")));
        QCOMPARE(g_sendCount, 2);
        QCOMPARE(toolResultIds(g_lastMessages), QStringList({QStringLiteral("call1"),
                                                             QStringLiteral("call2")}));
        runner.cancel();
    }

    // A tool name the label table does not know is shown capped and without
    // line breaks - it is the model's raw text.
    void unknownToolName_stepLabelIsCleaned()
    {
        g_asyncEnabled = false;
        AiClient client;
        AgentRunner runner(&client);
        QSignalSpy started(&runner, &AgentRunner::stepStarted);
        runner.run(QStringLiteral("system"), QJsonArray(), QStringLiteral("edit something"),
                   nullptr, nullptr);
        const QString wild = QStringLiteral("evil\nname") + QString(200, QLatin1Char('x'));
        emit client.responseReceived(QString(), response({wild, QStringLiteral("a_tool")}));
        QCOMPARE(started.count(), 2);
        const QString label = started.at(0).at(1).value<UiText>().english();
        QVERIFY(!label.contains(QLatin1Char('\n')));
        QVERIFY(label.size() <= 90);
        QCOMPARE(started.at(1).at(1).value<UiText>().english(), QStringLiteral("a_tool"));
        QCOMPARE(g_executedTools, QStringList({QStringLiteral("a_tool")}));
        runner.cancel();
    }

    // The step labels are display only: the steps pane shows display(), in
    // the interface language; english() stays the English label (with the
    // English plural form) whatever language is installed.
    void stepLabels_displayTranslated_englishUnchanged()
    {
        g_asyncEnabled = false;
        AiClient client;
        AgentRunner runner(&client);
        QSignalSpy planned(&runner, &AgentRunner::stepsPlanned);
        runner.run(QStringLiteral("system"), QJsonArray(), QStringLiteral("edit something"),
                   nullptr, nullptr);
        QJsonObject reply = response({QStringLiteral("insert_events")});
        {
            // give the call its arguments: track 1, two events (compact format)
            QJsonObject choice = reply[QStringLiteral("choices")].toArray().at(0).toObject();
            QJsonObject message = choice[QStringLiteral("message")].toObject();
            QJsonArray calls = message[QStringLiteral("tool_calls")].toArray();
            QJsonObject call = calls.at(0).toObject();
            QJsonObject fn = call[QStringLiteral("function")].toObject();
            fn[QStringLiteral("arguments")] =
                QStringLiteral("{\"trackIndex\":1,\"events\":\"n,0,60;n,480,62\"}");
            call[QStringLiteral("function")] = fn;
            calls[0] = call;
            message[QStringLiteral("tool_calls")] = calls;
            choice[QStringLiteral("message")] = message;
            reply[QStringLiteral("choices")] = QJsonArray{choice};
        }
        ScopedScrambling scrambling;
        QVERIFY(scrambling.installed());
        emit client.responseReceived(QString(), reply);
        QCOMPARE(planned.count(), 1);
        const QList<UiText> labels = planned.at(0).at(1).value<QList<UiText>>();
        QCOMPARE(labels.size(), 1);
        QCOMPARE(labels.at(0).english(), QString::fromUtf8("Insert events \u2014 Track 1 (2 events)"));
        QString shown = ScramblingTranslator::scramble(
            QString::fromUtf8("Insert events \u2014 Track %1 (%n event(s))"));
        shown.replace(QStringLiteral("%1"), QStringLiteral("1")).replace(QStringLiteral("%n"), QStringLiteral("2"));
        QCOMPARE(labels.at(0).display(), shown);
        runner.cancel();
    }

    // After switch_document the step label names the tab the way the tab bar
    // does ("Untitled" and the " (copy)" mark in the interface language);
    // english() keeps the English list title.
    void switchedStepLabel_documentTitleDisplayTranslated_englishUnchanged()
    {
        const QString untitledShown = ScramblingTranslator::scramble(QStringLiteral("Untitled"));
        const QString copyShown = ScramblingTranslator::scramble(QStringLiteral("%1 (copy)"))
                                      .replace(QStringLiteral("%1"), untitledShown);
        const QList<QPair<QString, QString>> cases{
            {QStringLiteral("Untitled"), untitledShown},
            {QStringLiteral("Untitled (copy)"), copyShown},
            {QStringLiteral("Song.mid"), QStringLiteral("Song.mid")}};
        for (const auto &c : cases) {
            g_asyncEnabled = false;
            g_agentTools = {QStringLiteral("a_tool"), QStringLiteral("switch_document")};
            static int fakeDoc = 0;
            g_switchTarget = reinterpret_cast<MidiFile *>(&fakeDoc);
            g_switchTitle = c.first;
            MidiPilotWidget widget;
            AiClient client;
            AgentRunner runner(&client);
            QSignalSpy started(&runner, &AgentRunner::stepStarted);
            runner.run(QStringLiteral("system"), QJsonArray(), QStringLiteral("edit something"),
                       nullptr, &widget);
            ScopedScrambling scrambling;
            QVERIFY(scrambling.installed());
            emit client.responseReceived(QString(), response({QStringLiteral("switch_document"),
                                                              QStringLiteral("a_tool")}));
            g_switchTarget = nullptr;
            g_switchTitle.clear();
            QCOMPARE(started.count(), 2);
            const UiText label = started.at(1).at(1).value<UiText>();
            QCOMPARE(label.english(), QStringLiteral("a_tool [in %1]").arg(c.first));
            const QString shown = label.display();
            QVERIFY2(shown.endsWith(QStringLiteral(" %1]").arg(c.second)), qPrintable(shown));
            if (c.first != c.second)
                QVERIFY2(!shown.contains(c.first), qPrintable(shown));
            runner.cancel();
        }
    }

    // The final text of a run stopped at the step limit is shown in the
    // interface language, like every other final text; english() (the
    // history's form) stays English.
    void stopAtLimit_finalTextDisplayTranslated_englishUnchanged()
    {
        g_asyncEnabled = false;
        AiClient client;
        AgentRunner runner(&client);
        QSignalSpy finished(&runner, &AgentRunner::finished);
        runner.run(QStringLiteral("system"), QJsonArray(), QStringLiteral("edit something"),
                   nullptr, nullptr);
        ScopedScrambling scrambling;
        QVERIFY(scrambling.installed());
        runner.stopAtLimit();
        QCOMPARE(finished.count(), 1);
        const UiText text = finished.at(0).at(0).value<UiText>();
        // the English plural forms built into the executable (every test target
        // links them): no step taken yet reads "0 steps", never "step(s)"
        QCOMPARE(text.english(), QStringLiteral("Agent stopped at step limit (0 steps)."));
        QCOMPARE(UiText::translate("AgentRunner", "Agent stopped at step limit (%n step(s)).", nullptr, 1).english(),
                 QStringLiteral("Agent stopped at step limit (1 step)."));
        QCOMPARE(UiText::translate("AgentRunner", "Agent stopped at step limit (%n step(s)).", nullptr, 5).english(),
                 QStringLiteral("Agent stopped at step limit (5 steps)."));
        QVERIFY2(!text.display().contains(QStringLiteral("Agent stopped")), qPrintable(text.display()));
        QVERIFY2(text.display().startsWith(ScramblingTranslator::scramble(QStringLiteral("Agent stopped at step limit"))),
                 qPrintable(text.display()));
    }

    void unlistedAsyncTool_isRefusedBeforeItStarts()
    {
        g_agentTools = {QStringLiteral("a_tool")}; // slow_tool is asynchronous, but not offered
        AiClient client;
        AgentRunner runner(&client);
        runner.run(QStringLiteral("system"), QJsonArray(), QStringLiteral("generate something"),
                   nullptr, nullptr);
        emit client.responseReceived(QString(), response({QStringLiteral("slow_tool")}));
        QVERIFY(g_executedTools.isEmpty());
        QVERIFY(!g_pendingDone);
        QCOMPARE(g_sendCount, 2); // answered at once with the refusal
        QVERIFY(toolResult(g_lastMessages, QStringLiteral("call1"))
                    .value(QStringLiteral("notOffered")).toBool());
        runner.cancel();
    }

    // Creator mode: the MIDI model writes the notes. A Creator run that
    // returns insert_events must not get to write them, switch_document must
    // not re-bind it, and the generator's own tools are not its tools - while
    // its reading tools and write_passage run, as ToolCaller::Creator.
    void creatorRun_runsOnlyItsOwnTools()
    {
        g_agentTools = {QStringLiteral("insert_events"), QStringLiteral("replace_events"),
                        QStringLiteral("switch_document"), QStringLiteral("generate_midi"),
                        QStringLiteral("get_editor_state")};
        g_creatorTools = {QStringLiteral("get_editor_state"), QStringLiteral("write_passage")};
        g_asyncTools = {QStringLiteral("write_passage"), QStringLiteral("generate_midi")};
        AiClient client;
        AgentRunner runner(&client);
        runner.setCreatorMode(true);
        QSignalSpy completed(&runner, &AgentRunner::stepCompleted);
        runner.run(QStringLiteral("system"), QJsonArray(), QStringLiteral("redo these bars"),
                   nullptr, nullptr);
        emit client.responseReceived(
            QString(), response({QStringLiteral("insert_events"), QStringLiteral("replace_events"),
                                 QStringLiteral("switch_document"), QStringLiteral("generate_midi"),
                                 QStringLiteral("get_editor_state"), QStringLiteral("write_passage")}));
        QCOMPARE(g_executedTools, QStringList({QStringLiteral("get_editor_state"),
                                               QStringLiteral("write_passage(async)")}));
        QCOMPARE(g_callers.size(), 2);
        QVERIFY(g_callers.at(0) == ToolCaller::Creator);
        QVERIFY(g_callers.at(1) == ToolCaller::Creator);
        QCOMPARE(completed.count(), 5); // four refusals and the read; write_passage waits
        for (int i = 0; i < 4; ++i) {
            const QJsonObject refused = completed.at(i).at(2).toJsonObject();
            QCOMPARE(refused.value(QStringLiteral("success")).toBool(true), false);
            QVERIFY(refused.value(QStringLiteral("notOffered")).toBool());
            QVERIFY2(refused.value(QStringLiteral("error")).toString()
                         .contains(QStringLiteral("not available in Creator mode")),
                     qPrintable(refused.value(QStringLiteral("error")).toString()));
        }

        // "Keep None": the next request's state asks a question instead of
        // sending the model back to write_passage
        QVERIFY(g_pendingDone);
        g_pendingDone(QJsonObject{{QStringLiteral("success"), true}, {QStringLiteral("kept"), QJsonValue()},
                                  {QStringLiteral("firstBar"), 9}, {QStringLiteral("lastBar"), 16}});
        QCOMPARE(g_sendCount, 2);
        const QString layer = stateLayer(g_lastMessages);
        QVERIFY2(layer.contains(QStringLiteral("kept none of the variants")), qPrintable(layer));
        QVERIFY2(layer.contains(QStringLiteral("Do not call write_passage again")), qPrintable(layer));
        QVERIFY2(!layer.contains(QStringLiteral("Next step: Call write_passage")), qPrintable(layer));
        runner.cancel();
    }

    // The Creator's prompt reads like a composition request to the task
    // classifier, and for the models with the note-anchoring policy the state
    // of such a run orders note objects every step. A Creator run must not
    // carry that, nor the FFXIV sentence that names a tool it does not have.
    void creatorRun_stateNeverOrdersNotes()
    {
        g_model = QStringLiteral("gpt-5.5");
        AppPaths::settings()->setValue(QStringLiteral("AI/ffxiv_mode"), true);
        g_creatorTools = {QStringLiteral("get_editor_state"), QStringLiteral("write_passage")};
        const QString creatorPrompt = QStringLiteral(
            "You are MidiPilot in Creator mode. The notes come from a MIDI-generation model "
            "(midi-composer or Orpheus). Something new belongs to the Song Plan.");
        {
            AiClient client;
            AgentRunner runner(&client);
            runner.setCreatorMode(true);
            runner.run(creatorPrompt, QJsonArray(), QStringLiteral("redo these bars"), nullptr, nullptr);
            QCOMPARE(g_sendCount, 1);
            const QString layer = stateLayer(g_lastMessages);
            QVERIFY2(layer.contains(QStringLiteral("Task type: creator")), qPrintable(layer));
            QVERIFY2(layer.contains(QStringLiteral("write_passage")), qPrintable(layer));
            for (const QString &foreign : {QStringLiteral("note object"), QStringLiteral("program_change"),
                                           QStringLiteral("insert substantial"),
                                           QStringLiteral("insert_events"),
                                           QStringLiteral("analyze_voice_load")}) {
                QVERIFY2(!layer.contains(foreign), qPrintable(foreign + QStringLiteral(" in: ") + layer));
            }
            runner.cancel();
        }
        // The same model and prompt in an editing run does get the note
        // constraints: the policy is alive, the Creator run is spared.
        {
            AiClient client;
            AgentRunner runner(&client);
            runner.run(creatorPrompt, QJsonArray(), QStringLiteral("redo these bars"), nullptr, nullptr);
            const QString layer = stateLayer(g_lastMessages);
            QVERIFY2(layer.contains(QStringLiteral("note object")), qPrintable(layer));
            runner.cancel();
        }
    }

    // The FFXIV tools join the run's list the moment the mode is switched on,
    // so the gate does not refuse them in the batch that switched it.
    void ffxivSwitch_opensItsToolsWithinTheSameBatch()
    {
        g_asyncEnabled = false;
        g_agentTools = {QStringLiteral("set_ffxiv_mode"), QStringLiteral("a_tool")};
        AiClient client;
        AgentRunner runner(&client);
        runner.run(QStringLiteral("system"), QJsonArray(), QStringLiteral("check this for the game"),
                   nullptr, nullptr);
        emit client.responseReceived(QString(), response({QStringLiteral("validate_ffxiv")}));
        QVERIFY(g_executedTools.isEmpty()); // mode off: not in the list
        emit client.responseReceived(QString(), response({QStringLiteral("set_ffxiv_mode"),
                                                          QStringLiteral("validate_ffxiv")}));
        QCOMPARE(g_executedTools, QStringList({QStringLiteral("set_ffxiv_mode"),
                                               QStringLiteral("validate_ffxiv")}));
        runner.cancel();
    }
};

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    int status = 0;
    {
        TestAgentRunnerState state;
        status |= QTest::qExec(&state, argc, argv);
    }
    {
        TestAgentRunnerAsyncBatch batch;
        status |= QTest::qExec(&batch, argc, argv);
    }
    return status;
}
#include "test_agent_runner_state.moc"
