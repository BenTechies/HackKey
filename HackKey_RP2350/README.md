# HackKey RP2350

Firmware, serial console, pinout, and 26 Arduino examples for the HackKey RP2350.

This MCU has **no Wi-Fi and no BLE**. Drive the board from USB serial, the GP9 button, USB HID, and the GP25 status LED.

| Start | Link |
|-------|------|
| User guide | [bentechies.github.io/HackKey/rp2350](https://bentechies.github.io/HackKey/rp2350/) |
| Sketch | [`HackKey_RP2350/HackKey_RP2350.ino`](HackKey_RP2350/HackKey_RP2350.ino) |
| Pinout | [`docs/hardware/pinout.md`](docs/hardware/pinout.md) |
| Examples | [`HackKey_RP2350/library/HackKey/EXAMPLES.md`](HackKey_RP2350/library/HackKey/EXAMPLES.md) |

## Pinout

| Function | GPIO |
|----------|------|
| Status LED | GP25 |
| microSD MISO | GP16 |
| microSD CS | GP17 |
| microSD clock | GP18 |
| microSD MOSI | GP19 |
| Button | GP9 |

## First upload

1. Open `HackKey_RP2350/HackKey_RP2350.ino`.
2. Board: **Raspberry Pi Pico 2**, USB Stack **Pico SDK**.
3. Copy `HackKey_RP2350/library/HackKey` to `Documents/Arduino/libraries/HackKey`.
4. Upload, then open Serial Monitor at **115200** and type `help`.

The ESP32-S3 package, with Wi-Fi and the browser console, is in [`../HackKey_ESP32/`](../HackKey_ESP32/).
