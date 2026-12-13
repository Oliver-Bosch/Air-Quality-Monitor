# Air-Quality-Monitor

This is a guide to build your own Air-Quality-Monitor (**AQM**). The AQM measures CO2, relative humidity, temperature and particulate matter. The current readings are displayed on a 4-inch TFT screen. The device is connected to the local network via Wi-Fi to synchronise time.

<p align="center">
  <img src="Images/AQM.png" alt="Image of the AQM" width="66.67%">
</p>

# Table of Contents

- [Parts](#parts)
- [Assembly](#assembly)
- [Installation](#installation)
- [Home Assistant](#home-assistant)
- [Settings](#settings)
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
When the display is off the AQM does not send any requests to the 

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


