#pragma once

#include <QSqlDatabase>
#include <QString>

class DatabaseManager {
private:
    QSqlDatabase database;
    QString errorMessage;

    bool initialize();

public:
    DatabaseManager() = default;
    ~DatabaseManager();

    DatabaseManager(const DatabaseManager&) = delete;

    DatabaseManager& operator=(
        const DatabaseManager&
    ) = delete;

    // Compartido por la aplicación y las pruebas con SQLite temporal.
    static bool inicializarEsquema(QSqlDatabase database, QString& errorMessage);
    bool connect();
    void disconnect();

    [[nodiscard]] bool isConnected() const;
    [[nodiscard]] QString getError() const;
    [[nodiscard]] QString getDatabasePath() const;
};
