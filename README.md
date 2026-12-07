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

## Patrones de diseño implementados

- Factory Method.
- Adapter.
- Observer.

## Estado del proyecto

v1.0.0 — desarrollo del laboratorio 11. Validar en el kit Qt de destino.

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

CTest registra cuatro ejecutables: ModelosDominio, MovimientosDominio, InventarioIntegracion y PatronesDiseno. Los dos primeros contienen 12 casos cada uno. El tercero verifica el esquema real, catálogo, reglas de stock, historial y rollback ante un fallo inducido. Véase `teo/lab10/avance-v0.4.0.md`.

En el laboratorio 11 se incorporan creadores polimórficos, el adaptador CSV y señales/slots como Observer; las exportaciones usan un snapshot y QtConcurrent. Véanse los documentos en `teo/lab11/`.

## Laboratorio 11

- Alertas: umbral inclusivo, sugerencia mínima de reposición; se actualizan tras los movimientos confirmados.
- Reportes: exportación CSV de catálogo e historial; importación de productos nuevos con stock cero, con rollback si alguna fila falla. El CSV de entrada usa IDs de categoría y proveedor existentes, no el formato de reporte.
- `SIGCI.exe --demo` usa una base independiente para ensayos; no elimina la base normal.
- `benchmark_reportes.exe` y `experimento_inventario.exe` generan CSV de mediciones reproducibles, sin tocar la base normal.
- Consulte `teo/lab11/PROTOCOLO.md`, `PATRONES.md`, `TRAZABILIDAD.md`, `EVIDENCIAS.md`, el Manual y la Memoria Descriptiva.
- No se ha concedido licencia en nombre de los autores: revisar `LICENSE.propuesta.txt` y renombrar a LICENSE si todos los titulares aceptan. Las bibliotecas Qt conservan su propia licencia.
