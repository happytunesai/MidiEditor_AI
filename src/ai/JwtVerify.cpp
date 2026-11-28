#include "JwtVerify.h"

#include <QCryptographicHash>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonValue>

#include <cmath>

#if defined(Q_OS_WIN)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <bcrypt.h>
#elif defined(Q_OS_MACOS)
#include <CoreFoundation/CoreFoundation.h>
#include <Security/Security.h>
#endif

namespace JwtVerify {

namespace {

bool isBase64UrlText(const QByteArray &s)
{
    for (char c : s) {
        const bool ok = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '-'
                        || c == '_';
        if (!ok)
            return false;
    }
    return true;
}

bool decodePart(const QByteArray &part, QByteArray *out)
{
    if (!isBase64UrlText(part))
        return false;
    const auto r = QByteArray::fromBase64Encoding(part, QByteArray::Base64UrlEncoding
                                                            | QByteArray::AbortOnBase64DecodingErrors);
    if (!r)
        return false;
    *out = r.decoded;
    return true;
}

QByteArray stripLeadingZeros(const QByteArray &v)
{
    qsizetype i = 0;
    while (i < v.size() && v.at(i) == '\0')
        ++i;
    return v.mid(i);
}

void setErr(QString *err, const QString &text)
{
    if (err)
        *err = text;
}

QByteArray derLength(qsizetype len)
{
    QByteArray out;
    if (len < 0x80) {
        out.append(static_cast<char>(len));
        return out;
    }
    QByteArray bytes;
    while (len > 0) {
        bytes.prepend(static_cast<char>(len & 0xFF));
        len >>= 8;
    }
    out.append(static_cast<char>(0x80 | bytes.size()));
    out.append(bytes);
    return out;
}

QByteArray derInteger(const QByteArray &bigEndianUnsigned)
{
    QByteArray v = stripLeadingZeros(bigEndianUnsigned);
    if (v.isEmpty())
        v = QByteArray(1, '\0');
    else if (static_cast<unsigned char>(v.at(0)) & 0x80)
        v.prepend('\0'); // keep the integer positive
    QByteArray out;
    out.append('\x02');
    out.append(derLength(v.size()));
    out.append(v);
    return out;
}

qint64 numericClaim(const QJsonObject &o, const QString &key, bool *present)
{
    const QJsonValue v = o.value(key);
    if (!v.isDouble() || !std::isfinite(v.toDouble())) {
        *present = false;
        return 0;
    }
    *present = true;
    return static_cast<qint64>(v.toDouble());
}

} // namespace

Jwt parse(const QByteArray &compact)
{
    Jwt jwt;
    const QList<QByteArray> parts = compact.trimmed().split('.');
    if (parts.size() != 3 || parts.at(0).isEmpty() || parts.at(1).isEmpty())
        return jwt;
    QByteArray h, p, s;
    if (!decodePart(parts.at(0), &h) || !decodePart(parts.at(1), &p) || !decodePart(parts.at(2), &s))
        return jwt;
    QJsonParseError e1{}, e2{};
    const QJsonDocument hd = QJsonDocument::fromJson(h, &e1);
    const QJsonDocument pd = QJsonDocument::fromJson(p, &e2);
    if (e1.error != QJsonParseError::NoError || e2.error != QJsonParseError::NoError || !hd.isObject()
        || !pd.isObject())
        return jwt;
    jwt.header = hd.object();
    jwt.payload = pd.object();
    jwt.signingInput = parts.at(0) + '.' + parts.at(1);
    jwt.signature = s;
    jwt.ok = true;
    return jwt;
}

QList<Jwk> parseJwks(const QByteArray &json)
{
    QList<Jwk> keys;
    const QJsonDocument doc = QJsonDocument::fromJson(json);
    if (!doc.isObject())
        return keys;
    const QJsonArray arr = doc.object().value(QStringLiteral("keys")).toArray();
    for (const QJsonValue &v : arr) {
        const QJsonObject o = v.toObject();
        Jwk k;
        k.kid = o.value(QStringLiteral("kid")).toString();
        k.kty = o.value(QStringLiteral("kty")).toString();
        k.alg = o.value(QStringLiteral("alg")).toString();
        k.use = o.value(QStringLiteral("use")).toString();
        if (!decodePart(o.value(QStringLiteral("n")).toString().toLatin1(), &k.n)
            || !decodePart(o.value(QStringLiteral("e")).toString().toLatin1(), &k.e))
            continue;
        if (k.n.isEmpty() || k.e.isEmpty())
            continue;
        keys.append(k);
    }
    return keys;
}

int bitLength(const QByteArray &bigEndian)
{
    const QByteArray v = stripLeadingZeros(bigEndian);
    if (v.isEmpty())
        return 0;
    int bits = static_cast<int>((v.size() - 1) * 8);
    unsigned char top = static_cast<unsigned char>(v.at(0));
    while (top) {
        ++bits;
        top >>= 1;
    }
    return bits;
}

QByteArray rsaPublicKeyPkcs1Der(const QByteArray &n, const QByteArray &e)
{
    const QByteArray body = derInteger(n) + derInteger(e);
    QByteArray out;
    out.append('\x30');
    out.append(derLength(body.size()));
    out.append(body);
    return out;
}

bool rsaAvailable()
{
#if defined(Q_OS_WIN) || defined(Q_OS_MACOS)
    return true;
#else
    return false;
#endif
}

bool verifyRs256(const QByteArray &signingInput, const QByteArray &signature, const QByteArray &nIn,
                 const QByteArray &eIn, QString *err)
{
    const QByteArray n = stripLeadingZeros(nIn);
    const QByteArray e = stripLeadingZeros(eIn);
    if (n.isEmpty() || e.isEmpty()) {
        setErr(err, QStringLiteral("empty key"));
        return false;
    }
    if (signature.isEmpty() || signature.size() > n.size()) {
        setErr(err, QStringLiteral("signature length"));
        return false;
    }
    // A signature is as long as the modulus; restore leading zero bytes a sender dropped.
    QByteArray sig = signature;
    if (sig.size() < n.size())
        sig.prepend(QByteArray(n.size() - sig.size(), '\0'));

#if defined(Q_OS_WIN)
    const QByteArray hash = QCryptographicHash::hash(signingInput, QCryptographicHash::Sha256);

    QByteArray blob(static_cast<qsizetype>(sizeof(BCRYPT_RSAKEY_BLOB)), '\0');
    auto *hdr = reinterpret_cast<BCRYPT_RSAKEY_BLOB *>(blob.data());
    hdr->Magic = BCRYPT_RSAPUBLIC_MAGIC;
    hdr->BitLength = static_cast<ULONG>(bitLength(n));
    hdr->cbPublicExp = static_cast<ULONG>(e.size());
    hdr->cbModulus = static_cast<ULONG>(n.size());
    hdr->cbPrime1 = 0;
    hdr->cbPrime2 = 0;
    blob.append(e);
    blob.append(n);

    BCRYPT_ALG_HANDLE alg = nullptr;
    BCRYPT_KEY_HANDLE key = nullptr;
    NTSTATUS st = BCryptOpenAlgorithmProvider(&alg, BCRYPT_RSA_ALGORITHM, nullptr, 0);
    if (!BCRYPT_SUCCESS(st)) {
        setErr(err, QStringLiteral("RSA provider unavailable"));
        return false;
    }
    st = BCryptImportKeyPair(alg, nullptr, BCRYPT_RSAPUBLIC_BLOB, &key,
                             reinterpret_cast<PUCHAR>(blob.data()), static_cast<ULONG>(blob.size()), 0);
    if (!BCRYPT_SUCCESS(st)) {
        BCryptCloseAlgorithmProvider(alg, 0);
        setErr(err, QStringLiteral("key import failed"));
        return false;
    }
    BCRYPT_PKCS1_PADDING_INFO pad{};
    pad.pszAlgId = BCRYPT_SHA256_ALGORITHM;
    st = BCryptVerifySignature(key, &pad, reinterpret_cast<PUCHAR>(const_cast<char *>(hash.constData())),
                               static_cast<ULONG>(hash.size()), reinterpret_cast<PUCHAR>(sig.data()),
                               static_cast<ULONG>(sig.size()), BCRYPT_PAD_PKCS1);
    BCryptDestroyKey(key);
    BCryptCloseAlgorithmProvider(alg, 0);
    if (st != 0) { // only STATUS_SUCCESS counts
        setErr(err, QStringLiteral("signature mismatch"));
        return false;
    }
    return true;
#elif defined(Q_OS_MACOS)
    const QByteArray der = rsaPublicKeyPkcs1Der(n, e);
    CFDataRef keyData = CFDataCreate(kCFAllocatorDefault, reinterpret_cast<const UInt8 *>(der.constData()),
                                     static_cast<CFIndex>(der.size()));
    CFMutableDictionaryRef attrs = CFDictionaryCreateMutable(kCFAllocatorDefault, 0,
                                                             &kCFTypeDictionaryKeyCallBacks,
                                                             &kCFTypeDictionaryValueCallBacks);
    CFDictionarySetValue(attrs, kSecAttrKeyType, kSecAttrKeyTypeRSA);
    CFDictionarySetValue(attrs, kSecAttrKeyClass, kSecAttrKeyClassPublic);
    CFErrorRef cfErr = nullptr;
    SecKeyRef key = SecKeyCreateWithData(keyData, attrs, &cfErr);
    CFRelease(attrs);
    CFRelease(keyData);
    if (!key) {
        if (cfErr)
            CFRelease(cfErr);
        setErr(err, QStringLiteral("key import failed"));
        return false;
    }
    CFDataRef msg = CFDataCreate(kCFAllocatorDefault, reinterpret_cast<const UInt8 *>(signingInput.constData()),
                                 static_cast<CFIndex>(signingInput.size()));
    CFDataRef sigData = CFDataCreate(kCFAllocatorDefault, reinterpret_cast<const UInt8 *>(sig.constData()),
                                     static_cast<CFIndex>(sig.size()));
    cfErr = nullptr;
    const Boolean ok = SecKeyVerifySignature(key, kSecKeyAlgorithmRSASignatureMessagePKCS1v15SHA256, msg,
                                             sigData, &cfErr);
    if (cfErr)
        CFRelease(cfErr);
    CFRelease(sigData);
    CFRelease(msg);
    CFRelease(key);
    if (!ok) {
        setErr(err, QStringLiteral("signature mismatch"));
        return false;
    }
    return true;
#else
    Q_UNUSED(signingInput);
    setErr(err, QStringLiteral("RSA verification is not available on this system"));
    return false;
#endif
}

KeyResult verifySignature(const Jwt &jwt, const QList<Jwk> &keys, QString *err)
{
    if (!rsaAvailable()) {
        setErr(err, QStringLiteral("unavailable"));
        return KeyResult::Unavailable;
    }
    if (!jwt.ok || jwt.header.value(QStringLiteral("alg")).toString() != QLatin1String("RS256")) {
        setErr(err, QStringLiteral("alg"));
        return KeyResult::BadSignature;
    }
    const QString kid = jwt.header.value(QStringLiteral("kid")).toString();
    if (kid.isEmpty()) {
        setErr(err, QStringLiteral("kid missing"));
        return KeyResult::BadSignature;
    }
    // kid is not required to be unique in a JWKS (e.g. an RSA and an EC key, or a key
    // during rotation): every key with the matching kid is tried, and any suitable one
    // that verifies is enough.
    bool kidSeen = false;
    bool suitableTried = false;
    for (const Jwk &k : keys) {
        if (k.kid != kid)
            continue;
        kidSeen = true;
        if (k.kty != QLatin1String("RSA") || (!k.use.isEmpty() && k.use != QLatin1String("sig"))
            || (!k.alg.isEmpty() && k.alg != QLatin1String("RS256")) || bitLength(k.n) < 2048)
            continue;
        suitableTried = true;
        if (verifyRs256(jwt.signingInput, jwt.signature, k.n, k.e, err))
            return KeyResult::Ok;
    }
    if (suitableTried) {
        setErr(err, QStringLiteral("signature"));
        return KeyResult::BadSignature;
    }
    if (kidSeen) {
        setErr(err, QStringLiteral("unsuitable key"));
        return KeyResult::BadKey;
    }
    setErr(err, QStringLiteral("unknown kid"));
    return KeyResult::UnknownKid;
}

ClaimError checkClaims(const QJsonObject &header, const QJsonObject &payload, const Expect &expect)
{
    if (header.value(QStringLiteral("alg")).toString() != QLatin1String("RS256"))
        return ClaimError::Alg;
    if (header.value(QStringLiteral("kid")).toString().isEmpty())
        return ClaimError::MissingKid;
    if (expect.issuer.isEmpty() || payload.value(QStringLiteral("iss")).toString() != expect.issuer)
        return ClaimError::Issuer;

    const QJsonValue aud = payload.value(QStringLiteral("aud"));
    int audCount = 0;
    bool audOk = false;
    if (aud.isString()) {
        audCount = 1;
        audOk = !expect.audience.isEmpty() && aud.toString() == expect.audience;
    } else if (aud.isArray()) {
        const QJsonArray a = aud.toArray();
        audCount = static_cast<int>(a.size());
        for (const QJsonValue &v : a)
            audOk = audOk || (!expect.audience.isEmpty() && v.toString() == expect.audience);
    }
    if (!audOk)
        return ClaimError::Audience;
    const QJsonValue azp = payload.value(QStringLiteral("azp"));
    if ((audCount > 1 && azp.toString() != expect.audience)
        || (!azp.isUndefined() && azp.toString() != expect.audience))
        return ClaimError::Azp;

    const qint64 now = expect.now.toSecsSinceEpoch();
    bool hasExp = false, hasIat = false;
    const qint64 exp = numericClaim(payload, QStringLiteral("exp"), &hasExp);
    const qint64 iat = numericClaim(payload, QStringLiteral("iat"), &hasIat);
    if (!hasExp || now > exp + expect.skewSecs)
        return ClaimError::Expired;
    if (!hasIat || iat > now + expect.skewSecs)
        return ClaimError::IatFuture;

    // Every ID token this app accepts answers its own sign-in request, which always carries
    // a nonce: a missing expectation is a caller bug and fails rather than skipping the
    // replay check.
    {
        const QByteArray got = payload.value(QStringLiteral("nonce")).toString().toUtf8();
        const QByteArray want = expect.nonce.toUtf8();
        if (want.isEmpty())
            return ClaimError::Nonce;
        unsigned char diff = got.size() == want.size() ? 0 : 1;
        for (qsizetype i = 0; i < got.size() && i < want.size(); ++i)
            diff |= static_cast<unsigned char>(got.at(i) ^ want.at(i));
        if (diff != 0)
            return ClaimError::Nonce;
    }
    if (payload.value(QStringLiteral("sub")).toString().isEmpty())
        return ClaimError::MissingSub;
    return ClaimError::None;
}

} // namespace JwtVerify
