/*
 * HackKey release 1.0.0 example
 * -------------------------------------------------------------------------
 * FEATURE: USB HID media keys
 * FULL FIRMWARE: serial lab
 *
 * WHAT IT DOES:
 * Sends volume and play media keys.
 *
 * BEFORE UPLOAD (Arduino IDE -> Tools):
 *   Board ................ Raspberry Pi Pico 2
 *   USB Stack ............ Pico SDK
 *
 * HOW TO RUN:
 *   1. File -> Examples -> HackKey -> 05_USB_HID -> HID_Media_Keys
 *   2. Upload and open Serial Monitor @ 115200 baud
 *   3. Focus a media app on the host PC.
 *
 * LIBRARIES: Keyboard
 * INDEX: library/HackKey/EXAMPLES.md | docs/CUSTOM_DEVELOPMENT.md
 * ETHICS: Media keys go only to the PC this cable or dongle is plugged into.
 */

#include <Keyboard.h>

void setup() {
  Serial.begin(115200);
  delay(800);
  Serial.println("HackKey RP2350 - HID Media Keys");
  Keyboard.begin();
  Serial.println("m=mute  u=vol+  d=vol-  p=play/pause  n=next  b=prev");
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
    case 'm': Keyboard.consumerPress(KEY_MUTE); break;
    case 'u': Keyboard.consumerPress(KEY_VOLUME_INCREMENT); break;
    case 'd': Keyboard.consumerPress(KEY_VOLUME_DECREMENT); break;
    case 'p': Keyboard.consumerPress(KEY_PLAY_PAUSE); break;
    case 'n': Keyboard.consumerPress(KEY_SCAN_NEXT); break;
    case 'b': Keyboard.consumerPress(KEY_SCAN_PREVIOUS); break;
    default: return;
  }
  delay(50);
  Keyboard.consumerRelease();
  Serial.printf("Sent media key '%c'\n", c);
}
