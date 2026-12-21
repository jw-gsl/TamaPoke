#include "otaupdate.h"
#include "otaversion.h"
#include "nettime.h"
#include "bttime.h"
#include "wifisetup.h"
#include "rtcbat.h"
#include "pin_config.h"
#include "sdmon.h"
#if BOARD_AMOLED_175C
#include <LittleFS.h>
#endif
#include <WiFi.h>
#include <HTTPClient.h>
#include <NetworkClientSecure.h>
#include <Update.h>
#include "mbedtls/sha256.h"

// The standard CA bundle that the IDF build embeds (verifies github.com and the
// object storage its release downloads redirect to).
extern const uint8_t rootca_crt_bundle_start[] asm("_binary_x509_crt_bundle_start");
extern const uint8_t rootca_crt_bundle_end[] asm("_binary_x509_crt_bundle_end");

static OtaInfo info;
static const char *localVersion = "0";
static uint32_t requestedMs = 0;
static char dlUrl[200] = "";
static char dlSha[65] = "";

void otaBegin(const char *v) { localVersion = v; }
const OtaInfo &otaInfo() { return info; }
bool otaBusy() { return info.state == OTA_CHECK_PENDING || info.state == OTA_INSTALL_PENDING || info.state == OTA_INSTALLING; }

static void fail(const char *m) {
  info.state = OTA_ERROR;
  snprintf(info.msg, sizeof(info.msg), "%s", m);
  Serial.printf("ota: %s\n", m);
}

struct SpriteItem {
  char name[16];
  uint32_t size;
  uint8_t hash[32];
};
static SpriteItem *items = nullptr;  // files that need downloading
static uint16_t nItems = 0;
static char spriteTag[28] = "";

static void freeItems() {
  if (items) { free(items); items = nullptr; }
  nItems = 0;
}

void otaReset() {
  info = OtaInfo();
  freeItems();
}

void otaRequestCheck() {
  if (otaBusy()) return;
  otaReset();
  info.state = OTA_CHECK_PENDING;
  requestedMs = millis();
}

void otaRequestInstall() {
  if (info.state != OTA_AVAILABLE) return;
  info.msg[0] = 0;
  info.done = 0;
  info.state = OTA_INSTALL_PENDING;
  requestedMs = millis();
}

static bool batteryOk() {
  int p = batPercent();
  return p < 0 || p >= 25 || batCharging();  // no battery (USB only) is fine
}

static bool connectSta() {
  if (netTimeBusy() || btTimeBusy() || wifiSetupActive()) {
    fail("Radio busy. Try again soon.");
    return false;
  }
  String ssid, pass;
  if (!netTimeCredentials(ssid, pass)) {
    fail("No WiFi saved. Use WIFI first.");
    return false;
  }
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid.c_str(), pass.c_str());
  uint32_t t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < 15000) delay(100);
  if (WiFi.status() != WL_CONNECTED) {
    WiFi.mode(WIFI_OFF);
    fail("Could not join your WiFi.");
    return false;
  }
  return true;
}

static void radioOff() { WiFi.mode(WIFI_OFF); }

static uint32_t fwSize = 0;   // size of the new firmware image (from the manifest)
static uint32_t spriteBytes = 0;

// Fetch the firmware manifest. On success info.remote / fwSize are set and
// info.firmware says whether it is newer. On failure the error is already set.
static bool checkFirmware() {
  if (!connectSta()) return false;
  NetworkClientSecure client;
  client.setCACertBundle(rootca_crt_bundle_start, rootca_crt_bundle_end - rootca_crt_bundle_start);
  HTTPClient http;
  http.setConnectTimeout(8000);
  http.setTimeout(10000);
  http.setFollowRedirects(HTTPC_FORCE_FOLLOW_REDIRECTS);
  http.setUserAgent("TamaPoke-updater");
  if (!http.begin(client, OTA_MANIFEST_URL)) { radioOff(); fail("Could not start request."); return false; }
  int code = http.GET();
  if (code == 404) { http.end(); radioOff(); fail("No release published yet."); return false; }
  if (code != 200) {
    http.end();
    radioOff();
    char m[44];
    snprintf(m, sizeof(m), code > 0 ? "Server answered %d." : "No connection (%d).", code);
    fail(m);
    return false;
  }
  int len = http.getSize();
  if (len <= 0 || len > 2048) { http.end(); radioOff(); fail("Bad update info."); return false; }
  String body = http.getString();
  http.end();
  radioOff();

  char ver[16], url[200], sha[65];
  uint32_t size = 0;
  if (!otaJsonString(body.c_str(), "version", ver, sizeof(ver)) || otaVersionNum(ver) < 0 ||
      !otaJsonString(body.c_str(), "url", url, sizeof(url)) ||
      !otaJsonString(body.c_str(), "sha256", sha, sizeof(sha)) || strlen(sha) != 64 ||
      !otaJsonUInt(body.c_str(), "size", &size) || size < 100000 || size > 0x1F0000) {
    fail("Update info looks wrong.");
    return false;
  }
  if (!otaUrlAllowed(url, OTA_URL_PREFIX)) { fail("Update address not trusted."); return false; }
  snprintf(info.remote, sizeof(info.remote), "%s", ver);
  fwSize = size;
  info.firmware = otaVersionNewer(ver, localVersion);
  snprintf(dlUrl, sizeof(dlUrl), "%s", url);
  snprintf(dlSha, sizeof(dlSha), "%s", sha);
  return true;
}

static bool installFirmware(void (*tick)(), uint32_t base) {
  if (!connectSta()) return false;

  NetworkClientSecure client;
  client.setCACertBundle(rootca_crt_bundle_start, rootca_crt_bundle_end - rootca_crt_bundle_start);
  HTTPClient http;
  http.setConnectTimeout(10000);
  http.setTimeout(15000);
  http.setFollowRedirects(HTTPC_FORCE_FOLLOW_REDIRECTS);
  http.setUserAgent("TamaPoke-updater");
  if (!http.begin(client, dlUrl)) { radioOff(); fail("Could not start download."); return false; }
  int code = http.GET();
  if (code != 200) {
    http.end();
    radioOff();
    char m[44];
    snprintf(m, sizeof(m), "Download failed (%d).", code);
    fail(m);
    return false;
  }
  int total = http.getSize();
  if (total <= 0 || (uint32_t)total != fwSize) { http.end(); radioOff(); fail("Size differs from update info."); return false; }
  if (!Update.begin(fwSize, U_FLASH)) { http.end(); radioOff(); fail("No room for the update."); return false; }

  mbedtls_sha256_context sha;
  mbedtls_sha256_init(&sha);
  mbedtls_sha256_starts(&sha, 0);
  uint8_t *buf = (uint8_t *)malloc(4096);
  if (!buf) { mbedtls_sha256_free(&sha); Update.abort(); http.end(); radioOff(); fail("Out of memory."); return false; }
  WiFiClient *stream = http.getStreamPtr();
  uint32_t lastData = millis(), lastTick = 0;
  bool ok = true;
  uint32_t got = 0;
  while (got < fwSize) {
    int avail = stream->available();
    if (avail > 0) {
      size_t want = min((size_t)avail, min((size_t)4096, (size_t)(fwSize - got)));
      int n = stream->readBytes(buf, want);
      if (n <= 0) continue;
      mbedtls_sha256_update(&sha, buf, n);
      if (Update.write(buf, n) != (size_t)n) { ok = false; fail("Write to flash failed."); break; }
      got += n;
      info.done = base + got;
      lastData = millis();
    } else {
      if (!http.connected() && stream->available() == 0) { ok = false; fail("Connection dropped."); break; }
      if (millis() - lastData > 20000) { ok = false; fail("Download stalled."); break; }
      delay(2);
    }
    yield();
    if (tick && millis() - lastTick > 300) {
      lastTick = millis();
      tick();
    }
  }
  free(buf);
  http.end();
  radioOff();
  uint8_t digest[32];
  mbedtls_sha256_finish(&sha, digest);
  mbedtls_sha256_free(&sha);
  if (!ok) { Update.abort(); return false; }
  if (!otaHexEquals(digest, dlSha)) {  // checked BEFORE the new slot becomes bootable
    Update.abort();
    fail("Checksum mismatch. Not installed.");
    return false;
  }
  if (!Update.end(false)) { fail("Could not finish the update."); return false; }
  Serial.println("ota: firmware written");
  return true;
}

#if BOARD_AMOLED_175C
// ---------------------------------------------------------------------------
// Sprites
// ---------------------------------------------------------------------------
static bool localMatches(const SpriteItem &it) {
  char path[32];
  snprintf(path, sizeof(path), "/mons/%s", it.name);
  File f = LittleFS.open(path, FILE_READ);
  if (!f || f.size() != it.size) return false;
  mbedtls_sha256_context c;
  mbedtls_sha256_init(&c);
  mbedtls_sha256_starts(&c, 0);
  uint8_t buf[1024];
  int n;
  while ((n = f.read(buf, sizeof(buf))) > 0) mbedtls_sha256_update(&c, buf, n);
  uint8_t d[32];
  mbedtls_sha256_finish(&c, d);
  mbedtls_sha256_free(&c);
  f.close();
  return memcmp(d, it.hash, 32) == 0;
}

static bool checkSprites(void (*tick)()) {
  if (!connectSta()) return false;
  NetworkClientSecure client;
  client.setCACertBundle(rootca_crt_bundle_start, rootca_crt_bundle_end - rootca_crt_bundle_start);
  HTTPClient http;
  http.setConnectTimeout(8000);
  http.setTimeout(10000);
  http.setFollowRedirects(HTTPC_FORCE_FOLLOW_REDIRECTS);
  http.setUserAgent("TamaPoke-updater");
  if (!http.begin(client, OTA_SPRITES_URL)) { radioOff(); fail("Could not start request."); return false; }
  int code = http.GET();
  if (code == 404) { http.end(); radioOff(); return true; }  // older release without a sprite list: nothing to do
  if (code != 200) {
    http.end();
    radioOff();
    char m[44];
    snprintf(m, sizeof(m), code > 0 ? "Server answered %d." : "No connection (%d).", code);
    fail(m);
    return false;
  }
  const size_t CAP = 600;
  items = (SpriteItem *)(psramFound() ? ps_malloc(CAP * sizeof(SpriteItem)) : malloc(CAP * sizeof(SpriteItem)));
  if (!items) { http.end(); radioOff(); fail("Out of memory."); return false; }
  nItems = 0;

  WiFiClient *stream = http.getStreamPtr();
  char line[160];
  size_t ll = 0;
  bool header = false, bad = false;
  uint32_t lastData = millis(), total = 0;
  while ((http.connected() || stream->available()) && !bad) {
    int avail = stream->available();
    if (avail <= 0) {
      if (millis() - lastData > 15000) { bad = true; break; }
      delay(2);
      continue;
    }
    lastData = millis();
    while (avail-- > 0 && !bad) {
      int ch = stream->read();
      if (ch < 0) break;
      if (++total > 80000) { bad = true; break; }
      if (ch != '\n') {
        if (ll + 1 < sizeof(line)) line[ll++] = (char)ch;
        else bad = true;
        continue;
      }
      line[ll] = 0;
      ll = 0;
      if (line[0] == 0 || line[0] == '\r') continue;
      if (!header) {
        int fmt = 0;
        if (!otaParseSpriteHeader(line, &fmt, spriteTag, sizeof(spriteTag))) { bad = true; break; }
        if (fmt != OTA_SPRITE_FORMAT) { http.end(); radioOff(); fail("Needs newer firmware first."); return false; }
        header = true;
        continue;
      }
      char name[16], hex[65];
      uint32_t size;
      SpriteItem &it = items[nItems];
      if (nItems >= CAP || !otaParseSpriteLine(line, name, sizeof(name), &size, hex) ||
          !otaHexToBytes(hex, it.hash)) { bad = true; break; }
      strcpy(it.name, name);
      it.size = size;
      nItems++;
    }
  }
  http.end();
  radioOff();
  if (bad || !header || nItems == 0) { freeItems(); fail("Sprite list looks wrong."); return false; }

  // compare with what is on the device (radio is off while the files are hashed)
  uint16_t total_files = nItems, keep = 0;
  uint32_t need = 0, lastTick = 0;
  info.size = total_files;
  for (uint16_t i = 0; i < total_files; i++) {
    info.done = i;
    if (tick && millis() - lastTick > 300) { lastTick = millis(); tick(); }
    if (!localMatches(items[i])) {
      items[keep++] = items[i];
      need += items[i].size;
    }
  }
  nItems = keep;
  info.files = keep;
  spriteBytes = need;
  info.done = 0;
  info.size = 0;
  if (keep == 0) freeItems();
  return true;
}

static bool freeSpaceFor(uint32_t bytes) {
  return LittleFS.totalBytes() - LittleFS.usedBytes() >= bytes + 24 * 1024;
}

static bool installSprites(void (*tick)()) {
  if (!connectSta()) return false;

  NetworkClientSecure client;
  client.setCACertBundle(rootca_crt_bundle_start, rootca_crt_bundle_end - rootca_crt_bundle_start);
  HTTPClient http;
  http.setReuse(true);  // one TLS session for every file
  http.setConnectTimeout(10000);
  http.setTimeout(15000);
  http.setFollowRedirects(HTTPC_FORCE_FOLLOW_REDIRECTS);
  http.setUserAgent("TamaPoke-updater");
  uint8_t *buf = (uint8_t *)malloc(4096);
  if (!buf) { radioOff(); fail("Out of memory."); return false; }
  uint32_t lastTick = 0;
  uint16_t doneFiles = 0;

  for (uint16_t i = 0; i < nItems; i++) {
    const SpriteItem &it = items[i];
    char url[160], tmp[40], dst[32];
    snprintf(url, sizeof(url), "%s%s/tools/sdcard/mons/%s", OTA_SPRITE_URL_PREFIX, spriteTag, it.name);
    snprintf(tmp, sizeof(tmp), "/mons/%s.tmp", it.name);
    snprintf(dst, sizeof(dst), "/mons/%s", it.name);
    if (!otaUrlAllowed(url, OTA_SPRITE_URL_PREFIX)) { fail("Sprite address not trusted."); break; }
    if (!freeSpaceFor(it.size)) { fail("Sprite storage is full."); break; }
    if (!http.begin(client, url)) { fail("Could not start download."); break; }
    int code = http.GET();
    if (code != 200) {
      http.end();
      char m[44];
      if (code == 404) snprintf(m, sizeof(m), "%s not found.", it.name);
      else snprintf(m, sizeof(m), "Download failed (%d).", code);
      fail(m);
      break;
    }
    int total = http.getSize();
    File f = LittleFS.open(tmp, FILE_WRITE);
    if (!f || (total > 0 && (uint32_t)total != it.size)) {
      if (f) f.close();
      LittleFS.remove(tmp);
      http.end();
      fail("Size differs from sprite list.");
      break;
    }
    mbedtls_sha256_context sha;
    mbedtls_sha256_init(&sha);
    mbedtls_sha256_starts(&sha, 0);
    WiFiClient *stream = http.getStreamPtr();
    uint32_t got = 0, lastData = millis();
    bool ok = true;
    while (got < it.size) {
      int avail = stream->available();
      if (avail > 0) {
        size_t want = min((size_t)avail, min((size_t)4096, (size_t)(it.size - got)));
        int n = stream->readBytes(buf, want);
        if (n <= 0) continue;
        mbedtls_sha256_update(&sha, buf, n);
        if (f.write(buf, n) != (size_t)n) { ok = false; fail("Write to flash failed."); break; }
        got += n;
        info.done += n;
        lastData = millis();
      } else {
        if (!http.connected() && stream->available() == 0) { ok = false; fail("Connection dropped."); break; }
        if (millis() - lastData > 20000) { ok = false; fail("Download stalled."); break; }
        delay(2);
      }
      yield();
      if (tick && millis() - lastTick > 300) { lastTick = millis(); tick(); }
    }
    f.close();
    http.end();
    uint8_t d[32];
    mbedtls_sha256_finish(&sha, d);
    mbedtls_sha256_free(&sha);
    if (ok && memcmp(d, it.hash, 32) != 0) { ok = false; fail("Checksum mismatch. Skipped."); }
    if (!ok) { LittleFS.remove(tmp); break; }
    LittleFS.remove(dst);
    if (!LittleFS.rename(tmp, dst)) { LittleFS.remove(tmp); fail("Could not store the file."); break; }
    doneFiles++;
  }
  free(buf);
  radioOff();
  if (doneFiles) sdDirty = true;  // reload thumbnails and the current sprite (also after a partial run)
  if (info.state == OTA_ERROR) return false;
  Serial.printf("ota: %u sprite files installed\n", (unsigned)doneFiles);
  return true;
}
#else
static bool checkSprites(void (*)()) { return true; }  // sprites live in flash on the 1.75C only
static bool installSprites(void (*)()) { return true; }
#endif

// one check covers firmware and sprites
static void checkNow(void (*tick)()) {
  if (!checkFirmware()) return;
  if (!checkSprites(tick)) return;
  if (!info.firmware && info.files == 0) {
    info.state = OTA_UPTODATE;
    freeItems();
    return;
  }
  info.size = spriteBytes + (info.firmware ? fwSize : 0);
  info.done = 0;
  info.state = OTA_AVAILABLE;
}

// sprites first, firmware last: the firmware switch restarts the board
static void installNow(void (*tick)()) {
  if (!batteryOk()) { fail("Battery too low (25% needed)."); return; }
  info.state = OTA_INSTALLING;
  info.done = 0;
  if (tick) tick();
  if (info.files > 0) {
    info.phase = 0;
    if (!installSprites(tick)) return;
    info.done = spriteBytes;
  }
  if (info.firmware) {
    info.phase = 1;
    if (!installFirmware(tick, info.done)) return;
  }
  info.state = OTA_DONE;
}

void otaPoll(void (*tick)()) {
  if ((info.state == OTA_CHECK_PENDING || info.state == OTA_INSTALL_PENDING) && millis() - requestedMs < 250) return;  // let one frame show "working"
  if (info.state == OTA_CHECK_PENDING) checkNow(tick);
  else if (info.state == OTA_INSTALL_PENDING) installNow(tick);
}
