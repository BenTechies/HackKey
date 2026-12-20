# HackKey backer guide

Quick reference after you flash firmware **1.0.0**.

**New owner?** Start with the full walkthrough: [Getting started](../../docs/getting-started.md)  
**Web UI tour:** [Signal Desk](../../docs/console.md)

## Personalize

1. Open [`config/user_config.h`](../config/user_config.h)
2. Set the **AP SSID**, **AP password**, and **gate PIN**
3. Upload [`HackKey_ESP32.ino`](../HackKey_ESP32.ino) from Arduino IDE

No microSD is required for the dashboard. Signal Desk is embedded in firmware.

## Without microSD (Flash Mode)

- Status LED on GPIO 45
- **Signal Desk** at `http://192.168.4.1/`
- Wi-Fi, BLE, and HID labs (exports stay off until a card is present)
- USB serial log at **115200** and the **Line** page in the console

## With microSD (Full Mode)

Insert a **FAT32** card:

- Config may sync with `/config/hackkey.json` on the card
- Activity log `/logs/activity.csv`
- **Export to SD** for Wi-Fi monitor, capture PCAP, and payloads
- **Library** page to check the card and open or delete those files

Folder layout: [STORAGE.md](STORAGE.md).  
Do not put the web UI on SD `/www/`. Firmware ignores it.

## Console

1. Power via USB-C
2. Join the HackKey Wi-Fi (2.4 GHz). See [WIFI_TROUBLESHOOTING.md](WIFI_TROUBLESHOOTING.md)
3. Open **`http://192.168.4.1/`**
4. Enter the gate PIN to unlock transmit labs
5. The **Line** page shows the live device log

## BOOT button

| Gesture | Action |
|---------|--------|
| Short press | Cycle the status LED through four colors |
| Long press | Confirm, or arm a HID payload if configured |
| Double tap | Back or cancel |

Try **`01_Basics/BOOT_Button`** to learn the gestures on their own.

## Serial Monitor

Connect USB at **115200 baud**. The boot banner prints the SSID, password, and URL.

Optional USB CLI: set `CLI_SERIAL_ENABLED` to `1` in `config/app_registry.h` and reflash.  
The default release build is web-first.

Details: [SERIAL_AND_LOGGING.md](SERIAL_AND_LOGGING.md).

## Custom code

Use **File → Examples → HackKey**. There are **49** sketches. See [EXAMPLES.md](../library/HackKey/EXAMPLES.md).

## Help

| Topic | Document |
|-------|----------|
| Arduino board settings | [ARDUINO_SETUP.md](ARDUINO_SETUP.md) |
| ESP32 guide | [getting started](../../docs/getting-started.md) |
