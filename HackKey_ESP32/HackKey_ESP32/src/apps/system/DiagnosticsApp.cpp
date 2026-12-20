#include "DiagnosticsApp.h"

#include "config/board_config.h"
#include "../../platform/hal/HalStatusRgb.h"
#include "../../platform/hal/HalWifiAp.h"
#include "../../platform/hal/HalWifiLed.h"
#include "../../core/StorageManager.h"

DiagnosticsApp Diagnostics;

void DiagnosticsApp::addItem(DiagReport& report, const char* name, bool pass, const String& detail) const {
  if (report.count >= sizeof(report.items) / sizeof(report.items[0])) {
    return;
  }
  report.items[report.count].name = name;
  report.items[report.count].pass = pass;
  report.items[report.count].detail = detail;
  report.count++;
}

DiagReport DiagnosticsApp::run(bool peripheralsReady) {
  DiagReport report;

  addItem(report, "Storage",
          Storage.isFlashReady(),
          Storage.getStatusLine());

  addItem(report, "SD Card",
          true,
          Storage.isSdReady() ? "SD detected — Full Mode" : "No SD — Flash Mode (OK)");

  addItem(report, "Wi-Fi AP",
          WifiAp.verifyRunning(),
          WifiAp.verifyRunning() ? WifiAp.getStatusText() : WifiAp.getLastError());

  if (peripheralsReady) {
    StatusRgb.showColor(214, 255, 63);
    delay(120);
    StatusRgb.showColor(58, 53, 214);
    delay(120);
    StatusRgb.setPattern(StatusPattern::Idle);
    addItem(report, "Wi-Fi LED", true, "GPIO 45 WS2812 cycled lime/indigo");
  } else {
    addItem(report, "Wi-Fi LED", false, "Peripherals not ready yet — wait 3s after boot");
  }
  addItem(report, "BOOT Button", true, "Manual — short press cycles the status LED color");

  report.allPass = true;
  for (uint8_t i = 0; i < report.count; i++) {
    if (!report.items[i].pass && report.items[i].name != "BOOT Button") {
      report.allPass = false;
      break;
    }
  }

  return report;
}

String DiagnosticsApp::toJson(const DiagReport& report) const {
  String json = "{\"all_pass\":";
  json += report.allPass ? "true" : "false";
  json += ",\"items\":[";
  for (uint8_t i = 0; i < report.count; i++) {
    if (i > 0) {
      json += ",";
    }
    json += "{\"name\":\"";
    json += report.items[i].name;
    json += "\",\"pass\":";
    json += report.items[i].pass ? "true" : "false";
    json += ",\"detail\":\"";
    json += report.items[i].detail;
    json += "\"}";
  }
  json += "]}";
  return json;
}

String DiagnosticsApp::toText(const DiagReport& report) const {
  String text = "── Hardware Diagnostics ──\n";
  for (uint8_t i = 0; i < report.count; i++) {
    text += report.items[i].pass ? "[PASS] " : "[FAIL] ";
    text += report.items[i].name;
    text += " — ";
    text += report.items[i].detail;
    text += "\n";
  }
  text += report.allPass ? "Overall: PASS\n" : "Overall: ISSUES FOUND\n";
  return text;
}
