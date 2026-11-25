/*
 * test_chatgpt_oauth
 *
 * The pure parts of the "Sign in with ChatGPT" OAuth flow (src/ai/ChatGptOAuth):
 *   - base64url and the RFC 7636 appendix B PKCE vector;
 *   - the authorize URL for a first sign-in (dynamic client, host id, agent name)
 *     and a re-sign-in with the issued client id, consent, the 127.0.0.1 redirect,
 *     resource and scopes;
 *   - callback parsing (percent-encoding, duplicates) and judging (path, state,
 *     access_denied, provider error, code, client id);
 *   - the token, refresh and revocation form bodies (the dynamic client id never
 *     reaches the token endpoint, the refresh carries the resource and no scope);
 *   - token responses, refresh error classes, the refresh due time, the plan scope
 *     and URL redaction.
 * Pure Qt Core, no network.
 */

#include <QtTest/QtTest>

#include <QUrlQuery>

#include "../src/ai/ChatGptOAuth.h"

using namespace ChatGptOAuth;

namespace {

QMap<QString, QString> formFields(const QByteArray &body)
{
    QMap<QString, QString> out;
    for (const QByteArray &pair : body.split('&')) {
        const int eq = pair.indexOf('=');
        out.insert(QUrl::fromPercentEncoding(pair.left(eq)), QUrl::fromPercentEncoding(pair.mid(eq + 1)));
    }
    return out;
}

QString queryValue(const QUrl &url, const QString &key)
{
    return QUrlQuery(url).queryItemValue(key, QUrl::FullyDecoded);
}

AuthorizeParams baseParams()
{
    AuthorizeParams p;
    p.redirectUri = QStringLiteral("http://127.0.0.1:53682/auth/callback");
    p.state = QStringLiteral("st-123");
    p.nonce = QStringLiteral("no-456");
    p.codeChallenge = QStringLiteral("E9Melhoa2OwvFrEMTJguCHaoeK1t8URWbuGJSstw-cM");
    p.hostId = QStringLiteral("urn:uuid:3f1c2a9e-1111-4222-8333-444455556666");
    return p;
}

Callback goodCallback()
{
    return parseCallbackTarget("/auth/callback?code=abc&state=st-123&client_id=oaiapp_xyz");
}

} // namespace

class TestChatGptOAuth : public QObject {
    Q_OBJECT

private slots:
    void base64UrlHasNoPadding()
    {
        QCOMPARE(base64Url(QByteArray("\xfb\xff", 2)), QByteArray("-_8"));
        QCOMPARE(base64Url(QByteArray("f")), QByteArray("Zg"));
    }

    void pkceRfc7636AppendixB()
    {
        const Pkce p = pkceFromVerifier("dBjftJeZ4CVP-mB92K27uhbUJU1p1r_wW1gFWFOEjXk");
        QCOMPARE(p.challenge, QByteArray("E9Melhoa2OwvFrEMTJguCHaoeK1t8URWbuGJSstw-cM"));
    }

    void generatedPkceIsFreshAndWellFormed()
    {
        const Pkce a = generatePkce();
        const Pkce b = generatePkce();
        QCOMPARE(a.verifier.size(), 43);
        QVERIFY(a.verifier != b.verifier);
        QCOMPARE(pkceFromVerifier(a.verifier).challenge, a.challenge);
        static const QRegularExpression urlSafe(QStringLiteral("^[A-Za-z0-9_-]+$"));
        QVERIFY(urlSafe.match(QString::fromLatin1(a.verifier)).hasMatch());
        QVERIFY(randomUrlToken(32) != randomUrlToken(32));
    }

    void constantTimeEqualsBasics()
    {
        QVERIFY(constantTimeEquals("abc", "abc"));
        QVERIFY(!constantTimeEquals("abc", "abd"));
        QVERIFY(!constantTimeEquals("abc", "abcd"));
    }

    void authorizeUrlFirstSignIn()
    {
        const QUrl url = authorizeUrl(baseParams());
        QCOMPARE(url.scheme(), QStringLiteral("https"));
        QCOMPARE(url.host(), QStringLiteral("auth.openai.com"));
        QCOMPARE(url.path(), QStringLiteral("/api/accounts/authorize"));
        QCOMPARE(queryValue(url, QStringLiteral("response_type")), QStringLiteral("code"));
        QCOMPARE(queryValue(url, QStringLiteral("client_id")), QStringLiteral("dynamic_agent_client"));
        QCOMPARE(queryValue(url, QStringLiteral("redirect_uri")), QStringLiteral("http://127.0.0.1:53682/auth/callback"));
        QCOMPARE(queryValue(url, QStringLiteral("scope")),
                 QStringLiteral("openid profile email offline_access resource.invoke chatgpt.tokens.use.direct"));
        QCOMPARE(queryValue(url, QStringLiteral("state")), QStringLiteral("st-123"));
        QCOMPARE(queryValue(url, QStringLiteral("nonce")), QStringLiteral("no-456"));
        QCOMPARE(queryValue(url, QStringLiteral("code_challenge")),
                 QStringLiteral("E9Melhoa2OwvFrEMTJguCHaoeK1t8URWbuGJSstw-cM"));
        QCOMPARE(queryValue(url, QStringLiteral("code_challenge_method")), QStringLiteral("S256"));
        QCOMPARE(queryValue(url, QStringLiteral("resource")), QStringLiteral("https://api.openai.com/v1"));
        QCOMPARE(queryValue(url, QStringLiteral("agent_name_hint")), QStringLiteral("MidiEditor AI"));
        QCOMPARE(queryValue(url, QStringLiteral("ext_agent_host_id")),
                 QStringLiteral("urn:uuid:3f1c2a9e-1111-4222-8333-444455556666"));
        QVERIFY(!QUrlQuery(url).hasQueryItem(QStringLiteral("prompt")));
        // Spaces travel percent-encoded, never as '+'.
        QVERIFY(!url.toEncoded().contains('+'));
        QVERIFY(url.toEncoded().contains("MidiEditor%20AI"));
    }

    void authorizeUrlReSignInWithIssuedClient()
    {
        AuthorizeParams p = baseParams();
        p.dynamicClient = false;
        p.clientId = QStringLiteral("oaiapp_xyz");
        p.promptConsent = true;
        const QUrl url = authorizeUrl(p);
        QCOMPARE(queryValue(url, QStringLiteral("client_id")), QStringLiteral("oaiapp_xyz"));
        QCOMPARE(queryValue(url, QStringLiteral("prompt")), QStringLiteral("consent"));
        QVERIFY(!QUrlQuery(url).hasQueryItem(QStringLiteral("agent_name_hint")));
        QVERIFY(!QUrlQuery(url).hasQueryItem(QStringLiteral("ext_agent_host_id")));
        QCOMPARE(queryValue(url, QStringLiteral("resource")), QStringLiteral("https://api.openai.com/v1"));
    }

    void authorizeUrlEncodesReservedCharacters()
    {
        AuthorizeParams p = baseParams();
        p.state = QStringLiteral("a&b=c+d");
        const QUrl url = authorizeUrl(p);
        QCOMPARE(queryValue(url, QStringLiteral("state")), QStringLiteral("a&b=c+d"));
    }

    void parseCallbackPercentEncoding()
    {
        const Callback cb =
            parseCallbackTarget("/auth/callback?code=a%2Fb%2Bc&state=s%3D1&client_id=oaiapp_1&error_description=x+y");
        QCOMPARE(cb.path, QStringLiteral("/auth/callback"));
        QCOMPARE(cb.code, QStringLiteral("a/b+c"));
        QCOMPARE(cb.state, QStringLiteral("s=1"));
        QCOMPARE(cb.clientId, QStringLiteral("oaiapp_1"));
        QCOMPARE(cb.errorDescription, QStringLiteral("x y"));
        QVERIFY(!cb.duplicateParameter);
    }

    void parseCallbackPathNotDecoded()
    {
        QCOMPARE(parseCallbackTarget("/auth%2Fcallback?code=a&state=b").path, QStringLiteral("/auth%2Fcallback"));
        QCOMPARE(parseCallbackTarget("/auth/callback").path, QStringLiteral("/auth/callback"));
    }

    void parseCallbackDuplicates()
    {
        QVERIFY(parseCallbackTarget("/auth/callback?state=a&state=b&code=c").duplicateParameter);
        QCOMPARE(judge(parseCallbackTarget("/auth/callback?state=st-123&state=st-123&code=c&client_id=oaiapp_1"),
                       QStringLiteral("st-123"), dynamicClientId(), true),
                 Verdict::Malformed);
    }

    void judgeAccept()
    {
        QCOMPARE(judge(goodCallback(), QStringLiteral("st-123"), dynamicClientId(), true), Verdict::Accept);
        // Re-sign-in with the saved id: the same id in the callback, or none at all.
        QCOMPARE(judge(goodCallback(), QStringLiteral("st-123"), QStringLiteral("oaiapp_xyz"), false), Verdict::Accept);
        QCOMPARE(judge(parseCallbackTarget("/auth/callback?code=abc&state=st-123"), QStringLiteral("st-123"),
                       QStringLiteral("oaiapp_xyz"), false),
                 Verdict::Accept);
    }

    void judgeRejections()
    {
        QCOMPARE(judge(parseCallbackTarget("/favicon.ico"), QStringLiteral("st-123"), dynamicClientId(), true),
                 Verdict::WrongPath);
        QCOMPARE(judge(goodCallback(), QStringLiteral("other"), dynamicClientId(), true), Verdict::StateMismatch);
        QCOMPARE(judge(goodCallback(), QString(), dynamicClientId(), true), Verdict::StateMismatch);
        QCOMPARE(judge(parseCallbackTarget("/auth/callback?code=abc&client_id=oaiapp_1"), QStringLiteral("st-123"),
                       dynamicClientId(), true),
                 Verdict::StateMismatch);
        QCOMPARE(judge(parseCallbackTarget("/auth/callback?error=access_denied&state=st-123"), QStringLiteral("st-123"),
                       dynamicClientId(), true),
                 Verdict::AccessDenied);
        // A forged access_denied with a wrong state is a state mismatch, not a cancel.
        QCOMPARE(judge(parseCallbackTarget("/auth/callback?error=access_denied&state=nope"), QStringLiteral("st-123"),
                       dynamicClientId(), true),
                 Verdict::StateMismatch);
        QCOMPARE(judge(parseCallbackTarget("/auth/callback?error=server_error&state=st-123"), QStringLiteral("st-123"),
                       dynamicClientId(), true),
                 Verdict::ProviderError);
        QCOMPARE(judge(parseCallbackTarget("/auth/callback?state=st-123&client_id=oaiapp_1"), QStringLiteral("st-123"),
                       dynamicClientId(), true),
                 Verdict::MissingCode);
        QCOMPARE(judge(parseCallbackTarget("/auth/callback?code=abc&state=st-123"), QStringLiteral("st-123"),
                       dynamicClientId(), true),
                 Verdict::MissingClientId);
        QCOMPARE(judge(parseCallbackTarget("/auth/callback?code=abc&state=st-123&client_id=dynamic_agent_client"),
                       QStringLiteral("st-123"), dynamicClientId(), true),
                 Verdict::MissingClientId);
        QCOMPARE(judge(parseCallbackTarget("/auth/callback?code=abc&state=st-123&client_id=oaiapp_other"),
                       QStringLiteral("st-123"), QStringLiteral("oaiapp_xyz"), false),
                 Verdict::ClientIdMismatch);
    }

    void tokenExchangeBodyFields()
    {
        const auto f = formFields(tokenExchangeBody(QStringLiteral("co de"), QStringLiteral("http://127.0.0.1:5/auth/callback"),
                                                    QStringLiteral("oaiapp_xyz"), "verif"));
        QCOMPARE(f.value(QStringLiteral("grant_type")), QStringLiteral("authorization_code"));
        QCOMPARE(f.value(QStringLiteral("code")), QStringLiteral("co de"));
        QCOMPARE(f.value(QStringLiteral("redirect_uri")), QStringLiteral("http://127.0.0.1:5/auth/callback"));
        QCOMPARE(f.value(QStringLiteral("client_id")), QStringLiteral("oaiapp_xyz"));
        QCOMPARE(f.value(QStringLiteral("code_verifier")), QStringLiteral("verif"));
        QCOMPARE(f.value(QStringLiteral("resource")), QStringLiteral("https://api.openai.com/v1"));
    }

    void dynamicClientNeverAtTokenEndpoint()
    {
        QVERIFY(tokenExchangeBody(QStringLiteral("c"), QStringLiteral("r"), dynamicClientId(), "v").isEmpty());
        QVERIFY(tokenExchangeBody(QStringLiteral("c"), QStringLiteral("r"), QString(), "v").isEmpty());
        QVERIFY(refreshBody(dynamicClientId(), QStringLiteral("rt")).isEmpty());
        QVERIFY(revokeBody(dynamicClientId(), QStringLiteral("rt")).isEmpty());
        QVERIFY(!refreshBody(QStringLiteral("oaiapp_1"), QStringLiteral("rt")).contains("dynamic_agent_client"));
    }

    void refreshBodyHasResourceAndNoScope()
    {
        const QByteArray body = refreshBody(QStringLiteral("oaiapp_1"), QStringLiteral("r+t/1="));
        const auto f = formFields(body);
        QCOMPARE(f.value(QStringLiteral("grant_type")), QStringLiteral("refresh_token"));
        QCOMPARE(f.value(QStringLiteral("client_id")), QStringLiteral("oaiapp_1"));
        QCOMPARE(f.value(QStringLiteral("refresh_token")), QStringLiteral("r+t/1="));
        QCOMPARE(f.value(QStringLiteral("resource")), QStringLiteral("https://api.openai.com/v1"));
        QVERIFY(!f.contains(QStringLiteral("scope")));
        QVERIFY(!body.contains('+')); // a literal '+' would read as a space
    }

    void revokeBodyFields()
    {
        const auto f = formFields(revokeBody(QStringLiteral("oaiapp_1"), QStringLiteral("rt")));
        QCOMPARE(f.value(QStringLiteral("token")), QStringLiteral("rt"));
        QCOMPARE(f.value(QStringLiteral("token_type_hint")), QStringLiteral("refresh_token"));
        QCOMPARE(f.value(QStringLiteral("client_id")), QStringLiteral("oaiapp_1"));
        QCOMPARE(f.size(), 3);
    }

    void parseTokenResponseSuccess()
    {
        const QDateTime now = QDateTime::fromSecsSinceEpoch(1800000000, Qt::UTC);
        const TokenResponse r = parseTokenResponse(
            200,
            "{\"access_token\":\"at\",\"refresh_token\":\"rt\",\"id_token\":\"it\",\"token_type\":\"Bearer\","
            "\"expires_in\":3600,\"scope\":\"openid chatgpt.tokens.use.direct\",\"earliest_refresh_at\":1800001800}",
            now);
        QVERIFY(r.ok);
        QCOMPARE(r.accessToken, QStringLiteral("at"));
        QCOMPARE(r.refreshToken, QStringLiteral("rt"));
        QCOMPARE(r.idToken, QStringLiteral("it"));
        QCOMPARE(r.expiresIn, qint64(3600));
        QCOMPARE(r.expiresAt, now.addSecs(3600));
        QCOMPARE(r.earliestRefreshAt, QDateTime::fromSecsSinceEpoch(1800001800, Qt::UTC));
        QVERIFY(scopeGrantsPlan(r.scope));
    }

    void parseTokenResponseEarliestRefreshFormats()
    {
        const QDateTime now = QDateTime::fromSecsSinceEpoch(1800000000, Qt::UTC);
        auto earliest = [&now](const QByteArray &v) {
            return parseTokenResponse(200, "{\"access_token\":\"a\",\"earliest_refresh_at\":" + v + "}", now)
                .earliestRefreshAt;
        };
        QCOMPARE(earliest("1800000600000"), QDateTime::fromSecsSinceEpoch(1800000600, Qt::UTC)); // ms
        QCOMPARE(earliest("600"), now.addSecs(600));                                              // relative
        QCOMPARE(earliest("\"2027-01-15T08:00:00Z\""), QDateTime(QDate(2027, 1, 15), QTime(8, 0), Qt::UTC));
        QVERIFY(!earliest("null").isValid());
    }

    void parseTokenResponseErrors()
    {
        const QDateTime now = QDateTime::currentDateTimeUtc();
        TokenResponse r = parseTokenResponse(400, "{\"error\":\"invalid_grant\",\"error_description\":\"x\"}", now);
        QVERIFY(!r.ok);
        QCOMPARE(r.error, QStringLiteral("invalid_grant"));
        r = parseTokenResponse(401, "{\"error\":{\"code\":\"refresh_token_reused\",\"message\":\"m\"}}", now);
        QCOMPARE(r.error, QStringLiteral("refresh_token_reused"));
        r = parseTokenResponse(200, "{}", now);
        QVERIFY(!r.ok);
        r = parseTokenResponse(200, "{\"access_token\":\"a\",\"token_type\":\"mac\"}", now);
        QVERIFY(!r.ok);
        r = parseTokenResponse(502, "<html>", now);
        QVERIFY(!r.ok);
        QVERIFY(r.error.isEmpty());
    }

    void classifyRefreshErrorTable()
    {
        for (const char *code : {"invalid_grant", "invalid_refresh_token", "token_expired", "refresh_token_expired",
                                 "refresh_token_invalidated", "refresh_token_reused"})
            QCOMPARE(classifyRefreshError(400, QString::fromLatin1(code)), RefreshFailure::ReauthRequired);
        QCOMPARE(classifyRefreshError(401, QStringLiteral("invalid_client")), RefreshFailure::ConfigBug);
        QCOMPARE(classifyRefreshError(0, QString()), RefreshFailure::Transient);
        QCOMPARE(classifyRefreshError(503, QString()), RefreshFailure::Transient);
        QCOMPARE(classifyRefreshError(429, QString()), RefreshFailure::Transient);
        QCOMPARE(classifyRefreshError(200, QString()), RefreshFailure::None);
        // Nothing but a documented code ends the session: an empty or undocumented error,
        // a redirect, a body that is not JSON (no code parsed) or a 2xx without a usable
        // token keep the refresh token for a later retry.
        QCOMPARE(classifyRefreshError(401, QString()), RefreshFailure::Transient);
        QCOMPARE(classifyRefreshError(400, QString()), RefreshFailure::Transient);
        QCOMPARE(classifyRefreshError(302, QString()), RefreshFailure::Transient);
        QCOMPARE(classifyRefreshError(403, QStringLiteral("access_denied")), RefreshFailure::Transient);
        QCOMPARE(classifyRefreshError(400, QStringLiteral("invalid_request")), RefreshFailure::Transient);
        QCOMPARE(classifyRefreshError(400, QStringLiteral("unauthorized_client")), RefreshFailure::Transient);
        QCOMPARE(classifyRefreshError(200, QStringLiteral("invalid_token_response")), RefreshFailure::Transient);
        // A documented code wins whatever the status line says.
        QCOMPARE(classifyRefreshError(500, QStringLiteral("invalid_grant")), RefreshFailure::ReauthRequired);
        QCOMPARE(classifyRefreshError(400, QStringLiteral("invalid_client")), RefreshFailure::ConfigBug);
    }

    void refreshErrorFromNonJsonBodyIsTransient()
    {
        // A captive portal or proxy answering the token endpoint with HTML.
        const TokenResponse t = parseTokenResponse(502, QByteArrayLiteral("<html>Bad gateway</html>"),
                                                   QDateTime::currentDateTimeUtc());
        QVERIFY(!t.ok);
        QCOMPARE(classifyRefreshError(502, t.error), RefreshFailure::Transient);
        const TokenResponse t2 = parseTokenResponse(400, QByteArrayLiteral("not json"),
                                                    QDateTime::currentDateTimeUtc());
        QVERIFY(!t2.ok);
        QCOMPARE(classifyRefreshError(400, t2.error), RefreshFailure::Transient);
    }

    void refreshDueAtRules()
    {
        const QDateTime exp = QDateTime::fromSecsSinceEpoch(1800003600, Qt::UTC);
        QCOMPARE(refreshDueAt(exp, QDateTime()), exp.addSecs(-60));
        // earliest_refresh_at well before expiry: refreshed at the normal due time (after it).
        QCOMPARE(refreshDueAt(exp, exp.addSecs(-1800)), exp.addSecs(-60));
        // earliest_refresh_at after the due time: expiry wins.
        QCOMPARE(refreshDueAt(exp, exp.addSecs(600)), exp.addSecs(-60));
        QVERIFY(!refreshDueAt(QDateTime(), exp).isValid());
    }

    void scopeGrantsPlanExactToken()
    {
        QVERIFY(scopeGrantsPlan(QStringLiteral("openid  chatgpt.tokens.use.direct offline_access")));
        QVERIFY(!scopeGrantsPlan(QStringLiteral("openid profile email")));
        QVERIFY(!scopeGrantsPlan(QStringLiteral("chatgpt.tokens.use.directx")));
        QVERIFY(!scopeGrantsPlan(QString()));
    }

    void redactedUrlDropsSecrets()
    {
        AuthorizeParams p = baseParams();
        const QString red = redactedUrl(authorizeUrl(p));
        QVERIFY(!red.contains(QStringLiteral("st-123")));
        QVERIFY(!red.contains(QStringLiteral("no-456")));
        QVERIFY(!red.contains(QStringLiteral("E9Melhoa")));
        QVERIFY(!red.contains(QStringLiteral("dynamic_agent_client")));
        QVERIFY(!red.contains(QStringLiteral("urn:uuid")));
        QVERIFY(red.contains(QStringLiteral("auth.openai.com")));
        QVERIFY(red.contains(QStringLiteral("response_type=code")));
        const QString red2 = redactedUrl(QUrl(QStringLiteral("https://x.test/cb?code=SECRET&id_token_hint=JWT&ok=1")));
        QVERIFY(!red2.contains(QStringLiteral("SECRET")));
        QVERIFY(!red2.contains(QStringLiteral("JWT")));
        QVERIFY(red2.contains(QStringLiteral("ok=1")));
    }
};

QTEST_GUILESS_MAIN(TestChatGptOAuth)
#include "test_chatgpt_oauth.moc"
