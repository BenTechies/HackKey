/*
 * HackKey release 1.0.0 example
 * -------------------------------------------------------------------------
 * FEATURE: Factory reset
 * FULL FIRMWARE: serial lab files and SD folders
 *
 * WHAT IT DOES:
 * Clears flash lab files and HackKey folders on the microSD card.
 * Nothing is erased until you hold the GP9 button for 3 seconds or type RESET.
 *
 * BEFORE UPLOAD (Arduino IDE -> Tools):
 *   Board ................ Raspberry Pi Pico 2
 *   USB Stack ............ Pico SDK
 *
 * HOW TO RUN:
 *   1. File -> Examples -> HackKey -> 07_System -> Factory_Reset
 *   2. Upload and open Serial Monitor @ 115200 baud
 *   3. Hold the button for 3 seconds, or type RESET and press Enter.
 *   4. Upload HackKey_RP2350.ino again after the reset.
 *
 * LIBRARIES: HackKey, LittleFS, SD, SPI
 * INDEX: library/HackKey/EXAMPLES.md | docs/CUSTOM_DEVELOPMENT.md
 */

#include <HackKey.h>
#include <LittleFS.h>
#include <SPI.h>
#include <SD.h>

static const uint32_t kHoldMs = 3000;
static const char* kSdFolders[] = {
    "/config",
    "/logs",
    "/payloads",
    "/hid",
    "/ducky",
    "/hackkey",
};

static bool gDone = false;

void note(bool ok, const char* step, const char* detail) {
  Serial.printf("  [%s] %s - %s\n", ok ? "OK" : "FAIL", step, detail);
}

bool wipeSdTree(const char* path, int depth) {
  if (!path || depth > 8) {
    return false;
  }

  File dir = SD.open(path);
  if (!dir) {
    return true;
  }
  if (!dir.isDirectory()) {
    dir.close();
    return SD.remove(path);
  }

  bool ok = true;
  while (true) {
    File entry = dir.openNextFile();
    if (!entry) {
      break;
    }
    char child[96];
    const char* raw = entry.name();
    if (raw && raw[0] == '/') {
      strncpy(child, raw, sizeof(child) - 1);
    } else if (strcmp(path, "/") == 0) {
      snprintf(child, sizeof(child), "/%s", raw ? raw : "");
    } else {
      snprintf(child, sizeof(child), "%s/%s", path, raw ? raw : "");
    }
    child[sizeof(child) - 1] = '\0';
    const bool directory = entry.isDirectory();
    entry.close();
    if (directory) {
      ok = wipeSdTree(child, depth + 1) && ok;
    } else if (!SD.remove(child)) {
      ok = false;
    }
  }
  dir.close();
  if (strcmp(path, "/") != 0 && !SD.rmdir(path) && SD.exists(path)) {
    ok = false;
  }
  return ok;
}

void runFactoryReset() {
  if (gDone) {
    Serial.println("Already reset this boot. Upload HackKey_RP2350.ino again.");
    return;
  }

  Serial.println();
  Serial.println("Factory reset running...");
  StatusRgb.showColor(80, 40, 0);

  LittleFS.begin();
  const bool flashOk = LittleFS.format();
  LittleFS.end();
  note(flashOk, "Flash files", flashOk ? "lab files removed" : "LittleFS format failed");

  HackKeySdSpiBegin();
  if (!SD.begin(PIN_SD_CS)) {
    note(true, "SD card", "no card in the slot - nothing to remove");
  } else {
    bool sdOk = true;
    for (const char* folder : kSdFolders) {
      Serial.printf("  SD %s\n", folder);
      sdOk = wipeSdTree(folder, 0) && sdOk;
    }
    note(sdOk, "SD lab folders", sdOk ? "HackKey folders removed" : "some SD files could not be removed");
  }

  gDone = true;
  StatusRgb.showColor(0, 60, 0);
  Serial.println();
  Serial.println("Factory reset complete.");
  Serial.println("Upload HackKey_RP2350.ino next.");
}

void setup() {
  Serial.begin(115200);
  delay(800);
  pinMode(PIN_BOOT, INPUT_PULLUP);

  StatusRgb.begin(40);
  StatusRgb.setPattern(StatusPattern::Idle);

  Serial.println();
  Serial.println("HackKey RP2350 - Factory Reset");
  Serial.println("This sketch does not erase anything until you confirm.");
  Serial.println("Hold the GP9 button for 3 seconds, or type RESET and press Enter.");
}

void loop() {
  StatusRgb.update();

  if (!gDone && digitalRead(PIN_BOOT) == LOW) {
    const uint32_t started = millis();
    StatusRgb.showColor(80, 40, 0);
    while (digitalRead(PIN_BOOT) == LOW) {
      if (millis() - started >= kHoldMs) {
        runFactoryReset();
        break;
      }
      delay(20);
    }
    if (!gDone) {
      StatusRgb.setPattern(StatusPattern::Idle);
    }
  }

  while (Serial.available() > 0) {
    static char line[16];
    static uint8_t len = 0;
    const char c = static_cast<char>(Serial.read());
    if (c == '\n' || c == '\r') {
      line[len] = '\0';
      if (strcasecmp(line, "RESET") == 0) {
        runFactoryReset();
      } else if (len > 0) {
        Serial.println("Type RESET to confirm.");
      }
      len = 0;
    } else if (len + 1 < sizeof(line)) {
      line[len++] = c;
    }
  }

  delay(20);
}
