#include "models/MovimientoInventario.hpp"
#include <stdexcept>

Entrada::Entrada(int cantidad) : MovimientoInventario(cantidad) {
    if (cantidad <= 0) throw std::invalid_argument("La entrada debe ser positiva.");
}
Salida::Salida(int cantidad) : MovimientoInventario(cantidad) {
    if (cantidad <= 0) throw std::invalid_argument("La salida debe ser positiva.");
}
Ajuste::Ajuste(int stockObjetivo) : MovimientoInventario(stockObjetivo) {
    if (stockObjetivo < 0) throw std::invalid_argument("El stock objetivo no puede ser negativo.");
}
void Entrada::aplicar(Producto& producto) const { producto.incrementarStock(cantidad()); }
void Salida::aplicar(Producto& producto) const { producto.reducirStock(cantidad()); }
void Ajuste::aplicar(Producto& producto) const {
    if (!producto.estaActivo()) throw std::logic_error("Producto inactivo.");
    const int anterior = producto.getStockActual();
    if (cantidad() == anterior) throw std::invalid_argument("El ajuste no modifica las existencias.");
    if (cantidad() > anterior) producto.incrementarStock(cantidad() - anterior);
    else producto.reducirStock(anterior - cantidad());
}
