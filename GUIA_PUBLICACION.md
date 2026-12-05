# Guía de integración y publicación

## 1. Material ya integrado

- `assets/pcb/pcb-3d-top.png` y `pcb-3d-bottom.png`: renders 3D originales.
- `assets/pcb/pcb-annotated.png`: identificación sobre el render original (no modifica la geometría).
- `assets/enclosure/enclosure-iso.png`: render isométrico de SolidWorks.
- `assets/enclosure/enclosure-open.png`: fotografía real del montaje.
- `assets/enclosure/enclosure-dimensions.png`: recorte de las vistas y cotas del plano original, sin marco ni cajetín.
- `assets/tests/pcb-assembled.png`: fotografía del ensamble.
- `firmware/traffic_light/traffic_light.ino`: código original completo.
- `software/interface-preview.html`: vista previa estática reconstruida del HTML del firmware.

## 2. Evidencias adicionales (opcionales para completar la ficha)

No se sustituyeron imágenes de cobre por renders 3D. Si deseas incorporar estas evidencias, guarda los archivos con los nombres indicados y agrega su figura al apartado correspondiente de `index.html` (puedes duplicar una figura existente y cambiar su `src`, título y descripción). También añade la referencia en README.md.

| Archivo | Contenido | Sección |
|---|---|---|
| assets/pcb/pcb-top.png | Captura 2D de Top Layer aislada en Altium | Hardware |
| assets/pcb/pcb-bottom.png | Captura 2D de Bottom Layer aislada | Hardware |
| assets/pcb/connector-map.png | Mapa de conectores con polaridad y pin 1 verificados | Interfaces |
| assets/enclosure/enclosure-exploded.png | Vista explosionada del CAD | Carcasa |
| assets/tests/system-test.png | Foto real de la torreta funcionando | Validación |
| assets/software/web-interface.png | Captura real de interfaz desde un teléfono conectado | Software |

En `hardware/altium/` coloca esquemáticos y PCB autorizados. Los archivos de fabricación ya están integrados en `hardware/gerbers/`; añade la BOM original cuando esté disponible. En `mechanical/cad/` y `mechanical/stl/` coloca los modelos autorizados. Completa `docs/validation.md` con mediciones reales. Las dimensiones 110 × 60 mm de PCB fueron verificadas mediante PCB1.GKO. Confirma el pinout de conectores y las características eléctricas antes de declararlas definitivas.

## 3. Publicar en GitHub Pages

1. Descomprime el ZIP y abre `index.html` para una revisión local. Las imágenes y el visor de código ya están incluidos.
2. Abre tu repositorio existente en GitHub. En la raíz, usa Add file > Upload files y sube todos los archivos y carpetas del ZIP, reemplazando los anteriores. No subas el ZIP como único archivo.
3. Realiza el commit. En Settings > Pages selecciona Deploy from a branch, `main`, `/(root)` y guarda.
4. Abre la URL publicada que muestra GitHub Pages. Comprueba la galería, idioma, demo y descarga del firmware.

Antes de publicar, verifica que tienes autorización para compartir firmware, imágenes y diseños del proyecto. El sketch original contiene referencias corporativas y contraseña de demostración; cambia la contraseña en `WiFi.softAP()` para cualquier operación real y revisa qué información se puede hacer pública. No se asignó licencia sin autorización. No se ha publicado directamente a GitHub.

## 4. Anexar el expediente original de fabricación

1. El ZIP original `GERBERS_SEMAFORO_SAN_LUIS.zip` y sus ocho archivos extraídos ya se encuentran en `hardware/gerbers/`. No necesitas volver a copiarlos.
2. Copia el proyecto editable completo a `hardware/altium/`; el esquemático PDF y las sesiones CAM ya están incorporados.
3. Coloca la BOM original en `hardware/bom/bom.csv` o `hardware/bom/bom.xlsx`. Coloca reportes y documentos de ensamble en las rutas de [inventario](hardware/manufacturing.md).
4. Verifica que todos correspondan a la revisión eléctrica de 24 V. No mezcles archivos de revisiones ni de otros proyectos.
5. Sube las carpetas al repositorio. Los enlaces de descarga de la sección Manufactura se habilitan al detectar los archivos publicados con los nombres exactos. Si tienes otros nombres, conserva los originales y actualiza el inventario y las rutas de `index.html`.

El paquete actual incluye los Gerbers y NC Drill originales; todavía faltan la BOM, fuentes de Altium y demás reportes. Verifica la revisión eléctrica y las condiciones de fabricación antes de realizar un nuevo pedido.

## Actualización de documentación

El PDF y ambos CAM están incluidos. `CAMtastic1.Cam` es la sesión Gerber y `CAMtastic2.Cam` la de taladros PTH/NPTH. Los TXT originales siguen siendo los archivos de perforaciones para fabricación. El PDF conserva etiquetas 12V; no es una liberación verificada de 24 V. J1 es JST-VH según el PDF, J2–J4 JST-XH. Los CAM contienen rutas locales: revisar antes de hacer público.
