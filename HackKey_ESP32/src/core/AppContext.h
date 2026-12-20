#pragma once

#ifndef HACKKEY_APP_CONTEXT_H
#define HACKKEY_APP_CONTEXT_H

#include "config/board_config.h"
#include "config/user_config.h"

#include <Arduino.h>

struct HackKeyConfig {
  char ownerName[64];
  char title[64];
  char company[64];
  char email[96];
  char phone[32];
  char website[128];
  char linkedin[128];
  char github[128];
  char bio[256];
  char apSsid[32];
  char apPassword[64];
  char staSsid[33];
  char staPassword[64];
  bool staCredentialsSaved;
  char labModePin[16];
  uint8_t apChannel;
  uint8_t ledBrightness;
  uint8_t bootStatusPattern;
  uint8_t bootLedR;
  uint8_t bootLedG;
  uint8_t bootLedB;
  uint8_t wifiLedPattern;
  uint8_t wifiLedR;
  uint8_t wifiLedG;
  uint8_t wifiLedB;
  uint8_t wifiStatusPattern;
  uint8_t scanLedR;
  uint8_t scanLedG;
  uint8_t scanLedB;
  bool bootAnimation;
  bool activityLogging;
  bool firstBootComplete;
  bool captivePortalEnabled;
  uint8_t deviceMode;
  uint8_t hidTargetOs;
};

struct AppContext {
  HackKeyConfig config;

  void applyUserConfigDefaults();
};

#endif  // HACKKEY_APP_CONTEXT_H
