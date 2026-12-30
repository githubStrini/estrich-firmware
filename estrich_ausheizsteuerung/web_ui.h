#ifndef WEB_UI_H
#define WEB_UI_H

#include <WebServer.h>
#include <HTTPUpdateServer.h>
#include <HTTPUpdate.h>
#include <WiFiClientSecure.h>
#include "config.h"
#include "storage.h"

HTTPUpdateServer httpUpdater;
extern float geglaetteteSteigung;

String getHtmlPage() {
  String html = "<!DOCTYPE html><html lang='de'><head><meta charset='UTF-8'>";
  html += "<meta name='viewport' content='width=device-width, initial-scale=1.0'>";
  html += "<title>Estrich-Ausheizsteuerung</title>";
  html += "<style>";
  html += "body{font-family:Arial,sans-serif;background:#f0f4f8;color:#1e293b;margin:0;padding:15px;}";
  html += ".container{max-width:1050px;margin:auto;background:#fff;padding:20px;border-radius:10px;box-shadow:0 2px 10px rgba(0,0,0,0.08);}";
  html += ".header-bar{display:flex;justify-content:space-between;align-items:center;gap:12px;margin-bottom:10px;}";
  html += "h1{margin:0;font-size:24px;color:#0f172a;}";
  html += ".ver{font-size:13px;background:#e0e7ff;color:#3730a3;padding:3px 8px;border-radius:5px;vertical-align:middle;}";
  html += ".brand-badge{background:#0f172a;color:#fff;font-weight:bold;letter-spacing:1.5px;padding:6px 12px;border-radius:6px;font-size:14px;}";
  html += ".sub{background:#e2e8f0;padding:8px 12px;border-radius:6px;font-size:13px;color:#334155;margin-bottom:18px;}";
  html += ".cards{display:grid;grid-template-columns:repeat(auto-fit,minmax(160px,1fr));gap:12px;margin-bottom:18px;}";
  html += ".card{background:#f8fafc;border:1px solid #cbd5e1;border-radius:8px;padding:12px;}";
  html += ".card-title{font-size:11px;text-transform:uppercase;color:#64748b;margin-bottom:4px;font-weight:bold;}";
  html += ".card-val{font-size:20px;font-weight:bold;color:#0f172a;}";
  html += ".status-on{color:#16a34a;} .status-off{color:#dc2626;} .status-heat{color:#ea580c;}";
  html += ".btns{display:flex;flex-wrap:wrap;gap:10px;margin-bottom:22px;}";
  html += ".btn{padding:10px 16px;border:none;border-radius:6px;font-weight:bold;cursor:pointer;text-decoration:none;color:#fff;font-size:14px;display:inline-block;}";
  html += ".btn-start{background:#16a34a;} .btn-stop{background:#dc2626;} .btn-reset{background:#d97706;} .btn-ota{background:#475569;} .btn-cloud{background:#7c3aed;} .btn-sec{background:#0284c7;} .btn-save{background:#2563eb;width:100%;font-size:16px;padding:14px;margin-top:15px;}";
  html += "h2{font-size:17px;border-bottom:1px solid #e2e8f0;padding-bottom:6px;margin-top:22px;color:#1e293b;}";
  html += ".grid-form{display:grid;grid-template-columns:repeat(auto-fit,minmax(190px,1fr));gap:12px;margin-bottom:15px;}";
  html += ".field label{display:block;font-size:12px;font-weight:bold;color:#475469;margin-bottom:4px;}";
  html += ".field input{width:100%;box-sizing:border-box;padding:8px;border:1px solid #cbd5e1;border-radius:5px;font-size:14px;}";
  html += ".legend{display:flex;flex-wrap:wrap;gap:10px;margin-bottom:12px;font-size:12px;font-weight:bold;}";
  html += ".leg-akt{background:#dcfce7;border:1px solid #16a34a;color:#166534;padding:4px 10px;border-radius:5px;}";
  html += ".leg-plan{background:#dbeafe;border:1px solid #2563eb;color:#1e40af;padding:4px 10px;border-radius:5px;}";
  html += ".leg-inakt{background:#f1f5f9;border:1px solid #cbd5e1;color:#64748b;padding:4px 10px;border-radius:5px;}";
  html += ".days-grid{display:grid;grid-template-columns:repeat(auto-fill,minmax(125px,1fr));gap:10px;}";
  html += ".day-box{border-radius:8px;padding:10px;border:1px solid #cbd5e1;background:#f8fafc;transition:all 0.2s;}";
  html += ".day-box.day-active{background:#dcfce7;border:2px solid #16a34a;}";
  html += ".day-box.day-planned{background:#dbeafe;border:1px solid #3b82f6;}";
  html += ".day-box.day-inactive{background:#f1f5f9;border:1px solid #cbd5e1;opacity:0.75;}";
  html += ".day-box label{display:block;font-size:12px;font-weight:bold;margin-bottom:5px;color:#1e293b;}";
  html += ".day-box input{width:100%;box-sizing:border-box;padding:6px;border:1px solid #94a3b8;border-radius:4px;font-size:14px;background:#fff;}";
  html += "table{width:100%;border-collapse:collapse;margin-top:10px;font-size:13px;}";
  html += "th,td{border:1px solid #cbd5e1;padding:8px;text-align:left;} th{background:#f1f5f9;}";
  html += ".badge{background:#16a34a;color:#fff;padding:2px 6px;border-radius:4px;font-size:11px;}";
  html += ".toggle-wrap{display:flex;justify-content:flex-end;margin-top:8px;}";
  html += ".btn-toggle{background:#e2e8f0;color:#1e293b;border:1px solid #cbd5e1;padding:6px 12px;border-radius:6px;font-size:13px;font-weight:bold;cursor:pointer;}";
  html += ".btn-toggle:hover{background:#cbd5e1;}";
  html += ".unsaved-bar{display:none;background:#fef3c7;border:2px solid #f59e0b;color:#92400e;padding:10px 14px;border-radius:6px;font-weight:bold;margin-top:15px;font-size:14px;}";
  html += ".btn-save.dirty{background:#ea580c;animation:pulse 1.5s infinite;} @keyframes pulse{0%,100%{opacity:1;}50%{opacity:0.85;}}";
  html += ".chart-box{background:#f8fafc;border:1px solid #cbd5e1;border-radius:8px;padding:12px;margin-top:10px;}";
  html += ".chart-tools{display:flex;flex-wrap:wrap;gap:8px;align-items:center;margin-bottom:10px;}";
  html += ".chart-legend{display:flex;flex-wrap:wrap;gap:14px;font-size:12px;font-weight:bold;margin-bottom:8px;}";
  html += ".chart-tip{font-size:12px;color:#475569;margin-top:6px;}";
  html += "#chartWrap{position:relative;width:100%;height:300px;} #tempCanvas{width:100%;height:100%;display:block;background:#fff;border:1px solid #e2e8f0;border-radius:6px;}";
  html += "#chartTooltip{position:absolute;display:none;background:rgba(15,23,42,0.92);color:#fff;padding:6px 10px;border-radius:5px;font-size:12px;pointer-events:none;white-space:nowrap;z-index:10;}";
  html += "</style></head><body><div class='container'>";
  html += "<div class='header-bar'>";
  html += "<h1>Estrich-Ausheizsteuerung <span class='ver'>v2.3 PD-Trend</span></h1>";
  html += "<div class='brand-badge'>STRINI</div>";
  html += "</div>";

  html += "<div class='sub'>Router-WLAN: ";
  if (WiFi.status() == WL_CONNECTED) {
    html += "Verbunden (" + WiFi.localIP().toString() + ")";
  } else {
    html += "Nicht verbunden";
  }
  html += " | Hotspot: " + String(apSsid) + " (" + WiFi.softAPIP().toString() + ")";
  html += " | SD-Karte: " + String(sdVerfuegbar ? "Bereit" : "Nicht gefunden");
  html += "</div>";

  float aktSoll = (aktuellerTag >= 1 && aktuellerTag <= 28) ? sollTemps[aktuellerTag - 1] : 0.0;
  float aktDynVorhalt = (geglaetteteSteigung > 0.0) ? (geglaetteteSteigung * vorhaltFaktor) : 0.0;
  unsigned long sekProTag = (unsigned long)stundenProTag * 3600UL;
  unsigned long restSek = (vergangeneSekunden < sekProTag) ? (sekProTag - vergangeneSekunden) : 0;
  if (!programmAktiv && aktuellerTag >= aktiveTage && vergangeneSekunden == 0) {
    restSek = 0;
  }
  int restStd = restSek / 3600;
  int restMin = (restSek % 3600) / 60;
  bool sensorOk = (istTemp > -100.0);

  html += "<div class='cards'>";
  html += "<div class='card'><div class='card-title'>Programmstatus</div><div id='valStatus' class='card-val ";
  html += (programmAktiv ? "status-on" : "status-off");
  html += "'>";
  html += (programmAktiv ? "L&Auml;UFT" : "GESTOPPT");
  html += "</div></div>";

  html += "<div class='card'><div class='card-title'>Aktueller Tag</div><div id='valTag' class='card-val'>Tag ";
  html += String(aktuellerTag) + " / " + String(aktiveTage);
  html += "</div></div>";

  html += "<div class='card'><div class='card-title' id='lblSoll'>Soll-Vorlauf (" + String(hystEin, 1) + "/" + String(hystAus, 1) + " | -" + String(aktDynVorhalt, 2) + "&deg;C)</div><div id='valSoll' class='card-val'>";
  html += String(aktSoll, 1);
  html += " &deg;C</div></div>";

  html += "<div class='card'><div class='card-title'>Ist-Vorlauf</div><div id='valIst' class='card-val ";
  html += (sensorOk ? "" : "status-off");
  html += "'>";
  if (sensorOk) {
    html += String(istTemp, 2) + " &deg;C";
  } else {
    html += "FEHLER (NC)";
  }
  html += "</div></div>";

  html += "<div class='card'><div class='card-title'>Heizung / Relais</div><div id='valHeiz' class='card-val ";
  html += (heizungAn ? "status-heat" : "");
  html += "'>";
  html += (heizungAn ? "EIN" : "AUS");
  html += "</div></div>";

  html += "<div class='card'><div class='card-title' id='lblRest'>Restzeit Tag ";
  html += String(aktuellerTag);
  html += "</div><div id='valRest' class='card-val'>";
  html += String(restStd) + "h " + String(restMin) + "m";
  html += "</div></div>";
  html += "</div>";

  html += "<div class='btns' style='margin-bottom:10px;'>";
  html += "<a href='/start' class='btn btn-start'>&#9654; Programm Starten</a>";
  html += "<a href='/stop' class='btn btn-stop'>&#10074;&#10074; Programm Stoppen</a>";
  html += "<a href='/reset' class='btn btn-reset' onclick=\"return confirm('Wirklich auf Tag 1 zuruecksetzen?');\">&#8634; Auf Tag 1 zur&uuml;cksetzen</a>";
  if (sdVerfuegbar) {
    html += "<a href='/newproj' class='btn btn-sec' onclick=\"return confirm('Neue Projekt-CSV-Datei mit den aktuellen Kundendaten anlegen?');\">&#128196; Neue Projekt-Datei anlegen</a>";
  }
  html += "<a href='/update' class='btn btn-ota'>&#128260; Lokal-Update (OTA)</a>";
  if (firmwareUrl.length() > 5) {
    html += "<a href='/cloudupdate' class='btn btn-cloud' onclick=\"return confirm('Firmware jetzt direkt aus dem Internet herunterladen und installieren?');\">&#9729; Online-Update (Internet)</a>";
  }
  html += "</div>";

  if (WiFi.status() == WL_CONNECTED) {
    String pdfBase = "https://" + String("githubstrini.github.io/estrich-firmware/");
    html += "<div class='btns'>";
    html += "<a href='" + pdfBase + "Kurzanleitung-Schnellstar.pdf' target='_blank' class='btn btn-sec'>&#9889; Schnellstart (PDF)</a>";
    html += "<a href='" + pdfBase + "Kurzanleitung-Temperaturregelung-v2.3-2.pdf' target='_blank' class='btn btn-sec'>&#128200; Temperaturregelung (PDF)</a>";
    html += "<a href='" + pdfBase + "Estrich-Ausheizsteuerung-Betriebsanleitung-WebAPP.pdf' target='_blank' class='btn btn-ota'>&#128196; Betriebsanleitung (PDF)</a>";
    html += "<a href='" + pdfBase + "Estrich-Ausheizsteuerung-Betriebsanleitung-v1.0.pdf' target='_blank' class='btn btn-ota'>&#128218; Anleitung v1.0 (PDF)</a>";
    html += "<a href='" + pdfBase + "' target='_blank' class='btn btn-cloud'>&#9729; Cloud-App &ouml;ffnen</a>";
    html += "</div>";
  }

  if (sdVerfuegbar) {
    html += "<h2>Gespeicherte Projekt-Protokolle (SD-Karte)</h2>";
    String aktiveZeile = "";
    String archivZeilen = "";
    int archivAnzahl = 0;

    File root = SD.open("/");
    if (root) {
      File file = root.openNextFile();
      while (file) {
        if (!file.isDirectory()) {
          String fname = String(file.name());
          if (!fname.startsWith("/")) fname = "/" + fname;
          if (fname.endsWith(".csv")) {
            if (fname == aktiveDatei) {
              aktiveZeile += "<tr><td><strong>" + fname + "</strong></td><td>" + String(file.size()) + " B</td>";
              aktiveZeile += "<td><span class='badge'>Aktiv</span></td>";
              aktiveZeile += "<td><a href='/download?file=" + fname + "'>Download</a></td></tr>";
            } else {
              archivAnzahl++;
              archivZeilen += "<tr class='archiv-row' style='display:none;'><td>" + fname + "</td><td>" + String(file.size()) + " B</td>";
              archivZeilen += "<td>-</td>";
              archivZeilen += "<td><a href='/download?file=" + fname + "'>Download</a>";
              archivZeilen += " | <a href='/selectfile?file=" + fname + "'>Aktivieren</a>";
              archivZeilen += " | <a href='/deletefile?file=" + fname + "' onclick=\"return confirm('Datei wirklich loeschen?');\">L&ouml;schen</a>";
              archivZeilen += "</td></tr>";
            }
          }
        }
        file = root.openNextFile();
      }
      root.close();
    }

    html += "<table><tr><th>Dateiname</th><th>Gr&ouml;&szlig;e</th><th>Status</th><th>Aktionen</th></tr>";
    html += aktiveZeile;
    html += archivZeilen;
    html += "</table>";

    if (archivAnzahl > 0) {
      html += "<div class='toggle-wrap'><button type='button' id='btnArchiv' class='btn-toggle' onclick='toggleArchiv(" + String(archivAnzahl) + ")'>&#9660; Weitere Projekte anzeigen (" + String(archivAnzahl) + ")</button></div>";
    }
  }

  html += "<h2>Aufheizprotokoll &amp; Temperaturverlauf (30m-Mittelwert)</h2>";
  html += "<div class='chart-box'>";
  html += "<div class='chart-tools'>";
  html += "<button type='button' class='btn-toggle' onclick='loadChartData(false)'>&#8635; SD-Verlauf aktualisieren</button>";
  html += "<button type='button' class='btn-toggle' onclick='loadChartData(true)'>&#9881; Demo-Verlauf anzeigen</button>";
  html += "<button type='button' class='btn-toggle' onclick='exportChartPng()'>&#128247; Grafik speichern (PNG)</button>";
  html += "<span id='chartModeInfo' style='font-size:12px;color:#64748b;margin-left:auto;'></span>";
  html += "</div>";
  html += "<div class='chart-legend'>";
  html += "<span style='color:#2563eb;'>&#9644; Soll-Temperatur (&deg;C, links)</span>";
  html += "<span style='color:#ea580c;'>&#9644; Ist-Temperatur 30m-Mittel (&deg;C, links)</span>";
  html += "<span style='color:#16a34a;'>&#9476; Programmtag (1-28, rechts)</span>";
  html += "</div>";
  html += "<div id='chartWrap'><canvas id='tempCanvas'></canvas><div id='chartTooltip'></div></div>";
  html += "<div class='chart-tip'>Tipp: Tippen oder fahren Sie &uuml;ber die Grafik, um Programmtag, Zeitraum sowie Soll- und 30m-Ist-Temperatur abzulesen.</div>";
  html += "</div>";

  html += "<form id='cfgForm' method='POST' action='/save'>";
  html += "<div id='unsavedWarn' class='unsaved-bar' style='margin-top:15px;margin-bottom:15px;'>&#9888; Ungespeicherte &Auml;nderungen! Bitte unten speichern (oder <a href='#' onclick=\"document.getElementById('cfgForm').submit();return false;\" style='color:#92400e;text-decoration:underline;'>hier direkt speichern</a>).</div>";
  html += "<h2>Projekt- &amp; Baustellendaten</h2><div class='grid-form'>";
  html += "<div class='field'><label>Kundenname</label><input type='text' name='kunde' value='" + projektKunde + "'></div>";
  html += "<div class='field'><label>Baustelle / Stra&szlig;e &amp; Hausnr.</label><input type='text' name='strasse' value='" + projektStrasse + "'></div>";
  html += "<div class='field'><label>PLZ &amp; Ort</label><input type='text' name='ort' value='" + projektOrt + "'></div>";
  html += "<div class='field'><label>Estrichart / Bemerkung</label><input type='text' name='bem' value='" + projektBemerkung + "'></div>";
  html += "</div>";

  html += "<h2>Programm- &amp; Heizpatronen-Regelung</h2><div class='grid-form'>";
  html += "<div class='field'><label>Ausheizdauer (1 - 28 Tage)</label><input type='number' id='inpTage' name='tage' min='1' max='28' value='" + String(aktiveTage) + "' oninput='updateDayColors();loadChartData(false);'></div>";
  html += "<div class='field'><label>Stunden pro Tag (1 - 24 Std.)</label><input type='number' name='stunden' min='1' max='24' value='" + String(stundenProTag) + "'></div>";
  html += "<div class='field'><label>Hysterese EIN (&deg;C, -5.0 bis -0.6)</label><input type='number' step='0.1' min='-5.0' max='-0.6' name='hystEin' value='" + String(hystEin, 1) + "'></div>";
  html += "<div class='field'><label>Hysterese AUS (&deg;C, -0.1 bis 3.0)</label><input type='number' step='0.1' min='-0.1' max='3.0' name='hystAus' value='" + String(hystAus, 1) + "'></div>";
  html += "<div class='field'><label>Trend-Vorhalt Faktor (0.0 - 5.0)</label><input type='number' id='inpVorhalt' step='0.1' min='0.0' max='5.0' name='vorhalt' value='" + String(vorhaltFaktor, 1) + "'></div>";
  html += "<div class='field'><label>Sch&uuml;tz-Schutzzeit (0 - 120 Sek.)</label><input type='number' min='0' max='120' name='schutz' value='" + String(schuetzSchutzSek) + "'></div>";
  html += "</div>";

  html += "<h2>Temperaturkurve (Soll-Vorlauf in &deg;C)</h2>";
  html += "<div class='legend'>";
  html += "<span class='leg-akt'>Gr&uuml;n = Aktueller Tag (<span id='legAkt'>" + String(aktuellerTag) + "</span>)</span>";
  html += "<span class='leg-plan'>Blau = Geplante Ausheiztage (1-<span id='legPlan'>" + String(aktiveTage) + "</span>)</span>";
  html += "<span class='leg-inakt'>Grau = Inaktiv</span>";
  html += "</div>";

  html += "<div class='days-grid'>";
  for (int i = 0; i < 28; i++) {
    int tagNr = i + 1;
    String cls = "day-inactive";
    String lbl = "Tag " + String(tagNr);
    if (tagNr == aktuellerTag) {
      cls = "day-active";
      lbl += " (Aktiv)";
    } else if (tagNr <= aktiveTage) {
      cls = "day-planned";
    }
    html += "<div class='day-box " + cls + "' id='box" + String(tagNr) + "'>";
    html += "<label id='lbl" + String(tagNr) + "'>" + lbl + "</label>";
    html += "<input type='number' step='0.5' min='10' max='70' name='t" + String(tagNr) + "' value='" + String(sollTemps[i], 1) + "' oninput='loadChartData(false)'>";
    html += "</div>";
  }
  html += "</div>";

  html += "<h2>Kunden-WLAN &amp; Cloud-OTA Einstellungen (Fallback)</h2><div class='grid-form'>";
  html += "<div class='field'><label>Kunden-WLAN Name (SSID)</label><input type='text' name='ssid' value='" + wifiSsid + "'></div>";
  html += "<div class='field'><label>Kunden-WLAN Passwort</label><input type='password' name='pass' value='" + wifiPassword + "'></div>";
  html += "<div class='field'><label>Online-Firmware-URL (.bin z.B. GitHub Raw)</label><input type='text' name='fwurl' placeholder='https://githubusercontent.com...' value='" + firmwareUrl + "'></div>";
  html += "</div>";

  html += "<button type='submit' id='btnSave' class='btn btn-save'>&#128190; Alle Einstellungen speichern</button>";
  html += "</form></div>";
  html += "<script>";
  html += "let aktTag = " + String(aktuellerTag) + ";";
  html += "let archivOffen = false;";
  html += "let hatUngespeichert = false;";
  html += "let chartPoints = [];";
  html += "function markDirty() {";
  html += "  if (!hatUngespeichert) {";
  html += "    hatUngespeichert = true;";
  html += "    document.getElementById('unsavedWarn').style.display = 'block';";
  html += "    let b = document.getElementById('btnSave');";
  html += "    b.classList.add('dirty');";
  html += "    b.innerHTML = '&#9888; Ungespeicherte &Auml;nderungen jetzt speichern!';";
  html += "  }";
  html += "}";
  html += "document.querySelectorAll('#cfgForm input').forEach(el => {";
  html += "  el.addEventListener('input', markDirty);";
  html += "  el.addEventListener('change', markDirty);";
  html += "});";
  html += "document.getElementById('cfgForm').addEventListener('submit', () => { hatUngespeichert = false; });";
  html += "function toggleArchiv(anzahl) {";
  html += "  archivOffen = !archivOffen;";
  html += "  document.querySelectorAll('.archiv-row').forEach(r => r.style.display = archivOffen ? 'table-row' : 'none');";
  html += "  let btn = document.getElementById('btnArchiv');";
  html += "  if (btn) btn.innerHTML = archivOffen ? '&#9650; Weitere Projekte ausblenden' : '&#9660; Weitere Projekte anzeigen (' + anzahl + ')';";
  html += "}";
  html += "function updateDayColors() {";
  html += "  let maxT = parseInt(document.getElementById('inpTage').value) || 1;";
  html += "  document.getElementById('legPlan').innerText = maxT;";
  html += "  document.getElementById('legAkt').innerText = aktTag;";
  html += "  for (let i = 1; i <= 28; i++) {";
  html += "    let box = document.getElementById('box' + i);";
  html += "    let lbl = document.getElementById('lbl' + i);";
  html += "    box.classList.remove('day-active', 'day-planned', 'day-inactive');";
  html += "    if (i === aktTag) { box.classList.add('day-active'); lbl.innerText = 'Tag ' + i + ' (Aktiv)'; }";
  html += "    else if (i <= maxT) { box.classList.add('day-planned'); lbl.innerText = 'Tag ' + i; }";
  html += "    else { box.classList.add('day-inactive'); lbl.innerText = 'Tag ' + i; }";
  html += "  }";
  html += "}";
  html += "function buildPlanCurve() {";
  html += "  let maxT = parseInt(document.getElementById('inpTage').value) || " + String(aktiveTage) + ";";
  html += "  let pts = [];";
  html += "  for (let d = 1; d <= maxT; d++) {";
  html += "    let el = document.querySelector(\"input[name='t\" + d + \"']\");";
  html += "    let sVal = el ? parseFloat(el.value) : 25.0;";
  html += "    for (let s = 0; s < 48; s++) {";
  html += "      let h1 = String(Math.floor(s / 2)).padStart(2, '0'), m1 = (s % 2 === 0) ? '00' : '30';";
  html += "      let h2 = String(Math.floor((s + 1) / 2)).padStart(2, '0'), m2 = ((s + 1) % 2 === 0) ? '00' : '30';";
  html += "      pts.push({ tag: d, label: 'Tag ' + d + ' (' + h1 + ':' + m1 + '-' + h2 + ':' + m2 + ')', soll: sVal, ist: null });";
  html += "    }";
  html += "  }";
  html += "  return pts;";
  html += "}";
  html += "function loadChartData(forceDemo) {";
  html += "  let pts = buildPlanCurve();";
  html += "  if (forceDemo) {";
  html += "    let maxDemoIdx = Math.min(pts.length, aktTag * 48);";
  html += "    for (let i = 0; i < maxDemoIdx; i++) {";
  html += "      pts[i].ist = +(pts[i].soll - 0.3 + Math.sin(i * 0.25) * 0.4).toFixed(1);";
  html += "    }";
  html += "    chartPoints = pts;";
  html += "    document.getElementById('chartModeInfo').innerText = 'Modus: Demo-Verlauf (30m-Mittel)';";
  html += "    drawChart(); return;";
  html += "  }";
  html += "  fetch('/csvdata').then(r => r.text()).then(txt => {";
  html += "    let buckets = {}; let count = 0;";
  html += "    txt.split('\\n').forEach(line => {";
  html += "      let c = line.trim().split(';');";
  html += "      if (c.length < 4) return;";
  html += "      let t = parseInt(c[1]);";
  html += "      let v = parseFloat((c[3] || '').replace(',', '.'));";
  html += "      let mTime = c[0].match(/(\\d{1,2}):(\\d{2})/);";
  html += "      if (!isNaN(t) && !isNaN(v) && v > -100 && mTime) {";
  html += "        let h = parseInt(mTime[1]) || 0;";
  html += "        let m = parseInt(mTime[2]) || 0;";
  html += "        let slot = Math.min(47, h * 2 + (m >= 30 ? 1 : 0));";
  html += "        let idx = (t - 1) * 48 + slot;";
  html += "        if (idx >= 0 && idx < pts.length) {";
  html += "          if (!buckets[idx]) buckets[idx] = { sum: 0, n: 0 };";
  html += "          buckets[idx].sum += v; buckets[idx].n++; count++;";
  html += "        }";
  html += "      }";
  html += "    });";
  html += "    if (count === 0) { loadChartData(true); return; }";
  html += "    Object.keys(buckets).forEach(k => { pts[k].ist = +(buckets[k].sum / buckets[k].n).toFixed(1); });";
  html += "    chartPoints = pts;";
  html += "    document.getElementById('chartModeInfo').innerText = 'Quelle: SD-Protokoll (' + count + ' Messwerte -> 30m-Mittel)';";
  html += "    drawChart();";
  html += "  }).catch(() => loadChartData(true));";
  html += "}";
  html += "function drawChart() {";
  html += "  let cv = document.getElementById('tempCanvas'); if (!cv || chartPoints.length === 0) return;";
  html += "  let dpr = window.devicePixelRatio || 1;";
  html += "  let w = cv.clientWidth; let h = cv.clientHeight;";
  html += "  cv.width = w * dpr; cv.height = h * dpr;";
  html += "  let ctx = cv.getContext('2d'); ctx.scale(dpr, dpr);";
  html += "  ctx.fillStyle = '#ffffff'; ctx.fillRect(0, 0, w, h);";
  html += "  let padL = 42, padR = 36, padT = 18, padB = 28;";
  html += "  let gw = w - padL - padR, gh = h - padT - padB;";
  html += "  let minT = 10, maxT = 65; let maxDay = chartPoints[chartPoints.length - 1].tag;";
  html += "  ctx.strokeStyle = '#e2e8f0'; ctx.lineWidth = 1; ctx.font = '11px Arial'; ctx.fillStyle = '#64748b';";
  html += "  for (let t = 15; t <= 65; t += 10) {";
  html += "    let y = padT + gh - ((t - minT) / (maxT - minT)) * gh;";
  html += "    ctx.beginPath(); ctx.moveTo(padL, y); ctx.lineTo(padL + gw, y); ctx.stroke();";
  html += "    ctx.fillText(t + '°', 6, y + 4);";
  html += "  }";
  html += "  let stepX = gw / Math.max(1, chartPoints.length - 1);";
  html += "  ctx.strokeStyle = '#16a34a'; ctx.setLineDash([4,4]); ctx.beginPath();";
  html += "  chartPoints.forEach((p, i) => {";
  html += "    let x = padL + i * stepX; let y = padT + gh - (p.tag / Math.max(1, maxDay)) * gh;";
  html += "    i === 0 ? ctx.moveTo(x, y) : ctx.lineTo(x, y);";
  html += "  }); ctx.stroke(); ctx.setLineDash([]);";
  html += "  ctx.fillStyle = '#16a34a'; ctx.fillText('T' + maxDay, padL + gw + 5, padT + 8); ctx.fillText('T1', padL + gw + 5, padT + gh);";
  html += "  ctx.strokeStyle = '#2563eb'; ctx.lineWidth = 2.5; ctx.beginPath();";
  html += "  chartPoints.forEach((p, i) => {";
  html += "    let x = padL + i * stepX; let y = padT + gh - ((p.soll - minT) / (maxT - minT)) * gh;";
  html += "    i === 0 ? ctx.moveTo(x, y) : ctx.lineTo(x, y);";
  html += "  }); ctx.stroke();";
  html += "  ctx.strokeStyle = '#ea580c'; ctx.lineWidth = 2.5; ctx.beginPath(); let started = false;";
  html += "  chartPoints.forEach((p, i) => {";
  html += "    if (p.ist !== null) {";
  html += "      let x = padL + i * stepX; let y = padT + gh - ((p.ist - minT) / (maxT - minT)) * gh;";
  html += "      if (!started) { ctx.moveTo(x, y); started = true; } else ctx.lineTo(x, y);";
  html += "    }";
  html += "  }); ctx.stroke();";
  html += "  for (let d = 1; d <= maxDay; d += Math.max(1, Math.floor(maxDay / 7))) {";
  html += "    let idx = (d - 1) * 48; let x = padL + idx * stepX;";
  html += "    ctx.fillStyle = '#64748b'; ctx.fillText('T' + d, x - 6, h - 8);";
  html += "  }";
  html += "}";
  html += "function exportChartPng() {";
  html += "  let cv = document.getElementById('tempCanvas');";
  html += "  let a = document.createElement('a'); a.download = 'Ausheizprotokoll-Verlauf.png'; a.href = cv.toDataURL('image/png'); a.click();";
  html += "}";
  html += "let cvEl = document.getElementById('tempCanvas');";
  html += "cvEl.addEventListener('mousemove', e => {";
  html += "  if (chartPoints.length === 0) return;";
  html += "  let rect = cvEl.getBoundingClientRect(); let rx = e.clientX - rect.left - 42;";
  html += "  let gw = rect.width - 78; let idx = Math.round((rx / Math.max(1, gw)) * (chartPoints.length - 1));";
  html += "  idx = Math.max(0, Math.min(chartPoints.length - 1, idx));";
  html += "  let p = chartPoints[idx]; let tip = document.getElementById('chartTooltip');";
  html += "  tip.style.display = 'block'; tip.style.left = Math.min(rect.width - 170, Math.max(10, e.clientX - rect.left + 10)) + 'px';";
  html += "  tip.style.top = '12px';";
  html += "  tip.innerHTML = '<strong>' + p.label + '</strong><br>Soll: ' + p.soll.toFixed(1) + ' &deg;C | Ist (30m): ' + (p.ist !== null ? p.ist.toFixed(1) + ' &deg;C' : '-');";
  html += "});";
  html += "cvEl.addEventListener('mouseleave', () => { document.getElementById('chartTooltip').style.display = 'none'; });";
  html += "window.addEventListener('resize', drawChart);";
  html += "window.addEventListener('load', () => loadChartData(false));";
  html += "setInterval(() => {";
  html += "  if (document.activeElement && document.activeElement.tagName === 'INPUT') return;";
  html += "  fetch('/status').then(r => r.json()).then(d => {";
  html += "    let st = document.getElementById('valStatus');";
  html += "    st.innerText = d.aktiv ? 'L\\u00c4UFT' : 'GESTOPPT';";
  html += "    st.className = 'card-val ' + (d.aktiv ? 'status-on' : 'status-off');";
  html += "    document.getElementById('valTag').innerText = 'Tag ' + d.tag + ' / ' + d.tage;";
  html += "    document.getElementById('lblRest').innerText = 'Restzeit Tag ' + d.tag;";
  html += "    document.getElementById('valSoll').innerHTML = d.soll.toFixed(1) + ' &deg;C';";
  html += "    document.getElementById('lblSoll').innerHTML = 'Soll-Vorlauf (' + d.hystEin.toFixed(1) + '/' + d.hystAus.toFixed(1) + ' | -' + d.dynVorhalt.toFixed(2) + '&deg;C)';";
  html += "    if (!hatUngespeichert) {";
  html += "      let vfEl = document.getElementById('inpVorhalt');";
  html += "      if (vfEl) vfEl.value = d.vorhalt.toFixed(1);";
  html += "    }";
  html += "    let istEl = document.getElementById('valIst');";
  html += "    if (d.sensorOk) { istEl.innerHTML = d.ist.toFixed(2) + ' &deg;C'; istEl.className = 'card-val'; }";
  html += "    else { istEl.innerText = 'FEHLER (NC)'; istEl.className = 'card-val status-off'; }";
  html += "    let hz = document.getElementById('valHeiz');";
  html += "    hz.innerText = d.heiz ? 'EIN' : 'AUS';";
  html += "    hz.className = 'card-val ' + (d.heiz ? 'status-heat' : '');";
  html += "    document.getElementById('valRest').innerText = d.rest;";
  html += "    if (aktTag !== d.tag) { aktTag = d.tag; updateDayColors(); loadChartData(false); }";
  html += "  }).catch(e => {});";
  html += "}, 5000);";
  html += "</script></body></html>";
  return html;
}

void handleRoot() { server.send(200, "text/html", getHtmlPage()); }

void handleStatus() {
  float aktSoll = (aktuellerTag >= 1 && aktuellerTag <= 28) ? sollTemps[aktuellerTag - 1] : 0.0;
  float aktDynVorhalt = (geglaetteteSteigung > 0.0) ? (geglaetteteSteigung * vorhaltFaktor) : 0.0;
  unsigned long sekProTag = (unsigned long)stundenProTag * 3600UL;
  unsigned long restSek = (vergangeneSekunden < sekProTag) ? (sekProTag - vergangeneSekunden) : 0;
  if (!programmAktiv && aktuellerTag >= aktiveTage && vergangeneSekunden == 0) restSek = 0;
  String restStr = String(restSek / 3600) + "h " + String((restSek % 3600) / 60) + "m";
  String json = "{\"aktiv\":" + String(programmAktiv ? "true" : "false") + ",\"tag\":" + String(aktuellerTag) + ",\"tage\":" + String(aktiveTage);
  json += ",\"soll\":" + String(aktSoll, 1) + ",\"ist\":" + String(istTemp, 2) + ",\"sensorOk\":" + String(istTemp > -100.0 ? "true" : "false");
  json += ",\"heiz\":" + String(heizungAn ? "true" : "false") + ",\"rest\":\"" + restStr + "\"";
  json += ",\"vorhalt\":" + String(vorhaltFaktor, 1) + ",\"dynVorhalt\":" + String(aktDynVorhalt, 2);
  json += ",\"hystEin\":" + String(hystEin, 1) + ",\"hystAus\":" + String(hystAus, 1) + "}";
  server.send(200, "application/json", json);
}

void handleSave() {
  if (server.hasArg("kunde")) projektKunde = server.arg("kunde");
  if (server.hasArg("strasse")) projektStrasse = server.arg("strasse");
  if (server.hasArg("ort")) projektOrt = server.arg("ort");
  if (server.hasArg("bem")) projektBemerkung = server.arg("bem");
  if (server.hasArg("tage")) aktiveTage = constrain(server.arg("tage").toInt(), 1, 28);
  if (server.hasArg("stunden")) stundenProTag = constrain(server.arg("stunden").toInt(), 1, 24);
  if (server.hasArg("hystEin")) hystEin = constrain(server.arg("hystEin").toFloat(), -5.0, -0.6);
  if (server.hasArg("hystAus")) hystAus = constrain(server.arg("hystAus").toFloat(), -0.1, 3.0);
  if (server.hasArg("vorhalt")) vorhaltFaktor = constrain(server.arg("vorhalt").toFloat(), 0.0, 5.0);
  if (server.hasArg("schutz")) schuetzSchutzSek = constrain(server.arg("schutz").toInt(), 0, 120);
  if (server.hasArg("ssid")) wifiSsid = server.arg("ssid");
  if (server.hasArg("pass")) wifiPassword = server.arg("pass");
  if (server.hasArg("fwurl")) firmwareUrl = server.arg("fwurl");
  for (int i = 0; i < 28; i++) {
    String key = "t" + String(i + 1);
    if (server.hasArg(key)) sollTemps[i] = constrain(server.arg(key).toFloat(), 10.0, 70.0);
  }
  einstellungenSpeichern();
  server.sendHeader("Location", "/"); server.send(303);
}

void handleStart() {
  programmAktiv = true; einstellungenSpeichern(); datenLoggen("Start (Web)");
  server.sendHeader("Location", "/"); server.send(303);
}

void handleStop() {
  programmAktiv = false; heizungAn = false; letzterRelaisSchaltZeit = millis(); digitalWrite(RELAIS_PIN, LOW);
  einstellungenSpeichern(); datenLoggen("Stopp (Web)"); letzterBekannterRelaisStatus = false;
  server.sendHeader("Location", "/"); server.send(303);
}

void handleReset() {
  programmAktiv = false; heizungAn = false; letzterRelaisSchaltZeit = millis(); digitalWrite(RELAIS_PIN, LOW);
  aktuellerTag = 1; vergangeneSekunden = 0; einstellungenSpeichern(); datenLoggen("Reset (Web)"); letzterBekannterRelaisStatus = false;
  server.sendHeader("Location", "/"); server.send(303);
}

void handleNewProj() {
  if (sdVerfuegbar) neueProjektDateiAnlegen();
  server.sendHeader("Location", "/"); server.send(303);
}

void handleCsvData() {
  if (sdVerfuegbar && aktiveDatei.length() > 1 && SD.exists(aktiveDatei)) {
    File f = SD.open(aktiveDatei, FILE_READ); server.streamFile(f, "text/plain"); f.close(); return;
  }
  server.send(200, "text/plain", "");
}

void handleDownload() {
  if (sdVerfuegbar && server.hasArg("file")) {
    String fname = server.arg("file"); if (!fname.startsWith("/")) fname = "/" + fname;
    if (SD.exists(fname)) {
      File f = SD.open(fname, FILE_READ); server.sendHeader("Content-Disposition", "attachment; filename=" + fname.substring(1));
      server.streamFile(f, "text/csv"); f.close(); return;
    }
  }
  server.send(404, "text/plain", "Datei nicht gefunden");
}

void handleSelectFile() {
  if (sdVerfuegbar && server.hasArg("file")) {
    String fname = server.arg("file"); if (!fname.startsWith("/")) fname = "/" + fname;
    if (SD.exists(fname)) { aktiveDatei = fname; einstellungenSpeichern(); }
  }
  server.sendHeader("Location", "/"); server.send(303);
}

void handleDeleteFile() {
  if (sdVerfuegbar && server.hasArg("file")) {
    String fname = server.arg("file"); if (!fname.startsWith("/")) fname = "/" + fname;
    if (SD.exists(fname) && fname != aktiveDatei) SD.remove(fname);
  }
  server.sendHeader("Location", "/"); server.send(303);
}

void handleCloudUpdate() {
  if (WiFi.status() != WL_CONNECTED) { server.send(400, "text/plain", "Fehler: Nicht mit Router-WLAN verbunden!"); return; }
  if (firmwareUrl.length() < 10) { server.send(400, "text/plain", "Fehler: Keine gueltige Firmware-URL!"); return; }
  server.send(200, "text/html", "<html><body style='font-family:Arial;padding:30px;'><h2>Online-Update gestartet...</h2><p>Neustart in ca. 15 Sekunden.</p><script>setTimeout(()=>location.href='/',16000);</script></body></html>");
  delay(500);
  WiFiClientSecure client; client.setInsecure(); httpUpdate.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  httpUpdate.update(client, firmwareUrl);
}

void webServerEinrichten() {
  server.on("/", HTTP_GET, handleRoot); server.on("/status", HTTP_GET, handleStatus); server.on("/save", HTTP_POST, handleSave);
  server.on("/start", HTTP_GET, handleStart); server.on("/stop", HTTP_GET, handleStop); server.on("/reset", HTTP_GET, handleReset);
  server.on("/newproj", HTTP_GET, handleNewProj); server.on("/csvdata", HTTP_GET, handleCsvData); server.on("/download", HTTP_GET, handleDownload);
  server.on("/selectfile", HTTP_GET, handleSelectFile); server.on("/deletefile", HTTP_GET, handleDeleteFile); server.on("/cloudupdate", HTTP_GET, handleCloudUpdate);
  httpUpdater.setup(&server); server.begin();
}

#endif
