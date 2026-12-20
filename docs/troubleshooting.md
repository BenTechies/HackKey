# Troubleshooting

## The access point does not appear

1. Confirm the phone or laptop is scanning **2.4 GHz**. ESP32 cannot create a 5 GHz network.
2. Open Serial Monitor at 115200 and look for `HackKey-Link` and `[wifi-diag]`.
3. GPIO 45 is a strapping pin. Firmware leaves the LED off until Wi-Fi has started. If the log says Wi-Fi dropped after the LED started, reflash the current firmware.
4. Move the board away from USB 3 hubs if the scan is unstable.

## The console does not load

- Join the HackKey access point, not your home Wi-Fi.
- Open `http://192.168.4.1/` with `http`.
- If the phone shows a captive page, choose to stay on the network, then open the address.

## Serial is quiet

USB CDC On Boot shares the port with HID. Press RESET and watch the boot banner. The **Line** page in the console shows the same log family.

## SD card is missing

- Use FAT32.
- Confirm the pinout: CS 10, MOSI 11, CLK 12, MISO 13.
- Wait a few seconds after boot, then use **Library → Check SD card**.

## LED colors look wrong

Set `RGB_USE_GRB` to `0` in `config/board_config.h` if red and green are swapped.

## Upload fails

Hold **BOOT**, tap **RESET**, release **BOOT**, and upload again. Use a data cable and the board settings in [Getting started](getting-started.md).
