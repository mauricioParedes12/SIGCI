#include "models/Categoria.hpp"

#include <stdexcept>

Categoria::Categoria(
    int id,
    const std::string& nombre,
    const std::string& descripcion
)
    : id(id),
      descripcion(descripcion)
{
    if (id < 0)
        throw std::invalid_argument("ID invalido");

    setNombre(nombre);
}

int Categoria::getId() const {
    return id;
}

const std::string& Categoria::getNombre() const {
    return nombre;
}

const std::string& Categoria::getDescripcion() const {
    return descripcion;
}

void Categoria::setNombre(
    const std::string& nombre
) {
    if (nombre.find_first_not_of(" \t\r\n")
        == std::string::npos)
        throw std::invalid_argument(
            "Nombre de categoria obligatorio"
        );

    this->nombre = nombre;
}

void Categoria::setDescripcion(
    const std::string& descripcion
) {
    this->descripcion = descripcion;
}
