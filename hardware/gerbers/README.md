# Gerbers y NC Drill | Fabrication files

Paquete original suministrado por el autor, conservado sin modificar. El nombre de la copia ZIP se normalizó para los enlaces del sitio; sus bytes y los de cada archivo interno son idénticos al original.

**[Descargar paquete original](GERBERS_SEMAFORO_SAN_LUIS.zip)**

| Archivo | Función / Purpose |
|---|---|
| [PCB1.GTL](PCB1.GTL) | Cobre superior / Top copper |
| [PCB1.GBL](PCB1.GBL) | Cobre inferior / Bottom copper |
| [PCB1.GTS](PCB1.GTS) | Máscara superior / Top solder mask |
| [PCB1.GBS](PCB1.GBS) | Máscara inferior / Bottom solder mask |
| [PCB1.GTO](PCB1.GTO) | Serigrafía superior / Top silkscreen |
| [PCB1.GKO](PCB1.GKO) | Contorno cerrado / Closed board outline |
| [PCB1-Plated.TXT](PCB1-Plated.TXT) | Taladros metalizados (123) / Plated drill holes (123) |
| [PCB1-NonPlated.TXT](PCB1-NonPlated.TXT) | Taladros no metalizados (1) / Non-plated drill hole (1) |

## Datos comprobados

- Exportación: Altium Designer 26.9.1 (10), según cabecera Gerber.
- Formato Gerber: milímetros, 4:4, coordenadas absolutas.
- Contorno: 110 × 60 mm, medido entre los ejes del trazado cerrado de PCB1.GKO (X=0 a 110 mm; Y=0 a 60 mm).
- NC Drill: métrico; 123 registros de perforaciones PTH y 1 NPTH.
- SHA-256 ZIP: `e9d8baae7ada53362197420b5f8cda33cbd3cd83d897650d7f7867a02c9e681f`.

No se ha verificado eléctricamente la revisión de 24 V ni se ha ejecutado un DRC o una revisión CAM completa. Consultar [expediente](../manufacturing.md) antes de ordenar fabricación.
