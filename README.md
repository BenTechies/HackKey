# HackKey

A field desk for USB HID, one status LED, and two boards: ESP32-S3 with Wi-Fi and Bluetooth, and RP2350 as a serial lab.

[![License MIT](https://img.shields.io/badge/license-MIT-141414?style=flat-square&labelColor=d6ff3f&color=141414)](LICENSE)
[![ESP32-S3 1.0.0](https://img.shields.io/badge/ESP32--S3-1.0.0-3a35d6?style=flat-square)](HackKey_ESP32/)
[![RP2350 1.0.0](https://img.shields.io/badge/RP2350-1.0.0-e07a14?style=flat-square)](HackKey_RP2350/)
[![40 ESP32 examples](https://img.shields.io/badge/ESP32%20examples-40-0f9d8a?style=flat-square)](HackKey_ESP32/HackKey_ESP32/library/HackKey/EXAMPLES.md)
[![26 RP2350 examples](https://img.shields.io/badge/RP2350%20examples-26-e07a14?style=flat-square)](HackKey_RP2350/HackKey_RP2350/library/HackKey/EXAMPLES.md)
[![ESP32 guide](https://img.shields.io/badge/guide-ESP32-3a35d6?style=flat-square)](https://bentechies.github.io/HackKey/esp32/)
[![RP2350 guide](https://img.shields.io/badge/guide-RP2350-e07a14?style=flat-square)](https://bentechies.github.io/HackKey/rp2350/)
[![Pages home](https://img.shields.io/badge/pages-HackKey-141414?style=flat-square&labelColor=d6ff3f)](https://bentechies.github.io/HackKey/)

![HackKey signal desk](docs/assets/hero.svg)

ESP32-S3 firmware, Signal Desk, and 40 Arduino examples live in [`HackKey_ESP32/`](HackKey_ESP32/). RP2350 firmware, the serial console, and 26 Arduino examples live in [`HackKey_RP2350/`](HackKey_RP2350/).

| | ESP32-S3 | RP2350 |
|---|---|---|
| Folder | [`HackKey_ESP32/`](HackKey_ESP32/) | [`HackKey_RP2350/`](HackKey_RP2350/) |
| Status | Firmware 1.0.0 | Firmware 1.0.0 |
| Open | [Package README](HackKey_ESP32/README.md) | [Package README](HackKey_RP2350/README.md) |
| Guide | [ESP32 guide](https://bentechies.github.io/HackKey/esp32/) | [RP2350 guide](https://bentechies.github.io/HackKey/rp2350/) |
| Console | Browser at `http://192.168.4.1/` | USB serial at 115200 |
| Radios | Wi-Fi and Bluetooth | None |
| Examples | 40 | 26, without Wi-Fi or BLE |

```
HackKey/
├── README.md
├── docs/                   guide home
├── HackKey_ESP32/          ESP32-S3 firmware, console, examples, guide
│   ├── HackKey_ESP32/      sketch, drivers, library
│   ├── hackkey-web-ui/     Signal Desk source
│   └── docs/               MkDocs guide
└── HackKey_RP2350/         RP2350 firmware, serial console, examples, guide
    ├── HackKey_RP2350/     sketch, serial lab, library
    └── docs/               MkDocs guide
```

## ESP32-S3 pins

![HackKey ESP32-S3 pinout](docs/assets/pinout.svg)

| Function | GPIO |
|----------|------|
| Status LED data | 45 |
| microSD chip select | 10 |
| microSD MOSI | 11 |
| microSD clock | 12 |
| microSD MISO | 13 |
| BOOT | 0 |

USB-C carries power, upload, and USB HID. Wiring notes: [pinout](https://bentechies.github.io/HackKey/esp32/hardware/pinout/).

## RP2350 pins

| Function | GPIO |
|----------|------|
| Status LED data | 25 |
| microSD MISO | 16 |
| microSD chip select | 17 |
| microSD clock | 18 |
| microSD MOSI | 19 |
| Button | 9 |

USB carries power, upload, and USB HID. Wiring notes: [RP2350 pinout](https://bentechies.github.io/HackKey/rp2350/hardware/pinout/).

## Start the ESP32-S3 board

| Step | Action |
|------|--------|
| 1 | Install Arduino IDE 2.x and the Espressif **esp32** package. |
| 2 | Install **Adafruit NeoPixel** and **ArduinoJson**. |
| 3 | Edit [`user_config.h`](HackKey_ESP32/HackKey_ESP32/config/user_config.h). |
| 4 | Open [`HackKey_ESP32.ino`](HackKey_ESP32/HackKey_ESP32/HackKey_ESP32.ino). |
| 5 | Board **ESP32S3 Dev Module**, USB CDC On Boot **Enabled**, USB Mode **USB-OTG (TinyUSB)**, flash **4MB**, partition **Huge APP**, PSRAM **Disabled**. |
| 6 | Upload, then open Serial Monitor at **115200**. |
| 7 | Join **HackKey-Link** / **keylab2026** and open **http://192.168.4.1/**. |

Factory gate PIN is **1234**. Change the password and PIN before sharing a board. Walkthrough: [getting started](https://bentechies.github.io/HackKey/esp32/getting-started/).

## Start the RP2350 board

| Step | Action |
|------|--------|
| 1 | Install Arduino IDE 2.x and the Earle Philhower **RP2040/RP2350** package. |
| 2 | Install **Adafruit NeoPixel**. |
| 3 | Copy [`HackKey_RP2350/HackKey_RP2350/library/HackKey`](HackKey_RP2350/HackKey_RP2350/library/HackKey) to `Documents/Arduino/libraries/HackKey`. |
| 4 | Open [`HackKey_RP2350.ino`](HackKey_RP2350/HackKey_RP2350/HackKey_RP2350.ino). |
| 5 | Board **Raspberry Pi Pico 2**, USB Stack **Pico SDK**. |
| 6 | Upload, then open Serial Monitor at **115200** and type `help`. |

This MCU has no Wi-Fi and no BLE. Walkthrough: [RP2350 getting started](https://bentechies.github.io/HackKey/rp2350/getting-started/).

## Examples

Copy the library that matches the board you are flashing, then open **File → Examples → HackKey**.

| Shelf | ESP32-S3 | RP2350 |
|-------|----------|--------|
| `00_Start_Here` | Feature map and a blank template | Feature map and a blank template |
| `01_Basics` | Status LED and BOOT button | Status LED and GP9 button |
| `03_WiFi` | Access point, scan, portal, and PIN-gated labs | Not on this MCU |
| `04_BLE` | Scan and advertise | Not on this MCU |
| `05_USB_HID` | SD autotype, SD script, keep-awake, keyboard, mouse, media keys | Same HID sketches |
| `05_Storage` | SD card info and lab folders | SD card info and lab folders |
| `06_RealLife` | Desk status light | Desk status light |
| `07_System` | Diagnostics, activity log, factory reset | Diagnostics, activity log, factory reset |

Every example header names **HackKey**. Catalogs: [ESP32 examples](https://bentechies.github.io/HackKey/esp32/examples/) and [RP2350 examples](https://bentechies.github.io/HackKey/rp2350/examples/).

## On the boards

| Area | ESP32-S3 | RP2350 |
|------|----------|--------|
| Console | Signal Desk in the browser | USB serial commands |
| Wi-Fi | 2.4 GHz access point, scan, portal, and PIN-gated labs | None |
| Bluetooth | Scan and advertise | None |
| USB HID | Keyboard, mouse, and media keys | Keyboard, mouse, and media keys |
| Light | One WS2812 on GPIO 45 | One WS2812 on GP25 |
| Storage | Flash, or FAT32 microSD for exports | Flash, or FAT32 microSD for logs and HID files |

Transmit labs and HID are for networks and computers you own or have written permission to test. [ESP32 authorized use](https://bentechies.github.io/HackKey/esp32/authorized-use/) · [RP2350 authorized use](https://bentechies.github.io/HackKey/rp2350/authorized-use/).

## License

MIT. See [LICENSE](LICENSE).
