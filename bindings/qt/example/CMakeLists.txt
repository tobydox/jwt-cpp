find_package(Qt6 6.5 REQUIRED COMPONENTS Quick QuickControls2)

# Executable – Main.qml lives in its own "JwtApp" module so the app can be
# loaded with engine.loadFromModule("JwtApp", "Main").
qt_add_executable(jwt_qml_example main.cpp)

qt_add_qml_module(jwt_qml_example
    URI JwtApp
    VERSION 1.0
    QML_FILES Main.qml
    NO_RESOURCE_TARGET_ALIAS
)

# Link against the JwtVerifier backing library created by the parent
# qt_add_qml_module(JwtVerifier ...) call.  That target carries all the
# jwt-cpp / OpenSSL / Qt6::Qml transitive dependencies already.
target_link_libraries(jwt_qml_example PRIVATE
    JwtVerifier
    JwtVerifierplugin
    Qt6::Quick
    Qt6::QuickControls2
)
