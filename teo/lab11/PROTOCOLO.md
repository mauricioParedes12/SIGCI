# Evaluación reproducible — laboratorio 11

Pregunta del laboratorio 10: ¿en qué medida SIGCI mejora el tiempo y la exactitud del registro respecto de hojas de cálculo? No confundir las pruebas de software con una comparación de personas.

## Ensayo funcional automatizado
`experimento_inventario.exe`: 100 productos sintéticos, 40 operaciones por repetición (10 entradas de 20, 10 salidas de 15, 10 salidas inválidas de 99 y 10 ajustes a 7). Una corrida de calentamiento y diez medidas en SQLite en memoria. Oráculo: 10 productos con 7 unidades, 90 con cero, 30 movimientos válidos, 10 rechazos. Exactitud = saldos correctos / 100 × 100; rechazo correcto = rechazos correctos / 10 × 100. El tiempo excluye preparación, consultas finales e interfaz. No se compara directamente con tiempos humanos.

## Experimento de concurrencia
`benchmark_reportes.exe`: 50 000 filas sintéticas, 10 pares, orden alternado, un calentamiento por modo. Exportación síncrona vs QtConcurrent del mismo snapshot, mismo serializador y archivos temporales equivalentes. Mide total, bloqueo inicial y cantidad de eventos del temporizador de 1 ms (proxy de capacidad de respuesta, no FPS). Verifica igualdad byte a byte; no promete acelerar el trabajo total. La consulta SQL del snapshot no está incluida. Registrar hardware, sistema, compilador, Qt, modo Release/Debug y carga de fondo.

## Comparación manual vs SIGCI
1. Usar `SIGCI.exe --demo` (base aislada). Con la app cerrada, respaldar/renombrar SOLO el sigci.db de la ruta demo impresa en consola antes de cada ensayo. No tocar la base normal. Crear categoría y proveedor de prueba en base vacía, IDs 1 y 1, importar `datos/productos_100.csv`.
2. En hoja de cálculo cargar los mismos códigos y stock 0, sin fórmulas automáticas de stock para la línea base manual; definir las reglas de entrada, salida y ajuste igual que SIGCI. En ambos métodos iniciar cronómetro después de preparar catálogo y leer instrucciones. Entregar al participante únicamente orden, código, tipo, cantidad y observación de `datos/operaciones.csv`; ocultar columnas de respuestas. Ejecutar las 40 tareas; detener cronómetro tras la última decisión. No corregir errores después del tiempo. Comparar los 100 saldos con `stock_esperado.csv` y registrar las 10 decisiones de rechazo. No sustituir tiempo humano por el del servicio.
3. Repetir con pares equivalentes, alternar qué método se ejecuta primero, usar participantes voluntarios identificados por códigos, sin datos personales. Registrar repeticiones reales (ideal 10 pares, informar si menos), condiciones y errores. El aprendizaje puede afectar repeticiones de las mismas tareas. Guardar copia de la hoja y CSV de saldos de SIGCI sin datos privados.
4. Copiar `datos/registro_manual.csv` a `resultados/mediciones_manual.csv` y completar filas manual/sigci por cada par. No inventar datos. Reducción tiempo = (media manual - media SIGCI)/media manual × 100. Exactitud y rechazo: reportar porcentajes y diferencia en puntos porcentuales. Discusión: muestra pequeña, tareas sintéticas, entrenamiento y ausencia de estudio de campo. Si no hay participantes, reportar solo ensayo técnico y no afirmar mejora frente a hojas de cálculo.

## Comandos PowerShell
```
New-Item -ItemType Directory -Force teo/lab11/resultados | Out-Null
ctest --test-dir build --output-on-failure | Tee-Object teo/lab11/resultados/ctest.txt
.\build\benchmark_reportes.exe | Set-Content -Encoding utf8 teo/lab11/resultados/reportes.csv
.\build\experimento_inventario.exe | Set-Content -Encoding utf8 teo/lab11/resultados/servicio.csv
python scripts/analizar_experimento.py teo/lab11/resultados/reportes.csv
python scripts/resumir_servicio.py teo/lab11/resultados/servicio.csv
# cuando haya datos humanos:
python scripts/analizar_experimento.py teo/lab11/resultados/reportes.csv teo/lab11/resultados/mediciones_manual.csv
```
Comprobar `$LASTEXITCODE` tras cada ejecutable; no usar resultados parciales si falla. No regenerar datos después de anotar mediciones (generar_experimento.py sobrescribe los datos base).
