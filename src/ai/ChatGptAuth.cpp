#include "ChatGptAuth.h"

#include "../AppPaths.h"
#include "ChatGptLoopbackServer.h"
#include "ModelListCache.h"
#include "ModelListFetcher.h"
#include "SecureTokenStore.h"

#include <QDate>
#include <QDesktopServices>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QSettings>
#include <QThread>
#include <QTimer>
#include <QUuid>
#include <QtDebug>

namespace {

const char *const kLogTag = "[CHATGPT-AUTH]";

QString keyHostId() { return QStringLiteral("AI/chatgpt/host_id"); }
QString keyClientId() { return QStringLiteral("AI/chatgpt/client_id"); }
QString keyLastAccount() { return QStringLiteral("AI/chatgpt/last_account_hash"); }
QString modelScope() { return QStringLiteral("chatgpt"); }

constexpr int kHttpTimeoutMs = 30 * 1000;
constexpr int kRevokeAttempts = 3;

/// OAuth error codes are short identifiers; anything else is cut down before it is logged.
QString safeCode(const QString &code)
{
    QString out;
    for (const QChar c : code) {
        if (out.size() >= 64)
            break;
        if (c.isLetterOrNumber() || c == QLatin1Char('_') || c == QLatin1Char('-') || c == QLatin1Char('.'))
            out += c;
    }
    return out.isEmpty() ? QStringLiteral("-") : out;
}

void logEvent(const QString &text)
{
    // Events and error codes only - never URLs with parameters, bodies or tokens.
    qInfo().noquote() << kLogTag << text;
}

bool jsonTrue(const QJsonValue &v)
{
    if (v.isBool())
        return v.toBool();
    if (v.isString())
        return v.toString().compare(QLatin1String("true"), Qt::CaseInsensitive) == 0;
    return false;
}

UiText networkFailureText()
{
    return UiText::translate("ChatGptAuth",
                             "Couldn't reach the ChatGPT sign-in service (network error). Please try again.")
        .withKind(UiErrorKind::Network);
}

} // namespace

ChatGptAuth *ChatGptAuth::s_instance = nullptr;

ChatGptAuth *ChatGptAuth::instance()
{
    if (!s_instance)
        s_instance = new ChatGptAuth(nullptr);
    return s_instance;
}

void ChatGptAuth::destroyInstance()
{
    if (!s_instance)
        return;
    if (ChatGpt::credentials() == s_instance)
        ChatGpt::setCredentials(nullptr);
    delete s_instance;
    s_instance = nullptr;
}

bool ChatGptAuth::platformSupported()
{
    return JwtVerify::rsaAvailable();
}

bool ChatGptAuth::keepsSignInAcrossRestarts()
{
    return SecureTokenStore::persistentAvailable();
}

UiText ChatGptAuth::reauthText()
{
    return UiText::translate("ChatGptAuth",
                             "ChatGPT plan - your sign-in has expired. Sign in again in Settings > MidiPilot AI.")
        .withKind(UiErrorKind::PlanError);
}

UiText ChatGptAuth::signInNeededText()
{
    return UiText::translate("ChatGptAuth",
                             "ChatGPT plan - not signed in. Sign in with ChatGPT in Settings > MidiPilot AI.")
        .withKind(UiErrorKind::PlanError);
}

QString ChatGptAuth::accessDeniedText()
{
    return tr("Sign-in was cancelled.");
}

ChatGptAuth::ChatGptAuth(QObject *parent) : QObject(parent)
{
    _nam = new QNetworkAccessManager(this);
    loadPersisted();
    if (!_account.accountHash.isEmpty()) {
        auto s = AppPaths::settings();
        ChatGptUsageCounter(s.get(), _account.accountHash).prune(QDate::currentDate());
    }
}

ChatGptAuth::~ChatGptAuth()
{
    // Replies are children of the manager; drop their callbacks before anything is torn down.
    if (_refreshReply) {
        _refreshReply->disconnect(this);
        _refreshReply->abort();
        _refreshReply = nullptr;
    }
    if (_signInReply) {
        _signInReply->disconnect(this);
        _signInReply->abort();
        _signInReply = nullptr;
    }
    if (_loopback) {
        _loopback->disconnect(this);
        _loopback->stop();
    }
    _waiters.clear();
    SecureTokenStore::secureZero(_pending.verifier);
    SecureTokenStore::secureZero(_accessToken);
    SecureTokenStore::secureZero(_refreshToken);
    SecureTokenStore::secureZero(_idToken);
}

// ---- State and storage ------------------------------------------------------------

QString ChatGptAuth::hostId()
{
    if (!_hostId.isEmpty())
        return _hostId;
    auto s = AppPaths::settings();
    QString id = s->value(keyHostId()).toString();
    if (!id.startsWith(QLatin1String("urn:uuid:"))) {
        // Random (v4) and opaque: never derived from the account, the machine or the user.
        id = QStringLiteral("urn:uuid:") + QUuid::createUuid().toString(QUuid::WithoutBraces);
        s->setValue(keyHostId(), id);
    }
    _hostId = id;
    return _hostId;
}

void ChatGptAuth::setState(State s)
{
    if (_state == s)
        return;
    _state = s;
    emit stateChanged(_state);
}

void ChatGptAuth::loadPersisted()
{
    if (!platformSupported() || !SecureTokenStore::persistentAvailable())
        return;
    {
        // Only an existing host id can open a stored session; a fresh one is not created at
        // start-up for users who never sign in.
        auto s = AppPaths::settings();
        if (!s->value(keyHostId()).toString().startsWith(QLatin1String("urn:uuid:")))
            return;
    }
    QString err;
    QByteArray plain = SecureTokenStore::load(hostId().toUtf8(), &err);
    if (plain.isEmpty()) {
        if (!err.isEmpty())
            logEvent(QStringLiteral("stored session not usable; signed out"));
        return;
    }
    const QJsonObject o = QJsonDocument::fromJson(plain).object();
    SecureTokenStore::secureZero(plain);

    const QString refresh = o.value(QStringLiteral("refresh_token")).toString();
    const QString client = o.value(QStringLiteral("client_id")).toString();
    const QString sub = o.value(QStringLiteral("sub")).toString();
    if (refresh.isEmpty() || client.isEmpty() || client == ChatGptOAuth::dynamicClientId() || sub.isEmpty())
        return;
    _refreshToken = refresh;
    _clientId = client;
    _sub = sub;
    _idToken = o.value(QStringLiteral("id_token")).toString();
    _scope = o.value(QStringLiteral("scope")).toString();
    _account.accountHash = ChatGptUsageCounter::accountHashFor(sub);
    _account.name = o.value(QStringLiteral("name")).toString();
    _account.emailVerified = o.value(QStringLiteral("email_verified")).toBool();
    _account.email = _account.emailVerified ? o.value(QStringLiteral("email")).toString() : QString();
    _account.planScope = ChatGptOAuth::scopeGrantsPlan(_scope);
    _state = State::SignedIn; // no signal: nobody is connected during construction
    logEvent(QStringLiteral("stored session loaded plan_scope=%1").arg(_account.planScope ? "yes" : "no"));
}

bool ChatGptAuth::persist()
{
    if (!SecureTokenStore::persistentAvailable())
        return false; // memory-only system: expected, nothing to warn about
    QJsonObject o;
    o.insert(QStringLiteral("refresh_token"), _refreshToken);
    o.insert(QStringLiteral("id_token"), _idToken);
    o.insert(QStringLiteral("client_id"), _clientId);
    o.insert(QStringLiteral("scope"), _scope);
    o.insert(QStringLiteral("sub"), _sub);
    o.insert(QStringLiteral("name"), _account.name);
    o.insert(QStringLiteral("email"), _account.email);
    o.insert(QStringLiteral("email_verified"), _account.emailVerified);
    QByteArray plain = QJsonDocument(o).toJson(QJsonDocument::Compact);
    QString err;
    const bool ok = SecureTokenStore::save(plain, hostId().toUtf8(), &err);
    SecureTokenStore::secureZero(plain);
    if (!ok) {
        logEvent(QStringLiteral("saving the session failed"));
        if (!_persistWarned) {
            _persistWarned = true;
            emit warning(tr("Couldn't save your ChatGPT sign-in on this computer. You may need to sign in "
                            "again after restarting MidiEditor AI."));
        }
    }
    return ok;
}

void ChatGptAuth::clearTokens(bool wipeStore)
{
    SecureTokenStore::secureZero(_accessToken);
    SecureTokenStore::secureZero(_refreshToken);
    SecureTokenStore::secureZero(_idToken);
    _expiresAt = QDateTime();
    _earliestRefreshAt = QDateTime();
    _scope.clear();
    _account.planScope = false;
    if (wipeStore && !SecureTokenStore::wipe())
        logEvent(QStringLiteral("deleting the stored session failed"));
}

bool ChatGptAuth::isSignedIn() const
{
    return !_refreshToken.isEmpty();
}

bool ChatGptAuth::hasPlanScope() const
{
    return isSignedIn() && ChatGptOAuth::scopeGrantsPlan(_scope);
}

bool ChatGptAuth::accessTokenFresh() const
{
    if (_accessToken.isEmpty())
        return false;
    const QDateTime due = ChatGptOAuth::refreshDueAt(_expiresAt, _earliestRefreshAt);
    return due.isValid() && QDateTime::currentDateTimeUtc() < due;
}

// ---- Access tokens ----------------------------------------------------------------

void ChatGptAuth::deliver(QObject *context, const std::function<void(const ChatGpt::TokenResult &)> &done,
                          const ChatGpt::TokenResult &result)
{
    if (!context || !done)
        return;
    // Always queued: callers may hold locks or be mid-way through their own state change.
    // The context-bound invocation is dropped if the context is destroyed first.
    QMetaObject::invokeMethod(context, [done, result]() { done(result); }, Qt::QueuedConnection);
}

void ChatGptAuth::resolveWaiters(const ChatGpt::TokenResult &result)
{
    const QList<Waiter> waiters = _waiters;
    _waiters.clear();
    for (const Waiter &w : waiters) {
        if (w.context)
            deliver(w.context.data(), w.done, result);
    }
}

void ChatGptAuth::requestAccessToken(QObject *context, std::function<void(const ChatGpt::TokenResult &)> done)
{
    if (!context || !done)
        return;
    if (QThread::currentThread() != thread()) {
        QPointer<QObject> ctx(context);
        QMetaObject::invokeMethod(
            this, [this, ctx, done]() {
                if (ctx)
                    requestAccessToken(ctx.data(), done);
            },
            Qt::QueuedConnection);
        return;
    }

    if (!isSignedIn()) {
        ChatGpt::TokenResult r;
        r.reauthRequired = true;
        r.error = _state == State::ReauthRequired ? reauthText() : signInNeededText();
        deliver(context, done, r);
        return;
    }
    if (accessTokenFresh()) {
        ChatGpt::TokenResult r;
        r.accessToken = _accessToken;
        deliver(context, done, r);
        return;
    }
    _waiters.append(Waiter{QPointer<QObject>(context), std::move(done)});
    if (!_refreshReply)
        startRefresh();
}

void ChatGptAuth::startRefresh()
{
    const QByteArray body = ChatGptOAuth::refreshBody(_clientId, _refreshToken);
    if (body.isEmpty()) {
        onRefreshFinished(400, QByteArrayLiteral("{\"error\":\"invalid_client\"}"), QNetworkReply::NoError);
        return;
    }
    logEvent(QStringLiteral("refresh started"));
    _refreshReply = httpPostForm(QUrl(ChatGptOAuth::tokenEndpoint()), body,
                                 [this](int status, const QByteArray &b, QNetworkReply::NetworkError err) {
                                     _refreshReply = nullptr;
                                     onRefreshFinished(status, b, err);
                                 });
}

void ChatGptAuth::onRefreshFinished(int status, const QByteArray &body, QNetworkReply::NetworkError err)
{
    const QDateTime now = QDateTime::currentDateTimeUtc();
    ChatGptOAuth::TokenResponse tok = ChatGptOAuth::parseTokenResponse(status, body, now);
    if (tok.ok) {
        SecureTokenStore::secureZero(_accessToken);
        _accessToken = tok.accessToken;
        if (!tok.refreshToken.isEmpty()) {
            // Rotation: the old refresh token is dead from here on and is never sent again.
            SecureTokenStore::secureZero(_refreshToken);
            _refreshToken = tok.refreshToken;
        }
        if (!tok.scope.isEmpty() && tok.scope != _scope) {
            _scope = tok.scope;
            const bool plan = ChatGptOAuth::scopeGrantsPlan(_scope);
            if (plan != _account.planScope) {
                _account.planScope = plan;
                emit stateChanged(_state);
            }
        }
        // FACTS: access tokens last one hour; without expires_in assume a little less.
        _expiresAt = tok.expiresAt.isValid() ? tok.expiresAt : now.addSecs(50 * 60);
        _earliestRefreshAt = tok.earliestRefreshAt;
        // Stored BEFORE anyone uses the new access token: a crash now must not leave the
        // rotated-away refresh token on disk.
        persist();
        logEvent(QStringLiteral("refresh ok"));
        ChatGpt::TokenResult r;
        r.accessToken = _accessToken;
        resolveWaiters(r);
        SecureTokenStore::secureZero(tok.accessToken);
        SecureTokenStore::secureZero(tok.refreshToken);
        return;
    }

    const int effectiveStatus = (status <= 0 && err != QNetworkReply::NoError) ? 0 : status;
    const ChatGptOAuth::RefreshFailure f = ChatGptOAuth::classifyRefreshError(effectiveStatus, tok.error);
    logEvent(QStringLiteral("refresh failed http=%1 error=%2").arg(effectiveStatus).arg(safeCode(tok.error)));
    if (f == ChatGptOAuth::RefreshFailure::Transient) {
        // The session stays: the refresh token is kept and the next request tries again.
        ChatGpt::TokenResult r;
        r.error = effectiveStatus == 0
            ? networkFailureText()
            : UiText::translate("ChatGptAuth",
                                "The ChatGPT sign-in service couldn't renew your session right now (HTTP %1). "
                                "Your sign-in is kept; please try again in a moment.")
                  .arg(effectiveStatus)
                  .withKind(UiErrorKind::HttpStatus, effectiveStatus);
        resolveWaiters(r);
        return;
    }
    if (f == ChatGptOAuth::RefreshFailure::ConfigBug)
        logEvent(QStringLiteral("refresh rejected as a client configuration error - treated as sign-in required"));
    clearTokens(true);
    setState(State::ReauthRequired);
    ChatGpt::TokenResult r;
    r.reauthRequired = true;
    r.error = reauthText();
    resolveWaiters(r);
    emit planEvent(ChatGpt::PlanEvent::ReauthRequired, QString());
}

void ChatGptAuth::reportUnauthorized(const QString &rejectedAccessToken)
{
    if (rejectedAccessToken.isEmpty() || rejectedAccessToken != _accessToken)
        return; // already replaced: parallel 401s trigger one refresh only
    SecureTokenStore::secureZero(_accessToken);
    _expiresAt = QDateTime();
    logEvent(QStringLiteral("access token rejected - refreshing on next use"));
}

void ChatGptAuth::setPlanPaused(bool paused)
{
    if (_planPaused == paused)
        return;
    _planPaused = paused;
    emit planEvent(paused ? ChatGpt::PlanEvent::LimitReached : ChatGpt::PlanEvent::Resumed, QString());
}

void ChatGptAuth::reportPlanEvent(ChatGpt::PlanEvent event, const QString &detail)
{
    switch (event) {
    case ChatGpt::PlanEvent::LimitReached:
        _planPaused = true;
        break;
    case ChatGpt::PlanEvent::Resumed:
        _planPaused = false;
        break;
    case ChatGpt::PlanEvent::NotEligible:
        if (isSignedIn())
            setState(State::NotEligible);
        break;
    case ChatGpt::PlanEvent::ReauthRequired:
        if (_refreshReply) {
            _refreshReply->disconnect(this);
            _refreshReply->abort();
            _refreshReply->deleteLater();
            _refreshReply = nullptr;
        }
        clearTokens(true);
        setState(State::ReauthRequired);
        {
            ChatGpt::TokenResult r;
            r.reauthRequired = true;
            r.error = reauthText();
            resolveWaiters(r);
        }
        break;
    case ChatGpt::PlanEvent::Unavailable:
    case ChatGpt::PlanEvent::Unsupported:
        break;
    }
    emit planEvent(event, detail);
}

void ChatGptAuth::recordUsage(qint64 inputTokens, qint64 outputTokens)
{
    // A completed response proves the account can use its plan again.
    if (_state == State::NotEligible && isSignedIn())
        setState(State::SignedIn);
    if (_account.accountHash.isEmpty())
        return;
    auto s = AppPaths::settings();
    ChatGptUsageCounter(s.get(), _account.accountHash).record(QDate::currentDate(), inputTokens, outputTokens);
    emit usageChanged();
}

QStringList ChatGptAuth::secretsForRedaction() const
{
    QStringList out;
    for (const QString &s : {_accessToken, _refreshToken, _idToken}) {
        if (!s.isEmpty())
            out.append(s);
    }
    return out;
}

ChatGptUsageCounter::Totals ChatGptAuth::usageToday() const
{
    auto s = AppPaths::settings();
    return ChatGptUsageCounter(s.get(), _account.accountHash).day(QDate::currentDate());
}

ChatGptUsageCounter::Totals ChatGptAuth::usageThisWeek() const
{
    auto s = AppPaths::settings();
    return ChatGptUsageCounter(s.get(), _account.accountHash).week(QDate::currentDate());
}

// ---- HTTP helpers -------------------------------------------------------------------

QNetworkReply *ChatGptAuth::track(QNetworkReply *reply, HttpDone done)
{
    connect(reply, &QNetworkReply::finished, this, [reply, done]() {
        const int status = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        const QNetworkReply::NetworkError err = reply->error();
        const QByteArray body = reply->readAll();
        reply->deleteLater();
        done(status, body, err);
    });
    return reply;
}

QNetworkReply *ChatGptAuth::httpGet(const QUrl &url, const QByteArray &bearer, HttpDone done)
{
    QNetworkRequest req(url);
    req.setTransferTimeout(kHttpTimeoutMs);
    req.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::ManualRedirectPolicy);
    req.setRawHeader("Accept", "application/json");
    if (!bearer.isEmpty())
        req.setRawHeader("Authorization", "Bearer " + bearer);
    return track(_nam->get(req), std::move(done));
}

QNetworkReply *ChatGptAuth::httpPostForm(const QUrl &url, const QByteArray &body, HttpDone done)
{
    QNetworkRequest req(url);
    req.setTransferTimeout(kHttpTimeoutMs);
    // Never follow a redirect with a token in the body.
    req.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::ManualRedirectPolicy);
    req.setHeader(QNetworkRequest::ContentTypeHeader, QStringLiteral("application/x-www-form-urlencoded"));
    req.setRawHeader("Accept", "application/json");
    return track(_nam->post(req, body), std::move(done));
}

bool ChatGptAuth::trustedOpenAiHttpsUrl(const QUrl &url)
{
    if (!url.isValid() || url.scheme() != QLatin1String("https") || !url.userInfo().isEmpty())
        return false;
    if (url.port() != -1 && url.port() != 443)
        return false;
    const QString host = url.host().toLower();
    return host == QLatin1String("openai.com") || host.endsWith(QLatin1String(".openai.com"));
}

void ChatGptAuth::fetchDiscovery(std::function<void(bool ok)> then)
{
    httpGet(QUrl(ChatGptOAuth::discoveryUrl()), QByteArray(),
            [this, then](int status, const QByteArray &body, QNetworkReply::NetworkError) {
                Discovery d;
                const QJsonObject o = QJsonDocument::fromJson(body).object();
                d.issuer = o.value(QStringLiteral("issuer")).toString();
                d.jwksUri = QUrl(o.value(QStringLiteral("jwks_uri")).toString());
                d.revocationEndpoint = QUrl(o.value(QStringLiteral("revocation_endpoint")).toString());
                d.ok = status == 200 && d.issuer == ChatGptOAuth::expectedIssuer() && trustedOpenAiHttpsUrl(d.jwksUri);
                if (!trustedOpenAiHttpsUrl(d.revocationEndpoint))
                    d.revocationEndpoint = QUrl();
                if (d.ok) {
                    _discovery = d;
                    _discoveryFetchedAt = QDateTime::currentDateTimeUtc();
                }
                logEvent(QStringLiteral("discovery http=%1 ok=%2").arg(status).arg(d.ok ? "yes" : "no"));
                then(d.ok);
            });
}

void ChatGptAuth::fetchJwks(std::function<void(bool ok)> then)
{
    if (!_discovery.ok) {
        then(false);
        return;
    }
    httpGet(_discovery.jwksUri, QByteArray(),
            [this, then](int status, const QByteArray &body, QNetworkReply::NetworkError) {
                const QList<JwtVerify::Jwk> keys = status == 200 ? JwtVerify::parseJwks(body) : QList<JwtVerify::Jwk>();
                if (!keys.isEmpty()) {
                    _jwks = keys;
                    _jwksFetchedAt = QDateTime::currentDateTimeUtc();
                }
                logEvent(QStringLiteral("jwks http=%1 keys=%2").arg(status).arg(keys.size()));
                then(!keys.isEmpty());
            });
}

// ---- Sign-in ------------------------------------------------------------------------

void ChatGptAuth::signIn(bool forceConsent, bool anotherAccount)
{
    if (!platformSupported()) {
        emit signInFailed(tr("Sign in with ChatGPT is not available on this system."));
        return;
    }
    if (_state == State::SigningIn)
        endPendingSignIn(); // restart; keep the state to return to
    else
        _stateBeforeSignIn = _state;

    hostId(); // must exist before the first authorize request
    const quint64 gen = ++_signInGeneration;
    _pending = PendingSignIn();
    _pending.generation = gen;
    _pending.forceConsent = forceConsent;
    _pending.anotherAccount = anotherAccount;

    QString saved;
    {
        auto s = AppPaths::settings();
        saved = s->value(keyClientId()).toString();
    }
    _pending.dynamic = anotherAccount || saved.isEmpty() || saved == ChatGptOAuth::dynamicClientId();
    _pending.pendingClientId = _pending.dynamic ? ChatGptOAuth::dynamicClientId() : saved;

    setState(State::SigningIn);
    logEvent(QStringLiteral("sign-in started dynamic=%1 consent=%2")
                 .arg(_pending.dynamic ? "yes" : "no")
                 .arg(forceConsent ? "yes" : "no"));

    const bool discoveryFresh = _discovery.ok && _discoveryFetchedAt.isValid()
                                && _discoveryFetchedAt.secsTo(QDateTime::currentDateTimeUtc()) < kKeyCacheTtlSecs;
    if (discoveryFresh) {
        continueSignIn(gen);
        return;
    }
    fetchDiscovery([this, gen](bool ok) {
        if (gen != _signInGeneration)
            return;
        if (!ok) {
            failSignIn(gen, tr("Couldn't reach the ChatGPT sign-in service. Check your connection and try again."));
            return;
        }
        continueSignIn(gen);
    });
}

void ChatGptAuth::continueSignIn(quint64 gen)
{
    if (gen != _signInGeneration)
        return;
    const ChatGptOAuth::Pkce pkce = ChatGptOAuth::generatePkce();
    _pending.verifier = pkce.verifier;
    _pending.state = QString::fromLatin1(ChatGptOAuth::randomUrlToken(32));
    _pending.nonce = QString::fromLatin1(ChatGptOAuth::randomUrlToken(32));

    // The listener runs BEFORE the browser opens, so the redirect can never miss it.
    _loopback = new ChatGptLoopbackServer(this);
    connect(_loopback, &ChatGptLoopbackServer::callbackAccepted, this,
            [this, gen](const ChatGptOAuth::Callback &cb) { onCallback(gen, cb); });
    connect(_loopback, &ChatGptLoopbackServer::accessDenied, this,
            [this, gen]() { failSignIn(gen, accessDeniedText()); });
    connect(_loopback, &ChatGptLoopbackServer::timedOut, this,
            [this, gen]() { failSignIn(gen, tr("Sign-in timed out. Please try again.")); });
    connect(_loopback, &ChatGptLoopbackServer::failed, this,
            [this, gen](const QString &msg) { failSignIn(gen, msg); });
    if (!_loopback->start(_pending.state))
        return; // failed() already ended the attempt

    _pending.redirectUri = _loopback->redirectUri();
    ChatGptOAuth::AuthorizeParams p;
    p.dynamicClient = _pending.dynamic;
    p.clientId = _pending.pendingClientId;
    p.redirectUri = _pending.redirectUri;
    p.state = _pending.state;
    p.nonce = _pending.nonce;
    p.codeChallenge = QString::fromLatin1(pkce.challenge);
    p.hostId = hostId();
    p.agentNameHint = ChatGptOAuth::agentName();
    p.promptConsent = _pending.forceConsent;
    _pending.authorizeUrl = ChatGptOAuth::authorizeUrl(p);

    if (!QDesktopServices::openUrl(_pending.authorizeUrl)) {
        failSignIn(gen, tr("Couldn't open your web browser for the sign-in."));
        return;
    }
    logEvent(QStringLiteral("browser opened, waiting for the redirect on 127.0.0.1"));
}

void ChatGptAuth::reopenSignInPage()
{
    if (_state == State::SigningIn && _pending.authorizeUrl.isValid() && _loopback && _loopback->isListening())
        QDesktopServices::openUrl(_pending.authorizeUrl);
}

void ChatGptAuth::onCallback(quint64 gen, const ChatGptOAuth::Callback &cb)
{
    if (gen != _signInGeneration)
        return;
    const ChatGptOAuth::Verdict v =
        ChatGptOAuth::judge(cb, _pending.state, _pending.pendingClientId, _pending.dynamic);
    if (_loopback) {
        _loopback->disconnect(this);
        _loopback->deleteLater(); // it has already answered and closed its listener
        _loopback = nullptr;
    }
    logEvent(QStringLiteral("callback verdict=%1").arg(static_cast<int>(v)));

    switch (v) {
    case ChatGptOAuth::Verdict::Accept:
        break;
    case ChatGptOAuth::Verdict::AccessDenied:
        failSignIn(gen, accessDeniedText());
        return;
    case ChatGptOAuth::Verdict::ProviderError:
        logEvent(QStringLiteral("authorization error=%1").arg(safeCode(cb.error)));
        failSignIn(gen, tr("Sign-in did not complete (%1). Please try again.").arg(safeCode(cb.error)));
        return;
    default:
        failSignIn(gen, tr("Sign-in could not be completed safely. Please try again."));
        return;
    }

    const QString issued = _pending.dynamic ? cb.clientId : _pending.pendingClientId;
    const QByteArray body =
        ChatGptOAuth::tokenExchangeBody(cb.code, _pending.redirectUri, issued, _pending.verifier);
    SecureTokenStore::secureZero(_pending.verifier); // one use only
    if (body.isEmpty()) {
        failSignIn(gen, tr("Sign-in could not be completed safely. Please try again."));
        return;
    }
    _signInReply = httpPostForm(QUrl(ChatGptOAuth::tokenEndpoint()), body,
                                [this, gen, issued](int status, const QByteArray &b, QNetworkReply::NetworkError err) {
                                    if (gen != _signInGeneration)
                                        return;
                                    _signInReply = nullptr;
                                    onExchangeFinished(gen, issued, status, b, err);
                                });
}

void ChatGptAuth::onExchangeFinished(quint64 gen, const QString &issuedClientId, int status, const QByteArray &body,
                                     QNetworkReply::NetworkError err)
{
    ChatGptOAuth::TokenResponse tok =
        ChatGptOAuth::parseTokenResponse(status, body, QDateTime::currentDateTimeUtc());
    if (!tok.ok) {
        logEvent(QStringLiteral("exchange failed http=%1 error=%2").arg(status).arg(safeCode(tok.error)));
        if (status <= 0 && err != QNetworkReply::NoError)
            failSignIn(gen, networkFailureText().display());
        else
            failSignIn(gen, tr("Sign-in could not be completed. Please try again."));
        return; // the code is discarded with the attempt (invalid_grant: just start again)
    }
    if (!tok.clientId.isEmpty() && tok.clientId != issuedClientId) {
        logEvent(QStringLiteral("exchange rejected: client id differs from the callback"));
        failSignIn(gen, tr("Sign-in could not be completed safely. Please try again."));
        return;
    }
    if (tok.refreshToken.isEmpty() || tok.idToken.isEmpty()) {
        logEvent(QStringLiteral("exchange incomplete refresh=%1 id=%2")
                     .arg(tok.refreshToken.isEmpty() ? "no" : "yes")
                     .arg(tok.idToken.isEmpty() ? "no" : "yes"));
        failSignIn(gen, tr("Sign-in did not return a lasting session. Please try again."));
        return;
    }
    finishSignIn(gen, issuedClientId, tok);
}

void ChatGptAuth::finishSignIn(quint64 gen, const QString &issuedClientId, ChatGptOAuth::TokenResponse tok)
{
    if (gen != _signInGeneration)
        return;
    const JwtVerify::Jwt jwt = JwtVerify::parse(tok.idToken.toLatin1());
    if (!jwt.ok) {
        failSignIn(gen, tr("Sign-in could not be verified. Please try again."));
        return;
    }
    // A key set older than the cache lifetime is dropped, so the check below asks for a
    // fresh one (the unknown-kid path) instead of trusting possibly withdrawn keys.
    if (!_jwks.isEmpty()
        && (!_jwksFetchedAt.isValid()
            || _jwksFetchedAt.secsTo(QDateTime::currentDateTimeUtc()) >= kKeyCacheTtlSecs)) {
        _jwks.clear();
        _jwksFetchedAt = QDateTime();
    }
    const JwtVerify::KeyResult kr = JwtVerify::verifySignature(jwt, _jwks);
    if (kr == JwtVerify::KeyResult::UnknownKid && !_pending.jwksRefetched) {
        // First use or a key rotation: fetch the key set once, then judge again.
        _pending.jwksRefetched = true;
        fetchJwks([this, gen, issuedClientId, tok](bool ok) {
            if (gen != _signInGeneration)
                return;
            if (!ok) {
                failSignIn(gen, networkFailureText().display());
                return;
            }
            finishSignIn(gen, issuedClientId, tok);
        });
        return;
    }
    if (kr != JwtVerify::KeyResult::Ok) {
        logEvent(QStringLiteral("id token signature rejected result=%1").arg(static_cast<int>(kr)));
        failSignIn(gen, tr("Sign-in could not be verified. Please try again."));
        return;
    }
    JwtVerify::Expect ex;
    ex.issuer = _discovery.issuer;
    ex.audience = issuedClientId;
    ex.nonce = _pending.nonce;
    ex.now = QDateTime::currentDateTimeUtc();
    const JwtVerify::ClaimError ce = JwtVerify::checkClaims(jwt.header, jwt.payload, ex);
    if (ce != JwtVerify::ClaimError::None) {
        logEvent(QStringLiteral("id token claims rejected check=%1").arg(static_cast<int>(ce)));
        failSignIn(gen, tr("Sign-in could not be verified. Please try again."));
        return;
    }

    // ---- Verified: adopt the new session ----
    const QString sub = jwt.payload.value(QStringLiteral("sub")).toString();
    const QString newHash = ChatGptUsageCounter::accountHashFor(sub);
    QString lastHash;
    {
        auto s = AppPaths::settings();
        lastHash = s->value(keyLastAccount()).toString();
        s->setValue(keyClientId(), issuedClientId);
        s->setValue(keyLastAccount(), newHash);
    }
    const bool accountChanged = lastHash != newHash;

    // A previous session of a DIFFERENT account is revoked; one of the same account is
    // left to expire, so revoking it can never touch the grant just issued.
    const QString oldSub = _sub;
    const QString oldClient = _clientId;
    QString oldRefresh = _refreshToken;
    const bool revokePrevious = !oldRefresh.isEmpty() && !oldSub.isEmpty() && oldSub != sub;

    if (_refreshReply) {
        _refreshReply->disconnect(this);
        _refreshReply->abort();
        _refreshReply->deleteLater();
        _refreshReply = nullptr;
    }
    clearTokens(false);
    _accessToken = tok.accessToken;
    _refreshToken = tok.refreshToken;
    _idToken = tok.idToken;
    _scope = tok.scope;
    _clientId = issuedClientId;
    _sub = sub;
    const QDateTime now = QDateTime::currentDateTimeUtc();
    _expiresAt = tok.expiresAt.isValid() ? tok.expiresAt : now.addSecs(50 * 60);
    _earliestRefreshAt = tok.earliestRefreshAt;

    Account a;
    a.accountHash = newHash;
    a.name = jwt.payload.value(QStringLiteral("name")).toString();
    a.emailVerified = jsonTrue(jwt.payload.value(QStringLiteral("email_verified")));
    a.email = a.emailVerified ? jwt.payload.value(QStringLiteral("email")).toString() : QString();
    a.planScope = ChatGptOAuth::scopeGrantsPlan(_scope);
    _account = a;
    SecureTokenStore::secureZero(tok.accessToken);
    SecureTokenStore::secureZero(tok.refreshToken);

    persist();
    if (accountChanged) {
        ModelListCache::forget(modelScope());
        _planPaused = false;
    }
    endPendingSignIn();
    setState(State::SignedIn);
    logEvent(QStringLiteral("sign-in ok plan_scope=%1 account_changed=%2")
                 .arg(a.planScope ? "yes" : "no")
                 .arg(accountChanged ? "yes" : "no"));

    // Waiters queued during the sign-in get the new account's token.
    ChatGpt::TokenResult r;
    r.accessToken = _accessToken;
    resolveWaiters(r);

    emit signedIn(_account, accountChanged);
    if (revokePrevious)
        revokeOld(oldClient, oldRefresh);
    SecureTokenStore::secureZero(oldRefresh);
    {
        auto s = AppPaths::settings();
        ChatGptUsageCounter(s.get(), newHash).prune(QDate::currentDate());
    }
    if (a.planScope)
        refreshModels();
}

void ChatGptAuth::failSignIn(quint64 gen, const QString &userMessage)
{
    if (gen != _signInGeneration || _state != State::SigningIn)
        return;
    endPendingSignIn();
    setState(isSignedIn() ? (_stateBeforeSignIn == State::NotEligible ? State::NotEligible : State::SignedIn)
                          : (_stateBeforeSignIn == State::ReauthRequired ? State::ReauthRequired
                                                                         : State::SignedOut));
    logEvent(QStringLiteral("sign-in ended without a session"));
    emit signInFailed(userMessage);
}

void ChatGptAuth::endPendingSignIn()
{
    ++_signInGeneration; // late replies and loopback signals of this attempt are ignored
    if (_loopback) {
        _loopback->disconnect(this);
        _loopback->stop();
        _loopback->deleteLater();
        _loopback = nullptr;
    }
    if (_signInReply) {
        _signInReply->disconnect(this);
        _signInReply->abort();
        _signInReply->deleteLater();
        _signInReply = nullptr;
    }
    SecureTokenStore::secureZero(_pending.verifier);
    _pending = PendingSignIn();
}

void ChatGptAuth::cancelSignIn()
{
    if (_state != State::SigningIn)
        return;
    endPendingSignIn();
    setState(isSignedIn() ? (_stateBeforeSignIn == State::NotEligible ? State::NotEligible : State::SignedIn)
                          : (_stateBeforeSignIn == State::ReauthRequired ? State::ReauthRequired
                                                                         : State::SignedOut));
    logEvent(QStringLiteral("sign-in cancelled"));
}

// ---- Sign-out -----------------------------------------------------------------------

void ChatGptAuth::signOut()
{
    emit aboutToSignOut(); // MidiPilot aborts a running plan request here

    if (_state == State::SigningIn)
        endPendingSignIn();
    if (_refreshReply) {
        _refreshReply->disconnect(this);
        _refreshReply->abort();
        _refreshReply->deleteLater();
        _refreshReply = nullptr;
    }

    QString refresh = _refreshToken;
    const QString client = _clientId;

    // Wiped locally first: if the app quits during the revoke, nothing usable is left behind.
    // The host id and the issued client id (settings) are kept, as the protocol asks.
    clearTokens(true);
    _sub.clear();
    _clientId.clear();
    _account = Account();
    _planPaused = false;
    ChatGpt::TokenResult r;
    r.reauthRequired = true;
    r.error = signInNeededText();
    resolveWaiters(r);
    setState(State::SignedOut);
    // Every client stops its plan request now (Song Builder, the Settings probe - the
    // panel already did on aboutToSignOut). After the local wipe, so a client that
    // reacts by sending again finds no session; before the revoke goes out.
    ChatGpt::notifySignedOut();
    logEvent(QStringLiteral("signed out locally"));

    if (refresh.isEmpty() || client.isEmpty()) {
        emit signedOut(true);
        return;
    }
    auto revoke = [this, client, refresh]() {
        revokeAttempt(client, refresh, 1, [this](bool confirmed) { emit signedOut(confirmed); });
    };
    if (_discovery.ok && _discovery.revocationEndpoint.isValid()) {
        revoke();
    } else {
        fetchDiscovery([this, revoke](bool ok) {
            if (!ok || !_discovery.revocationEndpoint.isValid()) {
                logEvent(QStringLiteral("revoke skipped: no revocation endpoint"));
                emit signedOut(false);
                return;
            }
            revoke();
        });
    }
    SecureTokenStore::secureZero(refresh);
}

void ChatGptAuth::revokeOld(const QString &clientId, QString refreshToken)
{
    if (!_discovery.ok || !_discovery.revocationEndpoint.isValid())
        return;
    revokeAttempt(clientId, refreshToken, 1, [](bool) {});
    SecureTokenStore::secureZero(refreshToken);
}

void ChatGptAuth::revokeAttempt(const QString &clientId, QString refreshToken, int attempt,
                                std::function<void(bool confirmed)> done)
{
    const QByteArray body = ChatGptOAuth::revokeBody(clientId, refreshToken);
    if (body.isEmpty() || !_discovery.revocationEndpoint.isValid()) {
        done(false);
        return;
    }
    httpPostForm(_discovery.revocationEndpoint, body,
                 [this, clientId, refreshToken, attempt, done](int status, const QByteArray &,
                                                               QNetworkReply::NetworkError) mutable {
                     logEvent(QStringLiteral("revoke http=%1 attempt=%2").arg(status).arg(attempt));
                     if (status == 200) {
                         SecureTokenStore::secureZero(refreshToken);
                         done(true);
                         return;
                     }
                     const bool retriable = status <= 0 || status == 429 || status >= 500;
                     if (retriable && attempt < kRevokeAttempts) {
                         QTimer::singleShot(1000 * attempt, this, [this, clientId, refreshToken, attempt, done]() {
                             revokeAttempt(clientId, refreshToken, attempt + 1, done);
                         });
                         return;
                     }
                     SecureTokenStore::secureZero(refreshToken);
                     done(false);
                 });
}

// ---- Models -------------------------------------------------------------------------

void ChatGptAuth::refreshModels()
{
    if (!hasPlanScope()) {
        emit modelsRefreshed(false, signInNeededText().display());
        return;
    }
    requestAccessToken(this, [this](const ChatGpt::TokenResult &r) {
        if (r.accessToken.isEmpty()) {
            emit modelsRefreshed(false, r.error.display());
            return;
        }
        auto *fetcher = new ModelListFetcher(this); // deletes itself after either signal
        connect(fetcher, &ModelListFetcher::finished, this, [this](const QString &scope, const QJsonArray &models) {
            ModelListCache::store(scope.isEmpty() ? modelScope() : scope, models);
            logEvent(QStringLiteral("models refreshed count=%1").arg(models.size()));
            emit modelsRefreshed(true, QString());
        });
        connect(fetcher, &ModelListFetcher::failed, this, [this](const QString &, const QString &error) {
            logEvent(QStringLiteral("models refresh failed"));
            emit modelsRefreshed(false, error);
        });
        fetcher->fetch(modelScope(), r.accessToken, ChatGpt::apiBaseUrl(), modelScope());
    });
}
