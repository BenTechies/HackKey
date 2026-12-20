<div class="hk-hero" markdown="1">

<p class="hk-kicker">SIGNAL DESK</p>

# HackKey ESP32-S3

Firmware, pinout, and a field guide for the HackKey board. Join the access point, open the browser console, and run the Arduino examples.

</div>

**Firmware 1.0.0** · ESP32-S3FH4R2 · one status LED on GPIO 45 · microSD on SPI

[Flash the firmware](flash.md){ .md-button .md-button--primary }
[Pinout](hardware/pinout.md){ .md-button }
[Examples](examples.md){ .md-button }

## First connection

| Item | Factory value |
|------|----------------|
| Wi-Fi name | `HackKey-Link` |
| Wi-Fi password | `keylab2026` |
| Console | [http://192.168.4.1/](http://192.168.4.1/) |
| Gate PIN | `1234` |
| Serial | 115200 baud |

Change the password and PIN in `HackKey_ESP32/HackKey_ESP32/config/user_config.h` before you share a board. See [Factory defaults](credentials.md).

## What this package contains

| Folder | Contents |
|--------|----------|
| `HackKey_ESP32/HackKey_ESP32/` | Full firmware sketch, drivers, embedded Signal Desk |
| `HackKey_ESP32/HackKey_ESP32/library/HackKey/` | Arduino library and 40 example sketches |
| `HackKey_ESP32/hackkey-web-ui/` | Editable copy of the browser console |
| `HackKey_ESP32/docs/` | This guide |

## Board at a glance

| Function | Pin |
|----------|-----|
| Status LED data (WS2812) | GPIO 45 |
| microSD chip select | GPIO 10 |
| microSD MOSI | GPIO 11 |
| microSD clock | GPIO 12 |
| microSD MISO | GPIO 13 |
| BOOT button | GPIO 0 |
| Power, flash, USB HID | USB-C |

Full wiring notes: [Pinout](hardware/pinout.md).

## Guide path

1. [Getting started](getting-started.md) — tools and board settings
2. [Flash the firmware](flash.md) — upload and confirm the boot log
3. [Open Signal Desk](console.md) — pages on the phone and the computer
4. [Examples](examples.md) — 40 sketches, one feature at a time
5. [Authorized use](authorized-use.md) — lab rules before any transmit test

Wi-Fi is 2.4 GHz only. Transmit labs are for networks and computers you own or have written permission to test.
