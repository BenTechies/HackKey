# Developers

## Layout

```
HackKey_RP2350/HackKey_RP2350/HackKey_RP2350.ino    firmware entry
HackKey_RP2350/HackKey_RP2350/config/              board pins and defaults
HackKey_RP2350/HackKey_RP2350/src/                 serial console
HackKey_RP2350/HackKey_RP2350/library/HackKey/     Arduino library and examples
```

## Local guide

```powershell
pip install mkdocs-material
cd HackKey_RP2350
mkdocs serve
```

The RP2350 guide source is `HackKey_RP2350/docs/`. GitHub Actions publishes it to `https://bentechies.github.io/HackKey/rp2350/`.

This MCU has no Wi-Fi and no BLE. The ESP32-S3 browser console is not part of this package.
