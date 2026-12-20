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

String buildVcard(const HackKeyConfig& config) {
  String vcard;
  vcard += "BEGIN:VCARD\r\n";
  vcard += "VERSION:3.0\r\n";
  vcard += "FN:";
  vcard += config.ownerName;
  vcard += "\r\n";
  if (config.title[0] != '\0') {
    vcard += "TITLE:";
    vcard += config.title;
    vcard += "\r\n";
  }
  if (config.company[0] != '\0') {
    vcard += "ORG:";
    vcard += config.company;
    vcard += "\r\n";
  }
  if (config.email[0] != '\0') {
    vcard += "EMAIL:";
    vcard += config.email;
    vcard += "\r\n";
  }
  if (config.phone[0] != '\0') {
    vcard += "TEL:";
    vcard += config.phone;
    vcard += "\r\n";
  }
  if (config.website[0] != '\0') {
    vcard += "URL:";
    vcard += config.website;
    vcard += "\r\n";
  }
  if (config.linkedin[0] != '\0') {
    vcard += "X-SOCIALPROFILE;type=linkedin:";
    vcard += config.linkedin;
    vcard += "\r\n";
  }
  if (config.github[0] != '\0') {
    vcard += "X-SOCIALPROFILE;type=github:";
    vcard += config.github;
    vcard += "\r\n";
  }
  if (config.bio[0] != '\0') {
    vcard += "NOTE:";
    vcard += config.bio;
    vcard += "\r\n";
  }
  vcard += "END:VCARD\r\n";
  return vcard;
}
