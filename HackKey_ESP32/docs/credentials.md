# Factory defaults

These values live in `HackKey_ESP32/HackKey_ESP32/config/user_config.h`. They are public in this repository. Change them before a demo, a classroom, or a handoff.

| Setting | Factory value | Where to change it |
|---------|---------------|--------------------|
| Access point name | `HackKey-Link` | `AP_SSID`, or **Prefs** |
| Access point password | `keylab2026` | `AP_PASSWORD`, or **Prefs** |
| Console | `http://192.168.4.1/` | Fixed gateway address |
| Gate PIN | `1234` | `LAB_MODE_PIN`, or **Prefs** |
| Serial monitor | 115200 baud | Arduino IDE |

## After you change the access point

Rejoin the new Wi-Fi name, then open `http://192.168.4.1/` again.

## Restore factory settings

Upload the example **HackKey → 07_System → Factory_Reset**, confirm on the board, then flash `HackKey_ESP32.ino` again. Saved flash settings return to the values in `user_config.h`.
