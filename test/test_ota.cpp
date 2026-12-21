// Helpers of the Wi-Fi updater (otaversion.h): version compare, manifest
// parsing, URL pinning and checksum comparison.
#include "framework.h"
#include "../otaversion.h"
#include <string.h>

static const char *PFX = "https://github.com/jw-gsl/TamaPoke/releases/download/";

TEST(ota, versiones_se_ordenan_numericamente) {
  CHECK(otaVersionNewer("1.26", "1.25"));
  CHECK(otaVersionNewer("v1.26", "1.25"));
  CHECK(otaVersionNewer("1.10", "1.9"));      // numerico, no alfabetico
  CHECK(otaVersionNewer("2.0", "1.99"));
  CHECK(otaVersionNewer("1.25.1", "1.25"));
  CHECK(!otaVersionNewer("1.25", "1.25"));
  CHECK(!otaVersionNewer("1.24", "1.25"));
}

TEST(ota, versiones_mal_formadas_nunca_son_mas_nuevas) {
  CHECK(!otaVersionNewer("", "1.25"));
  CHECK(!otaVersionNewer("abc", "1.25"));
  CHECK(!otaVersionNewer("1.26-dev", "1.25"));
  CHECK(!otaVersionNewer("1.2.3.4", "1.25"));
  CHECK(!otaVersionNewer("99999.0", "1.25"));
  CHECK(!otaVersionNewer(nullptr, "1.25"));
  CHECK(!otaVersionNewer("1.26", "garbage"));
}

TEST(ota, manifiesto_se_lee) {
  const char *m = "{\n \"version\": \"1.26\",\n \"url\":\"https://x/y.bin\", \"size\" : 1516891,\n \"sha256\":\"abc\"}";
  char v[16], u[64];
  uint32_t sz = 0;
  CHECK(otaJsonString(m, "version", v, sizeof(v)));
  CHECK_STREQ(v, "1.26");
  CHECK(otaJsonString(m, "url", u, sizeof(u)));
  CHECK_STREQ(u, "https://x/y.bin");
  CHECK(otaJsonUInt(m, "size", &sz));
  CHECK_EQ(sz, (uint32_t)1516891);
  CHECK(!otaJsonString(m, "missing", v, sizeof(v)));
  CHECK(!otaJsonUInt(m, "version", &sz));  // es una cadena, no un numero
}

TEST(ota, manifiesto_no_desborda_ni_acepta_escapes) {
  char small[4];
  CHECK(!otaJsonString("{\"version\":\"1.26.1\"}", "version", small, sizeof(small)));
  char v[16];
  CHECK(!otaJsonString("{\"version\":\"1\\u002e26\"}", "version", v, sizeof(v)));
  CHECK(!otaJsonString("{\"version\":\"1.26", "version", v, sizeof(v)));  // sin cerrar
  uint32_t n;
  CHECK(!otaJsonUInt("{\"size\":99999999999}", "size", &n));  // > 32 bits
}

TEST(ota, la_url_debe_estar_bajo_el_prefijo_fijado) {
  CHECK(otaUrlAllowed("https://github.com/jw-gsl/TamaPoke/releases/download/v1.26/TamaPoke-175c.bin", PFX));
  CHECK(!otaUrlAllowed("https://github.com/evil/TamaPoke/releases/download/v1.26/a.bin", PFX));
  CHECK(!otaUrlAllowed("http://github.com/jw-gsl/TamaPoke/releases/download/v1.26/a.bin", PFX));
  CHECK(!otaUrlAllowed("https://github.com/jw-gsl/TamaPoke/releases/download/", PFX));       // sin fichero
  CHECK(!otaUrlAllowed("https://github.com/jw-gsl/TamaPoke/releases/download/../x.bin", PFX));
  CHECK(!otaUrlAllowed("https://github.com/jw-gsl/TamaPoke/releases/download/v1/a.bin?x=1", PFX));
  CHECK(!otaUrlAllowed("https://github.com/jw-gsl/TamaPoke/releases/download/v1/a b.bin", PFX));
  CHECK(!otaUrlAllowed("https://github.com/jw-gsl/TamaPoke/releases/download/v1/a.bin#x", PFX));
  CHECK(!otaUrlAllowed(nullptr, PFX));
}

TEST(ota, el_hash_se_compara_sin_distinguir_mayusculas) {
  uint8_t d[32];
  for (int i = 0; i < 32; i++) d[i] = (uint8_t)(i * 7 + 3);
  char hex[65];
  static const char *H = "0123456789abcdef";
  for (int i = 0; i < 32; i++) { hex[2 * i] = H[d[i] >> 4]; hex[2 * i + 1] = H[d[i] & 15]; }
  hex[64] = 0;
  CHECK(otaHexEquals(d, hex));
  char up[65];
  for (int i = 0; i < 65; i++) up[i] = (char)toupper((unsigned char)hex[i]);
  CHECK(otaHexEquals(d, up));
  hex[10] = hex[10] == '0' ? '1' : '0';
  CHECK(!otaHexEquals(d, hex));
  CHECK(!otaHexEquals(d, "abc"));
  CHECK(!otaHexEquals(d, nullptr));
}
