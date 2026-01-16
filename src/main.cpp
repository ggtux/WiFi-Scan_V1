/**
 * Beispiel für die Verwendung des WiFiConfigPortal-Moduls
 * 
 * Dieses Beispiel zeigt, wie man das WiFiConfigPortal in eigenen Projekten verwendet.
 */

#include <Arduino.h>
#include <WiFiConfigPortal.h>

// Erstelle Portal-Instanz mit eigenen Credentials
WiFiConfigPortal portal("MeinESP32-Config", "meinpasswort");

// Optional: Callback-Funktion für erfolgreiche Verbindung
void onWiFiConnect(String ssid, String ip) {
  Serial.println("\n🎉 Callback: Erfolgreich verbunden!");
  Serial.println("   SSID: " + ssid);
  Serial.println("   IP: " + ip);
  
  // Hier kannst du deinen eigenen Code ausführen nach erfolgreicher Verbindung
  // z.B. MQTT verbinden, Sensoren starten, etc.
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("\n\n╔════════════════════════════════════╗");
  Serial.println("║   Mein ESP32 IoT Projekt          ║");
  Serial.println("║   mit WiFi Config Portal          ║");
  Serial.println("╚════════════════════════════════════╝\n");
  
  // Setze Callback (optional)
  portal.onConnect(onWiFiConnect);
  
  // Starte das Portal
  portal.begin();
  
  // Dein weiterer Setup-Code hier
  Serial.println("✓ Setup abgeschlossen\n");
}

void loop() {
  // Portal-Update (für Statusmeldungen)
  portal.loop();
  
  // Dein eigener Code hier
  // Zum Beispiel:
  if (portal.isConnected()) {
    // Mache etwas, wenn mit WiFi verbunden
    // z.B. Sensordaten senden
  } else {
    // Portal ist aktiv, warte auf Konfiguration
  }
  
  delay(100);
}
