#include "patterns/CSVAdapter.hpp"
#include <QFile>
#include <stdexcept>
QList<QStringList> CSVReader::leer(const QString& texto) {
    QList<QStringList> filas; QStringList fila; QString campo;
    bool quoted=false, cerrado=false, iniciado=false;
    auto finCampo=[&]{fila.append(campo);campo.clear();cerrado=false;iniciado=false;};
    auto finFila=[&]{finCampo(); if(fila.size()!=1 || !fila.first().isEmpty()) filas.append(fila); fila.clear();};
    for(qsizetype i=0;i<texto.size();++i){
        const QChar c=texto.at(i);
        if(quoted){
            if(c=='"') {if(i+1<texto.size() && texto.at(i+1)=='"'){campo+='"';++i;}else{quoted=false;cerrado=true;}}
            else campo+=c;
        }else if(c==','){finCampo();}
        else if(c=='\r'||c=='\n'){if(c=='\r'&&i+1<texto.size()&&texto.at(i+1)=='\n')++i;finFila();}
        else if(cerrado) throw std::invalid_argument("Caracter inesperado despues de comillas CSV.");
        else if(c=='"'){if(iniciado)throw std::invalid_argument("Comillas CSV invalidas.");quoted=true;iniciado=true;}
        else {campo+=c;iniciado=true;}
    }
    if(quoted)throw std::invalid_argument("CSV con comillas sin cerrar.");
    if(iniciado||cerrado||!fila.isEmpty())finFila();
    return filas;
}
QList<ProductoImportado> CSVAdapter::leer(const QUrl& archivo) const {
    if(!archivo.isLocalFile()) throw std::invalid_argument("Seleccione un archivo local.");
    QFile f(archivo.toLocalFile());
    if(!f.open(QIODevice::ReadOnly))throw std::runtime_error(f.errorString().toStdString());
    if(f.size()>10*1024*1024)throw std::invalid_argument("CSV mayor a 10 MiB.");
    auto texto=QString::fromUtf8(f.readAll()); if(texto.startsWith(QChar(0xfeff)))texto.remove(0,1);
    auto filas=CSVReader::leer(texto);
    const QStringList cabecera={"codigo","nombre","descripcion","precio","stock_minimo","categoria_id","proveedor_id"};
    if(filas.isEmpty()||filas.takeFirst()!=cabecera)throw std::invalid_argument("Cabecera CSV incorrecta.");
    if(filas.isEmpty())throw std::invalid_argument("CSV sin productos.");
    QList<ProductoImportado> resultado;
    for(const auto& fila:filas){
        if(fila.size()!=7)throw std::invalid_argument("Cada fila debe tener 7 columnas.");
        bool a,b,c; int minimo=fila[4].toInt(&a),cat=fila[5].toInt(&b),prov=fila[6].toInt(&c);
        if(!a||!b||!c||minimo<0||cat<=0||prov<=0)throw std::invalid_argument("Minimo o identificadores invalidos.");
        resultado.append(ProductoImportado{fila[0],fila[1],fila[2],fila[3],minimo,cat,prov});
    }
    return resultado;
}
