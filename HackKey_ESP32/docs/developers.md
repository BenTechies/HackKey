# Developers

## Layout

```
HackKey_ESP32/HackKey_ESP32/HackKey_ESP32.ino    firmware entry
HackKey_ESP32/HackKey_ESP32/config/              board pins and user defaults
HackKey_ESP32/HackKey_ESP32/src/                 drivers, labs, web server
HackKey_ESP32/HackKey_ESP32/data/www/            Signal Desk source
HackKey_ESP32/HackKey_ESP32/library/HackKey/     Arduino library and examples
HackKey_ESP32/hackkey-web-ui/www/                editable console copy
```

## Console edits

1. Edit `HackKey_ESP32/HackKey_ESP32/data/www/`.
2. Copy those files into `HackKey_ESP32/hackkey-web-ui/www/` if you keep both trees.
3. From `HackKey_ESP32/HackKey_ESP32/scripts`, run `generate-embedded-ui.ps1`.
4. Upload `HackKey_ESP32.ino` again.

Do not run `sync-web-ui.ps1` after editing `data/www`. That script copies the other direction and would overwrite the firmware UI.

## Local guide

```powershell
pip install mkdocs-material
cd HackKey_ESP32
mkdocs serve
```

The ESP32 guide source is `HackKey_ESP32/docs/`. GitHub Actions publishes it to `https://bentechies.github.io/HackKey/esp32/`.

## Useful console routes

| Method | Path | Purpose |
|--------|------|---------|
| GET | `/api/status` | Firmware, storage, access point |
| POST | `/api/setup` | First-boot access point and PIN |
| POST | `/api/lab/unlock` | Gate PIN for a transmit lab |
| POST | `/api/cli` | Command line |
| GET | `/api/log/serial` | Serial log |

The console is served on the board access point. It is not exposed to the internet by default.
