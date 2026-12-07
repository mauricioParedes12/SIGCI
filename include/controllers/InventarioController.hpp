#pragma once
#include <QObject>
#include <QVariantList>
#include <QVariantMap>
#include "models/ProductoTableModel.hpp"
#include "services/InventarioService.hpp"
#include <functional>
#include <QFutureWatcher>
#include <QElapsedTimer>

class InventarioController : public QObject {
    Q_OBJECT
    Q_PROPERTY(QAbstractItemModel* productos READ productos CONSTANT)
    Q_PROPERTY(QVariantList categorias READ categorias NOTIFY datosChanged)
    Q_PROPERTY(QVariantList proveedores READ proveedores NOTIFY datosChanged)
    Q_PROPERTY(QVariantList movimientos READ movimientos NOTIFY datosChanged)
    Q_PROPERTY(QVariantList productosActivos READ productosActivos NOTIFY datosChanged)
    Q_PROPERTY(QVariantMap resumen READ resumen NOTIFY datosChanged)
    Q_PROPERTY(QVariantList alertas READ alertas NOTIFY datosChanged)
    Q_PROPERTY(QString avisoStock READ avisoStock NOTIFY avisoStockChanged)
    Q_PROPERTY(bool exportando READ exportando NOTIFY exportacionChanged)
    Q_PROPERTY(qint64 exportacionMs READ exportacionMs NOTIFY exportacionChanged)
    Q_PROPERTY(QString mensaje READ mensaje NOTIFY mensajeChanged)
    InventarioService& service;
    ProductoTableModel modelo;
    QVariantList listaCategorias, listaProveedores, listaMovimientos, listaActivos;
    QVariantMap datosResumen;
    QString textoMensaje, aviso;
    QVariantList listaAlertas;
    QFutureWatcher<QString> tareaExportacion;
    QElapsedTimer relojExportacion;
    bool exportando_=false;
    qint64 exportacionMs_=0;
    void cargar();
    void setMensaje(const QString& texto);
    bool operar(const std::function<void()>& accion);
public:
    explicit InventarioController(InventarioService& servicio, QObject* parent = nullptr);
    QAbstractItemModel* productos() { return &modelo; }
    ~InventarioController() override;
    bool exportando() const { return exportando_; }
    qint64 exportacionMs() const { return exportacionMs_; }
    QVariantList alertas() const { return listaAlertas; }
    QString avisoStock() const { return aviso; }
    QVariantList categorias() const { return listaCategorias; }
    QVariantList proveedores() const { return listaProveedores; }
    QVariantList movimientos() const { return listaMovimientos; }
    QVariantList productosActivos() const { return listaActivos; }
    Q_INVOKABLE bool registrarMovimiento(int id, const QString& tipo, int cantidad, const QString& observacion);
    QVariantMap resumen() const { return datosResumen; }
    QString mensaje() const { return textoMensaje; }
    Q_INVOKABLE bool importarCSV(const QUrl& archivo);
    Q_INVOKABLE bool exportarCSV(const QUrl& archivo, bool historial);
    Q_INVOKABLE bool recargar();
    Q_INVOKABLE void limpiarMensaje() { setMensaje({}); }
    Q_INVOKABLE void buscar(const QString& texto) { modelo.buscar(texto); }
    Q_INVOKABLE QVariantMap producto(int fila) const;
    Q_INVOKABLE bool guardarProducto(int id, const QString& codigo, const QString& nombre,
        const QString& descripcion, const QString& precio, int minimo, int categoria, int proveedor);
    Q_INVOKABLE bool cambiarActivo(int id, bool activo);
    Q_INVOKABLE bool guardarCategoria(int id, const QString& nombre, const QString& descripcion);
    Q_INVOKABLE bool guardarProveedor(int id, const QString& nombre, const QString& ruc,
        const QString& telefono, const QString& correo, const QString& direccion);
signals:
    void exportacionChanged();
    void avisoStockChanged();
    void datosChanged();
    void mensajeChanged();
};
