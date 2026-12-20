/*
 * HackKey release 1.0.0 example
 * -------------------------------------------------------------------------
 * FEATURE: Keep the host awake from the USB cable or dongle
 * FULL FIRMWARE: Keys page, mouse HID
 *
 * WHAT IT DOES:
 * While the HackKey cable or dongle stays plugged in, the sketch sends a
 * tiny mouse move on an interval so the host does not sleep during a lab.
 * The pointer returns to its place after each nudge.
 *
 * BEFORE UPLOAD (Arduino IDE -> Tools):
 *   Board ................ ESP32S3 Dev Module
 *   USB CDC On Boot ...... Enabled
 *   USB Mode ............. USB-OTG (TinyUSB)
 *
 * HOW TO RUN:
 *   1. File -> Examples -> HackKey -> 05_USB_HID -> HID_Keep_Awake
 *   2. Upload and open Serial Monitor @ 115200 baud
 *   3. Send p to pause, r to resume
 *
 * LIBRARIES: HackKey
 * INDEX: library/HackKey/EXAMPLES.md | docs/CUSTOM_DEVELOPMENT.md
 * ETHICS: Use only on a PC you own or may test.
 */

#include <HackKey.h>
#include <HackKeyUsb.h>

// EDIT ME
static const uint32_t kIntervalMs = 30000;
static const uint32_t kUsbSettleMs = 3000;

static bool gActive = true;
static uint32_t gLastNudgeMs = 0;

void showState() {
  StatusRgb.setPattern(gActive ? StatusPattern::Success : StatusPattern::Idle);
  Serial.println(gActive ? "Keep-awake on" : "Keep-awake paused");
}

void nudgeHost() {
  UsbHid.moveMouse(2, 0);
  delay(40);
  UsbHid.moveMouse(-2, 0);
  Serial.println("Host nudge sent");
}

void setup() {
  Serial.begin(115200);
  delay(800);
  Serial.println();
  Serial.println("HackKey — keep awake");
  Serial.println("Send p to pause, r to resume.");

  UsbHid.begin();
  StatusRgb.begin(40);
  showState();

  const uint32_t settleUntil = millis() + kUsbSettleMs;
  while (static_cast<int32_t>(settleUntil - millis()) > 0) {
    StatusRgb.update();
    delay(20);
  }

  nudgeHost();
  gLastNudgeMs = millis();
}

void loop() {
  StatusRgb.update();

  if (Serial.available()) {
    const char cmd = static_cast<char>(Serial.read());
    if (cmd == 'p' || cmd == 'P') {
      gActive = false;
      showState();
    } else if (cmd == 'r' || cmd == 'R') {
      gActive = true;
      gLastNudgeMs = millis();
      showState();
    }
  }

  if (gActive && millis() - gLastNudgeMs >= kIntervalMs) {
    gLastNudgeMs = millis();
    nudgeHost();
  }

  delay(20);
}
