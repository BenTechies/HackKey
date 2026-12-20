# Arduino examples

The library ships **49** sketches. Each sketch is a complete program. Upload one at a time.

## Install and run

1. Copy `HackKey_ESP32/HackKey_ESP32/library/HackKey` to `Documents/Arduino/libraries/HackKey`.
2. Restart Arduino IDE.
3. Open **File → Examples → HackKey**.
4. Edit the `EDIT ME` block at the top of the sketch.
5. Use the same [board settings](getting-started.md) as the full firmware.
6. Open Serial Monitor at **115200**.

Start with **00_Start_Here → Web_Feature_Map**. It prints which sketch matches each console page.

Transmit sketches are for networks and computers you own or are authorized to test. See [Authorized use](authorized-use.md).

## Start here

| Sketch | What it shows |
|--------|----------------|
| `00_Start_Here/Web_Feature_Map` | Maps console pages to example sketches |
| `00_Start_Here/Template_Custom_App` | Blank sketch with the HackKey pin map |

## Basics

| Sketch | What it shows |
|--------|----------------|
| `01_Basics/Hello_Status_LED` | Lights the GPIO 45 LED |
| `01_Basics/Status_LED_Demos` | Steady, pulse, and blink patterns |
| `01_Basics/Status_LED_Control` | Sets a color from Serial |
| `01_Basics/Status_LED_And_Button` | BOOT button changes the LED |
| `01_Basics/WiFi_Status_LED` | LED follows Wi-Fi state |
| `01_Basics/BOOT_Button` | Reads short, long, and double presses |

## Wi-Fi

| Sketch | What it shows |
|--------|----------------|
| `03_WiFi/WiFi_Access_Point` | Starts the HackKey access point |
| `03_WiFi/WiFi_Scanner` | Lists nearby 2.4 GHz networks |
| `03_WiFi/WiFi_Connect_STA` | Joins a network you name in the sketch |
| `03_WiFi/WiFi_Captive_Portal` | Serves a local captive page |
| `03_WiFi/WiFi_Beacon_Lab` | Beacon drill on a lab SSID |
| `03_WiFi/WiFi_Training_Portal` | Awareness sign-in page |
| `03_WiFi/WiFi_Probe_Sniff` | Logs probe requests |
| `03_WiFi/WiFi_Karma_Lab` | Probe-response lab, PIN gated |
| `03_WiFi/WiFi_EvilTwin_Sim` | Name rehearsal lab, PIN gated |
| `03_WiFi/WiFi_EAPOL_Capture` | Handshake capture on an owned network |
| `03_WiFi/WiFi_Deauth_Demo` | Short capped deauth demo on an owned AP |

## Bluetooth

| Sketch | What it shows |
|--------|----------------|
| `04_BLE/BLE_Scanner` | Lists nearby Bluetooth advertisements |
| `04_BLE/BLE_Advertise` | Advertises the HackKey name |
| `04_BLE/BLE_Contact_Card_GATT` | Serves a contact record over GATT |

## USB HID

These sketches need **USB Mode = USB-OTG (TinyUSB)** and a text field focused on the host PC.

| Sketch | What it shows |
|--------|----------------|
| `05_USB_HID/HID_Type_Hello` | Types a short string |
| `05_USB_HID/HID_Key_Press` | Sends single keys |
| `05_USB_HID/HID_Open_Website` | Opens a URL from the sketch |
| `05_USB_HID/HID_Media_Keys` | Play, pause, and volume |
| `05_USB_HID/HID_Mouse_Control` | Moves and clicks the mouse |
| `05_USB_HID/HID_Apps_And_Lock` | Opens an app and locks the host |
| `05_USB_HID/HID_OS_Menu` | OS shortcut menu |
| `05_USB_HID/HID_Desk_Remote` | Desk shortcuts |
| `05_USB_HID/HID_Presentation_Clicker` | Next and previous slide |
| `05_USB_HID/HID_Meeting_Notes` | Types a meeting note |
| `05_USB_HID/HID_Email_Signature` | Types a signature block |
| `05_USB_HID/HID_Copy_Contact` | Types a contact line |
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
| `06_RealLife/Desk_Status_Light` | Desk light from the BOOT button |
| `06_RealLife/WiFi_Guest_Portal` | Guest Wi-Fi page |
| `06_RealLife/Guest_Network_Card` | Prints guest network details |
| `06_RealLife/BLE_Business_Card` | Bluetooth contact advertisement |
| `06_RealLife/Conference_Intro` | Types a short introduction |
| `06_RealLife/Meeting_Link` | Opens a meeting link |
| `06_RealLife/Standup_Notes` | Types standup notes |
| `06_RealLife/Break_Note` | Shows a break note on the host |

## System

| Sketch | What it shows |
|--------|----------------|
| `07_System/Diagnostics_Self_Test` | Checks LED, button, and storage |
| `07_System/Activity_Log_Demo` | Writes and reads the activity log |
| `07_System/Factory_Reset` | Clears saved settings after confirmation |

The same catalog is in `HackKey_ESP32/HackKey_ESP32/library/HackKey/EXAMPLES.md`.
