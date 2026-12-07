# Manual de usuario — SIGCI v1.0.0
Sistema de Gestión y Control de Inventarios | Tecnología de Objetos – UNSA

## Instalación y arranque
Requiere Qt 6.8 o superior (kit compatible con compilador), C++20, CMake y Ninja. Seguir README. Ejecutar build/SIGCI.exe. La ruta SQLite se imprime en consola. Para ensayos ejecutar SIGCI.exe --demo, que utiliza otra carpeta de datos. Cerrar antes de respaldar el archivo.

## Operaciones
1. Categorías y Proveedores: crear registros; el RUC solo valida formato de 11 dígitos, no existencia SUNAT.
2. Productos: registrar código único, nombre, descripción, precio con dos decimales, mínimo y referencias. Stock inicial cero. Buscar por código/nombre y editar sin cambiar stock ni código. Desactivar solo con saldo cero; el historial se conserva.
3. Movimientos: seleccionar producto activo y entrada/salida positiva. Una salida superior al stock se rechaza. Ajuste indica saldo final y requiere motivo; no se aceptan ajustes sin cambio.
4. Alertas: muestra activos cuyo saldo es igual o inferior al mínimo. La recomendación supera el mínimo en una unidad; no predice demanda. Registrar entrada para reponer.
5. Reportes: exportar catálogo (precio en céntimos) o historial CSV, elegir destino local. La escritura se ejecuta en segundo plano y el estado aparece al terminar. No abrir el archivo hasta la confirmación.
6. Importar productos nuevos: UTF-8, coma, encabezado codigo,nombre,descripcion,precio,stock_minimo,categoria_id,proveedor_id. Usar IDs de los catálogos visibles en Reportes. No importa stocks ni modifica existentes. Si una fila falla se revierte todo. Ejemplo: EXP-001,Teclado,Demo,89.90,5,1,1.

## Errores y respaldo
Ante error leer mensaje, corregir datos y reintentar; no repetir una operación ya confirmada. Cerrar todas las instancias para copiar el archivo SQLite y sus auxiliares, si existen. Para reiniciar solo la base demo, moverla a una carpeta de respaldo y abrir --demo de nuevo. No borrar el historial de producción. El sistema es local, de un almacén, sin autenticación ni sincronización remota. Proteger los archivos y no publicar información real.
