# Smart Climate Control System

## Project Overview
An Arduino-based climate control system using a DHT22 sensor, a DC fan, a servo motor and three LEDs.

## Components
- Arduino Uno
- DHT22 temperature and humidity sensor
- DC fan
- Servo motor
- Green LED
- Yellow LED
- Red LED
- NPN transistor and resistors

## Features
- Temperature and humidity monitoring
- Automatic fan control
- Automatic window control using a servo motor
- Visual alerts using three LEDs
- Serial monitoring

## Control Logic

### Fan and Window
- Temperature >= 28°C: fan ON, window OPEN (90°).
- Temperature <= 25°C: fan OFF, window CLOSED (0°).
- Between 25°C and 28°C: previous fan and window state is maintained.

### LED Alerts
- Temperature < 28°C: GREEN (NORMAL).
- Temperature >= 28°C and < 35°C: YELLOW (WARNING).
- Temperature >= 35°C: RED (CRITICAL).

## Pin Configuration

| Component | Arduino Pin |
|---|---|
| DHT22 | D2 |
| Fan | D8 |
| Servo | D9 |
| Green LED | D10 |
| Yellow LED | D11 |
| Red LED | D12 |

## Installation
1. Open `climat-V1.ino` using Arduino IDE.
2. Install the DHT sensor library and Servo library.
3. Select Arduino Uno.
4. Upload the program to the board.

## Author
Oumnia Elallaoui
