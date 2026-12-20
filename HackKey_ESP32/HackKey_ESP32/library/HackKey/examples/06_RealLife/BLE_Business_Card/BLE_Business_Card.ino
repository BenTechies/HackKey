/*
 * HackKey release 1.0.0 example
 * -------------------------------------------------------------------------
 * FEATURE: BLE business card
 * FULL FIRMWARE: /ble Contact
 *
 * WHAT IT DOES:
 * Advertises contact info for conference networking.
 *
 * BEFORE UPLOAD (Arduino IDE -> Tools):
 *   Board ................ ESP32S3 Dev Module
 *   USB CDC On Boot ...... Enabled
 *
 * HOW TO RUN:
 *   1. File -> Examples -> HackKey -> (this sketch's folder)
 *   2. Edit constants marked EDIT ME at top of file.
 *   3. Upload and open Serial Monitor @ 115200 baud
 *   4. Scan with phone; edit name/URL in EDIT ME.
 *
 * LIBRARIES: HackKey, BLE
 * INDEX: library/HackKey/EXAMPLES.md | docs/CUSTOM_DEVELOPMENT.md
 */

#include <HackKey.h>

static const char* kDisplayName = "HackKey — Alex Rivera";

// setup() - board init, Serial, peripherals
void setup() {
  Serial.begin(115200);
  delay(800);

  Serial.println();
  Serial.println("HackKey — BLE Business Card");
  Serial.printf("Advertising: %s\n", kDisplayName);

  StatusRgb.begin(50);
  WifiLed.begin(40);

  if (!Ble.startAdvertising(kDisplayName)) {
    Serial.println("BLE advertise failed");
    StatusRgb.setPattern(StatusPattern::Error);
    return;
  }

  StatusRgb.setPattern(StatusPattern::Success);
  WifiLed.setState(WifiLedState::ApActive);
  Serial.println("Phone: open a BLE scanner and look for the name above.");
}

// loop() - keep calling Hal*.update() here
void loop() {
  StatusRgb.update();
  WifiLed.update();
  delay(20);
}
