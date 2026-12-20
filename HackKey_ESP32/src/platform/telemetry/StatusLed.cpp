#include "StatusLed.h"

#include "config/board_config.h"

StatusLed Status;

void StatusLed::setIdle() {
  StatusRgb.setPattern(StatusPattern::Idle);
}

void StatusLed::setBoot() {
  StatusRgb.setPattern(StatusPattern::BootAnim);
}

void StatusLed::setScanning() {
  StatusRgb.applyWifiScanLook();
  WifiLed.setState(WifiLedState::Scanning);
}

void StatusLed::setSuccess() {
  StatusRgb.setPattern(StatusPattern::Success);
}

void StatusLed::setError() {
  StatusRgb.setPattern(StatusPattern::Error);
  WifiLed.setState(WifiLedState::Error);
}

void StatusLed::setStorageTier(bool sdReady) {
  StatusRgb.setPattern(sdReady ? StatusPattern::FullMode : StatusPattern::FlashMode);
}

void StatusLed::setApActive(bool active) {
  WifiLed.setState(active ? WifiLedState::ApActive : WifiLedState::Off);
}

void StatusLed::setMenuPointer(uint8_t index) {
  if (STATUS_LED_COUNT <= 1) {
    static const uint8_t kPalette[][3] = {
      {214, 255, 63},
      {58, 53, 214},
      {0, 255, 48},
      {196, 55, 42},
    };
    const uint8_t i = index % 4;
    StatusRgb.showColor(kPalette[i][0], kPalette[i][1], kPalette[i][2]);
    return;
  }
  StatusRgb.setPointer(index);
}
