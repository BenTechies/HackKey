/*
 * HackKey release 1.0.0 example
 * -------------------------------------------------------------------------
 * FEATURE: USB HID mouse
 * FULL FIRMWARE: serial lab
 *
 * WHAT IT DOES:
 * Moves and clicks the host mouse from Serial commands.
 *
 * BEFORE UPLOAD (Arduino IDE -> Tools):
 *   Board ................ Raspberry Pi Pico 2
 *   USB Stack ............ Pico SDK
 *
 * HOW TO RUN:
 *   1. File -> Examples -> HackKey -> 05_USB_HID -> HID_Mouse_Control
 *   2. Upload and open Serial Monitor @ 115200 baud
 *   3. Send w/a/s/d to move, l/r/m to click.
 *
 * LIBRARIES: Mouse
 * INDEX: library/HackKey/EXAMPLES.md | docs/CUSTOM_DEVELOPMENT.md
 * ETHICS: Mouse reports go only to the PC this cable or dongle is plugged into.
 */

#include <Mouse.h>

void setup() {
  Serial.begin(115200);
  delay(800);
  Serial.println("HackKey RP2350 - HID Mouse");
  Mouse.begin();
  Serial.println("w/a/s/d move | l/r/m click");
}

void loop() {
  if (!Serial.available()) {
    return;
  }
  const char c = static_cast<char>(Serial.read());
  while (Serial.available()) {
    Serial.read();
  }
  switch (c) {
    case 'w': Mouse.move(0, -20); break;
    case 's': Mouse.move(0, 20); break;
    case 'a': Mouse.move(-20, 0); break;
    case 'd': Mouse.move(20, 0); break;
    case 'l': Mouse.click(MOUSE_LEFT); break;
    case 'r': Mouse.click(MOUSE_RIGHT); break;
    case 'm': Mouse.click(MOUSE_MIDDLE); break;
    default: return;
  }
  Serial.printf("mouse '%c'\n", c);
}
