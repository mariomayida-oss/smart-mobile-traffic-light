# Hardware y manufactura | Hardware & manufacturing

Revisión nominal 24 VDC, dos capas y tres canales. El prototipo físico está documentado en la galería. Se incluyen los Gerbers y NC Drill originales, conservados byte por byte. El PDF y las dos sesiones CAM están incluidos; los archivos editables de Altium, BOM y reportes aún no se han recibido. No hay Gerbers sintéticos ni archivos de otra PCB.

- [Inventario y guía de fabricación](manufacturing.md)
- [ZIP original de fabricación](gerbers/GERBERS_SEMAFORO_SAN_LUIS.zip)
- [Gerbers y NC Drill](gerbers/README.md)
- [Proyecto Altium y esquemático](altium/README.md)
- [Lista de materiales](bom/README.md)
- [Reportes de verificación](reports/README.md)
- [Documentación de ensamble](assembly/README.md)

Confirmar que todos los archivos pertenecen a una misma revisión y que representan la implementación de 24 V antes de fabricar. Las dimensiones de PCB de 110 × 60 mm están confirmadas mediante PCB1.GKO. Los diagramas públicos son funcionales, no sustituyen el esquemático. Publicar únicamente materiales autorizados.

## Actualización de documentación

El PDF y ambos CAM están incluidos. `CAMtastic1.Cam` es la sesión Gerber y `CAMtastic2.Cam` la de taladros PTH/NPTH. Los TXT originales siguen siendo los archivos de perforaciones para fabricación. El PDF conserva etiquetas 12V; no es una liberación verificada de 24 V. J1 es JST-VH según el PDF, J2–J4 JST-XH. Los CAM contienen rutas locales: revisar antes de hacer público.
