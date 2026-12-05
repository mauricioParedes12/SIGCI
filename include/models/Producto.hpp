#pragma once

#include <cstdint>
#include <string>

class Producto {
private:
    int id;
    std::string codigo;
    std::string nombre;
    std::string descripcion;

    std::int64_t precioCentimos;

    int stockActual;
    int stockMinimo;
    int categoriaId;
    int proveedorId;

    bool activo;

public:
    Producto(
        int id,
        const std::string& codigo,
        const std::string& nombre,
        const std::string& descripcion,
        std::int64_t precioCentimos,
        int stockActual,
        int stockMinimo,
        int categoriaId,
        int proveedorId,
        bool activo = true
    );

    [[nodiscard]] int getId() const;
    [[nodiscard]] const std::string& getCodigo() const;
    [[nodiscard]] const std::string& getNombre() const;
    [[nodiscard]] const std::string& getDescripcion() const;

    [[nodiscard]] std::int64_t getPrecioCentimos() const;

    [[nodiscard]] int getStockActual() const;
    [[nodiscard]] int getStockMinimo() const;
    [[nodiscard]] int getCategoriaId() const;
    [[nodiscard]] int getProveedorId() const;

    [[nodiscard]] bool estaActivo() const;
    [[nodiscard]] bool necesitaReposicion() const;

    [[nodiscard]] std::int64_t calcularValorInventario() const;

    void setNombre(const std::string& nombre);
    void setDescripcion(const std::string& descripcion);
    void setPrecioCentimos(std::int64_t precio);
    void setStockMinimo(int cantidad);

    void incrementarStock(int cantidad);
    void reducirStock(int cantidad);

    void activar();
    void desactivar();
};
