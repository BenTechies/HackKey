<div class="hk-hero" markdown="1">

<p class="hk-kicker">SERIAL LAB</p>

# HackKey RP2350

Firmware, pinout, and a field guide for the HackKey RP2350 board. Open USB serial, run the console commands, and try the Arduino examples.

</div>

**Firmware 1.0.0** · RP2350 · one status LED on GP25 · microSD on SPI · no Wi-Fi · no BLE

[Flash the firmware](flash.md){ .md-button .md-button--primary }
[Pinout](hardware/pinout.md){ .md-button }
[Examples](examples.md){ .md-button }

## First connection

| Item | Factory value |
|------|----------------|
| Console | USB Serial Monitor |
| Serial | 115200 baud |
| First command | `help` |

## What this package contains

| Folder | Contents |
|--------|----------|
| `HackKey_RP2350/HackKey_RP2350/` | Full firmware sketch, serial console, library |
| `HackKey_RP2350/HackKey_RP2350/library/HackKey/` | Arduino library and 26 example sketches |
| `HackKey_RP2350/docs/` | This guide |

## Board at a glance

| Function | Pin |
|----------|-----|
| Status LED data (WS2812) | GP25 |
| microSD MISO | GP16 |
| microSD chip select | GP17 |
| microSD clock | GP18 |
| microSD MOSI | GP19 |
| Button | GP9 |
| Power, flash, USB HID | USB |

Full wiring notes: [Pinout](hardware/pinout.md).

## Guide path

1. [Getting started](getting-started.md) — tools and board settings
2. [Flash the firmware](flash.md) — upload and confirm the boot log
3. [Serial console](console.md) — commands on USB serial
4. [Examples](examples.md) — 26 sketches, one feature at a time
5. [Authorized use](authorized-use.md) — lab rules before any HID test

This MCU has no Wi-Fi and no BLE. HID is for computers you own or have written permission to test.
