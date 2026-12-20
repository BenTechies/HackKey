#pragma once

/**
 * HackKey Arduino library for the RP2350 board.
 *
 * Pin map and hardware drivers: USB HID, one RGB LED, button, and microSD.
 * This MCU has no Wi-Fi and no BLE.
 * Use with File → Examples → HackKey, or #include <HackKey.h>
 *
 * Examples: library/HackKey/EXAMPLES.md · docs/CUSTOM_DEVELOPMENT.md
 */

#include "HackKey_Pins.h"
#include "HackKey_Features.h"

#include "HalStatusRgb.h"
#include "HalButtons.h"

#include <SPI.h>

inline void HackKeySdSpiBegin() {
  SPI.setRX(PIN_SD_MISO);
  SPI.setTX(PIN_SD_MOSI);
  SPI.setSCK(PIN_SD_CLK);
  SPI.begin();
}
