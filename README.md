# HackKey ESP32

Firmware, pinout, Signal Desk console, and 49 Arduino examples for the **HackKey ESP32-S3**.

[Guide](https://bentechies.github.io/HackKey/) · [Pinout](docs/hardware/pinout.md) · [Examples](docs/examples.md) · [Authorized use](docs/authorized-use.md)

![HackKey pinout](docs/assets/pinout.svg)

## What you get

| Piece | Detail |
|-------|--------|
| Firmware | `HackKey_ESP32/HackKey_ESP32.ino`, version **1.0.0** |
| Console | Signal Desk at `http://192.168.4.1/` |
| Radio | Wi-Fi 2.4 GHz and Bluetooth LE |
| USB | Serial upload and USB HID |
| Light | One WS2812 on GPIO 45 |
| Storage | Internal flash, plus optional FAT32 microSD |

## Pinout

| Function | GPIO |
|----------|------|
| Status LED data | 45 |
| microSD CS | 10 |
| microSD MOSI | 11 |
| microSD clock | 12 |
| microSD MISO | 13 |
| BOOT | 0 |

USB-C supplies power, flashing, and HID. Wiring notes are in the [pinout guide](docs/hardware/pinout.md).

## Quick start

1. Install Arduino IDE 2.x and the Espressif **esp32** board package.
2. Install **Adafruit NeoPixel** and **ArduinoJson**.
3. Edit `HackKey_ESP32/config/user_config.h` and change the access-point password and gate PIN.
4. Open `HackKey_ESP32/HackKey_ESP32.ino`.
5. Tools: **ESP32S3 Dev Module**, **USB CDC On Boot = Enabled**, **USB Mode = USB-OTG (TinyUSB)**, **Flash Size = 4MB**, **Partition Scheme = Huge APP**, **PSRAM = Disabled**.
6. Upload, then open Serial Monitor at **115200**.
7. Join **`HackKey-Link`** / **`keylab2026`** and open **http://192.168.4.1/**.
8. The factory gate PIN is **`1234`**. Change it before you share the board.

The console is embedded in firmware. After editing `HackKey_ESP32/data/www`, run `HackKey_ESP32/scripts/generate-embedded-ui.ps1` and upload again.

## Examples

Copy `HackKey_ESP32/library/HackKey` into `Documents/Arduino/libraries/HackKey`, then open **File → Examples → HackKey**.

| Folder | Sketches |
|--------|----------|
| `00_Start_Here` | Feature map and custom template |
| `01_Basics` | Status LED, BOOT button, Wi-Fi LED |
| `03_WiFi` | Access point, scan, portal, and PIN-gated labs |
| `04_BLE` | Scan, advertise, GATT contact card |
| `05_USB_HID` | Keyboard, mouse, media keys, Ducky Script |
| `05_Storage` | SD card info and lab folders |
| `06_RealLife` | Desk light, guest page, meeting notes |
| `07_System` | Diagnostics, activity log, factory reset |

The full list is in the [examples guide](docs/examples.md).

## Guide

Read the guide online at [bentechies.github.io/HackKey](https://bentechies.github.io/HackKey/), or locally:

```powershell
pip install mkdocs-material
mkdocs serve
```

## Authorized use

Use transmit labs and USB HID only on networks and computers you own or have written permission to test. See [docs/authorized-use.md](docs/authorized-use.md).

## License

MIT. See [LICENSE](LICENSE).
