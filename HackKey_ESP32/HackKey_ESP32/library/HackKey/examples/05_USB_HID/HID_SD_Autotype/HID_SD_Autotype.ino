/*
 * HackKey release 1.0.0 example
 * -------------------------------------------------------------------------
 * FEATURE: Type a microSD text file on the host
 * FULL FIRMWARE: Keys page and Library page
 *
 * WHAT IT DOES:
 * Plug the HackKey cable or dongle into the host PC. The sketch reads
 * /hid/type.txt from the microSD card and types that text into the focused
 * window. Edit the file on the card when the text needs to change.
 *
 * BEFORE UPLOAD (Arduino IDE -> Tools):
 *   Board ................ ESP32S3 Dev Module
 *   USB CDC On Boot ...... Enabled
 *   USB Mode ............. USB-OTG (TinyUSB)
 *
 * HOW TO RUN:
 *   1. Insert a FAT32 microSD card
 *   2. File -> Examples -> HackKey -> 05_USB_HID -> HID_SD_Autotype
 *   3. Upload and open Serial Monitor @ 115200 baud
 *   4. Focus a text field on the host before the countdown ends
 *   5. Later, edit /hid/type.txt on the card and reset the board
 *
 * LIBRARIES: HackKey
 * INDEX: library/HackKey/EXAMPLES.md | docs/CUSTOM_DEVELOPMENT.md
 * ETHICS: Types only on the PC this cable or dongle is plugged into.
 */

#include <HackKey.h>
#include <HackKeyUsb.h>

static const char* kPath = "/hid/type.txt";
static const char* kSample = "HackKey SD autotype ready\n";
static char gText[1500];

void typeFileText(const char* text) {
  const char* cursor = text;
  char line[160];
  while (*cursor) {
    size_t n = 0;
    while (*cursor && *cursor != '\n' && n + 1 < sizeof(line)) {
      if (*cursor != '\r') {
        line[n++] = *cursor;
      }
      cursor++;
    }
    line[n] = '\0';
    if (*cursor == '\n') {
      cursor++;
      Host.typeLine(line);
    } else {
      Host.typeText(line);
    }
  }
}

void setup() {
  Serial.begin(115200);
  delay(800);
  Serial.println();
  Serial.println("HackKey — SD autotype");

  UsbHid.begin();
  StatusRgb.begin(40);
  StatusRgb.setPattern(StatusPattern::Scanning);

  if (!HackSd.begin()) {
    StatusRgb.setPattern(StatusPattern::Error);
    Serial.println("Insert a FAT32 microSD card and reset.");
    return;
  }

  HackSd.makeFolder("/hid");
  if (!HackSd.exists(kPath)) {
    HackSd.writeText(kPath, kSample);
    Serial.println("Wrote sample /hid/type.txt");
  }

  if (!HackSd.readText(kPath, gText, sizeof(gText))) {
    StatusRgb.setPattern(StatusPattern::Error);
    Serial.println("Could not read /hid/type.txt, or the file is too large.");
    return;
  }

  Serial.println("Focus a text field on the host.");
  Host.countdown(5, "Type SD file");
  typeFileText(gText);
  StatusRgb.setPattern(StatusPattern::Success);
  Serial.println("Typed /hid/type.txt");
}

void loop() {
  StatusRgb.update();
  delay(20);
}
