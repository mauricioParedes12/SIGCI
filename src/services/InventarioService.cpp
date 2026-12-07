#include "services/InventarioService.hpp"
#include "models/Producto.hpp"
#include "patterns/MovimientoFactory.hpp"
#include <memory>
#include "models/Categoria.hpp"
#include "models/Proveedor.hpp"
#include <QRegularExpression>
#include <limits>
#include <stdexcept>

namespace {
QString noNulo(QString s) { return s.isNull() ? QStringLiteral("") : s; }
void validarId(int id) { if (id < 0) throw std::invalid_argument("ID invalido."); }
}
qint64 InventarioService::convertirPrecio(const QString& texto) {
    static const QRegularExpression formato(QStringLiteral(R"(^([0-9]+)(?:[.,]([0-9]{1,2}))?$)"));
    const auto m = formato.match(texto.trimmed());
    if (!m.hasMatch()) throw std::invalid_argument("Precio invalido: use hasta dos decimales.");
    bool ok = false;
    const qint64 entero = m.captured(1).toLongLong(&ok);
    const qint64 decimales = m.captured(2).leftJustified(2, QLatin1Char('0')).toLongLong();
    if (!ok || entero > (std::numeric_limits<qint64>::max() - decimales) / 100)
        throw std::overflow_error("Precio fuera de rango.");
    return entero * 100 + decimales;
}
QString InventarioService::mostrarPrecio(qint64 centimos) {
    return QStringLiteral("%1.%2").arg(centimos / 100).arg(centimos % 100, 2, 10, QLatin1Char('0'));
}
void InventarioService::guardarProducto(int id, QString codigo, QString nombre, QString descripcion,
    QString precio, int minimo, int categoria, int proveedor) {
    codigo = codigo.trimmed(); nombre = nombre.trimmed(); descripcion = noNulo(descripcion);
    const auto centimos = convertirPrecio(precio);
    // La entidad valida el dominio; la edición nunca reemplaza el stock persistido.
    const Producto p(id,codigo.toStdString(),nombre.toStdString(),descripcion.toStdString(),
        centimos,0,minimo,categoria,proveedor);
    repo.guardarProducto(p.getId(),codigo,nombre,descripcion,centimos,minimo,categoria,proveedor);
}
void InventarioService::cambiarActivo(int id, bool activo) {
    if (id <= 0) throw std::invalid_argument("Seleccione un producto.");
    repo.cambiarActivo(id, activo);
}
void InventarioService::guardarCategoria(int id, QString nombre, QString descripcion) {
    validarId(id); nombre = nombre.trimmed(); descripcion = noNulo(descripcion);
    const Categoria c(id,nombre.toStdString(),descripcion.toStdString());
    repo.guardarCategoria(c.getId(),nombre,descripcion);
}
void InventarioService::guardarProveedor(int id, QString nombre, QString ruc, QString telefono,
    QString correo, QString direccion) {
    validarId(id); nombre = nombre.trimmed(); ruc = ruc.trimmed();
    telefono = noNulo(telefono.trimmed()); correo = noNulo(correo.trimmed()); direccion = noNulo(direccion.trimmed());
    const Proveedor p(id,nombre.toStdString(),ruc.toStdString(),telefono.toStdString(),correo.toStdString(),direccion.toStdString());
    repo.guardarProveedor(p.getId(),nombre,ruc,telefono,correo,direccion);
}

void InventarioService::registrarMovimiento(int id, const QString& tipo, int cantidad, QString observacion) {
    if (id <= 0) throw std::invalid_argument("Seleccione un producto.");
    observacion = noNulo(observacion.trimmed());
    std::unique_ptr<MovimientoFactory> factory;
    if (tipo == "ENTRADA") factory = std::make_unique<EntradaFactory>();
    else if (tipo == "SALIDA") factory = std::make_unique<SalidaFactory>();
    else if (tipo == "AJUSTE") {
        if (observacion.isEmpty()) throw std::invalid_argument("Justifique el ajuste de stock.");
        factory = std::make_unique<AjusteFactory>();
    } else throw std::invalid_argument("Tipo de movimiento invalido.");
    const auto movimiento = factory->crear(cantidad);
    repo.registrarMovimiento(id,*movimiento,observacion);
    emit stockCambiado(id); // Solo después de confirmar la transacción.
}

QVariantList InventarioService::alertas() const { return alertasDe(repo.productos()); }
QVariantList InventarioService::alertasDe(const QVariantList& filas) {
    QVariantList resultado;
    for (const auto& fila : filas) {
        auto p = fila.toMap();
        const int stock = p.value("stock_actual").toInt();
        const int minimo = p.value("stock_minimo").toInt();
        if (p.value("activo").toBool() && stock <= minimo) {
            // Regla simple: alcanzar mínimo + 1; no es un pronóstico.
            p.insert("reposicion", qint64(minimo) + 1 - stock);
            p.insert("reposicionPosible", minimo < std::numeric_limits<int>::max());
            resultado.append(p);
        }
    }
    return resultado;
}

int InventarioService::importar(const FuenteProductos& fuente, const QUrl& archivo) {
    const auto filas=fuente.leer(archivo);
    repo.transaccion([&]{
        for(const auto& p:filas) guardarProducto(0,p.codigo,p.nombre,p.descripcion,p.precio,p.minimo,p.categoria,p.proveedor);
    });
    return int(filas.size());
}
#include <QSaveFile>
#include <QStringList>
namespace {
QString campoCSV(QString s) {
    // Neutraliza texto interpretable como fórmula al abrir el reporte en una hoja de cálculo.
    const auto limpio=s.trimmed();
    if(!limpio.isEmpty() && QStringLiteral("=+-@").contains(limpio.at(0)))s.prepend(QChar(0x27));
    s.replace(QStringLiteral("\""),QStringLiteral("\"\""));
    return QStringLiteral("\"")+s+QStringLiteral("\"");
}
}
void InventarioService::exportar(const QUrl& archivo, bool historial) const {
    exportarDatos(archivo,historial,historial?repo.movimientos():repo.productos());
}
void InventarioService::exportarDatos(const QUrl& archivo, bool historial, const QVariantList& filas) {
    if(!archivo.isLocalFile())throw std::invalid_argument("Seleccione un archivo local.");
    QSaveFile f(archivo.toLocalFile());
    if(!f.open(QIODevice::WriteOnly))throw std::runtime_error(f.errorString().toStdString());
    const QStringList columnas=historial ? QStringList{"id","codigo","nombre","tipo","cantidad","stock_anterior","stock_final","fecha","observacion"} : QStringList{"codigo","nombre","categoria","proveedor","precio_centimos","stock_actual","stock_minimo","activo"};
    auto escribir=[&](const QString& linea){auto b=linea.toUtf8();if(f.write(b)!=b.size())throw std::runtime_error(f.errorString().toStdString());};
    escribir(QString(QChar(0xfeff))+columnas.join(',')+"\r\n");
    for(const auto& v:filas){
        QStringList campos; auto p=v.toMap(); for(const auto& c:columnas)campos.append(campoCSV(p.value(c).toString()));
        escribir(campos.join(',')+"\r\n");
    }
    if(!f.commit())throw std::runtime_error(f.errorString().toStdString());
}
