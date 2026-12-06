#pragma once
#include <QAbstractTableModel>
#include <QVariantList>
#include <QVariantMap>

class ProductoTableModel : public QAbstractTableModel {
    Q_OBJECT
    QVariantList todos;
    QVariantList visibles;
    QString filtro;
    void filtrar();
public:
    explicit ProductoTableModel(QObject* parent = nullptr) : QAbstractTableModel(parent) {}
    int rowCount(const QModelIndex& parent = {}) const override;
    int columnCount(const QModelIndex& parent = {}) const override;
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;
    void actualizar(QVariantList filas);
    void buscar(const QString& texto);
    QVariantMap producto(int fila) const;
};
