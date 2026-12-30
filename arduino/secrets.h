#ifndef SECRETS_H
#define SECRETS_H

// ==========================================
// PERSÖNLICHE ZUGANGSDATEN
// ==========================================



// Baustellen-WLAN (falls noch nichts über die Weboberfläche geändert wurde)
const char* ssid = "Cudy-DF3B";            
const char* password = "39000392";    


// Eigener Hotspot des ESP32 (für direkten Zugriff auf der Baustelle)
const char* apSsid = "Estrich-Steuerung";
const char* apPassword = "12345678";

// EMQX MQTT-Broker Einstellungen
const char* mqttServer = "r46b50eb.aka.eu-central-1.emqxsl.com";
const int   mqttPort = 8883;
const char* mqttUser = "esp32";
const char* mqttPassword = "386"; // <-- Bitte hier dein Passwort für "esp32" eintragen!
const char* mqttTopic = "estrich/geraet1/status";
const char* mqttCmdTopic = "estrich/geraet1/cmd";

// OTA-Einstellungen (für kabellose Updates)
const char* otaHostname = "estrich-ausheizer";
const char* otaPassword = "admin";

#endif
