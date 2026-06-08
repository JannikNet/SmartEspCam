#pragma once
#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

// ============================================================
//  Konfiguration – hier deine Werte eintragen
// ============================================================
#define HUE_BRIDGE_IP   "192.168.50.146"   // IP der Hue Bridge
#define HUE_APP_NAME    "esp32_cam#xiao"   // Gerätename (frei wählbar)

// Lampen-IDs – sichtbar nach hueDiscoverLights() im Serial-Monitor
#define HUE_LIGHT_ID    1                  // Erste Lampe

// ============================================================
//  Öffentliche Funktionen
// ============================================================

/**
 * Schritt 1 beim ersten Start:
 * Drücke den Knopf an der Hue Bridge, dann ruf diese Funktion auf.
 * Sie gibt den generierten Username (API-Key) im Serial-Monitor aus.
 * Diesen Username dann in HUE_USERNAME eintragen und hueRegister()
 * nicht mehr aufrufen.
 */
String hueRegister();

/**
 * Gibt alle gefundenen Lampen mit ihren IDs im Serial-Monitor aus.
 * Nützlich um herauszufinden welche ID deine Lampe hat.
 */
void hueDiscoverLights(const String& username);

/**
 * Schaltet eine Lampe ein oder aus.
 * @param username  Der API-Key der Bridge (aus hueRegister())
 * @param lightId   ID der Lampe (Zahl, z.B. 1, 2, 3)
 * @param on        true = an, false = aus
 * @return          true wenn erfolgreich
 */
bool hueSetLight(const String& username, int lightId, bool on);

/**
 * Setzt Helligkeit (0-254) und optional Farbe (hue 0-65535).
 * Lampe muss eingeschaltet sein.
 */
bool hueSetBrightness(const String& username, int lightId,
                      uint8_t brightness, int hueColor = -1);