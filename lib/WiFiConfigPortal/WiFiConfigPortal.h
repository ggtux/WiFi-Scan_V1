/**
 * WiFiConfigPortal.h
 * 
 * Ein wiederverwendbares ESP32 WiFi-Konfigurationsportal mit Web-Interface
 * 
 * Verwendung:
 *   WiFiConfigPortal portal("MeinESP32", "passwort123");
 *   portal.begin();
 * 
 * Features:
 *   - Automatischer Access Point
 *   - Web-Interface zum Scannen und Verbinden
 *   - Unterstützung für versteckte Netzwerke
 *   - Status-Callbacks
 */

#ifndef WIFI_CONFIG_PORTAL_H
#define WIFI_CONFIG_PORTAL_H

#include <Arduino.h>
#include <WiFi.h>
#include <ESPAsyncWebServer.h>

class WiFiConfigPortal {
public:
    // Konstruktor
    WiFiConfigPortal(const char* apSSID = "ESP32-WiFi-Config", 
                     const char* apPassword = "12345678",
                     uint16_t serverPort = 80);
    
    // Destruktor
    ~WiFiConfigPortal();
    
    // Starte das Portal
    void begin();
    
    // Update-Schleife (optional, für Statusausgaben)
    void loop();
    
    // Prüfe, ob mit WiFi verbunden
    bool isConnected();
    
    // Hole verbundene SSID
    String getConnectedSSID();
    
    // Hole IP-Adresse
    String getLocalIP();
    
    // Hole Access Point IP
    String getAPIP();
    
    // Setze Callback für erfolgreiche Verbindung
    void onConnect(void (*callback)(String ssid, String ip));
    
    // Setze Callback für Verbindungsfehler
    void onDisconnect(void (*callback)());
    
    // Stoppe den Access Point (nach erfolgreicher Verbindung)
    void stopAP();
    
private:
    // Server-Instanz
    AsyncWebServer* _server;
    
    // Konfiguration
    const char* _apSSID;
    const char* _apPassword;
    uint16_t _serverPort;
    
    // Status
    bool _isConnecting;
    String _connectionStatus;
    unsigned long _lastStatusCheck;
    
    // Callbacks
    void (*_onConnectCallback)(String ssid, String ip);
    void (*_onDisconnectCallback)();
    
    // Interne Methoden
    void setupRoutes();
    String getHTML();
    String scanNetworks();
    bool connectToWiFi(const char* ssid, const char* password);
};

#endif // WIFI_CONFIG_PORTAL_H
