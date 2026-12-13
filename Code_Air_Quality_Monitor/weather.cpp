#include "weather.h"
#include "config.h"
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <time.h>

WeatherAktuell wetterAktuell;
WeatherStunde  wetterStunden[WEATHER_HOURLY_LEN];
float wetterTagMin = 0.0f, wetterTagMax = 0.0f;

static unsigned long letzterWetterAbruf = 0;
static const unsigned long WETTER_INTERVALL = 30UL * 60UL * 1000UL; // 30 Minuten

static void fetchWetter() {
    if (WiFi.status() != WL_CONNECTED) return;

    WiFiClientSecure client;
    client.setInsecure();

    HTTPClient http;
    String url = "https://api.open-meteo.com/v1/forecast?latitude=" + String(WEATHER_LAT, 4) +
                 "&longitude=" + String(WEATHER_LON, 4) +
                 "&current=temperature_2m,weathercode,precipitation" +
                 "&hourly=temperature_2m,weathercode,precipitation" +
                 "&daily=temperature_2m_max,temperature_2m_min" +
                 "&forecast_days=2&timezone=auto";

    if (!http.begin(client, url)) return;
    int httpCode = http.GET();

    if (httpCode == 200) {
        String payload = http.getString();
        http.end();

        JsonDocument doc;
        DeserializationError err = deserializeJson(doc, payload);
        payload = String();

        if (!err) {
            wetterAktuell.temp        = doc["current"]["temperature_2m"] | 0.0f;
            wetterAktuell.weathercode = doc["current"]["weathercode"]    | 0;
            wetterAktuell.regen       = doc["current"]["precipitation"]  | 0.0f;
            wetterAktuell.gueltig     = true;

            wetterTagMax = doc["daily"]["temperature_2m_max"][0] | 0.0f;
            wetterTagMin = doc["daily"]["temperature_2m_min"][0] | 0.0f;

            String apiTime = doc["current"]["time"] | "";
            int aktuelleStunde = 0;
            if (apiTime.length() >= 13) {
                aktuelleStunde = apiTime.substring(11, 13).toInt();
            } else {
                time_t now = time(nullptr);
                struct tm* t = localtime(&now);
                if (t != nullptr) aktuelleStunde = t->tm_hour;
            }

            for (int i = 0; i < WEATHER_HOURLY_LEN; i++) {
                int idx = min(aktuelleStunde + 1 + i, 47);
                wetterStunden[i].stunde      = idx % 24;
                wetterStunden[i].temp        = doc["hourly"]["temperature_2m"][idx] | 0.0f;
                wetterStunden[i].weathercode = doc["hourly"]["weathercode"][idx]    | 0;
                wetterStunden[i].regen       = doc["hourly"]["precipitation"][idx]  | 0.0f;
            }
            Serial.printf("Wetter aktualisiert: %.1f C, Regen %.1f mm\n",
                          wetterAktuell.temp, wetterAktuell.regen);
        }
    } else {
        Serial.printf("Wetter: HTTP %d\n", httpCode);
        http.end();
    }
}

void updateWetter() {
    if (letzterWetterAbruf == 0 || millis() - letzterWetterAbruf > WETTER_INTERVALL) {
        letzterWetterAbruf = millis();
        fetchWetter();
    }
}

const char* wetterSymbolText(int code) {
    if (code == 0)                       return "Klar";
    if (code == 1 || code == 2)          return "Wolkig";
    if (code == 3)                       return "Bedeckt";
    if (code == 45 || code == 48)        return "Nebel";
    if (code >= 51 && code <= 57)        return "Nieselregen";
    if (code >= 61 && code <= 67)        return "Regen";
    if (code >= 71 && code <= 77)        return "Schnee";
    if (code >= 80 && code <= 82)        return "Schauer";
    if (code >= 85 && code <= 86)        return "Schneeschauer";
    if (code >= 95)                      return "Gewitter";
    return "?";
}

uint16_t wetterFarbeFuerCode(int code, uint16_t cGreen, uint16_t cYellow, uint16_t cRed, uint16_t cCyan) {
    if (code == 0 || code == 1 || code == 2)  return cGreen;
    if (code >= 95)                           return cRed;
    if (code == 3 || code == 45 || code == 48) return cYellow;
    return cCyan;
}