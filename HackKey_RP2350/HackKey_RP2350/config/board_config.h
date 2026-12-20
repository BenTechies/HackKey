#pragma once

#define FIRMWARE_VERSION        "1.0.0"
#define HACKKEY_BOARD_NAME      "HackKey RP2350"
#define HACKKEY_BOARD_MCU       "RP2350"

#ifndef PIN_BOOT
#define PIN_BOOT                9
#endif
#ifndef PIN_STATUS_LED
#define PIN_STATUS_LED          25
#endif
#ifndef PIN_SD_MISO
#define PIN_SD_MISO             16
#endif
#ifndef PIN_SD_CS
#define PIN_SD_CS               17
#endif
#ifndef PIN_SD_CLK
#define PIN_SD_CLK              18
#endif
#ifndef PIN_SD_MOSI
#define PIN_SD_MOSI             19
#endif

#ifndef RGB_USE_GRB
#define RGB_USE_GRB             1
#endif
