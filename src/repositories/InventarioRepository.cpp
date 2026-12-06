#include "repositories/InventarioRepository.hpp"
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlRecord>
#include <stdexcept>
#include <utility>

namespace {
void ejecutar(QSqlQuery& q, const QString& sql, const QVariantList& args = {}) {
    if (!q.prepare(sql)) throw std::runtime_error(q.lastError().text().toStdString());
    for (const auto& a : args) q.addBindValue(a);
    if (!q.exec()) throw std::runtime_error(q.lastError().text().toStdString());
}
QVariantList leer(const QSqlDatabase& db, const QString& sql) {
    QSqlQuery q(db); ejecutar(q, sql);
    QVariantList filas;
    while (q.next()) {
        QVariantMap fila;
        const auto record = q.record();
        for (int i = 0; i < record.count(); ++i) fila.insert(record.fieldName(i), q.value(i));
        filas.append(fila);
    }
    if (q.lastError().isValid()) throw std::runtime_error(q.lastError().text().toStdString());
    return filas;
}
void verificarCambio(const QSqlQuery& q) {
    if (q.numRowsAffected() != 1) throw std::runtime_error("Registro inexistente o cambio no permitido.");
}
}
InventarioRepository::InventarioRepository(QSqlDatabase database) : db(std::move(database)) {}
QVariantList InventarioRepository::productos() const {
    return leer(db, R"(SELECT p.id,p.codigo,p.nombre,p.descripcion,p.precio_centimos,p.stock_actual,
        p.stock_minimo,p.categoria_id,p.proveedor_id,p.activo,c.nombre AS categoria,
        s.nombre AS proveedor FROM productos p JOIN categorias c ON c.id=p.categoria_id
        JOIN proveedores s ON s.id=p.proveedor_id ORDER BY p.nombre,p.id)");
}
QVariantList InventarioRepository::categorias() const {
    return leer(db, "SELECT id,nombre,descripcion FROM categorias ORDER BY nombre,id");
}
QVariantList InventarioRepository::proveedores() const {
    return leer(db, "SELECT id,nombre,ruc,telefono,correo,direccion FROM proveedores ORDER BY nombre,id");
}
void InventarioRepository::guardarProducto(int id, const QString& codigo, const QString& nombre,
    const QString& descripcion, qint64 precio, int minimo, int categoria, int proveedor) {
    QSqlQuery q(db);
    if (id == 0) ejecutar(q, R"(INSERT INTO productos(codigo,nombre,descripcion,precio_centimos,
        stock_actual,stock_minimo,categoria_id,proveedor_id,activo) VALUES(?,?,?,?,0,?,?,?,1))",
        {codigo,nombre,descripcion,precio,minimo,categoria,proveedor});
    else ejecutar(q, R"(UPDATE productos SET nombre=?,descripcion=?,precio_centimos=?,stock_minimo=?,
        categoria_id=?,proveedor_id=? WHERE id=? AND codigo=?)",
        {nombre,descripcion,precio,minimo,categoria,proveedor,id,codigo});
    verificarCambio(q);
}
void InventarioRepository::cambiarActivo(int id, bool activo) {
    QSqlQuery q(db);
    ejecutar(q, "UPDATE productos SET activo=? WHERE id=? AND (?=1 OR stock_actual=0)",
        {int(activo),id,int(activo)});
    verificarCambio(q);
}
void InventarioRepository::guardarCategoria(int id, const QString& nombre, const QString& descripcion) {
    QSqlQuery q(db);
    if (id == 0) ejecutar(q,"INSERT INTO categorias(nombre,descripcion) VALUES(?,?)",{nombre,descripcion});
    else ejecutar(q,"UPDATE categorias SET nombre=?,descripcion=? WHERE id=?",{nombre,descripcion,id});
    verificarCambio(q);
}
void InventarioRepository::guardarProveedor(int id, const QString& nombre, const QString& ruc,
    const QString& telefono, const QString& correo, const QString& direccion) {
    QSqlQuery q(db);
    if (id == 0) ejecutar(q,"INSERT INTO proveedores(nombre,ruc,telefono,correo,direccion) VALUES(?,?,?,?,?)",
        {nombre,ruc,telefono,correo,direccion});
    else ejecutar(q,"UPDATE proveedores SET nombre=?,ruc=?,telefono=?,correo=?,direccion=? WHERE id=?",
        {nombre,ruc,telefono,correo,direccion,id});
    verificarCambio(q);
}
