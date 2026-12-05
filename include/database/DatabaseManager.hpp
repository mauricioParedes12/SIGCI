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

    bool connect();
    void disconnect();

    [[nodiscard]] bool isConnected() const;
    [[nodiscard]] QString getError() const;
    [[nodiscard]] QString getDatabasePath() const;
};
