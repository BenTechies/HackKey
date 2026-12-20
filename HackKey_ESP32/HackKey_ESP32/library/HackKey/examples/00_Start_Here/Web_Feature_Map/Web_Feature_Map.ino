/*
 * HackKey release 1.0.0 example
 * -------------------------------------------------------------------------
 * FEATURE: Web feature map (Serial cheat sheet)
 * FULL FIRMWARE: Overview of all Key Console pages
 *
 * WHAT IT DOES:
 * Prints every dashboard area and matching example folder on USB Serial.
 *
 * BEFORE UPLOAD (Arduino IDE -> Tools):
 *   Board ................ ESP32S3 Dev Module
 *   USB CDC On Boot ...... Enabled
 *
 * HOW TO RUN:
 *   1. File -> Examples -> HackKey -> (this sketch's folder)
 *   2. No edits required for first test.
 *   3. Upload and open Serial Monitor @ 115200 baud
 *   4. Read the map, then open the folder you need in File -> Examples -> HackKey.
 *
 * LIBRARIES: HackKey
 * INDEX: library/HackKey/EXAMPLES.md | docs/CUSTOM_DEVELOPMENT.md
 */

#include <HackKey.h>

static void section(const char* title) {
  Serial.println();
  Serial.println(title);
}

// setup() - board init, Serial, peripherals
void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println();
  Serial.println("=== HackKey 1.0.0 — web → Arduino examples ===");
  Serial.println("File -> Examples -> HackKey -> (folder below)");
  Serial.println("Full table: library/HackKey/EXAMPLES.md");

  section("-- 01_Basics (Wi-Fi LED, button) --");
  Serial.println("Hello_Status_LED, Status_LED_Control, Status_LED_Demos");
  Serial.println("WiFi_Status_LED, Status_LED_And_Button, BOOT_Button");

  section("-- 03_WiFi (Karma, capture, portals) --");
  Serial.println("Scanner, Connect_STA, Access_Point, Captive_Portal");
  Serial.println("Beacon_Lab, EvilTwin_Sim, Training_Portal");
  Serial.println("Probe_Sniff, Deauth_Demo, Karma_Lab, EAPOL_Capture");

  section("-- 04_BLE --");
  Serial.println("Scanner, Advertise");

  section("-- 05_USB_HID (TinyUSB) --");
  Serial.println("SD_Autotype, SD_Run_Script, Keep_Awake");
  Serial.println("Type_Hello, Open_Website, Apps_And_Lock");
  Serial.println("Media_Keys, Mouse_Control, Key_Press");
  Serial.println("Ducky_Scripts, Desk_Remote, OS_Menu");

  section("-- 05_Storage --");
  Serial.println("SD_Card_Info, SD_Lab_Folders");

  section("-- 06_RealLife --");
  Serial.println("Desk_Status_Light");

  section("-- 07_System --");
  Serial.println("Diagnostics_Self_Test, Activity_Log_Demo, Factory_Reset");

  section("-- Build your own --");
  Serial.println("00_Start_Here/Template_Custom_App");
  Serial.println("Guide: HackKey_ESP32/docs/CUSTOM_DEVELOPMENT.md");

  StatusRgb.begin(40);
  StatusRgb.setPattern(StatusPattern::Success);
}

// loop() - keep calling Hal*.update() here
void loop() {
  StatusRgb.update();
  delay(20);
}
