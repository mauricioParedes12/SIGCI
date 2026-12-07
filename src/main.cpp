#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickStyle>
#include <QVariantMap>
#include <QDebug>
#include <cstdlib>
#include "database/DatabaseManager.hpp"
#include "repositories/InventarioRepository.hpp"
#include "services/InventarioService.hpp"
#include "controllers/InventarioController.hpp"

int main(int argc, char* argv[]) {
    QGuiApplication app(argc, argv);
    app.setApplicationName(app.arguments().contains("--demo") ? "SIGCI-Lab11-Demo" : "SIGCI");
    app.setApplicationVersion("1.0.0");
    app.setOrganizationName("SIGCI");
    QQuickStyle::setStyle("Material");
    DatabaseManager databaseManager;
    if (!databaseManager.connect()) {
        qCritical() << databaseManager.getError(); return EXIT_FAILURE;
    }
    qInfo() << "Base de datos:" << databaseManager.getDatabasePath();
    // La conexión pertenece al gestor; los consumidores se destruyen antes que él.
    InventarioRepository repo(QSqlDatabase::database("sigci_connection", false));
    InventarioService service(repo);
    InventarioController controller(service);
    if (!controller.recargar()) qWarning() << controller.mensaje();
    QQmlApplicationEngine engine;
    engine.setInitialProperties({{"inventory", QVariant::fromValue(static_cast<QObject*>(&controller))}});
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreationFailed, &app,
        [] { QCoreApplication::exit(EXIT_FAILURE); }, Qt::QueuedConnection);
    engine.loadFromModule("SIGCI", "Main");
    return app.exec();
}
