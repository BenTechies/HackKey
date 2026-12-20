#include "KeyLightApp.h"

#include "../../core/AppContext.h"
#include "../../core/BootState.h"
#include "../../platform/hal/HalStatusRgb.h"
#include "../../platform/hal/HalWifiLed.h"
#include "../../platform/telemetry/StatusLed.h"

KeyLightApp KeyLight;

void KeyLightApp::applySettings(const HackKeyConfig& config) {
  if (!hackkeyPeripheralsReady()) {
    return;
  }

  StatusRgb.setBrightness(config.ledBrightness);
  WifiLed.setBrightness(config.ledBrightness);
  WifiLed.setTheme(config.wifiLedR, config.wifiLedG, config.wifiLedB, config.wifiLedPattern);
  StatusRgb.setWifiScanStyle(config.wifiStatusPattern, config.scanLedR, config.scanLedG, config.scanLedB);
}

bool KeyLightApp::playLed(const char* pattern) {
  if (!hackkeyPeripheralsReady() || !pattern) {
    return false;
  }

  StatusRgb.stopDemo();

  if (strcmp(pattern, "idle") == 0) {
    Status.setIdle();
    return true;
  }
  if (strcmp(pattern, "success") == 0) {
    Status.setSuccess();
    return true;
  }
  if (strcmp(pattern, "error") == 0) {
    Status.setError();
    return true;
  }
  if (strcmp(pattern, "scan") == 0) {
    Status.setScanning();
    return true;
  }
  if (strcmp(pattern, "boot") == 0) {
    Status.setBoot();
    return true;
  }
  if (strcmp(pattern, "pointer") == 0) {
    Status.setMenuPointer(0);
    return true;
  }

  return false;
}

bool KeyLightApp::playLedDemo(uint8_t patternId, uint8_t r, uint8_t g, uint8_t b) {
  if (!hackkeyPeripheralsReady()) {
    return false;
  }

  if (patternId < 1 || patternId > 12) {
    return false;
  }

  StatusRgb.startDemo(patternId, r, g, b);
  return true;
}

bool KeyLightApp::stopLedDemo() {
  if (!hackkeyPeripheralsReady()) {
    return false;
  }

  StatusRgb.stopDemo();
  Status.setIdle();
  return true;
}

bool KeyLightApp::setLedBrightness(uint8_t brightness, HackKeyConfig& config) {
  if (brightness < 10) {
    brightness = 10;
  }
  if (brightness > 100) {
    brightness = 100;
  }

  config.ledBrightness = brightness;
  applySettings(config);
  return hackkeyPeripheralsReady();
}

