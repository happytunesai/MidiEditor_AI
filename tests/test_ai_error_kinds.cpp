// Tests for decision D2 of the display bridge (Phase 54, src/ai/AiError.h):
// the AI client's failures are classed by their kind, not by their wording.
//
// Before, AgentRunner, MidiPilot's Simple-mode replay, the plan-error check and
// the attachment clean-up matched words ("timed out", "HTTP 503", "ChatGPT plan
// - ") in the shown sentence - a translated sentence would have changed every
// one of those decisions. Now every producer sets the kind where it detects the
// failure, and the provider's own words travel apart (AiError::providerText).
//
// The table below holds the failures the client family produces, built the way
// their producers build them (the same contexts and source texts, the same
// kinds; ChatGptResponses and AnthropicMessages are called directly). For each
// one the decision by kind must equal the decision the old word matching made
// on the English sentence - kept below as wordingDecision() for exactly this
// comparison - and must stay the same while a translator changes every word.
// In the pseudo-language run the pseudo translator is active on top.

#include <QCoreApplication>
#include <QJsonObject>
#include <QRegularExpression>
#include <QTest>
#include <QTranslator>

#include "../src/UiText.h"
#include "../src/ai/AiError.h"
#include "../src/ai/AnthropicMessages.h"
#include "../src/ai/ChatAttachments.h"
#include "../src/ai/ChatGptResponses.h"

namespace {

// ROT13 on the letters of every text of every context; placeholders (%1, %L1,
// %n) and digits stay. Not one English word of a sentence survives.
class ScramblingTranslator : public QTranslator {
public:
    QString translate(const char *, const char *source, const char *, int) const override {
        if (!source)
            return QString();
        const QString in = QString::fromUtf8(source);
        QString out;
        out.reserve(in.size());
        for (int i = 0; i < in.size(); ++i) {
            const QChar c = in.at(i);
            if (c == QLatin1Char('%') && i + 1 < in.size()) {
                out += c;
                int j = i + 1;
                if (in.at(j) == QLatin1Char('L') || in.at(j) == QLatin1Char('n'))
                    out += in.at(j++);
                while (j < in.size() && in.at(j).isDigit())
                    out += in.at(j++);
                i = j - 1;
                continue;
            }
            const ushort u = c.unicode();
            if (u >= 'a' && u <= 'z')
                out += QChar(ushort('a' + (u - 'a' + 13) % 26));
            else if (u >= 'A' && u <= 'Z')
                out += QChar(ushort('A' + (u - 'A' + 13) % 26));
            else
                out += c;
        }
        return out;
    }
    bool isEmpty() const override { return false; }
};

// The retry decision as it was made on the whole sentence before decision D2
// (AgentRunner::classifyError, MidiPilotWidget's isRetriable and
// ChatAttachments::isContentRefusal of the previous release). Only for the
// comparison: nothing in the program decides this way any more.
AiRetryKind wordingDecision(const QString &sentence)
{
    if (sentence.startsWith(QStringLiteral("ChatGPT plan - ")))
        return AiRetryKind::None;
    if (AiErrors::wordsSayUnparsableToolCall(sentence))
        return AiRetryKind::ToolCallCutOff;
    const QString l = sentence.toLower();
    auto says = [&l](const char *words) { return l.contains(QLatin1String(words)); };
    if (says("malformed"))
        return AiRetryKind::Malformed;
    if (says("max_tokens") || says("max tokens") || says("cut off") || says("truncated"))
        return AiRetryKind::MaxTokens;
    if (says("empty response") || says("ended without output") || says("no text and no tool call"))
        return AiRetryKind::Empty;
    if (says("timeout") || says("timed out") || says("connection") || says("network")
        || says("http 5") || says("503") || says("502") || says("504") || says("500")
        || says("429"))
        return AiRetryKind::Network;
    if (says("provider returned error") || says("provider_name")
        || (says("http 400") && says("openrouter")))
        return AiRetryKind::Network;
    return AiRetryKind::None;
}

bool wordingReplay(const QString &sentence)
{
    const AiRetryKind r = wordingDecision(sentence);
    return r != AiRetryKind::None && r != AiRetryKind::ToolCallCutOff;
}

bool wordingRefusal(const QString &sentence)
{
    static const QRegularExpression re(QStringLiteral("HTTP (\\d{3})"));
    const QRegularExpressionMatch m = re.match(sentence);
    if (!m.hasMatch())
        return false;
    const int code = m.captured(1).toInt();
    return code == 400 || code == 413 || code == 415 || code == 422;
}

struct Case {
    const char *name;
    AiError error;
};

AiError make(const UiText &message, UiErrorKind kind, int status = 0, const QString &provider = QString())
{
    return AiError::make(message, kind, status, provider);
}

UiText client(const char *source)
{
    return UiText::translate("AiClient", source);
}

QJsonObject planBody(const char *code, const char *param = nullptr)
{
    QJsonObject e{{QStringLiteral("code"), QLatin1String(code)},
                  {QStringLiteral("message"), QStringLiteral("server text")}};
    if (param)
        e[QStringLiteral("param")] = QLatin1String(param);
    return QJsonObject{{QStringLiteral("error"), e}};
}

// Every failure family of the client, built as its producer builds it.
QList<Case> producedFailures()
{
    QList<Case> cases;
    const QString parseFailure = QStringLiteral(
        "Failed to parse tool call arguments as JSON: unexpected end of input");

    // --- AiClient, non-streamed answer ---
    cases << Case{"request timed out", make(client(
        "Request timed out. The prompt may be too complex for this model, "
        "or the provider is slow. Try a simpler prompt or a different model."), UiErrorKind::Timeout)};
    cases << Case{"invalid key", AiError::http(client("Invalid API key. Please check your key in Settings."), 401)};
    cases << Case{"quota, own text", make(client(
        "You exceeded your current quota, please check your plan and billing details."), UiErrorKind::Quota)};
    {
        const QString words = QStringLiteral("You exceeded your current quota.");
        cases << Case{"quota, provider text", make(UiText::verbatim(words), UiErrorKind::Quota, 0, words)};
    }
    cases << Case{"rate limit", make(client(
        "Rate limit reached for %1. Please wait a moment and try again - "
        "if it keeps happening, check your provider quota or switch model.").arg(QStringLiteral("OpenRouter")),
        UiErrorKind::Quota)};
    cases << Case{"rate limit with wait", make(client(
        "Rate limit reached for %1. Try again in about %2 s - this is your "
        "provider account's limit, not a bug. Check your quota or switch model "
        "if it persists.").arg(QStringLiteral("OpenAI")).arg(12), UiErrorKind::Quota)};
    cases << Case{"tool call the server could not parse", make(client(
        "The model produced a tool call that %1 could not parse - "
        "usually because one call tried to write too much and ran out "
        "of context. Ask for a smaller step (one track, a few bars at "
        "a time), or give the model a larger context window. "
        "Server said: %2").arg(QStringLiteral("Ollama")).arg(parseFailure),
        UiErrorKind::ToolCallCutOff, 0, parseFailure)};
    for (int status : {503, 529, 408}) {
        cases << Case{"busy", AiError::http(client(
            "%1 is busy or temporarily unavailable (HTTP %2). Please try again in a moment.")
            .arg(QStringLiteral("Ollama")).arg(status), status)};
    }
    cases << Case{"local server not running", make(client(
        "Can't reach the Ollama server at %1. Is Ollama installed and "
        "running? Start it (run \"ollama serve\" or launch the Ollama app), "
        "then try again. See the manual for local-AI setup.").arg(QStringLiteral("http://localhost:11434")),
        UiErrorKind::Network).asTerminal()};
    cases << Case{"no connection", make(client(
        "Unable to connect to the API. Please check your internet connection."), UiErrorKind::Network)};
    cases << Case{"network hiccup", make(client("Network hiccup talking to %1. Please try again.")
        .arg(QStringLiteral("Google Gemini")), UiErrorKind::Network)};
    {
        const QString qt = QStringLiteral(
            "Error transferring https://openrouter.ai/api/v1/chat/completions - server replied: Bad Request");
        cases << Case{"OpenRouter 400", AiError::http(client("API error (HTTP %1): %2").arg(400).arg(qt), 400, qt)};
        const QString refused = QStringLiteral("Connection refused");
        cases << Case{"no answer at all", AiError::http(client("API error (HTTP %1): %2").arg(0).arg(refused), 0, refused)};
        const QString gone = QStringLiteral("server replied: Gone");
        cases << Case{"other HTTP error", AiError::http(client("API error (HTTP %1): %2").arg(410).arg(gone), 410, gone)};
    }
    cases << Case{"invalid response", make(client("Invalid response from API."), UiErrorKind::Other)};
    cases << Case{"Claude without output", make(client(
        "Claude ended without output (stop_reason=%1) - "
        "the model returned no text and no tool call.").arg(QStringLiteral("end_turn")),
        UiErrorKind::EmptyAnswer, 0, QStringLiteral("end_turn"))};
    cases << Case{"empty response", make(client("Empty response from API."), UiErrorKind::EmptyAnswer)};
    cases << Case{"truncated, agent", make(client(
        "Response was truncated (output token limit reached). "
        "Try a simpler request, reduce the number of tracks/measures, "
        "or increase the token limit in Settings."), UiErrorKind::Truncated)};
    cases << Case{"truncated, simple", make(client(
        "Response was truncated (output token limit reached). "
        "This request may be too complex for Simple mode. "
        "Switch to Agent mode for large compositions."), UiErrorKind::Truncated)};
    // AiClient::anthropicTokenLimitMessage(): terminal in Simple mode.
    cases << Case{"token limit, simple", make(client(
        "The answer reached the output token limit before it was complete. "
        "Ask for less at once, raise or switch off the token limit in Settings, "
        "or use Agent mode for large compositions."), UiErrorKind::Truncated).asTerminal()};

    // --- AiClient, streamed answers ---
    cases << Case{"stream timed out", make(client(
        "Request timed out - no more data arrived from the server. "
        "With a local model the answer may simply need longer than the "
        "current limit; with a remote provider the connection dropped."), UiErrorKind::Timeout)};
    for (int status : {500, 400}) {
        const QString reason = QStringLiteral("HTTP %1").arg(status);
        cases << Case{"stream failed, settings changed", make(client(
            "Streaming failed (%1) and the AI connection settings "
            "changed meanwhile. Please send the request again.").arg(reason),
            UiErrorKind::Network, status)};
    }
    cases << Case{"stream failed, now the plan", make(client(
        "Streaming failed (%1) and the AI connection changed to the "
        "ChatGPT plan meanwhile. Please send the request again.").arg(QStringLiteral("empty stream")),
        UiErrorKind::Network)};
    {
        const QString busy = QStringLiteral("Service Unavailable {\"error\":\"overloaded\"}");
        cases << Case{"stream HTTP 503", AiError::http(client("Streaming error (HTTP %1): %2 %3")
            .arg(503).arg(QStringLiteral("Service Unavailable")).arg(QStringLiteral("{\"error\":\"overloaded\"}")),
            503, busy)};
        const QString noTools = QStringLiteral(
            "Not Found {\"error\":{\"message\":\"No endpoints found that support tool use.\"}}");
        cases << Case{"stream HTTP 404", AiError::http(client("Streaming error (HTTP %1): %2 %3")
            .arg(404).arg(QStringLiteral("Not Found"))
            .arg(QStringLiteral("{\"error\":{\"message\":\"No endpoints found that support tool use.\"}}")),
            404, noTools)};
        const QString cutOff = QStringLiteral("Internal Server Error {\"error\":\"") + parseFailure
                               + QStringLiteral("\"}");
        cases << Case{"stream HTTP 500, tool call did not parse",
                      AiError::http(UiText::verbatim(QStringLiteral("Streaming error (HTTP 500): ") + cutOff),
                                    500, cutOff)};
        const QString image = QStringLiteral("Bad Request\nimage could not be decoded");
        cases << Case{"Gemini stream HTTP 400", AiError::http(UiText::translate(
            "AiClient", "Gemini streaming error (HTTP %1): %2\n%3")
            .arg(400).arg(QStringLiteral("Bad Request")).arg(QStringLiteral("image could not be decoded")),
            400, image)};
    }
    const struct { const char *reason; const char *text; UiErrorKind kind; } gemini[] = {
        {"MALFORMED_FUNCTION_CALL", "Gemini ended without output (finishReason=%1) (Gemini produced an invalid "
                                    "function call — try a different model or simpler prompt)",
         UiErrorKind::MalformedToolCall},
        {"MAX_TOKENS", "Gemini ended without output (finishReason=%1) (response cut off — "
                       "increase max tokens or reduce request size)", UiErrorKind::Truncated},
        {"SAFETY", "Gemini ended without output (finishReason=%1) (blocked by Gemini safety filter)",
         UiErrorKind::EmptyAnswer},
        {"STOP", "Gemini ended without output (finishReason=%1) (the model returned no text "
                 "and no tool call — try rephrasing the prompt)", UiErrorKind::EmptyAnswer},
        {"STOP", "Gemini ended without output (finishReason=%1) (model spent its budget on "
                 "hidden thinking — try disabling thinking or lowering reasoning effort)",
         UiErrorKind::EmptyAnswer},
    };
    for (const auto &g : gemini) {
        cases << Case{"Gemini without output", make(client(g.text).arg(QLatin1String(g.reason)),
            g.kind, 0, QLatin1String(g.reason))};
    }
    {
        const QString qt = QStringLiteral("Host requires authentication");
        cases << Case{"Claude stream error", make(client("Streaming error: %1").arg(qt), UiErrorKind::Other, 0, qt)};
        cases << Case{"Claude stopped, overloaded", AiError::http(client(
            "Claude stopped mid-answer (%1, HTTP %2): %3 Please try again.")
            .arg(QStringLiteral("overloaded_error")).arg(529).arg(QStringLiteral("Overloaded")),
            529, QStringLiteral("overloaded_error Overloaded"))};
        cases << Case{"Claude stopped, rate limit", AiError::http(client(
            "Claude stopped mid-answer (%1, HTTP %2): %3 Please try again.")
            .arg(QStringLiteral("rate_limit_error")).arg(429).arg(QStringLiteral("Slow down")),
            429, QStringLiteral("rate_limit_error Slow down"))};
        cases << Case{"Claude stopped, unknown", make(client("Claude stopped mid-answer (%1): %2")
            .arg(QStringLiteral("odd_error")).arg(QStringLiteral("Something odd")),
            UiErrorKind::Other, 0, QStringLiteral("odd_error Something odd"))};
    }

    // --- AnthropicMessages ---
    {
        AnthropicMessages::StreamAccumulator acc;
        acc.consume(QJsonObject{{QStringLiteral("type"), QStringLiteral("message_start")},
                                {QStringLiteral("message"), QJsonObject{{QStringLiteral("model"),
                                                                         QStringLiteral("claude-x")}}}});
        // A stream without its end: errorType "incomplete_stream", kind Network.
        const AnthropicMessages::Result early = acc.finish();
        cases << Case{"Claude stream ended early", make(client("Claude stopped mid-answer (%1): %2")
            .arg(early.errorType).arg(early.errorMessage), early.errorMessage.kind(), 0, early.errorType)};
    }
    cases << Case{"Claude credit balance", AnthropicMessages::httpErrorMessage(
        400, QStringLiteral("invalid_request_error"),
        QStringLiteral("Your credit balance is too low to access the Anthropic API."))};
    cases << Case{"Claude refuses an image", AnthropicMessages::httpErrorMessage(
        400, QStringLiteral("invalid_request_error"), QStringLiteral("Could not process image"))};
    cases << Case{"Claude unknown model", AnthropicMessages::httpErrorMessage(
        404, QStringLiteral("not_found_error"), QStringLiteral("model: x"))};
    cases << Case{"Claude too large", AnthropicMessages::httpErrorMessage(
        413, QStringLiteral("request_too_large"), QStringLiteral("Request exceeds the maximum size"))};
    {
        AnthropicMessages::Result refused;
        refused.refusalCategory = QStringLiteral("cyber");
        cases << Case{"Claude refusal", AnthropicMessages::refusalMessage(refused)};
    }

    // --- ChatGPT plan: ChatGptResponses and the plan paths of AiClient ---
    using ChatGptResponses::classify;
    cases << Case{"plan usage limit", classify(429, planBody("subscription_sharing_usage_limit_exceeded")).error};
    cases << Case{"plan usage unavailable", classify(503, planBody("subscription_sharing_usage_unavailable")).error};
    cases << Case{"plan not eligible", classify(403, planBody("subscription_sharing_user_not_eligible")).error};
    cases << Case{"plan unsupported attachment",
                  classify(400, planBody("subscription_sharing_unsupported_capability", "input_file")).error};
    cases << Case{"plan unsupported model",
                  classify(400, planBody("subscription_sharing_unsupported_capability", "model")).error};
    cases << Case{"plan sign-in expired", classify(401, QJsonObject()).error};
    cases << Case{"plan rate limit", classify(429, planBody("rate_limit_exceeded")).error};
    cases << Case{"plan busy", classify(503, QJsonObject()).error};
    cases << Case{"plan server error mid-answer",
                  classify(0, QJsonObject{{QStringLiteral("code"), QStringLiteral("server_error")}}).error};
    cases << Case{"plan other HTTP error", classify(400, QJsonObject{{QStringLiteral("error"), QJsonObject{
        {QStringLiteral("message"), QStringLiteral("Unknown model x")},
        {QStringLiteral("code"), QStringLiteral("model_not_found")}}}}).error};
    cases << Case{"plan answer failed", classify(0, QJsonObject{
        {QStringLiteral("message"), QStringLiteral("The network path broke")}}).error};
    cases << Case{"plan stream interrupted", ChatGptResponses::interruptedError()};
    cases << Case{"plan not signed in", ChatGptResponses::planError(UiText::translate(
        "AiClient", "ChatGPT plan - not signed in. Sign in with ChatGPT in Settings > MidiPilot AI."))};
    cases << Case{"plan signed out", ChatGptResponses::planError(UiText::translate(
        "AiClient", "ChatGPT plan - the request was stopped because you signed out of ChatGPT."))};
    cases << Case{"plan redirect", AiError::http(client(
        "The ChatGPT plan API answered with an unexpected redirect (HTTP %1). "
        "The request was not sent on.").arg(302), 302)};
    cases << Case{"plan unreachable", make(client(
        "Unable to connect to the ChatGPT plan API. Please check your "
        "internet connection."), UiErrorKind::Network)};
    cases << Case{"plan network error", make(client("Network error talking to the ChatGPT plan API: %1")
        .arg(QStringLiteral("Socket operation timed out")), UiErrorKind::Network, 0,
        QStringLiteral("Socket operation timed out"))};
    cases << Case{"plan content filter", make(client("The model stopped its answer (content filter)."),
                                              UiErrorKind::Other)};
    cases << Case{"plan incomplete", make(client("The ChatGPT plan answer ended incomplete (%1).")
        .arg(QStringLiteral("odd_reason")), UiErrorKind::Other, 0, QStringLiteral("odd_reason"))};
    cases << Case{"plan without output", make(client(
        "The ChatGPT plan answer ended without output - the model returned "
        "no text and no tool call."), UiErrorKind::EmptyAnswer)};
    // The sign-in's reasons (ChatGptAuth), as AiClient passes them on.
    {
        const UiText reauth = UiText::translate(
            "ChatGptAuth", "ChatGPT plan - your sign-in has expired. Sign in again in Settings > MidiPilot AI.")
            .withKind(UiErrorKind::PlanError);
        cases << Case{"sign-in expired (account)", make(reauth, reauth.kind(), reauth.httpStatus())};
        const UiText offline = UiText::translate(
            "ChatGptAuth", "Couldn't reach the ChatGPT sign-in service (network error). Please try again.")
            .withKind(UiErrorKind::Network);
        cases << Case{"sign-in service offline", make(offline, offline.kind(), offline.httpStatus())};
        const UiText renew = UiText::translate(
            "ChatGptAuth", "The ChatGPT sign-in service couldn't renew your session right now (HTTP %1). "
                           "Your sign-in is kept; please try again in a moment.")
            .arg(503).withKind(UiErrorKind::HttpStatus, 503);
        cases << Case{"sign-in renewal busy", make(renew, renew.kind(), renew.httpStatus())};
        cases << Case{"sign-in service unreachable", make(client(
            "Couldn't reach the ChatGPT sign-in service. Please check "
            "your internet connection."), UiErrorKind::Network)};
    }

    // --- AgentRunner's own ---
    cases << Case{"agent empty response", make(
        UiText::verbatim(QStringLiteral("Empty response from API during agent loop.")), UiErrorKind::EmptyAnswer)};
    return cases;
}

} // namespace

class TestAiErrorKinds : public QObject {
    Q_OBJECT

private:
    ScramblingTranslator *_translator = nullptr;

    void checkDecisions(bool translated)
    {
        int changedWording = 0;
        const QList<Case> cases = producedFailures();
        QVERIFY(cases.size() > 60);
        for (const Case &c : cases) {
            const QString english = c.error.message.english();
            const QString why = QStringLiteral("%1: %2").arg(QLatin1String(c.name), english);
            QVERIFY2(c.error.kind() != UiErrorKind::None, qPrintable(why));
            QCOMPARE(AiErrors::retryKind(c.error), wordingDecision(english));
            QVERIFY2(AiErrors::replayable(c.error) == wordingReplay(english), qPrintable(why));
            QVERIFY2(ChatAttachments::isContentRefusal(c.error.httpStatus) == wordingRefusal(english),
                     qPrintable(why));
            QVERIFY2((c.error.kind() == UiErrorKind::PlanError)
                         == english.startsWith(ChatGptResponses::planErrorPrefix()),
                     qPrintable(why));
            if (translated) {
                const QString shown = c.error.message.display();
                if (shown != english)
                    ++changedWording;
                // Would the old matching have decided otherwise on the shown text?
                if (wordingDecision(shown) != wordingDecision(english)
                    || wordingRefusal(shown) != wordingRefusal(english))
                    ++_wouldHaveChanged;
            }
        }
        if (translated)
            QVERIFY(changedWording > cases.size() / 2);
    }

    int _wouldHaveChanged = 0;

private slots:
    void cleanup()
    {
        if (_translator) {
            QCoreApplication::removeTranslator(_translator);
            delete _translator;
            _translator = nullptr;
        }
    }

    // Without a translator of the test (in the pseudo run: under the pseudo
    // language), every decision equals the one made on the English sentence.
    void decisionsByKindEqualTheEnglishWording()
    {
        checkDecisions(false);
    }

    // A translator that changes every word of every sentence changes none of
    // the decisions - and the old matching would have changed many of them.
    void translationChangesNoDecision()
    {
        _translator = new ScramblingTranslator;
        QVERIFY(QCoreApplication::installTranslator(_translator));
        _wouldHaveChanged = 0;
        checkDecisions(true);
        QVERIFY2(_wouldHaveChanged >= 20,
                 qPrintable(QStringLiteral("only %1 decisions depended on the wording").arg(_wouldHaveChanged)));
    }

    // The provider's own words are the one text a decision may still read:
    // they are never translated, whatever the sentence around them says.
    void providerWordsStillDecide()
    {
        _translator = new ScramblingTranslator;
        QVERIFY(QCoreApplication::installTranslator(_translator));
        const UiText sentence = UiText::translate("AiClient", "API error (HTTP %1): %2");
        auto withWords = [&sentence](int status, const QString &words) {
            return AiError::http(sentence.arg(status).arg(words), status, words);
        };
        QCOMPARE(AiErrors::retryKind(withWords(0, QStringLiteral("Connection closed"))), AiRetryKind::Network);
        QCOMPARE(AiErrors::retryKind(withWords(400, QStringLiteral("Provider returned error"))),
                 AiRetryKind::Network);
        QCOMPARE(AiErrors::retryKind(withWords(400, QStringLiteral("https://openrouter.ai/api/v1"))),
                 AiRetryKind::Network);
        QCOMPARE(AiErrors::retryKind(withWords(500, QStringLiteral("could not parse tool_call payload"))),
                 AiRetryKind::ToolCallCutOff);
        QCOMPARE(AiErrors::retryKind(withWords(400, QStringLiteral("MALFORMED_FUNCTION_CALL"))),
                 AiRetryKind::Malformed);
        QCOMPARE(AiErrors::retryKind(withWords(400, QStringLiteral("Bad Request"))), AiRetryKind::None);
        // Our sentence alone says nothing: the same words in it decide nothing.
        const AiError ours = AiError::make(
            UiText::verbatim(QStringLiteral("connection network timeout truncated HTTP 503")), UiErrorKind::Other);
        QCOMPARE(AiErrors::retryKind(ours), AiRetryKind::None);
        QVERIFY(!ChatAttachments::isContentRefusal(AiError::make(
            UiText::verbatim(QStringLiteral("API error (HTTP 400)")), UiErrorKind::Other).httpStatus));
    }

    // A caller's wrapper (AgentRunner's "(after N retry attempts)") keeps the
    // failure's codes; english() stays English for the log and the history.
    void rewordingKeepsTheCodes()
    {
        _translator = new ScramblingTranslator;
        QVERIFY(QCoreApplication::installTranslator(_translator));
        const AiError inner = AiError::http(
            UiText::translate("AiClient", "API error (HTTP %1): %2").arg(413).arg(QStringLiteral("too large")),
            413, QStringLiteral("too large"));
        const AiError wrapped = inner.reworded(
            UiText::translate("AgentRunner", "%1 (after %n retry attempt(s))", nullptr, 2).arg(inner.message));
        QCOMPARE(wrapped.kind(), UiErrorKind::HttpStatus);
        QCOMPARE(wrapped.httpStatus, 413);
        QCOMPARE(wrapped.message.httpStatus(), 413);
        QCOMPARE(wrapped.providerText, QStringLiteral("too large"));
        QVERIFY(ChatAttachments::isContentRefusal(wrapped.httpStatus));
        QCOMPARE(wrapped.message.english(),
                 QStringLiteral("API error (HTTP 413): too large (after 2 retry attempts)"));
        QVERIFY(wrapped.message.display() != wrapped.message.english());

        const AiError plan = ChatGptResponses::planError(
            UiText::translate("AiClient", "ChatGPT plan - not signed in. Sign in with ChatGPT in Settings > MidiPilot AI."));
        const AiError planWrapped = plan.reworded(
            UiText::translate("AgentRunner", "%1 (after %n retry attempt(s))", nullptr, 1).arg(plan.message));
        QVERIFY(planWrapped.isTerminal());
        QCOMPARE(AiErrors::retryKind(planWrapped), AiRetryKind::None);
        QVERIFY(planWrapped.message.english().startsWith(ChatGptResponses::planErrorPrefix()));
    }

    // A plan error is one whole sentence: translated as a whole, English as a
    // whole.
    void planSentenceIsOneLanguage()
    {
        _translator = new ScramblingTranslator;
        QVERIFY(QCoreApplication::installTranslator(_translator));
        const AiError plan = ChatGptResponses::classify(401, QJsonObject()).error;
        QCOMPARE(plan.message.english(),
                 QStringLiteral("ChatGPT plan - your sign-in has expired. Sign in again in Settings > MidiPilot AI."));
        const QString shown = plan.message.display();
        QCOMPARE(shown, _translator->translate("ChatGptResponses", plan.message.english().toUtf8().constData(), nullptr, -1));
        QVERIFY(!shown.contains(QStringLiteral("sign-in has expired")));
    }
};

QTEST_GUILESS_MAIN(TestAiErrorKinds)
#include "test_ai_error_kinds.moc"
