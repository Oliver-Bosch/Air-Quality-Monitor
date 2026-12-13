#include "config.h"
#include "bus.h"
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

BusAbfahrt busAbfahrten[BUS_SPEICHER_ROWS];
int  busAnzahl  = 0;
bool busGueltig = false;

static unsigned long letzterBusAbruf  = 0;
static unsigned long letzterBusErfolg = 0;
static const unsigned long BUS_INTERVALL        = (unsigned long)BUS_INTERVALL_S * 1000UL;
static const unsigned long BUS_INTERVALL_FEHLER = 60UL * 1000UL;
static const unsigned long BUS_DATEN_MAX_ALTER  = 10UL * 60UL * 1000UL;
static bool letzterAbrufOk = false;
static bool busAktiv       = true;

// ISO-8601 "2026-11-27T14:05:00Z" (UTC) -> time_t
static time_t parseIsoUtc(const char* s) {
    if (!s) return 0;
    int Y, M, D, h, m, sec = 0;
    if (sscanf(s, "%d-%d-%dT%d:%d:%d", &Y, &M, &D, &h, &m, &sec) < 5) return 0;
    Y -= (M <= 2);
    long     era = (Y >= 0 ? Y : Y - 399) / 400;
    unsigned yoe = (unsigned)(Y - era * 400);
    unsigned doy = (153 * (M + (M > 2 ? -3 : 9)) + 2) / 5 + D - 1;
    unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    long days = era * 146097L + (long)doe - 719468L;
    return (time_t)(days * 86400L + h * 3600L + m * 60L + sec);
}

static String urlEncode(const String& s) {
    String out;
    const char* hex = "0123456789ABCDEF";
    for (size_t i = 0; i < s.length(); i++) {
        unsigned char c = (unsigned char)s[i];
        if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') {
            out += (char)c;
        } else {
            out += '%';
            out += hex[(c >> 4) & 0xF];
            out += hex[c & 0xF];
        }
    }
    return out;
}

// Umlaute ersetzen (TFT-Fonts haben nur ASCII) und "Aachen " vorne entfernen
static String zielAufbereiten(const String& s) {
    String o;
    o.reserve(s.length() + 4);
    for (size_t i = 0; i < s.length(); i++) {
        unsigned char ch = (unsigned char)s[i];
        if (ch < 0x80) {
            o += (char)ch;
            continue;
        }
        if (ch == 0xC3 && i + 1 < s.length()) {
            unsigned char d = (unsigned char)s[++i];
            switch (d) {
                case 0xA4: o += "ae"; break;
                case 0xB6: o += "oe"; break;
                case 0xBC: o += "ue"; break;
                case 0x84: o += "Ae"; break;
                case 0x96: o += "Oe"; break;
                case 0x9C: o += "Ue"; break;
                case 0x9F: o += "ss"; break;
                default:   o += '?';  break;
            }
        } else {
            while (i + 1 < s.length() && (((unsigned char)s[i + 1]) & 0xC0) == 0x80) i++;
            o += '?';
        }
    }
    if (o.startsWith("Aachen, ")) o.remove(0, 8);
    else if (o.startsWith("Aachen ")) o.remove(0, 7);
    return o;
}

static bool enthaelt(String text, String teil) {
    if (teil.length() == 0) return true;
    text.toLowerCase();
    teil.toLowerCase();
    return text.indexOf(teil) >= 0;
}

static bool fetchBus() {
    if (WiFi.status() != WL_CONNECTED) return false;

    if (String(BUS_STOP_ID).startsWith("HIER")) {
        Serial.println("Bus: BUS_STOP_ID ist noch nicht in config.h eingetragen!");
        return false;
    }

    String url = "https://api.transitous.org/api/v5/stoptimes?stopId=" + urlEncode(BUS_STOP_ID) +
                 "&n=" + String(BUS_FETCH_N) + "&arriveBy=false";

    Serial.println("Bus: GET " + url);

    WiFiClientSecure client;
    client.setInsecure();

    HTTPClient http;
    http.setTimeout(8000);
    http.useHTTP10(true);
    http.setUserAgent(String("Luftmonitor-ESP32/1.0 (") + BUS_KONTAKT + ")");

    if (!http.begin(client, url)) {
        Serial.println("Bus: http.begin fehlgeschlagen");
        return false;
    }

    int code = http.GET();
    if (code != 200) {
        Serial.printf("Bus: HTTP %d (%s)\n", code, HTTPClient::errorToString(code).c_str());
        http.end();
        return false;
    }

    int len = http.getSize();
    if (len > 80000) {
        Serial.printf("Bus: Antwort zu gross (%d Bytes), BUS_FETCH_N verkleinern\n", len);
        http.end();
        return false;
    }

    String payload = http.getString();
    http.end();

    if (payload.isEmpty()) {
        Serial.println("Bus: Leere Antwort empfangen");
        return false;
    }

    Serial.printf("Bus: %u Bytes empfangen, freier Heap %u\n",
                  (unsigned)payload.length(), (unsigned)ESP.getFreeHeap());

    JsonDocument filter;
    filter["stopTimes"][0]["headsign"]                    = true;
    filter["stopTimes"][0]["tripTo"]["name"]              = true;
    filter["stopTimes"][0]["routeShortName"]              = true;
    filter["stopTimes"][0]["displayName"]                 = true;
    filter["stopTimes"][0]["realTime"]                    = true;
    filter["stopTimes"][0]["cancelled"]                   = true;
    filter["stopTimes"][0]["tripCancelled"]               = true;
    filter["stopTimes"][0]["place"]["departure"]          = true;
    filter["stopTimes"][0]["place"]["scheduledDeparture"] = true;
    filter["stopTimes"][0]["place"]["scheduledTrack"]     = true;
    filter["stopTimes"][0]["place"]["track"]              = true;
    filter["stopTimes"][0]["scheduledTrack"]              = true;

    JsonDocument doc;
    DeserializationError err = deserializeJson(doc, payload, DeserializationOption::Filter(filter));
    payload = String(); // Rohdaten direkt aus dem Heap freigeben

    if (err) {
        Serial.printf("Bus: JSON-Fehler: %s\n", err.c_str());
        return false;
    }

    time_t jetzt  = time(nullptr);
    bool   zeitOk = jetzt > 1000000000;
    int    n      = 0;

    for (JsonObject st : doc["stopTimes"].as<JsonArray>()) {
        if (n >= BUS_SPEICHER_ROWS) break;

        String ziel = st["headsign"] | "";
        if (ziel.length() == 0) ziel = st["tripTo"]["name"] | "";
        String linie = st["routeShortName"] | "";
        if (linie.length() == 0) linie = st["displayName"] | "?";

        if (strlen(BUS_STEIG_FILTER)) {
            String steig = st["place"]["scheduledTrack"] | "";
            if (steig.length() == 0) steig = st["scheduledTrack"] | "";
            if (steig.length() == 0) steig = st["place"]["track"] | "";
            if (steig != BUS_STEIG_FILTER) continue;
        }

        if (!enthaelt(ziel, BUS_RICHTUNG_FILTER)) continue;
        if (strlen(BUS_LINIEN_FILTER) && linie != BUS_LINIEN_FILTER) continue;

        time_t ist  = parseIsoUtc(st["place"]["departure"] | "");
        time_t plan = parseIsoUtc(st["place"]["scheduledDeparture"] | "");
        if (!ist)  ist  = plan;
        if (!plan) plan = ist;
        if (!ist) continue;
        if (zeitOk && ist < jetzt - 60) continue;

        BusAbfahrt& b = busAbfahrten[n++];
        strncpy(b.linie, linie.c_str(), sizeof(b.linie) - 1);
        b.linie[sizeof(b.linie) - 1] = 0;

        String zielKurz = zielAufbereiten(ziel);
        strncpy(b.ziel, zielKurz.c_str(), sizeof(b.ziel) - 1);
        b.ziel[sizeof(b.ziel) - 1] = 0;

        b.planZeit       = plan;
        b.istZeit        = ist;
        b.echtzeit       = (st["realTime"] | false) || (ist != plan);
        b.entfaellt      = (st["cancelled"] | false) || (st["tripCancelled"] | false);
        b.verspaetungMin = b.echtzeit ? (int)lround((ist - plan) / 60.0) : 0;

        Serial.printf("Bus: Linie %s (%s) realTime=%d delay=%d min\n",
                      b.linie, b.ziel, (int)b.echtzeit, b.verspaetungMin);
    }

    busAnzahl = n;
    Serial.printf("Bus: %d Abfahrten uebernommen\n", n);
    return true;
}

void busAktivSetzen(bool aktiv) {
    if (aktiv && !busAktiv) {
        letzterBusAbruf = 0; // beim Einschalten sofort neu laden
        letzterAbrufOk  = true;
    }
    busAktiv = aktiv;
}

void updateBus() {
    if (!busAktiv) return;

    unsigned long jetzt     = millis();
    unsigned long intervall = letzterAbrufOk ? BUS_INTERVALL : BUS_INTERVALL_FEHLER;

    if (letzterBusAbruf != 0 && jetzt - letzterBusAbruf < intervall) {
        if (busGueltig && jetzt - letzterBusErfolg > BUS_DATEN_MAX_ALTER) {
            busGueltig = false;
        }
        return;
    }

    letzterBusAbruf = jetzt;
    letzterAbrufOk  = fetchBus();

    if (letzterAbrufOk) {
        busGueltig       = true;
        letzterBusErfolg = jetzt;
    } else if (busGueltig && jetzt - letzterBusErfolg > BUS_DATEN_MAX_ALTER) {
        busGueltig = false;
    }
}