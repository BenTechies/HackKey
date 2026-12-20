# HackKey ESP32-S3

Firmware, Signal Desk, pinout, and 40 Arduino examples for the HackKey ESP32-S3.

| Start | Link |
|-------|------|
| User guide | [bentechies.github.io/HackKey/esp32](https://bentechies.github.io/HackKey/esp32/) |
| Sketch | [`HackKey_ESP32/HackKey_ESP32.ino`](HackKey_ESP32/HackKey_ESP32.ino) |
| Pinout | [`docs/hardware/pinout.md`](docs/hardware/pinout.md) |
| Examples | [`HackKey_ESP32/library/HackKey/EXAMPLES.md`](HackKey_ESP32/library/HackKey/EXAMPLES.md) |

## Pinout

| Function | GPIO |
|----------|------|
| Status LED | 45 |
| microSD CS | 10 |
| microSD MOSI | 11 |
| microSD clock | 12 |
| microSD MISO | 13 |
| BOOT | 0 |

## First upload

1. Open `HackKey_ESP32/HackKey_ESP32.ino`.
2. Board: **ESP32S3 Dev Module**, USB CDC On Boot **Enabled**, USB Mode **USB-OTG (TinyUSB)**.
3. Join `HackKey-Link` / `keylab2026` and open `http://192.168.4.1/`.
4. Change the password and gate PIN in `HackKey_ESP32/config/user_config.h` before sharing the board.

Copy `HackKey_ESP32/library/HackKey` to `Documents/Arduino/libraries/HackKey` for **File → Examples → HackKey**.

The RP2350 serial board is in [`../HackKey_RP2350/`](../HackKey_RP2350/).
