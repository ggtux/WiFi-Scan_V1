# WiFi-Scan_V1

ESP32-basiertes WiFi-Konfigurationsportal mit modernem Web-Interface zum Scannen und Verbinden mit WLAN-Netzwerken.

## 🔧 Hardware-Anforderungen

- ESP32 Development Board (z.B. ESP32-DevKitC, ESP32-WROOM)
- USB-Kabel zur Programmierung und Stromversorgung
- Computer mit USB-Anschluss

## 📋 Software-Anforderungen

- [Visual Studio Code](https://code.visualstudio.com/)
- [PlatformIO IDE Extension](https://platformio.org/install/ide?install=vscode)
- Python 3.x (wird automatisch von PlatformIO installiert)

## 🚀 Installation & Setup

### 1. PlatformIO Extension installieren

Öffnen Sie VS Code und installieren Sie die PlatformIO IDE Extension:
- Drücken Sie `Ctrl+Shift+X` (oder `Cmd+Shift+X` auf macOS)
- Suchen Sie nach "PlatformIO IDE"
- Klicken Sie auf "Install"

### 2. Projekt öffnen

```bash
git clone <repository-url>
cd WiFi-Scan_V1
code .
```

## 🔨 Kompilieren

Verwenden Sie einen der folgenden Wege:

**Option 1: PlatformIO Toolbar**
- Klicken Sie auf das PlatformIO-Icon in der Seitenleiste
- Wählen Sie "Build" unter PROJECT TASKS

**Option 2: Terminal**
```bash
pio run
```

**Option 3: Tastenkombination**
- `Ctrl+Alt+B` (oder `Cmd+Alt+B` auf macOS)

## 📤 Upload zum ESP32

**Option 1: PlatformIO Toolbar**
- Schließen Sie den ESP32 per USB an
- Klicken Sie auf "Upload" unter PROJECT TASKS

**Option 2: Terminal**
```bash
pio run --target upload
```

**Option 3: Tastenkombination**
- `Ctrl+Alt+U` (oder `Cmd+Alt+U` auf macOS)

## 🌐 Verwendung

### Schritt 1: ESP32 hochladen und starten
Nach dem Upload startet der ESP32 automatisch einen WiFi Access Point.

### Schritt 2: Mit dem ESP32 verbinden
1. Öffnen Sie die WiFi-Einstellungen auf Ihrem Smartphone/Computer
2. Verbinden Sie sich mit dem Netzwerk:
   - **SSID:** `ESP32-WiFi-Config`
   - **Passwort:** `12345678`

### Schritt 3: Webportal öffnen
1. Öffnen Sie einen Webbrowser
2. Navigieren Sie zu: `http://192.168.4.1`
3. Das moderne Konfigurationsportal wird angezeigt

### Schritt 4: WiFi-Netzwerk wählen

**Methode 1: Dropdown-Auswahl (für sichtbare Netzwerke)**
1. Wählen Sie ein Netzwerk aus der automatisch generierten Liste
2. Geben Sie das Passwort ein
3. Klicken Sie auf "Verbinden"

**Methode 2: Manuelle Eingabe (für versteckte Netzwerke)**
1. Scrollen Sie nach unten zum Bereich "Manuelle SSID-Eingabe"
2. Geben Sie die SSID ein
3. Geben Sie das Passwort ein
4. Klicken Sie auf "Mit manueller SSID verbinden"

### Schritt 5: Verbindungsstatus
- Das Portal zeigt den Verbindungsstatus an
- Bei erfolgreicher Verbindung wird die zugewiesene IP-Adresse angezeigt
- Der ESP32 bleibt als Access Point erreichbar

## 📊 Features

### 🎨 Modernes Web-Interface
- Responsives Design mit Gradient-Hintergrund
- Intuitive Benutzeroberfläche
- Animationen und Hover-Effekte
- Mobile-optimiert

### 📡 WiFi-Funktionen
- Automatisches Scannen aller verfügbaren Netzwerke
- Anzeige von Signalstärke (RSSI)
- Verschlüsselungstyp-Anzeige (WPA2, WPA3, Open, etc.)
- Auto-Refresh alle 15 Sekunden
- Unterstützung für versteckte Netzwerke

### 🔒 Sicherheit
- Passwort-geschützter Access Point
- Sichere Passwortübertragung
- Verschlüsselungstyp-Anzeige

### 📱 Status-Feedback
- Echtzeit-Verbindungsstatus
- Erfolgs-/Fehlermeldungen
- IP-Adress-Anzeige nach Verbindung

## 📸 Screenshot-Beschreibung

Das Web-Interface zeigt:
- 📶 **WiFi-Icon**: Symbolisiert die drahtlose Verbindung
- **Dropdown-Menü**: Liste aller verfügbaren Netzwerke mit Signalstärke
- **Passwort-Feld**: Sichere Eingabe für das gewählte Netzwerk
- **Divider**: Visuelle Trennung zwischen den beiden Modi
- **Manuelle Eingabe**: Für versteckte SSID-Eingabe
- **Status-Box**: Zeigt Erfolg/Fehler/Info-Meldungen

## 📊 Serial Monitor

Um Debug-Informationen zu sehen:

**Option 1: PlatformIO Toolbar**
- Klicken Sie auf "Monitor" unter PROJECT TASKS

**Option 2: Terminal**
```bash
pio device monitor
```

**Baudrate:** 115200

### Beispiel Serial Monitor Ausgabe

```
=================================
   ESP32 WiFi Config Portal
=================================

Access Point gestartet
SSID: ESP32-WiFi-Config
Passwort: 12345678
IP-Adresse: 192.168.4.1

Öffne http://192.168.4.1 im Browser

Webserver gestartet!

Verbinde mit: MeinWLAN
..........
Erfolgreich verbunden!
IP-Adresse: 192.168.1.105

✓ Verbunden mit: MeinWLAN
  IP-Adresse: 192.168.1.105
  Signalstärke: -42 dBm
```

## 🗂️ Projektstruktur

```
WiFi-Scan_V1/
├── .github/
│   └── copilot-instructions.md  # Projekt-Dokumentation
├── src/
│   └── main.cpp                 # Hauptprogramm mit Webserver
├── platformio.ini               # PlatformIO Konfiguration
├── .gitignore                   # Git Ignore-Regeln
└── README.md                    # Diese Datei
```

## ⚙️ Konfiguration

Die Projektkonfiguration befindet sich in [platformio.ini](platformio.ini):

```ini
[env:esp32dev]
platform = espressif32
board = esp32dev
framework = arduino
monitor_speed = 115200
lib_deps = 
    https://github.com/me-no-dev/ESPAsyncWebServer.git
    https://github.com/me-no-dev/AsyncTCP.git
```

### Anpassungen

**Access Point Credentials ändern**:
Bearbeiten Sie in [src/main.cpp](src/main.cpp):
```cpp
const char* ap_ssid = "ESP32-WiFi-Config";
const char* ap_password = "12345678";
```

**Scan-Intervall ändern**:
Im JavaScript-Code (Zeile ~330):
```javascript
setInterval(loadNetworks, 15000); // 15 Sekunden
```

**Status-Update-Intervall ändern**:
In der `loop()`-Funktion:
```cpp
if (millis() - lastCheck > 30000) // 30 Sekunden
```

**Anderes ESP32-Board**:
Ändern Sie in [platformio.ini](platformio.ini):
```ini
board = esp32-s3-devkitc-1  # Für ESP32-S3
```

## 🐛 Troubleshooting

**Problem: "Serial port not found"**
- Stellen Sie sicher, dass der ESP32 korrekt angeschlossen ist
- Überprüfen Sie, ob der richtige USB-Treiber installiert ist (CP210x oder CH340)
- Unter Linux: Fügen Sie Ihren Benutzer zur `dialout`-Gruppe hinzu:
  ```bash
  sudo usermod -a -G dialout $USER
  ```

**Problem: Upload schlägt fehl**
- Drücken Sie den BOOT-Button am ESP32 während des Uploads
- Überprüfen Sie die USB-Verbindung
- Starten Sie den ESP32 neu (RESET-Button)

**Problem: Kann nicht mit Access Point verbinden**
- Überprüfen Sie das Passwort (Standard: `12345678`)
- Stellen Sie sicher, dass der ESP32 gestartet ist (Serial Monitor prüfen)
- Versuchen Sie, das WiFi auf Ihrem Gerät neu zu starten

**Problem: Webseite lädt nicht**
- Überprüfen Sie die IP-Adresse (Standard: `192.168.4.1`)
- Stellen Sie sicher, dass Sie mit dem ESP32-AP verbunden sind
- Versuchen Sie `http://` statt `https://`
- Leeren Sie den Browser-Cache

**Problem: Keine Netzwerke gefunden**
- Überprüfen Sie, ob die Antenne korrekt angeschlossen ist
- Stellen Sie sicher, dass 2.4 GHz WiFi-Netzwerke verfügbar sind
- Der ESP32 unterstützt nur 2.4 GHz, nicht 5 GHz
- Warten Sie ca. 5 Sekunden nach dem Laden der Seite

**Problem: Verbindung zum Netzwerk schlägt fehl**
- Überprüfen Sie das Passwort
- Stellen Sie sicher, dass das Netzwerk 2.4 GHz verwendet
- Bei versteckten Netzwerken: Verwenden Sie die manuelle Eingabe
- Prüfen Sie den Serial Monitor für detaillierte Fehlermeldungen

## 📡 API-Endpunkte

Der ESP32 stellt folgende REST-API-Endpunkte bereit:

### `GET /`
Liefert die HTML-Hauptseite

### `GET /scan`
Scannt WiFi-Netzwerke und gibt JSON zurück:
```json
{
  "networks": [
    {
      "ssid": "MeinWLAN",
      "rssi": -42,
      "encryption": "WPA2-PSK"
    }
  ]
}
```

### `POST /connect`
Verbindet mit einem WiFi-Netzwerk
- **Parameter**: `ssid`, `password`
- **Response**:
```json
{
  "success": true,
  "message": "Verbindung hergestellt!"
}
```

### `GET /status`
Gibt den aktuellen Verbindungsstatus zurück:
```json
{
  "connected": true,
  "ssid": "MeinWLAN",
  "ip": "192.168.1.105",
  "rssi": -42
}
```

## 🔧 Technische Details

### Verwendete Bibliotheken
- **ESPAsyncWebServer**: Asynchroner Webserver für ESP32
- **AsyncTCP**: TCP-Bibliothek für asynchrone Verbindungen
- **WiFi**: Standard ESP32 WiFi-Bibliothek

### Arbeitsmodus
Der ESP32 läuft im **AP+STA Modus**:
- **AP (Access Point)**: Für das Konfigurationsportal
- **STA (Station)**: Für die Verbindung zu einem bestehenden WiFi

### Speicherverbrauch
- **RAM**: ~13.4% (43.816 Bytes von 327.680 Bytes)
- **Flash**: ~60.7% (795.373 Bytes von 1.310.720 Bytes)

## 📜 Lizenz

Dieses Projekt steht unter der MIT-Lizenz.

## 👤 Autor

Erstellt mit PlatformIO, Arduino Framework und ESPAsyncWebServer für ESP32.

## 🤝 Beitragen

Contributions, Issues und Feature-Requests sind willkommen!

## 🔗 Nützliche Links

- [PlatformIO Dokumentation](https://docs.platformio.org/)
- [ESP32 Arduino Core](https://github.com/espressif/arduino-esp32)
- [ESPAsyncWebServer](https://github.com/me-no-dev/ESPAsyncWebServer)
- [AsyncTCP](https://github.com/me-no-dev/AsyncTCP)

---

**Hinweis**: Dieses Projekt scannt und verbindet WiFi-Netzwerke. Es dient ausschließlich zur Konfiguration des ESP32 und versucht nicht, auf geschützte Netzwerke ohne Autorisierung zuzugreifen.
