# Getting started

You need a data-capable USB cable, Arduino IDE 2.x, and the HackKey RP2350 board.

## Install the toolchain

1. Install [Arduino IDE 2.x](https://www.arduino.cc/en/software).
2. Open **File → Preferences** and add this Boards Manager URL:

    ```
    https://github.com/earlephilhower/arduino-pico/releases/download/global/package_rp2040_index.json
    ```

3. Open **Tools → Board → Boards Manager**, search for **pico**, and install **Raspberry Pi Pico/RP2040/RP2350** by Earle F. Philhower, III.
4. Open **Tools → Manage Libraries** and install **Adafruit NeoPixel**.

## Open the firmware

Clone [github.com/BenTechies/HackKey](https://github.com/BenTechies/HackKey), then open:

```
HackKey_RP2350/HackKey_RP2350/HackKey_RP2350.ino
```

The sketch folder name must stay `HackKey_RP2350`, matching the `.ino` file.

Copy `HackKey_RP2350/HackKey_RP2350/library/HackKey` to `Documents/Arduino/libraries/HackKey` before you compile.

## Board settings

| Setting | Value |
|---------|--------|
| Board | Raspberry Pi Pico 2 |
| USB Stack | Pico SDK |
| CPU Architecture | ARM |
| Flash Size | 4MB (no FS) |

Pico SDK USB is required for the keyboard, mouse, and media labs.

## Personalize before the first demo

Edit `HackKey_RP2350/HackKey_RP2350/config/user_config.h` if you want a different LED brightness or boot animation, then continue to [Flash the firmware](flash.md).
