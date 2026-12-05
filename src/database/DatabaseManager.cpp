#include "database/DatabaseManager.hpp"

#include <QDir>
#include <QSqlError>
#include <QSqlQuery>
#include <QStandardPaths>

DatabaseManager::~DatabaseManager() {
    disconnect();
}

bool DatabaseManager::connect() {
    if (isConnected()) {
        return true;
    }

    errorMessage.clear();
    disconnect();

    if (!QSqlDatabase::isDriverAvailable("QSQLITE")) {
        errorMessage =
            "El controlador QSQLITE no esta disponible.";

        return false;
    }

    const QString dataPath =
        QStandardPaths::writableLocation(
            QStandardPaths::AppLocalDataLocation
        );

    if (dataPath.isEmpty() || !QDir().mkpath(dataPath)) {
        errorMessage =
            "No se pudo crear la carpeta de datos.";

        return false;
    }

    database = QSqlDatabase::addDatabase(
        "QSQLITE",
        "sigci_connection"
    );

    database.setDatabaseName(
        QDir(dataPath).filePath("sigci.db")
    );

    if (!database.open()) {
        errorMessage = database.lastError().text();

        disconnect();
        return false;
    }

    if (!initialize()) {
        disconnect();
        return false;
    }

    return true;
}

bool DatabaseManager::initialize() {
    QSqlQuery query(database);

    if (!query.exec("PRAGMA foreign_keys = ON")) {
        errorMessage = query.lastError().text();
        return false;
    }

    if (!query.exec(R"(
        CREATE TABLE IF NOT EXISTS app_metadata (
            clave TEXT PRIMARY KEY,
            valor TEXT NOT NULL
        )
    )")) {
        errorMessage = query.lastError().text();
        return false;
    }

    if (!query.exec(R"(
        INSERT OR IGNORE INTO app_metadata
        (clave, valor)
        VALUES ('version', '0.1.0')
    )")) {
        errorMessage = query.lastError().text();
        return false;
    }

    return true;
}

void DatabaseManager::disconnect() {
    if (!database.isValid()) {
        return;
    }

    const QString connectionName =
        database.connectionName();

    database.close();
    database = QSqlDatabase();

    QSqlDatabase::removeDatabase(connectionName);
}

bool DatabaseManager::isConnected() const {
    return database.isValid() && database.isOpen();
}

QString DatabaseManager::getError() const {
    return errorMessage;
}

QString DatabaseManager::getDatabasePath() const {
    return database.databaseName();
}
