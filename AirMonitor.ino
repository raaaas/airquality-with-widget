/*
 * WiFi Air Quality Monitor (MQ-135)
 * Hardware: ESP8266 (NodeMCU/Wemos) & MQ-135 Sensor
 */

#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// --- USER CONFIGURATION ---
const char* ssid     = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

ESP8266WebServer server(80);

// --- PINS ---
const int mqPin = A0;  // Analog pin for MQ-135

void handleRoot() {
  String html = R"rawliteral(
    <!DOCTYPE html>
    <html>
    <head>
      <meta charset='utf-8'>
      <meta name="viewport" content="width=device-width, initial-scale=1">
      <title>Air Quality Monitor</title>
      <style>
        body{background:#1a1a1a;color:#fff;text-align:center;font-family:sans-serif;margin:0;padding:40px;}
        .card{background:#2d2d2d;display:inline-block;padding:40px;border-radius:20px;box-shadow:0 10px 30px rgba(0,0,0,0.5);}
        h1{color:#888;font-size:1rem;text-transform:uppercase;letter-spacing:2px;margin:0 0 20px 0;}
        .val{font-size:5rem;font-weight:700;color:#2ecc71;margin-bottom:10px;}
        .status{font-size:1.5rem;color:#fff;}
        
        /* Status Colors */
        .good {color:#2ecc71;}
        .warn {color:#f1c40f;}
        .bad  {color:#e74c3c;}
      </style>
      <script>
        setInterval(function() {
          fetch('/gas').then(response => response.text()).then(val => {
            let v = parseInt(val);
            let el = document.getElementById("val");
            let stat = document.getElementById("status");
            
            el.innerText = v;
            
            // MQ-135 Thresholds
            if(v < 200) {
              el.className = "val good";
              stat.innerText = "Fresh Air";
            } else if(v < 450) {
              el.className = "val warn";
              stat.innerText = "Poor Quality";
            } else {
              el.className = "val bad";
              stat.innerText = "Hazardous";
            }
          });
        }, 2000); // Update every 2 seconds
      </script>
    </head>
    <body>
      <div class="card">
        <h1>Room Air Quality</h1>
        <div id="val" class="val">---</div>
        <div id="status" class="status">Loading...</div>
      </div>
    </body>
    </html>
  )rawliteral";
  server.send(200, "text/html", html);
}

void handleGas() {
  int gasValue = analogRead(mqPin);
  server.send(200, "text/plain", String(gasValue));
}

void setup() {
  Serial.begin(115200);
  
  // Connect to WiFi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  
  Serial.println("\nConnected!");
  Serial.print("Use this IP in your widgets: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/gas", handleGas);
  server.begin();
}

void loop() {
  server.handleClient();
}