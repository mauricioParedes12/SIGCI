#include "services/InventarioService.hpp"
#include "database/DatabaseManager.hpp"
#include <QCoreApplication>
#include <QElapsedTimer>
#include <iostream>
#include <stdexcept>
// Ensayo automatizado del servicio: mide las 40 operaciones, no interacción humana.
int main(int argc,char** argv){
    QCoreApplication app(argc,argv);int resultado=0;
    std::cout<<"repeticion,operaciones,tiempo_ms,registros_correctos,registros_total,rechazos_correctos,rechazos_total,movimientos\n";
    for(int rep=0;rep<=10;++rep){
        {
            auto db=QSqlDatabase::addDatabase("QSQLITE","ensayo");db.setDatabaseName(":memory:");
            try{
                if(!db.open())throw std::runtime_error("No abre SQLite");QString error;if(!DatabaseManager::inicializarEsquema(db,error))throw std::runtime_error(error.toStdString());
                InventarioRepository repo(db);InventarioService s(repo);
                s.guardarCategoria(0,"Demo","");s.guardarProveedor(0,"Demo","20000000001","","","");
                repo.transaccion([&]{for(int i=1;i<=100;++i)s.guardarProducto(0,QString("EXP-%1").arg(i,3,10,QChar('0')),QString("Producto %1").arg(i),"Sintético","10.00",5,1,1);});
                int rechazados=0;QElapsedTimer reloj;reloj.start();
                for(int i=1;i<=10;++i){s.registrarMovimiento(i,"ENTRADA",20,"Prueba");s.registrarMovimiento(i,"SALIDA",15,"Prueba");try{s.registrarMovimiento(i,"SALIDA",99,"Prueba");}catch(const std::exception&){++rechazados;}s.registrarMovimiento(i,"AJUSTE",7,"Conteo de prueba");}
                const double ms=reloj.nsecsElapsed()/1e6;int correctos=0;const auto filas=repo.productos();
                for(const auto& v:filas){const auto p=v.toMap();const int id=p.value("id").toInt();if(p.value("stock_actual").toInt()==(id<=10?7:0))++correctos;}
                auto movimientos=repo.movimientos().size();if(rep)std::cout<<rep<<",40,"<<ms<<','<<correctos<<",100,"<<rechazados<<",10,"<<movimientos<<'\n';
                if(correctos!=100||rechazados!=10||movimientos!=30)throw std::runtime_error("Diferencias frente al oraculo");
            }catch(const std::exception& e){std::cerr<<e.what()<<'\n';resultado=1;}
            db.close();
        }
        QSqlDatabase::removeDatabase("ensayo");if(resultado)break;
    }
    return resultado;
}
