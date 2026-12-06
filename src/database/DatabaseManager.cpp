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
    return inicializarEsquema(database, errorMessage);
}

bool DatabaseManager::inicializarEsquema(QSqlDatabase database, QString& errorMessage) {
    errorMessage.clear();
    QSqlQuery query(database);

    if (!query.exec("PRAGMA foreign_keys = ON")) {
        errorMessage = query.lastError().text();
        return false;
    }

    query.finish();
    if (!database.transaction()) {
        errorMessage = database.lastError().text();
        return false;
    }

    const char* statements[] = {

        R"(
            CREATE TABLE IF NOT EXISTS app_metadata (
                clave TEXT PRIMARY KEY,
                valor TEXT NOT NULL
            )
        )",

        R"(
            CREATE TABLE IF NOT EXISTS categorias (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                nombre TEXT NOT NULL UNIQUE
                    CHECK(length(trim(nombre)) > 0),
                descripcion TEXT NOT NULL DEFAULT ''
            )
        )",

        R"(
            CREATE TABLE IF NOT EXISTS proveedores (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                nombre TEXT NOT NULL
                    CHECK(length(trim(nombre)) > 0),
                ruc TEXT NOT NULL UNIQUE
                    CHECK(length(ruc) = 11
                        AND ruc NOT GLOB '*[^0-9]*'),
                telefono TEXT NOT NULL DEFAULT '',
                correo TEXT NOT NULL DEFAULT '',
                direccion TEXT NOT NULL DEFAULT ''
            )
        )",

        R"(
            CREATE TABLE IF NOT EXISTS productos (
                id INTEGER PRIMARY KEY AUTOINCREMENT,

                codigo TEXT NOT NULL UNIQUE
                    CHECK(length(trim(codigo)) > 0),

                nombre TEXT NOT NULL
                    CHECK(length(trim(nombre)) > 0),

                descripcion TEXT NOT NULL DEFAULT '',

                precio_centimos INTEGER NOT NULL
                    CHECK(precio_centimos >= 0),

                stock_actual INTEGER NOT NULL DEFAULT 0
                    CHECK(stock_actual BETWEEN 0 AND 2147483647),

                stock_minimo INTEGER NOT NULL DEFAULT 0
                    CHECK(stock_minimo BETWEEN 0 AND 2147483647),

                categoria_id INTEGER NOT NULL,
                proveedor_id INTEGER NOT NULL,

                activo INTEGER NOT NULL DEFAULT 1
                    CHECK(activo IN (0, 1)),

                FOREIGN KEY(categoria_id)
                    REFERENCES categorias(id)
                    ON DELETE RESTRICT,

                FOREIGN KEY(proveedor_id)
                    REFERENCES proveedores(id)
                    ON DELETE RESTRICT
            )
        )",

        R"(
            CREATE INDEX IF NOT EXISTS
            idx_productos_nombre
            ON productos(nombre)
        )",

        R"(
            CREATE TABLE IF NOT EXISTS movimientos (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                producto_id INTEGER NOT NULL REFERENCES productos(id) ON DELETE RESTRICT,
                tipo TEXT NOT NULL CHECK(tipo IN ('ENTRADA','SALIDA','AJUSTE')),
                cantidad INTEGER NOT NULL CHECK(cantidad BETWEEN 0 AND 2147483647),
                stock_anterior INTEGER NOT NULL CHECK(stock_anterior BETWEEN 0 AND 2147483647),
                stock_final INTEGER NOT NULL CHECK(stock_final BETWEEN 0 AND 2147483647),
                fecha TEXT NOT NULL DEFAULT (strftime('%Y-%m-%dT%H:%M:%fZ','now')),
                observacion TEXT NOT NULL DEFAULT '',
                CHECK((tipo='ENTRADA' AND cantidad>0 AND stock_final=stock_anterior+cantidad)
                    OR (tipo='SALIDA' AND cantidad>0 AND stock_final=stock_anterior-cantidad)
                    OR (tipo='AJUSTE' AND cantidad=stock_final AND stock_final<>stock_anterior
                        AND length(trim(observacion))>0))
            )
        )",

        R"(
            CREATE INDEX IF NOT EXISTS idx_movimientos_producto
            ON movimientos(producto_id,id)
        )",

        R"(
            INSERT INTO movimientos(producto_id,tipo,cantidad,stock_anterior,stock_final,observacion)
            SELECT p.id,'AJUSTE',p.stock_actual,0,p.stock_actual,'Saldo inicial de migracion'
            FROM productos p WHERE p.stock_actual>0
                AND NOT EXISTS (SELECT 1 FROM movimientos m WHERE m.producto_id=p.id)
                AND NOT EXISTS (SELECT 1 FROM app_metadata WHERE clave='schema_version' AND valor='3')
        )",

        R"(
            INSERT INTO app_metadata (clave, valor)
            VALUES ('schema_version', '3')
            ON CONFLICT(clave) DO UPDATE SET valor=excluded.valor
        )",

        R"(
            INSERT INTO app_metadata (clave, valor)
            VALUES ('version', '0.4.0')
            ON CONFLICT(clave)
            DO UPDATE SET valor = excluded.valor
        )"
    };

    for (const char* statement : statements) {
        if (!query.exec(QString::fromUtf8(statement))) {
            errorMessage = query.lastError().text();

            query.finish();
            database.rollback();

            return false;
        }
    }

    query.finish();

    if (!database.commit()) {
        errorMessage = database.lastError().text();
        database.rollback();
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
