/*
 * HackKey RP2350 firmware 1.0.0
 *
 * Serial lab console for the HackKey RP2350 board.
 * This MCU has no Wi-Fi and no BLE. Drive it from USB serial,
 * the GP9 button, the GP25 status LED, USB HID, and optional microSD.
 *
 * First upload:
 *   1. Copy library/HackKey to Documents/Arduino/libraries/HackKey
 *   2. Open this sketch
 *   3. Tools: Raspberry Pi Pico 2, USB Stack Pico SDK
 *   4. Upload, open Serial Monitor at 115200, type: help
 */

#include <HackKey.h>
#include <HackKeyUsb.h>

#include "config/app_registry.h"
#include "config/board_config.h"
#include "config/user_config.h"
#include "src/SerialLab.h"

void setup() {
  Serial.begin(115200);
  delay(1200);

  StatusRgb.begin(DEFAULT_LED_BRIGHTNESS);
  Buttons.begin();

#if APP_USB_HID
  UsbHid.begin();
#endif

  if (BOOT_ANIMATION) {
    StatusRgb.setPattern(StatusPattern::BootAnim);
  }

#if APP_SD
  if (HackSd.begin() && SD_AUTO_CREATE_FOLDERS) {
    HackSd.ensureLabFolders();
    StatusRgb.setPattern(StatusPattern::FullMode);
  } else {
    StatusRgb.setPattern(StatusPattern::FlashMode);
  }
#endif

  serialLabBegin();
  StatusRgb.setPattern(StatusPattern::Idle);
}

void loop() {
  serialLabUpdate();
}
