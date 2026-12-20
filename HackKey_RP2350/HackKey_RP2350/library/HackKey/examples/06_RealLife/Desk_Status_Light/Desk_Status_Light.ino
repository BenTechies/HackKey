/*
 * HackKey release 1.0.0 example
 * -------------------------------------------------------------------------
 * FEATURE: Desk status light
 * FULL FIRMWARE: Status LED indicator
 *
 * WHAT IT DOES:
 * Uses status LED colors for busy/available/focus states via Serial commands.
 *
 * BEFORE UPLOAD (Arduino IDE -> Tools):
 *   Board ................ Raspberry Pi Pico 2
 *   USB Stack ............ Pico SDK
 *
 * HOW TO RUN:
 *   1. File -> Examples -> HackKey -> (this sketch's folder)
 *   2. No edits required for first test.
 *   3. Upload and open Serial Monitor @ 115200 baud
 *   4. Type 1/2/3 on Serial to switch states.
 *
 * LIBRARIES: HackKey
 * INDEX: library/HackKey/EXAMPLES.md | docs/CUSTOM_DEVELOPMENT.md
 */

#include <HackKey.h>

enum class DeskStatus : uint8_t { Available, Busy, Away, Focus, Count };

static DeskStatus gStatus = DeskStatus::Available;

void showStatus() {
  switch (gStatus) {
    case DeskStatus::Available:
      StatusRgb.showColor(0, 180, 40);
      Serial.println("Status: AVAILABLE");
      break;
    case DeskStatus::Busy:
      StatusRgb.showColor(220, 20, 20);
      Serial.println("Status: BUSY");
      break;
    case DeskStatus::Away:
      StatusRgb.showColor(220, 140, 0);
      Serial.println("Status: AWAY");
      break;
    case DeskStatus::Focus:
      StatusRgb.showColor(30, 80, 255);
      Serial.println("Status: FOCUS");
      break;
    default:
      break;
  }
}

// setup() - board init, Serial, peripherals
void setup() {
  Serial.begin(115200);
  delay(800);

  Serial.println();
  Serial.println("HackKey — Desk Status Light");
  Serial.println("Short press = next status | Long press = available");

  Buttons.begin();
  StatusRgb.begin(70);
  showStatus();
}

// loop() - keep calling Hal*.update() here
void loop() {
  Buttons.update();

  switch (Buttons.consumeGesture()) {
    case ButtonGesture::Short:
      gStatus = static_cast<DeskStatus>(
          (static_cast<uint8_t>(gStatus) + 1) % static_cast<uint8_t>(DeskStatus::Count));
      showStatus();
      break;

    case ButtonGesture::Long:
      gStatus = DeskStatus::Available;
      showStatus();
      break;

    default:
      break;
  }
}
