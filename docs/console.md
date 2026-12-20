# Open Signal Desk

Signal Desk is the browser console at **http://192.168.4.1/**. Use `http`, not `https`.

## Connect

1. Power the board from USB.
2. Join **`HackKey-Link`** with password **`keylab2026`**, unless you changed `user_config.h`.
3. Open **http://192.168.4.1/**.
4. If the phone shows a captive page, accept the network and open the address yourself.

The console opens directly. Transmit labs ask for the gate PIN.

## Pages

On a computer, the sections sit in the top bar. On a phone, **Bench**, **Air**, and **Keys** stay on the bottom bar, and **More** holds the rest.

| Page | Use |
|------|-----|
| **Bench** | Firmware, storage, access point, client count, uptime |
| **Air** | Scan, join a network, captive portal, beacon and name drills |
| **Awareness** | Practice sign-in page. Submissions stay on the board. |
| **Listen** | Beacons, probes, and PIN-gated capture tools |
| **Light** | Color, brightness, steady, pulse, or blink on GPIO 45 |
| **Keys** | USB keyboard, mouse, and media keys. The cable must be in the host PC. |
| **Nearby** | Bluetooth scan and advertise |
| **Library** | Check the SD card, open, download, or delete lab files |
| **Line** | The same command set as the USB serial log |
| **Prefs** | Gate PIN, first boot, hotspot, status light, and storage |

## First boot

If the board has not been set up, **Prefs → First boot** asks for the access point name, password, gate PIN, and captive portal. Save, then rejoin the new Wi-Fi name.

## Storage on the Bench page

| Reading | Meaning |
|---------|---------|
| Flash Mode | No card. Labs still run. SD export stays off. |
| Full Mode | A FAT32 card is mounted. Exports can use the card. |

The console itself is stored in firmware. It is not loaded from the SD card.

## Keyboard labs

HID keystrokes go to the computer on the USB cable, not to the phone on Wi-Fi. Focus a text field on that computer before you send a key.

Continue with [Examples](examples.md) or [Authorized use](authorized-use.md).
