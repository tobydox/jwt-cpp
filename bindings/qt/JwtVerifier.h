#pragma once

#include <QObject>
#include <QVariantMap>
#include <QtQml/qqml.h>

class QQmlEngine;
class QJSEngine;

/**
 * \brief Qt/QML wrapper around jwt-cpp for verifying JSON Web Tokens.
 *
 * Registered as a QML singleton under the \c Jwt module so callers can write:
 *
 * \code{.qml}
 *   import Jwt 1.0
 *   // ...
 *   var result = JwtVerifier.verify(tokenString, publicKeyPem)
 *   if (result.ok) {
 *       console.log("issuer:", result.issuer)
 *   } else {
 *       console.log("error:", result.error)
 *   }
 * \endcode
 *
 * The \p options map may contain the following optional keys to enable
 * additional claim validation:
 *   - \c "issuer"    (string)  – expected value of the \c iss claim
 *   - \c "subject"   (string)  – expected value of the \c sub claim
 *   - \c "audience"  (string)  – expected value present in the \c aud claim
 *   - \c "algorithm" (string)  – force a specific algorithm (RS256, RS384,
 *                                RS512, ES256, ES384, ES512, PS256, PS384,
 *                                PS512, HS256, HS384, HS512). When omitted
 *                                the algorithm is inferred from the token
 *                                header.
 *   - \c "secret"    (string)  – HMAC shared secret (required for HS* algs)
 */
class JwtVerifier : public QObject {
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

public:
    /**
     * \brief QML singleton factory – called by the QML engine.
     *
     * QML singletons marked with QML_SINGLETON are constructed via this
     * static method when the engine first accesses the type.
     */
    static JwtVerifier* create(QQmlEngine* engine, QJSEngine* jsEngine);

    explicit JwtVerifier(QObject* parent = nullptr);

    /**
     * \brief Verify \p token using \p publicKeyPem (PEM-encoded public key or
     *        X.509 certificate).
     *
     * \param token        The compact JWT string (header.payload.signature).
     * \param publicKeyPem PEM-encoded RSA / EC public key or X.509 certificate.
     *                     Ignored for HMAC algorithms (pass empty string and
     *                     supply \c "secret" in \p options instead).
     * \param options      Optional validation overrides (see class-level docs).
     * \return A QVariantMap with at minimum:
     *   - \c ok     (bool)   – true on success
     *   - \c error  (string) – non-empty on failure
     *   On success the map also contains:
     *   - \c algorithm  (string)
     *   - \c type       (string)
     *   - \c issuer     (string, if present)
     *   - \c subject    (string, if present)
     *   - \c audience   (QStringList, if present)
     *   - \c jwtId      (string, if present)
     *   - \c issuedAt   (QDateTime, if present)
     *   - \c expiresAt  (QDateTime, if present)
     *   - \c notBefore  (QDateTime, if present)
     *   - \c header     (QVariantMap of all header claims)
     *   - \c claims     (QVariantMap of all payload claims)
     */
    Q_INVOKABLE QVariantMap verify(const QString& token,
                                   const QString& publicKeyPem,
                                   const QVariantMap& options = {}) const;
};
