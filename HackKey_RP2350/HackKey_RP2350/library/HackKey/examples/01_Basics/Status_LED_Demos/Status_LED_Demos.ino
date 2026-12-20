/*
 * HackKey release 1.0.0 example
 * -------------------------------------------------------------------------
 * FEATURE: status LED demos
 * FULL FIRMWARE: Signal Desk status LED page
 *
 * WHAT IT DOES:
 * Plays each demo id on the single WS2812. Chase-style ids blink or hold a steady color.
 *
 * BEFORE UPLOAD (Arduino IDE -> Tools):
 *   Board ................ Raspberry Pi Pico 2
 *   USB Stack ............ Pico SDK
 *
 * HOW TO RUN:
 *   1. File -> Examples -> HackKey -> (this sketch's folder)
 *   2. No edits required for first test.
 *   3. Upload and open Serial Monitor @ 115200 baud
 *   4. Let the loop cycle; demos repeat forever.
 *
 * LIBRARIES: HackKey
 * INDEX: library/HackKey/EXAMPLES.md | docs/CUSTOM_DEVELOPMENT.md
 */

#include <HackKey.h>

// setup() - board init, Serial, peripherals
void setup() {
  Serial.begin(115200);
  delay(800);
  Serial.println("HackKey — status LED demos (Signal Desk: status LED)");
  StatusRgb.begin(70);
}

// loop() - keep calling Hal*.update() here
void loop() {
  for (uint8_t id = 1; id <= 12; id++) {
    Serial.printf("Demo pattern %u\n", id);
    StatusRgb.startDemo(id, 0, 120, 255);
    uint32_t start = millis();
    while (millis() - start < 3500) {
      StatusRgb.update();
      delay(10);
    }
    StatusRgb.stopDemo();
  }
  Serial.println("--- repeat ---");
}
