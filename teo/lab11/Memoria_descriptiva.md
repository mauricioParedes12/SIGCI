# Memoria descriptiva — SIGCI v1.0.0
Tecnología de Objetos | UNSA

## Propósito y alcance
Aplicación de escritorio de un almacén que mantiene catálogo, movimientos, alertas, importación/exportación. Continuación del prototipo v0.4.0; la investigación compara tiempo y exactitud con un procedimiento manual. No es un ERP ni un sistema de predicción.

## Arquitectura
Vista QML (Main.qml, navegación y formularios) → InventarioController (QObject, propiedades y acciones) → InventarioService (reglas) → InventarioRepository (SQL parametrizado) → SQLite. ProductoTableModel adapta el catálogo a TableView. DatabaseManager crea esquema 3 y habilita claves foráneas. Entidades C++ independientes de la GUI. Las cantidades y precios se validan; precio en céntimos, stock entero no negativo. Los cambios de saldo y su historial comparten transacción.

## POO y patrones
MovimientoInventario abstracta, Entrada, Salida y Ajuste; despacho virtual y unique_ptr. Factory Method con creadores concretos, Adapter de CSVReader a FuenteProductos y Observer con señales/slots. Ver PATRONES.md para diagramas, participantes, costos y pruebas. No se fuerza sobrecarga de operadores. Templates y lambdas de pruebas y validación.

## Concurrencia y calidad
QtConcurrent recibe snapshot de valores, sin conexión SQLite compartida; QFutureWatcher devuelve estado al controlador y se espera al finalizar. Centralización de transacciones y reutilización del snapshot de alertas. Exportación atómica QSaveFile. La importación y consulta siguen síncronas; una carga masiva puede bloquear durante lectura/validación. El benchmark mide escritura, no tiempo total de consulta de BD ni FPS.

## Validación y limitaciones
CTest: ModelosDominio, MovimientosDominio, InventarioIntegracion y PatronesDiseno. Ensayos técnicos: 100 productos, 40 operaciones, 10 repeticiones; benchmark de 50 000 filas en dos modos. El protocolo y scripts se encuentran en teo/lab11. Resultados humanos deben medirse por separado. No generalizar a negocios reales desde datos sintéticos. Ver TRAZABILIDAD.md y PROTOCOLO.md.

## Reproducción y mantenimiento
Compilar con CMake según README. Revisar evidencia y registrar URL del commit final y versiones del entorno. Mantener los datos personales fuera de Git. Licencia de código propio a confirmar por los titulares; Qt conserva términos propios. Evitar actualizar el esquema sin migración y copia de respaldo.
