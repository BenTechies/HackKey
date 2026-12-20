# Serial console

HackKey RP2350 has no browser console. Open **Serial Monitor** at **115200** and type commands.

## Connect

1. Power the board from USB.
2. Upload `HackKey_RP2350.ino`.
3. Open Serial Monitor at 115200.
4. Type `help`.

## Commands

| Command | Use |
|---------|-----|
| `help` | List commands |
| `status` | Firmware, heap, SD, HID OS |
| `rgb idle\|scan\|ok\|err\|off` | Status LED pattern |
| `sd` | List the card root |
| `hid <text>` | Type text on the host after 3 seconds |
| `os` / `os win\|mac\|linux` | Show or set the host OS |
| `site <url>` | Open a URL on this PC |
| `notes` | Open Notepad, TextEdit, or gedit |
| `lock` | Lock this PC |
| `shot` | Screenshot on this PC |
| `ducky` | Run `/hid/run.txt` from the card |
| `log` | Recent activity lines |

## Button

| Gesture | Action |
|---------|--------|
| Short press | Next status color |
| Long press | Success color |
| Double tap | LED off |

HID commands type on the computer this cable is plugged into. Focus the target window before the countdown ends.
