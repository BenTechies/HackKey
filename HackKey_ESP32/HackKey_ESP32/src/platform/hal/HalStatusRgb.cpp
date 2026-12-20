#include "HalStatusRgb.h"

#include "config/board_config.h"

#include <Adafruit_NeoPixel.h>
#include <cmath>

namespace {

#if RGB_USE_GRB
constexpr neoPixelType kPixelType = NEO_GRB + NEO_KHZ800;
#else
constexpr neoPixelType kPixelType = NEO_RGB + NEO_KHZ800;
#endif

Adafruit_NeoPixel sPixels(STATUS_LED_COUNT, PIN_STATUS_LED, kPixelType);

}  // namespace

HalStatusRgb StatusRgb;

void HalStatusRgb::begin(uint8_t brightness) {
  _brightness = brightness;
  sPixels.begin();
  sPixels.setBrightness(_brightness);
  sPixels.clear();
  sPixels.show();
}

void HalStatusRgb::setBrightness(uint8_t brightness) {
  _brightness = brightness;
  sPixels.setBrightness(_brightness);
}

void HalStatusRgb::setPattern(StatusPattern pattern) {
  if (_demoActive) {
    return;
  }
  _pattern = pattern;
  _animStep = 0;
  if (pattern != StatusPattern::BootAnim) {
    _bootDone = true;
  }
}

void HalStatusRgb::setPointer(uint8_t index) {
  if (_demoActive) {
    return;
  }
  _pointer = index % STATUS_LED_COUNT;
  _pattern = StatusPattern::Pointer;
}

void HalStatusRgb::setProgress(uint8_t percent) {
  _progress = percent;
  if (_progress > 100) {
    _progress = 100;
  }
}

void HalStatusRgb::showColor(uint8_t r, uint8_t g, uint8_t b) {
  if (_demoActive) {
    return;
  }
  for (uint8_t i = 0; i < STATUS_LED_COUNT; i++) {
    sPixels.setPixelColor(i, scaleColor(r, g, b));
  }
  sPixels.show();
}

uint32_t HalStatusRgb::scaleColor(uint8_t r, uint8_t g, uint8_t b) const {
  return sPixels.Color(r, g, b);
}

uint32_t HalStatusRgb::scaleColorDim(uint8_t r, uint8_t g, uint8_t b, uint8_t scale) const {
  return scaleColor(static_cast<uint8_t>((r * scale) / 255), static_cast<uint8_t>((g * scale) / 255),
                    static_cast<uint8_t>((b * scale) / 255));
}

void HalStatusRgb::startDemo(uint8_t patternId, uint8_t r, uint8_t g, uint8_t b) {
  _demoActive = true;
  _demoPattern = patternId < 1 ? 1 : (patternId > 12 ? 12 : patternId);
  _demoR = r;
  _demoG = g;
  _demoB = b;
  _animStep = 0;
}

void HalStatusRgb::stopDemo() {
  _demoActive = false;
  _pattern = StatusPattern::Idle;
  _animStep = 0;
}

void HalStatusRgb::setWifiScanStyle(uint8_t patternId, uint8_t r, uint8_t g, uint8_t b) {
  _wifiScanPattern = patternId > 12 ? 12 : patternId;
  _wifiScanR = r;
  _wifiScanG = g;
  _wifiScanB = b;
}

void HalStatusRgb::applyWifiScanLook() {
  if (_wifiScanPattern >= 1 && _wifiScanPattern <= 12) {
    startDemo(_wifiScanPattern, _wifiScanR, _wifiScanG, _wifiScanB);
  } else {
    if (_demoActive) {
      stopDemo();
    }
    setPattern(StatusPattern::Scanning);
  }
}

uint32_t HalStatusRgb::wheel(byte pos) const {
  pos = 255 - pos;
  if (pos < 85) {
    return scaleColor(255 - pos * 3, 0, pos * 3);
  }
  if (pos < 170) {
    pos -= 85;
    return scaleColor(0, pos * 3, 255 - pos * 3);
  }
  pos -= 170;
  return scaleColor(pos * 3, 255 - pos * 3, 0);
}

void HalStatusRgb::renderDemo() {
  sPixels.clear();
  const uint8_t baseR = _demoR;
  const uint8_t baseG = _demoG;
  const uint8_t baseB = _demoB;
  const uint8_t step = _animStep;

  if (STATUS_LED_COUNT <= 1) {
    uint32_t pixel = scaleColor(baseR, baseG, baseB);
    switch (_demoPattern) {
      case 3:
        pixel = wheel(static_cast<byte>(step * 4));
        break;
      case 4: {
        const uint8_t pulse = static_cast<uint8_t>((sin((step % 60) * 3.14159f / 30.0f) + 1.0f) * 127.5f);
        pixel = scaleColorDim(baseR, baseG, baseB, pulse);
        break;
      }
      case 2:
      case 5:
      case 7:
      case 10:
      case 12: {
        const bool on = (step / 4) % 2 == 0;
        pixel = on ? scaleColor(baseR, baseG, baseB) : 0;
        break;
      }
      default:
        break;
    }
    sPixels.setPixelColor(0, pixel);
    return;
  }

  switch (_demoPattern) {
    case 1:  // Solid
      for (uint8_t i = 0; i < STATUS_LED_COUNT; i++) {
        sPixels.setPixelColor(i, scaleColor(baseR, baseG, baseB));
      }
      break;

    case 2: {  // Chase
      const uint8_t head = step % STATUS_LED_COUNT;
      for (uint8_t i = 0; i < STATUS_LED_COUNT; i++) {
        const bool lit = (i == head) || (i == ((head + STATUS_LED_COUNT - 1) % STATUS_LED_COUNT));
        sPixels.setPixelColor(i, lit ? scaleColor(baseR, baseG, baseB) : scaleColorDim(baseR, baseG, baseB, 16));
      }
      break;
    }

    case 3:  // Rainbow
      for (uint8_t i = 0; i < STATUS_LED_COUNT; i++) {
        const uint8_t hue = static_cast<uint8_t>(step + (i * 256 / STATUS_LED_COUNT));
        sPixels.setPixelColor(i, wheel(hue));
      }
      break;

    case 4: {  // Breathe
      const uint8_t pulse = static_cast<uint8_t>((sin((step % 60) * 3.14159f / 30.0f) + 1.0f) * 127.5f);
      for (uint8_t i = 0; i < STATUS_LED_COUNT; i++) {
        sPixels.setPixelColor(i, scaleColorDim(baseR, baseG, baseB, pulse));
      }
      break;
    }

    case 5:  // Sparkle
      for (uint8_t i = 0; i < STATUS_LED_COUNT; i++) {
        sPixels.setPixelColor(i, scaleColorDim(baseR, baseG, baseB, 12));
      }
      for (uint8_t s = 0; s < 3; s++) {
        sPixels.setPixelColor(random(STATUS_LED_COUNT), scaleColor(baseR, baseG, baseB));
      }
      break;

    case 6: {  // Wipe
      const uint8_t lit = (step / 2) % (STATUS_LED_COUNT + 1);
      for (uint8_t i = 0; i < STATUS_LED_COUNT; i++) {
        sPixels.setPixelColor(i, i < lit ? scaleColor(baseR, baseG, baseB) : scaleColorDim(baseR, baseG, baseB, 8));
      }
      break;
    }

    case 7:  // Alternate
      for (uint8_t i = 0; i < STATUS_LED_COUNT; i++) {
        const bool lit = (i % 2) == (step % 2);
        sPixels.setPixelColor(i, lit ? scaleColor(baseR, baseG, baseB) : scaleColorDim(baseR, baseG, baseB, 12));
      }
      break;

    case 8: {  // Dual chase
      const uint8_t head = step % STATUS_LED_COUNT;
      const uint8_t tail = (head + STATUS_LED_COUNT / 2) % STATUS_LED_COUNT;
      for (uint8_t i = 0; i < STATUS_LED_COUNT; i++) {
        const bool lit = (i == head) || (i == tail);
        sPixels.setPixelColor(i, lit ? scaleColor(baseR, baseG, baseB) : scaleColorDim(baseR, baseG, baseB, 16));
      }
      break;
    }

    case 9: {  // Ping-pong
      const uint8_t cycle = (STATUS_LED_COUNT - 1) * 2;
      const uint8_t pos = step % cycle;
      const uint8_t index = pos < (STATUS_LED_COUNT - 1) ? pos : (cycle - pos);
      for (uint8_t i = 0; i < STATUS_LED_COUNT; i++) {
        sPixels.setPixelColor(i, i == index ? scaleColor(baseR, baseG, baseB) : scaleColorDim(baseR, baseG, baseB, 12));
      }
      break;
    }

    case 10: {  // Theater
      for (uint8_t i = 0; i < STATUS_LED_COUNT; i++) {
        const bool lit = ((i + step) % 3) == 0;
        sPixels.setPixelColor(i, lit ? scaleColor(baseR, baseG, baseB) : scaleColorDim(baseR, baseG, baseB, 10));
      }
      break;
    }

    case 11:  // Gradient
      for (uint8_t i = 0; i < STATUS_LED_COUNT; i++) {
        const uint8_t fade = static_cast<uint8_t>(255 - (i * 220 / STATUS_LED_COUNT));
        sPixels.setPixelColor(i, scaleColorDim(baseR, baseG, baseB, fade));
      }
      break;

    case 12:  // Strobe
    default: {
      const bool on = (step / 3) % 2 == 0;
      for (uint8_t i = 0; i < STATUS_LED_COUNT; i++) {
        sPixels.setPixelColor(i, on ? scaleColor(baseR, baseG, baseB) : 0);
      }
      break;
    }
  }
}

void HalStatusRgb::render() {
  if (_demoActive) {
    renderDemo();
    sPixels.show();
    return;
  }

  sPixels.clear();

  switch (_pattern) {
    case StatusPattern::Off:
      break;

    case StatusPattern::BootAnim: {
      for (uint8_t i = 0; i < STATUS_LED_COUNT; i++) {
        const int distance = abs(static_cast<int>(i) - static_cast<int>(_animStep % STATUS_LED_COUNT));
        const uint8_t level = distance <= 1 ? 255 : 20;
        sPixels.setPixelColor(i, scaleColor(0, level / 3, level));
      }
      if (_animStep > (STATUS_LED_COUNT < 4 ? 24 : STATUS_LED_COUNT * 4)) {
        _bootDone = true;
        _pattern = StatusPattern::Idle;
      }
      break;
    }

    case StatusPattern::Idle:
      for (uint8_t i = 0; i < STATUS_LED_COUNT; i++) {
        sPixels.setPixelColor(i, scaleColor(0, 255, 48));
      }
      break;

    case StatusPattern::Scanning: {
      const uint8_t head = _animStep % STATUS_LED_COUNT;
      for (uint8_t i = 0; i < STATUS_LED_COUNT; i++) {
        const bool lit = (STATUS_LED_COUNT <= 1) ? ((_animStep % 2) == 0) : (i == head);
        const uint8_t level = lit ? 255 : 20;
        sPixels.setPixelColor(i, scaleColor(0, 0, level));
      }
      break;
    }

    case StatusPattern::Success:
      for (uint8_t i = 0; i < STATUS_LED_COUNT; i++) {
        sPixels.setPixelColor(i, scaleColor(0, 255, 48));
      }
      break;

    case StatusPattern::Error:
      for (uint8_t i = 0; i < STATUS_LED_COUNT; i++) {
        sPixels.setPixelColor(i, scaleColor(180, 0, 0));
      }
      break;

    case StatusPattern::Pointer:
      for (uint8_t i = 0; i < STATUS_LED_COUNT; i++) {
        if (i == _pointer) {
          sPixels.setPixelColor(i, scaleColor(0, 120, 255));
        } else {
          sPixels.setPixelColor(i, scaleColor(0, 8, 20));
        }
      }
      break;

    case StatusPattern::FullMode:
      for (uint8_t i = 0; i < STATUS_LED_COUNT; i++) {
        sPixels.setPixelColor(i, scaleColor(0, 255, 48));
      }
      break;

    case StatusPattern::FlashMode:
      for (uint8_t i = 0; i < STATUS_LED_COUNT; i++) {
        sPixels.setPixelColor(i, scaleColor(180, 90, 0));
      }
      break;
  }

  if (_progress > 0 && _pattern != StatusPattern::BootAnim) {
    const uint8_t lit = (STATUS_LED_COUNT * _progress) / 100;
    for (uint8_t i = 0; i < lit && i < STATUS_LED_COUNT; i++) {
      sPixels.setPixelColor(i, scaleColor(0, 180, 255));
    }
  }

  sPixels.show();
}

void HalStatusRgb::update() {
  const uint32_t now = millis();
  if (now - _lastAnimMs < 60) {
    return;
  }
  _lastAnimMs = now;

  if (_pattern == StatusPattern::BootAnim || _pattern == StatusPattern::Scanning || _demoActive) {
    _animStep++;
  }

  render();
}
