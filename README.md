# Offline Voice-Controlled Smart Home

A fully offline voice assistant built on AI Thinker VC-02 + ESP32. Voice commands are recognized entirely on-chip — no internet, no cloud, no API calls. Commands are sent via UART to ESP32 which controls lights, fan, curtains, and reads temperature/humidity.

> **Note on pin selection:** This project was built on a custom ESP32 board used at RoboKidz Eduventures. The pin assignments reflect the available GPIO breakout on that board. If you are using a standard ESP32 DevKit, you may need to remap pins based on your board layout. All pins are defined at the top of `smart_home_vc02.ino` for easy remapping.

## Circuit Diagram

![Circuit Diagram](circuit%20diagram/circuit_diagram1.png)

## How It Works

1. VC-02 module listens for voice commands continuously on-device
2. On recognition, VC-02 sends a single command byte over UART to ESP32
3. ESP32 reads the byte and triggers the corresponding action
4. OLED display shows status feedback for every command

No Wi-Fi, no cloud dependency — works completely offline.

## Voice Commands

| Command | Action | UART Byte |
|---|---|---|
| "Turn on lights" | NeoPixel LED ON (white) | 0x1E |
| "Turn off lights" | NeoPixel LED OFF | 0x2D |
| "Turn on fan" | Fan relay ON | 0x3B |
| "Turn off fan" | Fan relay OFF | 0x4C |
| "Open curtains" | Servo → 90° | 0x5A |
| "Close curtains" | Servo → 0° | 0x6F |
| "Show temperature" | DHT11 temp on OLED | 0x7C |
| "Show humidity" | DHT11 humidity on OLED | 0xF0 |
| "Welcome master" | Welcome message on OLED | 0xA5 |
| "Take care" | Goodbye message on OLED | 0xD3 |

## Hardware

| Component | Details |
|---|---|
| Voice Module | AI Thinker VC-02 |
| Microcontroller | ESP32 (custom board) |
| Display | SH1106 OLED 128x64 (I2C) |
| Light | NeoPixel WS2812B |
| Fan control | Single channel relay module |
| Curtain control | Servo motor |
| Temp/Humidity | DHT11 sensor |

## Wiring

| Signal | ESP32 Pin | Notes |
|---|---|---|
| VC-02 TX to ESP32 RX | GPIO 32 | HardwareSerial UART2 RX |
| VC-02 RX to ESP32 TX | GPIO 26 | HardwareSerial UART2 TX |
| NeoPixel DIN | GPIO 23 | |
| Servo signal | GPIO 4 | |
| DHT11 data | GPIO 25 | |
| Relay IN | GPIO 12 | |
| OLED SDA | GPIO 21 | I2C default SDA |
| OLED SCL | GPIO 22 | I2C default SCL |

**Power:**
- VC-02 VCC → ESP32 5V, VC-02 GND → ESP32 GND
- NeoPixel 5V → ESP32 5V, GND → ESP32 GND
- Servo 5V → ESP32 5V, GND → ESP32 GND
- DHT11 VCC → ESP32 3.3V, GND → ESP32 GND
- Relay VCC → ESP32 5V, GND → ESP32 GND
- OLED VCC → ESP32 3.3V, GND → ESP32 GND

## VC-02 SDK Setup

The VC-02 requires custom firmware generated from Espressif's voice SDK tool:

1. Go to http://voice.ai-thinker.com/
2. Create a new project, define your voice commands and map each to a UART output byte
3. Generate and download the SDK binary (.bin files)
4. Download the HummingBird flashing tool from the AI Thinker GitHub
5. Flash the generated .bin to the VC-02 using HummingBird tool
6. Flash smart_home_vc02.ino to ESP32 via Arduino IDE

The .bin files for this project are included in this repo for reference.

## Libraries Required

Install via Arduino Library Manager:

- Adafruit NeoPixel
- Adafruit GFX Library
- Adafruit SH110X
- ESP32Servo
- DHT sensor library

## Debugging Notes

- VC-02 UART baud rate is 9600, do not change this
- UART2 is used on ESP32 via HardwareSerial with GPIO32 as RX and GPIO26 as TX. These are non-default pins configured in code via `VC02Serial.begin(9600, SERIAL_8N1, 32, 26)`. On a standard DevKit you can remap to any available GPIO
- TX and RX must be crossed: VC-02 TX connects to ESP32 RX (GPIO 32), VC-02 RX connects to ESP32 TX (GPIO 26)
- Power VC-02 from ESP32 5V pin, 3.3V is insufficient
- If commands are not recognized, retrain the wake word in the SDK tool with a clearer voice sample
- Serial monitor at 115200 prints received hex bytes, useful for verifying VC-02 output

## What I Learned Building This

- VC-02 sends single-byte command codes over UART, mapping these correctly requires careful SDK configuration and testing each command individually
- DHT11 readings can return NaN on first read after power-on, added isnan() checks to handle gracefully
- OLED feedback for every voice command significantly improves usability in noisy environments where audio confirmation is not reliable

---

Author: Dinesh Kunjeda
GitHub: github.com/iamdk-16
License: MIT
