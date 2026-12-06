#pragma once
#include "models/Producto.hpp"
#include <string_view>

// Cantidad positiva para entradas/salidas; stock objetivo para ajustes.
class MovimientoInventario {
    int cantidad_;
protected:
    explicit MovimientoInventario(int cantidad) : cantidad_(cantidad) {}
public:
    virtual ~MovimientoInventario() = default;
    [[nodiscard]] int cantidad() const noexcept { return cantidad_; }
    [[nodiscard]] virtual std::string_view tipo() const noexcept = 0;
    virtual void aplicar(Producto& producto) const = 0;
};
class Entrada final : public MovimientoInventario {
public:
    explicit Entrada(int cantidad);
    std::string_view tipo() const noexcept override { return "ENTRADA"; }
    void aplicar(Producto& producto) const override;
};
class Salida final : public MovimientoInventario {
public:
    explicit Salida(int cantidad);
    std::string_view tipo() const noexcept override { return "SALIDA"; }
    void aplicar(Producto& producto) const override;
};
class Ajuste final : public MovimientoInventario {
public:
    explicit Ajuste(int stockObjetivo);
    std::string_view tipo() const noexcept override { return "AJUSTE"; }
    void aplicar(Producto& producto) const override;
};
