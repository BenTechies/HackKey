# HackKey Arduino library for RP2350

Drivers and **26 examples** for the HackKey RP2350: USB HID, one status LED, the GP9 button, and microSD.

This MCU has no Wi-Fi and no BLE.

```cpp
#include <HackKey.h>
```

Install by copying this folder to `Documents/Arduino/libraries/HackKey`. Use the RP2350 copy when you flash this board, and the ESP32 copy when you flash the ESP32-S3 board.

| Folder | Contents |
|--------|----------|
| `00_Start_Here` | Feature map and a custom-app template |
| `01_Basics` | Status LED demos and the GP9 button |
| `05_USB_HID` | SD autotype, SD script, keep-awake, keyboard, mouse, media |
| `05_Storage` | SD info and lab folders |
| `06_RealLife` | Desk status light |
| `07_System` | Diagnostics, activity log, factory reset |

Full list: [EXAMPLES.md](EXAMPLES.md).
