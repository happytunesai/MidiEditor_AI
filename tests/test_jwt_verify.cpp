/*
 * test_jwt_verify
 *
 * ID-token verification for the ChatGPT sign-in (src/ai/JwtVerify):
 *   - the RFC 7515 appendix A.2 RS256 example verifies with its published key, and a
 *     flipped signature or payload byte, or another key, does not;
 *   - parsing rejects malformed compact tokens; the JWKS reader;
 *   - the PKCS#1 DER encoder (the macOS key format) byte for byte, on every platform;
 *   - key selection by kid: unknown kid, unsuitable keys (encryption use, short
 *     modulus, other algorithm), alg none / HS256 / missing kid - with tokens signed
 *     by a key generated in the test (Windows CNG; skipped elsewhere);
 *   - the claim checks: alg, kid, iss, aud string / array, azp, exp / iat with skew,
 *     nonce, sub.
 */

#include <QtTest/QtTest>

#include <QCryptographicHash>
#include <QJsonArray>
#include <QJsonDocument>

#include "../src/ai/JwtVerify.h"

#if defined(Q_OS_WIN)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <bcrypt.h>
#endif

using namespace JwtVerify;

namespace {

QByteArray b64u(const QByteArray &d)
{
    return d.toBase64(QByteArray::Base64UrlEncoding | QByteArray::OmitTrailingEquals);
}

QByteArray unb64u(const QByteArray &d)
{
    return QByteArray::fromBase64(d, QByteArray::Base64UrlEncoding);
}

// RFC 7515 appendix A.2 (line breaks removed).
const QByteArray kRfcSigningInput =
    "eyJhbGciOiJSUzI1NiJ9"
    ".eyJpc3MiOiJqb2UiLA0KICJleHAiOjEzMDA4MTkzODAsDQogImh0dHA6Ly9leGFtcGxlLmNvbS9pc19yb290Ijp0cnVlfQ";
const QByteArray kRfcN =
    "ofgWCuLjybRlzo0tZWJjNiuSfb4p4fAkd_wWJcyQoTbji9k0l8W26mPddxHmfHQp-Vaw-4qPCJrcS2mJPMEzP1Pt0Bm4d4QlL-yRT-SFd2lZS-pCgNMs"
    "D1W_YpRPEwOWvG6b32690r2jZ47soMZo9wGzjb_7OMg0LOL-bSf63kpaSHSXndS5z5rexMdbBYUsLA9e-KXBdQOS-UTo7WTBEMa2R2CapHg665xsmtdV"
    "MTBQY4uDZlxvb3qCo5ZwKh9kG4LT6_I5IhlJH7aGhyxXFvUK-DWNmoudF8NAco9_h9iaGNj8q2ethFkMLs91kzk2PAcDTW9gb54h4FRWyuXpoQ";
const QByteArray kRfcE = "AQAB";
const QByteArray kRfcSig =
    "cC4hiUPoj9Eetdgtv3hF80EGrhuB__dzERat0XF9g2VtQgr9PJbu3XOiZj5RZmh7AAuHIm4Bh-0Qc_lF5YKt_O8W2Fp5jujGbds9uJdbF9CUAr7t1dnZcAcQ"
    "jbKBYNX4BAynRFdiuB--f_nZLgrnbyTyWzO75vRK5h6xBArLIARNPvkSjtQBMHlb1L07Qe7K0GarZRmB_eSN9383LcOLn6_dO--xi12jzDwusC-eOkHWEsqt"
    "FZESc6BfI7noOPqvhJ1phCnvWh6IeYI2w9QOYEUipUTI8np6LbgGY9Fs98rqVt5AXLIhWkWywlVmtVrBp0igcN_IoypGlUPQGe77Rw";

QByteArray json(const QJsonObject &o)
{
    return QJsonDocument(o).toJson(QJsonDocument::Compact);
}

#if defined(Q_OS_WIN)
struct TestKey {
    BCRYPT_ALG_HANDLE alg = nullptr;
    BCRYPT_KEY_HANDLE key = nullptr;
    QByteArray n, e;
    bool ok = false;
};

TestKey generateKey(ULONG bits)
{
    TestKey k;
    if (!BCRYPT_SUCCESS(BCryptOpenAlgorithmProvider(&k.alg, BCRYPT_RSA_ALGORITHM, nullptr, 0)))
        return k;
    if (!BCRYPT_SUCCESS(BCryptGenerateKeyPair(k.alg, &k.key, bits, 0)) || !BCRYPT_SUCCESS(BCryptFinalizeKeyPair(k.key, 0)))
        return k;
    ULONG size = 0;
    if (!BCRYPT_SUCCESS(BCryptExportKey(k.key, nullptr, BCRYPT_RSAPUBLIC_BLOB, nullptr, 0, &size, 0)))
        return k;
    QByteArray blob(static_cast<qsizetype>(size), '\0');
    if (!BCRYPT_SUCCESS(BCryptExportKey(k.key, nullptr, BCRYPT_RSAPUBLIC_BLOB, reinterpret_cast<PUCHAR>(blob.data()), size,
                                        &size, 0)))
        return k;
    const auto *hdr = reinterpret_cast<const BCRYPT_RSAKEY_BLOB *>(blob.constData());
    const qsizetype off = sizeof(BCRYPT_RSAKEY_BLOB);
    k.e = blob.mid(off, hdr->cbPublicExp);
    k.n = blob.mid(off + hdr->cbPublicExp, hdr->cbModulus);
    k.ok = true;
    return k;
}

void freeKey(TestKey &k)
{
    if (k.key)
        BCryptDestroyKey(k.key);
    if (k.alg)
        BCryptCloseAlgorithmProvider(k.alg, 0);
    k = TestKey();
}

QByteArray sign(const TestKey &k, const QByteArray &input)
{
    QByteArray hash = QCryptographicHash::hash(input, QCryptographicHash::Sha256);
    BCRYPT_PKCS1_PADDING_INFO pad{};
    pad.pszAlgId = BCRYPT_SHA256_ALGORITHM;
    ULONG len = 0;
    BCryptSignHash(k.key, &pad, reinterpret_cast<PUCHAR>(hash.data()), static_cast<ULONG>(hash.size()), nullptr, 0, &len,
                   BCRYPT_PAD_PKCS1);
    QByteArray sig(static_cast<qsizetype>(len), '\0');
    BCryptSignHash(k.key, &pad, reinterpret_cast<PUCHAR>(hash.data()), static_cast<ULONG>(hash.size()),
                   reinterpret_cast<PUCHAR>(sig.data()), len, &len, BCRYPT_PAD_PKCS1);
    return sig.left(len);
}

QByteArray makeToken(const TestKey &k, const QJsonObject &header, const QJsonObject &payload)
{
    const QByteArray input = b64u(json(header)) + '.' + b64u(json(payload));
    return input + '.' + b64u(sign(k, input));
}
#endif

Jwk jwkFrom(const QByteArray &n, const QByteArray &e, const QString &kid)
{
    Jwk k;
    k.kid = kid;
    k.kty = QStringLiteral("RSA");
    k.use = QStringLiteral("sig");
    k.alg = QStringLiteral("RS256");
    k.n = n;
    k.e = e;
    return k;
}

QJsonObject goodHeader()
{
    return QJsonObject{{QStringLiteral("alg"), QStringLiteral("RS256")}, {QStringLiteral("kid"), QStringLiteral("k1")}};
}

QJsonObject goodPayload(qint64 now)
{
    return QJsonObject{{QStringLiteral("iss"), QStringLiteral("https://auth.openai.com")},
                       {QStringLiteral("aud"), QStringLiteral("oaiapp_1")},
                       {QStringLiteral("sub"), QStringLiteral("user-1")},
                       {QStringLiteral("nonce"), QStringLiteral("n-1")},
                       {QStringLiteral("iat"), double(now - 10)},
                       {QStringLiteral("exp"), double(now + 3600)}};
}

Expect goodExpect(qint64 now)
{
    Expect ex;
    ex.issuer = QStringLiteral("https://auth.openai.com");
    ex.audience = QStringLiteral("oaiapp_1");
    ex.nonce = QStringLiteral("n-1");
    ex.now = QDateTime::fromSecsSinceEpoch(now, Qt::UTC);
    return ex;
}

} // namespace

class TestJwtVerify : public QObject {
    Q_OBJECT

private slots:
    void rfc7515A2Verifies()
    {
        if (!rsaAvailable())
            QSKIP("no RS256 verifier on this platform");
        QString err;
        QVERIFY2(verifyRs256(kRfcSigningInput, unb64u(kRfcSig), unb64u(kRfcN), unb64u(kRfcE), &err), qPrintable(err));
    }

    void rfc7515A2TamperedFails()
    {
        if (!rsaAvailable())
            QSKIP("no RS256 verifier on this platform");
        QByteArray sig = unb64u(kRfcSig);
        sig[10] = static_cast<char>(sig.at(10) ^ 0x01);
        QVERIFY(!verifyRs256(kRfcSigningInput, sig, unb64u(kRfcN), unb64u(kRfcE)));

        QByteArray input = kRfcSigningInput;
        input[input.size() - 3] = input.at(input.size() - 3) == 'A' ? 'B' : 'A';
        QVERIFY(!verifyRs256(input, unb64u(kRfcSig), unb64u(kRfcN), unb64u(kRfcE)));

        QByteArray otherN = unb64u(kRfcN);
        otherN[100] = static_cast<char>(otherN.at(100) ^ 0x40);
        QVERIFY(!verifyRs256(kRfcSigningInput, unb64u(kRfcSig), otherN, unb64u(kRfcE)));
        QVERIFY(!verifyRs256(kRfcSigningInput, QByteArray(), unb64u(kRfcN), unb64u(kRfcE)));
        QVERIFY(!verifyRs256(kRfcSigningInput, unb64u(kRfcSig) + "x", unb64u(kRfcN), unb64u(kRfcE)));
    }

    void parseRfcToken()
    {
        const Jwt jwt = parse(kRfcSigningInput + '.' + kRfcSig);
        QVERIFY(jwt.ok);
        QCOMPARE(jwt.header.value(QStringLiteral("alg")).toString(), QStringLiteral("RS256"));
        QCOMPARE(jwt.payload.value(QStringLiteral("iss")).toString(), QStringLiteral("joe"));
        QCOMPARE(jwt.signingInput, kRfcSigningInput);
        QCOMPARE(jwt.signature, unb64u(kRfcSig));
    }

    void parseRejectsMalformed()
    {
        QVERIFY(!parse("a.b").ok);
        QVERIFY(!parse("a.b.c.d").ok);
        QVERIFY(!parse(".eyJ9.").ok);
        QVERIFY(!parse("eyJhbGciOiJSUzI1NiJ9.eyJ.sig").ok);                       // payload not JSON
        QVERIFY(!parse("eyJhbGciOiJSUzI1NiJ9.e+J9.sig").ok);                      // not base64url
        QVERIFY(!parse(b64u("[1]") + '.' + b64u("{}") + '.' + b64u("s")).ok);    // header not an object
        QVERIFY(parse(b64u("{}") + '.' + b64u("{}") + '.').ok);                   // empty signature parses
    }

    void parseJwksReadsKeys()
    {
        const QByteArray doc = "{\"keys\":[{\"kid\":\"k1\",\"kty\":\"RSA\",\"alg\":\"RS256\",\"use\":\"sig\",\"n\":\"" + kRfcN
                               + "\",\"e\":\"AQAB\"},{\"kid\":\"bad\",\"kty\":\"RSA\"},{\"kid\":\"k2\",\"kty\":\"EC\",\"n\":\"AQ\",\"e\":\"AQ\"}]}";
        const QList<Jwk> keys = parseJwks(doc);
        QCOMPARE(keys.size(), 2);
        QCOMPARE(keys.at(0).kid, QStringLiteral("k1"));
        QCOMPARE(keys.at(0).n, unb64u(kRfcN));
        QCOMPARE(keys.at(0).e, QByteArray("\x01\x00\x01", 3));
        QCOMPARE(keys.at(1).kty, QStringLiteral("EC"));
        QVERIFY(parseJwks("not json").isEmpty());
    }

    void pkcs1DerSmall()
    {
        QCOMPARE(rsaPublicKeyPkcs1Der(QByteArray("\xC5", 1), QByteArray("\x01\x00\x01", 3)),
                 QByteArray("\x30\x09\x02\x02\x00\xC5\x02\x03\x01\x00\x01", 11));
        // Leading zero bytes are dropped, a positive value keeps no pad byte.
        QCOMPARE(rsaPublicKeyPkcs1Der(QByteArray("\x00\x00\x45", 3), QByteArray("\x03", 1)),
                 QByteArray("\x30\x06\x02\x01\x45\x02\x01\x03", 8));
    }

    void pkcs1DerRfcKey()
    {
        const QByteArray n = unb64u(kRfcN);
        QCOMPARE(n.size(), 256);
        const QByteArray der = rsaPublicKeyPkcs1Der(n, unb64u(kRfcE));
        QCOMPARE(der.size(), 270);
        QCOMPARE(der.left(9), QByteArray("\x30\x82\x01\x0A\x02\x82\x01\x01\x00", 9));
        QCOMPARE(der.mid(9, 256), n);
        QCOMPARE(der.right(5), QByteArray("\x02\x03\x01\x00\x01", 5));
    }

    void bitLengthCounts()
    {
        QCOMPARE(bitLength(unb64u(kRfcN)), 2048);
        QCOMPARE(bitLength(QByteArray("\x00\x01", 2)), 1);
        QCOMPARE(bitLength(QByteArray()), 0);
    }

    void verifySignatureSelectsKey()
    {
#if defined(Q_OS_WIN)
        TestKey k = generateKey(2048);
        QVERIFY(k.ok);
        const qint64 now = QDateTime::currentSecsSinceEpoch();
        const Jwt jwt = parse(makeToken(k, goodHeader(), goodPayload(now)));
        QVERIFY(jwt.ok);
        QList<Jwk> keys{jwkFrom(unb64u(kRfcN), unb64u(kRfcE), QStringLiteral("other")), jwkFrom(k.n, k.e, QStringLiteral("k1"))};
        QCOMPARE(verifySignature(jwt, keys), KeyResult::Ok);
        QCOMPARE(checkClaims(jwt.header, jwt.payload, goodExpect(now)), ClaimError::None);

        // Unknown kid: the caller refetches the key set.
        QCOMPARE(verifySignature(jwt, {keys.at(0)}), KeyResult::UnknownKid);
        // Right kid, wrong key material.
        QCOMPARE(verifySignature(jwt, {jwkFrom(unb64u(kRfcN), unb64u(kRfcE), QStringLiteral("k1"))}),
                 KeyResult::BadSignature);
        // Unsuitable keys.
        Jwk enc = keys.at(1);
        enc.use = QStringLiteral("enc");
        QCOMPARE(verifySignature(jwt, {enc}), KeyResult::BadKey);
        Jwk ec = keys.at(1);
        ec.kty = QStringLiteral("EC");
        QCOMPARE(verifySignature(jwt, {ec}), KeyResult::BadKey);
        Jwk hs = keys.at(1);
        hs.alg = QStringLiteral("HS256");
        QCOMPARE(verifySignature(jwt, {hs}), KeyResult::BadKey);
        Jwk noUse = keys.at(1);
        noUse.use.clear();
        noUse.alg.clear();
        QCOMPARE(verifySignature(jwt, {noUse}), KeyResult::Ok);

        // Several keys share the kid (rotation, an EC twin): every one is tried.
        const Jwk wrongK1 = jwkFrom(unb64u(kRfcN), unb64u(kRfcE), QStringLiteral("k1"));
        QCOMPARE(verifySignature(jwt, {wrongK1, keys.at(1)}), KeyResult::Ok);
        QCOMPARE(verifySignature(jwt, {ec, keys.at(1)}), KeyResult::Ok);
        QCOMPARE(verifySignature(jwt, {ec, enc}), KeyResult::BadKey);
        QCOMPARE(verifySignature(jwt, {ec, wrongK1}), KeyResult::BadSignature);
        freeKey(k);
#else
        QSKIP("test tokens are signed with Windows CNG");
#endif
    }

    void verifySignatureRejectsShortModulusAndBadHeaders()
    {
#if defined(Q_OS_WIN)
        TestKey shortKey = generateKey(1024);
        QVERIFY(shortKey.ok);
        const qint64 now = QDateTime::currentSecsSinceEpoch();
        const Jwt shortJwt = parse(makeToken(shortKey, goodHeader(), goodPayload(now)));
        QVERIFY(verifyRs256(shortJwt.signingInput, shortJwt.signature, shortKey.n, shortKey.e)); // valid, but...
        QCOMPARE(verifySignature(shortJwt, {jwkFrom(shortKey.n, shortKey.e, QStringLiteral("k1"))}), KeyResult::BadKey);
        freeKey(shortKey);

        TestKey k = generateKey(2048);
        QVERIFY(k.ok);
        const QList<Jwk> keys{jwkFrom(k.n, k.e, QStringLiteral("k1"))};
        QJsonObject none = goodHeader();
        none.insert(QStringLiteral("alg"), QStringLiteral("none"));
        QCOMPARE(verifySignature(parse(makeToken(k, none, goodPayload(now))), keys), KeyResult::BadSignature);
        QJsonObject hs = goodHeader();
        hs.insert(QStringLiteral("alg"), QStringLiteral("HS256"));
        QCOMPARE(verifySignature(parse(makeToken(k, hs, goodPayload(now))), keys), KeyResult::BadSignature);
        QJsonObject noKid = goodHeader();
        noKid.remove(QStringLiteral("kid"));
        QCOMPARE(verifySignature(parse(makeToken(k, noKid, goodPayload(now))), keys), KeyResult::BadSignature);
        // An unsigned "alg":"none" token with an empty signature part.
        const QByteArray unsignedTok = b64u(json(none)) + '.' + b64u(json(goodPayload(now))) + '.';
        QCOMPARE(verifySignature(parse(unsignedTok), keys), KeyResult::BadSignature);
        freeKey(k);
#else
        QSKIP("test tokens are signed with Windows CNG");
#endif
    }

    void claimsAlgAndKid()
    {
        const qint64 now = 1800000000;
        QJsonObject h = goodHeader();
        QCOMPARE(checkClaims(h, goodPayload(now), goodExpect(now)), ClaimError::None);
        h.insert(QStringLiteral("alg"), QStringLiteral("none"));
        QCOMPARE(checkClaims(h, goodPayload(now), goodExpect(now)), ClaimError::Alg);
        h.insert(QStringLiteral("alg"), QStringLiteral("HS256"));
        QCOMPARE(checkClaims(h, goodPayload(now), goodExpect(now)), ClaimError::Alg);
        h = goodHeader();
        h.remove(QStringLiteral("kid"));
        QCOMPARE(checkClaims(h, goodPayload(now), goodExpect(now)), ClaimError::MissingKid);
    }

    void claimsIssuerAudienceAzp()
    {
        const qint64 now = 1800000000;
        QJsonObject p = goodPayload(now);
        p.insert(QStringLiteral("iss"), QStringLiteral("https://evil.example"));
        QCOMPARE(checkClaims(goodHeader(), p, goodExpect(now)), ClaimError::Issuer);

        p = goodPayload(now);
        p.insert(QStringLiteral("aud"), QStringLiteral("oaiapp_2"));
        QCOMPARE(checkClaims(goodHeader(), p, goodExpect(now)), ClaimError::Audience);
        p.insert(QStringLiteral("aud"), QJsonArray{QStringLiteral("oaiapp_1")});
        QCOMPARE(checkClaims(goodHeader(), p, goodExpect(now)), ClaimError::None);
        p.insert(QStringLiteral("aud"), QJsonArray{QStringLiteral("oaiapp_1"), QStringLiteral("other")});
        QCOMPARE(checkClaims(goodHeader(), p, goodExpect(now)), ClaimError::Azp);
        p.insert(QStringLiteral("azp"), QStringLiteral("oaiapp_1"));
        QCOMPARE(checkClaims(goodHeader(), p, goodExpect(now)), ClaimError::None);
        p.insert(QStringLiteral("azp"), QStringLiteral("other"));
        QCOMPARE(checkClaims(goodHeader(), p, goodExpect(now)), ClaimError::Azp);
        p.insert(QStringLiteral("aud"), QJsonArray{QStringLiteral("x"), QStringLiteral("y")});
        p.remove(QStringLiteral("azp"));
        QCOMPARE(checkClaims(goodHeader(), p, goodExpect(now)), ClaimError::Audience);
        p.remove(QStringLiteral("aud"));
        QCOMPARE(checkClaims(goodHeader(), p, goodExpect(now)), ClaimError::Audience);
    }

    void claimsTimesWithSkew()
    {
        const qint64 now = 1800000000;
        QJsonObject p = goodPayload(now);
        p.insert(QStringLiteral("exp"), double(now - 100)); // within 120 s skew
        QCOMPARE(checkClaims(goodHeader(), p, goodExpect(now)), ClaimError::None);
        p.insert(QStringLiteral("exp"), double(now - 121));
        QCOMPARE(checkClaims(goodHeader(), p, goodExpect(now)), ClaimError::Expired);
        p.remove(QStringLiteral("exp"));
        QCOMPARE(checkClaims(goodHeader(), p, goodExpect(now)), ClaimError::Expired);

        p = goodPayload(now);
        p.insert(QStringLiteral("iat"), double(now + 100));
        QCOMPARE(checkClaims(goodHeader(), p, goodExpect(now)), ClaimError::None);
        p.insert(QStringLiteral("iat"), double(now + 121));
        QCOMPARE(checkClaims(goodHeader(), p, goodExpect(now)), ClaimError::IatFuture);
        p.remove(QStringLiteral("iat"));
        QCOMPARE(checkClaims(goodHeader(), p, goodExpect(now)), ClaimError::IatFuture);
    }

    void claimsNonceAndSub()
    {
        const qint64 now = 1800000000;
        QJsonObject p = goodPayload(now);
        p.insert(QStringLiteral("nonce"), QStringLiteral("n-2"));
        QCOMPARE(checkClaims(goodHeader(), p, goodExpect(now)), ClaimError::Nonce);
        p.remove(QStringLiteral("nonce"));
        QCOMPARE(checkClaims(goodHeader(), p, goodExpect(now)), ClaimError::Nonce);
        // The nonce is mandatory: an empty expectation fails, whether the token carries
        // a nonce or not - also an empty one.
        Expect noNonce = goodExpect(now);
        noNonce.nonce.clear();
        QCOMPARE(checkClaims(goodHeader(), p, noNonce), ClaimError::Nonce);
        QCOMPARE(checkClaims(goodHeader(), goodPayload(now), noNonce), ClaimError::Nonce);
        p.insert(QStringLiteral("nonce"), QString());
        QCOMPARE(checkClaims(goodHeader(), p, noNonce), ClaimError::Nonce);

        p = goodPayload(now);
        p.insert(QStringLiteral("sub"), QString());
        QCOMPARE(checkClaims(goodHeader(), p, goodExpect(now)), ClaimError::MissingSub);
    }
};

QTEST_GUILESS_MAIN(TestJwtVerify)
#include "test_jwt_verify.moc"
