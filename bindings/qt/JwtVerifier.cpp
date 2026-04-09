#include "JwtVerifier.h"

// jwt-cpp uses picojson by default (always available)
#ifndef JWT_DISABLE_PICOJSON
#ifndef PICOJSON_USE_INT64
#define PICOJSON_USE_INT64
#endif
#endif

#include <jwt-cpp/jwt.h>

#include <QDateTime>
#include <QString>
#include <QStringList>
#include <QVariantMap>

#include <stdexcept>
#include <string>

// ---------------------------------------------------------------------------
// Internal helpers
// ---------------------------------------------------------------------------
namespace {

using jwt_traits = jwt::traits::kazuho_picojson;
using decoded_t  = jwt::decoded_jwt<jwt_traits>;
using verifier_t = jwt::verifier<jwt::default_clock, jwt_traits>;

/// Convert a picojson value to a QVariant so it can be surfaced to QML.
QVariant picojsonToVariant(const picojson::value& v) {
    if (v.is<picojson::null>())  return {};
    if (v.is<bool>())            return v.get<bool>();
    if (v.is<int64_t>())         return static_cast<qlonglong>(v.get<int64_t>());
    if (v.is<double>())          return v.get<double>();
    if (v.is<std::string>())     return QString::fromStdString(v.get<std::string>());
    if (v.is<picojson::array>()) {
        QVariantList list;
        for (const auto& item : v.get<picojson::array>())
            list.append(picojsonToVariant(item));
        return list;
    }
    if (v.is<picojson::object>()) {
        QVariantMap map;
        for (const auto& [k, val] : v.get<picojson::object>())
            map.insert(QString::fromStdString(k), picojsonToVariant(val));
        return map;
    }
    return {};
}

/// Convert a JWT claim map to a QVariantMap.
QVariantMap claimsToVariantMap(const std::map<std::string, jwt::basic_claim<jwt_traits>>& claims) {
    QVariantMap result;
    for (const auto& [key, claim] : claims)
        result.insert(QString::fromStdString(key), picojsonToVariant(claim.to_json()));
    return result;
}

/// Convert a std::chrono time_point to a QDateTime.
QDateTime dateToQDateTime(const jwt::date& d) {
    auto secs = std::chrono::duration_cast<std::chrono::seconds>(d.time_since_epoch()).count();
    return QDateTime::fromSecsSinceEpoch(secs, QTimeZone::UTC);
}

/// Build an error result map.
QVariantMap makeError(const QString& msg) {
    return {{"ok", false}, {"error", msg}};
}

/// Select and add an algorithm to a verifier based on the 'alg' header claim
/// and the supplied key material.
void addAlgorithm(verifier_t& verifier,
                  const std::string& alg,
                  const std::string& pubKeyPem,
                  const std::string& secret) {
    // RSA algorithms
    if (alg == "RS256") { verifier.allow_algorithm(jwt::algorithm::rs256(pubKeyPem, "", "", "")); return; }
    if (alg == "RS384") { verifier.allow_algorithm(jwt::algorithm::rs384(pubKeyPem, "", "", "")); return; }
    if (alg == "RS512") { verifier.allow_algorithm(jwt::algorithm::rs512(pubKeyPem, "", "", "")); return; }

    // RSA-PSS algorithms
    if (alg == "PS256") { verifier.allow_algorithm(jwt::algorithm::ps256(pubKeyPem, "", "", "")); return; }
    if (alg == "PS384") { verifier.allow_algorithm(jwt::algorithm::ps384(pubKeyPem, "", "", "")); return; }
    if (alg == "PS512") { verifier.allow_algorithm(jwt::algorithm::ps512(pubKeyPem, "", "", "")); return; }

    // ECDSA algorithms
    if (alg == "ES256") { verifier.allow_algorithm(jwt::algorithm::es256(pubKeyPem, "", "", "")); return; }
    if (alg == "ES384") { verifier.allow_algorithm(jwt::algorithm::es384(pubKeyPem, "", "", "")); return; }
    if (alg == "ES512") { verifier.allow_algorithm(jwt::algorithm::es512(pubKeyPem, "", "", "")); return; }

    // HMAC algorithms
    if (alg == "HS256") { verifier.allow_algorithm(jwt::algorithm::hs256(secret)); return; }
    if (alg == "HS384") { verifier.allow_algorithm(jwt::algorithm::hs384(secret)); return; }
    if (alg == "HS512") { verifier.allow_algorithm(jwt::algorithm::hs512(secret)); return; }

    throw std::invalid_argument("Unsupported algorithm: " + alg);
}

} // anonymous namespace

// ---------------------------------------------------------------------------
// JwtVerifier
// ---------------------------------------------------------------------------

JwtVerifier::JwtVerifier(QObject* parent) : QObject(parent) {}

// static
JwtVerifier* JwtVerifier::create(QQmlEngine* engine, QJSEngine* jsEngine) {
    Q_UNUSED(engine)
    Q_UNUSED(jsEngine)
    return new JwtVerifier();
}

QVariantMap JwtVerifier::verify(const QString& token,
                                const QString& publicKeyPem,
                                const QVariantMap& options) const {
    try {
        // 1. Decode (parse) the token – may throw on malformed input
        const auto decoded = jwt::decode<jwt_traits>(token.toStdString());

        // 2. Determine which algorithm to use
        const std::string alg = options.contains("algorithm")
            ? options.value("algorithm").toString().toUpper().toStdString()
            : decoded.get_algorithm();

        const std::string pubPem = publicKeyPem.toStdString();
        const std::string secret = options.value("secret").toString().toStdString();

        // 3. Build verifier
        auto verifier = jwt::verify<jwt::default_clock, jwt_traits>({});
        addAlgorithm(verifier, alg, pubPem, secret);

        // Optional claim verification
        if (options.contains("issuer"))
            verifier.with_issuer(options.value("issuer").toString().toStdString());
        if (options.contains("subject"))
            verifier.with_subject(options.value("subject").toString().toStdString());
        if (options.contains("audience"))
            verifier.with_audience(options.value("audience").toString().toStdString());

        // 4. Verify signature and claims – throws on failure
        verifier.verify(decoded);

        // 5. Build success result
        QVariantMap result;
        result["ok"]        = true;
        result["error"]     = QString{};
        result["algorithm"] = QString::fromStdString(alg);

        if (decoded.has_type())
            result["type"] = QString::fromStdString(decoded.get_type());

        // Standard claims – only add if present to avoid exceptions
        if (decoded.has_issuer())
            result["issuer"]    = QString::fromStdString(decoded.get_issuer());
        if (decoded.has_subject())
            result["subject"]   = QString::fromStdString(decoded.get_subject());
        if (decoded.has_audience()) {
            const auto aud = decoded.get_audience();
            QStringList audList;
            for (const auto& a : aud)
                audList << QString::fromStdString(a);
            result["audience"]  = audList;
        }
        if (decoded.has_id())
            result["jwtId"]     = QString::fromStdString(decoded.get_id());
        if (decoded.has_issued_at())
            result["issuedAt"]  = dateToQDateTime(decoded.get_issued_at());
        if (decoded.has_expires_at())
            result["expiresAt"] = dateToQDateTime(decoded.get_expires_at());
        if (decoded.has_not_before())
            result["notBefore"] = dateToQDateTime(decoded.get_not_before());

        // Full header / payload maps
        result["header"] = claimsToVariantMap(decoded.get_header_claims());
        result["claims"] = claimsToVariantMap(decoded.get_payload_claims());

        return result;

    } catch (const std::exception& e) {
        return makeError(QString::fromStdString(e.what()));
    } catch (...) {
        return makeError(QStringLiteral("Unknown error during JWT verification"));
    }
}
