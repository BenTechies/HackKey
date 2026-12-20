/*
 * HackKey release 1.0.0 example
 * -------------------------------------------------------------------------
 * FEATURE: USB HID key press
 * FULL FIRMWARE: serial lab
 *
 * WHAT IT DOES:
 * Sends individual key down/up codes.
 *
 * BEFORE UPLOAD (Arduino IDE -> Tools):
 *   Board ................ Raspberry Pi Pico 2
 *   USB Stack ............ Pico SDK
 *
 * HOW TO RUN:
 *   1. File -> Examples -> HackKey -> 05_USB_HID -> HID_Key_Press
 *   2. Upload and open Serial Monitor @ 115200 baud
 *   3. Focus a text field on the PC, then send a command.
 *
 * LIBRARIES: Keyboard
 * INDEX: library/HackKey/EXAMPLES.md | docs/CUSTOM_DEVELOPMENT.md
 * ETHICS: Keys go only to the PC this cable or dongle is plugged into.
 */

#include <Keyboard.h>

void setup() {
  Serial.begin(115200);
  delay(800);
  Serial.println("HackKey RP2350 - HID Key Press");
  Keyboard.begin();
  Serial.println("t=tab e=enter x=esc b=backspace d=Delete");
  Serial.println("arrows: i=up k=down j=left l=right  space=sp");
}

void loop() {
  if (!Serial.available()) {
    return;
  }
  String line = Serial.readStringUntil('\n');
  line.trim();
  if (line == "t") Keyboard.write(KEY_TAB);
  else if (line == "e") Keyboard.write(KEY_RETURN);
  else if (line == "x") Keyboard.write(KEY_ESC);
  else if (line == "b") Keyboard.write(KEY_BACKSPACE);
  else if (line == "d") Keyboard.write(KEY_DELETE);
  else if (line == "i") Keyboard.write(KEY_UP_ARROW);
  else if (line == "k") Keyboard.write(KEY_DOWN_ARROW);
  else if (line == "j") Keyboard.write(KEY_LEFT_ARROW);
  else if (line == "l") Keyboard.write(KEY_RIGHT_ARROW);
  else if (line == "sp") Keyboard.write(' ');
  else {
    Serial.println("Unknown");
    return;
  }
  Serial.printf("Sent: %s\n", line.c_str());
}
