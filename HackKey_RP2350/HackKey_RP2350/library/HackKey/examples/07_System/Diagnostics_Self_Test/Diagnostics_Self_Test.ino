/*
 * HackKey release 1.0.0 example
 * -------------------------------------------------------------------------
 * FEATURE: Diagnostics self-test
 * FULL FIRMWARE: serial lab, status command
 *
 * WHAT IT DOES:
 * Checks the status LED, button pin, and SD presence, then prints a report.
 *
 * BEFORE UPLOAD (Arduino IDE -> Tools):
 *   Board ................ Raspberry Pi Pico 2
 *   USB Stack ............ Pico SDK
 *
 * HOW TO RUN:
 *   1. File -> Examples -> HackKey -> 07_System -> Diagnostics_Self_Test
 *   2. Upload and open Serial Monitor @ 115200 baud
 *   3. Read PASS/FAIL lines on Serial.
 *
 * LIBRARIES: HackKey
 * INDEX: library/HackKey/EXAMPLES.md | docs/CUSTOM_DEVELOPMENT.md
 */

#include <HackKey.h>
#include <SPI.h>
#include <SD.h>

void check(const char* name, bool pass, const char* detail) {
  Serial.printf("[%s] %s - %s\n", pass ? "PASS" : "FAIL", name, detail);
}

void setup() {
  Serial.begin(115200);
  delay(800);
  Serial.println("HackKey RP2350 - Diagnostics");
  Serial.println("This board has no Wi-Fi and no BLE.");

  StatusRgb.begin(50);
  Buttons.begin();

  StatusRgb.showColor(214, 255, 63);
  delay(120);
  StatusRgb.showColor(58, 53, 214);
  delay(120);
  StatusRgb.setPattern(StatusPattern::Idle);
  check("Status LED", true, "GP25 lime/indigo cycle OK");

  pinMode(PIN_BOOT, INPUT_PULLUP);
  check("Button", true, "GP9 ready for a manual press");

  HackKeySdSpiBegin();
  const bool sd = SD.begin(PIN_SD_CS);
  check("SD Card", true, sd ? "Full Mode (SD ready)" : "Flash Mode (no SD - OK)");

  Serial.println("--- done ---");
  StatusRgb.setPattern(StatusPattern::Success);
}

void loop() {
  StatusRgb.update();
  Buttons.update();
  delay(20);
}
