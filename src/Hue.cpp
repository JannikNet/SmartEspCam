#include "hue.h"


static String hueSendRequest(const String& method,
                              const String& path,
                              const String& body = "")
{
    HTTPClient http;
    String url = String("http://") + HUE_BRIDGE_IP + path;

    http.begin(url);
    http.addHeader("Content-Type", "application/json");

    int httpCode = -1;
    if (method == "POST") {
        httpCode = http.POST(body);
    } else if (method == "PUT") {
        httpCode = http.PUT(body);
    } else if (method == "GET") {
        httpCode = http.GET();
    }

    String response = "";
    if (httpCode > 0) {
        response = http.getString();
        Serial.printf("[Hue] %s %s -> HTTP %d\n",
                      method.c_str(), path.c_str(), httpCode);
    } else {
        Serial.printf("[Hue] Fehler bei %s %s: %s\n",
                      method.c_str(), path.c_str(),
                      http.errorToString(httpCode).c_str());
    }

    http.end();
    return response;
}


// Registrierung: Bridge-Knopf drücken, dann aufrufen

String hueRegister()
{
    Serial.println("[Hue] Versuche Registrierung...");
    Serial.println("[Hue] Bitte Knopf an der Bridge drücken!");

    // Bis zu 30 Sekunden auf den Knopfdruck warten
    for (int attempt = 0; attempt < 30; attempt++) {
        String body = String("{\"devicetype\":\"") + HUE_APP_NAME + "\"}";
        String resp = hueSendRequest("POST", "/api", body);

        // Antwort parsen: [{"success":{"username":"abc123..."}}]
        JsonDocument doc;
        DeserializationError err = deserializeJson(doc, resp);

        if (!err && doc.is<JsonArray>()) {
            JsonObject first = doc[0];
            if (first.containsKey("success")) {
                String username = first["success"]["username"].as<String>();
                Serial.println("\n[Hue] *** Registrierung erfolgreich! ***");
                Serial.println("[Hue] Dein Username (API-Key):");
                Serial.println("      " + username);
                Serial.println("[Hue] Trage diesen in deinen Code ein!");
                return username;
            }
            if (first.containsKey("error")) {
                int errType = first["error"]["type"];
                if (errType == 101) {
                    Serial.printf("[Hue] Warte auf Knopfdruck... (%d/30)\n",
                                  attempt + 1);
                }
            }
        }
        delay(1000);
    }

    Serial.println("[Hue] Registrierung fehlgeschlagen – Knopf wurde nicht gedrückt.");
    return "";
}


//  Lampen auflisten
void hueDiscoverLights(const String& username)
{
    String path = "/api/" + username + "/lights";
    String resp = hueSendRequest("GET", path);

    JsonDocument doc;
    DeserializationError err = deserializeJson(doc, resp);
    if (err) {
        Serial.println("[Hue] JSON-Fehler beim Auflisten der Lampen");
        return;
    }

    Serial.println("\n[Hue] ── Gefundene Lampen ──────────────────");
    for (JsonPair light : doc.as<JsonObject>()) {
        String id   = light.key().c_str();
        String name = light.value()["name"].as<String>();
        bool   on   = light.value()["state"]["on"].as<bool>();
        Serial.printf("  ID: %s | Name: %s | Status: %s\n",
                      id.c_str(), name.c_str(), on ? "AN" : "AUS");
    }
    Serial.println("[Hue] ────────────────────────────────────────\n");
}


// ein/ ausschalten
bool hueSetLight(const String& username, int lightId, bool on)
{
    String path = "/api/" + username +
                  "/lights/" + String(lightId) + "/state";

    // JSON-Body: {"on": true} oder {"on": false}
    String body = String("{\"on\":") + (on ? "true" : "false") + "}";

    String resp = hueSendRequest("PUT", path, body);

    // Erfolgscheck: [{"success":{...}}]
    JsonDocument doc;
    deserializeJson(doc, resp);
    bool success = doc[0].containsKey("success");

    Serial.printf("[Hue] Lampe %d -> %s : %s\n",
                  lightId,
                  on ? "AN" : "AUS",
                  success ? "OK" : "FEHLER");
    return success;
}


//  Helligkeit & Farbe setzen
bool hueSetBrightness(const String& username, int lightId,
                      uint8_t brightness, int hueColor)
{
    String path = "/api/" + username +
                  "/lights/" + String(lightId) + "/state";

    String body;
    if (hueColor >= 0) {
        // Mit Farbe (hue-Wert: 0=Rot, 25500=Grün, 46920=Blau)
        body = "{\"bri\":" + String(brightness) +
               ",\"hue\":" + String(hueColor) +
               ",\"sat\":254}";
    } else {
        body = "{\"bri\":" + String(brightness) + "}";
    }

    String resp = hueSendRequest("PUT", path, body);

    JsonDocument doc;
    deserializeJson(doc, resp);
    bool success = doc[0].containsKey("success");

    Serial.printf("[Hue] Lampe %d Helligkeit %d: %s\n",
                  lightId, brightness, success ? "OK" : "FEHLER");
    return success;
}