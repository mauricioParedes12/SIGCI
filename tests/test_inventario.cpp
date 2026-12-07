#include "controllers/InventarioController.hpp"
#include "database/DatabaseManager.hpp"
#include "repositories/InventarioRepository.hpp"
#include "services/InventarioService.hpp"
#include <QCoreApplication>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <iostream>
#include <stdexcept>

void comprobar(bool condicion, const char* mensaje) {
    if (!condicion) throw std::runtime_error(mensaje);
}
void sql(QSqlDatabase db, const char* s) {
    QSqlQuery q(db);
    if (!q.exec(QString::fromUtf8(s))) throw std::runtime_error(q.lastError().text().toStdString());
}
int main(int argc, char** argv) {
    QCoreApplication app(argc, argv);
    int resultado = 0;
    {
        auto db = QSqlDatabase::addDatabase("QSQLITE", "pruebas_inventario");
        db.setDatabaseName(":memory:");
        try {
            comprobar(db.open(), "No se pudo abrir SQLite en memoria");
            QString error;
            if (!DatabaseManager::inicializarEsquema(db,error)) throw std::runtime_error(error.toStdString());
            InventarioRepository repo(db); InventarioService service(repo); InventarioController c(service);
            comprobar(c.recargar(),"Recarga inicial");
            comprobar(c.guardarCategoria(0,"Tecnologia","Accesorios"),"Alta categoria");
            comprobar(c.guardarProveedor(0,"Proveedor demo","20123456789","","",""),"Alta proveedor");
            comprobar(!c.guardarCategoria(0,"Tecnologia",""),"Categoria duplicada aceptada");
            comprobar(!c.guardarProveedor(0,"Invalido","123","","",""),"RUC invalido aceptado");
            comprobar(c.guardarProducto(0,"P-001","Teclado","","89,90",5,1,1),"Alta producto");
            comprobar(c.productos()->rowCount()==1,"Modelo no actualizado");
            auto p = c.producto(0); const int id = p.value("id").toInt();
            comprobar(p.value("stock_actual").toInt()==0,"Stock inicial debe ser cero");
            comprobar(p.value("precio_centimos").toLongLong()==8990,"Conversion de precio");
            comprobar(!c.guardarProducto(0,"P-001","Duplicado","","10",0,1,1),"Codigo duplicado aceptado");
            comprobar(!c.guardarProducto(0,"P-002","Invalido","","-10",0,1,1),"Precio negativo aceptado");
            comprobar(!c.guardarProducto(0,"P-002","Invalido","","10",0,99,1),"FK inexistente aceptada");
            comprobar(c.registrarMovimiento(id,"ENTRADA",7,"Apertura"),"Entrada inicial");
            comprobar(c.movimientos().size()==1,"Historial inicial");
            comprobar(c.alertas().isEmpty(),"Alerta falsa");
            comprobar(c.resumen().value("unidades").toLongLong()==7,"Resumen no actualizado");
            comprobar(!c.registrarMovimiento(id,"SALIDA",8,""),"Salida superior al stock aceptada");
            comprobar(!c.registrarMovimiento(id,"ENTRADA",0,""),"Entrada cero aceptada");
            comprobar(!c.registrarMovimiento(id,"AJUSTE",2,"   "),"Ajuste sin motivo aceptado");
            comprobar(!c.registrarMovimiento(id,"AJUSTE",7,"Conteo"),"Ajuste sin cambio aceptado");
            comprobar(!c.registrarMovimiento(999,"ENTRADA",1,""),"Producto inexistente aceptado");
            comprobar(c.movimientos().size()==1 && c.producto(0).value("stock_actual").toInt()==7,"Rechazo altero datos");
            // Forzar fallo en la segunda escritura: la primera debe revertirse.
            sql(db,"CREATE TRIGGER fallo_historial BEFORE INSERT ON movimientos BEGIN SELECT RAISE(ABORT,'Fallo inducido'); END");
            comprobar(!c.registrarMovimiento(id,"ENTRADA",3,""),"Fallo inducido no detectado");
            comprobar(c.recargar(),"Recarga tras rollback");
            comprobar(c.producto(0).value("stock_actual").toInt()==7 && c.movimientos().size()==1,"Rollback incompleto");
            sql(db,"DROP TRIGGER fallo_historial");
            comprobar(c.guardarProducto(id,"P-001","Teclado USB","","90.00",4,1,1),"Edicion producto");
            comprobar(c.producto(0).value("stock_actual").toInt()==7,"Edicion altero el stock");
            comprobar(!c.cambiarActivo(id,false),"Desactivacion con stock aceptada");
            c.buscar("no-existe"); comprobar(c.productos()->rowCount()==0,"Busqueda sin resultado");
            c.buscar("teclado"); comprobar(c.productos()->rowCount()==1,"Busqueda por nombre");
            c.buscar("");
            comprobar(c.registrarMovimiento(id,"SALIDA",3,"Venta"),"Salida valida");
            comprobar(c.producto(0).value("stock_actual").toInt()==4,"Stock de salida incorrecto");
            comprobar(c.alertas().size()==1 && c.avisoStock().contains("Stock crítico"),"Observer no notifica stock critico");
            comprobar(c.registrarMovimiento(id,"AJUSTE",0,"Conteo fisico"),"Ajuste a cero");
            comprobar(c.movimientos().size()==3,"Historial incompleto");
            auto ultimo=c.movimientos().first().toMap();
            comprobar(ultimo.value("stock_anterior").toInt()==4 && ultimo.value("stock_final").toInt()==0,"Historial incorrecto");
            comprobar(c.cambiarActivo(id,false),"Desactivacion");
            comprobar(c.resumen().value("activos").toLongLong()==0,"Resumen de activos incorrecto");
            comprobar(!c.registrarMovimiento(id,"ENTRADA",1,""),"Movimiento de inactivo aceptado");
            comprobar(c.cambiarActivo(id,true),"Reactivacion");
            comprobar(c.resumen().value("criticos").toLongLong()==1,"Resumen critico incorrecto");
            comprobar(c.guardarCategoria(1,"Tecnologia y perifericos",""),"Edicion categoria");
            comprobar(c.producto(0).value("categoria").toString()=="Tecnologia y perifericos","Relacion no actualizada");
            comprobar(c.guardarProveedor(1,"Proveedor actualizado","20123456789","","",""),"Edicion proveedor");
            comprobar(c.producto(0).value("proveedor").toString()=="Proveedor actualizado","Proveedor no actualizado");
            if (!DatabaseManager::inicializarEsquema(db,error)) throw std::runtime_error(error.toStdString());
            comprobar(c.recargar() && c.movimientos().size()==3,"Reinicio duplico movimientos");
            std::cout << "[OK] Pruebas de integracion: catalogos, productos, validaciones, stock, busqueda y resumen.\n";
        } catch (const std::exception& e) {
            std::cerr << "[ERROR] " << e.what() << '\n'; resultado = 1;
        }
        db.close();
    }
    QSqlDatabase::removeDatabase("pruebas_inventario");
    return resultado;
}
