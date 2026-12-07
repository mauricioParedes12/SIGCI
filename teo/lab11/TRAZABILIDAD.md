# Matriz final de trazabilidad

| Requerimiento | Componente | Evidencia / criterio |
|---|---|---|
| RF01–03 productos | InventarioController, ProductoTableModel, InventarioService | InventarioIntegracion; crear, editar, buscar, SKU único |
| RF04–05 catálogos | Categoria, Proveedor, repositorio | InventarioIntegracion; altas y ediciones, FK |
| RF06–09 movimientos | Entrada/Salida/Ajuste, Factory, repositorio | MovimientosDominio, InventarioIntegracion; no negativo, ajuste justificado, rollback |
| RF10 alertas | alertasDe, stockCambiado | PatronesDiseno; umbral inclusivo, notificación después de commit |
| RF11–13 reportes, historial, exportación | exportarDatos, CSVAdapter, QML Reportes | PatronesDiseno; CSV correcto, importación atómica, historial |
| RNF01 rendimiento | QtConcurrent, QFutureWatcher | benchmark_reportes; medir total y bloqueo |
| RNF02 mantenibilidad | MVC, patrones, transaccion | revisión antes/después y pruebas |
| RNF03–04 integridad | SQL parametrizado, transacciones | InventarioIntegracion y PatronesDiseno; rollback |
| RNF05 usabilidad | QML formularios y navegación | prueba de aceptación, tiempos humanos si se ejecutan |
| RNF06 persistencia | DatabaseManager, SQLite | reinicio con mismos registros y pruebas de esquema |
| RNF07 portabilidad | CMake + Qt | compilación en kit documentado |
| RNF08 confiabilidad | validaciones y manejo de errores | CTest, salida inválida, CSV inválido |

La matriz indica la evidencia que debe comprobarse en Windows; no sustituye el registro de resultados. El catálogo usa baja lógica, no borrado físico de historial. No se implementa control multiusuario ni roles diferenciados.
