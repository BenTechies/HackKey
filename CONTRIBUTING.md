# Contributing

Thanks for improving HackKey.

## Layout

- ESP32-S3 package: `HackKey_ESP32/`
- RP2350 package: `HackKey_RP2350/`

## Before you open a pull request

1. Test firmware changes on the matching HackKey board.
2. Edit the console in `HackKey_ESP32/HackKey_ESP32/data/www/`, then run `HackKey_ESP32/HackKey_ESP32/scripts/generate-embedded-ui.ps1`.
3. Keep example headers named HackKey.
4. Do not commit personal passwords from `user_config.h`.

## Documentation

- Repository overview: `README.md`
- ESP32 guide source: `HackKey_ESP32/docs/`
- RP2350 guide source: `HackKey_RP2350/docs/`
- ESP32 examples index: `HackKey_ESP32/HackKey_ESP32/library/HackKey/EXAMPLES.md`
- RP2350 examples index: `HackKey_RP2350/HackKey_RP2350/library/HackKey/EXAMPLES.md`
