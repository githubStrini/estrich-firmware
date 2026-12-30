#include <Arduino.h>
#include <WiFi.h>
#include <esp_wifi.h>
#include <WebServer.h>
#include <HTTPUpdateServer.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <SD.h>
#include <SPI.h>
#include <Preferences.h>
#include <time.h>

#include "secrets.h"
#include "config.h"

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);
WebServer server(80);
Preferences prefs;

String wifiSsid = "";
String wifiPassword = "";
String firmwareUrl = "";

bool programmAktiv = false;
int aktiveTage = 21;
int stundenProTag = 24;
int aktuellerTag = 1;
unsigned long vergangeneSekunden = 0;
float istTemp = DEVICE_DISCONNECTED_C;
float hystEin = -0.5;
float hystAus = -0.1;
float vorhaltFaktor = 1.0;
bool heizungAn = false;
bool sdVerfuegbar = false;

float sollTemps[28] = {
  25.0, 30.0, 35.0, 40.0, 45.0, 45.0, 45.0,
  45.0, 45.0, 45.0, 45.0, 40.0, 35.0, 30.0,
  25.0, 25.0, 25.0, 25.0, 25.0, 25.0, 25.0,
  25.0, 25.0, 25.0, 25.0, 25.0, 25.0, 25.0
};

String projektKunde = "";
String projektStrasse = "";
String projektOrt = "";
String projektBemerkung = "";
String aktiveDatei = "/protokoll.csv";

unsigned long letzterSekundenTakt = 0;
unsigned long letzteMessung = 0;
unsigned long letzterLog = 0;
unsigned long letzterWifiCheck = 0;
unsigned long letzterMqttCheck = 0;
unsigned long letztesDisplayUpdate = 0;
bool letzterBekannterRelaisStatus = false;
unsigned long letzterRelaisSchaltZeit = 0;
String letzterSchaltGrund = "";
bool nutzeKundenWifi = false;

// Variablen fuer dynamischen Temperatur-Trend (Steigungs-Vorhalt & Adaption)
float letzteGueltigeTemp = DEVICE_DISCONNECTED_C;
unsigned long letzteTempZeit = 0;
float geglaetteteSteigung = 0.0;
int schuetzSchutzSek = 30;
bool warteAufSpitze = false;
float maxSpitzeNachAus = 0.0;
float zielBeiAbschaltung = 0.0;
float letzterGespeicherterVorhalt = 1.0;
unsigned long letzterVorhaltSaveMs = 0;

#include "storage.h"
#include "web_ui.h"
#include "display.h"

void starteHotspot() {
  IPAddress apIP(192, 168, 4, 1);
  IPAddress apGateway(192, 168, 4, 1);
  IPAddress apSubnet(255, 255, 255, 0);
  WiFi.softAPConfig(apIP, apGateway, apSubnet);
  WiFi.softAP(apSsid, apPassword, 1, 0);
  esp_wifi_set_bandwidth(WIFI_IF_AP, WIFI_BW_HT20);
}

bool verbindeMitWlan(const String& zielSsid, const String& zielPass, int maxVersuche) {
  if (zielSsid.length() == 0) return false;
  WiFi.disconnect();
  delay(100);
  WiFi.begin(zielSsid.c_str(), zielPass.c_str());
  Serial.print("Verbinde mit WLAN: " + zielSsid);
  int versuche = 0;
  while (WiFi.status() != WL_CONNECTED && versuche < maxVersuche) {
    delay(500);
    Serial.print(".");
    versuche++;
  }
  if (WiFi.status() == WL_CONNECTED) {
    WiFi.setSleep(false);
    Serial.println("\nVerbunden mit " + zielSsid + "! IP: " + WiFi.localIP().toString());
    configTime(3600, 3600, "pool.ntp.org", "time.nist.gov");
    return true;
  }
  Serial.println("\nWLAN nicht erreichbar: " + zielSsid);
  return false;
}

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("\nStarte Estrich-Ausheizsteuerung v2.3 (mit OLED & adaptiver Trend-Regelung)...");

  displayEinrichten();

  pinMode(RELAIS_PIN, OUTPUT);
  digitalWrite(RELAIS_PIN, LOW);

  sensors.begin();
  sensors.setResolution(12);

  einstellungenLaden();

  WiFi.mode(WIFI_AP_STA);
  WiFi.setSleep(false);
  WiFi.setAutoReconnect(true);

  bool verbunden = verbindeMitWlan(String(ssid), String(password), 16);
  if (verbunden) {
    nutzeKundenWifi = false;
  } else if (wifiSsid.length() > 0 && wifiSsid != String(ssid)) {
    verbunden = verbindeMitWlan(wifiSsid, wifiPassword, 16);
    if (verbunden) {
      nutzeKundenWifi = true;
    }
  }

  if (!verbunden) {
    Serial.println("Kein Router-WLAN erreichbar, laeuft im Hotspot-Modus weiter.");
  }

  starteHotspot();
  Serial.println("AP-Hotspot aktiv: " + String(apSsid) + " | IP: " + WiFi.softAPIP().toString());

  SPI.begin(18, 19, 23, SD_CS_PIN);
  if (SD.begin(SD_CS_PIN, SPI, 1000000)) {
    sdVerfuegbar = true;
    Serial.println("SD-Karte erfolgreich erkannt.");
    if (!SD.exists(aktiveDatei)) {
      neueProjektDateiAnlegen();
    }
  } else {
    sdVerfuegbar = false;
    Serial.println("Warnung: Keine SD-Karte gefunden!");
  }

  mqttEinrichten();
  webServerEinrichten();
  displayAktualisieren();
  Serial.println("Webserver & OLED bereit.");
}
void loop() {
  server.handleClient();
  mqttLoop();
  unsigned long jetzt = millis();

  if (jetzt - letzterWifiCheck >= 30000) {
    letzterWifiCheck = jetzt;
    if (WiFi.status() != WL_CONNECTED) {
      bool hatKundenWifi = (wifiSsid.length() > 0 && wifiSsid != String(ssid));
      if (hatKundenWifi) {
        nutzeKundenWifi = !nutzeKundenWifi;
      } else {
        nutzeKundenWifi = false;
      }

      WiFi.disconnect();
      if (nutzeKundenWifi) {
        Serial.println("WLAN-Reconnect (Kunden-WLAN aus Web-UI): " + wifiSsid);
        WiFi.begin(wifiSsid.c_str(), wifiPassword.c_str());
      } else if (String(ssid).length() > 0) {
        Serial.println("WLAN-Reconnect (Standard-Baustellenrouter): " + String(ssid));
        WiFi.begin(ssid, password);
      }
      starteHotspot();
    } else {
      WiFi.setSleep(false);
    }
  }

  if (jetzt - letzteMessung >= 5000) {
    letzteMessung = jetzt;
    sensors.requestTemperatures();
    float t = sensors.getTempCByIndex(0);

    if (t != DEVICE_DISCONNECTED_C && t > -50.0 && t < 120.0) {
      if (letzteGueltigeTemp > -100.0 && letzteTempZeit > 0 && jetzt > letzteTempZeit) {
        float dtMin = (jetzt - letzteTempZeit) / 60000.0;
        if (dtMin > 0.01) {
          float rohSteigung = (t - letzteGueltigeTemp) / dtMin;
          geglaetteteSteigung = (geglaetteteSteigung * 0.7) + (rohSteigung * 0.3);
        }
      }
      letzteGueltigeTemp = t;
      letzteTempZeit = jetzt;
      istTemp = t;

      if (programmAktiv && aktuellerTag >= 1 && aktuellerTag <= aktiveTage) {
        float ziel = sollTemps[aktuellerTag - 1];

        float dynVorhalt = (geglaetteteSteigung > 0.0) ? (geglaetteteSteigung * vorhaltFaktor) : 0.0;
        float einschaltSchwelle = ziel + hystEin;
        float ausschaltSchwelle = ziel + hystAus - dynVorhalt;

        if (ausschaltSchwelle < einschaltSchwelle + 0.1) {
          ausschaltSchwelle = einschaltSchwelle + 0.1;
        }

        bool schuetzSperreAktiv = (letzterRelaisSchaltZeit > 0) && (jetzt - letzterRelaisSchaltZeit < (unsigned long)schuetzSchutzSek * 1000UL);

        if (!heizungAn && istTemp <= einschaltSchwelle) {
          if (!schuetzSperreAktiv) {
            letzterSchaltGrund = "Relais EIN (Temp)";
            heizungAn = true;
            letzterRelaisSchaltZeit = jetzt;
          }
        } else if (heizungAn && istTemp >= ausschaltSchwelle) {
          if (!schuetzSperreAktiv) {
            letzterSchaltGrund = (dynVorhalt > 0.05) ? "Relais AUS (Trend)" : "Relais AUS (Temp)";
            heizungAn = false;
            letzterRelaisSchaltZeit = jetzt;
            warteAufSpitze = true;
            maxSpitzeNachAus = istTemp;
            zielBeiAbschaltung = ziel + 0.4;
          }
        }

        // Adaptiver Trend-Vorhalt: Nachwaerme-Spitze auswerten (ab 0.06 C Abfall erkannt)
        if (warteAufSpitze && !heizungAn) {
          if (istTemp > maxSpitzeNachAus) {
            maxSpitzeNachAus = istTemp;
          } else if (istTemp <= maxSpitzeNachAus - 0.06) {
            float fehler = maxSpitzeNachAus - zielBeiAbschaltung;
            if (abs(fehler) > 0.05) {
              float schritt = constrain(fehler * 0.8, -1.5, 1.5);
              vorhaltFaktor = constrain(vorhaltFaktor + schritt, 0.0, 5.0);
              prefs.begin("estrich", false);
              prefs.putFloat("vorhalt", vorhaltFaktor);
              prefs.end();
              letzterGespeicherterVorhalt = vorhaltFaktor;
              letzterVorhaltSaveMs = jetzt;
            }
            warteAufSpitze = false;
          }
        } else if (heizungAn) {
          warteAufSpitze = false;
        }
      } else {
        if (heizungAn) {
          letzterSchaltGrund = "Stopp (Web/Programm)";
          letzterRelaisSchaltZeit = jetzt;
        }
        heizungAn = false;
        warteAufSpitze = false;
      }
    } else {
      istTemp = DEVICE_DISCONNECTED_C;
      letzteGueltigeTemp = DEVICE_DISCONNECTED_C;
      geglaetteteSteigung = 0.0;
      if (heizungAn) {
        letzterSchaltGrund = "Sensorfehler (NC)";
        letzterRelaisSchaltZeit = jetzt;
      }
      heizungAn = false;
      warteAufSpitze = false;
      sensors.begin();
      sensors.setResolution(12);
    }
    digitalWrite(RELAIS_PIN, heizungAn ? HIGH : LOW);
  }

  if (jetzt - letzterSekundenTakt >= 1000) {
    letzterSekundenTakt = jetzt;
    if (programmAktiv) {
      vergangeneSekunden++;
      unsigned long sekProTag = (unsigned long)stundenProTag * 3600UL;

      if (vergangeneSekunden >= sekProTag) {
        vergangeneSekunden = 0;
        aktuellerTag++;
        if (aktuellerTag > aktiveTage) {
          programmAktiv = false;
          if (heizungAn) {
            letzterSchaltGrund = "Programmende";
            letzterRelaisSchaltZeit = jetzt;
          }
          heizungAn = false;
          digitalWrite(RELAIS_PIN, LOW);
          aktuellerTag = aktiveTage;
        }
        einstellungenSpeichern();
      } else if (vergangeneSekunden % 300 == 0) {
        einstellungenSpeichern();
      }
    }
  }

  if (heizungAn != letzterBekannterRelaisStatus) {
    letzterBekannterRelaisStatus = heizungAn;
    String grund = (letzterSchaltGrund.length() > 0)
                     ? letzterSchaltGrund
                     : (heizungAn ? "Relais EIN" : "Relais AUS");
    letzterSchaltGrund = "";
    datenLoggen(grund);
  }

  if (jetzt - letzterLog >= LOG_INTERVALL) {
    letzterLog = jetzt;
    if (programmAktiv) {
      datenLoggen("Intervall");
    }
  }

  if (jetzt - letzterMqttCheck >= 15000) {
    letzterMqttCheck = jetzt;
    sendeStatusAnMqtt();
  }

  // Adaptiven Trend-Vorhalt maximal 1x pro Stunde im Flash sichern
  if (jetzt - letzterVorhaltSaveMs >= 3600000UL) {
    letzterVorhaltSaveMs = jetzt;
    if (abs(vorhaltFaktor - letzterGespeicherterVorhalt) >= 0.02) {
      prefs.begin("estrich", false);
      prefs.putFloat("vorhalt", vorhaltFaktor);
      prefs.end();
      letzterGespeicherterVorhalt = vorhaltFaktor;
    }
  }

  if (jetzt - letztesDisplayUpdate >= 5000) {
    letztesDisplayUpdate = jetzt;
    displayAktualisieren();
  }
}
