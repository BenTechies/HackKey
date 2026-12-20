#pragma once

// HackKey RP2350 hardware pin map.
// Matches firmware config/board_config.h

#define HACKKEY_BOARD_NAME       "HackKey RP2350"
#define HACKKEY_BOARD_MCU        "RP2350"
#define HACKKEY_LIBRARY_VERSION  "1.0.0"

#define PIN_BOOT                  9

// Function            GPIO
// SD MISO             16
// SD chip select      17
// SD clock            18
// SD MOSI             19
// Button              9
// WS2812 data         25
#define PIN_WS2812                25
#define PIN_STATUS_LED            PIN_WS2812
#define STATUS_LED_COUNT          1
#define PIN_RGB_STATUS            PIN_WS2812

#ifndef RGB_USE_GRB
#define RGB_USE_GRB               1
#endif

#define PIN_SD_MISO               16
#define PIN_SD_CS                 17
#define PIN_SD_CLK                18
#define PIN_SD_MOSI               19

#define BOOT_LONG_PRESS_MS        1500
#define BOOT_DOUBLE_TAP_MS        400
#define BOOT_SAFE_MODE_MS         5000
