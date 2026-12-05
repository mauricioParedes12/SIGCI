#pragma once

#include <string>

class Proveedor {
private:
    int id;
    std::string nombre;
    std::string ruc;
    std::string telefono;
    std::string correo;
    std::string direccion;

public:
    Proveedor(
        int id,
        const std::string& nombre,
        const std::string& ruc,
        const std::string& telefono = "",
        const std::string& correo = "",
        const std::string& direccion = ""
    );

    [[nodiscard]] int getId() const;
    [[nodiscard]] const std::string& getNombre() const;
    [[nodiscard]] const std::string& getRuc() const;
    [[nodiscard]] const std::string& getTelefono() const;
    [[nodiscard]] const std::string& getCorreo() const;
    [[nodiscard]] const std::string& getDireccion() const;

    void setNombre(const std::string& nombre);
    void setRuc(const std::string& ruc);
    void setTelefono(const std::string& telefono);
    void setCorreo(const std::string& correo);
    void setDireccion(const std::string& direccion);
};
