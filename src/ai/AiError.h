/*
 * MidiEditor AI
 *
 * AiError - one failure of the AI client family, as codes (Phase 54, the
 * display bridge, decision D2 of the REV-I18N map; see src/UiText.h).
 *
 * AiClient, AgentRunner and the Claude and ChatGPT plan modules report a
 * failure as an AiError: the sentence a person reads (a UiText that carries the
 * UiErrorKind), the HTTP status that sentence reports, and - kept apart - the
 * provider's own words the sentence quotes. The kind is set where the failure
 * is detected. Every decision about a failure is made on these codes: whether
 * the agent retries and with which hint (retryKind()), whether Simple mode
 * replays the request (replayable()), whether the provider refused the
 * request's content (httpStatus), whether it is a plan error. The sentence is
 * never read: once it is translated, its wording says nothing.
 *
 * The provider's words (an error body, Qt's network error text, a finish or
 * stop reason) come with no kind of their own, so the word lists of the old
 * classifiers still apply - to those words alone, never to a sentence of ours.
 * A producer puts into providerText exactly the external text its sentence
 * quotes, nothing more; the decision is then the one the old classifiers made
 * on the whole English sentence.
 *
 * Header-only (Qt Core and UiText), so a test of AgentRunner links nothing new.
 */

#ifndef AIERROR_H_
#define AIERROR_H_

#include "../UiText.h"

#include <QMetaType>
#include <QString>

struct AiError {
    /// The sentence for the chat (english() for logs, display() for the
    /// bubble). Its kind() is the class of the failure.
    UiText message;
    /// The provider's own words that \a message quotes (an error body, Qt's
    /// network error text, a finish reason) - untranslated. Empty when the
    /// message quotes none. The only text a decision may still read.
    QString providerText;
    /// The HTTP status \a message reports ("... (HTTP 503)"), 0 when it reports
    /// none - whatever the kind.
    int httpStatus = 0;
    /// Repeating the same request cannot help: nothing retries it. Every plan
    /// error is terminal as well (isTerminal()).
    bool terminal = false;

    UiErrorKind kind() const { return message.kind(); }
    bool isEmpty() const { return message.isEmpty(); }
    bool isTerminal() const { return terminal || kind() == UiErrorKind::PlanError; }

    static AiError make(const UiText &message, UiErrorKind kind, int httpStatus = 0,
                        const QString &providerText = QString())
    {
        AiError e;
        e.message = message.withKind(kind, httpStatus);
        e.httpStatus = httpStatus;
        e.providerText = providerText;
        return e;
    }

    /// An HTTP failure: the kind HttpStatus when \a status is an HTTP status,
    /// Other when no answer came (status 0).
    static AiError http(const UiText &message, int status, const QString &providerText = QString())
    {
        return make(message, status > 0 ? UiErrorKind::HttpStatus : UiErrorKind::Other,
                    status > 0 ? status : 0, providerText);
    }

    /// A plan error: terminal, never retried.
    static AiError planError(const UiText &message)
    {
        AiError e = make(message, UiErrorKind::PlanError);
        e.terminal = true;
        return e;
    }

    AiError asTerminal() const
    {
        AiError e(*this);
        e.terminal = true;
        return e;
    }

    /// The same failure (kind, status, provider's words, terminal) told by
    /// another sentence - a caller's wrapper around it.
    AiError reworded(const UiText &sentence) const
    {
        AiError e(*this);
        e.message = sentence.withKind(kind(), message.httpStatus());
        return e;
    }
};

Q_DECLARE_METATYPE(AiError)

/// What the agent does after a failed request: retry with a corrective hint of
/// this kind, retry silently (Network), or give up (None).
enum class AiRetryKind { None, Malformed, MaxTokens, Empty, Network, ToolCallCutOff };

namespace AiErrors {

/**
 * True when \a providerWords - a server's own message, never a sentence of
 * ours - complain that a tool call the model produced could not be parsed.
 *
 * Local servers (llama.cpp, Ollama) answer HTTP 500 for this, which reads like
 * a transient outage but is not one: the same prompt reproduces it, because one
 * tool call tried to write so much that generation ran out of context and the
 * arguments JSON was cut off mid-object. Only a corrective retry that tells the
 * model to write smaller steps can help (TOOLJSON-500).
 *
 * llama.cpp says "Failed to parse tool call arguments as JSON: ... unexpected
 * end of input"; others word it differently, so this matches the substance: it
 * is about a tool/function call, and about it not parsing.
 */
inline bool wordsSayUnparsableToolCall(const QString &providerWords)
{
    if (providerWords.isEmpty())
        return false;
    const QString l = providerWords.toLower();
    const bool aboutAToolCall = l.contains(QStringLiteral("tool call"))
                                || l.contains(QStringLiteral("tool_call"))
                                || l.contains(QStringLiteral("function call"))
                                || l.contains(QStringLiteral("function_call"));
    const bool aboutParsing = l.contains(QStringLiteral("parse"))
                              || l.contains(QStringLiteral("unexpected end of input"))
                              || l.contains(QStringLiteral("invalid json"));
    return aboutAToolCall && aboutParsing;
}

/**
 * The agent's retry class of \a error, in the order the agent always decided:
 * a terminal error (a plan error, a failure no repeat can fix) first, then a
 * tool call that did not parse, a malformed tool call, the token limit, an
 * empty answer, a timeout or network problem (also any HTTP 5xx and 429 the
 * message reports), and OpenRouter's per-upstream refusals. At each step the
 * kind decides, and the provider's own words may add what they name.
 */
inline AiRetryKind retryKind(const AiError &error)
{
    if (error.isTerminal())
        return AiRetryKind::None;
    const UiErrorKind kind = error.kind();
    const QString p = error.providerText.toLower();
    auto says = [&p](const char *words) { return p.contains(QLatin1String(words)); };

    if (kind == UiErrorKind::ToolCallCutOff || wordsSayUnparsableToolCall(error.providerText))
        return AiRetryKind::ToolCallCutOff;
    if (kind == UiErrorKind::MalformedToolCall || says("malformed"))
        return AiRetryKind::Malformed;
    if (kind == UiErrorKind::Truncated || says("max_tokens") || says("max tokens")
        || says("cut off") || says("truncated"))
        return AiRetryKind::MaxTokens;
    if (kind == UiErrorKind::EmptyAnswer || says("empty response") || says("ended without output")
        || says("no text and no tool call"))
        return AiRetryKind::Empty;
    // Network / transient HTTP errors. 4xx statuses are not recoverable by
    // repeating the request (429 aside: the client's own backoff is over).
    const int status = error.httpStatus;
    if (kind == UiErrorKind::Timeout || kind == UiErrorKind::Network
        || (status >= 500 && status <= 599) || status == 429
        || says("timeout") || says("timed out") || says("connection") || says("network")
        || says("http 5") || says("503") || says("502") || says("504") || says("500")
        || says("429"))
        return AiRetryKind::Network;
    // OpenRouter: HTTP 400 with "Provider returned error" / a provider_name
    // means one upstream provider rejected the request; OpenRouter routes to
    // another one on the next attempt, so it is effectively transient.
    if (says("provider returned error") || says("provider_name")
        || ((status == 400 || says("http 400")) && says("openrouter")))
        return AiRetryKind::Network;
    return AiRetryKind::None;
}

/**
 * Simple mode's self-healing replay: true for the same classes the agent
 * retries, except a tool call that did not parse - Simple mode has no
 * corrective hint, and replaying it unchanged reproduces it.
 */
inline bool replayable(const AiError &error)
{
    const AiRetryKind r = retryKind(error);
    return r != AiRetryKind::None && r != AiRetryKind::ToolCallCutOff;
}

/**
 * \a first and \a second in a row, each rendered in the same language. Only
 * for the glued plan texts ("ChatGPT plan - " + a sentence of its own) whose
 * source texts stay unchanged until stage 4 makes them whole sentences. The
 * template has no catalog entry (lupdate reads string literals only).
 */
inline UiText concatenated(const UiText &first, const UiText &second)
{
    static const char kContext[] = "AiError";
    static const char kPair[] = "%1%2";
    return UiText::translate(kContext, kPair).arg(first).arg(second);
}

} // namespace AiErrors

#endif // AIERROR_H_
