#include "models/MovimientoInventario.hpp"
#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>

void comprobar(bool ok, const char* mensaje) { if (!ok) throw std::runtime_error(mensaje); }
template<class E, class F> void rechazar(F f) {
    try { f(); } catch (const E&) { return; }
    throw std::runtime_error("Se esperaba una excepcion.");
}
int main() {
    int n=0;
    try {
        auto probar=[&](const char* nombre, auto f) { f(); ++n; std::cout << "[OK] " << nombre << '\n'; };
        auto producto=[](int stock=10, bool activo=true){return Producto(1,"P-1","Teclado","",8990,stock,5,1,1,activo);};
        probar("Entrada polimorfica",[&]{auto p=producto(); std::unique_ptr<MovimientoInventario> m=std::make_unique<Entrada>(7);m->aplicar(p);comprobar(p.getStockActual()==17,"Entrada");});
        probar("Salida",[&]{auto p=producto();Salida(4).aplicar(p);comprobar(p.getStockActual()==6,"Salida");});
        probar("Salida exacta",[&]{auto p=producto();Salida(10).aplicar(p);comprobar(p.getStockActual()==0,"Salida exacta");});
        probar("Salida insuficiente",[&]{auto p=producto();rechazar<std::runtime_error>([&]{Salida(11).aplicar(p);});comprobar(p.getStockActual()==10,"Cambio invalido");});
        probar("Entrada cero",[]{rechazar<std::invalid_argument>([]{Entrada m(0);});});
        probar("Salida negativa",[]{rechazar<std::invalid_argument>([]{Salida m(-1);});});
        probar("Ajuste hacia arriba",[&]{auto p=producto();Ajuste(20).aplicar(p);comprobar(p.getStockActual()==20,"Ajuste");});
        probar("Ajuste a cero",[&]{auto p=producto();Ajuste(0).aplicar(p);comprobar(p.getStockActual()==0,"Ajuste");});
        probar("Ajuste negativo",[]{rechazar<std::invalid_argument>([]{Ajuste m(-1);});});
        probar("Ajuste sin cambio",[&]{auto p=producto();rechazar<std::invalid_argument>([&]{Ajuste(10).aplicar(p);});});
        probar("Producto inactivo",[&]{auto p=producto(10,false);rechazar<std::logic_error>([&]{Entrada(1).aplicar(p);});rechazar<std::logic_error>([&]{Salida(1).aplicar(p);});rechazar<std::logic_error>([&]{Ajuste(0).aplicar(p);});});
        probar("Desbordamiento de stock",[&]{auto p=producto(std::numeric_limits<int>::max());rechazar<std::overflow_error>([&]{Entrada(1).aplicar(p);});comprobar(p.getStockActual()==std::numeric_limits<int>::max(),"Stock alterado");});
        std::cout << "Casos exitosos: " << n << '\n'; return 0;
    } catch(const std::exception& e) {std::cerr << "[ERROR] " << e.what() << '\n';return 1;}
}
