# Smart Desk Occupancy Monitor

An ESP32-C3-based IoT prototype that monitors desk occupancy and ambient lighting, tracks work-session duration, and reminds the user to take a break. The device provides local feedback through an OLED display and remote monitoring through an Arduino IoT Cloud dashboard.

## What it does

- Detects desk activity using a PIR motion sensor.
- Measures ambient light with a VEML7700 lux sensor.
- Smooths light readings with a 10-sample moving average.
- Classifies lighting as **Too dark** (below 20 lux), **Acceptable** (20-39 lux) or **Good** (40 lux and above).
- Tracks an occupancy session while motion is detected.
- Resets the session after one minute without detected motion.
- Activates a break reminder after 45 minutes of continuous occupancy.
- Displays occupancy, lux, lighting status and session duration on an SSD1306 OLED.
- Publishes status and sensor values to Arduino IoT Cloud for dashboard monitoring.

## Hardware

| Component | Role |
|---|---|
| Seeed XIAO ESP32C3 | Main microcontroller and Wi-Fi connectivity. |
| PIR motion sensor (HW-416A in the system outline) | Detects movement near the desk. |
| VEML7700 | Measures ambient light in lux over I²C. |
| 0.96-inch SSD1306 OLED | Displays live desk and lighting information. |
| SparkFun Qwiic Buzzer | Provides an audible break reminder. |

## Firmware behaviour

The firmware uses `millis()`-based elapsed-time checks for occupancy tracking and the 45-minute break reminder. A 10-sample moving-average buffer smooths the lux readings, while the buzzer provides an audible alert when a break is due.

### Pin assignments in the submitted sketch

| Signal | ESP32C3 pin |
|---|---|
| PIR sensor output | `D2` |
| I²C SDA | `D4` |
| I²C SCL | `D5` |

The OLED, VEML7700 and Qwiic buzzer share the I²C bus.

## Data flow

```mermaid
flowchart TD
    PIR[PIR motion sensor] --> ESP[Seeed XIAO ESP32C3]
    LUX[VEML7700 light sensor] -->|I2C lux readings| ESP
    ESP --> FILTER[10-sample moving average]
    FILTER --> CLASSIFY[Lighting classification]
    ESP --> TIMER[Occupancy and break timers]
    CLASSIFY --> OLED[SSD1306 OLED]
    TIMER --> OLED
    ESP --> BUZZER[Qwiic buzzer]
    ESP -->|Wi-Fi / Arduino IoT Cloud| CLOUD[Arduino IoT Cloud]
    CLOUD --> DASH[Remote dashboard and charts]
```

## Repository structure

```text
.
├── firmware/
│   └── SmartDesk/
│       ├── SmartDesk.ino
│       └── thingProperties.example.h
├── docs/
│   └── images/
└── README.md
```

## Arduino setup

Install the board support package for the Seeed XIAO ESP32C3 and the libraries used by the sketch:

- ArduinoIoTCloud
- Adafruit VEML7700
- Adafruit GFX
- Adafruit SSD1306
- SparkFun Qwiic Buzzer Arduino Library

Then:

1. Open `firmware/SmartDesk/SmartDesk.ino` in the Arduino IDE.
2. Copy `thingProperties.example.h` to `thingProperties.h` in the same folder.
3. Replace the placeholders in `thingProperties.h` with your own Arduino IoT Cloud device ID, device key and Wi-Fi details (or regenerate the file from Arduino IoT Cloud).
4. Select the Seeed XIAO ESP32C3 board and the correct serial port.
5. Check the pin assignments against your wiring before uploading.

The real `thingProperties.h` file is deliberately ignored by Git because it contains device and Wi-Fi configuration. Do not commit your device key or Wi-Fi password.

## Prototype photos

### Hardware prototype

![OLED and desk monitor prototype](docs/images/prototype-oled-status.jpg)

![Full wiring prototype](docs/images/prototype-full-wiring.jpg)

![Board and sensor wiring detail](docs/images/prototype-board-detail.jpg)

### Arduino IoT Cloud dashboard

![Arduino IoT Cloud dashboard showing light and occupancy values](docs/images/arduino-cloud-dashboard-good-light.png)

![Arduino IoT Cloud dashboard with occupancy state](docs/images/arduino-cloud-dashboard-occupied.png)

![Arduino IoT Cloud dashboard showing acceptable light status](docs/images/arduino-cloud-dashboard-acceptable-light.png)

## Technologies and concepts

C++, Arduino, Seeed XIAO ESP32C3, PIR sensing, VEML7700, I²C, SSD1306 OLED, buzzer actuation, Wi-Fi, Arduino IoT Cloud, sensor filtering, embedded timing and dashboard visualisation.
