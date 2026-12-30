#ifndef DISPLAY_H
#define DISPLAY_H

#include <Wire.h>
#include <U8g2lib.h>
#include <WiFi.h>
#include "config.h"
#include "secrets.h"

// Treiber fuer das blaue 1,5" SH1107 OLED (128x128 Pixel, GME128128-01 I2C)
// Pins: SDA = GPIO 21 (D21), SCL = GPIO 22 (D22), VCC = 3V3, GND = GND
U8G2_SH1107_SEEED_128X128_F_HW_I2C u8g2(U8G2_R1, /* reset=*/ U8X8_PIN_NONE);

// Zeichnet IP-Adresse mit garantiert deutlichem Punkt (2x2 px Block) statt winzigem 1px-Punkt
void drawIpWithClearDots(int x, int y, String text) {
  int curX = x;
  char buf[2] = {0, 0};
  for (unsigned int i = 0; i < text.length(); i++) {
    char c = text.charAt(i);
    if (c == '.') {
      u8g2.drawBox(curX + 1, y - 2, 2, 2);
      curX += 5;
    } else {
      buf[0] = c;
      u8g2.drawStr(curX, y, buf);
      curX += u8g2.getStrWidth(buf);
    }
  }
}

void displayEinrichten() {
  Wire.begin(21, 22);
  u8g2.begin();
  u8g2.clearBuffer();
  u8g2.drawFrame(4, 4, 120, 120);
  u8g2.drawFrame(7, 7, 114, 114);
  u8g2.setFont(u8g2_font_helvB18_tr);
  const char* brand = "STRINI";
  int bw = u8g2.getStrWidth(brand);
  u8g2.drawStr((128 - bw) / 2, 54, brand);
  u8g2.setFont(u8g2_font_helvR08_tr);
  const char* sub1 = "Estrich-Steuerung";
  u8g2.drawStr((128 - u8g2.getStrWidth(sub1)) / 2, 76, sub1);
  const char* sub2 = "Version 2.3 OLED";
  u8g2.drawStr((128 - u8g2.getStrWidth(sub2)) / 2, 92, sub2);
  u8g2.sendBuffer();
  delay(6000);
}

void displayAktualisieren() {
  u8g2.clearBuffer();

  // --- 1. KOPFZEILE: STATUS & TAG ---
  u8g2.setFont(u8g2_font_helvB08_tr);
  if (programmAktiv) {
    u8g2.drawBox(0, 0, 52, 13);
    u8g2.setDrawColor(0);
    u8g2.drawStr(5, 10, "LAEUFT");
    u8g2.setDrawColor(1);
  } else {
    u8g2.drawFrame(0, 0, 62, 13);
    u8g2.drawStr(4, 10, "GESTOPPT");
  }

  String tagStr = "Tag " + String(aktuellerTag) + "/" + String(aktiveTage);
  int tagW = u8g2.getStrWidth(tagStr.c_str());
  u8g2.drawStr(128 - tagW, 10, tagStr.c_str());
  u8g2.drawHLine(0, 15, 128);

  // --- 2. HAUPTANZEIGE: IST-VORLAUFTEMPERATUR ---
  u8g2.setFont(u8g2_font_helvR08_tr);
  u8g2.drawStr(0, 26, "IST-VORLAUF:");

  bool sensorOk = (istTemp > -100.0);
  if (sensorOk) {
    u8g2.setFont(u8g2_font_helvB24_tr);
    String istStr = String(istTemp, 1) + " C";
    u8g2.drawStr(0, 53, istStr.c_str());
    int cPos = u8g2.getStrWidth(String(istTemp, 1).c_str()) + 3;
    u8g2.drawCircle(cPos, 35, 2);
  } else {
    u8g2.setFont(u8g2_font_helvB14_tr);
    u8g2.drawStr(0, 49, "FEHLER (NC)");
  }

  // --- 3. SOLL-TEMPERATUR & GETRENNTE HYSTERESE ---
  float aktSoll = (aktuellerTag >= 1 && aktuellerTag <= 28) ? sollTemps[aktuellerTag - 1] : 0.0;
  u8g2.setFont(u8g2_font_helvB08_tr);
  String sollStr = "SOLL: " + String(aktSoll, 1) + " C (" + String(hystEin, 1) + "/" + String(hystAus, 1) + ")";
  u8g2.drawStr(0, 66, sollStr.c_str());
  u8g2.drawHLine(0, 70, 128);

  // --- 4. HEIZUNG & RESTZEIT ---
  unsigned long sekProTag = (unsigned long)stundenProTag * 3600UL;
  unsigned long restSek = 0;
  if (!programmAktiv && aktuellerTag >= aktiveTage && vergangeneSekunden == 0) {
    restSek = 0;
  } else {
    restSek = (vergangeneSekunden < sekProTag) ? (sekProTag - vergangeneSekunden) : 0;
  }
  String restStr = String(restSek / 3600) + "h " + String((restSek % 3600) / 60) + "m";

  u8g2.setFont(u8g2_font_helvB08_tr);
  u8g2.drawStr(0, 82, heizungAn ? "HEIZUNG: EIN" : "HEIZUNG: AUS");

  String restGesamt = "Rest: " + restStr;
  int restW = u8g2.getStrWidth(restGesamt.c_str());
  int heizungW = u8g2.getStrWidth(heizungAn ? "HEIZUNG: EIN" : "HEIZUNG: AUS");
  int restX = 128 - restW;
  if (restX < heizungW + 6) {
    restGesamt = restStr;
    restW = u8g2.getStrWidth(restGesamt.c_str());
    restX = 128 - restW;
  }
  u8g2.drawStr(restX, 82, restGesamt.c_str());

  // --- 5. SD-KARTE & PROJEKT/KUNDE ---
  u8g2.setFont(u8g2_font_helvR08_tr);
  String infoStr = String(sdVerfuegbar ? "SD: OK" : "SD: FEHLT");
  if (projektKunde.length() > 0) {
    infoStr += " | " + projektKunde;
  }
  if (infoStr.length() > 24) {
    infoStr = infoStr.substring(0, 24);
  }
  u8g2.drawStr(0, 94, infoStr.c_str());
  u8g2.drawHLine(0, 98, 128);

  // --- 6. NETZWERK / IP-ADRESSE ---
  u8g2.setFont(u8g2_font_helvB08_tr);
  if (WiFi.status() == WL_CONNECTED) {
    String ipLine = "IP: " + WiFi.localIP().toString();
    drawIpWithClearDots(0, 108, ipLine);
  } else {
    u8g2.drawStr(0, 108, "WLAN: Hotspot aktiv");
  }
  drawIpWithClearDots(0, 117, "AP: 192.168.4.1");

  // --- 7. SIGNATUR (EIGENE ZEILE GANZ UNTEN) ---
  u8g2.drawHLine(0, 119, 128);
  u8g2.setFont(u8g2_font_helvB08_tr);
  const char* sig = "Made by Strini";
  int sigW = u8g2.getStrWidth(sig);
  u8g2.drawStr((128 - sigW) / 2, 128, sig);

  u8g2.sendBuffer();
}

#endif
