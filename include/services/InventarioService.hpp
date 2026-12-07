#pragma once
#include "repositories/InventarioRepository.hpp"
#include <QObject>

class InventarioService : public QObject {
    Q_OBJECT
    InventarioRepository& repo;
public:
    explicit InventarioService(InventarioRepository& repository) : repo(repository) {}
    QVariantList alertas() const;
    static qint64 convertirPrecio(const QString& texto);
    static QString mostrarPrecio(qint64 centimos);
    QVariantList movimientos() const { return repo.movimientos(); }
    void registrarMovimiento(int id, const QString& tipo, int cantidad, QString observacion);
    QVariantList productos() const { return repo.productos(); }
    QVariantList categorias() const { return repo.categorias(); }
    QVariantList proveedores() const { return repo.proveedores(); }
    void guardarProducto(int id, QString codigo, QString nombre, QString descripcion,
        QString precio, int minimo, int categoria, int proveedor);
    void cambiarActivo(int id, bool activo);
    void guardarCategoria(int id, QString nombre, QString descripcion);
    void guardarProveedor(int id, QString nombre, QString ruc, QString telefono,
        QString correo, QString direccion);
signals:
    void stockCambiado(int id);
};
