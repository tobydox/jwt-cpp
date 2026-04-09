#include <QGuiApplication>
#include <QQmlApplicationEngine>

int main(int argc, char* argv[]) {
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;
    // Main.qml is registered in the JwtApp module by qt_add_qml_module().
    // It imports Jwt 1.0 (the JwtVerifier singleton) at runtime.
    engine.loadFromModule("JwtApp", "Main");

    return app.exec();
}
