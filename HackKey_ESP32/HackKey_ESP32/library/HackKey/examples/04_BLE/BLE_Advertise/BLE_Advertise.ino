/*
 * HackKey release 1.0.0 example
 * -------------------------------------------------------------------------
 * FEATURE: BLE advertise
 * FULL FIRMWARE: /ble Advertise
 *
 * WHAT IT DOES:
 * Advertises a custom BLE name from the HackKey.
 *
 * BEFORE UPLOAD (Arduino IDE -> Tools):
 *   Board ................ ESP32S3 Dev Module
 *   USB CDC On Boot ...... Enabled
 *
 * HOW TO RUN:
 *   1. File -> Examples -> HackKey -> (this sketch's folder)
 *   2. Edit constants marked EDIT ME at top of file.
 *   3. Upload and open Serial Monitor @ 115200 baud
 *   4. Use nRF Connect on phone to see the device.
 *
 * LIBRARIES: HackKey, BLE
 * INDEX: library/HackKey/EXAMPLES.md | docs/CUSTOM_DEVELOPMENT.md
 */

#include <HackKey.h>

static const char* kName = "HackKey-Demo";

// setup() - board init, Serial, peripherals
void setup() {
  Serial.begin(115200);
  delay(800);

  Serial.println();
  Serial.println("HackKey — BLE Advertise");

  StatusRgb.begin(40);
  if (!Ble.startAdvertising(kName)) {
    Serial.println("ERROR: BLE advertise failed");
    StatusRgb.setPattern(StatusPattern::Error);
    return;
  }

  Serial.printf("Advertising as \"%s\" — open a BLE scanner app.\n", kName);
  StatusRgb.setPattern(StatusPattern::Success);
}

// loop() - keep calling Hal*.update() here
void loop() {
  StatusRgb.update();
  delay(20);
}
