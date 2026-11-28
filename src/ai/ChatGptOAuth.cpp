#include "ChatGptOAuth.h"

#include <QCryptographicHash>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonValue>
#include <QRandomGenerator>
#include <QRegularExpression>
#include <QStringList>
#include <QUrlQuery>

#include <cmath>

namespace ChatGptOAuth {

namespace {

QByteArray pct(const QString &s)
{
    // Unreserved characters only stay literal, so '+', '&', '=' and spaces can never
    // be misread by the server's form or query parser.
    return QUrl::toPercentEncoding(s);
}

QString decodeComponent(QByteArray raw)
{
    raw.replace('+', ' ');
    return QUrl::fromPercentEncoding(raw);
}

QDateTime parseInstant(const QJsonValue &v, const QDateTime &now)
{
    auto fromNumber = [&now](double d) -> QDateTime {
        if (!std::isfinite(d) || d <= 0)
            return QDateTime();
        if (d > 1e12) // milliseconds since the epoch
            return QDateTime::fromMSecsSinceEpoch(static_cast<qint64>(d), Qt::UTC);
        if (d > 1e9) // seconds since the epoch
            return QDateTime::fromSecsSinceEpoch(static_cast<qint64>(d), Qt::UTC);
        // A small number reads as "seconds from now", like expires_in.
        return now.addSecs(static_cast<qint64>(d));
    };
    if (v.isDouble())
        return fromNumber(v.toDouble());
    if (v.isString()) {
        const QString s = v.toString().trimmed();
        bool isNum = false;
        const double d = s.toDouble(&isNum);
        if (isNum)
            return fromNumber(d);
        QDateTime dt = QDateTime::fromString(s, Qt::ISODateWithMs);
        if (!dt.isValid())
            dt = QDateTime::fromString(s, Qt::ISODate);
        return dt;
    }
    return QDateTime();
}

bool usableClientId(const QString &clientId)
{
    return !clientId.isEmpty() && clientId != dynamicClientId();
}

} // namespace

QByteArray base64Url(const QByteArray &data)
{
    return data.toBase64(QByteArray::Base64UrlEncoding | QByteArray::OmitTrailingEquals);
}

QByteArray randomUrlToken(int bytes)
{
    if (bytes <= 0)
        bytes = 32;
    QByteArray buf(bytes, Qt::Uninitialized);
    QRandomGenerator *rng = QRandomGenerator::system();
    for (int i = 0; i < bytes; ++i)
        buf[i] = static_cast<char>(rng->generate() & 0xFF);
    const QByteArray out = base64Url(buf);
    buf.fill('\0');
    return out;
}

bool constantTimeEquals(const QByteArray &a, const QByteArray &b)
{
    if (a.size() != b.size())
        return false;
    unsigned char diff = 0;
    for (qsizetype i = 0; i < a.size(); ++i)
        diff |= static_cast<unsigned char>(a.at(i) ^ b.at(i));
    return diff == 0;
}

Pkce pkceFromVerifier(const QByteArray &verifier)
{
    Pkce p;
    p.verifier = verifier;
    p.challenge = base64Url(QCryptographicHash::hash(verifier, QCryptographicHash::Sha256));
    return p;
}

Pkce generatePkce()
{
    return pkceFromVerifier(randomUrlToken(32));
}

QUrl authorizeUrl(const AuthorizeParams &p)
{
    QList<QPair<QString, QString>> q;
    q.append({QStringLiteral("response_type"), QStringLiteral("code")});
    q.append({QStringLiteral("client_id"), p.dynamicClient ? dynamicClientId() : p.clientId});
    q.append({QStringLiteral("redirect_uri"), p.redirectUri});
    q.append({QStringLiteral("scope"), scopes()});
    q.append({QStringLiteral("state"), p.state});
    q.append({QStringLiteral("nonce"), p.nonce});
    q.append({QStringLiteral("code_challenge"), p.codeChallenge});
    q.append({QStringLiteral("code_challenge_method"), QStringLiteral("S256")});
    q.append({QStringLiteral("resource"), resource()});
    if (p.dynamicClient) {
        q.append({QStringLiteral("agent_name_hint"),
                  p.agentNameHint.isEmpty() ? agentName() : p.agentNameHint});
        if (!p.hostId.isEmpty())
            q.append({QStringLiteral("ext_agent_host_id"), p.hostId});
    }
    if (p.promptConsent)
        q.append({QStringLiteral("prompt"), QStringLiteral("consent")});

    QUrl url(authorizeEndpoint());
    url.setQuery(QString::fromLatin1(formEncode(q)), QUrl::StrictMode);
    return url;
}

Callback parseCallbackTarget(const QByteArray &requestTarget)
{
    Callback cb;
    const int qpos = requestTarget.indexOf('?');
    QByteArray rawPath = qpos >= 0 ? requestTarget.left(qpos) : requestTarget;
    QByteArray rawQuery = qpos >= 0 ? requestTarget.mid(qpos + 1) : QByteArray();
    const int frag = rawQuery.indexOf('#');
    if (frag >= 0)
        rawQuery.truncate(frag);
    // The path is compared exactly as sent: no decoding, so "/auth%2Fcallback" is not the callback.
    cb.path = QString::fromLatin1(rawPath);

    int seenCode = 0, seenState = 0, seenClient = 0, seenError = 0;
    const QList<QByteArray> pairs = rawQuery.split('&');
    for (const QByteArray &pair : pairs) {
        if (pair.isEmpty())
            continue;
        const int eq = pair.indexOf('=');
        const QString key = decodeComponent(eq >= 0 ? pair.left(eq) : pair);
        const QString value = eq >= 0 ? decodeComponent(pair.mid(eq + 1)) : QString();
        if (key == QLatin1String("code")) {
            cb.code = value;
            ++seenCode;
        } else if (key == QLatin1String("state")) {
            cb.state = value;
            ++seenState;
        } else if (key == QLatin1String("client_id")) {
            cb.clientId = value;
            ++seenClient;
        } else if (key == QLatin1String("error")) {
            cb.error = value;
            ++seenError;
        } else if (key == QLatin1String("error_description")) {
            cb.errorDescription = value;
        }
    }
    cb.duplicateParameter = seenCode > 1 || seenState > 1 || seenClient > 1 || seenError > 1;
    return cb;
}

Verdict judge(const Callback &cb, const QString &expectedState, const QString &pendingClientId, bool dynamic)
{
    if (cb.path != callbackPath())
        return Verdict::WrongPath;
    if (cb.duplicateParameter)
        return Verdict::Malformed;
    if (expectedState.isEmpty() || cb.state.isEmpty()
        || !constantTimeEquals(cb.state.toUtf8(), expectedState.toUtf8()))
        return Verdict::StateMismatch;
    if (cb.error == QLatin1String("access_denied"))
        return Verdict::AccessDenied;
    if (!cb.error.isEmpty())
        return Verdict::ProviderError;
    if (cb.code.isEmpty())
        return Verdict::MissingCode;
    if (dynamic) {
        // The token endpoint needs the issued id; the dynamic id is never accepted there.
        if (!usableClientId(cb.clientId))
            return Verdict::MissingClientId;
    } else if (!cb.clientId.isEmpty() && cb.clientId != pendingClientId) {
        return Verdict::ClientIdMismatch;
    }
    return Verdict::Accept;
}

QByteArray formEncode(const QList<QPair<QString, QString>> &fields)
{
    QByteArray out;
    for (const auto &f : fields) {
        if (!out.isEmpty())
            out += '&';
        out += pct(f.first);
        out += '=';
        out += pct(f.second);
    }
    return out;
}

QByteArray tokenExchangeBody(const QString &code, const QString &redirectUri, const QString &clientId,
                             const QByteArray &codeVerifier)
{
    if (!usableClientId(clientId) || code.isEmpty() || codeVerifier.isEmpty())
        return QByteArray();
    return formEncode({{QStringLiteral("grant_type"), QStringLiteral("authorization_code")},
                       {QStringLiteral("code"), code},
                       {QStringLiteral("redirect_uri"), redirectUri},
                       {QStringLiteral("client_id"), clientId},
                       {QStringLiteral("code_verifier"), QString::fromLatin1(codeVerifier)},
                       {QStringLiteral("resource"), resource()}});
}

QByteArray refreshBody(const QString &clientId, const QString &refreshToken)
{
    if (!usableClientId(clientId) || refreshToken.isEmpty())
        return QByteArray();
    return formEncode({{QStringLiteral("grant_type"), QStringLiteral("refresh_token")},
                       {QStringLiteral("client_id"), clientId},
                       {QStringLiteral("refresh_token"), refreshToken},
                       {QStringLiteral("resource"), resource()}});
}

QByteArray revokeBody(const QString &clientId, const QString &refreshToken)
{
    if (!usableClientId(clientId) || refreshToken.isEmpty())
        return QByteArray();
    return formEncode({{QStringLiteral("token"), refreshToken},
                       {QStringLiteral("token_type_hint"), QStringLiteral("refresh_token")},
                       {QStringLiteral("client_id"), clientId}});
}

TokenResponse parseTokenResponse(int httpStatus, const QByteArray &body, const QDateTime &now)
{
    TokenResponse r;
    QJsonParseError perr{};
    const QJsonDocument doc = QJsonDocument::fromJson(body, &perr);
    const QJsonObject o = doc.isObject() ? doc.object() : QJsonObject();

    // OAuth errors are {"error":"invalid_grant","error_description":...}; some gateways
    // wrap them as {"error":{"code":...,"message":...}}.
    const QJsonValue err = o.value(QStringLiteral("error"));
    if (err.isString()) {
        r.error = err.toString();
        r.errorDescription = o.value(QStringLiteral("error_description")).toString();
    } else if (err.isObject()) {
        const QJsonObject eo = err.toObject();
        r.error = eo.value(QStringLiteral("code")).toString();
        if (r.error.isEmpty())
            r.error = eo.value(QStringLiteral("type")).toString();
        r.errorDescription = eo.value(QStringLiteral("message")).toString();
    }

    r.accessToken = o.value(QStringLiteral("access_token")).toString();
    r.refreshToken = o.value(QStringLiteral("refresh_token")).toString();
    r.idToken = o.value(QStringLiteral("id_token")).toString();
    r.tokenType = o.value(QStringLiteral("token_type")).toString();
    r.scope = o.value(QStringLiteral("scope")).toString();
    r.clientId = o.value(QStringLiteral("client_id")).toString();

    const QJsonValue exp = o.value(QStringLiteral("expires_in"));
    if (exp.isDouble())
        r.expiresIn = static_cast<qint64>(exp.toDouble());
    else if (exp.isString())
        r.expiresIn = exp.toString().toLongLong();
    if (r.expiresIn > 0)
        r.expiresAt = now.addSecs(r.expiresIn);
    r.earliestRefreshAt = parseInstant(o.value(QStringLiteral("earliest_refresh_at")), now);

    r.ok = httpStatus >= 200 && httpStatus < 300 && r.error.isEmpty() && !r.accessToken.isEmpty()
           && (r.tokenType.isEmpty() || r.tokenType.compare(QLatin1String("bearer"), Qt::CaseInsensitive) == 0);
    if (!r.ok && r.error.isEmpty() && httpStatus >= 200 && httpStatus < 300)
        r.error = QStringLiteral("invalid_token_response");
    return r;
}

RefreshFailure classifyRefreshError(int httpStatus, const QString &oauthError)
{
    static const QStringList reauth = {
        QStringLiteral("invalid_grant"),           QStringLiteral("invalid_refresh_token"),
        QStringLiteral("token_expired"),           QStringLiteral("refresh_token_expired"),
        QStringLiteral("refresh_token_invalidated"), QStringLiteral("refresh_token_reused")};

    // Only the documented codes end the session. Everything else - a transport error,
    // a 3xx, a 5xx, a body that is not JSON, an undocumented code - keeps the refresh
    // token and is retried later: wiping a still-valid session on a proxy page or an
    // outage would force a needless browser sign-in.
    if (reauth.contains(oauthError))
        return RefreshFailure::ReauthRequired;
    if (oauthError == QLatin1String("invalid_client"))
        return RefreshFailure::ConfigBug;
    if (httpStatus >= 200 && httpStatus < 300 && oauthError.isEmpty())
        return RefreshFailure::None;
    return RefreshFailure::Transient;
}

bool scopeGrantsPlan(const QString &scope)
{
    static const QRegularExpression ws(QStringLiteral("\\s+"));
    return scope.split(ws, Qt::SkipEmptyParts).contains(planScope());
}

QDateTime refreshDueAt(const QDateTime &expiresAt, const QDateTime &earliestRefreshAt)
{
    Q_UNUSED(earliestRefreshAt); // documented in the header: expiry always wins
    if (!expiresAt.isValid())
        return QDateTime();
    return expiresAt.addSecs(-60);
}

QString redactedUrl(const QUrl &url)
{
    static const QStringList hidden = {
        QStringLiteral("code"),          QStringLiteral("state"),        QStringLiteral("nonce"),
        QStringLiteral("code_challenge"), QStringLiteral("code_verifier"), QStringLiteral("id_token_hint"),
        QStringLiteral("client_id"),     QStringLiteral("access_token"), QStringLiteral("refresh_token"),
        QStringLiteral("id_token"),      QStringLiteral("token"),        QStringLiteral("ext_agent_host_id")};
    QUrl out(url);
    QUrlQuery q(url);
    const auto items = q.queryItems(QUrl::FullyEncoded);
    QUrlQuery kept;
    for (const auto &it : items) {
        if (!hidden.contains(QUrl::fromPercentEncoding(it.first.toLatin1()), Qt::CaseInsensitive))
            kept.addQueryItem(it.first, it.second);
    }
    out.setQuery(kept);
    out.setFragment(QString());
    out.setUserInfo(QString());
    return out.toString();
}

} // namespace ChatGptOAuth
