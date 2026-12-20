# HackKey ESP32 firmware

| | |
|---|---|
| **Firmware** | `1.0.0` |
| **Sketch** | `HackKey_ESP32.ino` |
| **Console** | http://192.168.4.1/ after joining `HackKey-Link` |

Personalize `config/user_config.h` before you share a board. Feature switches live in `config/app_registry.h`.

## Upload

1. Board: **ESP32S3 Dev Module**
2. USB CDC On Boot: **Enabled**
3. USB Mode: **USB-OTG (TinyUSB)**
4. Partition scheme: custom `partitions.csv` next to the sketch
5. Libraries: Adafruit NeoPixel, ArduinoJson, Adafruit BusIO

## Library

Copy `library/HackKey` into your Arduino libraries folder. Examples are grouped under Basics, Wi-Fi, BLE, USB HID, Storage, System, and field workflows. See `library/HackKey/EXAMPLES.md`.
