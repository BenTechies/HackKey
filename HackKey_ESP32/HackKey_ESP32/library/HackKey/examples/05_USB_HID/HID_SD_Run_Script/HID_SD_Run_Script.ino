/*
 * HackKey release 1.0.0 example
 * -------------------------------------------------------------------------
 * FEATURE: Run a Ducky Script from the microSD card
 * FULL FIRMWARE: Keys page, payload runner
 *
 * WHAT IT DOES:
 * Plug the HackKey cable or dongle into the host PC. The sketch reads
 * /hid/run.txt from the microSD card and runs that Ducky Script.
 * Edit the file on the card when the script needs to change.
 *
 * BEFORE UPLOAD (Arduino IDE -> Tools):
 *   Board ................ ESP32S3 Dev Module
 *   USB CDC On Boot ...... Enabled
 *   USB Mode ............. USB-OTG (TinyUSB)
 *
 * HOW TO RUN:
 *   1. Insert a FAT32 microSD card
 *   2. File -> Examples -> HackKey -> 05_USB_HID -> HID_SD_Run_Script
 *   3. Upload and open Serial Monitor @ 115200 baud
 *   4. Optional: send w, m, or l to select Windows, macOS, or Linux
 *   5. Leave the host ready before the countdown ends
 *   6. Later, edit /hid/run.txt on the card and reset the board
 *
 * LIBRARIES: HackKey
 * INDEX: library/HackKey/EXAMPLES.md | docs/CUSTOM_DEVELOPMENT.md
 * ETHICS: The script types on the PC this cable or dongle is plugged into.
 *         Run only scripts you wrote.
 */

#include <HackKey.h>
#include <HackKeyUsb.h>

static const char* kPath = "/hid/run.txt";
static const char* kSample =
    "REM HackKey SD script\n"
    "DELAY 400\n"
    "STRINGLN HackKey SD script ready\n";
static char gScript[1500];

void applyOsCommand(char cmd) {
  if (cmd == 'w' || cmd == 'W') {
    Host.setOs(HackOs::Windows);
  } else if (cmd == 'm' || cmd == 'M') {
    Host.setOs(HackOs::MacOS);
  } else if (cmd == 'l' || cmd == 'L') {
    Host.setOs(HackOs::Linux);
  } else {
    return;
  }
  Serial.printf("Host OS: %s\n", Host.osName());
}

void waitForOsChoice() {
  Serial.println("Send w, m, or l within 4 seconds to select the host OS.");
  const uint32_t until = millis() + 4000;
  while (static_cast<int32_t>(until - millis()) > 0) {
    StatusRgb.update();
    if (Serial.available()) {
      applyOsCommand(static_cast<char>(Serial.read()));
    }
    delay(20);
  }
}

void setup() {
  Serial.begin(115200);
  delay(800);
  Serial.println();
  Serial.println("HackKey — SD Ducky Script");

  UsbHid.begin();
  StatusRgb.begin(40);
  StatusRgb.setPattern(StatusPattern::Scanning);
  Host.setOs(HackOs::Windows);

  if (!HackSd.begin()) {
    StatusRgb.setPattern(StatusPattern::Error);
    Serial.println("Insert a FAT32 microSD card and reset.");
    return;
  }

  HackSd.makeFolder("/hid");
  if (!HackSd.exists(kPath)) {
    HackSd.writeText(kPath, kSample);
    Serial.println("Wrote sample /hid/run.txt");
  }

  if (!HackSd.readText(kPath, gScript, sizeof(gScript))) {
    StatusRgb.setPattern(StatusPattern::Error);
    Serial.println("Could not read /hid/run.txt, or the file is too large.");
    return;
  }

  waitForOsChoice();
  Serial.printf("Host OS: %s\n", Host.osName());
  Host.countdown(5, "Run SD script");
  if (!Ducky.run(gScript)) {
    StatusRgb.setPattern(StatusPattern::Error);
    Serial.printf("Stopped: %s\n", Ducky.lastError());
    return;
  }

  StatusRgb.setPattern(StatusPattern::Success);
  Serial.println("Script finished. Reset the board to run it again.");
}

void loop() {
  StatusRgb.update();
  delay(20);
}
