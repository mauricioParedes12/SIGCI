#pragma once
#include <QString>
#include <QList>
#include <QStringList>
#include <QUrl>
struct ProductoImportado { QString codigo,nombre,descripcion,precio; int minimo,categoria,proveedor; };
class FuenteProductos {
public:
    virtual ~FuenteProductos() = default;
    virtual QList<ProductoImportado> leer(const QUrl& archivo) const = 0;
};
// Adaptee: interpreta CSV RFC 4180 (coma, comillas dobles, UTF-8).
class CSVReader {
public:
    static QList<QStringList> leer(const QString& texto);
};
class CSVAdapter final : public FuenteProductos {
public:
    QList<ProductoImportado> leer(const QUrl& archivo) const override;
};
