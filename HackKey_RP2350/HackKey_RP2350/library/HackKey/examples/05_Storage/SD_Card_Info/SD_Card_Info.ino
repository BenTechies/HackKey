/*
 * HackKey release 1.0.0 example
 * -------------------------------------------------------------------------
 * FEATURE: SD card info
 * FULL FIRMWARE: Settings -> Storage (Full Mode)
 *
 * WHAT IT DOES:
 * Mounts microSD over SPI and lists root directory.
 *
 * BEFORE UPLOAD (Arduino IDE -> Tools):
 *   Board ................ Raspberry Pi Pico 2
 *   USB Stack ............ Pico SDK
 *
 * HOW TO RUN:
 *   1. File -> Examples -> HackKey -> (this sketch's folder)
 *   2. No edits required for first test.
 *   3. Upload and open Serial Monitor @ 115200 baud
 *   4. Insert FAT32 card; read size and file list on Serial.
 *
 * LIBRARIES: HackKey, SD, SPI
 * INDEX: library/HackKey/EXAMPLES.md | docs/CUSTOM_DEVELOPMENT.md
 */

#include <HackKey.h>
#include <SPI.h>
#include <SD.h>

// setup() - board init, Serial, peripherals
void setup() {
  Serial.begin(115200);
  delay(800);

  Serial.println();
  Serial.println("HackKey — SD Card Info");

  StatusRgb.begin(40);
  HackKeySdSpiBegin();

  if (!SD.begin(PIN_SD_CS)) {
    Serial.println("ERROR: SD mount failed. Check card + FAT32 format.");
    StatusRgb.setPattern(StatusPattern::Error);
    return;
  }

  Serial.printf("Size: %llu MB\n", SD.size64() / (1024ULL * 1024ULL));

  File root = SD.open("/");
  if (!root) {
    Serial.println("Cannot open root");
    return;
  }

  Serial.println("Root listing:");
  while (true) {
    File entry = root.openNextFile();
    if (!entry) break;
    Serial.printf("  %s%s  %u bytes\n",
                  entry.name(),
                  entry.isDirectory() ? "/" : "",
                  (unsigned)entry.size());
    entry.close();
  }
  root.close();

  StatusRgb.setPattern(StatusPattern::Success);
  Serial.println("Done.");
}

// loop() - keep calling Hal*.update() here
void loop() {
  StatusRgb.update();
  delay(20);
}
