#include "otaupdate.h"
#include "otaversion.h"
#include "nettime.h"
#include "bttime.h"
#include "wifisetup.h"
#include "rtcbat.h"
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

void otaReset() {
  info = OtaInfo();
}

void otaRequestCheck() {
  if (otaBusy()) return;
  info = OtaInfo();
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

static void checkNow() {
  if (!connectSta()) return;
  NetworkClientSecure client;
  client.setCACertBundle(rootca_crt_bundle_start, rootca_crt_bundle_end - rootca_crt_bundle_start);
  HTTPClient http;
  http.setConnectTimeout(8000);
  http.setTimeout(10000);
  http.setFollowRedirects(HTTPC_FORCE_FOLLOW_REDIRECTS);
  http.setUserAgent("TamaPoke-updater");
  if (!http.begin(client, OTA_MANIFEST_URL)) { radioOff(); fail("Could not start request."); return; }
  int code = http.GET();
  if (code == 404) { http.end(); radioOff(); fail("No release published yet."); return; }
  if (code != 200) {
    http.end();
    radioOff();
    char m[44];
    snprintf(m, sizeof(m), code > 0 ? "Server answered %d." : "No connection (%d).", code);
    fail(m);
    return;
  }
  int len = http.getSize();
  if (len <= 0 || len > 2048) { http.end(); radioOff(); fail("Bad update info."); return; }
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
    return;
  }
  if (!otaUrlAllowed(url, OTA_URL_PREFIX)) { fail("Update address not trusted."); return; }
  snprintf(info.remote, sizeof(info.remote), "%s", ver);
  info.size = size;
  if (!otaVersionNewer(ver, localVersion)) {
    info.state = OTA_UPTODATE;
    return;
  }
  snprintf(dlUrl, sizeof(dlUrl), "%s", url);
  snprintf(dlSha, sizeof(dlSha), "%s", sha);
  info.state = OTA_AVAILABLE;
}

static void installNow(void (*tick)()) {
  if (!batteryOk()) { fail("Battery too low (25% needed)."); return; }
  if (!connectSta()) return;
  info.state = OTA_INSTALLING;
  info.done = 0;
  if (tick) tick();

  NetworkClientSecure client;
  client.setCACertBundle(rootca_crt_bundle_start, rootca_crt_bundle_end - rootca_crt_bundle_start);
  HTTPClient http;
  http.setConnectTimeout(10000);
  http.setTimeout(15000);
  http.setFollowRedirects(HTTPC_FORCE_FOLLOW_REDIRECTS);
  http.setUserAgent("TamaPoke-updater");
  if (!http.begin(client, dlUrl)) { radioOff(); fail("Could not start download."); return; }
  int code = http.GET();
  if (code != 200) {
    http.end();
    radioOff();
    char m[44];
    snprintf(m, sizeof(m), "Download failed (%d).", code);
    fail(m);
    return;
  }
  int total = http.getSize();
  if (total <= 0 || (uint32_t)total != info.size) { http.end(); radioOff(); fail("Size differs from update info."); return; }
  if (!Update.begin(info.size, U_FLASH)) { http.end(); radioOff(); fail("No room for the update."); return; }

  mbedtls_sha256_context sha;
  mbedtls_sha256_init(&sha);
  mbedtls_sha256_starts(&sha, 0);
  uint8_t *buf = (uint8_t *)malloc(4096);
  if (!buf) { mbedtls_sha256_free(&sha); Update.abort(); http.end(); radioOff(); fail("Out of memory."); return; }
  WiFiClient *stream = http.getStreamPtr();
  uint32_t lastData = millis(), lastTick = 0;
  bool ok = true;
  while (info.done < info.size) {
    int avail = stream->available();
    if (avail > 0) {
      size_t want = min((size_t)avail, min((size_t)4096, (size_t)(info.size - info.done)));
      int n = stream->readBytes(buf, want);
      if (n <= 0) continue;
      mbedtls_sha256_update(&sha, buf, n);
      if (Update.write(buf, n) != (size_t)n) { ok = false; fail("Write to flash failed."); break; }
      info.done += n;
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
  if (!ok) { Update.abort(); return; }
  if (!otaHexEquals(digest, dlSha)) {  // checked BEFORE the new slot becomes bootable
    Update.abort();
    fail("Checksum mismatch. Not installed.");
    return;
  }
  if (!Update.end(false)) { fail("Could not finish the update."); return; }
  info.state = OTA_DONE;
  Serial.println("ota: installed, restart to run it");
}

void otaPoll(void (*tick)()) {
  if ((info.state == OTA_CHECK_PENDING || info.state == OTA_INSTALL_PENDING) && millis() - requestedMs < 250) return;  // let one frame show "working"
  if (info.state == OTA_CHECK_PENDING) checkNow();
  else if (info.state == OTA_INSTALL_PENDING) installNow(tick);
}
