/*
 * HackKey release 1.0.0 example
 * -------------------------------------------------------------------------
 * FEATURE: Serial feature map
 * FULL FIRMWARE: Overview of the RP2350 serial lab
 *
 * WHAT IT DOES:
 * Prints every serial-lab area and matching example folder on USB Serial.
 *
 * BEFORE UPLOAD (Arduino IDE -> Tools):
 *   Board ................ Raspberry Pi Pico 2
 *   USB Stack ............ Pico SDK
 *
 * HOW TO RUN:
 *   1. File -> Examples -> HackKey -> 00_Start_Here -> Web_Feature_Map
 *   2. Upload and open Serial Monitor @ 115200 baud
 *
 * LIBRARIES: HackKey
 * INDEX: library/HackKey/EXAMPLES.md | docs/CUSTOM_DEVELOPMENT.md
 */

#include <HackKey.h>

static void section(const char* title) {
  Serial.println();
  Serial.println(title);
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println();
  Serial.println("=== HackKey RP2350 1.0.0 - serial lab to Arduino examples ===");
  Serial.println("File -> Examples -> HackKey -> (folder below)");
  Serial.println("This board has no Wi-Fi and no BLE.");
  Serial.println("Full table: library/HackKey/EXAMPLES.md");

  section("-- 01_Basics (status LED, button) --");
  Serial.println("Hello_Status_LED, Status_LED_Control, Status_LED_Demos");
  Serial.println("Status_LED_And_Button, BOOT_Button");

  section("-- 05_USB_HID --");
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
  Serial.println("Guide: HackKey_RP2350/docs");

  StatusRgb.begin(40);
  StatusRgb.setPattern(StatusPattern::Success);
}

void loop() {
  StatusRgb.update();
  delay(20);
}
