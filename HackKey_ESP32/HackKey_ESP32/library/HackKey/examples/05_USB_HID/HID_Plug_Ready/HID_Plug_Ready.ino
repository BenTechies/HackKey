/*
 * HackKey release 1.0.0 example
 * -------------------------------------------------------------------------
 * FEATURE: USB plug-in ready check
 * FULL FIRMWARE: Keys page, USB HID ready
 *
 * WHAT IT DOES:
 * Plug the HackKey cable or dongle into the host PC. The sketch starts USB HID,
 * lights the status LED, and prints when the host can see the keyboard.
 * It sends no keystrokes.
 *
 * BEFORE UPLOAD (Arduino IDE -> Tools):
 *   Board ................ ESP32S3 Dev Module
 *   USB CDC On Boot ...... Enabled
 *   USB Mode ............. USB-OTG (TinyUSB)
 *
 * HOW TO RUN:
 *   1. File -> Examples -> HackKey -> 05_USB_HID -> HID_Plug_Ready
 *   2. Upload, then open Serial Monitor @ 115200 baud
 *   3. Confirm the host lists a USB keyboard and the LED turns green
 *
 * LIBRARIES: HackKey
 * INDEX: library/HackKey/EXAMPLES.md | docs/CUSTOM_DEVELOPMENT.md
 * ETHICS: Use only on a PC you own or may test.
 */

#include <HackKey.h>
#include <HackKeyUsb.h>

void setup() {
  Serial.begin(115200);
  delay(800);
  Serial.println();
  Serial.println("HackKey — USB plug-in ready");
  Serial.println("Cable or dongle form. No keys are sent.");

  UsbHid.begin();
  StatusRgb.begin(40);
  StatusRgb.setPattern(UsbHid.isReady() ? StatusPattern::Success : StatusPattern::Error);

  if (UsbHid.isReady()) {
    Serial.println("USB HID is ready. The host should list a keyboard.");
  } else {
    Serial.println("USB HID did not start. Check USB Mode = USB-OTG (TinyUSB).");
  }
}

void loop() {
  StatusRgb.update();
  delay(20);
}
