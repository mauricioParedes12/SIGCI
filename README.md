# SIGCI

Sistema de Gestión y Control de Inventarios.

Proyecto de investigación formativa desarrollado para el laboratorio de Tecnología de Objetos.

## Descripción

SIGCI es una aplicación de escritorio orientada al control de inventarios de pequeños negocios.

El sistema busca automatizar la gestión de productos, categorías, proveedores, entradas y salidas de almacén, alertas de stock y reportes.

## Tecnologías

- C++20
- Qt 6
- Qt Quick
- QML
- SQLite
- CMake
- Ninja
- Git

## Arquitectura

- Modelo-Vista-Controlador (MVC).
- Programación orientada a objetos.
- Servicios y repositorios.
- Patrones de diseño.

## Patrones de diseño previstos

- Factory Method.
- Adapter.
- Observer.

## Estado del proyecto

v0.4.0 — prototipo funcional para el laboratorio 10 (pendiente de validar la aplicación completa en Windows).

## Contexto académico

- Universidad Nacional de San Agustín de Arequipa.
- Escuela Profesional de Ingeniería de Sistemas.
- Curso: Tecnología de Objetos.
- Laboratorios 10 y 11.

## Compilación en Windows (PowerShell)

Usar el mismo kit de Qt y MinGW con el que se compiló v0.3.0. Ejemplo con las rutas del entorno de desarrollo:

```powershell
$qt = "C:\Qt\6.12.0\mingw_64"
$mingw = "C:\Qt\Tools\mingw1310_64"
$ninja = "C:\Qt\Tools\Ninja"
$env:Path = "$mingw\bin;$qt\bin;$ninja;$env:Path"
cmake -S . -B build -G Ninja "-DCMAKE_BUILD_TYPE=Debug" "-DCMAKE_PREFIX_PATH=$qt" "-DCMAKE_CXX_COMPILER=$mingw/bin/g++.exe" "-DCMAKE_MAKE_PROGRAM=$ninja/ninja.exe" "-DBUILD_TESTING=ON"
cmake --build build --parallel
ctest --test-dir build --output-on-failure
.\build\SIGCI.exe
```

## Uso del prototipo

1. Registrar una categoría y un proveedor.
2. Crear un producto con stock inicial cero.
3. Abrir Movimientos, seleccionar el producto y registrar una entrada.
4. Registrar una salida con cantidad positiva y no superior al stock disponible.
5. Registrar un ajuste con el stock final deseado (puede ser cero) y su justificación.
6. Consultar el historial, el catálogo y el resumen. Los cambios se conservan al reiniciar.

La base de datos se guarda en la ubicación local de la aplicación. La versión 0.4.0 migra automáticamente el esquema 2 a 3 y conserva los datos previos. Realizar una copia de seguridad antes de actualizar. Los saldos no nulos previos sin historial se documentan con un ajuste de apertura de migración.

## Pruebas

CTest registra tres ejecutables: ModelosDominio, MovimientosDominio e InventarioIntegracion. Los dos primeros contienen 12 casos cada uno. El tercero verifica el esquema real, catálogo, reglas de stock, historial y rollback ante un fallo inducido. Véase `teo/lab10/avance-v0.4.0.md`.

Los tres patrones de diseño siguen siendo candidatos para el laboratorio 11; la selección de clases de movimiento en el servicio no se presenta como Factory Method de GoF.
