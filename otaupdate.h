#pragma once
#include <Arduino.h>

// Over-the-air firmware updates from this project's GitHub Releases.
//
//  * The device fetches OTA_MANIFEST_URL (a tiny JSON file the release workflow
//    attaches to every release: version, url, size, sha256).
//  * If the version is newer, INSTALL downloads the .bin over HTTPS (certificate
//    checked against the built-in CA bundle), hashes it while writing it into the
//    IDLE app slot, and only commits it (and switches the boot slot) if the
//    SHA-256 matches the manifest. Any failure leaves the running firmware alone.
//  * The download URL must live under OTA_URL_PREFIX (this repository's release
//    downloads): a manifest cannot point the device anywhere else.
//  * The repo is public, so no token is stored on the device.
//
// Wi-Fi details come from the phone setup page (wifisetup.h). Sprites use the
// manifest below and are updated before the firmware; both are SHA-256 checked.

#define OTA_MANIFEST_URL "https://github.com/jw-gsl/TamaPoke/releases/latest/download/manifest.json"
#define OTA_URL_PREFIX "https://github.com/jw-gsl/TamaPoke/releases/download/"

// Sprite updates (1.75C): the release carries sprites.txt (file names, sizes, SHA-256).
// Files that are missing or different on the device are downloaded one by one from
// this repository at the release's tag, checked, and swapped in atomically.
#define OTA_SPRITES_URL "https://github.com/jw-gsl/TamaPoke/releases/latest/download/sprites.txt"
#define OTA_SPRITE_URL_PREFIX "https://raw.githubusercontent.com/jw-gsl/TamaPoke/"

enum OtaState : uint8_t {
  OTA_IDLE,
  OTA_CHECK_PENDING,    // requested; runs on a later loop pass so the screen can say "Checking"
  OTA_UPTODATE,
  OTA_AVAILABLE,        // otaInfo().remote is newer; INSTALL is allowed
  OTA_INSTALL_PENDING,
  OTA_INSTALLING,       // otaInfo().done / size = progress
  OTA_DONE,             // new firmware written; restart to run it
  OTA_ERROR             // otaInfo().msg says why
};

struct OtaInfo {
  OtaState state = OTA_IDLE;
  bool firmware = false;     // a newer firmware is available / being installed
  uint16_t files = 0;        // sprite files that need downloading
  uint8_t phase = 0;         // while installing: 0 = sprites, 1 = firmware
  char remote[16] = "";
  char msg[44] = "";
  uint32_t size = 0, done = 0;
};

void otaBegin(const char *localVersion);
void otaRequestCheck();   // checks firmware AND sprites together; INSTALL updates both
void otaRequestInstall();
void otaReset();
// Runs pending blocking work. `tick` is called a few times per second while a
// download is in progress so the UI can repaint.
void otaPoll(void (*tick)());
const OtaInfo &otaInfo();
bool otaBusy();  // radio in use (checking or installing)
