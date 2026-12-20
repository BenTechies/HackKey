/*
 * HackKey release 1.0.0 example
 * -------------------------------------------------------------------------
 * FEATURE: status LED control (interactive Serial)
 * FULL FIRMWARE: Signal Desk status LED page
 *
 * WHAT IT DOES:
 * Type commands on Serial to set patterns, colors, demo IDs, and brightness on the one LED.
 *
 * BEFORE UPLOAD (Arduino IDE -> Tools):
 *   Board ................ Raspberry Pi Pico 2
 *   USB Stack ............ Pico SDK
 *
 * HOW TO RUN:
 *   1. File -> Examples -> HackKey -> (this sketch's folder)
 *   2. No edits required for first test.
 *   3. Upload and open Serial Monitor @ 115200 baud
 *   4. Type help on Serial for command list (p, c, d, @, b).
 *
 * LIBRARIES: HackKey
 * INDEX: library/HackKey/EXAMPLES.md | docs/CUSTOM_DEVELOPMENT.md
 */

#include <HackKey.h>

static void printHelp() {
  Serial.println();
  Serial.println("status LED commands (one pixel on GP25):");
  Serial.println("  p idle|scan|success|error|off|boot|full|flash");
  Serial.println("  c R G B   d 1-12   @ 0   b brightness");
  Serial.println();
}

static bool parsePattern(const String& name, StatusPattern& out) {
  if (name.equalsIgnoreCase("idle")) { out = StatusPattern::Idle; return true; }
  if (name.equalsIgnoreCase("scan")) { out = StatusPattern::Scanning; return true; }
  if (name.equalsIgnoreCase("success")) { out = StatusPattern::Success; return true; }
  if (name.equalsIgnoreCase("error")) { out = StatusPattern::Error; return true; }
  if (name.equalsIgnoreCase("off")) { out = StatusPattern::Off; return true; }
  if (name.equalsIgnoreCase("boot")) { out = StatusPattern::BootAnim; return true; }
  if (name.equalsIgnoreCase("full")) { out = StatusPattern::FullMode; return true; }
  if (name.equalsIgnoreCase("flash")) { out = StatusPattern::FlashMode; return true; }
  return false;
}

// setup() - board init, Serial, peripherals
void setup() {
  Serial.begin(115200);
  delay(800);
  Serial.println();
  Serial.println("HackKey — Status LED control");
  StatusRgb.begin(70);
  StatusRgb.setPattern(StatusPattern::Idle);
  printHelp();
}

// loop() - keep calling Hal*.update() here
void loop() {
  StatusRgb.update();

  if (!Serial.available()) {
    return;
  }

  String line = Serial.readStringUntil('\n');
  line.trim();
  if (line.length() == 0) {
    return;
  }

  const char cmd = line.charAt(0);
  const String arg = line.substring(1);
  String argTrim = arg;
  argTrim.trim();

  if (cmd == 'p') {
    StatusPattern pat;
    if (!parsePattern(argTrim, pat)) {
      Serial.println("Unknown pattern. Try: p idle");
      return;
    }
    StatusRgb.stopDemo();
    StatusRgb.setPattern(pat);
    Serial.printf("Pattern: %s\n", argTrim.c_str());
    return;
  }

  if (cmd == 'c') {
    int r = 0, g = 0, b = 0;
    if (sscanf(argTrim.c_str(), "%d %d %d", &r, &g, &b) != 3) {
      Serial.println("Usage: c R G B");
      return;
    }
    StatusRgb.stopDemo();
    StatusRgb.showColor((uint8_t)r, (uint8_t)g, (uint8_t)b);
    Serial.printf("Color %d %d %d\n", r, g, b);
    return;
  }

  if (cmd == 'd') {
    const int id = argTrim.toInt();
    if (id < 1 || id > 12) {
      Serial.println("Usage: d 1-12");
      return;
    }
    StatusRgb.startDemo((uint8_t)id, 0, 120, 255);
    Serial.printf("Demo %d (3 s)\n", id);
    uint32_t start = millis();
    while (millis() - start < 3000) {
      StatusRgb.update();
      delay(10);
    }
    StatusRgb.stopDemo();
    StatusRgb.setPattern(StatusPattern::Idle);
    return;
  }

  if (cmd == '@') {
    const int idx = argTrim.toInt();
    if (idx < 0 || idx >= STATUS_LED_COUNT) {
      Serial.println("Usage: @ 0  (this board has one LED)");
      return;
    }
    StatusRgb.setPointer((uint8_t)idx);
    StatusRgb.setPattern(StatusPattern::Pointer);
    Serial.printf("Pointer LED %d\n", idx);
    return;
  }

  if (cmd == 'b') {
    const int br = argTrim.toInt();
    if (br < 10 || br > 100) {
      Serial.println("Usage: b 10-100");
      return;
    }
    StatusRgb.setBrightness((uint8_t)br);
    Serial.printf("Brightness %d\n", br);
    return;
  }

  if (line.equalsIgnoreCase("help") || line == "?") {
    printHelp();
    return;
  }

  Serial.println("Unknown command. Type help");
}
