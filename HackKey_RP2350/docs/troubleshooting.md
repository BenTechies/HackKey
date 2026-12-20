# Troubleshooting

## Serial is quiet

Open Serial Monitor at 115200 after upload. Press reset if the boot banner is missing. Use a data cable.

## HID does nothing

Confirm **USB Stack = Pico SDK**. Focus a text field on the host. Wait for the countdown.

## SD card is missing

- Use FAT32.
- Confirm the pinout: MISO GP16, CS GP17, CLK GP18, MOSI GP19.
- Type `sd` in the serial console after boot.

## LED colors look wrong

Set `RGB_USE_GRB` to `0` in `config/board_config.h` if red and green are swapped.

## Upload fails

Hold **BOOTSEL**, plug in USB, release **BOOTSEL**, and upload again. Use the board settings in [Getting started](getting-started.md).

## Looking for Wi-Fi or the browser console

This MCU has no Wi-Fi and no BLE. Use the [ESP32-S3 guide](https://bentechies.github.io/HackKey/esp32/) for Signal Desk and the radio labs.
