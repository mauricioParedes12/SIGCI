#include "models/Producto.hpp"

#include <limits>
#include <stdexcept>

Producto::Producto(
    int id,
    const std::string& codigo,
    const std::string& nombre,
    const std::string& descripcion,
    std::int64_t precioCentimos,
    int stockActual,
    int stockMinimo,
    int categoriaId,
    int proveedorId,
    bool activo
)
    : id(id),
      codigo(codigo),
      nombre(nombre),
      descripcion(descripcion),
      precioCentimos(precioCentimos),
      stockActual(stockActual),
      stockMinimo(stockMinimo),
      categoriaId(categoriaId),
      proveedorId(proveedorId),
      activo(activo)
{
    if (id < 0)
        throw std::invalid_argument("ID invalido");

    if (codigo.find_first_not_of(" \t\r\n")
        == std::string::npos)
        throw std::invalid_argument("Codigo obligatorio");

    setNombre(nombre);
    setPrecioCentimos(precioCentimos);
    setStockMinimo(stockMinimo);

    if (stockActual < 0)
        throw std::invalid_argument("Stock negativo");

    if (categoriaId <= 0 || proveedorId <= 0)
        throw std::invalid_argument(
            "Categoria o proveedor invalido"
        );
}

int Producto::getId() const {
    return id;
}

const std::string& Producto::getCodigo() const {
    return codigo;
}

const std::string& Producto::getNombre() const {
    return nombre;
}

const std::string& Producto::getDescripcion() const {
    return descripcion;
}

std::int64_t Producto::getPrecioCentimos() const {
    return precioCentimos;
}

int Producto::getStockActual() const {
    return stockActual;
}

int Producto::getStockMinimo() const {
    return stockMinimo;
}

int Producto::getCategoriaId() const {
    return categoriaId;
}

int Producto::getProveedorId() const {
    return proveedorId;
}

bool Producto::estaActivo() const {
    return activo;
}

bool Producto::necesitaReposicion() const {
    return activo && stockActual <= stockMinimo;
}

std::int64_t Producto::calcularValorInventario() const {
    if (stockActual > 0 &&
        precioCentimos >
        std::numeric_limits<std::int64_t>::max()
        / stockActual) {

        throw std::overflow_error(
            "Valor de inventario fuera de rango"
        );
    }

    return precioCentimos * stockActual;
}

void Producto::setNombre(const std::string& nombre) {
    if (nombre.find_first_not_of(" \t\r\n")
        == std::string::npos)
        throw std::invalid_argument("Nombre obligatorio");

    this->nombre = nombre;
}

void Producto::setDescripcion(
    const std::string& descripcion
) {
    this->descripcion = descripcion;
}

void Producto::setPrecioCentimos(std::int64_t precio) {
    if (precio < 0)
        throw std::invalid_argument("Precio negativo");

    precioCentimos = precio;
}

void Producto::setStockMinimo(int cantidad) {
    if (cantidad < 0)
        throw std::invalid_argument("Stock minimo invalido");

    stockMinimo = cantidad;
}

void Producto::incrementarStock(int cantidad) {
    if (!activo)
        throw std::logic_error("Producto inactivo");

    if (cantidad <= 0)
        throw std::invalid_argument("Cantidad invalida");

    if (cantidad >
        std::numeric_limits<int>::max() - stockActual)
        throw std::overflow_error("Stock fuera de rango");

    stockActual += cantidad;
}

void Producto::reducirStock(int cantidad) {
    if (!activo)
        throw std::logic_error("Producto inactivo");

    if (cantidad <= 0)
        throw std::invalid_argument("Cantidad invalida");

    if (cantidad > stockActual)
        throw std::runtime_error("Stock insuficiente");

    stockActual -= cantidad;
}

void Producto::activar() {
    activo = true;
}

void Producto::desactivar() {
    activo = false;
}
