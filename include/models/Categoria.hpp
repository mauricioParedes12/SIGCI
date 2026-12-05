#pragma once

#include <string>

class Categoria {
private:
    int id;
    std::string nombre;
    std::string descripcion;

public:
    Categoria(
        int id,
        const std::string& nombre,
        const std::string& descripcion = ""
    );

    [[nodiscard]] int getId() const;

    [[nodiscard]]
    const std::string& getNombre() const;

    [[nodiscard]]
    const std::string& getDescripcion() const;

    void setNombre(const std::string& nombre);

    void setDescripcion(
        const std::string& descripcion
    );
};
