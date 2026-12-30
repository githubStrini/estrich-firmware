#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

#define ONE_WIRE_BUS 4     // DS18B20 Datenpin (D4 / GPIO 4)
#define RELAIS_PIN 26      // Heizungsrelais (D26 / GPIO 26)
#define SD_CS_PIN 5        // MicroSD Chip Select (D5 / GPIO 5)

#define LOG_INTERVALL 300000UL // 5 Minuten (300000 ms)

extern bool programmAktiv;
extern int aktiveTage;
extern int stundenProTag;
extern int aktuellerTag;
extern unsigned long vergangeneSekunden;
extern float istTemp;
extern float hystEin;
extern float hystAus;
extern float vorhaltFaktor;
extern bool heizungAn;
extern bool sdVerfuegbar;
extern float sollTemps[28];

extern String wifiSsid;
extern String wifiPassword;
extern String firmwareUrl;

extern String projektKunde;
extern String projektStrasse;
extern String projektOrt;
extern String projektBemerkung;
extern String aktiveDatei;

#endif
