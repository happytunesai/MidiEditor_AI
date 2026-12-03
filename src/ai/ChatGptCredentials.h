#ifndef CHATGPTCREDENTIALS_H
#define CHATGPTCREDENTIALS_H

#include <QObject>
#include <QString>
#include <QStringList>

#include "../UiText.h"

#include <functional>
#include <map>
#include <vector>

/**
 * \file ChatGptCredentials.h
 * \brief The contract between the AI client and the ChatGPT sign-in ("ChatGPT plan").
 *
 * AiClient talks to the signed-in account only through this interface, so it never
 * links against the OAuth, crypto or token-storage code (several test targets build
 * AiClient.cpp on its own). The implementation is ChatGptAuth, registered once at
 * start-up with setCredentials().
 */
namespace ChatGpt {

/// What happened to the plan, as told by the API (see ChatGptResponses::classify).
enum class PlanEvent { LimitReached, Unavailable, NotEligible, Unsupported, ReauthRequired, Resumed };

/// Result of requestAccessToken(): a usable access token, or why there is none.
struct TokenResult {
    QString accessToken;
    /// Why there is no token, with its kind (Network, HttpStatus, PlanError);
    /// empty when accessToken is set. A sentence for the chat, never a key.
    UiText error;
    bool reauthRequired = false;
};

class CredentialProvider {
public:
    virtual ~CredentialProvider() = default;

    /// A refresh token is held (the account is signed in).
    virtual bool isSignedIn() const = 0;
    /// The granted scope contains chatgpt.tokens.use.direct (plan usage allowed).
    virtual bool hasPlanScope() const = 0;
    /// Set after the usage limit was reached, until the user resumes.
    virtual bool planPaused() const = 0;
    virtual void setPlanPaused(bool paused) = 0;

    /**
     * Delivers a valid access token, refreshing it first when it is due. Refreshes are
     * serialized process-wide. \a done is ALWAYS delivered queued (never inside this
     * call) on \a context's thread, and dropped if \a context is destroyed first.
     */
    virtual void requestAccessToken(QObject *context, std::function<void(const TokenResult &)> done) = 0;
    /// The API answered 401 for \a rejectedAccessToken: invalidate it, but only if it is still the current one.
    virtual void reportUnauthorized(const QString &rejectedAccessToken) = 0;
    /// Usage of one finished response (local counters of this app, not plan limits).
    virtual void recordUsage(qint64 inputTokens, qint64 outputTokens) = 0;
    virtual void reportPlanEvent(PlanEvent event, const QString &detail) = 0;
    /// The current access and refresh tokens, for log/error redaction. Never shown.
    virtual QStringList secretsForRedaction() const = 0;
};

inline CredentialProvider *&slot() {
    static CredentialProvider *p = nullptr;
    return p;
}
inline CredentialProvider *credentials() { return slot(); }
inline void setCredentials(CredentialProvider *p) { slot() = p; }

// ---- Sign-out notice ----------------------------------------------------------------
//
// Signing out must stop every plan request in flight, not only the panel's: Song
// Builder and the Settings probe run their own clients. Each client registers a
// listener here; the provider calls notifySignedOut() once the session is gone. A plain
// callback list keeps AiClient independent of the provider class. GUI thread only.

using SignOutListener = std::function<void()>;

inline std::map<quint64, SignOutListener> &signOutListeners() {
    static std::map<quint64, SignOutListener> listeners;
    return listeners;
}
/// Registers \a listener; returns the id for removeSignOutListener().
inline quint64 addSignOutListener(SignOutListener listener) {
    static quint64 nextId = 0;
    const quint64 id = ++nextId;
    signOutListeners().emplace(id, std::move(listener));
    return id;
}
inline void removeSignOutListener(quint64 id) { signOutListeners().erase(id); }
/// Calls every listener. A listener may add or remove listeners (also others) meanwhile:
/// each id is looked up again right before its call, so a removed one is skipped.
inline void notifySignedOut() {
    std::vector<quint64> ids;
    for (const auto &entry : signOutListeners())
        ids.push_back(entry.first);
    for (const quint64 id : ids) {
        const auto it = signOutListeners().find(id);
        if (it == signOutListeners().end())
            continue;
        const SignOutListener listener = it->second; // a copy: the call may erase the entry
        if (listener)
            listener();
    }
}

/// Plan requests always go to OpenAI's own API - never to a configurable base URL.
inline QString apiBaseUrl() { return QStringLiteral("https://api.openai.com/v1"); }
/// Where the user sees and manages their plan usage (no usage API exists for apps).
inline QString manageUsageUrl() { return QStringLiteral("https://chatgpt.com/settings/usage"); }

} // namespace ChatGpt

#endif // CHATGPTCREDENTIALS_H
