#ifndef JWTVERIFY_H
#define JWTVERIFY_H

#include <QByteArray>
#include <QDateTime>
#include <QJsonObject>
#include <QList>
#include <QString>

/**
 * \file JwtVerify.h
 * \brief Verification of OpenID Connect ID tokens (RS256 only).
 *
 * The signature check uses the operating system's crypto: Windows CNG (BCrypt) and
 * macOS Security.framework. Other platforms report rsaAvailable() == false; the
 * ChatGPT sign-in is then not offered, because an ID token that cannot be verified is
 * never accepted. Parsing, the JWKS reader, the claim checks and the PKCS#1 DER
 * encoder are pure and tested on every platform.
 */
namespace JwtVerify {

struct Jwt {
    bool ok = false;
    QJsonObject header;
    QJsonObject payload;
    QByteArray signingInput; ///< "<header>.<payload>" exactly as received
    QByteArray signature;    ///< decoded signature bytes
};
/// Splits and decodes a compact JWS. ok is false on any malformed part.
Jwt parse(const QByteArray &compact);

struct Jwk {
    QString kid, kty, alg, use;
    QByteArray n, e; ///< big-endian unsigned integers (decoded)
};
/// The "keys" of a JWKS document; entries without n/e are skipped.
QList<Jwk> parseJwks(const QByteArray &json);

/// True where verifyRs256 can work (Windows, macOS).
bool rsaAvailable();

/// RSASSA-PKCS1-v1_5 with SHA-256 over \a signingInput.
bool verifyRs256(const QByteArray &signingInput, const QByteArray &signature, const QByteArray &n,
                 const QByteArray &e, QString *err = nullptr);

/// DER of PKCS#1 RSAPublicKey { modulus, publicExponent } (the macOS key import format).
QByteArray rsaPublicKeyPkcs1Der(const QByteArray &n, const QByteArray &e);

/// Bit length of a big-endian unsigned integer (leading zero bytes ignored).
int bitLength(const QByteArray &bigEndian);

enum class KeyResult { Ok, UnknownKid, BadKey, BadSignature, Unavailable };
/**
 * Picks the JWK named by the header's kid and verifies the signature. A key must be
 * RSA, for signing (use absent or "sig"), RS256 when it names an algorithm, and at
 * least 2048 bits. UnknownKid tells the caller to refetch the JWKS once.
 */
KeyResult verifySignature(const Jwt &jwt, const QList<Jwk> &keys, QString *err = nullptr);

struct Expect {
    QString issuer;
    QString audience;
    QString nonce;      ///< required: an empty expected nonce fails with ClaimError::Nonce
    QDateTime now;
    int skewSecs = 120;
};
enum class ClaimError { None, Alg, MissingKid, Issuer, Audience, Azp, Expired, IatFuture, Nonce, MissingSub };
ClaimError checkClaims(const QJsonObject &header, const QJsonObject &payload, const Expect &expect);

} // namespace JwtVerify

#endif // JWTVERIFY_H
