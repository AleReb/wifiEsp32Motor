// ============================================================
// TET2026 — Clase 3 — Bloque 3
// Control de motor DC vía WiFi con ESP32 en modo AP
// El ESP32 crea su propia red — el celular se conecta y controla
// ============================================================
// Licencia: Creative Commons Attribution-NonCommercial 4.0 International (CC
// BY-NC 4.0) Autor: Alejandro Rebolledo (arebolledo@udd.cl)
//
// DESCARGO DE RESPONSABILIDAD:
// El código se ofrece 'tal cual', sin garantías de ningún tipo.
// El usuario lo utiliza bajo su propio riesgo.
// ============================================================

#include <WebServer.h>
#include <WiFi.h>

// --- Configuración de la red WiFi ---
const char *ssid = "TET2026-GrupoX"; // Cambiar por el número de grupo
const char *password = "12345678";   // Contraseña (mín. 8 caracteres)

// --- Definición de pines ---
#define IN1 12 // GPIO 26 → IN1 del L298N
#define IN2 13 // GPIO 27 → IN2 del L298N

WebServer server(80);

// ============================================================
// Funciones del motor
// ============================================================

void adelante() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
}

void atras() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
}

void detener() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
}

// ============================================================
// Interfaz Web (HTML + JavaScript)
// ============================================================
void handleRoot() {
  String html = R"rawhtml(
<!DOCTYPE html>
<html>
<head>
  <meta charset='UTF-8'>
  <meta name='viewport' content='width=device-width, initial-scale=1'>
  <title>Control Motor TET2026</title>
  <style>
    body { font-family: sans-serif; text-align: center;
           background: #1a1a2e; color: white; padding: 20px; }
    h2   { color: #14a098; margin-bottom: 5px; }
    p    { color: #888; margin-top: 0; }
    .btn { display: block; width: 85%; max-width: 300px; margin: 15px auto;
           padding: 20px; font-size: 22px; border: none;
           border-radius: 12px; cursor: pointer; color: white;
           transition: transform 0.1s, opacity 0.1s; }
    .btn:active { transform: scale(0.95); opacity: 0.8; }
    .adelante { background: #0d7377; }
    .atras    { background: #1e40af; }
    .stop     { background: #991b1b; }
    #status   { margin-top: 25px; padding: 10px; border-radius: 8px;
                background: #16213e; font-size: 14px; color: #14a098; }
  </style>
</head>
<body>
  <h2>Control Motor</h2>
  <p>TET2026 — GrupoX</p>
  
  <button class='btn adelante' onclick="cmd('/adelante')">&#9650; Adelante</button>
  <button class='btn atras'    onclick="cmd('/atras')">&#9660; Atr&aacute;s</button>
  <button class='btn stop'     onclick="cmd('/stop')">&#9632; Detener</button>

  <div id='status'>Sistema listo</div>

  <script>
    function cmd(path) {
      const status = document.getElementById('status');
      status.innerText = 'Enviando...';
      status.style.color = '#14a098';
      
      fetch(path)
        .then(res => {
          if(res.ok) {
            status.innerText = 'Ejecutando: ' + path.substring(1).toUpperCase();
          } else {
            status.innerText = 'Error en el servidor';
            status.style.color = '#ff4d4d';
          }
        })
        .catch(err => {
          status.innerText = 'Error de conexión';
          status.style.color = '#ff4d4d';
        });
    }
  </script>
</body>
</html>
)rawhtml";

  server.send(200, "text/html", html);
}

// ============================================================
// Manejadores de rutas
// ============================================================

void handleAdelante() {
  adelante();
  Serial.println("Web: ADELANTE");
  server.send(200, "text/plain", "ok");
}

void handleAtras() {
  atras();
  Serial.println("Web: ATRAS");
  server.send(200, "text/plain", "ok");
}

void handleStop() {
  detener();
  Serial.println("Web: STOP");
  server.send(200, "text/plain", "ok");
}

// ============================================================
// Configuración inicial
// ============================================================
void setup() {
  Serial.begin(115200);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  detener();

  // Iniciar Access Point
  WiFi.softAP(ssid, password);

  Serial.println("\n--- TET2026 Motor Control ---");
  Serial.println("SSID: " + String(ssid));
  Serial.println("IP:   " + WiFi.softAPIP().toString());

  // Rutas del servidor
  server.on("/", handleRoot);
  server.on("/adelante", handleAdelante);
  server.on("/atras", handleAtras);
  server.on("/stop", handleStop);

  server.begin();
  Serial.println("Servidor HTTP activo");
}

void loop() { server.handleClient(); }