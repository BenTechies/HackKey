#include "HalWifiLed.h"

#include "HalStatusRgb.h"
#include "config/board_config.h"

HalWifiLed WifiLed;

void HalWifiLed::begin(uint8_t brightness) {
  _brightness = brightness;
  // The only WS2812 data pin is owned by StatusRgb (GPIO 45).
}

void HalWifiLed::setBrightness(uint8_t brightness) {
  _brightness = brightness;
  StatusRgb.setBrightness(_brightness);
}

void HalWifiLed::setState(WifiLedState state) {
  _state = state;
}

void HalWifiLed::setTheme(uint8_t r, uint8_t g, uint8_t b, uint8_t pattern) {
  _themeR = r;
  _themeG = g;
  _themeB = b;
  _themePattern = pattern > 2 ? 2 : pattern;
  StatusRgb.setWifiScanStyle(_themePattern, _themeR, _themeG, _themeB);
}

uint32_t HalWifiLed::color(uint8_t r, uint8_t g, uint8_t b) const {
  (void)r;
  (void)g;
  (void)b;
  return 0;
}

void HalWifiLed::render() {}

void HalWifiLed::update() {}
