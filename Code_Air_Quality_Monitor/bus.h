#pragma once
#include <Arduino.h>
#include <time.h>

// ---- Einstellungen (koennen in config.h VOR dem Include ueberschrieben werden) ----
#ifndef BUS_STOP_ID
#define BUS_STOP_ID "de-AVV-Aachen_de:05334:1089:1:1"
#endif
#ifndef BUS_HALTESTELLE_NAME
#define BUS_HALTESTELLE_NAME "Jupp-Mueller-Str."
#endif
#ifndef BUS_RICHTUNG_FILTER
#define BUS_RICHTUNG_FILTER ""                 // Teil des Fahrtziels, z.B. "Bushof"; "" = alle Richtungen
#endif
#ifndef BUS_STEIG_FILTER
#define BUS_STEIG_FILTER "H.1"                 // nur Abfahrten von diesem Steig/Gleis (scheduledTrack); "" = alle
#endif
#ifndef BUS_LINIEN_FILTER
#define BUS_LINIEN_FILTER ""                   // z.B. "35"; "" = alle Linien
#endif
#ifndef BUS_MAX_ROWS
#define BUS_MAX_ROWS 4                         // wie viele Busse angezeigt werden
#endif
#define BUS_SPEICHER_ROWS (BUS_MAX_ROWS + 1)   // 1 Pufferzeile fuer nahtloses Nachruecken
#ifndef BUS_INTERVALL_S
#define BUS_INTERVALL_S 90                     // Sekunden zwischen zwei Abrufen
#endif
#ifndef BUS_KONTAKT
#define BUS_KONTAKT "boscholiver249@gmail.com" // Kontakt im User-Agent fuer Transitous
#endif
#ifndef BUS_FETCH_N
#define BUS_FETCH_N 20                         // Anzahl geladener Abfahrten vor Filterung
#endif
#ifndef BUS_VERSPAETUNG_SCHWELLE_MIN
#define BUS_VERSPAETUNG_SCHWELLE_MIN 1         // ab so vielen Minuten gilt ein Bus als verspaetet (rot)
#endif
#ifndef BUS_KACHEL_AKTIV
#define BUS_KACHEL_AKTIV 1                     // 1 = Bus-Kachel unten rechts, 0 = Klima-Innen-Kachel
#endif

struct BusAbfahrt {
    char   linie[8];
    char   ziel[24];        // Fahrtziel ohne Umlaute und ohne fuehrendes "Aachen"
    time_t planZeit;        // laut Fahrplan
    time_t istZeit;         // laut Echtzeit (= planZeit, falls keine Echtzeitdaten)
    int    verspaetungMin;  // >0 = zu spaet
    bool   echtzeit;        // true, wenn Echtzeitdaten vorliegen
    bool   entfaellt;
};

extern BusAbfahrt busAbfahrten[BUS_SPEICHER_ROWS];
extern int  busAnzahl;
extern bool busGueltig;

void updateBus();                  // holt intern alle BUS_INTERVALL_S Sekunden neue Daten
void busAktivSetzen(bool aktiv);   // false = Display aus -> keine Abrufe; true = Display an -> sofort neu laden