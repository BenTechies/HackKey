# Getting started

You need a data-capable USB-C cable, Arduino IDE 2.x, and the HackKey ESP32-S3 board.

## Install the toolchain

1. Install [Arduino IDE 2.x](https://www.arduino.cc/en/software).
2. Open **File → Preferences** and add this Boards Manager URL:

    ```
    https://espressif.github.io/arduino-esp32/package_esp32_index.json
    ```

3. Open **Tools → Board → Boards Manager**, search for **esp32**, and install **esp32 by Espressif Systems**.
4. Open **Tools → Manage Libraries** and install:

    | Library | Used for |
    |---------|----------|
    | Adafruit NeoPixel | Status LED on GPIO 45 |
    | ArduinoJson | Saved settings in flash |

## Open the firmware

Clone [github.com/BenTechies/HackKey](https://github.com/BenTechies/HackKey), then open:

```
HackKey_ESP32/HackKey_ESP32/HackKey_ESP32.ino
```

The sketch folder name must stay `HackKey_ESP32`, matching the `.ino` file.

## Board settings

| Setting | Value |
|---------|--------|
| Board | ESP32S3 Dev Module |
| USB CDC On Boot | Enabled |
| USB Mode | USB-OTG (TinyUSB) |
| CPU Frequency | 240 MHz |
| Flash Mode | QIO 80 MHz |
| Flash Size | 4MB (32Mb) |
| Partition Scheme | Huge APP (3MB No OTA / 1MB SPIFFS) |
| PSRAM | Disabled |
| Upload Speed | 921600 |

USB-OTG is required for the keyboard, mouse, and media labs. The sketch folder also contains `partitions.csv` if you prefer **Custom partition table**.

## Personalize before the first demo

Edit `HackKey_ESP32/HackKey_ESP32/config/user_config.h`:

| Define | Purpose |
|--------|---------|
| `AP_SSID` | Access point name. Factory value `HackKey-Link`. |
| `AP_PASSWORD` | At least 8 characters. Factory value `keylab2026`. |
| `LAB_MODE_PIN` | Confirms transmit labs. Factory value `1234`. |
| `DEFAULT_LED_BRIGHTNESS` | 10–100 |

Save the file, then continue to [Flash the firmware](flash.md).
