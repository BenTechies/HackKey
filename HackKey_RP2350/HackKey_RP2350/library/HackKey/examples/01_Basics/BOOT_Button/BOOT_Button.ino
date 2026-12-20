/*
 * HackKey release 1.0.0 example
 * -------------------------------------------------------------------------
 * FEATURE: BOOT button gestures
 * FULL FIRMWARE: Physical menu / confirm on device
 *
 * WHAT IT DOES:
 * Detects short, long, and double press on BOOT (GP9) and shows them on the status LED.
 *
 * BEFORE UPLOAD (Arduino IDE -> Tools):
 *   Board ................ Raspberry Pi Pico 2
 *   USB Stack ............ Pico SDK
 *
 * HOW TO RUN:
 *   1. File -> Examples -> HackKey -> (this sketch's folder)
 *   2. No edits required for first test.
 *   3. Upload and open Serial Monitor @ 115200 baud
 *   4. Press BOOT: short = next color, long = success, double = error flash.
 *
 * LIBRARIES: HackKey
 * INDEX: library/HackKey/EXAMPLES.md | docs/CUSTOM_DEVELOPMENT.md
 */

#include <HackKey.h>

// setup() - board init, Serial, peripherals
void setup() {
  Serial.begin(115200);
  delay(800);

  Serial.println();
  Serial.println("HackKey — BOOT Button");
  Serial.println("Short = next color | Long = success flash | Double = error flash");

  Buttons.begin();
  StatusRgb.begin(50);
  StatusRgb.setPattern(StatusPattern::Idle);
}

// loop() - keep calling Hal*.update() here
void loop() {
  static uint8_t color = 0;
  static const uint8_t kPalette[][3] = {
    {214, 255, 63},
    {58, 53, 214},
    {0, 255, 48},
    {196, 55, 42},
  };

  Buttons.update();
  StatusRgb.update();

  switch (Buttons.consumeGesture()) {
    case ButtonGesture::Short:
      color = (color + 1) % 4;
      StatusRgb.showColor(kPalette[color][0], kPalette[color][1], kPalette[color][2]);
      Serial.printf("Short press → color %u\n", color);
      break;

    case ButtonGesture::Long:
      StatusRgb.setPattern(StatusPattern::Success);
      Serial.println("Long press → success");
      break;

    case ButtonGesture::Double:
      StatusRgb.setPattern(StatusPattern::Error);
      Serial.println("Double tap → error");
      break;

    default:
      break;
  }
}
