import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import Jwt 1.0

ApplicationWindow {
    id: root
    visible: true
    width: 700
    height: 580
    title: "JWT Verifier Example"

    // Sample RSA public key (matches the key used in jwt-cpp's own examples)
    readonly property string samplePublicKey: "-----BEGIN PUBLIC KEY-----\n" +
        "MIIBIjANBgkqhkiG9w0BAQEFAAOCAQ8AMIIBCgKCAQEAuGbXWiK3dQTyCbX5xdE4\n" +
        "yCuYp0AF2d15Qq1JSXT/lx8CEcXb9RbDddl8jGDv+spi5qPa8qEHiK7FwV2KpRE9\n" +
        "83wGPnYsAm9BxLFb4YrLYcDFOIGULuk2FtrPS512Qea1bXASuvYXEpQNpGbnTGVs\n" +
        "WXI9C+yjHztqyL2h8P6mlThPY9E9ue2fCqdgixfTFIF9Dm4SLHbphUS2iw7w1JgT\n" +
        "69s7of9+I9l5lsJ9cozf1rxrXX4V1u/SotUuNB3Fp8oB4C1fLBEhSlMcUJirz1E8\n" +
        "AziMCxS+VrRPDM+zfvpIJg3JljAh3PJHDiLu902v9w+Iplu1WyoB2aPfitxEhRN0\n" +
        "YwIDAQAB\n" +
        "-----END PUBLIC KEY-----"

    // Sample token signed with the matching private key (no expiry claim)
    readonly property string sampleToken:
        "eyJhbGciOiJSUzI1NiIsInR5cCI6IkpXUyJ9.eyJpc3MiOiJhdXRoMCJ9." +
        "VA2i1ui1cnoD6I3wnji1WAVCf29EekysvevGrT2GXqK1dDMc8" +
        "HAZCTQxa1Q8NppnpYV-hlqxh-X3Bb0JOePTGzjynpNZoJh2aHZD-" +
        "GKpZt7OO1Zp8AFWPZ3p8Cahq8536fD8RiBES9jRsvChZvOqA7gMcFc4" +
        "YD0iZhNIcI7a654u5yPYyTlf5kjR97prCf_OXWRn-bYY74zna4p_bP9oWCL4BkaoRcMxi-" +
        "IR7kmVcCnvbYqyIrKloXP2qPO442RBGqU7Ov9" +
        "sGQxiVqtRHKXZR9RbfvjrErY1KGiCp9M5i2bsUHadZEY44FE2jiOmx-" +
        "uc2z5c05CCXqVSpfCjWbh9gQ"

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 12
        spacing: 8

        Label { text: "JWT Token:"; font.bold: true }
        TextArea {
            id: tokenInput
            Layout.fillWidth: true
            Layout.preferredHeight: 120
            placeholderText: "Paste JWT here…"
            text: root.sampleToken
            wrapMode: TextArea.Wrap
            font.family: "monospace"
        }

        Label { text: "Public Key (PEM):"; font.bold: true }
        TextArea {
            id: pemInput
            Layout.fillWidth: true
            Layout.preferredHeight: 120
            placeholderText: "-----BEGIN PUBLIC KEY-----\n…\n-----END PUBLIC KEY-----"
            text: root.samplePublicKey
            wrapMode: TextArea.Wrap
            font.family: "monospace"
        }

        RowLayout {
            Button {
                text: "Verify"
                onClicked: {
                    var result = JwtVerifier.verify(tokenInput.text, pemInput.text)
                    if (result.ok) {
                        resultLabel.color = "green"
                        var lines = ["✓ Token is VALID"]
                        if (result.issuer)    lines.push("  issuer:    " + result.issuer)
                        if (result.subject)   lines.push("  subject:   " + result.subject)
                        if (result.audience)  lines.push("  audience:  " + result.audience.join(", "))
                        if (result.expiresAt) lines.push("  expiresAt: " + result.expiresAt)
                        if (result.issuedAt)  lines.push("  issuedAt:  " + result.issuedAt)
                        resultLabel.text = lines.join("\n")
                    } else {
                        resultLabel.color = "red"
                        resultLabel.text = "✗ Verification FAILED\n  " + result.error
                    }
                }
            }
            Button {
                text: "Load sample"
                onClicked: {
                    tokenInput.text = root.sampleToken
                    pemInput.text   = root.samplePublicKey
                    resultLabel.text = ""
                }
            }
        }

        Label {
            id: resultLabel
            Layout.fillWidth: true
            text: ""
            wrapMode: Text.Wrap
            font.family: "monospace"
        }
    }
}
