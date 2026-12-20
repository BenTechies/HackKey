#pragma once

// ═══════════════════════════════════════════════════════
//  HackKey — Hardware Configuration (ESP32-S3FH4R2)
//  Edit only if you have a custom PCB revision.
// ═══════════════════════════════════════════════════════

#define BOARD_NAME              "HackKey ESP32-S3"
#define BOARD_MCU               "ESP32-S3FH4R2"
#define FIRMWARE_VERSION        "1.0.0"
#define FLASH_SIZE_MB           4
#define PSRAM_SIZE_MB           2

// ── Button (BOOT only — RESET is hardware) ───────────
#define PIN_BOOT                0

// No piezo on HackKey.

// ── WS2812 (one data pin) ──────────────────────────────
// Function            GPIO
// SD chip select      10
// SD MOSI             11
// SD clock            12
// SD MISO             13
// WS2812 data         45
#define PIN_WS2812              45
#define PIN_STATUS_LED            PIN_WS2812
#define STATUS_LED_COUNT          1       // one Wi-Fi RGB LED, the only status LED
// Wi-Fi status is this single LED. There is no second data pin.
#define PIN_RGB_WIFI            PIN_WS2812
#define RGB_WIFI_COUNT          0

#define RGB_USE_GRB             1       // 1=GRB (most WS2812), 0=RGB

// ── SD Card (SPI) ────────────────────────────────────────
#define PIN_SD_CS               10
#define PIN_SD_MOSI             11
#define PIN_SD_CLK              12
#define PIN_SD_MISO             13

// ── Power ────────────────────────────────────────────────
#define USB_POWER_ONLY          1

// ── HackKey Wi-Fi bring-up ─────────────────────────────
// Start Wi-Fi before RGB and SD. Keep LEDs off until AP is stable.
#define WIFI_PERIPHERAL_DELAY_MS  3000
#define SD_SCAN_DELAY_MS          8000
#define BOOT_LONG_PRESS_MS      1500
#define BOOT_DOUBLE_TAP_MS      400
#define BOOT_SAFE_MODE_MS       5000
