#pragma once
#include <Arduino.h>

// Phone-based Wi-Fi setup. The board starts its own WPA2 network
// ("TamaPoke-Setup", random password shown on its screen) and serves a small
// page at http://192.168.4.1 (a captive portal: most phones open it by
// themselves). The page lists nearby networks and takes the home network's
// name and password. The board tries to connect, and only on success stores
// them (same NVS keys as the serial WIFISSID/WIFIPASS commands, see nettime.h).
// The password is never shown again, printed or sent anywhere.
//
// Needs the radio: refused while a Wi-Fi time sync or Bluetooth is running.

enum WifiSetupState : uint8_t {
  WS_IDLE,        // off
  WS_STARTING,    // requested; the scan + access point start happen in the next poll
  WS_WAITING,     // access point up, waiting for the phone
  WS_CONNECTING,  // phone submitted details; trying them
  WS_SAVED,       // connected and stored
  WS_FAILED,      // could not connect (access point stays up, try again)
  WS_BUSY         // radio in use by time sync or Bluetooth
};

void wifiSetupSetPetSpecies(int16_t dex);  // current pet (0/-1 = none): shown first on the setup page
void wifiSetupRequest();   // start (state -> WS_STARTING)
void wifiSetupStop();      // stop everything, radio off
void wifiSetupPoll();      // call every loop pass while active
bool wifiSetupActive();    // anything but IDLE/SAVED/BUSY needs the loop to keep polling
WifiSetupState wifiSetupState();
const char *wifiSetupApName();
const char *wifiSetupApPass();     // 8 digits (the WPA2 minimum length), valid for this session only
const char *wifiSetupQrText();     // "WIFI:T:WPA;S:...;P:...;;" for the join QR code
const char *wifiSetupLastSsid();   // network last tried (for the screen), not the password
