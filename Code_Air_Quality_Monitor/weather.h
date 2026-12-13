#pragma once
#include <Arduino.h>

#define WEATHER_HOURLY_LEN 12

struct WeatherAktuell {
    float temp        = 0.0f;
    int   weathercode = 0;
    float regen       = 0.0f;
    bool  gueltig     = false;
};

struct WeatherStunde {
    int   stunde      = 0;
    float temp        = 0.0f;
    int   weathercode = 0;
    float regen       = 0.0f;
};

extern WeatherAktuell wetterAktuell;
extern WeatherStunde  wetterStunden[WEATHER_HOURLY_LEN];
extern float wetterTagMin, wetterTagMax;

void updateWetter();
const char* wetterSymbolText(int code);
uint16_t wetterFarbeFuerCode(int code, uint16_t cGreen, uint16_t cYellow, uint16_t cRed, uint16_t cCyan);