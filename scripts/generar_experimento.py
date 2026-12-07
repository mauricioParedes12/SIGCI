"""Genera casos sintéticos reproducibles. No realiza mediciones ni accede a datos privados."""
import csv
from pathlib import Path
root=Path(__file__).resolve().parents[1]/'teo'/'lab11'/'datos'
root.mkdir(parents=True,exist_ok=True)
def escribir(nombre,cabecera,filas):
    with (root/nombre).open('w',encoding='utf-8',newline='') as f:
        w=csv.writer(f);w.writerow(cabecera);w.writerows(filas)
# IDs 1 y 1: crear categoría y proveedor en una base de prueba nueva.
escribir('productos_100.csv',['codigo','nombre','descripcion','precio','stock_minimo','categoria_id','proveedor_id'],[(f'EXP-{i:03}',f'Producto {i}','Sintético','10.00',5,1,1) for i in range(1,101)])
# Tres movimientos por cada uno de diez productos; las salidas inválidas no modifican el saldo.
stock=[0]*101; ops=[]
for i in range(1,11):
    for tipo,cantidad in [('ENTRADA',20),('SALIDA',15),('SALIDA',99),('AJUSTE',7)]:
        antes=stock[i]; valido=tipo!='SALIDA' or cantidad<=antes
        if valido: stock[i]=antes+cantidad if tipo=='ENTRADA' else antes-cantidad if tipo=='SALIDA' else cantidad
        ops.append((len(ops)+1,f'EXP-{i:03}',tipo,cantidad,'Conteo de prueba' if tipo=='AJUSTE' else 'Prueba',int(valido),antes,stock[i]))
escribir('operaciones.csv',['orden','codigo','tipo','cantidad','observacion','aceptado_esperado','stock_anterior','stock_final'],ops)
escribir('stock_esperado.csv',['codigo','stock_final'],[(f'EXP-{i:03}',stock[i]) for i in range(1,101)])
escribir('registro_manual.csv',['participante','repeticion','metodo','tiempo_s','registros_correctos','registros_total','rechazos_correctos','rechazos_total'],[])
