# HackKey

A field desk for Wi-Fi, Bluetooth, USB HID, and one status LED.

[![License MIT](https://img.shields.io/badge/license-MIT-141414?style=flat-square&labelColor=d6ff3f&color=141414)](LICENSE)
[![ESP32-S3 1.0.0](https://img.shields.io/badge/ESP32--S3-1.0.0-3a35d6?style=flat-square)](HackKey_ESP32/)
[![RP2350 reserved](https://img.shields.io/badge/RP2350-folder%20reserved-e07a14?style=flat-square)](HackKey_RP2350/)
[![49 examples](https://img.shields.io/badge/examples-49-0f9d8a?style=flat-square)](HackKey_ESP32/HackKey_ESP32/library/HackKey/EXAMPLES.md)
[![ESP32 guide](https://img.shields.io/badge/guide-ESP32-3a35d6?style=flat-square)](https://bentechies.github.io/HackKey/esp32/)
[![Pages home](https://img.shields.io/badge/pages-HackKey-141414?style=flat-square&labelColor=d6ff3f)](https://bentechies.github.io/HackKey/)

![HackKey signal desk](docs/assets/hero.svg)

ESP32-S3 firmware, Signal Desk, and the 49 Arduino examples live only in [`HackKey_ESP32/`](HackKey_ESP32/). The serial board package will be added in [`HackKey_RP2350/`](HackKey_RP2350/).

| | ESP32-S3 | RP2350 |
|---|---|---|
| Folder | [`HackKey_ESP32/`](HackKey_ESP32/) | [`HackKey_RP2350/`](HackKey_RP2350/) |
| Status | Firmware 1.0.0 | Folder reserved |
| Open | [Package README](HackKey_ESP32/README.md) | [Package README](HackKey_RP2350/README.md) |
| Guide | [ESP32 guide](https://bentechies.github.io/HackKey/esp32/) | Added with the firmware |
| Console | Browser at `http://192.168.4.1/` | USB serial, when published |
| Radios | Wi-Fi and Bluetooth | Not published yet |

```
HackKey/
├── README.md
├── docs/                   guide home
├── HackKey_ESP32/          ESP32-S3 firmware, console, examples, guide
│   ├── HackKey_ESP32/      sketch, drivers, library
│   ├── hackkey-web-ui/     Signal Desk source
│   └── docs/               MkDocs guide
└── HackKey_RP2350/         reserved for the RP2350 package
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

## Examples

Copy [`HackKey_ESP32/HackKey_ESP32/library/HackKey`](HackKey_ESP32/HackKey_ESP32/library/HackKey) to `Documents/Arduino/libraries/HackKey`, then open **File → Examples → HackKey**.

| Shelf | Sketches |
|-------|----------|
| `00_Start_Here` | Feature map and a blank template |
| `01_Basics` | Status LED and BOOT button |
| `03_WiFi` | Access point, scan, portal, and PIN-gated labs |
| `04_BLE` | Scan, advertise, GATT contact card |
| `05_USB_HID` | Keyboard, mouse, media keys, Ducky Script |
| `05_Storage` | SD card info and lab folders |
| `06_RealLife` | Desk light, guest page, meeting notes |
| `07_System` | Diagnostics, activity log, factory reset |

Every example header names **HackKey**. Catalog: [examples guide](https://bentechies.github.io/HackKey/esp32/examples/).

## On the ESP32-S3 board

| Area | What you get |
|------|----------------|
| Signal Desk | Browser console for status, Wi-Fi, Bluetooth, HID, files, and settings |
| Wi-Fi | 2.4 GHz access point, scan, portal, and PIN-gated labs |
| Bluetooth | Scan and advertise |
| USB HID | Keyboard, mouse, and media keys |
| Light | One WS2812 on GPIO 45 |
| Storage | Flash, or FAT32 microSD for exports |

Transmit labs and HID are for networks and computers you own or have written permission to test. [Authorized use](https://bentechies.github.io/HackKey/esp32/authorized-use/).

## License

MIT. See [LICENSE](LICENSE).
