#include "HalWifiLed.h"

#include "HalStatusRgb.h"

HalWifiLed WifiLed;

namespace {

void showOnRing(WifiLedState state) {
  switch (state) {
    case WifiLedState::Off:
      StatusRgb.setPattern(StatusPattern::Off);
      break;
    case WifiLedState::ApActive:
      StatusRgb.setPattern(StatusPattern::Idle);
      break;
    case WifiLedState::StaConnected:
      StatusRgb.setPattern(StatusPattern::Success);
      break;
    case WifiLedState::Scanning:
    case WifiLedState::DataTransfer:
      StatusRgb.setPattern(StatusPattern::Scanning);
      break;
    case WifiLedState::Error:
      StatusRgb.setPattern(StatusPattern::Error);
      break;
  }
}

}  // namespace

void HalWifiLed::begin(uint8_t brightness) {
  _brightness = brightness;
  StatusRgb.begin(brightness);
}

void HalWifiLed::setBrightness(uint8_t brightness) {
  _brightness = brightness;
  StatusRgb.setBrightness(brightness);
}

void HalWifiLed::setState(WifiLedState state) {
  _state = state;
  showOnRing(state);
}

uint32_t HalWifiLed::color(uint8_t r, uint8_t g, uint8_t b) const {
  (void)r;
  (void)g;
  (void)b;
  return 0;
}

void HalWifiLed::render() {}

void HalWifiLed::update() {}
