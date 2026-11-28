#pragma once
#include <Arduino.h>
#include <time.h>

// ---- Einstellungen (koennen in config.h VOR dem Include ueberschrieben werden) ----
#ifndef BUS_STOP_ID
#define BUS_STOP_ID "HIER_STOP_ID_EINTRAGEN"   // per Geocode-URL ermitteln (siehe Anleitung)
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
#define BUS_SPEICHER_ROWS (BUS_MAX_ROWS + 1)   // einer mehr gespeichert, damit nach einer Abfahrt wieder BUS_MAX_ROWS sichtbar sind
#ifndef BUS_INTERVALL_S
#define BUS_INTERVALL_S 120                    // Sekunden zwischen zwei Abrufen (schont den Transitous-Server)
#endif
#ifndef BUS_KONTAKT
#define BUS_KONTAKT "KONTAKT_EINTRAGEN"        // Transitous verlangt Kontakt im User-Agent, z.B. "mailto:name@example.de"
#endif
#ifndef BUS_FETCH_N
#define BUS_FETCH_N 25                         // so viele Abfahrten laden (vor dem Richtungsfilter)
#endif
#ifndef BUS_VERSPAETUNG_SCHWELLE_MIN
#define BUS_VERSPAETUNG_SCHWELLE_MIN 1         // ab so vielen Minuten gilt ein Bus als verspaetet (rot)
#endif
#ifndef BUS_KACHEL_AKTIV
#define BUS_KACHEL_AKTIV 1                     // 1 = Bus-Kachel unten rechts, 0 = Klima-Innen-Kachel
#endif

struct BusAbfahrt {
    char   linie[8];
    char   ziel[24];        // Fahrtziel, ohne Umlaute und ohne fuehrendes "Aachen"
    time_t planZeit;        // laut Fahrplan
    time_t istZeit;         // laut Echtzeit (= planZeit, falls keine Echtzeitdaten)
    int    verspaetungMin;  // >0 = zu spaet
    bool   echtzeit;        // true, wenn Echtzeitdaten vorliegen
    bool   entfaellt;
};

extern BusAbfahrt busAbfahrten[BUS_SPEICHER_ROWS];
extern int  busAnzahl;
extern bool busGueltig;

void updateBus();   // regelmaessig aufrufen, holt selbst nur alle 60 s neue Daten