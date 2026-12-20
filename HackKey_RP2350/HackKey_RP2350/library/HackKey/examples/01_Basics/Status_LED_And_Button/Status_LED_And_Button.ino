/*
 * HackKey release 1.0.0 example
 * FEATURE: status LED and BOOT button
 * BEFORE UPLOAD (Arduino IDE -> Tools):
 *   Board ................ Raspberry Pi Pico 2
 *   USB Stack ............ Pico SDK
 *
 * Short press = next pattern. Long press = success color. Double press = off.
 */

#include <HackKey.h>

static const StatusPattern kPatterns[] = {
  StatusPattern::Idle,
  StatusPattern::Scanning,
  StatusPattern::Success,
  StatusPattern::Error,
  StatusPattern::FullMode,
  StatusPattern::FlashMode
};
static const uint8_t kPatternCount = sizeof(kPatterns) / sizeof(kPatterns[0]);
static uint8_t gIndex = 0;

void setup() {
  Serial.begin(115200);
  delay(800);
  Serial.println();
  Serial.println("HackKey — status LED and button");
  Serial.println("Short = next pattern, long = success, double = off");

  StatusRgb.begin(60);
  Buttons.begin();
  StatusRgb.setPattern(kPatterns[gIndex]);
}

void loop() {
  StatusRgb.update();
  Buttons.update();

  switch (Buttons.consumeGesture()) {
    case ButtonGesture::Short:
      gIndex = (gIndex + 1) % kPatternCount;
      StatusRgb.setPattern(kPatterns[gIndex]);
      Serial.printf("Pattern %u\n", gIndex);
      break;
    case ButtonGesture::Long:
      StatusRgb.setPattern(StatusPattern::Success);
      Serial.println("Success");
      break;
    case ButtonGesture::Double:
      StatusRgb.setPattern(StatusPattern::Off);
      Serial.println("Off");
      break;
    default:
      break;
  }
}

