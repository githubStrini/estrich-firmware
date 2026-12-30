#ifndef STORAGE_H
#define STORAGE_H

#include <Preferences.h>
#include <SD.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <time.h>
#include "config.h"
#include "secrets.h"

extern Preferences prefs;
extern bool letzterBekannterRelaisStatus;
extern unsigned long letzterRelaisSchaltZeit;
WiFiClientSecure espMqttNetClient;
PubSubClient mqttClient(espMqttNetClient);

// Vorwärtsdeklarationen
void sendeStatusAnMqtt();
void datenLoggen(String ausloeser = "Intervall");

String erstelleProjektDateiname() {
  String basis = projektKunde;
  if (projektOrt.length() > 0) {
    basis += (basis.length() > 0 ? "_" : "") + projektOrt;
  }
  if (basis.length() == 0) basis = "protokoll";

  String sauber = "/";
  for (unsigned int i = 0; i < basis.length(); i++) {
    char c = basis.charAt(i);
    if (isalnum(c)) {
      sauber += c;
    } else if (c == ' ' || c == '-' || c == '_') {
      sauber += '_';
    }
  }
  if (sauber.length() <= 1) sauber = "/protokoll";
  if (sauber.length() > 26) sauber = sauber.substring(0, 26);

  String endName = sauber + ".csv";
  int zaehler = 2;
  while (SD.exists(endName) && zaehler < 50) {
    endName = sauber + "_" + String(zaehler) + ".csv";
    zaehler++;
  }
  return endName;
}

void einstellungenLaden() {
  prefs.begin("estrich", true);
  programmAktiv = prefs.getBool("aktiv", false);
  aktiveTage = prefs.getInt("tage", 21);
  stundenProTag = prefs.getInt("stunden", 24);
  aktuellerTag = prefs.getInt("aktTag", 1);
  vergangeneSekunden = prefs.getULong("sek", 0);

  float altHyst = prefs.getFloat("hyst", 0.3);
  hystEin = prefs.getFloat("hystEin", -0.6);
  hystAus = prefs.getFloat("hystAus", -0.1);
  hystEin = constrain(hystEin, -5.0, -0.6);
  hystAus = constrain(hystAus, -0.1, 3.0);
  vorhaltFaktor = prefs.getFloat("vorhalt", 1.0);
  letzterGespeicherterVorhalt = vorhaltFaktor;

  schuetzSchutzSek = prefs.getInt("schutz", 30);
  (void)altHyst;

  wifiSsid = prefs.getString("ssid", ssid);
  wifiPassword = prefs.getString("pass", password);
  firmwareUrl = prefs.getString("fwurl", "");

  projektKunde = prefs.getString("kunde", "");
  projektStrasse = prefs.getString("strasse", "");
  projektOrt = prefs.getString("ort", "");
  projektBemerkung = prefs.getString("bem", "");
  aktiveDatei = prefs.getString("aktFile", "/protokoll.csv");

  for (int i = 0; i < 28; i++) {
    String key = "t" + String(i);
    sollTemps[i] = prefs.getFloat(key.c_str(), sollTemps[i]);
  }
  prefs.end();
}

void einstellungenSpeichern() {
  prefs.begin("estrich", false);
  prefs.putBool("aktiv", programmAktiv);
  prefs.putInt("tage", aktiveTage);
  prefs.putInt("stunden", stundenProTag);
  prefs.putInt("aktTag", aktuellerTag);
  prefs.putULong("sek", vergangeneSekunden);
  prefs.putFloat("hystEin", hystEin);
  prefs.putFloat("hystAus", hystAus);
  prefs.putFloat("vorhalt", vorhaltFaktor);
  prefs.putInt("schutz", schuetzSchutzSek);

  prefs.putString("ssid", wifiSsid);
  prefs.putString("pass", wifiPassword);
  prefs.putString("fwurl", firmwareUrl);

  prefs.putString("kunde", projektKunde);
  prefs.putString("strasse", projektStrasse);
  prefs.putString("ort", projektOrt);
  prefs.putString("bem", projektBemerkung);
  prefs.putString("aktFile", aktiveDatei);

  for (int i = 0; i < 28; i++) {
    String key = "t" + String(i);
    prefs.putFloat(key.c_str(), sollTemps[i]);
  }
  prefs.end();
}

void neueProjektDateiAnlegen() {
  if (!sdVerfuegbar) return;
  aktiveDatei = erstelleProjektDateiname();
  einstellungenSpeichern();

  File file = SD.open(aktiveDatei, FILE_WRITE);
  if (file) {
    file.println("Estrich-Ausheizprotokoll");
    file.println("Kunde:;" + projektKunde);
    file.println("Baustelle/Strasse:;" + projektStrasse);
    file.println("PLZ/Ort:;" + projektOrt);
    file.println("Estrichart/Bemerkung:;" + projektBemerkung);
    file.println("Regelung (EIN / AUS / Vorhalt):;" + String(hystEin, 1) + " / " + String(hystAus, 1) + " C | Faktor " + String(vorhaltFaktor, 1));
    file.println("");
    file.println("Zeitstempel;Tag;Soll_Temp_C;Ist_Temp_C;Heizung_Status;Ausloeser");
    file.close();
  }
}

String getZeitstempel() {
  struct tm timeinfo;
  if (getLocalTime(&timeinfo, 50)) {
    char buf[25];
    strftime(buf, sizeof(buf), "%d.%m.%Y %H:%M:%S", &timeinfo);
    return String(buf);
  }
  unsigned long std = vergangeneSekunden / 3600;
  unsigned long min = (vergangeneSekunden % 3600) / 60;
  char buf[30];
  snprintf(buf, sizeof(buf), "Laufzeit T%d %02lu:%02lu", aktuellerTag, std, min);
  return String(buf);
}

String jsonEscape(String s) {
  String out = "";
  for (unsigned int i = 0; i < s.length(); i++) {
    char c = s.charAt(i);
    if (c == '\"') out += "\\\"";
    else if (c == '\\') out += "\\\\";
    else if (c == '\n' || c == '\r') out += " ";
    else out += c;
  }
  return out;
}

void verarbeiteMqttBefehl(char* topic, byte* payload, unsigned int length) {
  String msg = "";
  for (unsigned int i = 0; i < length; i++) {
    msg += (char)payload[i];
  }
  msg.trim();
  Serial.println("MQTT-Befehl empfangen: " + msg);

  if (msg == "START") {
    programmAktiv = true;
    einstellungenSpeichern();
  } else if (msg == "STOP") {
    bool warAn = heizungAn;
    programmAktiv = false;
    heizungAn = false;
    letzterBekannterRelaisStatus = false;
    letzterRelaisSchaltZeit = millis();
    digitalWrite(RELAIS_PIN, LOW);
    einstellungenSpeichern();
    if (warAn) {
      datenLoggen("Stopp (MQTT)");
    }
  } else if (msg == "RESET") {
    bool warAn = heizungAn;
    programmAktiv = false;
    heizungAn = false;
    letzterBekannterRelaisStatus = false;
    letzterRelaisSchaltZeit = millis();
    digitalWrite(RELAIS_PIN, LOW);
    aktuellerTag = 1;
    vergangeneSekunden = 0;
    einstellungenSpeichern();
    if (warAn) {
      datenLoggen("Reset (MQTT)");
    }
  } else if (msg.startsWith("SET_DAY:")) {
    int p1 = msg.indexOf(':');
    int p2 = msg.indexOf(':', p1 + 1);
    if (p1 > 0 && p2 > p1) {
      int tagNr = msg.substring(p1 + 1, p2).toInt();
      float val = msg.substring(p2 + 1).toFloat();
      if (tagNr >= 1 && tagNr <= 28) {
        sollTemps[tagNr - 1] = constrain(val, 10.0, 70.0);
        einstellungenSpeichern();
      }
    }
  } else if (msg.startsWith("SET_CFG:")) {
    int p1 = msg.indexOf(':');
    int p2 = msg.indexOf(':', p1 + 1);
    int p3 = msg.indexOf(':', p2 + 1);
    if (p1 > 0 && p2 > p1 && p3 > p2) {
      aktiveTage = constrain(msg.substring(p1 + 1, p2).toInt(), 1, 28);
      stundenProTag = constrain(msg.substring(p2 + 1, p3).toInt(), 1, 24);
      int p4 = msg.indexOf(':', p3 + 1);
      int p5 = (p4 > p3) ? msg.indexOf(':', p4 + 1) : -1;
      if (p4 > p3 && p5 > p4) {
        int p6 = msg.indexOf(':', p5 + 1);
        hystEin = constrain(msg.substring(p3 + 1, p4).toFloat(), -5.0, -0.6);
        hystAus = constrain(msg.substring(p4 + 1, p5).toFloat(), -0.1, 3.0);
        if (p6 > p5) {
          vorhaltFaktor = constrain(msg.substring(p5 + 1, p6).toFloat(), 0.0, 5.0);
          schuetzSchutzSek = constrain(msg.substring(p6 + 1).toInt(), 0, 120);
        } else {
          vorhaltFaktor = constrain(msg.substring(p5 + 1).toFloat(), 0.0, 5.0);
        }
      } else {
        float alt = constrain(msg.substring(p3 + 1).toFloat(), 0.6, 5.0);
        hystEin = -alt;
        hystAus = -0.1;
      }
      einstellungenSpeichern();
    }
  } else if (msg == "GET_CHART") {
    if (sdVerfuegbar && aktiveDatei.length() > 1 && SD.exists(aktiveDatei)) {
      float sum[336] = {0};
      uint16_t cnt[336] = {0};
      File f = SD.open(aktiveDatei, FILE_READ);
      while (f.available()) {
        String line = f.readStringUntil('\n');
        line.trim();
        int p1 = line.indexOf(';');
        int p2 = (p1 > 0) ? line.indexOf(';', p1 + 1) : -1;
        int p3 = (p2 > p1) ? line.indexOf(';', p2 + 1) : -1;
        int p4 = (p3 > p2) ? line.indexOf(';', p3 + 1) : -1;
        if (p4 > p3) {
          int t = line.substring(p1 + 1, p2).toInt();
          float v = line.substring(p3 + 1, p4).toFloat();
          int dp = line.indexOf(':');
          int h = (dp >= 2) ? line.substring(dp - 2, dp).toInt() : 0;
          if (t >= 1 && t <= 28 && v > -100.0 && h >= 0 && h <= 23) {
            int idx = (t - 1) * 12 + (h / 2);
            if (idx >= 0 && idx < 336) { sum[idx] += v; cnt[idx]++; }
          }
        }
      }
      f.close();
      String out = "";
      for (int i = 0; i < 336; i++) {
        if (cnt[i] > 0) {
          if (out.length() > 0) out += ";";
          out += String(i) + ":" + String(sum[i] / cnt[i], 1);
        }
      }
      mqttClient.publish("estrich/geraet1/chart", out.length() > 0 ? out.c_str() : "EMPTY");
    } else {
      mqttClient.publish("estrich/geraet1/chart", "EMPTY");
    }
  }
  sendeStatusAnMqtt();
}

void mqttEinrichten() {
  if (String(mqttServer).length() < 5) return;
  espMqttNetClient.setInsecure();
  mqttClient.setServer(mqttServer, mqttPort);
  mqttClient.setBufferSize(3072);
  mqttClient.setCallback(verarbeiteMqttBefehl);
}

void mqttLoop() {
  if (String(mqttServer).length() < 5 || WiFi.status() != WL_CONNECTED) return;
  if (!mqttClient.connected()) {
    String clientId = "ESP32-Estrich-" + String((uint32_t)ESP.getEfuseMac(), HEX);
    if (mqttClient.connect(clientId.c_str(), mqttUser, mqttPassword)) {
      Serial.println("Mit EMQX MQTT-Broker verbunden!");
      mqttClient.subscribe(mqttCmdTopic);
      sendeStatusAnMqtt();
    }
  } else {
    mqttClient.loop();
  }
}

void sendeStatusAnMqtt() {
  if (String(mqttServer).length() < 5 || !mqttClient.connected()) return;

  float aktSoll = (aktuellerTag >= 1 && aktuellerTag <= 28) ? sollTemps[aktuellerTag - 1] : 0.0;
  unsigned long sekProTag = (unsigned long)stundenProTag * 3600UL;
  unsigned long restSek = (vergangeneSekunden < sekProTag) ? (sekProTag - vergangeneSekunden) : 0;
  if (!programmAktiv && aktuellerTag >= aktiveTage && vergangeneSekunden == 0) {
    restSek = 0;
  }
  String restStr = String(restSek / 3600) + "h " + String((restSek % 3600) / 60) + "m";
  bool sensorOk = (istTemp > -100.0);

  String payload = "{";
  payload += "\"aktiv\":" + String(programmAktiv ? "true" : "false") + ",";
  payload += "\"tag\":" + String(aktuellerTag) + ",";
  payload += "\"tage\":" + String(aktiveTage) + ",";
  payload += "\"stunden\":" + String(stundenProTag) + ",";
  payload += "\"hystEin\":" + String(hystEin, 1) + ",";
  payload += "\"hystAus\":" + String(hystAus, 1) + ",";
  payload += "\"vorhalt\":" + String(vorhaltFaktor, 1) + ",";
  payload += "\"schutz\":" + String(schuetzSchutzSek) + ",";
  payload += "\"soll\":" + String(aktSoll, 1) + ",";
  payload += "\"ist\":" + String(sensorOk ? String(istTemp, 1) : "null") + ",";
  payload += "\"sensorOk\":" + String(sensorOk ? "true" : "false") + ",";
  payload += "\"heiz\":" + String(heizungAn ? "true" : "false") + ",";
  payload += "\"sd\":" + String(sdVerfuegbar ? "true" : "false") + ",";
  payload += "\"ip\":\"" + WiFi.localIP().toString() + "\",";
  payload += "\"rest\":\"" + restStr + "\",";
  payload += "\"kunde\":\"" + jsonEscape(projektKunde) + "\",";
  payload += "\"strasse\":\"" + jsonEscape(projektStrasse) + "\",";
  payload += "\"ort\":\"" + jsonEscape(projektOrt) + "\",";
  payload += "\"bem\":\"" + jsonEscape(projektBemerkung) + "\",";
  payload += "\"temps\":[";
  for (int i = 0; i < 28; i++) {
    payload += String(sollTemps[i], 1);
    if (i < 27) payload += ",";
  }
  payload += "]}";

  mqttClient.publish(mqttTopic, payload.c_str(), true);
}

void datenLoggen(String ausloeser) {
  float aktSoll = (aktuellerTag >= 1 && aktuellerTag <= 28) ? sollTemps[aktuellerTag - 1] : 0.0;
  String zeit = getZeitstempel();

  if (sdVerfuegbar) {
    if (!SD.exists(aktiveDatei)) {
      neueProjektDateiAnlegen();
    }
    File file = SD.open(aktiveDatei, FILE_APPEND);
    if (file) {
      String tempText = (istTemp <= -100.0) ? "FEHLER (NC)" : String(istTemp, 1);
      String zeile = zeit + ";" + String(aktuellerTag) + ";" + String(aktSoll, 1) + ";" + tempText + ";" + (heizungAn ? "EIN" : "AUS") + ";" + ausloeser;
      file.println(zeile);
      file.close();
    }
  }
  sendeStatusAnMqtt();
}

#endif
