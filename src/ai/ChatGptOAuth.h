#ifndef CHATGPTOAUTH_H
#define CHATGPTOAUTH_H

#include <QByteArray>
#include <QDateTime>
#include <QList>
#include <QPair>
#include <QString>
#include <QUrl>

/**
 * \file ChatGptOAuth.h
 * \brief Pure building blocks of the "Sign in with ChatGPT" OAuth flow.
 *
 * No network and no state: PKCE, the authorize URL, the loopback callback, the
 * form bodies of the token, refresh and revocation endpoints, the token response
 * and the refresh error classes. Kept free of I/O so every rule of the protocol
 * (dynamic client, resource indicator, no scope on refresh, the issued client id
 * at the token endpoint) is pinned by unit tests. ChatGptAuth drives the flow.
 */
namespace ChatGptOAuth {

// ---- Fixed protocol values ---------------------------------------------------

inline QString authorizeEndpoint() { return QStringLiteral("https://auth.openai.com/api/accounts/authorize"); }
inline QString tokenEndpoint() { return QStringLiteral("https://auth.openai.com/api/accounts/oauth/token"); }
inline QString discoveryUrl() { return QStringLiteral("https://auth.openai.com/.well-known/openid-configuration"); }
/// The issuer the discovery document and every ID token must name.
inline QString expectedIssuer() { return QStringLiteral("https://auth.openai.com"); }
/// Resource indicator sent with the authorize request AND the token requests.
inline QString resource() { return QStringLiteral("https://api.openai.com/v1"); }
inline QString scopes() {
    return QStringLiteral("openid profile email offline_access resource.invoke chatgpt.tokens.use.direct");
}
/// The scope that allows requests to use the ChatGPT plan.
inline QString planScope() { return QStringLiteral("chatgpt.tokens.use.direct"); }
/// Client id of the first sign-in; NEVER sent to the token endpoint.
inline QString dynamicClientId() { return QStringLiteral("dynamic_agent_client"); }
inline QString agentName() { return QStringLiteral("MidiEditor AI"); }
inline QString callbackPath() { return QStringLiteral("/auth/callback"); }

// ---- Encoding / randomness ----------------------------------------------------

/// Base64url without padding (RFC 4648 section 5, RFC 7636).
QByteArray base64Url(const QByteArray &data);
/// \a bytes random bytes from the system CSPRNG, base64url encoded.
QByteArray randomUrlToken(int bytes = 32);
/// Comparison whose duration does not depend on where the inputs differ.
bool constantTimeEquals(const QByteArray &a, const QByteArray &b);

struct Pkce {
    QByteArray verifier;
    QByteArray challenge;
};
/// S256 challenge for a given verifier.
Pkce pkceFromVerifier(const QByteArray &verifier);
/// A fresh verifier (32 random bytes -> 43 characters) and its S256 challenge.
Pkce generatePkce();

// ---- Authorize request ----------------------------------------------------------

struct AuthorizeParams {
    QString clientId;           ///< the issued id; ignored when dynamicClient is set
    bool dynamicClient = true;  ///< first sign-in / another account: register a new client
    QString redirectUri;
    QString state;
    QString nonce;
    QString codeChallenge;
    QString hostId;             ///< sent with the dynamic registration only
    QString agentNameHint;      ///< sent with the dynamic registration only; default agentName()
    bool promptConsent = false; ///< prompt=consent, to grant plan access again
};
QUrl authorizeUrl(const AuthorizeParams &params);

// ---- Loopback callback ----------------------------------------------------------

struct Callback {
    QString path;
    QString code;
    QString state;
    QString clientId;
    QString error;
    QString errorDescription;
    bool duplicateParameter = false; ///< a relevant parameter appeared twice
};
/// Parses an HTTP request target such as "/auth/callback?code=...&state=...".
Callback parseCallbackTarget(const QByteArray &requestTarget);

enum class Verdict {
    Accept,
    WrongPath,
    StateMismatch,
    AccessDenied,
    ProviderError,
    MissingCode,
    MissingClientId,
    ClientIdMismatch,
    Malformed
};
/**
 * Judges a callback. The state is checked before the error, so a forged
 * "access_denied" from another page cannot cancel a sign-in. A dynamic sign-in
 * needs the issued client id in the callback; a re-sign-in with a saved client id
 * rejects a callback that names a different one.
 */
Verdict judge(const Callback &cb, const QString &expectedState, const QString &pendingClientId, bool dynamic);

// ---- Token endpoint bodies (application/x-www-form-urlencoded) -------------------

/// Form encoding with every reserved character percent-encoded.
QByteArray formEncode(const QList<QPair<QString, QString>> &fields);
/// Empty when \a clientId is empty or the dynamic client id (fails closed).
QByteArray tokenExchangeBody(const QString &code, const QString &redirectUri, const QString &clientId,
                             const QByteArray &codeVerifier);
/// grant_type=refresh_token with the resource and WITHOUT a scope. Empty on a bad client id.
QByteArray refreshBody(const QString &clientId, const QString &refreshToken);
/// RFC 7009 revocation of the refresh token. Empty on a bad client id.
QByteArray revokeBody(const QString &clientId, const QString &refreshToken);

struct TokenResponse {
    bool ok = false;
    QString accessToken;
    QString refreshToken;
    QString idToken;
    QString tokenType;
    QString scope;
    QString clientId; ///< present only if the server names it
    QString error;
    QString errorDescription;
    qint64 expiresIn = 0;
    QDateTime expiresAt;
    QDateTime earliestRefreshAt;
};
TokenResponse parseTokenResponse(int httpStatus, const QByteArray &body, const QDateTime &now);

enum class RefreshFailure { None, Transient, ReauthRequired, ConfigBug };
/// \a httpStatus 0 means a transport error (no HTTP answer). Only the documented refresh
/// codes give ReauthRequired, only invalid_client gives ConfigBug; every other failure is
/// Transient (the session is kept and the refresh is tried again on the next request).
RefreshFailure classifyRefreshError(int httpStatus, const QString &oauthError);

bool scopeGrantsPlan(const QString &scope);

/**
 * When the access token must be refreshed: 60 s before it expires. If
 * earliest_refresh_at lies after that point, expiry wins - a token about to expire
 * is refreshed anyway. In every other case the due time is already later than
 * earliest_refresh_at, so a proactive refresh never precedes it. An invalid
 * \a expiresAt gives an invalid result, meaning "due now".
 */
QDateTime refreshDueAt(const QDateTime &expiresAt, const QDateTime &earliestRefreshAt);

/// \a url with every credential-like query value removed (for diagnostics only).
QString redactedUrl(const QUrl &url);

} // namespace ChatGptOAuth

#endif // CHATGPTOAUTH_H
