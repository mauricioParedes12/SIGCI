#include "patterns/MovimientoFactory.hpp"
#include "patterns/CSVAdapter.hpp"
#include "services/InventarioService.hpp"
#include "database/DatabaseManager.hpp"
#include <QCoreApplication>
#include <QTemporaryDir>
#include <QFile>
#include <QEventLoop>
#include <QTimer>
#include "controllers/InventarioController.hpp"
#include <iostream>
#include <stdexcept>
void exigir(bool ok,const char* msg){if(!ok)throw std::runtime_error(msg);}
int main(int argc,char** argv){
    QCoreApplication app(argc,argv);int resultado=0;
    {
        auto db=QSqlDatabase::addDatabase("QSQLITE","patrones_test");db.setDatabaseName(":memory:");
        try{
            EntradaFactory e;SalidaFactory s;AjusteFactory a;
            const MovimientoFactory* f=&e;auto m=f->crear(5);exigir(m->tipo()=="ENTRADA","Factory entrada");
            f=&s;exigir(f->crear(2)->tipo()=="SALIDA","Factory salida");f=&a;exigir(f->crear(0)->tipo()=="AJUSTE","Factory ajuste");
            exigir(db.open(),"SQLite");QString error;exigir(DatabaseManager::inicializarEsquema(db,error),"Esquema");
            InventarioRepository repo(db);InventarioService service(repo);
            service.guardarCategoria(0,"Demo","");service.guardarProveedor(0,"Demo","20000000001","","","");
            QTemporaryDir dir;exigir(dir.isValid(),"Temporal");
            const auto path=dir.filePath("entrada.csv");
            auto escribir=[&](const QByteArray& filas){QFile file(path);exigir(file.open(QIODevice::WriteOnly|QIODevice::Truncate),"Archivo");file.write("codigo,nombre,descripcion,precio,stock_minimo,categoria_id,proveedor_id\n");file.write(filas);};
            CSVAdapter adapter;
            escribir("A1,Teclado,\"USB, RGB\",89.90,5,1,1\n");
            exigir(service.importar(adapter,QUrl::fromLocalFile(path))==1,"Adapter importacion");
            exigir(repo.productos().first().toMap().value("descripcion").toString()=="USB, RGB","CSV comillas");
            escribir("A2,Mouse,,10,2,1,1\nA1,Duplicado,,10,2,1,1\n");
            bool rechazo=false;try{service.importar(adapter,QUrl::fromLocalFile(path));}catch(const std::exception&){rechazo=true;}
            exigir(rechazo&&repo.productos().size()==1,"Rollback importacion");
            int eventos=0; QObject::connect(&service,&InventarioService::stockCambiado,&app,[&](int){++eventos;});
            const int id=repo.productos().first().toMap().value("id").toInt();
            service.registrarMovimiento(id,"ENTRADA",10,"");
            exigir(eventos==1&&service.alertas().isEmpty(),"Observer entrada");
            rechazo=false;try{service.registrarMovimiento(id,"SALIDA",20,"");}catch(const std::exception&){rechazo=true;}
            exigir(rechazo&&eventos==1,"Observer no debe notificar fallo");
            service.registrarMovimiento(id,"SALIDA",5,"");exigir(eventos==2&&service.alertas().size()==1,"Observer umbral");
            const auto out=dir.filePath("reporte.csv");service.exportar(QUrl::fromLocalFile(out),false);
            QFile archivo(out);exigir(archivo.open(QIODevice::ReadOnly)&&archivo.readAll().contains("A1"),"Exportacion");
            InventarioController controller(service);exigir(controller.recargar(),"Recarga");
            const auto asyncOut=dir.filePath("async.csv"); QEventLoop loop; QTimer limite;limite.setSingleShot(true);
            QObject::connect(&limite,&QTimer::timeout,&loop,&QEventLoop::quit);
            QObject::connect(&controller,&InventarioController::exportacionChanged,&loop,[&]{if(!controller.exportando())loop.quit();});
            exigir(controller.exportarCSV(QUrl::fromLocalFile(asyncOut),false),"Inicio exportacion concurrente");
            limite.start(10000);if(controller.exportando())loop.exec();exigir(!controller.exportando(),"Timeout de exportacion");
            QFile asyncFile(asyncOut);exigir(asyncFile.open(QIODevice::ReadOnly),"Archivo concurrente");archivo.seek(0);exigir(archivo.readAll()==asyncFile.readAll(),"Reportes distintos");
            std::cout<<"[OK] Factory Method, Adapter CSV, rollback, Observer y exportacion.\n";
        }catch(const std::exception& e){std::cerr<<e.what()<<'\n';resultado=1;}
        db.close();
    }
    QSqlDatabase::removeDatabase("patrones_test");return resultado;
}
