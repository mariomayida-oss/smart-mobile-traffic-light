# Expediente de fabricación | Manufacturing package

## Estado de la documentación

El ZIP original y los ocho archivos Gerber/NC Drill están **incluidos**, con integridad comprobada y sin cambios en sus bytes. El contorno PCB1.GKO confirma 110 × 60 mm; se contaron 123 perforaciones PTH y 1 NPTH. [Descargar ZIP original](gerbers/GERBERS_SEMAFORO_SAN_LUIS.zip). El PDF y las dos sesiones CAM están incluidos. El proyecto editable, BOM y reportes siguen pendientes. No se acredita aún que la exportación corresponda a la revisión eléctrica de 24 V.

| Archivo o grupo | Función | Destino |
|---|---|---|
| GERBERS_SEMAFORO_SAN_LUIS.zip | Paquete original suministrado (incluido) | `hardware/gerbers/GERBERS_SEMAFORO_SAN_LUIS.zip` |
| PCB1.GTL | Cobre superior | `hardware/gerbers/` |
| PCB1.GBL | Cobre inferior | `hardware/gerbers/` |
| PCB1.GTS | Máscara superior | `hardware/gerbers/` |
| PCB1.GBS | Máscara inferior | `hardware/gerbers/` |
| PCB1.GTO | Serigrafía superior | `hardware/gerbers/` |
| PCB1.GKO | Contorno cerrado, 110 × 60 mm | `hardware/gerbers/` |
| PCB1-Plated.TXT | NC Drill metalizado (PTH) | `hardware/gerbers/` |
| PCB1-NonPlated.TXT | NC Drill no metalizado (NPTH) | `hardware/gerbers/` |
| PCB1.PcbDoc | Diseño de PCB editable | `hardware/altium/PCB1.PcbDoc` |
| .PrjPcb, .SchDoc, .OutJob y librerías propias | Proyecto, esquemáticos, configuración de exportación y dependencias | `hardware/altium/` (conservar nombres reales) |
| schematic.pdf | Esquemático exportado | `hardware/schematic.pdf` |
| bom.csv o bom.xlsx | BOM original (exportar si no existe) | `hardware/bom/` |
| drc.pdf | Reporte DRC exportado (si se generó) | `hardware/reports/drc.pdf` |
| assembly.pdf | Plano de ensamble (si existe) | `hardware/assembly/assembly.pdf` |
| pick-and-place.csv | Posiciones y orientación, solo si se requiere montaje automático | `hardware/assembly/pick-and-place.csv` |
| fabrication-notes.pdf | Especificaciones de fabricación, si existen | `hardware/reports/fabrication-notes.pdf` |

## Revisión previa a una nueva fabricación

1. Identificar la revisión exacta de PCB, esquemático y BOM; verificar la entrada nominal de 24 V, regulación de 5 V y componentes definitivos.
2. Abrir el paquete en un visor Gerber y revisar unidades, contorno cerrado, dimensiones, alineación entre cobre, máscaras y NC Drill; incluir cualquier otra capa que realmente requiera la revisión (p. ej., serigrafía inferior o pasta si corresponde).
3. Revisar el DRC de esa revisión. Se confirmaron 123 perforaciones PTH y 1 NPTH en los archivos recibidos. No se dispone del reporte DRC de esta revisión.
4. Confirmar espesor, material, peso de cobre, acabado y tolerancias con la orden real del fabricante. No se presuponen esos valores.
5. Comparar BOM y diseño; comprobar polaridad y pinout, corrientes, márgenes de tensión y disipación. Para ensamble automático, comprobar la correspondencia BOM/CPL y la orientación de componentes.
6. Conservar el ZIP original intacto como evidencia y generar una nueva exportación identificada por revisión si hubo cambios. No renombrar los archivos internos de un paquete de fabricación sin verificar el conjunto.

La página web es una ficha de documentación, no una liberación de diseño para producción. No se publican cotizaciones, información interna ni materiales de terceros sin permiso.

## Actualización de documentación

El PDF y ambos CAM están incluidos. `CAMtastic1.Cam` es la sesión Gerber y `CAMtastic2.Cam` la de taladros PTH/NPTH. Los TXT originales siguen siendo los archivos de perforaciones para fabricación. El PDF conserva etiquetas 12V; no es una liberación verificada de 24 V. J1 es JST-VH según el PDF, J2–J4 JST-XH. Los CAM contienen rutas locales: revisar antes de hacer público.
