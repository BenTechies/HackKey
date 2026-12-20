#pragma once

/**
 * HackKey Arduino library
 *
 * Pin map and hardware drivers for the HackKey ESP32-S3 board (Wi-Fi, BLE, USB HID, RGB, SD).
 * Use with File → Examples → HackKey, or #include <HackKey.h>
 *
 * Examples: library/HackKey/EXAMPLES.md · docs/CUSTOM_DEVELOPMENT.md
 */

#include "HackKey_Pins.h"
#include "HackKey_Features.h"

#include "HalStatusRgb.h"
#include "HalWifiLed.h"
#include "HalButtons.h"
#include "HalBle.h"
