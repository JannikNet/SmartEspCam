# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## ⚠️ Arbeitsweise für dieses Projekt (wichtig)

Dies ist eine **Projektarbeit für die FH** — der Autor muss den Code **selbst
verstehen und selbst schreiben**.

**Du sollst nichts für den Nutzer fixen oder implementieren.** Stattdessen:
- **Erkläre**, *warum* etwas falsch ist bzw. *wie* und *warum* etwas zu
  implementieren ist.
- Zeige Zusammenhänge, Hintergründe und mögliche Lösungswege auf.
- Lass den Nutzer die eigentlichen Code-Änderungen selbst vornehmen.

Nur wenn der Nutzer **ausdrücklich** um eine konkrete Code-Änderung bittet, darf
direkt editiert werden.

**Ausnahmen, bei denen du direkt Code schreiben darfst:**
- **Debug-/Test-Code** (z.B. Logging, Mess-Hilfen) darfst du schreiben, um
  Probleme einzugrenzen.
- **Teilweise Feature-Code**, um dem Nutzer *zu zeigen, wo was hinkommt* (Struktur,
  Platzierung, Aufrufstellen). Den so geschriebenen Feature-Code musst du
  anschließend **gut erklären** — die Erklärung gehört **in den Chat, nicht in
  Code-Kommentare**.

Auch in diesen Fällen gilt: keine kompletten Features stillschweigend ausbauen;
der Nutzer soll den Kern weiterhin selbst verstehen und schreiben.

## Über dieses Projekt

**SmartEspCam** ist eine **Projektarbeit im Rahmen des Studiums**
("Projektarbeit 2"). Thema: eine **KI-basierte Smarthome-Lichtsteuerung** auf
Basis einer kamerabasierten KI auf einem Mikrocontroller.

Die Kamera (XIAO ESP32S3 Sense) erkennt per On-Device-KI Personen und steuert
darüber Philips-Hue-Lampen. Ein PIR-Bewegungsmelder dient als zusätzlicher
Trigger und als Wakeup-Quelle für den Energiesparmodus (Deep Sleep). Eine kleine
Weboberfläche erlaubt das Auslösen von Aufnahmen und einfache Konfiguration.

> Hinweis: Dies ist studentische Projektarbeit / Prototyp-Code — kein
> Produktionscode. Kommentare, Logs und Variablennamen sind teils auf Deutsch.
> Es gibt keine Test-Suite und keinen Linter — `test/` und `lib/` enthalten nur
> PlatformIO-Platzhalter-READMEs.

## Hardware

> **Quelle der Wahrheit ist der Code**, nicht diese Liste. Pins, Auflösung usw.
> ändern sich während der Entwicklung — vor Aussagen dazu immer im Code
> nachsehen (z.B. PIR-Pin in `src/pir.cpp`, Kamera-Pins in `include/camera_pins.h`).

- **Board:** Seeed XIAO ESP32S3 Sense (ESP32-S3, 8 MB PSRAM)
- **Kamera:** OV2640 (Sensor des XIAO Sense), Betrieb in Graustufen (aktuell
  `FRAMESIZE_96X96` — passend zur Eingabegröße des KI-Modells)
- **Bewegungsmelder:** HC-SR501 PIR (Pin siehe `src/pir.cpp`)
- **microSD-Karte:** SPI-Bus — CS=GPIO21, SCK=GPIO7, MISO=GPIO8, MOSI=GPIO9
- **Stromversorgung:** 5V/2A Lade-/Entlade-Modul (Typ-C) mit 4,2-V-Li-Akku (siehe `bms/` im OneDrive-Material)

## Build & Toolchain

- **Build-System:** PlatformIO mit **kombiniertem Framework `arduino, espidf`**
  — also Arduino *und* ESP-IDF gleichzeitig. Es dürfen sowohl Arduino-APIs
  (`Serial`, `pinMode`, `millis`, `delay`, …) als auch ESP-IDF-APIs
  (`gpio_config`, `esp_sleep_*`, FreeRTOS-Tasks, ESP-LOG, …) genutzt werden.
  Bei Vorschlägen ruhig die jeweils passendere Ebene wählen.
- **Environment:** `seeed_xiao_esp32s3` (siehe [platformio.ini](platformio.ini)), `board_build.f_cpu = 240000000L`, custom `partitions.csv`
- **KI-Stack:** TensorFlow Lite Micro (`esp-tflite-micro`), Personenerkennung
- **Wichtige Lib:** ArduinoJson (für Hue-API); einige Arduino-Libs (`WiFi`,
  `SD`, `SPI`, `HTTPClient`, `WebServer`, …) sind in `platformio.ini` bewusst
  per `lib_ignore` ausgeschlossen, weil sie über ESP-IDF-Komponenten bzw. den
  Core selbst kommen — Doppel-Definitionen würden sonst den Build brechen.

Übliche Befehle:
- Build: `pio run`
- Upload: `pio run -t upload`
- Monitor: `pio device monitor` (115200 Baud)
- Flash komplett löschen (bei Bootloop nötig): `pio run --target erase`
- Konfig-Menü: `pio run -t menuconfig`

Es gibt keine automatisierten Tests oder Linter-Skripte in diesem Projekt —
Verifikation läuft über Build + manuelles Flashen/Monitoring auf echter Hardware.

## Code-Struktur (`src/` + `include/`)

| Datei | Inhalt |
|-------|--------|
| `main.cpp` | Setup + zwei FreeRTOS-Tasks: Task1 (PIR/KI/Foto/Hue/Deep-Sleep-Logik), Task2 (Webserver-Listener) |
| `cam.cpp` | Kamerainitialisierung (OV2640, Graustufen), Foto aufnehmen, Speichern auf SD (JPEG-Encoding via `frame2jpg_cb`, falls Rohformat) |
| `person_detect.cpp` | TFLite-Micro-Inferenz für Personenerkennung; Tensor-Arena im PSRAM |
| `model_settings.cpp` | Modell-Metadaten (Labels: "notperson"/"person") |
| `person_detect_model_data.cpp` | Eingebettete Modell-Binärdaten (~1,9 MB) |
| `Hue.cpp` | Philips-Hue-Bridge-Ansteuerung über HTTP/JSON (Lampe an/aus, Helligkeit) |
| `pir.cpp` | PIR-Sensor-Auslesen + Deep-Sleep-Wakeup-Konfiguration (ext0) |
| `DateiManager.cpp` | SD-Karte mounten, `/bilder`-Ordner, persistentes Logbuch, Dateizähler |
| `website.cpp` | WebServer (Port 80): `/` (Homepage von SD), `/capture` (aktuelles Frame als JPEG), `/camdebug` (Live-Debug-Ansicht ohne SD-Abhängigkeit) |
| `connectWiFi.cpp` | WLAN-Verbindung (Zugangsdaten in `include/config.h`) |
| `camera_pins.h` | Pin-Mapping der Kamera |

> `include/config.h` enthält WLAN-Zugangsdaten und sollte nicht eingecheckt werden.

### Ablauf zur Laufzeit

`main.cpp::setup()` initialisiert Kamera, WLAN, SD/Logbuch, Webserver und PIR,
schaltet testweise die Hue-Lampe und startet dann per `app_main()` zwei
FreeRTOS-Tasks (Pinning auf unterschiedliche Cores): Task1 pollt PIR/KI, macht
Fotos, steuert Hue und geht nach `SLEEP_TIMEOUT_MS` Inaktivität in Deep Sleep;
Task2 bedient ausschließlich `server.handleClient()` für die Weboberfläche.

## Quellen, Datenblätter und Material (OneDrive)

Das begleitende Material liegt unter:
`C:\Users\JNett\OneDrive\Projektarbeit 2  smartEsp cam`

### Studienarbeit / Ausarbeitung
> Die Ausarbeitung wird in **Overleaf** geschrieben. Lokale Dateien sind nur
> manuelle Kopien und können veraltet sein — bei Widersprüchen zählt der Text,
> den der Nutzer aktuell einfügt, bzw. nachfragen.

- `Projektarbeit_Ai_basierte_Smarthome_Lichtsteuerung.pdf` — die eigentliche Projektarbeit/Ausarbeitung (lokale Kopie, evtl. veraltet)
- `Expose_Projektarbeit_Smarthome_Lichtsteuerung.pdf` — Exposé / Themenvorstellung

### Datenblätter & Referenzhandbücher (PDF)
- `esp32-s3_datasheet.pdf`, `esp32-s3_technical_reference_manual_en.pdf` — ESP32-S3 MCU
- `OV2640-datasheet.pdf`, `OV2640DS.pdf` — Kamerasensor OV2640
- `OV3660_datasheet.pdf` — alternativer Kamerasensor OV3660
- `HC-SR501.pdf` — PIR-Bewegungsmelder
- `Mini ESP-CAM Dev Board ... XIAO ESP32S3 Sense.mhtml` — Seeed-Produktseite des Boards

### KI / Modell-Deployment
- `1906.05721v1.pdf` — wissenschaftliches Paper (KI-Hintergrund)
- `Deploying Models from Datasets to XIAO ESP32S3 _ Seeed Studio Wiki.pdf` — Anleitung Modell-Deployment
- `YoloDeploymentOptionsTFLite.pdf`, `tfliteUltralytics.pdf` — YOLO/TFLite-Deployment-Optionen
- `ai models/` — trainierte Modelle: `model.espdl`, `pedestrian_detect_pico_s8_v1.espdl`

### Stromversorgung
- `bms/` — Lade-/Entlade-Modul: Datenblatt (`datenblatt.txt`), AliExpress-Seite, Produktbild

### Sonstiges
- `quellen und sonnstige link.txt` — gesammelte Links (Espressif-Docs, PSRAM, esp-dl, TFLite, Edge Impulse, esp-tflite-micro u.a.)
- `todo und probleme.txt` — Aufgabenliste und offene Punkte
- `LogEinträge.txt` — Entwicklungs-/Fehler-Logbuch (Debugging-Verlauf)
- `sonnstige infos.txt` — kurze Notizen (z.B. Flash löschen)
- `Bilder/` — von der Kamera aufgenommene Beispielbilder (Trainings-/Testdaten)
- `backups/` — Code-/Library-Backups (u.a. Stand vor KI-Integration, esp32-camera)

## Bekannte Stolperfallen (aus dem Entwicklungs-Log)

- WLAN-Verbindung kann lange dauern (Antennenposition beachten).
- Wegen ESP-IDF + genutztem PSRAM müssen die SD-Karten-SPI-Pins fest definiert
  werden (im DateiManager), sonst Crash beim Boot.
- Bei Bootloop/Flash-Problemen hilft `pio run --target erase`.
- Die `loop()` darf **nicht** mit `vTaskDelete(NULL)` beendet werden — führt zu Problemen.
- Bei Kameraproblemen: FB-OVF-Fehler deuten auf zu hohe Verarbeitungslast hin.
