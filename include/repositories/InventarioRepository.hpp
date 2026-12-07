#pragma once
#include <QSqlDatabase>
#include <QVariantList>
#include <QVariantMap>
#include <QString>
#include <QtGlobal>
#include <functional>

class MovimientoInventario;

class InventarioRepository {
    QSqlDatabase db;
public:
    explicit InventarioRepository(QSqlDatabase database);
    void transaccion(const std::function<void()>& accion);
    QVariantList productos() const;
    QVariantList movimientos() const;
    void registrarMovimiento(int id, const MovimientoInventario& movimiento, const QString& observacion);
    QVariantList categorias() const;
    QVariantList proveedores() const;
    void guardarProducto(int id, const QString& codigo, const QString& nombre,
        const QString& descripcion, qint64 precio, int minimo, int categoria, int proveedor);
    void cambiarActivo(int id, bool activo);
    void guardarCategoria(int id, const QString& nombre, const QString& descripcion);
    void guardarProveedor(int id, const QString& nombre, const QString& ruc,
        const QString& telefono, const QString& correo, const QString& direccion);
};
