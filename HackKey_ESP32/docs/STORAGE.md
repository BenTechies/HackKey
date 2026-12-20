# Storage

HackKey keeps settings and the console in internal flash. A microSD card adds room for exports.

| Mode | When | What you can do |
|------|------|-----------------|
| Flash Mode | No card mounted | Console, scans, and flash files |
| Full Mode | FAT32 card mounted | Exports and the card side of **Library** |

## Card folders

When a card is present, firmware can create:

| Folder | Contents |
|--------|----------|
| `/wifi/exports/` | Scan and capture exports |
| `/payloads/` | HID scripts saved to the card |
| `/config/` | Not deleted from the Files page |

`HID_SD_Autotype` and `HID_SD_Run_Script` also create `/hid/` and write `type.txt` and `run.txt` there.

## Library page

1. Leave the card in the slot.
2. Open **Library**.
3. Use **Check SD card** to mount it and read capacity.
4. **Open** previews the first 4 KB of a text file. Binary captures stay as a download.
5. **Delete** asks for confirmation and the gate PIN.

Settings under `/config` and the firmware UI are not listed and cannot be deleted from this page.

Insert the card before boot, or use **Check SD card** after the board has been on for a few seconds. Firmware waits before the first SD scan so Wi-Fi can settle.
