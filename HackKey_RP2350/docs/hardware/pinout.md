# Pinout

Authoritative firmware map: `HackKey_RP2350/HackKey_RP2350/config/board_config.h` and `HackKey_RP2350/HackKey_RP2350/library/HackKey/src/HackKey_Pins.h`.

Board: **HackKey RP2350** · MCU **RP2350**.

![HackKey RP2350 pinout](../assets/pinout.svg)

## Connected pins

| Function | GPIO | Notes |
|----------|------|--------|
| Status LED data | **GP25** | One WS2812. Color order is GRB (`RGB_USE_GRB` is 1). |
| microSD MISO | **GP16** | SPI, card data out |
| microSD chip select | **GP17** | SPI |
| microSD clock | **GP18** | SPI |
| microSD MOSI | **GP19** | SPI, card data in |
| Button | **GP9** | Short press, long press, and double tap |
| USB | — | Power, serial upload, and USB HID |

## microSD wiring

Format the card as **FAT32**.

| Card pin | RP2350 |
|----------|--------|
| MISO / DO | GP16 |
| CS | GP17 |
| CLK | GP18 |
| MOSI / DI | GP19 |
| VCC | 3.3 V |
| GND | GND |

The card is optional. Without it the board runs in Flash Mode.

## Status LED

The only light is the WS2812 on GP25.

If red and green look swapped, set `RGB_USE_GRB` to `0` in `board_config.h` and upload again.

## Radio

This MCU has no Wi-Fi and no BLE. Use the ESP32-S3 board for those labs.

## Library pin names

```cpp
PIN_STATUS_LED   // 25
STATUS_LED_COUNT // 1
PIN_SD_MISO      // 16
PIN_SD_CS        // 17
PIN_SD_CLK       // 18
PIN_SD_MOSI      // 19
PIN_BOOT         // 9
```
