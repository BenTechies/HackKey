# Flash the firmware

## Upload

1. Connect HackKey with a USB-C data cable.
2. Select the COM port in Arduino IDE.
3. Confirm the [board settings](getting-started.md).
4. Click **Upload**.
5. Open **Serial Monitor** at **115200** baud.
6. Press **RESET** if the log is empty.

## What a good boot looks like

The log prints the access point name, the password, and `http://192.168.4.1/`. Firmware starts Wi-Fi first, then brings up the status LED and the SD card after a short delay. GPIO 45 is a strapping pin, so the LED stays quiet until the access point is up.

| Check | Pass |
|-------|------|
| Status LED | Boot colors, then a steady ready color |
| Wi-Fi | `HackKey-Link` appears in a 2.4 GHz scan |
| Browser | After joining that network, the console loads |

## If upload fails

| Symptom | What to try |
|---------|-------------|
| No COM port | Another cable or port. Charge-only cables do not enumerate. |
| Failed to connect | Hold **BOOT**, tap **RESET**, release **BOOT**, upload again. |
| Wrong partition | Use Huge APP, or Custom with the sketch `partitions.csv`. |
| Missing library | Install Adafruit NeoPixel and ArduinoJson. |

Next: [Open Signal Desk](console.md).
