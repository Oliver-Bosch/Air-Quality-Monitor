# Air-Quality-Monitor

The Air Quality Monitor (AQM) is a small DIY project that keeps an eye on the air quality in your room. It uses an ESP32 and several sensors to measure CO₂ levels, particulate matter, temperature and humidity. All readings are displayed in real time on a 4-inch TFT screen, giving you a quick overview of your indoor environment.

Besides monitoring air quality, the device can also provide the local weather forecast and show upcoming bus departures, including delays and cancellations, right on the screen

<p align="center">
  <img src="Images/AQM.png" alt="Image of the AQM" width="66.67%">
</p>

# Table of Contents

- [Parts](#parts)
- [Assembly](#assembly)
- [Installation](#installation)
- [Settings](#settings)
- [Home Assistant](#home-assistant)
- [Bus Live Depature](#bus-live-depatures)
- [Price](#price)


# Parts

- ESP32S
- SCD41 CO₂ Sensor
- SHT40 Temperature & Humidity Sensor
- SPS30 Particulate Matter Sensor
- VEML7700 Ambient Light Sensor
- ILI9488 4 Inch TFT Display


# Assembly

To assembel the AQM you should first start with testing all the components on a bredboard which are connected as in figure 2. After checking the functinality of all components and printing the body of the case you start by soldering the components to each other as shown before. Start with screwing the TFT display in place (depending on screw length you have to use washers/springs). After that place the SPS30 in the lower corner with the connector facing the dividing wall of the case. Then you can screw in the SHT40 into its respectiv mounting holes. The SCD41 is mounted using a wedge because of the missing mounting holes. At last step mount the VEML7700 with the pins facing inside and then close the lid of the AQM.

<p align="center">
  <img src="Images/Wiring.svg" alt="Image of the wiring" width="66.67%">
</p>

# Installation

After wiring up all components you just need to download the Code and flash it to the ESP32 using the Arduino IDE or similar programms. 

# Settings

All different settings can be changed in the "config.h" file. 
In the this file you can change the scaling of the mini graphs, differenent threshold values, location for the weather forcast and Settings for the realtime bus information & MQTT settings.

# Home Assistant  

The AQM can send CO2, relative humidity, temperature, particulate matter and brightness via MQTT to Home Assistant. 
Add the IP adresse of the HA server into the config under MQTT_SERVER and add a user with its login information. 

# Bus Live Depatures

In the lower right corner you can either choose between some further calculated air indicies or the live depatures including cancelations and delays. In the config file you have to change BUS_STOP_ID to your desired stop. You can change other properties like directions can be changed in the bus.h file.
When the display is off the AQM does not send any requests to the API.

# Price

<div align="center">

| Part | Price |
|----------|--------|
| ESP32S | 3,42 € |
| SCD41  | 17,99 € |
| SHT40  | 2,79 € |
| SPS30  | 10,45 € |
| VEML7700 | 1,66 € |
| ILI9488 4" TFT Display | 13,52 € |
| **Total** | **49.68 €** |

\* All parts sourced on Aliexpress Mai 2026

<div align="left">


