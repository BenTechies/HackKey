/*
 * HackKey release 1.0.0 example
 * -------------------------------------------------------------------------
 * FEATURE: SD lab folders
 * FULL FIRMWARE: Settings -> Storage export paths
 *
 * WHAT IT DOES:
 * Creates /logs, /payloads, /hid, and /ducky on the SD card.
 *
 * BEFORE UPLOAD (Arduino IDE -> Tools):
 *   Board ................ Raspberry Pi Pico 2
 *   USB Stack ............ Pico SDK
 *
 * HOW TO RUN:
 *   1. File -> Examples -> HackKey -> (this sketch's folder)
 *   2. No edits required for first test.
 *   3. Upload and open Serial Monitor @ 115200 baud
 *   4. Run once per new card before Full Mode exports.
 *
 * LIBRARIES: HackKey, SD, SPI
 * INDEX: library/HackKey/EXAMPLES.md | docs/CUSTOM_DEVELOPMENT.md
 */

#include <HackKey.h>
#include <SPI.h>
#include <SD.h>

static const char* kFolders[] = {
    "/config",
    "/logs",
    "/payloads",
    "/hid",
    "/ducky",
};

// setup() - board init, Serial, peripherals
void setup() {
  Serial.begin(115200);
  delay(800);
  Serial.println();
  Serial.println("HackKey — SD Lab Folders (matches firmware STORAGE.md)");

  StatusRgb.begin(40);
  HackKeySdSpiBegin();

  if (!SD.begin(PIN_SD_CS)) {
    Serial.println("ERROR: SD mount failed.");
    StatusRgb.setPattern(StatusPattern::Error);
    return;
  }

  Serial.println("Creating folders:");
  for (const char* path : kFolders) {
    if (!SD.exists(path)) {
      if (SD.mkdir(path)) {
        Serial.printf("  + %s\n", path);
      } else {
        Serial.printf("  ! failed %s\n", path);
      }
    } else {
      Serial.printf("  = %s (exists)\n", path);
    }
  }

  StatusRgb.setPattern(StatusPattern::FullMode);
  Serial.println("Ready for Full Mode exports from firmware or your own sketches.");
}

// loop() - keep calling Hal*.update() here
void loop() {
  StatusRgb.update();
  delay(50);
}
