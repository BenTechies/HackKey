/*
 * HackKey release 1.0.0 example
 * -------------------------------------------------------------------------
 * FEATURE: USB HID open website
 * FULL FIRMWARE: serial lab, site command
 *
 * WHAT IT DOES:
 * Opens the browser and navigates to a URL using keyboard shortcuts.
 *
 * BEFORE UPLOAD (Arduino IDE -> Tools):
 *   Board ................ Raspberry Pi Pico 2
 *   USB Stack ............ Pico SDK
 *
 * HOW TO RUN:
 *   1. File -> Examples -> HackKey -> 05_USB_HID -> HID_Open_Website
 *   2. Edit kUrl if needed.
 *   3. Upload and open Serial Monitor @ 115200 baud
 *   4. Leave the desktop ready before the countdown ends.
 *
 * LIBRARIES: Keyboard
 * INDEX: library/HackKey/EXAMPLES.md | docs/CUSTOM_DEVELOPMENT.md
 * ETHICS: Opens a page only on the PC this cable or dongle is plugged into.
 */

#include <Keyboard.h>

static const char* kUrl = "https://bentechies.github.io/HackKey/";
enum class TargetOs { Windows, Mac, Linux };
static const TargetOs kOs = TargetOs::Windows;  // EDIT ME

void openLauncher() {
  delay(400);
  if (kOs == TargetOs::Windows) {
    Keyboard.press(KEY_LEFT_GUI);
    Keyboard.press('r');
    Keyboard.releaseAll();
  } else if (kOs == TargetOs::Mac) {
    Keyboard.press(KEY_LEFT_GUI);
    Keyboard.press(' ');
    Keyboard.releaseAll();
  } else {
    Keyboard.press(KEY_LEFT_ALT);
    Keyboard.press(KEY_F2);
    Keyboard.releaseAll();
  }
  delay(600);
}

void setup() {
  Serial.begin(115200);
  delay(800);
  Serial.println("HackKey RP2350 - HID Open Website");
  Keyboard.begin();
  for (int i = 5; i > 0; i--) {
    Serial.printf("Opening in %d...\n", i);
    delay(1000);
  }
  openLauncher();
  Keyboard.print(kUrl);
  Keyboard.write(KEY_RETURN);
  Serial.println("Done.");
}

void loop() {
  delay(1000);
}
