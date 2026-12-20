# Custom development (without the full serial firmware)

You can run the full firmware (`HackKey_RP2350.ino`) or build your own sketches with the Arduino library.

## Where the examples live

```
library/HackKey/examples/
├── 00_Start_Here/     Web_Feature_Map, Template_Custom_App
├── 01_Basics/         Status LED and GP9 button
├── 05_USB_HID/        SD autotype, SD Ducky Script, keep-awake, keyboard, mouse, media
├── 05_Storage/        SD mount and lab folders
├── 06_RealLife/       Desk status light
└── 07_System/         Diagnostics, activity log, factory reset
```

**Master index:** [`library/HackKey/EXAMPLES.md`](../library/HackKey/EXAMPLES.md) — **26 sketches**.

This MCU has no Wi-Fi and no BLE. Use the ESP32-S3 package for those labs.

## Install the library

1. Copy `library/HackKey` to `Documents/Arduino/libraries/HackKey`.
2. Board: **Raspberry Pi Pico 2**, **USB Stack = Pico SDK**.
3. Library: Adafruit NeoPixel.

## USB HID helpers (`HackKeyUsb.h`)

```cpp
#include <HackKey.h>
#include <HackKeyUsb.h>
```

| Object | Role |
|--------|------|
| `UsbHid` | Keyboard, consumer (media), mouse |
| `Host` | OS-aware shortcuts |
| `Ducky` | Run Ducky Script text |
| `HackSd` | microSD on GP16–GP19 |

## SD SPI helper

```cpp
HackKeySdSpiBegin();
SD.begin(PIN_SD_CS);
```
