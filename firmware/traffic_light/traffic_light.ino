#include <WiFi.h>
#include <WebServer.h>

// --- CONFIGURACIÓN DE PINES ---
// IMPORTANTE: El amarillo se movió al 4 para evitar problemas físicos del pin 22
#define RED 23
#define YELLOW 22
#define GREEN 19

// Credenciales WiFi (Access Point)
const char ssid[] = "ESP32";
const char pass[] = "12345"; 

WebServer server(80);

// --- VARIABLES DE ESTADO (INTERRUPTORES) ---
bool REDLEDStatus = LOW;
bool YELLOWStatus = LOW;
bool GREENStatus = LOW;
bool MEXStatus = LOW;
bool USAStatus = LOW;
bool DEStatus = LOW;
bool AUTStatus = LOW;
bool BLINKStatus = LOW;

// --- VARIABLES PARA EL TIEMPO (MILLIS) ---
unsigned long previousMillis = 0; // Guarda la última vez que cambió algo
int currentStep = 0;              // Guarda en qué paso de la secuencia vamos

// --- DECLARACIÓN DE FUNCIONES (Para que Arduino no se confunda) ---
void runMEXSequence();
void runUSASequence();
void runDESequence();
void runAUTSequence();
void runBLINKSequence();
void nextStep(unsigned long current);
void resetSequences();
void apagarTodoFisico();
String getHTML();

void setup() {
  Serial.begin(115200);
  
  // Configurar Pines como Salida
  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  pinMode(GREEN, OUTPUT);

  // Asegurar que todo empiece apagado
  apagarTodoFisico();

  // Configuración de Red
  // Configuración de Red
  WiFi.disconnect(true, true);
  delay(1000);

  WiFi.mode(WIFI_AP); // 1. Definir explícitamente el modo Access Point

  IPAddress local_IP(192, 168, 4, 1);  
  IPAddress gateway(192, 168, 4, 1);   
  IPAddress subnet(255, 255, 255, 0);  

  // 2. Configurar la IP ANTES de encender el WiFi
  WiFi.softAPConfig(local_IP, gateway, subnet);
  
  // 3. Usar una contraseña de al menos 8 caracteres (ej. "12345678")
  WiFi.softAP("ESP32", "12345678"); 
  delay(100);

  // Rutas del Servidor Web
  server.on("/", handle_OnConnect);
  server.on("/redledon", handle_redledON);
  server.on("/redledoff", handle_redledOFF);
  server.on("/yellowledon", handle_yellowledON);
  server.on("/yellowledoff", handle_yellowledOFF);
  server.on("/greenledon", handle_greenledON);
  server.on("/greenledoff", handle_greenledOFF);
  server.on("/mexsequenceon", handle_mexsequenceON);
  server.on("/mexsequenceoff", handle_mexsequenceOFF);
  server.on("/usasequenceon", handle_usasequenceON);
  server.on("/usasequenceoff", handle_usasequenceOFF);
  server.on("/desequenceon", handle_desequenceON);
  server.on("/desequenceoff", handle_desequenceOFF);
  server.on("/autsequenceon", handle_autsequenceON);
  server.on("/autsequenceoff", handle_autsequenceOFF);
  server.on("/blinksequenceon", handle_blinksequenceON);
  server.on("/blinksequenceoff", handle_blinksequenceOFF);
  server.onNotFound(handle_NotFound);
  
  server.begin();
  Serial.println("HTTP Server Started");
}

void loop() {
  // 1. Escuchar al cliente SIEMPRE (para que los botones respondan rápido)
  server.handleClient();

  // 2. Máquina de Estados: ¿Qué secuencia debo ejecutar?
  if (MEXStatus) {
    runMEXSequence();
  } 
  else if (USAStatus) {
    runUSASequence();
  }
  else if (DEStatus){
    runDESequence();
  }
  else if (AUTStatus){
    runAUTSequence();
  }
  else if (BLINKStatus){
    runBLINKSequence();
  }
  
  else {
    // Si no hay secuencias automáticas, obedecer a los botones manuales
    digitalWrite(RED, REDLEDStatus ? HIGH : LOW);
    digitalWrite(YELLOW, YELLOWStatus ? HIGH : LOW);
    digitalWrite(GREEN, GREENStatus ? HIGH : LOW);
  }
}

// ======================================================
// LÓGICA DE SECUENCIA MÉXICO (SIN DELAY - NO BLOQUEANTE)
// ======================================================
void runMEXSequence() {
  unsigned long currentMillis = millis();

  switch (currentStep) {
    case 0: // Verde ON
      digitalWrite(GREEN, HIGH); digitalWrite(YELLOW, LOW); digitalWrite(RED, LOW);
      if (currentMillis - previousMillis >= 10000) nextStep(currentMillis);
      break;
      
    case 1: // Verde OFF
      digitalWrite(GREEN, LOW);
      if (currentMillis - previousMillis >= 1000) nextStep(currentMillis);
      break;

    // --- PARPADEO VERDE (3 veces) ---
    case 2: // Blink 1 ON
      digitalWrite(GREEN, HIGH);
      if (currentMillis - previousMillis >= 500) nextStep(currentMillis);
      break;
    case 3: // Blink 1 OFF
      digitalWrite(GREEN, LOW);
      if (currentMillis - previousMillis >= 500) nextStep(currentMillis);
      break;
    case 4: // Blink 2 ON
      digitalWrite(GREEN, HIGH);
      if (currentMillis - previousMillis >= 500) nextStep(currentMillis);
      break;
    case 5: // Blink 2 OFF
      digitalWrite(GREEN, LOW);
      if (currentMillis - previousMillis >= 500) nextStep(currentMillis);
      break;
    case 6: // Blink 3 ON
      digitalWrite(GREEN, HIGH);
      if (currentMillis - previousMillis >= 500) nextStep(currentMillis);
      break;
    case 7: // Blink 3 OFF
      digitalWrite(GREEN, LOW);
      if (currentMillis - previousMillis >= 500) nextStep(currentMillis);
      break;
      
    // --- AMARILLO ---
    case 8: // Amarillo ON
      digitalWrite(YELLOW, HIGH);
      if (currentMillis - previousMillis >= 4000) nextStep(currentMillis);
      break;
    case 9: // Amarillo OFF
      digitalWrite(YELLOW, LOW);
      if (currentMillis - previousMillis >= 1000) nextStep(currentMillis);
      break;

    // --- ROJO ---
    case 10: // Rojo ON
      digitalWrite(RED, HIGH);
      if (currentMillis - previousMillis >= 10000) nextStep(currentMillis);
      break;
    case 11: // Rojo OFF
      digitalWrite(RED, LOW);
      if (currentMillis - previousMillis >= 1000) nextStep(currentMillis);
      break;

    case 12: // Reiniciar ciclo
      currentStep = 0;
      previousMillis = currentMillis;
      break;
  }
}

// ======================================================
// LÓGICA DE SECUENCIA USA (SIN DELAY - NO BLOQUEANTE)
// ======================================================
void runUSASequence() {
  unsigned long currentMillis = millis();

  switch (currentStep) {
    case 0: // Verde ON
      digitalWrite(GREEN, HIGH); digitalWrite(YELLOW, LOW); digitalWrite(RED, LOW);
      if (currentMillis - previousMillis >= 10000) nextStep(currentMillis);
      break;

    case 1: // Verde OFF
      digitalWrite(GREEN, LOW);
      if (currentMillis - previousMillis >= 1000) nextStep(currentMillis);
      break;

    case 2: // Amarillo ON (4 Segundos)
      digitalWrite(YELLOW, HIGH);
      if (currentMillis - previousMillis >= 4000) nextStep(currentMillis);
      break;

    case 3: // Amarillo OFF
      digitalWrite(YELLOW, LOW);
      if (currentMillis - previousMillis >= 1000) nextStep(currentMillis);
      break;

    case 4: // Rojo ON
      digitalWrite(RED, HIGH);
      if (currentMillis - previousMillis >= 10000) nextStep(currentMillis);
      break;

    case 5: // Rojo OFF
      digitalWrite(RED, LOW);
      if (currentMillis - previousMillis >= 1000) nextStep(currentMillis);
      break;

    case 6: // Reiniciar ciclo
      currentStep = 0;
      previousMillis = currentMillis;
      break;
  }
}

// ======================================================
// LÓGICA DE SECUENCIA DE (SIN DELAY - NO BLOQUEANTE)
// ======================================================
void runDESequence() {
  unsigned long currentMillis = millis();

  switch (currentStep) {
    case 0: // Verde ON
      digitalWrite(GREEN, HIGH); digitalWrite(YELLOW, LOW); digitalWrite(RED, LOW);
      if (currentMillis - previousMillis >= 10000) nextStep(currentMillis);
      break;

    case 1: // Verde OFF
      digitalWrite(GREEN, LOW);
      if (currentMillis - previousMillis >= 1000) nextStep(currentMillis);
      break;

    case 2: // Amarillo ON (4 Segundos)
      digitalWrite(YELLOW, HIGH);
      if (currentMillis - previousMillis >= 4000) nextStep(currentMillis);
      break;

    case 3: // Amarillo OFF
      digitalWrite(YELLOW, LOW);
      if (currentMillis - previousMillis >= 1000) nextStep(currentMillis);
      break;

    case 4: // Rojo ON 
      digitalWrite(RED, HIGH);
      if (currentMillis - previousMillis >= 4000) nextStep(currentMillis);
      break;
    
    case 5:
      digitalWrite(YELLOW, HIGH);
      if (currentMillis - previousMillis >= 6000) nextStep(currentMillis);
      break;

    case 6: //Rojo OFF
      digitalWrite(RED, LOW); digitalWrite(YELLOW, LOW);
      if (currentMillis - previousMillis >= 1000) nextStep(currentMillis);
      break;
    
    case 7: // Reiniciar ciclo
      currentStep = 0;
      previousMillis = currentMillis;
      break;
  }
}

// ======================================================
// LÓGICA DE SECUENCIA AUT (SIN DELAY - NO BLOQUEANTE)
// ======================================================
void runAUTSequence() {
  unsigned long currentMillis = millis();

  switch (currentStep) {
    case 0: // Verde ON
      digitalWrite(GREEN, HIGH); digitalWrite(YELLOW, LOW); digitalWrite(RED, LOW);
      if (currentMillis - previousMillis >= 10000) nextStep(currentMillis);
      break;

    case 1: // Verde OFF
      digitalWrite(GREEN, LOW);
      if (currentMillis - previousMillis >= 1000) nextStep(currentMillis);
      break;
    // --- PARPADEO VERDE (3 veces) ---
    case 2: // Blink 1 ON
      digitalWrite(GREEN, HIGH);
      if (currentMillis - previousMillis >= 500) nextStep(currentMillis);
      break;
    case 3: // Blink 1 OFF
      digitalWrite(GREEN, LOW);
      if (currentMillis - previousMillis >= 500) nextStep(currentMillis);
      break;
    case 4: // Blink 2 ON
      digitalWrite(GREEN, HIGH);
      if (currentMillis - previousMillis >= 500) nextStep(currentMillis);
      break;
    case 5: // Blink 2 OFF
      digitalWrite(GREEN, LOW);
      if (currentMillis - previousMillis >= 500) nextStep(currentMillis);
      break;
    case 6: // Blink 3 ON
      digitalWrite(GREEN, HIGH);
      if (currentMillis - previousMillis >= 500) nextStep(currentMillis);
      break;
    case 7: // Blink 3 OFF
      digitalWrite(GREEN, LOW);
      if (currentMillis - previousMillis >= 500) nextStep(currentMillis);
      break;  

    case 8: // Amarillo ON (4 Segundos)
      digitalWrite(YELLOW, HIGH);
      if (currentMillis - previousMillis >= 4000) nextStep(currentMillis);
      break;

    case 9: // Amarillo OFF
      digitalWrite(YELLOW, LOW);
      if (currentMillis - previousMillis >= 1000) nextStep(currentMillis);
      break;

    case 10: // Rojo ON 
      digitalWrite(RED, HIGH);
      if (currentMillis - previousMillis >= 10000) nextStep(currentMillis);
      break;
    
    case 11: //Amarillo ON
      digitalWrite(YELLOW, HIGH);
      if (currentMillis - previousMillis >= 6000) nextStep(currentMillis);
      break;

    case 12: //Rojo & Amarillo OFF
      digitalWrite(RED, LOW); digitalWrite(YELLOW, LOW);
      if (currentMillis - previousMillis >= 1000) nextStep(currentMillis);
      break;
    
    case 13: // Reiniciar ciclo
      currentStep = 0;
      previousMillis = currentMillis;
      break;
  }
}

// ======================================================
// LÓGICA DE SECUENCIA BLINK
// ======================================================
void runBLINKSequence() {
  unsigned long currentMillis = millis();

  switch (currentStep) {
    case 0: // Amarillo ON
      digitalWrite(YELLOW, HIGH);
      if (currentMillis - previousMillis >= 1000) nextStep(currentMillis);
      break;

    case 1: // Amarillo OFF
      digitalWrite(YELLOW, LOW);
      if (currentMillis - previousMillis >= 1000) nextStep(currentMillis);
      break;

    case 2: // Reiniciar ciclo
      currentStep = 0;
      previousMillis = currentMillis;
      break;
  }
}


// --- FUNCIONES AUXILIARES ---
void nextStep(unsigned long current) {
  currentStep++;
  previousMillis = current;
}

void resetSequences() {
  currentStep = 0;
  previousMillis = millis();
  apagarTodoFisico();
}

void apagarTodoFisico() {
  digitalWrite(RED, LOW);
  digitalWrite(YELLOW, LOW);
  digitalWrite(GREEN, LOW);
}

// ======================================================
// HTML (TU CÓDIGO ORIGINAL COMPLETO)
// ======================================================
// ======================================================
// HTML (INTERFAZ WEB CON DISEÑO FLEXBOX)
// ======================================================
String getHTML() {
  String htmlcode = "<!DOCTYPE html><html>\n";
  htmlcode += "<head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0, user-scalable=no\">\n";
  htmlcode += "<title>BMW Traffic Light Control</title>\n";
  
  // --- ESTILOS CSS MAESTROS ---
  htmlcode += "<style>\n";
  htmlcode += "html { font-family: 'Helvetica Neue', Arial, sans-serif; text-align: center; background-color: #e9ecef; color: #333; }\n";
  htmlcode += "body { margin: 0; padding: 20px; }\n";
  htmlcode += "h1 { color: #0066b2; margin-bottom: 5px; font-size: 26px; }\n"; // Azul tipo corporativo
  htmlcode += "h2 { color: #555; font-size: 16px; margin-top: 0; }\n";
  htmlcode += "h3 { color: #444; margin-bottom: 20px; }\n";
  
  // Sistema de Cajas (Flexbox) para acomodar todo
  htmlcode += ".contenedor-principal { display: flex; flex-direction: row; justify-content: center; align-items: flex-start; gap: 40px; flex-wrap: wrap; margin-top: 30px; }\n";
  
  // Caja oscura que simula el semáforo físico
  htmlcode += ".columna-semaforo { display: flex; flex-direction: column; align-items: center; gap: 20px; background: #222; padding: 30px 20px; border-radius: 20px; box-shadow: 0px 10px 20px rgba(0,0,0,0.3); width: 120px; }\n";
  
  // Caja para los controles de secuencia
  htmlcode += ".columna-secuencias { display: flex; flex-direction: column; align-items: center; gap: 15px; background: #fff; padding: 30px; border-radius: 15px; box-shadow: 0px 5px 15px rgba(0,0,0,0.1); min-width: 220px; }\n";

  // Estilo base de los botones
  htmlcode += ".button { display: flex; justify-content: center; align-items: center; font-weight: bold; text-decoration: none; border-radius: 50px; transition: all 0.3s ease; cursor: pointer; border: 2px solid transparent; }\n";
  
  // Botones redondos para el semáforo manual
  htmlcode += ".btn-luz { width: 80px; height: 80px; border-radius: 50%; font-size: 14px; color: transparent; }\n"; 
  
  // Botones rectangulares para las secuencias
  htmlcode += ".btn-sec { padding: 15px 25px; font-size: 16px; width: 200px; color: white; border-radius: 10px; }\n";

  // Colores y estados del semáforo (Activo con resplandor / Inactivo apagado)
  htmlcode += ".red-on { background-color: #ff3333; box-shadow: 0 0 25px #ff3333; border: 2px solid #fff; }\n";
  htmlcode += ".red-off { background-color: #551111; opacity: 0.6; }\n";
  
  htmlcode += ".yellow-on { background-color: #ffcc00; box-shadow: 0 0 25px #ffcc00; border: 2px solid #fff; }\n";
  htmlcode += ".yellow-off { background-color: #554400; opacity: 0.6; }\n";
  
  htmlcode += ".green-on { background-color: #33cc33; box-shadow: 0 0 25px #33cc33; border: 2px solid #fff; }\n";
  htmlcode += ".green-off { background-color: #114411; opacity: 0.6; }\n";

  // Colores dinámicos para las secuencias
  htmlcode += ".sec-on { background-color: #dc3545; box-shadow: 0 5px 15px rgba(220,53,69,0.4); }\n"; // Rojo para detener
  htmlcode += ".sec-off { background-color: #007bff; box-shadow: 0 5px 15px rgba(0,123,255,0.4); }\n"; // Azul para iniciar

  htmlcode += "</style>\n";
  htmlcode += "</head>\n<body>\n";

  // --- ENCABEZADO ---
  htmlcode += "<h1>TRAFFIC LIGHT CONTROL</h1>\n";
  htmlcode += "<h2>BMW PLANT SAN LUIS POTOSI - AP MODE</h2>\n";

  // --- INICIO DEL CONTENEDOR PRINCIPAL ---
  htmlcode += "<div class=\"contenedor-principal\">\n";

  // 1. COLUMNA IZQUIERDA: EL SEMÁFORO MANUAL
  htmlcode += "<div class=\"columna-semaforo\">\n";
  
  if (REDLEDStatus) {
    htmlcode += "<a class=\"button btn-luz red-on\" href=\"/redledoff\">RED</a>\n";
  } else {
    htmlcode += "<a class=\"button btn-luz red-off\" href=\"/redledon\">RED</a>\n";
  }

  if (YELLOWStatus) {
    htmlcode += "<a class=\"button btn-luz yellow-on\" href=\"/yellowledoff\">YEL</a>\n";
  } else {
    htmlcode += "<a class=\"button btn-luz yellow-off\" href=\"/yellowledon\">YEL</a>\n";
  }

  if (GREENStatus) {
    htmlcode += "<a class=\"button btn-luz green-on\" href=\"/greenledoff\">GRN</a>\n";
  } else {
    htmlcode += "<a class=\"button btn-luz green-off\" href=\"/greenledon\">GRN</a>\n";
  }
  
  htmlcode += "</div>\n"; // Fin de la columna del semáforo


  // 2. COLUMNA DERECHA: LAS SECUENCIAS
  htmlcode += "<div class=\"columna-secuencias\">\n";
  htmlcode += "<h3>TEST SEQUENCES</h3>\n";

  // Secuencia MEXICO
  if (MEXStatus) {
    htmlcode += "<a class=\"button btn-sec sec-on\" href=\"/mexsequenceoff\">STOP MEX SEQ</a>\n";
  } else {
    htmlcode += "<a class=\"button btn-sec sec-off\" href=\"/mexsequenceon\">START MEX SEQ</a>\n";
  }

  // Secuencia USA
  if (USAStatus) {
    htmlcode += "<a class=\"button btn-sec sec-on\" href=\"/usasequenceoff\">STOP USA SEQ</a>\n";
  } else {
    htmlcode += "<a class=\"button btn-sec sec-off\" href=\"/usasequenceon\">START USA SEQ</a>\n";
  }

  // Secuencia DE (Alemania)
  if (DEStatus) {
    htmlcode += "<a class=\"button btn-sec sec-on\" href=\"/desequenceoff\">STOP DE SEQ</a>\n";
  } else {
    htmlcode += "<a class=\"button btn-sec sec-off\" href=\"/desequenceon\">START DE SEQ</a>\n";
  }

 // Secuencia AUT (Austria)
  if (AUTStatus) {
    htmlcode += "<a class=\"button btn-sec sec-on\" href=\"/autsequenceoff\">STOP AUT SEQ</a>\n";
  } else {
    htmlcode += "<a class=\"button btn-sec sec-off\" href=\"/autsequenceon\">START AUT SEQ</a>\n";
  }

  // Secuencia BLINK (Intermitente)
  if (BLINKStatus) {
    htmlcode += "<a class=\"button btn-sec sec-on\" href=\"/blinksequenceoff\">STOP BLINK</a>\n";
  } else {
    htmlcode += "<a class=\"button btn-sec sec-off\" href=\"/blinksequenceon\">START BLINK</a>\n";
  }

  htmlcode += "</div>\n"; // Fin de la columna de secuencias

  // --- FIN DEL CONTENEDOR PRINCIPAL ---
  htmlcode += "</div>\n"; 
  
  htmlcode += "</body>\n</html>\n";

  return htmlcode;
}

// ======================================================
// MANEJADORES DE RUTAS (HANDLES)
// ======================================================

void handle_OnConnect() {
  REDLEDStatus = LOW; YELLOWStatus = LOW; GREENStatus = LOW;
  MEXStatus = LOW; USAStatus = LOW; DEStatus = LOW; BLINKStatus = LOW; AUTStatus = LOW;
  resetSequences();
  Serial.println("All LED and sequence statuses are OFF");
  server.send(200, "text/html", getHTML());
}

void handle_redledON() {
  REDLEDStatus = HIGH;
  Serial.println("RED LED STATUS: ON");
  server.send(200, "text/html", getHTML());
}

void handle_redledOFF() {
  REDLEDStatus = LOW;
  Serial.println("RED LED STATUS: OFF");  
  server.send(200, "text/html", getHTML());
}

void handle_yellowledON() {
  YELLOWStatus = HIGH;
  Serial.println("YELLOW LED STATUS: ON");
  server.send(200, "text/html", getHTML());
}

void handle_yellowledOFF() {
  YELLOWStatus = LOW;
  Serial.println("YELLOW LED STATUS: OFF");
  server.send(200, "text/html", getHTML());
}

void handle_greenledON() {
  GREENStatus = HIGH;
  Serial.println("GREEN LED STATUS: ON");
  server.send(200, "text/html", getHTML());
}

void handle_greenledOFF() {
  GREENStatus = LOW;
  Serial.println("GREEN LED STATUS: OFF");
  server.send(200, "text/html", getHTML());
}

void handle_mexsequenceON() {
  MEXStatus = HIGH; USAStatus = LOW;  DEStatus=LOW; BLINKStatus = LOW; AUTStatus = LOW;
  resetSequences(); 
  Serial.println("MEXICO SEQUENCE STATUS: ON");
  server.send(200, "text/html", getHTML());
}

void handle_mexsequenceOFF() {
  MEXStatus = LOW;
  resetSequences();
  Serial.println("MEXICO SEQUENCE STATUS: OFF");
  server.send(200, "text/html", getHTML());
}

void handle_usasequenceON() {
  USAStatus = HIGH; MEXStatus = LOW; DEStatus=LOW; BLINKStatus = LOW; AUTStatus = LOW;
  resetSequences();
  Serial.println("USA SEQUENCE STATUS: ON");
  server.send(200, "text/html", getHTML());
}

void handle_usasequenceOFF() {
  USAStatus = LOW;
  resetSequences();
  Serial.println("USA SEQUENCE STATUS: OFF");
  server.send(200, "text/html", getHTML());
}

void handle_desequenceON() {
  DEStatus = HIGH; MEXStatus = LOW; USAStatus = LOW; BLINKStatus = LOW; AUTStatus = LOW;
  resetSequences();
  Serial.println("DE SEQUENCE STATUS: ON");
  server.send(200, "text/html", getHTML());
}

void handle_desequenceOFF() {
  DEStatus = LOW;
  resetSequences();
  Serial.println("DE SEQUENCE STATUS: OFF");
  server.send(200, "text/html", getHTML());
}

void handle_autsequenceON() {
  AUTStatus = HIGH; MEXStatus = LOW; USAStatus = LOW; BLINKStatus = LOW;  DEStatus = LOW;
  resetSequences();
  Serial.println("AUT SEQUENCE STATUS: ON");
  server.send(200, "text/html", getHTML());
}

void handle_autsequenceOFF() {
  AUTStatus = LOW;
  resetSequences();
  Serial.println("AUT SEQUENCE STATUS: OFF");
  server.send(200, "text/html", getHTML());
}

void handle_blinksequenceON() {
  BLINKStatus = HIGH; DEStatus = LOW; MEXStatus = LOW; USAStatus = LOW; AUTStatus = LOW;
  resetSequences();
  Serial.println("BLINK SEQUENCE STATUS: ON");
  server.send(200, "text/html", getHTML());
}

void handle_blinksequenceOFF() {
 BLINKStatus = LOW;
  resetSequences();
  Serial.println("BLINK SEQUENCE STATUS: OFF");
  server.send(200, "text/html", getHTML());
}

void handle_NotFound() {
  server.send(404, "text/plain", "Not Found");
}
