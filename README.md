
# Smart IoT Light Monitoring System - Level 4

## Project Description
An IoT-based light monitoring system using ESP32, LDR sensor, MQTT and a web dashboard.

## System Architecture
LDR Sensor -> ESP32 -> WiFi -> MQTT Broker -> Web Dashboard

## Components
- ESP32
- LDR Sensor
- LED
- 220 Ohm Resistor
- Wokwi Simulator

## Features
- Real-time light monitoring
- MQTT data communication
- WiFi reconnection
- Offline reading buffer
- Web dashboard
- Separate configuration file

## Files
- firmware.ino - ESP32 firmware
- config.h - WiFi and MQTT configuration
- dashboard.html - Live monitoring dashboard
- system_diagram.svg - System architecture
- .gitignore - Protects private files

## MQTT Configuration
Broker: broker.hivemq.com
Port: 1883

Topic:
upstartintern/sanjeev814/level4/light

## Dashboard
GitHub Pages:
https://sanjeev814.github.io/Smart-IoT-Light-Monitoring-Level4/dashboard.html

## How to Run
1. Open the firmware in Wokwi.
2. Add ESP32 and LDR connections.
3. Add PubSubClient library.
4. Start the simulation.
5. Open the dashboard.
6. Observe incoming MQTT readings.

## Reliability
Readings are temporarily buffered in ESP32 RAM when the connection is unavailable.

## Security
Private credentials should not be committed to the public repository.
