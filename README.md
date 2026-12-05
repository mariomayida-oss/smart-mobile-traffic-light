# Smart Mobile Traffic Light — ESP32 Control PCB

**24 VDC · ESP32 · 3 output channels · 2-layer PCB · Altium Designer**

Tarjeta de control diseñada para integrar una torreta LED de 24 V, alimentación regulada y control inalámbrico en un sistema de señalización móvil. La aplicación prevista es la generación de señales ópticas en entornos controlados, incluidos bancos de pruebas de reconocimiento de semáforos (ADAS/TLR).

[![ESP32](https://img.shields.io/badge/MCU-ESP32-273240)](https://www.espressif.com/) ![24 VDC](https://img.shields.io/badge/Input-24%20VDC-1769aa) ![Altium](https://img.shields.io/badge/EDA-Altium-273240) ![PCB](https://img.shields.io/badge/PCB-2%20layers-1769aa)

![Render de la PCB](assets/pcb/pcb-3d-top.png)

El sitio bilingüe ES/EN se encuentra en `index.html`. Incluye documentación visual, galería para renders, visor de firmware y demostración interactiva de navegador. Esta revisión académica de 24 V no debe confundirse con otras versiones industriales del proyecto.

## 01 · Top Level

![Arquitectura del sistema](assets/diagrams/top-level.svg)

El ESP32 procesa comandos inalámbricos y gobierna las etapas de salida. La alimentación de 24 V se distribuye hacia la torreta y hacia el convertidor integrado de 5 V.

## 02 · Especificaciones y ventajas de hardware

| Parámetro | Valor de diseño |
|---|---|
| Entrada nominal | 24 VDC |
| Riel regulado | 5 VDC |
| Regulador | LM2596S-5.0 |
| Inductor | 33 µH THT; referencia 7447471330 según revisión previa |
| Capacitor de entrada | Sustitución por 50 V; valor final por verificar en BOM |
| MCU | ESP32; módulo exacto por confirmar; GPIO 23 / 22 / 19 |
| Canales de salida | 3, rojo / ámbar / verde |
| Carga prevista | Torreta LED de 24 VDC |
| Conectividad | Wi-Fi local |
| Diseño | Altium Designer, dos capas |
| Dimensiones PCB | 110 × 60 mm, confirmado mediante PCB1.GKO |
| Relevadores | 3 × Songle SRD-05VDC-SL-C, bobina 5 V |
| Corriente máxima de placa | No caracterizada |

Ventajas de diseño: una entrada nominal de 24 V, regulación integrada, lógica reprogramable, tres canales dedicados y una carcasa personalizada para integración mecánica. No se declara certificación industrial o vial.

![Identificación de componentes](assets/pcb/pcb-annotated.png)

![Render inferior](assets/pcb/pcb-3d-bottom.png)

El render inferior y superior son vistas 3D; las capas de cobre 2D no se han suministrado.

## 03 · Alimentación

![Distribución de potencia](assets/diagrams/power.svg)

El convertidor reduce 24 V a 5 V para el módulo ESP32 (solo si su entrada admite 5 V) y bobinas de relevadores. La rama de 24 V alimenta las cargas externas. La lógica GPIO trabaja a 3.3 V. Se deben verificar protección de entrada, transitorios, diodo, corriente de saturación del inductor, retorno y temperatura.

## 04 · Diagrama de conexiones

![Conexiones externas](assets/diagrams/connections.svg)

Arquitectura conceptual para torreta con negativo común y positivos conmutados. Antes de energizar, confirmar polaridad, cableado y pinout en el esquemático definitivo y documentación de la carga.

## 05 · Periféricos, acoples y conectores

![Interfaz lógica-potencia](assets/diagrams/coupling.svg)

| Interfaz | Señales | Conector / observación |
|---|---|---|
| Alimentación | +24 V, GND | J1: JST-VH B2P-VH-FB-B(LF)(SN), según PDF; verificar polaridad y montaje real |
| Torreta | Rojo, ámbar, verde, retorno | Tres conectores de salida visibles; asignación física por confirmar |
| ESP32 | Alimentación compatible, GND, GPIO 3.3 V | Headers según módulo |
| Programación | USB | Visible en placa ensamblada |
| Comunicación | Wi-Fi | Integrado en ESP32 |

Periféricos: torreta LED, etapas de manejo, relevadores y regulador. Acoples principales: GPIO a driver y bobina de 5 V a contactos que conmutan la rama de 24 V. Confirmar protección de bobina y topología real; no se declara aislamiento galvánico de la PCB completa. JST-XH tiene paso nominal 2.50 mm; los valores nominales de la familia no certifican la capacidad eléctrica de la PCB.

## 06 · Diseño mecánico y carcasa

Carcasa diseñada en SolidWorks e impresa en 3D. Dimensiones exteriores del croquis: **123 × 73 × 46 mm** (largo × ancho × alto en posición de montaje). Incorpora una tapa, ventilación lateral y aberturas para las conexiones. El material, tolerancias y fijaciones exactas no están especificados.

![Vista isométrica](assets/enclosure/enclosure-iso.png)

![PCB ensamblada en la carcasa](assets/enclosure/enclosure-open.png)

![Croquis original recortado](assets/enclosure/enclosure-dimensions.png)

[Detalles mecánicos](mechanical/README.md).

## 07 · Firmware (FW)

El [código original del ESP32](firmware/traffic_light/traffic_light.ino) usa `WiFi.h`, `WebServer.h` y `millis()` para el control manual y cinco secuencias automáticas no bloqueantes. GPIO 23 (rojo), GPIO 22 (amarillo), GPIO 19 (verde); lógica activa HIGH en el programa. El comentario sobre GPIO 4 contradice la definición de amarillo: verificar el montaje antes de programar. No se modificó el código entregado.

| Modo | Ciclo nominal programado |
|---|---:|
| México (MEX) | 30 s |
| EE. UU. (USA) | 27 s |
| Alemania (DE) | 27 s |
| Austria (AUT) | 36 s |
| Intermitente (BLINK) | 2 s |

Los tiempos son sumas de intervalos del código, no mediciones ni acreditación de normas viales. El modo manual permite varios canales simultáneos; no existe un timeout explícito por desconexión Wi-Fi. Consultar [firmware](firmware/README.md) y [pinout](docs/pinout.md).

## 08 · Software (SW) y funciones

El propio ESP32 aloja el HTML/CSS de la interfaz y un servidor HTTP en modo punto de acceso local, IP `192.168.4.1`, puerto 80. No requiere internet para la operación local. Incluye controles independientes R/A/G, inicio/detención de las cinco secuencias y rutas HTTP de control. La [vista previa estática](software/interface-preview.html) se reconstruyó del código, sin conexión al hardware. El sitio de portafolio incorpora además una simulación simplificada de navegador independiente.

Antes de publicar o utilizar la tarjeta, revisa las referencias corporativas del sketch y cambia la contraseña de demostración por una nueva. No es un sistema de señalización vial certificado.

## 09 · Validación

Las prestaciones eléctricas y de comunicación deben verificarse en la revisión de 24 V. Consultar [plan y plantilla de pruebas](docs/validation.md). La fotografía confirma el ensamble físico; no se publican resultados medidos no suministrados.

## 10 · Manufactura y archivos de producción

El expediente de fabricación comprende Gerbers RS-274X, NC Drill, proyecto editable de Altium, esquemático, BOM y reportes de verificación. El paquete original de Gerbers y NC Drill se incluye íntegro, junto con sus ocho archivos individuales. Contorno confirmado de 110 × 60 mm, 123 perforaciones metalizadas y una no metalizada. El esquemático PDF y las dos sesiones CAM están incluidos; el proyecto editable, BOM y reportes todavía no se han recibido. El PDF conserva etiquetas de red 12V; la correspondencia eléctrica con la revisión nominal de 24 V requiere una revisión actualizada.

- [Inventario completo y verificación de revisión](hardware/manufacturing.md)
- [Descargar ZIP original de fabricación](hardware/gerbers/GERBERS_SEMAFORO_SAN_LUIS.zip)
- [Gerbers y NC Drill individuales](hardware/gerbers/README.md)
- [Proyecto Altium](hardware/altium/README.md)
- [BOM](hardware/bom/README.md)
- [DRC y especificaciones](hardware/reports/README.md)
- [Documentación de ensamble](hardware/assembly/README.md)

## 11 · Repositorio y publicación

```text
index.html                  Sitio ES/EN
style.css                   Identidad visual responsive
script.js                   Simulación, idiomas, galería y visor de FW
assets/                     Diagramas y evidencias visuales
hardware/                   Altium, esquemático, BOM, Gerbers
mechanical/                 Carcasa, CAD y planos
firmware/                   Código ESP32 y documentación
software/                   Interfaz real (si es independiente)
docs/                       Validación y mapa de pines
GUIA_PUBLICACION.md          Instrucciones de integración y publicación
```

Para publicar, descomprime el paquete, sube sus archivos al repositorio y configura GitHub Pages desde `main` y `/(root)`. El sitio funciona sin frameworks ni proceso de compilación. Revisa los permisos de publicación de materiales de terceros antes de subirlos. No se asigna licencia de código o CAD sin autorización del titular.

## Esquemático y archivos CAM incorporados

- [PDF original de Altium](hardware/schematic.pdf) (3 páginas: esquemático y dos renders).
- [CAMtastic1.Cam](hardware/altium/cam/CAMtastic1.Cam): sesión de visualización de capas Gerber.
- [CAMtastic2.Cam](hardware/altium/cam/CAMtastic2.Cam): sesión de visualización de taladros PTH y NPTH; no sustituye los TXT NC Drill originales.

**Control de revisión:** el PDF original conserva las redes denominadas `12V`; la implementación prevista utiliza 24 V nominales. El esquemático muestra J1 B2P-VH-FB-B(LF)(SN) (JST-VH), J2–J4 B2B-XH-A(LF)(SN) (JST-XH), optoacopladores PC817X1J000F, transistores 2N2222A, diodos 1N4007 y D4 1N5822RLG. Verificar las piezas efectivamente instaladas, las tensiones admisibles y la correspondencia de revisiones antes de fabricar o energizar. Los CAM contienen rutas locales del proyecto; revisar autorización y privacidad antes de subirlos a un repositorio público.
