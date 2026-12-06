# SIGCI v0.3.0 — Incremento MVC

Requiere la v0.2.0 con Producto, Categoria, Proveedor, test_modelos y DatabaseManager (esquema 2).

## Flujo

Main.qml → InventarioController → InventarioService → entidades de dominio / InventarioRepository → SQLite. La lectura se publica mediante ProductoTableModel (QAbstractTableModel). El controlador emite señales al actualizar los catálogos y el resumen.

## Criterios de aceptación

- Crear y editar categorías y proveedores.
- Crear productos asociados a una categoría y proveedor; precio en céntimos, stock inicial cero.
- Rechazar códigos duplicados, datos inválidos y referencias inexistentes.
- Buscar por nombre o código, editar sin cambiar existencias, desactivar sin existencias y reactivar.
- Conservar los registros tras cerrar y abrir SIGCI.
- Mostrar el resumen calculado desde SQLite.

## Verificación

Compilar con el kit Qt/MinGW/Ninja usado en v0.2.0. Ejecutar `ctest --test-dir build --output-on-failure`. Las pruebas de integración utilizan SQLite en memoria y no alteran los registros de la aplicación. Los resultados están pendientes de ejecución en el equipo de desarrollo. Además probar el flujo completo en la interfaz QML y registrar capturas y resultados reales. El registro transaccional de movimientos se incorpora en v0.4.0.
