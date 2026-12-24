# Neo Desk Bot (ESP32-S3 N16R8 + GC9A01 + MPU6050)

A port of [Neo - all-in-one desk bot](https://github.com/gokulraj381/Neo---all-in-one-bot) adapted for a separate **ESP32-S3 N16R8** (16 MB QIO Flash, 8 MB OPI PSRAM), a **1.28-inch 240×240 GC9A01 circular SPI TFT display** (7-pin, no `BLK`), and an **MPU6050** I2C motion sensor.

## PCB

![Finished board](PCB/images/pcb-3d.png)

66 x 56 mm, 2 layers. ESP32-S3-WROOM-1 (N16R8) with USB-C, plus connectors for the round GC9A01 screen, the MPU6050 module and a top button.

**Layer by layer** ([video](PCB/images/layer-by-layer.mp4))

![Layer by layer, from outline to finished board](PCB/images/layer-by-layer.gif)

| Top | Bottom |
|---|---|
| ![Top](PCB/images/pcb-top.png) | ![Bottom](PCB/images/pcb-bottom.png) |

[Build guide](PCB/README.md) · [Schematic](PCB/neo-desk-bot-schematic.pdf) · [Gerbers](PCB/fab/neo-desk-bot-gerbers.zip) · [Parts list](PCB/fab/neo-desk-bot-bom.csv) · [printable robot body](PCB/enclosure)

These are computer renders. The board has not been built yet.

## Features
- **Eyes (Home):** Blinking orange eyes that track board tilt and adapt to flat or upright placement (returns after 10 s idle).
- **MAZE:** 4-level circular tilt labyrinth with glowing ball, spark bursts, and best times saved in NVS flash.
- **STEPS:** Background accelerometer step counter with 10,000-step goal ring, cadence ring, animated runner, `km`, and `kcal` (persisted to flash).
- **TIMER:** Flip-to-start/pause/resume kitchen timer (`1, 3, 5, 10, 15, 30 min`) with auto-rotating screen.
- **SCALE:** Slide-to-measure `cm` ruler using accelerometer double-integration.
- **Remote Control:** Wi-Fi AP (`MenuBot` / `12345678` at `http://192.168.4.1`) and BLE UART (`MenuBot`).

## Wiring

### 1.28" Circular TFT (`GC9A01`, 7-pin SPI) → ESP32-S3 N16R8
| Display Pin | ESP32-S3 Pin | Notes |
|---|---|---|
| `VCC` | `3V3` | 3.3V power |
| `GND` | `GND` | Common ground |
| `SCL` | `GPIO 12` | FSPI SCLK |
| `SDA` | `GPIO 11` | FSPI MOSI |
| `CS` | `GPIO 10` | FSPI CS |
| `DC` | `GPIO 9` | Data / Command |
| `RST` | `GPIO 14` | Display reset |

### MPU6050 (I2C) → ESP32-S3 N16R8
| MPU6050 Pin | ESP32-S3 Pin | Notes |
|---|---|---|
| `VCC` | `3V3` or `5Vin` | Use `5Vin` if GY-521 regulator drops out on `3V3` |
| `GND` | `GND` | Common ground |
| `SDA` | `GPIO 6` | I2C SDA |
| `SCL` | `GPIO 7` | I2C SCL |

> **Note:** `GPIO 26–37` (used by 8 MB OPI PSRAM on N16R8) are left untouched.

## Controls
- **Short press `BOOT` (`GPIO 0`):** Open Menu / cycle tiles / perform app action
- **Hold `BOOT` (1 s):** Open highlighted app / return to Menu

## Build & Flash
```bash
pio run -e neo -t upload
pio device monitor -b 115200
```
