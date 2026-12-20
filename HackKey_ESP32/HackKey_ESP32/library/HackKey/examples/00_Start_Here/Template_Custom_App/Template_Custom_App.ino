/*
 * HackKey release 1.0.0 example
 * -------------------------------------------------------------------------
 * FEATURE: Template - build your own app
 * FULL FIRMWARE: Starting point instead of full HackKey_ESP32.ino firmware
 *
 * WHAT IT DOES:
 * Minimal loop: one Wi-Fi LED, BOOT, and an optional soft AP.
 *
 * BEFORE UPLOAD (Arduino IDE -> Tools):
 *   Board ................ ESP32S3 Dev Module
 *   USB CDC On Boot ...... Enabled
 *
 * HOW TO RUN:
 *   1. File -> Examples -> HackKey -> (this sketch's folder)
 *   2. Edit constants marked EDIT ME at top of file.
 *   3. Upload and open Serial Monitor @ 115200 baud
 *   4. Fork this sketch; delete features you do not need.
 *
 * LIBRARIES: HackKey, WiFi (optional AP)
 * INDEX: library/HackKey/EXAMPLES.md | docs/CUSTOM_DEVELOPMENT.md
 */

#include <HackKey.h>

// ── EDIT ME ────────────────────────────────────────────
static const char* kOwnerName = "Your Name";
static const bool kUseWifiAp = false;
static const char* kApSsid = "HackKey-MyApp";
static const char* kApPass = "keylab2026";
// ──────────────────────────────────────────────────────

#include <WiFi.h>

void setup() {
  Serial.begin(115200);
  delay(800);
  Serial.println();
  Serial.println("HackKey - Template Custom App");
  Serial.printf("Owner: %s\n", kOwnerName);
  Serial.println("Fork this sketch to build your field demo.");

  StatusRgb.begin(55);
  Buttons.begin();
  WifiLed.begin(40);
  StatusRgb.setPattern(StatusPattern::BootAnim);

  if (kUseWifiAp) {
    WiFi.mode(WIFI_AP);
    WiFi.softAP(kApSsid, kApPass);
    Serial.printf("AP %s -> http://%s\n", kApSsid, WiFi.softAPIP().toString().c_str());
    WifiLed.setState(WifiLedState::ApActive);
  }

  delay(600);
  StatusRgb.setPattern(StatusPattern::Idle);
  Serial.println("Ready. Short BOOT = status blink.");
}

void loop() {
  StatusRgb.update();
  WifiLed.update();
  Buttons.update();

  if (Buttons.consumeGesture() == ButtonGesture::Short) {
    Serial.println("[app] BOOT short press");
    StatusRgb.setPattern(StatusPattern::Scanning);
    delay(400);
    StatusRgb.setPattern(StatusPattern::Idle);
  }
}
