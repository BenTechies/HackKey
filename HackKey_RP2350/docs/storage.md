# Storage

HackKey RP2350 keeps the firmware in internal flash. A microSD card adds room for logs and HID files.

| Mode | When | What you can do |
|------|------|-----------------|
| Flash Mode | No card mounted | Serial console, LED, button, and HID |
| Full Mode | FAT32 card mounted | Logs and HID files on the card |

## Card folders

When a card is present, firmware can create:

| Folder | Contents |
|--------|----------|
| `/logs/` | Activity log |
| `/payloads/` | HID scripts saved to the card |
| `/ducky/` | Ducky Script files |
| `/hid/` | `type.txt` and `run.txt` used by the SD HID examples |

`HID_SD_Autotype` and `HID_SD_Run_Script` create `/hid/` if it is missing.

Insert a FAT32 card before boot. Pins: MISO GP16, CS GP17, CLK GP18, MOSI GP19.
