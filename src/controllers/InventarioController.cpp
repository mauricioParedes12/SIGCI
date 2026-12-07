#include "controllers/InventarioController.hpp"
#include <exception>
#include <utility>
#include <QtConcurrent/QtConcurrentRun>

InventarioController::InventarioController(InventarioService& servicio, QObject* parent)
    : QObject(parent), service(servicio) {
    connect(&tareaExportacion, &QFutureWatcher<QString>::finished, this, [this]{
        const auto error=tareaExportacion.result();
        exportacionMs_=relojExportacion.elapsed(); exportando_=false;
        setMensaje(error.isEmpty()?QStringLiteral("Reporte CSV guardado en %1 ms.").arg(exportacionMs_):error);
        emit exportacionChanged();
    });
    // Observer: conexión administrada por QObject, sin punteros colgantes.
    connect(&service, &InventarioService::stockCambiado, this, [this](int id) {
        try {
            aviso = QStringLiteral("Movimiento confirmado.");
            for (const auto& v : service.alertas()) {
                const auto p = v.toMap();
                if (p.value("id").toInt() == id) {
                    aviso = QStringLiteral("Stock crítico: ") + p.value("nombre").toString();
                    break;
                }
            }
        } catch (const std::exception&) { aviso = QStringLiteral("Movimiento confirmado; consulte las alertas."); }
        emit avisoStockChanged();
    });
}
void InventarioController::setMensaje(const QString& texto) {
    if (textoMensaje == texto) return;
    textoMensaje = texto; emit mensajeChanged();
}
void InventarioController::cargar() {
    auto filas = service.productos();
    auto cats = service.categorias(); auto provs = service.proveedores();
    auto historial = service.movimientos();
    auto alertas = InventarioService::alertasDe(filas);
    QVariantList productosActivos;
    qint64 activos = 0, criticos = 0, unidades = 0;
    for (const auto& v : filas) {
        const auto p = v.toMap();
        if (!p.value("activo").toBool()) continue;
        auto opcion = p;
        opcion.insert("etiqueta",p.value("codigo").toString() + QStringLiteral(" · ") + p.value("nombre").toString());
        productosActivos.append(opcion);
        ++activos;
        const int stock = p.value("stock_actual").toInt();
        unidades += stock;
        if (stock <= p.value("stock_minimo").toInt()) ++criticos;
    }
    listaMovimientos = std::move(historial); listaActivos = std::move(productosActivos);
    listaCategorias = std::move(cats); listaProveedores = std::move(provs);
    datosResumen = {{"activos",activos},{"criticos",criticos},{"unidades",unidades},{"proveedores",qint64(listaProveedores.size())}};
    listaAlertas = std::move(alertas);
    modelo.actualizar(std::move(filas)); emit datosChanged();
}
bool InventarioController::operar(const std::function<void()>& accion) {
    setMensaje({});
    try { accion(); }
    catch (const std::exception& e) { setMensaje(QString::fromUtf8(e.what())); return false; }
    // Una escritura exitosa no debe repetirse si falla solamente la recarga.
    try { cargar(); }
    catch (const std::exception& e) { setMensaje(QStringLiteral("Guardado, pero no se pudo actualizar la vista: ") + QString::fromUtf8(e.what())); }
    return true;
}
bool InventarioController::recargar() {
    setMensaje({});
    try { cargar(); return true; }
    catch (const std::exception& e) { setMensaje(QString::fromUtf8(e.what())); return false; }
}
QVariantMap InventarioController::producto(int fila) const {
    auto p = modelo.producto(fila);
    if (!p.isEmpty()) p.insert("precioTexto", InventarioService::mostrarPrecio(p.value("precio_centimos").toLongLong()));
    return p;
}
bool InventarioController::guardarProducto(int id, const QString& codigo, const QString& nombre,
    const QString& descripcion, const QString& precio, int minimo, int categoria, int proveedor) {
    return operar([&]{ service.guardarProducto(id,codigo,nombre,descripcion,precio,minimo,categoria,proveedor); });
}
bool InventarioController::cambiarActivo(int id, bool activo) { return operar([&]{service.cambiarActivo(id,activo);}); }
bool InventarioController::guardarCategoria(int id, const QString& nombre, const QString& descripcion) {
    return operar([&]{service.guardarCategoria(id,nombre,descripcion);});
}
bool InventarioController::guardarProveedor(int id, const QString& nombre, const QString& ruc,
    const QString& telefono, const QString& correo, const QString& direccion) {
    return operar([&]{service.guardarProveedor(id,nombre,ruc,telefono,correo,direccion);});
}

bool InventarioController::registrarMovimiento(int id, const QString& tipo, int cantidad, const QString& observacion) {
    return operar([&]{service.registrarMovimiento(id,tipo,cantidad,observacion);});
}

bool InventarioController::importarCSV(const QUrl& archivo) {
    int n=0; CSVAdapter fuente;
    const bool ok=operar([&]{n=service.importar(fuente,archivo);});
    if(ok && mensaje().isEmpty())setMensaje(QStringLiteral("Importación completada: %1 productos.").arg(n));
    return ok;
}
InventarioController::~InventarioController() {
    // El worker no captura this ni una conexión SQL; esperar garantiza cierre ordenado.
    tareaExportacion.waitForFinished();
}
bool InventarioController::exportarCSV(const QUrl& archivo, bool historial) {
    if(exportando_)return false;
    setMensaje({});
    try {
        relojExportacion.start();
        const auto filas=historial?service.movimientos():service.productos();
        exportando_=true;emit exportacionChanged();
        tareaExportacion.setFuture(QtConcurrent::run([archivo,historial,filas]()->QString {
            try {InventarioService::exportarDatos(archivo,historial,filas);return {};}
            catch(const std::exception& e){return QString::fromUtf8(e.what());}
            catch(...){return QStringLiteral("Error inesperado al exportar.");}
        }));
        return true;
    }catch(const std::exception& e){exportando_=false;emit exportacionChanged();setMensaje(QString::fromUtf8(e.what()));return false;}
}
