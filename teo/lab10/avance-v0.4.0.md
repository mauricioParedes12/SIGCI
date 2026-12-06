# SIGCI v0.4.0 — Incremento funcional del laboratorio 10

## Alcance

Se conserva el catálogo de v0.3.0 y se añade el módulo de movimientos. El propósito es demostrar un flujo completo MVC que registra una operación, valida las reglas, actualiza SQLite y devuelve información a la interfaz.

## Flujo MVC

```mermaid
sequenceDiagram
    actor U as Usuario
    participant V as Main.qml
    participant C as InventarioController
    participant S as InventarioService
    participant R as InventarioRepository
    participant M as MovimientoInventario / Producto
    participant D as SQLite
    U->>V: Registrar movimiento
    V->>C: registrarMovimiento(id,tipo,cantidad,observacion)
    C->>S: Validar y crear movimiento
    S->>R: registrarMovimiento(id,movimiento,observacion)
    R->>D: Iniciar transacción y consultar producto
    R->>M: aplicar(producto)
    alt Operación válida
        R->>D: Actualizar stock e insertar historial
        R->>D: Commit
        C->>S: Recargar datos
        C-->>V: datosChanged
    else Error de dominio o persistencia
        R->>D: Rollback
        C-->>V: mensajeChanged
    end
```

## Diagrama de clases (incremento)

```mermaid
classDiagram
    class MovimientoInventario {
        <<abstract>>
        -int cantidad_
        +cantidad() int
        +tipo() string_view
        +aplicar(Producto) void
    }
    MovimientoInventario <|-- Entrada
    MovimientoInventario <|-- Salida
    MovimientoInventario <|-- Ajuste
    MovimientoInventario ..> Producto
    InventarioController --> InventarioService
    InventarioController *-- ProductoTableModel
    InventarioService --> InventarioRepository
    InventarioService ..> MovimientoInventario
    InventarioRepository ..> MovimientoInventario
    InventarioRepository ..> Producto
```

## Decisiones

- Precio en céntimos y stock entero, con comprobación de desbordamiento.
- Entrada y salida con cantidad estrictamente positiva; ajuste con cantidad absoluta final no negativa y motivo obligatorio. No se aceptan ajustes sin efecto.
- El stock y el historial se actualizan en una misma transacción. Si falla la inserción de historial, se revierte el cambio de stock. Se consulta el producto persistido en la transacción y se comprueba el stock anterior al actualizar.
- Los movimientos de productos inactivos se rechazan. Los productos con existencias no pueden desactivarse.
- El esquema pasa de 2 a 3. La migración registra saldos previos no nulos sin historial como ajustes de apertura, sin cambiar las cantidades.
- Las fechas se almacenan en UTC. No se implementan aún permisos, facturación, múltiples almacenes ni auditoría de usuarios.
- Factory Method y Adapter son candidatos creacional y estructural; Observer es un tercer candidato. La jerarquía polimórfica actual no equivale a Factory Method. Los tres se consolidarán en el laboratorio 11.

## Trazabilidad del incremento

| Requerimiento | Clase o módulo | Verificación |
|---|---|---|
| RF01–RF05: catálogo | InventarioController, InventarioService, InventarioRepository | InventarioIntegracion |
| RF06: entradas | Entrada | MovimientosDominio, InventarioIntegracion |
| RF07–RF08: salidas y validación | Salida, Producto | MovimientosDominio, InventarioIntegracion |
| RF09: ajustes | Ajuste, InventarioService | MovimientosDominio, InventarioIntegracion |
| RF12: historial | InventarioRepository, Main.qml | InventarioIntegracion, comprobación de interfaz |
| RNF04: integridad | InventarioRepository, DatabaseManager | Fallo inducido de inserción y rollback |

## Pruebas y evidencia

En el entorno de preparación (Linux, g++ C++20) se ejecutaron las pruebas de dominio: 12 casos de modelos y 12 de movimientos, todos exitosos. Las sentencias del esquema SQLite se probaron también de forma aislada con Python sqlite3, incluyendo migración desde el esquema anterior, restricciones y rollback. No se ejecutó la aplicación Qt ni su prueba de integración C++ en este entorno porque no está instalado Qt 6. El equipo debe ejecutar CTest y validar la interfaz Windows antes de publicar la etiqueta.

### Escenario manual de aceptación (datos de prueba)

Crear un producto activo con stock cero y mínimo 5, registrar entrada 20, salida 8, intentar salida 50 (debe rechazarse), ajustar a 5 con motivo «Conteo físico». Stock esperado: 0 → 20 → 12 → 12 → 5. Deben existir exactamente tres movimientos válidos y el producto debe aparecer en el conteo de stock crítico. Reiniciar y verificar persistencia. Si se usa un producto con historial previo, comprobar el incremento del número de registros en tres.

## Pendientes antes de entregar

- Completar los resultados reales de CTest y capturas de ejecución.
- Incorporar informe, matriz de antecedentes, trazabilidad completa, plan experimental y presentación en `teo/lab10/`.
- Identificar integrantes, fecha, versiones de software, URL del commit evaluado y licencia elegida por el equipo.
