# HackKey RP2350 Arduino examples (release 1.0.0)

Standalone sketches for custom development. Each sketch maps to a serial-lab feature in the full firmware.

| Resource | Path |
|----------|------|
| Full index | [`../EXAMPLES.md`](../EXAMPLES.md) |
| How to install and fork | [`../../docs/CUSTOM_DEVELOPMENT.md`](../../docs/CUSTOM_DEVELOPMENT.md) |
| Cheat sheet on device | Upload `00_Start_Here/Web_Feature_Map` |

## Folder layout

| Folder | Topics |
|--------|--------|
| `00_Start_Here` | Map and template for your own app |
| `01_Basics` | Status LED and GP9 button |
| `05_USB_HID` | SD autotype, SD Ducky Script, keep-awake, keyboard, mouse, media |
| `05_Storage` | microSD mount and lab folders |
| `06_RealLife` | Desk status light |
| `07_System` | Diagnostics, logs, factory reset |

**Count:** 26 `.ino` files. USB HID sketches use `#include <HackKeyUsb.h>` or the Pico SDK `Keyboard` / `Mouse` libraries.

This board has no Wi-Fi and no BLE.
