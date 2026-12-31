# Hardware Connections

This section documents the wiring between the ESP32, INMP441 microphone, and SH1106 OLED display.

## 1. INMP441 Microphone

The INMP441 is a digital microphone that communicates with the ESP32 through the I2S interface.

| INMP441 Pin | ESP32 Pin |
|---|---|
| VDD | 3.3V |
| GND | GND |
| SCK | GPIO 26 |
| WS | GPIO 25 |
| SD | GPIO 33 |
| L/R | GND |

## 2. SH1106 OLED Display

The OLED display communicates with the ESP32 through the I2C interface.

| OLED Pin | ESP32 Pin |
|---|---|
| VCC | 3.3V |
| GND | GND |
| SDA | GPIO 21 |
| SCL | GPIO 22 |

## 3. Communication Interfaces

- **I2S:** Used to receive digital audio data from the INMP441 microphone.
- **I2C:** Used to communicate with the SH1106 OLED display.
