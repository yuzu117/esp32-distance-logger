# ESP32 IoT Distance Logger

An IoT data logging system using ESP32 and VL53L0X Time-of-Flight distance sensor, with real-time cloud visualization via Ambient.

![Platform](https://img.shields.io/badge/platform-ESP32-blue)
![Language](https://img.shields.io/badge/language-C%2FC%2B%2B-brightgreen)
![Protocol](https://img.shields.io/badge/protocol-I2C%20%7C%20Wi--Fi-orange)
![Cloud](https://img.shields.io/badge/cloud-Ambient-lightgrey)

---

## Overview

This project demonstrates an end-to-end IoT pipeline:

1. **Sensor acquisition** — VL53L0X ToF sensor measures distance via I2C
2. **Edge processing** — ESP32 filters invalid readings and formats data
3. **Cloud upload** — Data sent to Ambient cloud every 10 seconds over Wi-Fi
4. **Visualization** — Real-time graph displayed on Ambient dashboard

---

## Hardware

| Component | Description |
|---|---|
| ESP32 DevKitC (30-pin) | Main microcontroller (240MHz, Wi-Fi/BT) |
| VL53L0X (GY-UL53L0X) | ToF laser distance sensor, range 30–2000mm |
| Jumper wires | For I2C connection |

---

## Wiring

```
VL53L0X    ESP32
-------    -----
VIN     →  3.3V
GND     →  GND
SCL     →  GPIO22
SDA     →  GPIO21
```

---

## Software

- **Arduino IDE** with ESP32 board support (Espressif 3.x)
- **Libraries:**
  - `Pololu VL53L0X` — sensor driver
  - `Ambient ESP32 ESP8266` — cloud data upload

---

## Setup

### 1. Clone this repository

```bash
git clone https://github.com/YOUR_USERNAME/esp32-distance-logger.git
```

### 2. Install Arduino libraries

Open Arduino IDE → Library Manager and install:
- `VL53L0X` by Pololu
- `Ambient ESP32 ESP8266`

### 3. Configure credentials

Edit the top of `esp32_distance_logger.ino`:

```cpp
const char* WIFI_SSID     = "YOUR_SSID";
const char* WIFI_PASSWORD = "YOUR_PASSWORD";
const int   CHANNEL_ID    = YOUR_CHANNEL_ID;
const char* WRITE_KEY     = "YOUR_WRITE_KEY";
```

### 4. Flash to ESP32

Select **Tools → Board → ESP32 Dev Module**, then upload.

---

## Output

Serial monitor output example:

```
[OK] VL53L0X initialized.
Connecting to WiFi....... Connected!
IP Address: 192.168.1.xx
[OK] Ambient initialized.
[DATA] Distance: 342 mm
[AMBIENT] Send OK
[DATA] Distance: 891 mm
[AMBIENT] Send OK
```

---

## Cloud Dashboard

Data is visualized in real-time on [Ambient](https://ambidata.io).

---

## Skills Demonstrated

- Embedded firmware development in **C/C++**
- **I2C sensor interface** (VL53L0X ToF distance sensor)
- **Wi-Fi connectivity** and cloud data upload
- **ESP32** peripheral configuration and GPIO management
- IoT end-to-end system design

---

## Applications

This architecture can be extended to:
- Door open/close detection
- People counting systems
- Inventory level monitoring
- Proximity-based automation

---

## License

MIT License
