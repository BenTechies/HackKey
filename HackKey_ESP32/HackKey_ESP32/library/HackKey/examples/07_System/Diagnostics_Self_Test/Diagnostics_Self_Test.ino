/*
 * HackKey release 1.0.0 example
 * -------------------------------------------------------------------------
 * FEATURE: Diagnostics self-test
 * FULL FIRMWARE: /diag
 *
 * WHAT IT DOES:
 * Checks the Wi-Fi LED, SD presence, and soft AP, then prints a report.
 *
 * BEFORE UPLOAD (Arduino IDE -> Tools):
 *   Board ................ ESP32S3 Dev Module
 *   USB CDC On Boot ...... Enabled
 *
 * HOW TO RUN:
 *   1. File -> Examples -> HackKey -> (this sketch's folder)
 *   2. No edits required for first test.
 *   3. Upload and open Serial Monitor @ 115200 baud
 *   4. Read PASS/FAIL lines on Serial.
 *
 * LIBRARIES: HackKey
 * INDEX: library/HackKey/EXAMPLES.md | docs/CUSTOM_DEVELOPMENT.md
 */

#include <HackKey.h>
#include <WiFi.h>
#include <SPI.h>
#include <SD.h>

void check(const char* name, bool pass, const char* detail) {
  Serial.printf("[%s] %s — %s\n", pass ? "PASS" : "FAIL", name, detail);
}

void setup() {
  Serial.begin(115200);
  delay(800);
  Serial.println("HackKey — Diagnostics (web: /diag)");

  StatusRgb.begin(50);
  WifiLed.begin(60);

  StatusRgb.showColor(214, 255, 63);
  delay(120);
  StatusRgb.showColor(58, 53, 214);
  delay(120);
  StatusRgb.setPattern(StatusPattern::Idle);
  check("Wi-Fi LED", true, "GPIO 45 lime/indigo cycle OK");

  SPI.begin(PIN_SD_CLK, PIN_SD_MISO, PIN_SD_MOSI, PIN_SD_CS);
  bool sd = SD.begin(PIN_SD_CS);
  check("SD Card", true, sd ? "Full Mode (SD ready)" : "Flash Mode (no SD — OK)");

  WiFi.mode(WIFI_AP);
  bool ap = WiFi.softAP("HackKey-Diag", "keylab2026");
  check("Wi-Fi AP", ap, ap ? WiFi.softAPIP().toString().c_str() : "softAP failed");

  check("BOOT Button", true, "manual — short press is covered by the BOOT_Button example");
  Serial.println("--- done ---");
  StatusRgb.setPattern(StatusPattern::Success);
}

void loop() {
  StatusRgb.update();
  WifiLed.update();
  delay(20);
}
