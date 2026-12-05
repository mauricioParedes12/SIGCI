#include "models/Proveedor.hpp"

#include <algorithm>
#include <stdexcept>

Proveedor::Proveedor(
    int id,
    const std::string& nombre,
    const std::string& ruc,
    const std::string& telefono,
    const std::string& correo,
    const std::string& direccion
)
    : id(id),
      telefono(telefono),
      direccion(direccion)
{
    if (id < 0)
        throw std::invalid_argument("ID invalido");

    setNombre(nombre);
    setRuc(ruc);
    setCorreo(correo);
}

int Proveedor::getId() const {
    return id;
}

const std::string& Proveedor::getNombre() const {
    return nombre;
}

const std::string& Proveedor::getRuc() const {
    return ruc;
}

const std::string& Proveedor::getTelefono() const {
    return telefono;
}

const std::string& Proveedor::getCorreo() const {
    return correo;
}

const std::string& Proveedor::getDireccion() const {
    return direccion;
}

void Proveedor::setNombre(
    const std::string& nombre
) {
    if (nombre.find_first_not_of(" \t\r\n")
        == std::string::npos)
        throw std::invalid_argument(
            "Nombre de proveedor obligatorio"
        );

    this->nombre = nombre;
}

void Proveedor::setRuc(const std::string& ruc) {
    if (ruc.size() != 11 ||
        !std::all_of(
            ruc.begin(),
            ruc.end(),
            [](char c) {
                return c >= '0' && c <= '9';
            }
        )) {
        throw std::invalid_argument(
            "El RUC debe contener 11 digitos"
        );
    }

    this->ruc = ruc;
}

void Proveedor::setTelefono(
    const std::string& telefono
) {
    this->telefono = telefono;
}

void Proveedor::setCorreo(
    const std::string& correo
) {
    if (!correo.empty() &&
        correo.find('@') == std::string::npos)
        throw std::invalid_argument("Correo invalido");

    this->correo = correo;
}

void Proveedor::setDireccion(
    const std::string& direccion
) {
    this->direccion = direccion;
}
