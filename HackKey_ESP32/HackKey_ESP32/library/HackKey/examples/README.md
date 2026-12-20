# HackKey Arduino examples (release 1.0.0)

Standalone sketches for **custom development** — each maps to a feature in the full **Key Console** firmware.

| Resource | Path |
|----------|------|
| **Full index (web → sketch)** | [`../EXAMPLES.md`](../EXAMPLES.md) |
| **How to install & fork** | [`../../docs/CUSTOM_DEVELOPMENT.md`](../../docs/CUSTOM_DEVELOPMENT.md) |
| **Cheat sheet on device** | Upload `00_Start_Here/Web_Feature_Map` |

## Folder layout

| Folder | Topics |
|--------|--------|
| `00_Start_Here` | Map + template for your own app |
| `03_WiFi` | Scan, AP, portal, monitor, karma, capture |
| `04_BLE` | Scan and advertise |
| `05_USB_HID` | Cable and dongle plug-in, arm-then-type, serial bridge, keyboard, mouse, media, Ducky Script |
| `05_Storage` | microSD mount and export folders |
| `07_System` | Diagnostics, logs, factory reset |

## Every sketch header includes

- **FEATURE** — what you are learning  
- **FULL FIRMWARE** — matching Key Console page  
- **HOW TO RUN** — board settings, Serial **115200**, steps  
- **EDIT ME** — where to change SSID, PIN, URL, etc.  
- **ETHICS** — on RF/tag/PC lab sketches  

Upload **one example at a time** (Wi-Fi and HID sketches change USB/Wi-Fi mode).

**Count:** 40 `.ino` files — full table in [`../EXAMPLES.md`](../EXAMPLES.md). USB HID sketches use `#include <HackKeyUsb.h>`.

## Full product firmware

For the web dashboard and REST API, flash [`HackKey_ESP32.ino`](../../../HackKey_ESP32.ino) instead of these examples.
