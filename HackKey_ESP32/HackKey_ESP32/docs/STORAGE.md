# Storage — Flash Mode vs Full Mode

## Tiers

| Tier | Label in UI | When |
|------|-------------|------|
| Flash only | **Flash Mode** | No microSD, or card not yet mounted (~8 s after boot) |
| SD mounted | **Full Mode** | Valid card detected on SPI SD pins |

Core lab tools work in **both** modes.

## What uses flash only

- Device config `/config/hackkey.json` (+ NVS backup)
- **Key Console UI** — embedded in firmware (`WebUiEmbedded.*`); optional LittleFS `/www/` override via Sketch Data Upload
- Wi-Fi lab data (may **mirror** to SD when a card is present for `/wifi/` paths)

## SD-only / SD-export features

These require **`sd_ready`** (Full Mode):

- **Export → SD** buttons (training, probes, PCAP)
- **Save to SD** (HID payloads, optional SD-only sniff/capture)

API error when no card: *Insert an SD card (Full Mode). Export to SD is not available without a card.*

## Folders created on SD

On first mount, firmware creates (if `SD_AUTO_CREATE_FOLDERS` is true):

| Folder | Use |
|--------|-----|
| `config/` | Optional config copy |
| `logs/` | Extended logs |
| `wifi/` | Lab data; `wifi/exports/` for debrief files |
| `ble/` | BLE lab exports (future-friendly) |
| `payloads/` | HID scripts saved to SD |

`HID_SD_Autotype` and `HID_SD_Run_Script` also create `/hid/` and write `type.txt` and `run.txt` there.

**Not created for dashboard:** UI is **not** read from SD `/www/` (avoids stale web UI on card).

## User workflow

- **No SD:** use dashboard + HTTP download where available; keep capture/sniff sessions short.
- **With SD:** use Export → SD after labs, or open **Files** in the Key Console to read and delete those folders without pulling the card.
- **Factory reset:** example `07_System/Factory_Reset` clears NVS, flash lab files, and the HackKey folders on the card. Profile and passwords then come from `config/user_config.h` after you reflash the full firmware.
