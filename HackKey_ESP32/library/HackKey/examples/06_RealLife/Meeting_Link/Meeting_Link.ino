/*
 * HackKey release 1.0.0 example (from RP2350)
 * FEATURE: Open your meeting link on the selected OS
  * BEFORE UPLOAD (Arduino IDE -> Tools):
 *   Board ................ ESP32S3 Dev Module
 *   USB CDC On Boot ...... Enabled
 *   USB Mode ............. USB-OTG (TinyUSB)
 * * ETHICS: Opens a URL on the PC this board is plugged into.
 *
 * Put your Zoom, Meet, or Teams link in kUrl.
 * w/m/l selects the OS. Short press opens it.
 */

#include <HackKey.h>
#include <HackKeyUsb.h>

static const char* kUrl = "https://meet.example.com/hackkey-lab";

void setup() {
  Serial.begin(115200);
  delay(800);
  Serial.println();
  Serial.println("HackKey ESP32 â€” Meeting link");
  Serial.printf("Link: %s\n", kUrl);
  Serial.println("w/m/l = OS. Short press = open.");

  UsbHid.begin();
  Buttons.begin();
  StatusRgb.begin(40);
  Host.setOs(HackOs::Windows);
}

void loop() {
  Buttons.update();

  if (Serial.available()) {
    const char cmd = Serial.read();
    if (cmd == 'w' || cmd == 'W') Host.setOs(HackOs::Windows);
    else if (cmd == 'm' || cmd == 'M') Host.setOs(HackOs::MacOS);
    else if (cmd == 'l' || cmd == 'L') Host.setOs(HackOs::Linux);
    Serial.printf("OS: %s\n", Host.osName());
  }

  if (Buttons.consumeGesture() != ButtonGesture::Short) {
    return;
  }

  Host.countdown(3, "Open meeting");
  Host.openUrl(kUrl);
  StatusRgb.setPattern(StatusPattern::Success);
}

