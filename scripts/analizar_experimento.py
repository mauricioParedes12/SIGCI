"""Resume mediciones reales, sin rellenar ausencias. Solo biblioteca estándar."""
import csv, statistics, sys
from pathlib import Path
root=Path(__file__).resolve().parents[1]/'teo'/'lab11'
def leer(path):
    with Path(path).open(encoding='utf-8-sig',newline='') as f:return list(csv.DictReader(f))
def media(xs):return round(statistics.mean(xs),4)
def resumen(path):
    filas=leer(path)
    for modo in ('sincrono','concurrente'):
        grupo=[r for r in filas if r['modo']==modo]
        if not grupo:raise ValueError('Faltan mediciones de '+modo)
        print(modo,'n=',len(grupo),'total medio ms=',media([float(r['total_ms']) for r in grupo]),'bloqueo inicial medio ms=',media([float(r['bloqueo_inicial_ms']) for r in grupo]),'ticks medios=',media([int(r['ticks_ui']) for r in grupo]),'CSV identicos=',all(r['igual']=='1' for r in grupo))
def manual(path):
    filas=leer(path); pares={}
    for r in filas:
        k=(r['participante'],r['repeticion']); m=r['metodo'].strip().lower()
        if m not in ('manual','sigci'):raise ValueError('Metodo invalido')
        if m in pares.setdefault(k,{}):raise ValueError('Medicion duplicada')
        t=float(r['tiempo_s']);n=int(r['registros_total']);c=int(r['registros_correctos']);nr=int(r['rechazos_total']);cr=int(r['rechazos_correctos'])
        if t<=0 or n!=100 or nr!=10 or not 0<=c<=n or not 0<=cr<=nr:raise ValueError('Medicion fuera del protocolo')
        pares[k][m]=(t,100*c/n,100*cr/nr)
    completos=[x for x in pares.values() if len(x)==2]
    if not completos: print('No hay pares completos. Registrar mediciones reales primero.');return
    print('Pares completos:',len(completos),'Incompletos:',len(pares)-len(completos))
    for m in ('manual','sigci'):
        v=[x[m] for x in completos];print(m,'tiempo medio s=',media([x[0] for x in v]),'exactitud media %=',media([x[1] for x in v]),'rechazos correctos %=',media([x[2] for x in v]))
    a=statistics.mean(x['manual'][0] for x in completos);b=statistics.mean(x['sigci'][0] for x in completos);print('Reduccion tiempo %:',round((a-b)/a*100,2))
if __name__=='__main__':
    if len(sys.argv)<2:raise SystemExit('Uso: python scripts/analizar_experimento.py reportes.csv [mediciones_manual.csv]')
    resumen(sys.argv[1])
    if len(sys.argv)>2:manual(sys.argv[2])
