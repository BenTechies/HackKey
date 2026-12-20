/*
 * HackKey release 1.0.0 example
 * -------------------------------------------------------------------------
 * FEATURE: Arm the USB cable or dongle before typing
 * FULL FIRMWARE: Keys page, BOOT arm
 *
 * WHAT IT DOES:
 * After plug-in the board stays silent. Hold BOOT to arm, then it types one
 * lab line into the focused window. This keeps a cable or dongle from typing
 * as soon as it is inserted.
 *
 * BEFORE UPLOAD (Arduino IDE -> Tools):
 *   Board ................ ESP32S3 Dev Module
 *   USB CDC On Boot ...... Enabled
 *   USB Mode ............. USB-OTG (TinyUSB)
 *
 * HOW TO RUN:
 *   1. File -> Examples -> HackKey -> 05_USB_HID -> HID_Arm_Then_Type
 *   2. Edit the EDIT ME line if you want different text
 *   3. Upload and open Serial Monitor @ 115200 baud
 *   4. Focus a text field on the host, then hold BOOT for 1 second
 *
 * LIBRARIES: HackKey
 * INDEX: library/HackKey/EXAMPLES.md | docs/CUSTOM_DEVELOPMENT.md
 * ETHICS: Types only on the PC this cable or dongle is plugged into.
 */

#include <HackKey.h>
#include <HackKeyUsb.h>

// EDIT ME
static const char* kLine = "HackKey USB link ready";

static bool gArmed = false;

void setup() {
  Serial.begin(115200);
  delay(800);
  Serial.println();
  Serial.println("HackKey — arm then type");
  Serial.println("Hold BOOT for 1 second to arm. Nothing is typed before that.");

  UsbHid.begin();
  Buttons.begin();
  StatusRgb.begin(40);
  StatusRgb.setPattern(StatusPattern::Idle);
}

void loop() {
  Buttons.update();
  StatusRgb.update();

  if (gArmed || !Buttons.isBootHeld(1000)) {
    delay(10);
    return;
  }

  gArmed = true;
  StatusRgb.setPattern(StatusPattern::Scanning);
  Serial.println("Armed. Focus a text field.");
  Host.countdown(3, "Type lab line");
  Host.typeLine(kLine);
  StatusRgb.setPattern(StatusPattern::Success);
  Serial.println("Typed. Reset the board to arm again.");
}
