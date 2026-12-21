#pragma once
// Pure helpers for the over-the-air updater (no Arduino/ESP headers, so they
// are unit-tested on the PC: test/test_ota.cpp).
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <ctype.h>
#include <stdio.h>

// "1.26", "v1.26", "1.26.1" -> comparable number, or -1 if malformed
// (anything after the digits, e.g. "-dev", makes it malformed).
inline int64_t otaVersionNum(const char *v) {
  if (!v) return -1;
  if (*v == 'v' || *v == 'V') v++;
  int64_t parts[3] = { 0, 0, 0 };
  int n = 0;
  while (*v && n < 3) {
    if (!isdigit((unsigned char)*v)) return -1;
    int64_t x = 0;
    int digits = 0;
    while (isdigit((unsigned char)*v)) {
      x = x * 10 + (*v - '0');
      if (++digits > 4) return -1;
      v++;
    }
    parts[n++] = x;
    if (*v == '.') v++;
    else break;
  }
  if (*v || n == 0) return -1;
  return parts[0] * 100000000LL + parts[1] * 10000LL + parts[2];
}

// true only when both are valid and `remote` is strictly newer than `local`
inline bool otaVersionNewer(const char *remote, const char *local) {
  int64_t r = otaVersionNum(remote), l = otaVersionNum(local);
  return r >= 0 && l >= 0 && r > l;
}

// Value of a flat JSON string field: {"key":"value"}. No escapes are accepted
// (a backslash fails), which is fine for the manifest this project generates.
inline bool otaJsonString(const char *json, const char *key, char *out, size_t outSize) {
  if (!json || !key || !out || outSize == 0) return false;
  char pat[40];
  size_t kl = strlen(key);
  if (kl + 3 > sizeof(pat)) return false;
  pat[0] = '"';
  memcpy(pat + 1, key, kl);
  pat[kl + 1] = '"';
  pat[kl + 2] = 0;
  const char *p = strstr(json, pat);
  if (!p) return false;
  p += kl + 2;
  while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') p++;
  if (*p != ':') return false;
  p++;
  while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') p++;
  if (*p != '"') return false;
  p++;
  size_t n = 0;
  while (*p && *p != '"') {
    if (*p == '\\' || n + 1 >= outSize) return false;
    out[n++] = *p++;
  }
  if (*p != '"') return false;
  out[n] = 0;
  return true;
}

// Value of a flat JSON integer field: {"key":123}
inline bool otaJsonUInt(const char *json, const char *key, uint32_t *out) {
  if (!json || !key || !out) return false;
  char pat[40];
  size_t kl = strlen(key);
  if (kl + 3 > sizeof(pat)) return false;
  pat[0] = '"';
  memcpy(pat + 1, key, kl);
  pat[kl + 1] = '"';
  pat[kl + 2] = 0;
  const char *p = strstr(json, pat);
  if (!p) return false;
  p += kl + 2;
  while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') p++;
  if (*p != ':') return false;
  p++;
  while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') p++;
  if (!isdigit((unsigned char)*p)) return false;
  uint64_t x = 0;
  while (isdigit((unsigned char)*p)) {
    x = x * 10 + (*p - '0');
    if (x > 0xFFFFFFFFull) return false;
    p++;
  }
  *out = (uint32_t)x;
  return true;
}

// The download URL must live under the pinned repository's release path and
// contain nothing that could redirect it elsewhere.
inline bool otaUrlAllowed(const char *url, const char *prefix) {
  if (!url || !prefix) return false;
  size_t pl = strlen(prefix);
  if (strncmp(url, prefix, pl) != 0 || url[pl] == 0) return false;
  for (const char *c = url + pl; *c; c++) {
    unsigned char u = (unsigned char)*c;
    if (u <= 0x20 || u >= 0x7F || *c == '\\' || *c == '"' || *c == '?' || *c == '#') return false;
  }
  if (strstr(url + pl, "..")) return false;
  return true;
}

// 32-byte digest vs a 64-char hex string (case-insensitive)
inline bool otaHexEquals(const uint8_t *digest32, const char *hex) {
  if (!digest32 || !hex || strlen(hex) != 64) return false;
  static const char *H = "0123456789abcdef";
  for (int i = 0; i < 32; i++) {
    char a = hex[2 * i], b = hex[2 * i + 1];
    a = (char)tolower((unsigned char)a);
    b = (char)tolower((unsigned char)b);
    if (a != H[digest32[i] >> 4] || b != H[digest32[i] & 15]) return false;
  }
  return true;
}

// ---------------------------------------------------------------------------
// Sprite list (sprites.txt, attached to every release by the release workflow):
//   line 1:  TPSPRITES <format> <tag>            e.g. TPSPRITES 1 v1.28
//   others:  <file name> <size in bytes> <sha256 hex>
// ---------------------------------------------------------------------------
#define OTA_SPRITE_FORMAT 1
#define OTA_SPRITE_MAX_BYTES (2UL * 1024 * 1024)

// release tag as used in a URL path: letters, digits . _ - only
inline bool otaTagOk(const char *t) {
  if (!t) return false;
  size_t n = strlen(t);
  if (n == 0 || n > 24 || strstr(t, "..")) return false;
  for (size_t i = 0; i < n; i++) {
    char c = t[i];
    if (!(isalnum((unsigned char)c) || c == '.' || c == '_' || c == '-')) return false;
  }
  return true;
}

// pNNN.bin or thumbs.bin: nothing else may be written to the sprite store
inline bool otaSpriteNameOk(const char *n) {
  if (!n) return false;
  if (strcmp(n, "thumbs.bin") == 0) return true;
  return strlen(n) == 8 && n[0] == 'p' && isdigit((unsigned char)n[1]) && isdigit((unsigned char)n[2]) &&
         isdigit((unsigned char)n[3]) && strcmp(n + 4, ".bin") == 0;
}

inline bool otaParseSpriteHeader(const char *line, int *format, char *tag, size_t tagSize) {
  if (!line || !format || !tag || tagSize < 2) return false;
  char word[12], t[40];
  unsigned f = 0;
  if (sscanf(line, "%11s %u %39s", word, &f, t) != 3) return false;
  if (strcmp(word, "TPSPRITES") != 0 || !otaTagOk(t) || strlen(t) >= tagSize) return false;
  *format = (int)f;
  strcpy(tag, t);
  return true;
}

inline bool otaParseSpriteLine(const char *line, char *name, size_t nameSize, uint32_t *size, char *hex65) {
  if (!line || !name || !size || !hex65 || nameSize < 16) return false;
  char n[20], h[80];
  unsigned long sz = 0;
  if (sscanf(line, "%19s %lu %79s", n, &sz, h) != 3) return false;
  if (!otaSpriteNameOk(n) || sz == 0 || sz > OTA_SPRITE_MAX_BYTES || strlen(h) != 64) return false;
  for (int i = 0; i < 64; i++)
    if (!isxdigit((unsigned char)h[i])) return false;
  strcpy(name, n);
  *size = (uint32_t)sz;
  strcpy(hex65, h);
  return true;
}

// 64 hex chars -> 32 bytes
inline bool otaHexToBytes(const char *hex, uint8_t *out32) {
  if (!hex || strlen(hex) != 64) return false;
  for (int i = 0; i < 32; i++) {
    int v = 0;
    for (int k = 0; k < 2; k++) {
      char c = (char)tolower((unsigned char)hex[2 * i + k]);
      int d = (c >= '0' && c <= '9') ? c - '0' : (c >= 'a' && c <= 'f') ? c - 'a' + 10 : -1;
      if (d < 0) return false;
      v = v * 16 + d;
    }
    out32[i] = (uint8_t)v;
  }
  return true;
}
