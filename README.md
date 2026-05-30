# RFM95 LoRa — ESP32-C3 SuperMini

A point-to-point LoRa link built from two ESP32-C3 SuperMini boards, each
driving an RFM95 radio module. The **transmitter** repeatedly sends a toggling
value; the **receiver** drives its onboard LED to match and prints the value
with the packet RSSI.

This is a monorepo containing two independent [PlatformIO](https://platformio.org/)
projects:

```
.
├── transmitter/   # sends a 0/1 value every 200 ms
└── receiver/      # drives the onboard LED and logs RSSI
```

Each folder is a self-contained PlatformIO project and can be built and
flashed on its own.

## Hardware

- 2× ESP32-C3 SuperMini
- 2× RFM95 LoRa module (915 MHz)

### Wiring (identical on both boards)

| RFM95 pin | ESP32-C3 GPIO |
|-----------|---------------|
| VCC       | 3.3V          |
| GND       | GND           |
| SCK       | 2             |
| MOSI      | 3             |
| MISO      | 4             |
| NSS       | 5             |
| RST       | 6             |
| DIO0      | 7             |

On the **receiver**, the onboard LED (GPIO 8, active LOW) indicates the last
received value.

## LoRa parameters

Both ends must match for the link to work:

| Setting          | Value     |
|------------------|-----------|
| Frequency        | 915 MHz   |
| Sync word        | 0xA5      |
| Spreading factor | 7         |
| Signal bandwidth | 125 kHz   |
| Coding rate      | 4/5       |
| TX power         | 17 dBm    |

## Build & flash

From either project directory (`transmitter/` or `receiver/`):

```sh
# Build
pio run

# Build, upload, and open the serial monitor
pio run -t upload -t monitor
```

The serial monitor runs at 115200 baud.
# RFM95-Lora-module-ESP32C3-Supermini
