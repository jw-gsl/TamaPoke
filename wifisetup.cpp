#include "wifisetup.h"
#include "nettime.h"
#include "bttime.h"
#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <esp_random.h>
#include "species.h"  // the firmware's own 16x16 UI icons + palette
#include "sdmon.h"    // thumbs: the gallery thumbnails already on the device

static const char *kApName = "TamaPoke-Setup";
static const uint32_t kSessionMs = 5UL * 60UL * 1000UL;  // the page closes itself after 5 min
static const uint32_t kConnectMs = 15000;

static WebServer *srv = nullptr;
static DNSServer *dns = nullptr;
static WifiSetupState st = WS_IDLE;
static char apPass[9] = "";
static char lastSsid[33] = "";
static String pendSsid, pendPass;
static String netOptions;  // <option> list from the scan
static uint32_t startedMs = 0, connectMs = 0, requestedMs = 0;

static String htmlEscape(const String &s) {
  String o;
  o.reserve(s.length() + 8);
  for (size_t i = 0; i < s.length(); i++) {
    char c = s[i];
    if (c == '&') o += "&amp;";
    else if (c == '<') o += "&lt;";
    else if (c == '>') o += "&gt;";
    else if (c == '"') o += "&quot;";
    else if (c == '\'') o += "&#39;";
    else o += c;
  }
  return o;
}

// 16x16 icon map (the same sprites the device UI draws) -> inline pixel SVG
static String iconSvg(const char *const *map) {
  String o = F("<svg viewBox='0 0 16 16' width=44 height=44 shape-rendering=crispEdges>");
  for (int y = 0; y < 16; y++) {
    int x = 0;
    while (x < 16) {
      char ch = map[y][x];
      if (ch == '.' || ch == ' ') { x++; continue; }
      int x1 = x;
      while (x1 < 16 && map[y][x1] == ch) x1++;
      uint16_t c = spriteColor(ch);
      uint8_t r5 = (c >> 11) & 31, g6 = (c >> 5) & 63, b5 = c & 31;
      char hex[8];
      snprintf(hex, sizeof(hex), "%02x%02x%02x", (r5 << 3) | (r5 >> 2), (g6 << 2) | (g6 >> 4), (b5 << 3) | (b5 >> 2));
      o += "<rect x=" + String(x) + " y=" + String(y) + " width=" + String(x1 - x) + " height=1 fill=#" + hex + "/>";
      x = x1;
    }
  }
  o += "</svg>";
  return o;
}

static String brandIcons;    // built once per setup session
static String brandSprites;
static int16_t petDex = 0;

// Gallery thumbnail (TPTH blob: w,h,palCount,pal[],idx[]; 0xFF = transparent)
// -> inline pixel SVG, one <path> per palette colour. These are the sprites the
// device already holds in flash; nothing new is drawn or stored.
static String thumbSvg(const uint8_t *b) {
  uint8_t w = b[0], h = b[1], n = b[2];
  const uint8_t *pal = b + 3;
  const uint8_t *d = pal + n * 2;
  String o = "<svg viewBox='0 0 " + String(w) + " " + String(h) + "' width=72 height=72 shape-rendering=crispEdges>";
  for (int k = 0; k < n; k++) {
    String path;
    for (int y = 0; y < h; y++) {
      int x = 0;
      while (x < w) {
        if (d[y * w + x] != k) { x++; continue; }
        int x1 = x;
        while (x1 < w && d[y * w + x1] == k) x1++;
        path += "M" + String(x) + " " + String(y) + "h" + String(x1 - x) + "v1h-" + String(x1 - x) + "z";
        x = x1;
      }
    }
    if (!path.length()) continue;
    uint16_t c = (uint16_t)(pal[k * 2] | (pal[k * 2 + 1] << 8));
    uint8_t r5 = (c >> 11) & 31, g6 = (c >> 5) & 63, b5 = c & 31;
    char hex[8];
    snprintf(hex, sizeof(hex), "%02x%02x%02x", (r5 << 3) | (r5 >> 2), (g6 << 2) | (g6 >> 4), (b5 << 3) | (b5 >> 2));
    o += "<path fill=#" + String(hex) + " d='" + path + "'/>";
  }
  o += "</svg>";
  return o;
}

// up to 4 buddies: the current pet first, then Pikachu and the three classic starters
static String buildSprites() {
  int16_t list[5];
  int n = 0;
  if (petDex >= 1) list[n++] = petDex;
  static const int16_t defaults[4] = { 25, 1, 4, 7 };
  for (int i = 0; i < 4 && n < 4; i++) {
    bool dup = false;
    for (int k = 0; k < n; k++)
      if (list[k] == defaults[i]) dup = true;
    if (!dup) list[n++] = defaults[i];
  }
  String o;
  for (int i = 0; i < n && i < 4; i++) {
    const uint8_t *b = thumbs.get(list[i]);
    if (!b) continue;
    o += "<span class=pal>" + thumbSvg(b) + "</span>";
  }
  return o;
}
void wifiSetupSetPetSpecies(int16_t dex) { petDex = dex; }

// TamaPoke look: the device's cream background, chunky ink outlines, rounded
// white buttons, green action colour and the four stat bars. Original artwork
// only: the wordmark is CSS text and the icons are this project's own sprites.
static String pageShell(const String &body) {
  String h = F("<!doctype html><html><head><meta charset=utf-8><meta name=viewport content='width=device-width,initial-scale=1'>"
               "<title>TamaPoke Wi-Fi</title><style>"
               ":root{--ink:#2a2a36;--cream:#f2efe1;--green:#58b868;--red:#e8503a;--amber:#e8a23c;--blue:#4f93c4}"
               "*{box-sizing:border-box}body{margin:0;background:var(--cream);color:var(--ink);font-family:ui-monospace,Menlo,Consolas,monospace}"
               ".wrap{max-width:460px;margin:0 auto;padding:22px 18px 40px}"
               ".logo{font-size:34px;font-weight:900;letter-spacing:3px;text-align:center;margin:6px 0 2px}"
               ".logo b{color:var(--red);text-shadow:3px 3px 0 var(--ink)}.logo i{font-style:normal;text-shadow:3px 3px 0 #c9c3a8}"
               ".sub{text-align:center;font-size:13px;letter-spacing:2px;color:#6b6a74;margin-bottom:14px}"
               ".pals{display:flex;justify-content:center;gap:8px;margin:10px 0 4px}"
               ".pal{background:#fff;border:3px solid var(--ink);border-radius:14px;padding:6px;animation:bob 1s steps(2) infinite}"
               ".pal:nth-child(even){animation-delay:.5s}@keyframes bob{50%{transform:translateY(-5px)}}"
               ".icons{display:flex;justify-content:center;gap:10px;margin:8px 0 14px}"
               ".icons span{background:#fff;border:3px solid var(--ink);border-radius:12px;padding:6px 6px 2px}"
               ".bars{margin:0 0 16px}.bar{display:flex;align-items:center;gap:8px;margin:5px 0;font-size:11px;letter-spacing:1px}"
               ".bar em{font-style:normal;width:38px}.bar div{flex:1;height:10px;background:#d8d2bd;border:2px solid var(--ink);border-radius:6px;overflow:hidden}"
               ".bar div u{display:block;height:100%}"
               ".card{background:#fff;border:3px solid var(--ink);border-radius:14px;padding:18px}"
               "h1{font-size:19px;margin:0 0 8px;letter-spacing:1px}p{line-height:1.45;font-size:14px}"
               "label{display:block;margin:16px 0 6px;font-weight:700;font-size:13px;letter-spacing:1px}"
               "select,input{width:100%;padding:12px;font-size:16px;font-family:inherit;color:var(--ink);background:var(--cream);border:3px solid var(--ink);border-radius:10px}"
               "button{margin-top:22px;width:100%;padding:14px;font-size:17px;font-family:inherit;font-weight:900;letter-spacing:2px;"
               "text-transform:uppercase;color:#fff;background:var(--green);border:3px solid var(--ink);border-radius:14px;box-shadow:0 4px 0 var(--ink)}"
               "button:active{transform:translateY(3px);box-shadow:0 1px 0 var(--ink)}"
               ".s{color:#6b6a74;font-size:12px}a{color:var(--blue)}"
               ".chk{display:flex;align-items:center;gap:10px;margin:10px 0 0;font-size:12px}.chk input{width:22px;height:22px;padding:0;accent-color:var(--green)}"
               "</style></head><body><div class=wrap>"
               "<div class=logo><i>TAMA</i><b>POKE</b></div><div class=sub>WI-FI SETUP</div>");
  h += F("<div class=pals>");
  h += brandSprites;
  h += F("</div><div class=icons>");
  h += brandIcons;
  h += F("</div><div class=bars>"
         "<div class=bar><em>FOOD</em><div><u style='width:92%;background:var(--green)'></u></div></div>"
         "<div class=bar><em>JOY</em><div><u style='width:74%;background:var(--amber)'></u></div></div>"
         "<div class=bar><em>ENE</em><div><u style='width:86%;background:var(--blue)'></u></div></div>"
         "<div class=bar><em>HYG</em><div><u style='width:100%;background:var(--green)'></u></div></div></div>"
         "<div class=card>");
  h += body;
  h += F("</div></div></body></html>");
  return h;
}

static void handleRoot() {
  String b = F("<h1>CONNECT YOUR PET</h1><p>Pick your home network (2.4 GHz) and enter its password. "
               "TamaPoke uses it to set its clock and to check for updates.</p><form method=post action=/save>"
               "<label>NETWORK</label><select name=s>");
  b += netOptions.length() ? netOptions : F("<option value=''>(no networks found)</option>");
  b += F("</select><label>OR TYPE THE NAME</label><input name=m maxlength=32 autocapitalize=off autocorrect=off>"
         "<label>PASSWORD</label><input id=pw name=p type=password maxlength=63 autocapitalize=off autocorrect=off>"
         "<label class=chk><input type=checkbox onclick=\"document.getElementById('pw').type=this.checked?'text':'password'\"> SHOW PASSWORD</label>"
         "<button type=submit>Connect</button></form><p class=s>Your details stay on the device and are only used to join your network.</p>");
  srv->send(200, "text/html", pageShell(b));
}

static void handleSave() {
  if (st == WS_CONNECTING) {
    srv->send(200, "text/html", pageShell(F("<h1>STILL TRYING...</h1><p>Watch the TamaPoke screen.</p>")));
    return;
  }
  String ssid = srv->arg("m");
  if (ssid.length() == 0) ssid = srv->arg("s");
  String pass = srv->arg("p");
  if (ssid.length() == 0 || ssid.length() > 32 || pass.length() > 63) {
    srv->send(400, "text/html", pageShell(F("<h1>CHECK THE DETAILS</h1><p>The name must be 1-32 characters and the password at most 63.</p><p><a href=/>Back</a></p>")));
    return;
  }
  pendSsid = ssid;
  pendPass = pass;
  strncpy(lastSsid, ssid.c_str(), sizeof(lastSsid) - 1);
  lastSsid[sizeof(lastSsid) - 1] = 0;
  st = WS_CONNECTING;
  connectMs = millis();
  WiFi.begin(pendSsid.c_str(), pendPass.c_str());
  srv->send(200, "text/html", pageShell(F("<h1>TRYING TO CONNECT...</h1><p>Look at the TamaPoke screen: it says <b>CONNECTED</b> when it worked. "
                                           "If it says it could not connect, reload this page and try again.</p>")));
}

static void handleRedirect() {  // captive portal: every unknown URL goes to the form
  srv->sendHeader("Location", "http://192.168.4.1/", true);
  srv->send(302, "text/plain", "");
}

static void buildNetworkList() {
  netOptions = "";
  int n = WiFi.scanNetworks(false, false, false, 300);
  String seen[24];
  int ns = 0;
  for (int i = 0; i < n && ns < 24; i++) {
    String s = WiFi.SSID(i);
    if (s.length() == 0) continue;
    bool dup = false;
    for (int k = 0; k < ns; k++)
      if (seen[k] == s) dup = true;
    if (dup) continue;
    seen[ns++] = s;
    String e = htmlEscape(s);
    netOptions += "<option value=\"" + e + "\">" + e + "</option>";
  }
  WiFi.scanDelete();
}

static void startNow() {
  if (netTimeBusy() || btTimeBusy()) {
    st = WS_BUSY;
    return;
  }
  // WPA2 needs at least 8 characters, so that is as short as it gets. Digits only:
  // quick to type, and the QR code on screen means most people never type it.
  for (int i = 0; i < 8; i++) apPass[i] = (char)('0' + esp_random() % 10);
  apPass[8] = 0;
  lastSsid[0] = 0;
  brandIcons = iconSvg(SPR_ICON_FOOD);
  brandIcons += "<span>" + iconSvg(SPR_ICON_PLAY) + "</span><span>" + iconSvg(SPR_ICON_LIGHT) + "</span><span>" + iconSvg(SPR_ICON_CLEAN) + "</span>";
  brandSprites = buildSprites();
  brandIcons = "<span>" + brandIcons;  // first icon opens its own span
  brandIcons.replace("</svg><span>", "</svg></span><span>");
  brandIcons += "</span>";
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  buildNetworkList();
  WiFi.mode(WIFI_AP_STA);
  if (!WiFi.softAP(kApName, apPass)) {
    WiFi.mode(WIFI_OFF);
    st = WS_FAILED;
    return;
  }
  dns = new DNSServer();
  dns->start(53, "*", WiFi.softAPIP());
  srv = new WebServer(80);
  srv->on("/", HTTP_GET, handleRoot);
  srv->on("/save", HTTP_POST, handleSave);
  srv->onNotFound(handleRedirect);
  srv->begin();
  startedMs = millis();
  st = WS_WAITING;
  Serial.println("wifi setup: access point up");
}

void wifiSetupRequest() {
  if (st == WS_STARTING || st == WS_WAITING || st == WS_CONNECTING) return;
  if (srv) wifiSetupStop();
  st = WS_STARTING;
  requestedMs = millis();
}

void wifiSetupStop() {
  if (srv) { srv->stop(); delete srv; srv = nullptr; }
  if (dns) { dns->stop(); delete dns; dns = nullptr; }
  if (st != WS_IDLE) {
    WiFi.softAPdisconnect(true);
    WiFi.mode(WIFI_OFF);
  }
  pendSsid = "";
  pendPass = "";
  netOptions = "";
  brandIcons = "";
  brandSprites = "";
  st = WS_IDLE;
}

void wifiSetupPoll() {
  if (st == WS_STARTING) {
    if (millis() - requestedMs < 250) return;  // let one frame show "Starting"
    startNow();
    return;
  }
  if (srv) srv->handleClient();
  if (dns) dns->processNextRequest();
  if (st == WS_CONNECTING) {
    if (WiFi.status() == WL_CONNECTED) {
      netTimeSetSsid(pendSsid);
      netTimeSetPass(pendPass);
      Serial.println("wifi setup: connected, details stored");
      pendPass = "";
      st = WS_SAVED;
      // keep the page reachable for a moment so the phone sees a normal end; then power down
      wifiSetupStop();
      st = WS_SAVED;
    } else if (millis() - connectMs > kConnectMs) {
      Serial.println("wifi setup: could not connect");
      WiFi.disconnect(false);
      pendPass = "";
      st = WS_FAILED;
    }
    return;
  }
  if ((st == WS_WAITING || st == WS_FAILED) && srv && millis() - startedMs > kSessionMs) {
    Serial.println("wifi setup: timed out");
    wifiSetupStop();
  }
}

bool wifiSetupActive() { return st == WS_STARTING || st == WS_WAITING || st == WS_CONNECTING || st == WS_FAILED; }
WifiSetupState wifiSetupState() { return st; }
const char *wifiSetupApName() { return kApName; }
const char *wifiSetupApPass() { return apPass; }
const char *wifiSetupQrText() {
  static char t[64];
  snprintf(t, sizeof(t), "WIFI:T:WPA;S:%s;P:%s;;", kApName, apPass);
  return t;
}
const char *wifiSetupLastSsid() { return lastSsid; }
