#pragma once

#include <QQmlEngineExtensionPlugin>

// This class exists to satisfy the Q_PLUGIN_METADATA requirement.
// Type registration is handled automatically by the QML_ELEMENT /
// QML_SINGLETON macros in JwtVerifier.h via qt6_add_qml_module.
class JwtQmlPlugin : public QQmlEngineExtensionPlugin {
    Q_OBJECT
    Q_PLUGIN_METADATA(IID QQmlEngineExtensionInterface_iid)
};
