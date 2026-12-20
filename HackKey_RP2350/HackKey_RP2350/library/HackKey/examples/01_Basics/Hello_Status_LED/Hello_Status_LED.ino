/*
 * HackKey release 1.0.0 example
 * -------------------------------------------------------------------------
 * FEATURE: Hello status LED
 * FULL FIRMWARE: Status colors on Signal Desk
 *
 * WHAT IT DOES:
 * Cycles Idle, Scanning, Success, Error, Full/Flash mode colors on the one WS2812 (GP25).
 *
 * BEFORE UPLOAD (Arduino IDE -> Tools):
 *   Board ................ Raspberry Pi Pico 2
 *   USB Stack ............ Pico SDK
 *
 * HOW TO RUN:
 *   1. File -> Examples -> HackKey -> (this sketch's folder)
 *   2. No edits required for first test.
 *   3. Upload and open Serial Monitor @ 115200 baud
 *   4. Watch the LED; pattern names print every 3 seconds.
 *
 * LIBRARIES: HackKey
 * INDEX: library/HackKey/EXAMPLES.md | docs/CUSTOM_DEVELOPMENT.md
 */

#include <HackKey.h>

// setup() - board init, Serial, peripherals
void setup() {
  Serial.begin(115200);
  delay(800);

  Serial.println();
  Serial.println("HackKey — Hello status LED");
  Serial.println("LED patterns will cycle every 3 seconds.");

  StatusRgb.begin(60);
  StatusRgb.setPattern(StatusPattern::BootAnim);
}

// loop() - keep calling Hal*.update() here
void loop() {
  static uint32_t lastSwitch = 0;
  static uint8_t step = 0;
  const StatusPattern patterns[] = {
    StatusPattern::Idle,
    StatusPattern::Scanning,
    StatusPattern::Success,
    StatusPattern::Error,
    StatusPattern::FullMode,
    StatusPattern::FlashMode
  };
  const char* names[] = {
    "Idle", "Scanning", "Success", "Error", "FullMode", "FlashMode"
  };

  StatusRgb.update();

  if (millis() - lastSwitch > 3000) {
    lastSwitch = millis();
    StatusRgb.setPattern(patterns[step]);
    Serial.printf("Pattern: %s\n", names[step]);
    step = (step + 1) % 6;
  }
}
