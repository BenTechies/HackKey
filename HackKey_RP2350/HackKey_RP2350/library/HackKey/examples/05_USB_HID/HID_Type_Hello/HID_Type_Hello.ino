/*
 * HackKey release 1.0.0 example
 * -------------------------------------------------------------------------
 * FEATURE: USB HID type hello
 * FULL FIRMWARE: serial lab, hid command
 *
 * WHAT IT DOES:
 * Types a short message into the focused PC window via USB keyboard.
 *
 * BEFORE UPLOAD (Arduino IDE -> Tools):
 *   Board ................ Raspberry Pi Pico 2
 *   USB Stack ............ Pico SDK
 *
 * HOW TO RUN:
 *   1. File -> Examples -> HackKey -> 05_USB_HID -> HID_Type_Hello
 *   2. Upload and open Serial Monitor @ 115200 baud
 *   3. Focus Notepad before the countdown ends.
 *
 * LIBRARIES: Keyboard
 * INDEX: library/HackKey/EXAMPLES.md | docs/CUSTOM_DEVELOPMENT.md
 * ETHICS: Types only on the PC this cable or dongle is plugged into.
 */

#include <Keyboard.h>

void setup() {
  Serial.begin(115200);
  delay(800);

  Serial.println();
  Serial.println("HackKey RP2350 - USB HID Type Hello");

  Keyboard.begin();

  Serial.println("Focus a text editor on the PC...");
  for (int i = 5; i > 0; i--) {
    Serial.printf("Typing in %d...\n", i);
    delay(1000);
  }

  Keyboard.print("Hello from HackKey!");
  Keyboard.write(KEY_RETURN);
  Serial.println("Done.");
}

void loop() {
  delay(1000);
}
