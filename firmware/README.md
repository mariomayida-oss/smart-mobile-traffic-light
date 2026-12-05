# Firmware · ESP32

El archivo [traffic_light.ino](traffic_light/traffic_light.ino) conserva el código original entregado, sin modificaciones.

- Framework: Arduino para ESP32; versión del core y modelo exacto de placa por confirmar.
- Librerías: `WiFi.h`, `WebServer.h` (incluidas en el core Arduino-ESP32).
- GPIO: rojo 23, amarillo 22, verde 19; HIGH/LOW según el firmware. El comentario de amarillo menciona GPIO 4, pero la definición ejecutada es 22.
- Wi-Fi: SoftAP, IP 192.168.4.1, máscara 255.255.255.0, HTTP 80.
- Serial: 115200 baudios.
- Modos: manual, México, EE. UU., Alemania, Austria e intermitente. Las funciones run*Sequence usan millis() y currentStep sin delay durante el ciclo.

## Programación y operación
1. Instala Arduino IDE y el core ESP32. Selecciona la placa y puerto correspondientes al módulo real.
2. Abre `traffic_light/traffic_light.ino`. Verifica GPIO y niveles contra el esquemático y el montaje. Cambia las credenciales de ejemplo en `WiFi.softAP()` y evita publicar claves reales.
3. Compila y carga por USB con las cargas y alimentación externa desconectadas según el diseño de alimentación de tu placa. Verifica el riel y las salidas antes de conectar la torreta.
4. Conecta el teléfono al AP configurado y abre `http://192.168.4.1`. Utiliza los controles manuales y secuencias solo en banco de pruebas controlado.

La ruta `/` reinicia los estados. Los botones manuales son independientes; al detener una secuencia pueden restaurarse estados manuales previos. No hay timeout explícito de desconexión. Verificar el comportamiento antes de operar. No se realizó compilación en esta entrega ni se verificó en hardware. La contraseña de ejemplo y los nombres corporativos permanecen en el archivo original: revisar autorización antes de publicar.
