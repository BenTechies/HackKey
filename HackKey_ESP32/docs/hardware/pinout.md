# Pinout

Authoritative firmware map: `HackKey_ESP32/HackKey_ESP32/config/board_config.h` and `HackKey_ESP32/HackKey_ESP32/library/HackKey/src/HackKey_Pins.h`.

Board: **HackKey ESP32-S3** · MCU **ESP32-S3FH4R2** · **4 MB** flash.

![HackKey pinout](../assets/pinout.svg)

## Connected pins

| Function | GPIO | Notes |
|----------|------|--------|
| Status LED data | **45** | One WS2812. Color order is GRB (`RGB_USE_GRB` is 1). |
| microSD chip select | **10** | SPI |
| microSD MOSI | **11** | SPI, card data in |
| microSD clock | **12** | SPI |
| microSD MISO | **13** | SPI, card data out |
| BOOT | **0** | Short press, long press, and double tap |
| RESET | — | Hardware reset. Not a firmware GPIO. |
| USB-C | — | Power, serial upload, and USB HID |

## microSD wiring

Format the card as **FAT32**.

| Card pin | ESP32-S3 |
|----------|----------|
| CS | GPIO 10 |
| MOSI / DI | GPIO 11 |
| CLK | GPIO 12 |
| MISO / DO | GPIO 13 |
| VCC | 3.3 V |
| GND | GND |

The card is optional. Without it the board runs in Flash Mode.

## Status LED

The only light is the WS2812 on GPIO 45. Firmware waits about 3 seconds after Wi-Fi starts before it drives that pin, because GPIO 45 is an ESP32-S3 strapping pin.

If red and green look swapped, set `RGB_USE_GRB` to `0` in `board_config.h` and upload again.

## Power and radio

- Use a USB-C cable that carries data.
- Prefer a powered USB port for Wi-Fi labs.
- The radio is **2.4 GHz only**.

## Library pin names

```cpp
PIN_STATUS_LED   // 45
STATUS_LED_COUNT // 1
PIN_SD_CS        // 10
PIN_SD_MOSI      // 11
PIN_SD_CLK       // 12
PIN_SD_MISO      // 13
PIN_BOOT         // 0
```
