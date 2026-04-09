#include "../JwtVerifier.h"

#include <QTest>
#include <QDateTime>
#include <QStringList>
#include <QVariantMap>

// ---------------------------------------------------------------------------
// Keys / tokens used across tests
//
// The public/private key pair and sample token are taken directly from the
// jwt-cpp own examples (see example/rsa-create.cpp, example/rsa-verify.cpp).
// ---------------------------------------------------------------------------

// clang-format off
static const char RSA_PUB_KEY[] =
    "-----BEGIN PUBLIC KEY-----\n"
    "MIIBIjANBgkqhkiG9w0BAQEFAAOCAQ8AMIIBCgKCAQEAuGbXWiK3dQTyCbX5xdE4\n"
    "yCuYp0AF2d15Qq1JSXT/lx8CEcXb9RbDddl8jGDv+spi5qPa8qEHiK7FwV2KpRE9\n"
    "83wGPnYsAm9BxLFb4YrLYcDFOIGULuk2FtrPS512Qea1bXASuvYXEpQNpGbnTGVs\n"
    "WXI9C+yjHztqyL2h8P6mlThPY9E9ue2fCqdgixfTFIF9Dm4SLHbphUS2iw7w1JgT\n"
    "69s7of9+I9l5lsJ9cozf1rxrXX4V1u/SotUuNB3Fp8oB4C1fLBEhSlMcUJirz1E8\n"
    "AziMCxS+VrRPDM+zfvpIJg3JljAh3PJHDiLu902v9w+Iplu1WyoB2aPfitxEhRN0\n"
    "YwIDAQAB\n"
    "-----END PUBLIC KEY-----";

// Signed with the matching RSA private key, payload: {"iss":"auth0"}
// (No expiry so the token does not become stale.)
static const char VALID_RS256_TOKEN[] =
    "eyJhbGciOiJSUzI1NiIsInR5cCI6IkpXUyJ9.eyJpc3MiOiJhdXRoMCJ9."
    "VA2i1ui1cnoD6I3wnji1WAVCf29EekysvevGrT2GXqK1dDMc8"
    "HAZCTQxa1Q8NppnpYV-hlqxh-X3Bb0JOePTGzjynpNZoJh2aHZD-"
    "GKpZt7OO1Zp8AFWPZ3p8Cahq8536fD8RiBES9jRsvChZvOqA7gMcFc4"
    "YD0iZhNIcI7a654u5yPYyTlf5kjR97prCf_OXWRn-bYY74zna4p_bP9oWCL4BkaoRcMxi-"
    "IR7kmVcCnvbYqyIrKloXP2qPO442RBGqU7Ov9"
    "sGQxiVqtRHKXZR9RbfvjrErY1KGiCp9M5i2bsUHadZEY44FE2jiOmx-"
    "uc2z5c05CCXqVSpfCjWbh9gQ";
// clang-format on

class TstJwtVerifier : public QObject {
    Q_OBJECT

private slots:
    // ------------------------------------------------------------------
    // Basic happy path
    // ------------------------------------------------------------------
    void test_validToken_returnsOk() {
        JwtVerifier v;
        const auto result = v.verify(VALID_RS256_TOKEN, RSA_PUB_KEY);

        QCOMPARE(result.value("ok").toBool(), true);
        QVERIFY(result.value("error").toString().isEmpty());
    }

    void test_validToken_containsIssuer() {
        JwtVerifier v;
        const auto result = v.verify(VALID_RS256_TOKEN, RSA_PUB_KEY);

        QCOMPARE(result.value("issuer").toString(), QStringLiteral("auth0"));
    }

    void test_validToken_containsAlgorithm() {
        JwtVerifier v;
        const auto result = v.verify(VALID_RS256_TOKEN, RSA_PUB_KEY);

        QCOMPARE(result.value("algorithm").toString(), QStringLiteral("RS256"));
    }

    void test_validToken_containsHeaderAndClaims() {
        JwtVerifier v;
        const auto result = v.verify(VALID_RS256_TOKEN, RSA_PUB_KEY);

        QVERIFY(result.contains("header"));
        QVERIFY(result.contains("claims"));
        const auto claims = result.value("claims").toMap();
        QCOMPARE(claims.value("iss").toString(), QStringLiteral("auth0"));
    }

    // ------------------------------------------------------------------
    // Issuer validation via options
    // ------------------------------------------------------------------
    void test_correctIssuerOption_passes() {
        JwtVerifier v;
        const auto result = v.verify(VALID_RS256_TOKEN, RSA_PUB_KEY,
                                     {{"issuer", "auth0"}});
        QCOMPARE(result.value("ok").toBool(), true);
    }

    void test_wrongIssuerOption_fails() {
        JwtVerifier v;
        const auto result = v.verify(VALID_RS256_TOKEN, RSA_PUB_KEY,
                                     {{"issuer", "not-auth0"}});
        QCOMPARE(result.value("ok").toBool(), false);
        QVERIFY(!result.value("error").toString().isEmpty());
    }

    // ------------------------------------------------------------------
    // Invalid / malformed tokens
    // ------------------------------------------------------------------
    void test_emptyToken_returnsError() {
        JwtVerifier v;
        const auto result = v.verify(QString{}, RSA_PUB_KEY);

        QCOMPARE(result.value("ok").toBool(), false);
        QVERIFY(!result.value("error").toString().isEmpty());
    }

    void test_malformedToken_returnsError() {
        JwtVerifier v;
        const auto result = v.verify(QStringLiteral("not.a.jwt"), RSA_PUB_KEY);

        QCOMPARE(result.value("ok").toBool(), false);
        QVERIFY(!result.value("error").toString().isEmpty());
    }

    void test_tamperedSignature_returnsError() {
        JwtVerifier v;
        // Replace the last few characters so the signature is invalid
        QString tampered = QString(VALID_RS256_TOKEN);
        tampered.chop(4);
        tampered += "XXXX";

        const auto result = v.verify(tampered, RSA_PUB_KEY);
        QCOMPARE(result.value("ok").toBool(), false);
        QVERIFY(!result.value("error").toString().isEmpty());
    }

    void test_wrongPublicKey_returnsError() {
        JwtVerifier v;
        // Generate a different (unrelated) RSA public key string
        static const char OTHER_PUB_KEY[] =
            "-----BEGIN PUBLIC KEY-----\n"
            "MFwwDQYJKoZIhvcNAQEBBQADSwAwSAJBALRiMLAHudeSA/xKl1oFnTnHbXMnzuLh\n"
            "cYHpuO3zSYQXD3wy5yGhBGNJ8FvHNNlDaX7sBMqLh/pEBBXqEhqaJaECAwEAAQ==\n"
            "-----END PUBLIC KEY-----";

        const auto result = v.verify(VALID_RS256_TOKEN, OTHER_PUB_KEY);
        QCOMPARE(result.value("ok").toBool(), false);
        QVERIFY(!result.value("error").toString().isEmpty());
    }

    void test_invalidPem_returnsError() {
        JwtVerifier v;
        const auto result = v.verify(VALID_RS256_TOKEN,
                                     QStringLiteral("not-a-pem-key"));
        QCOMPARE(result.value("ok").toBool(), false);
        QVERIFY(!result.value("error").toString().isEmpty());
    }

    // ------------------------------------------------------------------
    // Unsupported / mismatched algorithm option
    // ------------------------------------------------------------------
    void test_unknownAlgorithmOption_returnsError() {
        JwtVerifier v;
        const auto result = v.verify(VALID_RS256_TOKEN, RSA_PUB_KEY,
                                     {{"algorithm", "XX999"}});
        QCOMPARE(result.value("ok").toBool(), false);
        QVERIFY(!result.value("error").toString().isEmpty());
    }
};

QTEST_MAIN(TstJwtVerifier)
#include "tst_jwtverifier.moc"
