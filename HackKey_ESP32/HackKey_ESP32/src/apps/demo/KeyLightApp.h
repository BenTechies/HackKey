#pragma once

#include <Arduino.h>

struct HackKeyConfig;

class KeyLightApp {
public:
  void applySettings(const HackKeyConfig& config);
  bool playLed(const char* pattern);
  bool playLedDemo(uint8_t patternId, uint8_t r, uint8_t g, uint8_t b);
  bool stopLedDemo();
  bool setLedBrightness(uint8_t brightness, HackKeyConfig& config);
};

extern KeyLightApp KeyLight;

String buildVcard(const HackKeyConfig& config);
