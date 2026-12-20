/*
 * HackKey release 1.0.0 example (from RP2350)
 * FEATURE: Type your guest network into the focused field
  * BEFORE UPLOAD (Arduino IDE -> Tools):
 *   Board ................ ESP32S3 Dev Module
 *   USB CDC On Boot ...... Enabled
 *   USB Mode ............. USB-OTG (TinyUSB)
 * * ETHICS: Types the network you configure, on the PC this board is plugged into.
 *
 * Edit the SSID and passphrase. Focus the Wi-Fi password box or a note, then press.
 * Short press types the password and Enter. Long press types the network name.
 */

#include <HackKey.h>
#include <HackKeyUsb.h>

static const char* kSsid = "HackKey-Guest";
static const char* kPass = "change-me";

void setup() {
  Serial.begin(115200);
  delay(800);
  Serial.println();
  Serial.println("HackKey ESP32 â€” Guest network card");
  Serial.println("Focus the password box.");
  Serial.println("Short = type password. Long = type the network name.");

  UsbHid.begin();
  Buttons.begin();
  StatusRgb.begin(40);
  StatusRgb.setPattern(StatusPattern::Idle);
}

void loop() {
  Buttons.update();

  const ButtonGesture gesture = Buttons.consumeGesture();
  if (gesture == ButtonGesture::None) {
    return;
  }

  Host.countdown(3, gesture == ButtonGesture::Long ? "Type network name" : "Type password");
  if (gesture == ButtonGesture::Long) {
    Host.typeLine(kSsid);
  } else if (gesture == ButtonGesture::Short) {
    Host.typeLine(kPass);
  } else {
    return;
  }

  StatusRgb.setPattern(StatusPattern::Success);
  delay(400);
  StatusRgb.setPattern(StatusPattern::Idle);
}

