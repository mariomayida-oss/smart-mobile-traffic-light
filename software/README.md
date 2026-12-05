# Software · Interfaz de operador

La interfaz está embebida en la función `getHTML()` del firmware. Utiliza HTML/CSS (Flexbox), botones manuales y cinco controles de secuencia. El servidor HTTP del ESP32 gestiona las rutas `/redledon`, `/redledoff`, `/yellowledon`, `/yellowledoff`, `/greenledon`, `/greenledoff`, y `/{mex,usa,de,aut,blink}sequenceon` / `sequenceoff`.

[Vista previa estática](interface-preview.html): reconstrucción del HTML original con todos los estados desactivados, referencias corporativas neutralizadas en la vista y enlaces deshabilitados. No es una captura de una sesión real ni envía comandos. La demo de la raíz es una simulación simplificada aparte.
