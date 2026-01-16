# WiFiConfigPortal Modul - Anleitung

## 📦 Was ist WiFiConfigPortal?

Ein wiederverwendbares C++ Modul für ESP32, das ein Web-basiertes WiFi-Konfigurationsportal bereitstellt. Perfekt für IoT-Projekte, bei denen WiFi-Credentials über ein Web-Interface eingegeben werden sollen.

## ✨ Features

- ✅ **Plug & Play**: Einfach einbinden und nutzen
- ✅ **Modernes Web-Interface**: Responsive Design mit Gradient-Hintergrund
- ✅ **Netzwerk-Scan**: Automatische Erkennung verfügbarer WiFi-Netzwerke
- ✅ **Hidden Networks**: Unterstützung für versteckte SSIDs
- ✅ **Callbacks**: Event-Handler für Verbindungsstatus
- ✅ **Einfache API**: Intuitive Methoden und Konfiguration

---

## 🚀 Schnellstart

### 1. Modul in dein Projekt kopieren

Kopiere den gesamten `lib/WiFiConfigPortal` Ordner in dein Projekt:

```
DeinProjekt/
├── src/
│   └── main.cpp
├── lib/
│   └── WiFiConfigPortal/          ← Hierher kopieren
│       ├── WiFiConfigPortal.h
│       └── WiFiConfigPortal.cpp
├── platformio.ini
└── README.md
```

### 2. Bibliotheken in platformio.ini hinzufügen

```ini
[env:esp32dev]
platform = espressif32
board = esp32dev
framework = arduino
lib_deps = 
    https://github.com/me-no-dev/ESPAsyncWebServer.git
    https://github.com/me-no-dev/AsyncTCP.git
```

### 3. In main.cpp verwenden

```cpp
#include <Arduino.h>
#include <WiFiConfigPortal.h>

// Portal erstellen
WiFiConfigPortal portal("MeinESP32", "passwort123");

void setup() {
  Serial.begin(115200);
  
  // Portal starten
  portal.begin();
}

void loop() {
  portal.loop();  // Optional: für Status-Updates
  
  // Dein Code hier...
}
```

### 4. Kompilieren und hochladen

```bash
pio run --target upload
pio device monitor
```

---

## 📖 Ausführliche Anleitung

### Konstruktor

```cpp
WiFiConfigPortal(const char* apSSID = "ESP32-WiFi-Config", 
                 const char* apPassword = "12345678",
                 uint16_t serverPort = 80);
```

**Parameter:**
- `apSSID`: Name des Access Points (Standard: "ESP32-WiFi-Config")
- `apPassword`: Passwort für den AP (Standard: "12345678")
- `serverPort`: Web-Server Port (Standard: 80)

**Beispiele:**

```cpp
// Mit Standardwerten
WiFiConfigPortal portal;

// Mit eigenem AP-Namen
WiFiConfigPortal portal("SmartHome-Config");

// Mit eigenem AP-Namen und Passwort
WiFiConfigPortal portal("SmartHome-Config", "geheim123");

// Vollständige Konfiguration
WiFiConfigPortal portal("IoT-Device", "supersicher", 8080);
```

---

### Methoden

#### `void begin()`
Startet das WiFi-Konfigurationsportal.

```cpp
void setup() {
  Serial.begin(115200);
  portal.begin();  // Startet AP und Webserver
}
```

**Ausgabe:**
```
=================================
   WiFi Config Portal
=================================

Access Point: MeinESP32
Passwort: passwort123
Portal URL: http://192.168.4.1

Portal gestartet!
```

---

#### `void loop()`
Optional: Zeigt periodisch den Verbindungsstatus (alle 30s).

```cpp
void loop() {
  portal.loop();  // Status-Updates
  delay(100);
}
```

---

#### `bool isConnected()`
Prüft, ob eine WiFi-Verbindung besteht.

```cpp
void loop() {
  if (portal.isConnected()) {
    Serial.println("Online!");
    // Mache etwas mit der Verbindung
  } else {
    Serial.println("Warte auf Konfiguration...");
  }
  delay(5000);
}
```

---

#### `String getConnectedSSID()`
Gibt die SSID des verbundenen Netzwerks zurück.

```cpp
if (portal.isConnected()) {
  String netzwerk = portal.getConnectedSSID();
  Serial.println("Verbunden mit: " + netzwerk);
}
```

---

#### `String getLocalIP()`
Gibt die lokale IP-Adresse zurück (wenn verbunden).

```cpp
if (portal.isConnected()) {
  String ip = portal.getLocalIP();
  Serial.println("Meine IP: " + ip);
}
```

---

#### `String getAPIP()`
Gibt die IP-Adresse des Access Points zurück.

```cpp
void setup() {
  portal.begin();
  Serial.println("Portal-Adresse: " + portal.getAPIP());
  // Ausgabe: Portal-Adresse: 192.168.4.1
}
```

---

#### `void onConnect(callback)`
Registriert eine Callback-Funktion für erfolgreiche Verbindungen.

```cpp
void onWiFiConnected(String ssid, String ip) {
  Serial.println("🎉 Verbunden!");
  Serial.println("SSID: " + ssid);
  Serial.println("IP: " + ip);
  
  // Starte deine Services
  startMQTT();
  startWebServer();
}

void setup() {
  Serial.begin(115200);
  portal.onConnect(onWiFiConnected);  // Callback registrieren
  portal.begin();
}
```

---

#### `void stopAP()`
Stoppt den Access Point (z.B. nach erfolgreicher Verbindung).

```cpp
void onWiFiConnected(String ssid, String ip) {
  Serial.println("Verbunden! Stoppe AP...");
  portal.stopAP();  // Access Point wird deaktiviert
}
```

---

## 💡 Verwendungsbeispiele

### Beispiel 1: Minimal

```cpp
#include <Arduino.h>
#include <WiFiConfigPortal.h>

WiFiConfigPortal portal;

void setup() {
  Serial.begin(115200);
  portal.begin();
}

void loop() {
  portal.loop();
}
```

---

### Beispiel 2: Mit Callbacks

```cpp
#include <Arduino.h>
#include <WiFiConfigPortal.h>

WiFiConfigPortal portal("SmartHome", "geheim");

void onConnect(String ssid, String ip) {
  Serial.println("\n✅ WiFi verbunden!");
  Serial.println("   Netzwerk: " + ssid);
  Serial.println("   IP: " + ip);
  
  // Optional: AP deaktivieren
  portal.stopAP();
}

void setup() {
  Serial.begin(115200);
  portal.onConnect(onConnect);
  portal.begin();
}

void loop() {
  portal.loop();
}
```

---

### Beispiel 3: IoT-Sensor-Projekt

```cpp
#include <Arduino.h>
#include <WiFiConfigPortal.h>
#include <PubSubClient.h>  // MQTT

WiFiConfigPortal portal("Temp-Sensor-01", "sensor123");
WiFiClient espClient;
PubSubClient mqttClient(espClient);

void onWiFiConnect(String ssid, String ip) {
  Serial.println("✅ WiFi OK - Verbinde MQTT...");
  
  mqttClient.setServer("mqtt.example.com", 1883);
  mqttClient.connect("TempSensor01");
  
  if (mqttClient.connected()) {
    Serial.println("✅ MQTT verbunden!");
  }
}

void setup() {
  Serial.begin(115200);
  
  // Sensor initialisieren
  pinMode(SENSOR_PIN, INPUT);
  
  // WiFi Portal mit Callback
  portal.onConnect(onWiFiConnect);
  portal.begin();
}

void loop() {
  portal.loop();
  
  if (portal.isConnected() && mqttClient.connected()) {
    // Sensordaten lesen und senden
    float temp = readTemperature();
    String payload = String(temp);
    mqttClient.publish("sensors/temperature", payload.c_str());
    
    delay(60000);  // Alle 60 Sekunden
  }
  
  mqttClient.loop();
}
```

---

### Beispiel 4: Eigener Webserver nach Verbindung

```cpp
#include <Arduino.h>
#include <WiFiConfigPortal.h>
#include <ESPAsyncWebServer.h>

WiFiConfigPortal portal("WebServer-Demo", "demo123");
AsyncWebServer myServer(8080);  // Eigener Server auf Port 8080

void onWiFiConnect(String ssid, String ip) {
  Serial.println("✅ WiFi verbunden - Starte Webserver...");
  
  // Eigene Routen definieren
  myServer.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(200, "text/plain", "Hallo von meinem ESP32!");
  });
  
  myServer.on("/status", HTTP_GET, [](AsyncWebServerRequest *request){
    String json = "{\"ip\":\"" + WiFi.localIP().toString() + "\"}";
    request->send(200, "application/json", json);
  });
  
  myServer.begin();
  Serial.println("✅ Webserver auf http://" + WiFi.localIP().toString() + ":8080");
  
  // Portal-AP deaktivieren (optional)
  portal.stopAP();
}

void setup() {
  Serial.begin(115200);
  portal.onConnect(onWiFiConnect);
  portal.begin();
}

void loop() {
  portal.loop();
}
```

---

## 📂 In andere Projekte integrieren

### Methode 1: Ordner kopieren (empfohlen)

1. Kopiere den kompletten `lib/WiFiConfigPortal` Ordner:
   ```bash
   cp -r WiFi-Scan_V1/lib/WiFiConfigPortal MeinProjekt/lib/
   ```

2. Füge Dependencies in `platformio.ini` hinzu:
   ```ini
   lib_deps = 
       https://github.com/me-no-dev/ESPAsyncWebServer.git
       https://github.com/me-no-dev/AsyncTCP.git
   ```

3. Verwende in `main.cpp`:
   ```cpp
   #include <WiFiConfigPortal.h>
   ```

---

### Methode 2: Als Git-Submodule (fortgeschritten)

```bash
cd MeinProjekt
git submodule add https://github.com/ggtux/WiFi-Scan_V1.git lib/WiFiConfigPortal
```

---

### Methode 3: Manuelle Dateien

1. Erstelle `lib/WiFiConfigPortal/` in deinem Projekt
2. Kopiere `WiFiConfigPortal.h` und `WiFiConfigPortal.cpp`
3. Füge Dependencies hinzu

---

## 🎨 Web-Interface anpassen

Das HTML/CSS ist in `WiFiConfigPortal.cpp` in der Konstante `PORTAL_HTML` gespeichert. Du kannst es nach Belieben anpassen:

```cpp
// In WiFiConfigPortal.cpp
const char PORTAL_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
    <title>Mein Custom Portal</title>
    <style>
        /* Dein eigenes CSS hier */
    </style>
</head>
<body>
    <!-- Dein eigenes HTML hier -->
</body>
</html>
)rawliteral";
```

---

## 🔧 Troubleshooting

### Kompilierfehler: "WiFiConfigPortal.h not found"
- Stelle sicher, dass der Ordner `lib/WiFiConfigPortal` existiert
- Überprüfe die Ordnerstruktur

### Webserver startet nicht
- Prüfe, ob die AsyncWebServer-Bibliotheken installiert sind
- Überprüfe die Serial-Ausgabe

### Keine Netzwerke sichtbar
- ESP32 unterstützt nur 2.4 GHz WiFi
- Warte 5-10 Sekunden nach dem Laden der Seite
- Klicke auf "Refresh" im Browser

### Access Point nicht sichtbar
- Überprüfe SSID und Passwort im Code
- Starte den ESP32 neu
- Überprüfe die Serial-Ausgabe für Fehlermeldungen

---

## 📝 API-Referenz

| Methode | Rückgabe | Beschreibung |
|---------|----------|--------------|
| `begin()` | `void` | Startet Portal und Webserver |
| `loop()` | `void` | Status-Updates (optional) |
| `isConnected()` | `bool` | Prüft WiFi-Verbindung |
| `getConnectedSSID()` | `String` | Gibt verbundene SSID zurück |
| `getLocalIP()` | `String` | Gibt lokale IP zurück |
| `getAPIP()` | `String` | Gibt AP-IP zurück |
| `onConnect(callback)` | `void` | Setzt Verbindungs-Callback |
| `stopAP()` | `void` | Stoppt Access Point |

---

## 📜 Lizenz

MIT License - Frei verwendbar in eigenen Projekten.

## 👤 Autor

Erstellt als wiederverwendbares Modul für ESP32 IoT-Projekte.

## 🔗 Links

- GitHub Repository: https://github.com/ggtux/WiFi-Scan_V1
- PlatformIO: https://platformio.org/
- ESP32 Arduino Core: https://github.com/espressif/arduino-esp32
