#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickStyle>
#include <QVariantMap>
#include <QDebug>
#include <cstdlib>

#include "database/DatabaseManager.hpp"

int main(int argc, char* argv[])
{
    QGuiApplication app(argc, argv);

    app.setApplicationName("SIGCI");
    app.setApplicationVersion("0.1.0");
    app.setOrganizationName("SIGCI");

    QQuickStyle::setStyle("Material");

    DatabaseManager databaseManager;

    if (!databaseManager.connect()) {
        qCritical() << databaseManager.getError();
        return EXIT_FAILURE;
    }

    qInfo() << "Base de datos:"
        << databaseManager.getDatabasePath();

    QQmlApplicationEngine engine;

    engine.setInitialProperties({
        {"databaseConnected",
         databaseManager.isConnected()}
    });

    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() {
            QCoreApplication::exit(EXIT_FAILURE);
        },
        Qt::QueuedConnection
    );

    engine.loadFromModule("SIGCI", "Main");

    return app.exec();
}
