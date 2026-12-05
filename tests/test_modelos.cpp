#include "models/Producto.hpp"
#include "models/Categoria.hpp"
#include "models/Proveedor.hpp"

#include <iostream>
#include <stdexcept>

void verificar(bool condicion, const char* mensaje) {
    if (!condicion)
        throw std::runtime_error(mensaje);
}

template <typename Excepcion, typename Funcion>
void verificarExcepcion(Funcion operacion) {
    try {
        operacion();
    }
    catch (const Excepcion&) {
        return;
    }

    throw std::runtime_error(
        "No se produjo la excepcion esperada"
    );
}

int main() {
    int exitosas = 0;
    int fallidas = 0;

    auto ejecutar = [&](const char* nombre, auto prueba) {
        try {
            prueba();

            std::cout << "[OK] " << nombre << '\n';
            ++exitosas;
        }
        catch (const std::exception& error) {
            std::cerr << "[ERROR] " << nombre
                      << ": " << error.what() << '\n';

            ++fallidas;
        }
    };

    auto crearProducto = []() {
        return Producto(
            1,
            "PROD-001",
            "Teclado",
            "Teclado USB",
            8990,
            20,
            5,
            1,
            1
        );
    };

    ejecutar("Creacion de producto", [&]() {
        auto p = crearProducto();

        verificar(p.getStockActual() == 20,
                  "Stock inicial incorrecto");

        verificar(p.getNombre() == "Teclado",
                  "Nombre incorrecto");
    });

    ejecutar("Entrada de stock", [&]() {
        auto p = crearProducto();

        p.incrementarStock(10);

        verificar(p.getStockActual() == 30,
                  "Entrada incorrecta");
    });

    ejecutar("Salida de stock", [&]() {
        auto p = crearProducto();

        p.reducirStock(8);

        verificar(p.getStockActual() == 12,
                  "Salida incorrecta");
    });

    ejecutar("Rechazo de stock insuficiente", [&]() {
        auto p = crearProducto();

        verificarExcepcion<std::runtime_error>([&]() {
            p.reducirStock(30);
        });

        verificar(p.getStockActual() == 20,
                  "El stock no debio cambiar");
    });

    ejecutar("Alerta de reposicion", [&]() {
        auto p = crearProducto();

        p.reducirStock(15);

        verificar(p.necesitaReposicion(),
                  "No se detecto stock minimo");
    });

    ejecutar("Calculo del valor de existencias", [&]() {
        auto p = crearProducto();

        verificar(
            p.calcularValorInventario() == 179800,
            "Valor de inventario incorrecto"
        );
    });

    ejecutar("Rechazo de precio negativo", [&]() {
        auto p = crearProducto();

        verificarExcepcion<std::invalid_argument>([&]() {
            p.setPrecioCentimos(-100);
        });
    });

    ejecutar("Rechazo de entrada negativa", [&]() {
        auto p = crearProducto();

        verificarExcepcion<std::invalid_argument>([&]() {
            p.incrementarStock(-5);
        });
    });

    ejecutar("Producto inactivo", [&]() {
        auto p = crearProducto();

        p.desactivar();

        verificarExcepcion<std::logic_error>([&]() {
            p.incrementarStock(5);
        });
    });

    ejecutar("Creacion de categoria", []() {
        Categoria c(1, "Tecnologia");

        verificar(c.getNombre() == "Tecnologia",
                  "Categoria incorrecta");
    });

    ejecutar("Creacion de proveedor", []() {
        Proveedor p(1, "Proveedor de prueba", "20123456789");

        verificar(p.getRuc().size() == 11,
                  "RUC incorrecto");
    });

    ejecutar("Rechazo de RUC invalido", []() {
        verificarExcepcion<std::invalid_argument>([]() {
            Proveedor p(1, "Proveedor", "123");
        });
    });

    std::cout << "\nPruebas exitosas: " << exitosas
              << "\nPruebas fallidas: " << fallidas
              << '\n';

    return fallidas == 0 ? 0 : 1;
}
