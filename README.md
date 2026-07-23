# esp32-smart-edge-node
ESP32 firmware for a smart edge processing node — I2C LCD display, EEPROM data persistence, and WiFi/HTTP telemetry (Wokwi simulation).# ESP32 Smart Edge Processing Node

An ESP32-based IoT edge node that reads live sensor data (DHT22), displays it on an I2C LCD, persists it to non-volatile EEPROM storage, and transmits it wirelessly via WiFi + HTTP POST in JSON format.

## Features

- **I2C LCD Display** — 16x2 LCD (address 0x27) showing live temperature/humidity and WiFi/write status, alternating every few seconds.
- **EEPROM Persistence** — Sensor readings are written to EEPROM and read back to verify data integrity, simulating power-cut resilience.
- **WiFi + HTTP Telemetry** — Connects to WiFi, wraps sensor data into a JSON payload, and sends it via HTTP POST to a test endpoint.

## Hardware / Simulation

- ESP32 DevKit
- DHT22 temperature/humidity sensor → GPIO 15
- 16x2 I2C LCD → SDA: GPIO 21, SCL: GPIO 22
- Simulated in [Wokwi](https://wokwi.com/projects/470258531368572929)

## Serial Monitor Evidence

### I2C Bus Scan (Address 0x27 Confirmed)


![I2C Scan](boot-log-i2c-scan.jpg)



### WiFi Connection + First EEPROM Write


![WiFi Connected](wifi-connected-eeprom-write1.jpg)



### EEPROM Writes #2 and #3


![EEPROM Writes](eeprom-writes-2-3.jpg)



### EEPROM Write #4 + Successful HTTP POST (200 OK)


![HTTP Success](eeprom-write4-http-success.jpg)



## LCD Output

### Live Temperature and Humidity


![LCD Temp/Hum](lcd-temp-humidity-display.jpg)



### WiFi Status and Write Count


![LCD WiFi Status](lcd-wifi-status-display.jpg)



## Live Simulation Link

[Open in Wokwi] (https://wokwi.com/projects/470258531368572929). 

## File Structure

- `sketch.ino` — main firmware logic
- `eeprom_handler.cpp` / `.h` — EEPROM read/write/verify functions
- `lcd_handler.cpp` / `.h` — LCD display update functions
