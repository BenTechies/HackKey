# Arduino setup

| Tools | Value |
|-------|--------|
| Board | Raspberry Pi Pico 2 |
| USB Stack | Pico SDK |
| Flash Size | 4MB (no FS) is enough for the serial firmware |
| Port | The HackKey COM port |

Core: Earle Philhower RP2040/RP2350 boards package.  
Boards Manager URL:

```
https://github.com/earlephilhower/arduino-pico/releases/download/global/package_rp2040_index.json
```

Library: Adafruit NeoPixel, plus this repo's **HackKey** library from `HackKey_RP2350/HackKey_RP2350/library/HackKey`.

If upload fails, hold **BOOTSEL**, tap reset or replug USB, then upload again.
