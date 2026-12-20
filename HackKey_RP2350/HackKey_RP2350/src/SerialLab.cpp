#include "SerialLab.h"

#include <HackKey.h>
#include <HackKeyUsb.h>

#include "../config/board_config.h"
#include "../config/user_config.h"

namespace {

constexpr size_t kLineMax = 160;
constexpr size_t kLogLines = 24;

char gLine[kLineMax];
size_t gLineLen = 0;
char gLog[kLogLines][96];
uint8_t gLogCount = 0;
uint8_t gLogNext = 0;

void remember(const char* line) {
#if ACTIVITY_LOGGING
  if (!line) {
    return;
  }
  strncpy(gLog[gLogNext], line, sizeof(gLog[0]) - 1);
  gLog[gLogNext][sizeof(gLog[0]) - 1] = '\0';
  gLogNext = (gLogNext + 1) % kLogLines;
  if (gLogCount < kLogLines) {
    gLogCount++;
  }
  if (HackSd.isMounted()) {
    HackSd.appendLine("/logs/activity.log", line);
  }
#else
  (void)line;
#endif
}

void printHelp() {
  Serial.println();
  Serial.println("HackKey RP2350 serial lab");
  Serial.println("  help");
  Serial.println("  status");
  Serial.println("  rgb idle|scan|ok|err|off");
  Serial.println("  sd");
  Serial.println("  hid <text>     type into the focused window after 3 seconds");
  Serial.println("  os             show Windows / macOS / Linux");
  Serial.println("  os win|mac|linux");
  Serial.println("  site <url>     open that page on this PC");
  Serial.println("  notes          open Notepad, TextEdit, or gedit");
  Serial.println("  lock           lock this PC");
  Serial.println("  shot           screenshot on this PC");
  Serial.println("  ducky          run /hid/run.txt from the card");
  Serial.println("  log");
  Serial.println();
  Serial.println("Button: short = next LED color, long = success, double = LED off");
  Serial.println("This board has no Wi-Fi and no BLE.");
}

void printStatus() {
  Serial.printf("Board: %s  firmware %s\n", HACKKEY_BOARD_NAME, FIRMWARE_VERSION);
  Serial.printf("CPU %lu MHz  heap %u\n", rp2040.f_cpu() / 1000000UL, rp2040.getFreeHeap());
  Serial.printf("SD: %s", HackSd.isMounted() ? "mounted" : "not mounted");
  if (HackSd.isMounted()) {
    Serial.printf(" %lu MB", static_cast<unsigned long>(HackSd.sizeMb()));
  }
  Serial.println();
  Serial.printf("HID OS: %s\n", Host.osName());
  Serial.println("Radio: none (no Wi-Fi, no BLE)");
}

void printLog() {
  if (gLogCount == 0) {
    Serial.println("Log empty");
    return;
  }
  const uint8_t start = (gLogCount < kLogLines) ? 0 : gLogNext;
  for (uint8_t i = 0; i < gLogCount; i++) {
    Serial.println(gLog[(start + i) % kLogLines]);
  }
}

void setRgb(const char* name) {
  if (!name) {
    return;
  }
  if (strcmp(name, "idle") == 0) {
    StatusRgb.setPattern(StatusPattern::Idle);
  } else if (strcmp(name, "scan") == 0) {
    StatusRgb.setPattern(StatusPattern::Scanning);
  } else if (strcmp(name, "ok") == 0) {
    StatusRgb.setPattern(StatusPattern::Success);
  } else if (strcmp(name, "err") == 0) {
    StatusRgb.setPattern(StatusPattern::Error);
  } else if (strcmp(name, "off") == 0) {
    StatusRgb.setPattern(StatusPattern::Off);
  } else {
    Serial.println("Use rgb idle|scan|ok|err|off");
    return;
  }
  Serial.printf("LED %s\n", name);
}

void typeAfterDelay(const char* text) {
  if (!text || text[0] == '\0') {
    Serial.println("Usage: hid <text>");
    return;
  }
  Serial.println("Focus a text field on the host.");
  Host.countdown(3, "Type");
  Host.typeLine(text);
  remember("hid type");
  StatusRgb.setPattern(StatusPattern::Success);
}

void runSdScript() {
  static char script[1500];
  if (!HackSd.isMounted()) {
    Serial.println("Insert a FAT32 microSD card");
    return;
  }
  if (!HackSd.readText("/hid/run.txt", script, sizeof(script))) {
    Serial.println("Could not read /hid/run.txt");
    return;
  }
  Host.countdown(3, "Run SD script");
  if (!Ducky.run(script)) {
    Serial.printf("Stopped: %s\n", Ducky.lastError());
    StatusRgb.setPattern(StatusPattern::Error);
    return;
  }
  remember("ducky /hid/run.txt");
  StatusRgb.setPattern(StatusPattern::Success);
}

void handleLine(char* line) {
  while (*line == ' ') {
    line++;
  }
  if (line[0] == '\0') {
    return;
  }

  char* arg = strchr(line, ' ');
  if (arg) {
    *arg++ = '\0';
    while (*arg == ' ') {
      arg++;
    }
  }

  if (strcmp(line, "help") == 0 || strcmp(line, "?") == 0) {
    printHelp();
  } else if (strcmp(line, "status") == 0) {
    printStatus();
  } else if (strcmp(line, "rgb") == 0) {
    setRgb(arg);
  } else if (strcmp(line, "sd") == 0) {
    if (!HackSd.isMounted() && !HackSd.begin()) {
      Serial.println("SD not mounted");
      return;
    }
    HackSd.printRootListing(Serial);
  } else if (strcmp(line, "hid") == 0) {
    typeAfterDelay(arg);
  } else if (strcmp(line, "os") == 0) {
    if (arg && arg[0]) {
      if (!Host.setOsFromName(arg)) {
        Serial.println("Use os win|mac|linux");
        return;
      }
    }
    Serial.printf("HID OS: %s\n", Host.osName());
  } else if (strcmp(line, "site") == 0) {
    if (!arg || arg[0] == '\0') {
      Serial.println("Usage: site <url>");
      return;
    }
    Host.countdown(3, "Open site");
    Host.openUrl(arg);
    remember("hid site");
  } else if (strcmp(line, "notes") == 0) {
    Host.countdown(3, "Open notes");
    Host.openNotes();
    remember("hid notes");
  } else if (strcmp(line, "lock") == 0) {
    Host.countdown(3, "Lock");
    Host.lockScreen();
    remember("hid lock");
  } else if (strcmp(line, "shot") == 0) {
    Host.countdown(3, "Screenshot");
    Host.screenshot();
    remember("hid shot");
  } else if (strcmp(line, "ducky") == 0) {
    runSdScript();
  } else if (strcmp(line, "log") == 0) {
    printLog();
  } else {
    Serial.println("Unknown command. Type help");
  }
}

}  // namespace

void serialLabBegin() {
  Serial.println();
  Serial.printf("%s firmware %s\n", HACKKEY_BOARD_NAME, FIRMWARE_VERSION);
  Serial.println("USB serial console. Type help.");
  Serial.println("This board has no Wi-Fi and no BLE.");
  remember("boot");
}

void serialLabUpdate() {
  StatusRgb.update();
  Buttons.update();

  switch (Buttons.consumeGesture()) {
    case ButtonGesture::Short: {
      static uint8_t color = 0;
      static const uint8_t kPalette[][3] = {
          {214, 255, 63}, {58, 53, 214}, {0, 255, 48}, {196, 55, 42}};
      color = (color + 1) % 4;
      StatusRgb.showColor(kPalette[color][0], kPalette[color][1], kPalette[color][2]);
      Serial.println("Button short");
      remember("button short");
      break;
    }
    case ButtonGesture::Long:
      StatusRgb.setPattern(StatusPattern::Success);
      Serial.println("Button long");
      remember("button long");
      break;
    case ButtonGesture::Double:
      StatusRgb.setPattern(StatusPattern::Off);
      Serial.println("Button double");
      remember("button double");
      break;
    default:
      break;
  }

  while (Serial.available() > 0) {
    const char c = static_cast<char>(Serial.read());
    if (c == '\n' || c == '\r') {
      if (gLineLen > 0) {
        gLine[gLineLen] = '\0';
        handleLine(gLine);
        gLineLen = 0;
      }
    } else if (gLineLen + 1 < kLineMax) {
      gLine[gLineLen++] = c;
    }
  }
}
