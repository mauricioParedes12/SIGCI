import csv, statistics, sys
with open(sys.argv[1],encoding='utf-8-sig',newline='') as f: filas=list(csv.DictReader(f))
if len(filas)!=10:raise SystemExit('Se esperaban diez repeticiones completas')
print('Tiempo medio de 40 operaciones (ms):',statistics.mean(float(x['tiempo_ms']) for x in filas))
print('Exactitud promedio (%):',statistics.mean(100*int(x['registros_correctos'])/int(x['registros_total']) for x in filas))
print('Rechazos correctos promedio (%):',statistics.mean(100*int(x['rechazos_correctos'])/int(x['rechazos_total']) for x in filas))
print('Movimientos por repetición:',[int(x['movimientos']) for x in filas])
