# Pinout de la PCB

GPIO extraídos del firmware original. Completar los pines físicos de conectores desde el esquemático de 24 V. No utilizar esta tabla incompleta como guía de cableado.

| Interfaz | Designador | Pin físico | Señal | Nivel / tensión | Observación |
|---|---|---|---|---|---|
| Entrada | Por confirmar | Por confirmar | +24 V | 24 VDC | Verificar polaridad |
| Entrada | Por confirmar | Por confirmar | GND | 0 V | Retorno |
| Torreta roja | Por confirmar | Por confirmar | R | 24 V nominal | Verificar conmutación |
| Torreta ámbar | Por confirmar | Por confirmar | A | 24 V nominal | Verificar conmutación |
| Torreta verde | Por confirmar | Por confirmar | G | 24 V nominal | Verificar conmutación |
| Torreta retorno | Por confirmar | Por confirmar | COM | Por confirmar | Confirmar negativo común |
| ESP32 salida R | U1 | GPIO 23 | RED | 3.3 V lógica | HIGH en código |
| ESP32 salida A | U1 | GPIO 22 | YELLOW | 3.3 V lógica | HIGH en código; comentario menciona GPIO 4 |
| ESP32 salida G | U1 | GPIO 19 | GREEN | 3.3 V lógica | HIGH en código |
