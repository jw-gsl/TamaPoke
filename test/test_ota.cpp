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

TEST(ota, lista_de_sprites_cabecera_y_lineas) {
  int fmt = 0;
  char tag[28];
  CHECK(otaParseSpriteHeader("TPSPRITES 1 v1.28", &fmt, tag, sizeof(tag)));
  CHECK_EQ(fmt, 1);
  CHECK_STREQ(tag, "v1.28");
  CHECK(!otaParseSpriteHeader("TPSPRITES 1 ../evil", &fmt, tag, sizeof(tag)));
  CHECK(!otaParseSpriteHeader("OTHER 1 v1", &fmt, tag, sizeof(tag)));
  CHECK(!otaParseSpriteHeader("TPSPRITES 1", &fmt, tag, sizeof(tag)));

  const char *h64 = "6bfd654856ec30345a087c2b8847b05fc081c31b9be13ad3af861531188ed425";
  char line[160], name[20], hex[65];
  uint32_t size = 0;
  snprintf(line, sizeof(line), "p025.bin 45120 %s", h64);
  CHECK(otaParseSpriteLine(line, name, sizeof(name), &size, hex));
  CHECK_STREQ(name, "p025.bin");
  CHECK_EQ(size, (uint32_t)45120);
  CHECK_STREQ(hex, h64);
  snprintf(line, sizeof(line), "thumbs.bin 425536 %s", h64);
  CHECK(otaParseSpriteLine(line, name, sizeof(name), &size, hex));
}

TEST(ota, lista_de_sprites_rechaza_nombres_y_datos_malos) {
  const char *h64 = "6bfd654856ec30345a087c2b8847b05fc081c31b9be13ad3af861531188ed425";
  char line[160], name[20], hex[65];
  uint32_t size = 0;
  const char *bad[] = { "../p025.bin", "p25.bin", "p0250.bin", "p025.exe", "/p025.bin", "nvs.bin", "p025.bin.tmp" };
  for (const char *b : bad) {
    snprintf(line, sizeof(line), "%s 100 %s", b, h64);
    CHECK(!otaParseSpriteLine(line, name, sizeof(name), &size, hex));
  }
  snprintf(line, sizeof(line), "p025.bin 0 %s", h64);
  CHECK(!otaParseSpriteLine(line, name, sizeof(name), &size, hex));
  snprintf(line, sizeof(line), "p025.bin 99999999 %s", h64);  // > 2 MB
  CHECK(!otaParseSpriteLine(line, name, sizeof(name), &size, hex));
  CHECK(!otaParseSpriteLine("p025.bin 100 abc", name, sizeof(name), &size, hex));
  CHECK(!otaParseSpriteLine("p025.bin 100 zzfd654856ec30345a087c2b8847b05fc081c31b9be13ad3af861531188ed425", name, sizeof(name), &size, hex));
}

TEST(ota, hex_a_bytes_y_vuelta) {
  uint8_t d[32];
  const char *h = "000102030405060708090a0b0c0d0e0f101112131415161718191A1B1C1D1E1F";
  CHECK(otaHexToBytes(h, d));
  for (int i = 0; i < 32; i++) CHECK_EQ((int)d[i], i);
  CHECK(otaHexEquals(d, h));
  CHECK(!otaHexToBytes("00", d));
}

TEST(ota, etiqueta_de_version_en_la_url) {
  CHECK(otaTagOk("v1.28"));
  CHECK(!otaTagOk(""));
  CHECK(!otaTagOk("v1/../x"));
  CHECK(!otaTagOk("v1 28"));
  CHECK(!otaTagOk("a..b"));
}
