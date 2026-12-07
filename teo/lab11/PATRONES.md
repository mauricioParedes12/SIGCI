# Patrones, decisiones y calidad

## Factory Method (creacional)
Problema: separar construcción concreta de movimientos de su consumo. `MovimientoFactory::crear(int)` virtual devuelve `unique_ptr<MovimientoInventario>`; `EntradaFactory`, `SalidaFactory`, `AjusteFactory` sobrescriben el método. `InventarioService` selecciona creador y usa la interfaz. Beneficio: cada creador encapsula construcción; costo: tres clases y una selección explícita que todavía debe ampliarse para un tipo nuevo. Prueba: `test_patrones.cpp` valida cada tipo creado.
```mermaid
classDiagram
MovimientoFactory <|-- EntradaFactory
MovimientoFactory <|-- SalidaFactory
MovimientoFactory <|-- AjusteFactory
MovimientoFactory ..> MovimientoInventario
EntradaFactory ..> Entrada
SalidaFactory ..> Salida
AjusteFactory ..> Ajuste
MovimientoInventario <|-- Entrada
MovimientoInventario <|-- Salida
MovimientoInventario <|-- Ajuste
```
## Adapter (estructural)
Problema: CSV externo no coincide con los objetos del servicio. Target `FuenteProductos`, Adaptee `CSVReader`, Adapter `CSVAdapter`, cliente `InventarioService::importar`. El adaptador verifica columnas y convierte a `ProductoImportado`; el servicio valida reglas y guarda dentro de transacción. Beneficio: otra fuente puede implementar el contrato; costo: parser, validación y mantenimiento del formato. Pruebas: comillas con coma, rechazo duplicado y rollback completo.
```mermaid
classDiagram
FuenteProductos <|.. CSVAdapter
CSVAdapter ..> CSVReader
InventarioService ..> FuenteProductos
CSVAdapter ..> ProductoImportado
```
## Observer (comportamiento)
Problema: alertar después de un cambio confirmado sin acoplar servicio a la vista. Subject `InventarioService` emite `stockCambiado(id)` tras commit; observador `InventarioController` se suscribe por señal/slot y emite `avisoStockChanged`; QML se enlaza a propiedades. Qt gestiona desconexión por ciclo de vida. Beneficio: nuevos suscriptores sin modificar emisor; costo: orden de eventos y manejo de errores posteriores al commit. Prueba: no emitir ante una salida rechazada y emitir al alcanzar mínimo.
```mermaid
sequenceDiagram
participant S as InventarioService
participant R as Repositorio
participant C as InventarioController
participant V as QML
S->>R: registrarMovimiento
R-->>S: commit exitoso
S-->>C: stockCambiado(id)
C-->>V: avisoStockChanged
```

## Dos mejoras de calidad
- Antes: lógica de inicio, commit y rollback duplicada en escrituras. Después: `InventarioRepository::transaccion` centraliza transacciones y se reutiliza en movimientos/importación. Comprobación: test de fallo inducido y duplicado mantienen stock e historial.
- Antes: alerta requería consulta adicional de productos en `cargar`. Después: `InventarioService::alertasDe(filas)` reutiliza el mismo snapshot para reducir consulta y mantener coherencia. Comprobación: revisión de código y pruebas de umbral. La notificación de movimiento aún consulta las alertas, deliberadamente; no afirmar eliminación de todas las consultas.
- Exportación desacoplada: `exportarDatos` funciona sin repositorio; QtConcurrent recibe únicamente valores copiados, sin compartir conexión SQL. QFutureWatcher notifica fin en hilo GUI; un trabajo simultáneo por controlador; espera al destruirlo. QSaveFile evita reporte parcial. Pruebas de igualdad síncrono/concurrente; medir antes de afirmar reducción del bloqueo.
- POO: clases MovimientoInventario y derivadas, RAII unique_ptr y objetos Qt, templates de pruebas, lambda de validación de RUC y notificaciones; no se fuerza sobrecarga de operadores.
