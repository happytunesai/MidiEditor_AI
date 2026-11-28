#ifndef SECRETREDACTOR_H
#define SECRETREDACTOR_H

#include <QRegularExpression>
#include <QString>
#include <QStringList>

/**
 * \file SecretRedactor.h
 *
 * \brief One shared redactor for every string that leaves the AI layer
 *        towards a human: the plaintext API log, a status label, a chat
 *        error bubble.
 *
 * Two providers hand us the credential back in plain sight:
 *  - Gemini carries the API key as a URL query item, so Qt's
 *    QNetworkReply::errorString() (which quotes the full URL) and some HTTP
 *    error bodies contain the key verbatim;
 *  - a custom endpoint may be configured with a key in the query as well.
 *
 * Header-only on purpose: AiClient.cpp and ModelListFetcher.cpp both need it
 * and they are compiled into different unit-test targets, so an inline
 * function keeps the one implementation reachable from both without a new
 * translation unit in any target's source list.
 *
 * NEVER run this over data that is about to be sent to the API - it is an
 * output filter for human-visible text only.
 */
namespace AiSecrets {

/**
 * \brief Returns \a text with \a apiKey and any key=/token= query value
 *        replaced by "***".
 * \param text Text about to be logged or shown to the user.
 * \param apiKey The credential in use, if known. Only keys of 8 characters
 *        or more are replaced literally: a 1-2 character value (a placeholder
 *        or a half-typed field) would otherwise turn ordinary words into
 *        "***" and make the log unreadable. Real provider keys are far
 *        longer, so nothing that matters is missed.
 */
inline QString redactSecrets(const QString &text, const QString &apiKey = QString())
{
    if (text.isEmpty())
        return text;

    QString out = text;
    if (apiKey.size() >= 8)
        out.replace(apiKey, QStringLiteral("***"));

    // Catches the key even when it is not the configured one (a profile key,
    // a stale request still in flight) and covers the common spellings. The
    // OAuth names (code, state, nonce, code_verifier, refresh/id tokens,
    // client_secret) cover the ChatGPT sign-in: an authorization or callback
    // URL quoted in an error must not carry them into a log.
    static const QRegularExpression secretParam(
        QStringLiteral("\\b(key|api_key|apikey|access_token|token|refresh_token|id_token|"
                       "id_token_hint|code|code_verifier|state|nonce|client_secret)"
                       "=[^&\\s\"']+"),
        QRegularExpression::CaseInsensitiveOption);
    out.replace(secretParam, QStringLiteral("\\1=***"));

    // The same names as JSON fields (a token response quoted in an error).
    static const QRegularExpression secretJson(
        QStringLiteral("\"(access_token|refresh_token|id_token|code_verifier|client_secret)\""
                       "\\s*:\\s*\"[^\"]*\""),
        QRegularExpression::CaseInsensitiveOption);
    out.replace(secretJson, QStringLiteral("\"\\1\":\"***\""));

    // An Authorization header value, whatever the credential behind it.
    static const QRegularExpression bearer(
        QStringLiteral("\\bBearer\\s+[^\\s\"',;]+"),
        QRegularExpression::CaseInsensitiveOption);
    out.replace(bearer, QStringLiteral("Bearer ***"));

    // Anything JWT-shaped (the ChatGPT access and ID tokens are JWTs).
    static const QRegularExpression jwt(
        QStringLiteral("\\beyJ[A-Za-z0-9_-]+\\.[A-Za-z0-9_-]+\\.[A-Za-z0-9_-]*"));
    out.replace(jwt, QStringLiteral("***"));
    return out;
}

/**
 * \brief As above, and every string of \a secrets (the live ChatGPT access and
 *        refresh tokens) replaced literally - a token that is not JWT-shaped
 *        is caught too. The same 8-character floor as for \a apiKey applies.
 */
inline QString redactSecrets(const QString &text, const QString &apiKey,
                             const QStringList &secrets)
{
    if (text.isEmpty())
        return text;
    QString out = text;
    for (const QString &secret : secrets) {
        if (secret.size() >= 8)
            out.replace(secret, QStringLiteral("***"));
    }
    return redactSecrets(out, apiKey);
}

} // namespace AiSecrets

#endif // SECRETREDACTOR_H
