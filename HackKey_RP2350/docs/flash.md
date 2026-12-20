# Flash the firmware

## Upload

1. Connect HackKey with a USB data cable.
2. Select the COM port in Arduino IDE.
3. Confirm the [board settings](getting-started.md).
4. Click **Upload**.
5. Open **Serial Monitor** at **115200** baud.
6. Type `help`.

## What a good boot looks like

The log prints `HackKey RP2350 firmware 1.0.0` and `USB serial console. Type help.`

| Check | Pass |
|-------|------|
| Status LED | Boot colors, then a steady ready color |
| Serial | `help` lists the console commands |
| HID | The host sees a USB keyboard after the firmware starts |

## If upload fails

| Symptom | What to try |
|---------|-------------|
| No COM port | Another cable or port. Charge-only cables do not enumerate. |
| Board not found | Hold **BOOTSEL**, plug in USB, release **BOOTSEL**, then upload. |
| Missing library | Copy the RP2350 `HackKey` library and install Adafruit NeoPixel. |

Next: [Serial console](console.md).
