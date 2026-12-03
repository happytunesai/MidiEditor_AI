#ifndef CHATGPTAUTH_H
#define CHATGPTAUTH_H

#include "ChatGptCredentials.h"
#include "ChatGptOAuth.h"
#include "ChatGptUsageCounter.h"
#include "JwtVerify.h"

#include <QDateTime>
#include <QList>
#include <QNetworkReply>
#include <QObject>
#include <QPointer>
#include <QString>
#include <QUrl>

#include <functional>

class QNetworkAccessManager;
class ChatGptLoopbackServer;

/**
 * \class ChatGptAuth
 * \brief The signed-in ChatGPT account ("ChatGPT plan") - one per process.
 *
 * Runs the OAuth sign-in (discovery, PKCE, loopback redirect, code exchange, ID-token
 * verification against OpenAI's JWKS), keeps the tokens, refreshes the access token
 * (serialized: every client in the process waits on the same refresh, and the rotated
 * refresh token is stored before anyone uses the new access token), revokes the session
 * on sign-out and counts this app's own plan usage.
 *
 * AiClient reaches it only through ChatGpt::CredentialProvider. Lives on the GUI thread;
 * every method must be called there except requestAccessToken(), which re-dispatches.
 *
 * Nothing secret is ever logged: log lines name events and OAuth error codes only.
 */
class ChatGptAuth : public QObject, public ChatGpt::CredentialProvider {
    Q_OBJECT
public:
    enum class State { SignedOut, SigningIn, SignedIn, ReauthRequired, NotEligible };
    Q_ENUM(State)

    struct Account {
        QString accountHash; ///< local key only (SHA-256 of the subject), never shown
        QString name;
        QString email;       ///< only when the ID token says it is verified
        bool emailVerified = false;
        bool planScope = false;
    };

    /// Created on first use; call it first on the GUI thread after QApplication exists.
    static ChatGptAuth *instance();
    /// Deletes the instance (shutdown, while QApplication still lives). Safe if never created.
    static void destroyInstance();
    /// False where an ID token cannot be verified (no RS256 verifier on this system).
    static bool platformSupported();
    /// False where the session is kept in memory only (sign in again after a restart).
    static bool keepsSignInAcrossRestarts();

    State state() const { return _state; }
    Account account() const { return _account; }
    /// Opaque installation id (urn:uuid v4), created before the first sign-in.
    QString hostId();

    /**
     * Starts a sign-in in the browser. \a forceConsent asks for the permissions again
     * (to grant plan access); \a anotherAccount registers a new client so a different
     * ChatGPT account can be chosen. A sign-in already running is restarted.
     */
    void signIn(bool forceConsent = false, bool anotherAccount = false);
    void cancelSignIn();
    /// Opens the pending sign-in page again (the user closed the tab).
    void reopenSignInPage();
    /// aboutToSignOut -> local wipe -> stateChanged(SignedOut) -> revoke (3 tries) -> signedOut.
    void signOut();

    /// Refreshes the plan's model list into ModelListCache scope "chatgpt".
    void refreshModels();

    ChatGptUsageCounter::Totals usageToday() const;
    ChatGptUsageCounter::Totals usageThisWeek() const;

    // ---- ChatGpt::CredentialProvider ----
    bool isSignedIn() const override;
    bool hasPlanScope() const override;
    bool planPaused() const override { return _planPaused; }
    void setPlanPaused(bool paused) override;
    void requestAccessToken(QObject *context, std::function<void(const ChatGpt::TokenResult &)> done) override;
    void reportUnauthorized(const QString &rejectedAccessToken) override;
    void recordUsage(qint64 inputTokens, qint64 outputTokens) override;
    void reportPlanEvent(ChatGpt::PlanEvent event, const QString &detail) override;
    QStringList secretsForRedaction() const override;

    /// User-facing texts shared with the UI.
    static UiText reauthText();       ///< kind PlanError
    static UiText signInNeededText(); ///< kind PlanError

signals:
    void stateChanged(ChatGptAuth::State state);
    void signedIn(const ChatGptAuth::Account &account, bool accountChanged);
    void signInFailed(const QString &userMessage);
    void aboutToSignOut();
    void signedOut(bool revokeConfirmed);
    void usageChanged();
    void planEvent(ChatGpt::PlanEvent event, const QString &detail);
    /// Something the user should know that is not a failure (e.g. the sign-in could not be saved).
    void warning(const QString &userMessage);
    void modelsRefreshed(bool ok, const QString &error);

private:
    explicit ChatGptAuth(QObject *parent = nullptr);
    ~ChatGptAuth() override;

    struct Discovery {
        bool ok = false;
        QString issuer;
        QUrl jwksUri;
        QUrl revocationEndpoint;
    };
    struct Waiter {
        QPointer<QObject> context;
        std::function<void(const ChatGpt::TokenResult &)> done;
    };
    struct PendingSignIn {
        quint64 generation = 0;
        bool dynamic = true;
        bool anotherAccount = false;
        bool forceConsent = false;
        QString pendingClientId;
        QString state;
        QString nonce;
        QByteArray verifier;
        QString redirectUri;
        QUrl authorizeUrl;
        bool jwksRefetched = false;
    };
    using HttpDone = std::function<void(int status, const QByteArray &body, QNetworkReply::NetworkError err)>;

    void setState(State s);
    void loadPersisted();
    bool persist();
    void clearTokens(bool wipeStore);
    bool accessTokenFresh() const;
    void deliver(QObject *context, const std::function<void(const ChatGpt::TokenResult &)> &done,
                 const ChatGpt::TokenResult &result);
    void resolveWaiters(const ChatGpt::TokenResult &result);
    void startRefresh();
    void onRefreshFinished(int status, const QByteArray &body, QNetworkReply::NetworkError err);

    void fetchDiscovery(std::function<void(bool ok)> then);
    void fetchJwks(std::function<void(bool ok)> then);
    void continueSignIn(quint64 generation);
    void onCallback(quint64 generation, const ChatGptOAuth::Callback &cb);
    void onExchangeFinished(quint64 generation, const QString &issuedClientId, int status, const QByteArray &body,
                            QNetworkReply::NetworkError err);
    void finishSignIn(quint64 generation, const QString &issuedClientId, ChatGptOAuth::TokenResponse tok);
    void failSignIn(quint64 generation, const QString &userMessage);
    void endPendingSignIn();
    void revokeOld(const QString &clientId, QString refreshToken);
    void revokeAttempt(const QString &clientId, QString refreshToken, int attempt,
                       std::function<void(bool confirmed)> done);

    QNetworkReply *httpGet(const QUrl &url, const QByteArray &bearer, HttpDone done);
    QNetworkReply *httpPostForm(const QUrl &url, const QByteArray &body, HttpDone done);
    QNetworkReply *track(QNetworkReply *reply, HttpDone done);

    static bool trustedOpenAiHttpsUrl(const QUrl &url);
    static QString accessDeniedText();

    static ChatGptAuth *s_instance;

    QNetworkAccessManager *_nam = nullptr;
    State _state = State::SignedOut;
    State _stateBeforeSignIn = State::SignedOut;
    Account _account;

    // Session (memory). The access token is never persisted.
    QString _accessToken;
    QString _refreshToken;
    QString _idToken;
    QString _scope;
    QString _clientId; ///< the issued client id of the signed-in account
    QString _sub;
    QDateTime _expiresAt;
    QDateTime _earliestRefreshAt;
    bool _planPaused = false;
    bool _persistWarned = false;

    QNetworkReply *_refreshReply = nullptr;
    QList<Waiter> _waiters;

    Discovery _discovery;
    QDateTime _discoveryFetchedAt;
    QList<JwtVerify::Jwk> _jwks;
    QDateTime _jwksFetchedAt;
    /// Discovery and key set are fetched again after this long: a key OpenAI withdrew
    /// must not stay trusted for the life of the process.
    static constexpr qint64 kKeyCacheTtlSecs = 24 * 60 * 60;

    quint64 _signInGeneration = 0;
    PendingSignIn _pending;
    ChatGptLoopbackServer *_loopback = nullptr;
    QNetworkReply *_signInReply = nullptr;

    QString _hostId;
};

#endif // CHATGPTAUTH_H
