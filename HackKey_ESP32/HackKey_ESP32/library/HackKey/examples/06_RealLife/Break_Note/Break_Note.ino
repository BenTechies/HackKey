/*
 * HackKey release 1.0.0 example (from RP2350)
 * FEATURE: Type an away message into the focused chat
  * BEFORE UPLOAD (Arduino IDE -> Tools):
 *   Board ................ ESP32S3 Dev Module
 *   USB CDC On Boot ...... Enabled
 *   USB Mode ............. USB-OTG (TinyUSB)
 * * ETHICS: Types into the chat you focus on this PC.
 *
 * Focus Slack, Teams, or a status box. Short press sends the away line
 * and turns the Wi-Fi LED amber. Long press sends the "back" line and turns it green.
 */

#include <HackKey.h>
#include <HackKeyUsb.h>

static const char* kAway = "Stepping away â€” back in 15 minutes.";
static const char* kBack = "Back at my desk.";

void setup() {
  Serial.begin(115200);
  delay(800);
  Serial.println();
  Serial.println("HackKey ESP32 â€” Break note");
  Serial.println("Focus chat. Short = away. Long = back.");

  UsbHid.begin();
  Buttons.begin();
  StatusRgb.begin(55);
  StatusRgb.showColor(0, 255, 48);
}

void loop() {
  Buttons.update();

  const ButtonGesture gesture = Buttons.consumeGesture();
  if (gesture != ButtonGesture::Short && gesture != ButtonGesture::Long) {
    return;
  }

  const bool away = gesture == ButtonGesture::Short;
  Host.countdown(3, away ? "Away note" : "Back note");
  Host.typeLine(away ? kAway : kBack);
  if (away) {
    StatusRgb.showColor(220, 140, 0);
  } else {
    StatusRgb.showColor(0, 255, 48);
  }
}

