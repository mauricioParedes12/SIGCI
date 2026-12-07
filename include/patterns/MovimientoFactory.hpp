#pragma once
#include "models/MovimientoInventario.hpp"
#include <memory>
// GoF Factory Method: el creador abstracto define el contrato de creación.
class MovimientoFactory {
public:
    virtual ~MovimientoFactory() = default;
    [[nodiscard]] virtual std::unique_ptr<MovimientoInventario> crear(int cantidad) const = 0;
};
class EntradaFactory final : public MovimientoFactory {
public: std::unique_ptr<MovimientoInventario> crear(int n) const override { return std::make_unique<Entrada>(n); }
};
class SalidaFactory final : public MovimientoFactory {
public: std::unique_ptr<MovimientoInventario> crear(int n) const override { return std::make_unique<Salida>(n); }
};
class AjusteFactory final : public MovimientoFactory {
public: std::unique_ptr<MovimientoInventario> crear(int n) const override { return std::make_unique<Ajuste>(n); }
};
