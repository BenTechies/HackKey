# Arduino examples

The library ships **26** sketches. Each sketch is a complete program. Upload one at a time.

This board has no Wi-Fi and no BLE. Those ESP32 sketches are not in this package.

## Install and run

1. Copy `HackKey_RP2350/HackKey_RP2350/library/HackKey` to `Documents/Arduino/libraries/HackKey`.
2. Restart Arduino IDE.
3. Open **File → Examples → HackKey**.
4. Use the same [board settings](getting-started.md) as the full firmware.
5. Open Serial Monitor at **115200**.

Start with **00_Start_Here → Web_Feature_Map**.

HID sketches are for computers you own or are authorized to test. See [Authorized use](authorized-use.md).

## Start here

| Sketch | What it shows |
|--------|----------------|
| `00_Start_Here/Web_Feature_Map` | Maps serial-lab features to example sketches |
| `00_Start_Here/Template_Custom_App` | Blank sketch with the HackKey RP2350 pin map |

## Basics

| Sketch | What it shows |
|--------|----------------|
| `01_Basics/Hello_Status_LED` | Lights the GP25 LED |
| `01_Basics/Status_LED_Demos` | Steady, pulse, and blink patterns |
| `01_Basics/Status_LED_Control` | Sets a color from Serial |
| `01_Basics/Status_LED_And_Button` | GP9 button changes the LED |
| `01_Basics/BOOT_Button` | Reads short, long, and double presses |

## USB HID

These sketches need **USB Stack = Pico SDK**. Plug the HackKey cable or dongle into the host PC. Typing sketches need a focused text field. `HID_SD_Autotype` and `HID_SD_Run_Script` read `/hid/type.txt` and `/hid/run.txt` from a FAT32 microSD card.

| Sketch | What it shows |
|--------|----------------|
| `05_USB_HID/HID_SD_Autotype` | Types `/hid/type.txt` from the microSD card |
| `05_USB_HID/HID_SD_Run_Script` | Runs `/hid/run.txt` as a Ducky Script |
| `05_USB_HID/HID_Keep_Awake` | Nudges the host mouse so the PC stays awake |
| `05_USB_HID/HID_Type_Hello` | Types a short string |
| `05_USB_HID/HID_Key_Press` | Sends single keys |
| `05_USB_HID/HID_Open_Website` | Opens a URL from the sketch |
| `05_USB_HID/HID_Media_Keys` | Play, pause, and volume |
| `05_USB_HID/HID_Mouse_Control` | Moves and clicks the mouse |
| `05_USB_HID/HID_Apps_And_Lock` | Opens an app and locks the host |
| `05_USB_HID/HID_OS_Menu` | OS shortcut menu |
| `05_USB_HID/HID_Desk_Remote` | Desk shortcuts |
| `05_USB_HID/HID_Lock_And_Screenshot` | Lock and screenshot shortcuts |
| `05_USB_HID/HID_Ducky_Scripts` | Runs a Ducky Script payload |

## Storage

| Sketch | What it shows |
|--------|----------------|
| `05_Storage/SD_Card_Info` | Mounts the card and prints capacity |
| `05_Storage/SD_Lab_Folders` | Creates the lab folders on the card |

## Field sketches

| Sketch | What it shows |
|--------|----------------|
| `06_RealLife/Desk_Status_Light` | Desk light from the GP9 button |

## System

| Sketch | What it shows |
|--------|----------------|
| `07_System/Diagnostics_Self_Test` | Checks LED, button, and storage |
| `07_System/Activity_Log_Demo` | Writes and reads the activity log |
| `07_System/Factory_Reset` | Clears flash lab files and HackKey SD folders after confirmation |

The same catalog is in `HackKey_RP2350/HackKey_RP2350/library/HackKey/EXAMPLES.md`.
