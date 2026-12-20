/*
 * HackKey release 1.0.0 example
 * -------------------------------------------------------------------------
 * FEATURE: Serial line to USB keyboard
 * FULL FIRMWARE: Keys page and Line page
 *
 * WHAT IT DOES:
 * With the HackKey cable or dongle plugged into the host, type a line in
 * Serial Monitor. The board types that same line on the PC and presses Enter.
 *
 * BEFORE UPLOAD (Arduino IDE -> Tools):
 *   Board ................ ESP32S3 Dev Module
 *   USB CDC On Boot ...... Enabled
 *   USB Mode ............. USB-OTG (TinyUSB)
 *
 * HOW TO RUN:
 *   1. File -> Examples -> HackKey -> 05_USB_HID -> HID_Serial_Bridge
 *   2. Upload and open Serial Monitor @ 115200 baud
 *   3. Set line ending to Newline
 *   4. Focus a text field on the host, then send a line from Serial Monitor
 *
 * LIBRARIES: HackKey
 * INDEX: library/HackKey/EXAMPLES.md | docs/CUSTOM_DEVELOPMENT.md
 * ETHICS: Types only on the PC this cable or dongle is plugged into.
 */

#include <HackKey.h>
#include <HackKeyUsb.h>

static char gLine[96];
static size_t gLen = 0;

void setup() {
  Serial.begin(115200);
  delay(800);
  Serial.println();
  Serial.println("HackKey — serial to USB keyboard");
  Serial.println("Focus a text field, then send a line from Serial Monitor.");

  UsbHid.begin();
  StatusRgb.begin(40);
  StatusRgb.setPattern(StatusPattern::Idle);
}

void typeBufferedLine() {
  gLine[gLen] = '\0';
  if (gLen == 0) {
    return;
  }
  StatusRgb.setPattern(StatusPattern::Scanning);
  Host.typeLine(gLine);
  StatusRgb.setPattern(StatusPattern::Success);
  Serial.printf("Typed: %s\n", gLine);
  gLen = 0;
  delay(250);
  StatusRgb.setPattern(StatusPattern::Idle);
}

void loop() {
  StatusRgb.update();

  while (Serial.available()) {
    const char c = static_cast<char>(Serial.read());
    if (c == '\r') {
      continue;
    }
    if (c == '\n') {
      typeBufferedLine();
      continue;
    }
    if (gLen + 1 < sizeof(gLine)) {
      gLine[gLen++] = c;
    }
  }
}
