/*
 * HackKey release 1.0.0 example
 * FEATURE: Presentation clicker
 * BEFORE UPLOAD (Arduino IDE -> Tools):
 *   Board ................ ESP32S3 Dev Module
 *   USB CDC On Boot ...... Enabled
 *   USB Mode ............. USB-OTG (TinyUSB)
 *
 * Focus the slideshow first (PowerPoint, Keynote, or Google Slides).
 * Short press = next slide. Long press = previous. Double press = black screen (B).
 * The Wi-Fi LED changes color so you can see the click from the podium.
 * Slide keys are the same on Windows, macOS, and Linux.
 * Use only on PCs you own or may test.
 */

#include <HackKey.h>
#include <HackKeyUsb.h>

static uint8_t gSlide = 0;

void showSlide() {
  static const uint8_t kPalette[][3] = {
    {214, 255, 63},
    {58, 53, 214},
    {0, 255, 48},
    {196, 55, 42},
  };
  const uint8_t i = gSlide % 4;
  StatusRgb.showColor(kPalette[i][0], kPalette[i][1], kPalette[i][2]);
  Serial.printf("Slide mark %u\n", gSlide + 1);
}

void setup() {
  Serial.begin(115200);
  delay(800);
  Serial.println();
  Serial.println("HackKey — Presentation clicker");
  Serial.println("Focus the slideshow. Short = next, long = back, double = blank.");

  UsbHid.begin();
  Buttons.begin();
  StatusRgb.begin(70);
  StatusRgb.setPattern(StatusPattern::Idle);
}

void loop() {
  StatusRgb.update();
  Buttons.update();

  switch (Buttons.consumeGesture()) {
    case ButtonGesture::Short:
      UsbHid.tapArrowRight();
      gSlide++;
      showSlide();
      break;
    case ButtonGesture::Long:
      UsbHid.tapArrowLeft();
      if (gSlide > 0) {
        gSlide--;
      }
      showSlide();
      break;
    case ButtonGesture::Double:
      UsbHid.tapKey('b');
      Serial.println("Blank screen toggle");
      StatusRgb.setPattern(StatusPattern::Off);
      break;
    default:
      break;
  }
}

