#pragma once

// ═══════════════════════════════════════════════════════
//  HackKey ESP32-S3 — Hardware pin map
//  Matches firmware config/board_config.h
// ═══════════════════════════════════════════════════════

#define HACKKEY_BOARD_NAME       "HackKey ESP32-S3"
#define HACKKEY_BOARD_MCU        "ESP32-S3FH4R2"
#define HACKKEY_LIBRARY_VERSION  "1.0.0"

#define PIN_BOOT                  0

// Function            GPIO
// SD chip select      10
// SD MOSI             11
// SD clock            12
// SD MISO             13
// WS2812 data         45
#define PIN_WS2812                45
#define PIN_STATUS_LED              PIN_WS2812
#define STATUS_LED_COUNT            1       // one Wi-Fi RGB LED, the only status LED
#define PIN_RGB_WIFI              PIN_WS2812
#define RGB_WIFI_COUNT            0

#ifndef RGB_USE_GRB
#define RGB_USE_GRB               1
#endif

#define PIN_SD_CS                 10
#define PIN_SD_MOSI               11
#define PIN_SD_CLK                12
#define PIN_SD_MISO               13

#define BOOT_LONG_PRESS_MS        1500
#define BOOT_DOUBLE_TAP_MS        400
#define BOOT_SAFE_MODE_MS         5000
