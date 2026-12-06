#include "models/ProductoTableModel.hpp"
#include "services/InventarioService.hpp"
#include <utility>
#include <QStringList>

int ProductoTableModel::rowCount(const QModelIndex& parent) const { return parent.isValid() ? 0 : int(visibles.size()); }
int ProductoTableModel::columnCount(const QModelIndex& parent) const { return parent.isValid() ? 0 : 8; }
QVariant ProductoTableModel::data(const QModelIndex& i, int role) const {
    if (!i.isValid() || i.row() < 0 || i.row() >= visibles.size() || role != Qt::DisplayRole) return {};
    const auto p = visibles.at(i.row()).toMap();
    switch (i.column()) {
    case 0: return p.value("codigo");
    case 1: return p.value("nombre");
    case 2: return p.value("categoria");
    case 3: return p.value("proveedor");
    case 4: return QStringLiteral("S/ ") + InventarioService::mostrarPrecio(p.value("precio_centimos").toLongLong());
    case 5: return p.value("stock_actual").toString();
    case 6: return p.value("stock_minimo").toString();
    case 7: return p.value("activo").toBool() ? QStringLiteral("Activo") : QStringLiteral("Inactivo");
    default: return {};
    }
}
QVariant ProductoTableModel::headerData(int s, Qt::Orientation o, int role) const {
    if (role != Qt::DisplayRole || o != Qt::Horizontal) return {};
    static const QStringList titulos = {"Código","Producto","Categoría","Proveedor","Precio","Stock","Mínimo","Estado"};
    return s >= 0 && s < titulos.size() ? QVariant(titulos.at(s)) : QVariant();
}
void ProductoTableModel::filtrar() {
    beginResetModel(); visibles.clear();
    for (const auto& v : todos) {
        const auto p = v.toMap();
        if (filtro.isEmpty() || p.value("codigo").toString().contains(filtro, Qt::CaseInsensitive)
            || p.value("nombre").toString().contains(filtro, Qt::CaseInsensitive)) visibles.append(v);
    }
    endResetModel();
}
void ProductoTableModel::actualizar(QVariantList filas) { todos = std::move(filas); filtrar(); }
void ProductoTableModel::buscar(const QString& texto) { filtro = texto.trimmed(); filtrar(); }
QVariantMap ProductoTableModel::producto(int fila) const {
    return fila >= 0 && fila < visibles.size() ? visibles.at(fila).toMap() : QVariantMap();
}
