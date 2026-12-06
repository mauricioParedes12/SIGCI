#pragma once
#include <QSqlDatabase>
#include <QVariantList>
#include <QVariantMap>
#include <QString>
#include <QtGlobal>

class InventarioRepository {
    QSqlDatabase db;
public:
    explicit InventarioRepository(QSqlDatabase database);
    QVariantList productos() const;
    QVariantList categorias() const;
    QVariantList proveedores() const;
    void guardarProducto(int id, const QString& codigo, const QString& nombre,
        const QString& descripcion, qint64 precio, int minimo, int categoria, int proveedor);
    void cambiarActivo(int id, bool activo);
    void guardarCategoria(int id, const QString& nombre, const QString& descripcion);
    void guardarProveedor(int id, const QString& nombre, const QString& ruc,
        const QString& telefono, const QString& correo, const QString& direccion);
};
