#include "services/InventarioService.hpp"
#include <QCoreApplication>
#include <QElapsedTimer>
#include <QEventLoop>
#include <QFutureWatcher>
#include <QTemporaryDir>
#include <QTimer>
#include <QFile>
#include <QtConcurrent/QtConcurrentRun>
#include <iostream>
#include <stdexcept>
// Mismo snapshot, mismo serializador, alternancia de orden. No toca la BD real.
int main(int argc,char** argv){
    QCoreApplication app(argc,argv);
    try{
        QTemporaryDir dir;if(!dir.isValid())throw std::runtime_error("Temporal no disponible");
        QVariantList filas; constexpr int n=50000; filas.reserve(n);
        for(int i=0;i<n;++i) filas.append(QVariantMap{{"codigo",QString("P-%1").arg(i)}, {"nombre",QString("Producto %1").arg(i)}, {"categoria","Demo"},{"proveedor","Demo"},{"precio_centimos",8990},{"stock_actual",i%100},{"stock_minimo",5},{"activo",1}});
        const auto a=QUrl::fromLocalFile(dir.filePath("sync.csv"));const auto b=QUrl::fromLocalFile(dir.filePath("async.csv"));
        auto leer=[](const QUrl& path){QFile f(path.toLocalFile());if(!f.open(QIODevice::ReadOnly))throw std::runtime_error("No se pudo verificar CSV");return f.readAll();};
        // Calentamiento fuera de las mediciones.
        InventarioService::exportarDatos(a,false,filas);InventarioService::exportarDatos(b,false,filas);
        std::cout<<"repeticion,filas,modo,total_ms,bloqueo_inicial_ms,ticks_ui,igual\n";
        for(int rep=1;rep<=10;++rep){
            struct Medida{double total,bloqueo;int ticks;};
            auto medir=[&](bool async)->Medida{
                QElapsedTimer reloj;int ticks=0;QTimer timer;timer.setInterval(1);QObject::connect(&timer,&QTimer::timeout,&app,[&]{++ticks;});timer.start();reloj.start();
                if(!async){InventarioService::exportarDatos(a,false,filas);const double ms=reloj.nsecsElapsed()/1e6;timer.stop();return {ms,ms,ticks};}
                QFutureWatcher<QString> watcher;QEventLoop loop;QObject::connect(&watcher,&QFutureWatcher<QString>::finished,&loop,&QEventLoop::quit);
                watcher.setFuture(QtConcurrent::run([b,filas]()->QString{try{InventarioService::exportarDatos(b,false,filas);return {};}catch(const std::exception& e){return QString::fromUtf8(e.what());}}));
                const double bloqueo=reloj.nsecsElapsed()/1e6;if(!watcher.isFinished())loop.exec();watcher.waitForFinished();const double total=reloj.nsecsElapsed()/1e6;timer.stop();if(!watcher.result().isEmpty())throw std::runtime_error(watcher.result().toStdString());return {total,bloqueo,ticks};
            };
            Medida sync{},async{};if(rep%2){sync=medir(false);async=medir(true);}else{async=medir(true);sync=medir(false);}
            const bool igual=leer(a)==leer(b);if(!igual)throw std::runtime_error("CSV diferentes");
            std::cout<<rep<<','<<n<<",sincrono,"<<sync.total<<','<<sync.bloqueo<<','<<sync.ticks<<",1\n";
            std::cout<<rep<<','<<n<<",concurrente,"<<async.total<<','<<async.bloqueo<<','<<async.ticks<<",1\n";
        }
        return 0;
    }catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
}
