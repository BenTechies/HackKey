/*
 * HackKey release 1.0.0 example
 * -------------------------------------------------------------------------
 * FEATURE: Template - build your own app
 * FULL FIRMWARE: Starting point instead of full HackKey_RP2350.ino firmware
 *
 * WHAT IT DOES:
 * Minimal loop: one status LED and the GP9 button.
 *
 * BEFORE UPLOAD (Arduino IDE -> Tools):
 *   Board ................ Raspberry Pi Pico 2
 *   USB Stack ............ Pico SDK
 *
 * HOW TO RUN:
 *   1. File -> Examples -> HackKey -> 00_Start_Here -> Template_Custom_App
 *   2. Edit constants marked EDIT ME.
 *   3. Upload and open Serial Monitor @ 115200 baud
 *
 * LIBRARIES: HackKey
 * INDEX: library/HackKey/EXAMPLES.md | docs/CUSTOM_DEVELOPMENT.md
 */

#include <HackKey.h>

// EDIT ME
static const char* kOwnerName = "Your Name";

void setup() {
  Serial.begin(115200);
  delay(800);
  Serial.println();
  Serial.println("HackKey RP2350 - Template Custom App");
  Serial.printf("Owner: %s\n", kOwnerName);
  Serial.println("This board has no Wi-Fi and no BLE.");

  StatusRgb.begin(55);
  Buttons.begin();
  StatusRgb.setPattern(StatusPattern::BootAnim);
  delay(600);
  StatusRgb.setPattern(StatusPattern::Idle);
  Serial.println("Ready. Short button press = status blink.");
}

void loop() {
  StatusRgb.update();
  Buttons.update();

  if (Buttons.consumeGesture() == ButtonGesture::Short) {
    Serial.println("[app] button short press");
    StatusRgb.setPattern(StatusPattern::Scanning);
    delay(400);
    StatusRgb.setPattern(StatusPattern::Idle);
  }
}
