#pragma once
// Minimal QR encoder for the Wi-Fi join code shown on the setup screen:
// fixed to version 3 (29x29), error correction M, byte mode, mask 0.
// Holds up to 42 bytes. Pure code, tested on the PC against a reference
// encoder (test/test_qr.cpp).
#include <stdint.h>
#include <string.h>

#define QR_SIZE 29

struct QrCode {
  uint8_t m[QR_SIZE][QR_SIZE];  // m[y][x], 1 = dark
};

namespace qrdetail {
inline uint8_t gfMul(uint8_t a, uint8_t b) {
  uint8_t r = 0;
  for (int i = 7; i >= 0; i--) {
    r = (uint8_t)((r << 1) ^ ((r >> 7) * 0x11D));
    r ^= (uint8_t)(((b >> i) & 1) * a);
  }
  return r;
}
}  // namespace qrdetail

// returns false if the text is longer than 42 bytes
inline bool qrEncode(const char *text, QrCode &q) {
  const int DATA_CW = 44, ECC_CW = 26, N = QR_SIZE;
  size_t len = strlen(text);
  if (len > 42) return false;

  // ---- data bits: mode 0100, 8-bit count, bytes, terminator, padding ----
  uint8_t data[DATA_CW];
  memset(data, 0, sizeof(data));
  int bitLen = 0;
  auto put = [&](uint32_t val, int n) {
    for (int i = n - 1; i >= 0; i--, bitLen++)
      if ((val >> i) & 1) data[bitLen >> 3] |= (uint8_t)(0x80 >> (bitLen & 7));
  };
  put(4, 4);
  put((uint32_t)len, 8);
  for (size_t i = 0; i < len; i++) put((uint8_t)text[i], 8);
  int cap = DATA_CW * 8;
  put(0, cap - bitLen < 4 ? cap - bitLen : 4);
  bitLen = (bitLen + 7) & ~7;
  uint8_t pad = 0xEC;
  for (int n = (cap - bitLen) / 8; n > 0; n--) { put(pad, 8); pad ^= (0xEC ^ 0x11); }

  // ---- Reed-Solomon (generator of degree 26) ----
  uint8_t gen[ECC_CW];
  memset(gen, 0, sizeof(gen));
  gen[ECC_CW - 1] = 1;
  uint8_t root = 1;
  for (int i = 0; i < ECC_CW; i++) {
    for (int j = 0; j < ECC_CW; j++) {
      gen[j] = qrdetail::gfMul(gen[j], root);
      if (j + 1 < ECC_CW) gen[j] ^= gen[j + 1];
    }
    root = qrdetail::gfMul(root, 0x02);
  }
  uint8_t ecc[ECC_CW];
  memset(ecc, 0, sizeof(ecc));
  for (int i = 0; i < DATA_CW; i++) {
    uint8_t f = data[i] ^ ecc[0];
    memmove(ecc, ecc + 1, ECC_CW - 1);
    ecc[ECC_CW - 1] = 0;
    for (int j = 0; j < ECC_CW; j++) ecc[j] ^= qrdetail::gfMul(gen[j], f);
  }
  uint8_t all[DATA_CW + ECC_CW];
  memcpy(all, data, DATA_CW);
  memcpy(all + DATA_CW, ecc, ECC_CW);

  // ---- function patterns ----
  static uint8_t fn[QR_SIZE][QR_SIZE];
  memset(fn, 0, sizeof(fn));
  memset(q.m, 0, sizeof(q.m));
  auto setFn = [&](int x, int y, bool dark) {
    if (x < 0 || y < 0 || x >= N || y >= N) return;
    q.m[y][x] = dark;
    fn[y][x] = 1;
  };
  for (int i = 0; i < N; i++) { setFn(6, i, i % 2 == 0); setFn(i, 6, i % 2 == 0); }
  const int fc[3][2] = { { 3, 3 }, { N - 4, 3 }, { 3, N - 4 } };
  for (auto &c : fc)
    for (int dy = -4; dy <= 4; dy++)
      for (int dx = -4; dx <= 4; dx++) {
        int d = (dx < 0 ? -dx : dx) > (dy < 0 ? -dy : dy) ? (dx < 0 ? -dx : dx) : (dy < 0 ? -dy : dy);
        setFn(c[0] + dx, c[1] + dy, d != 2 && d != 4);
      }
  for (int dy = -2; dy <= 2; dy++)
    for (int dx = -2; dx <= 2; dx++) {
      int d = (dx < 0 ? -dx : dx) > (dy < 0 ? -dy : dy) ? (dx < 0 ? -dx : dx) : (dy < 0 ? -dy : dy);
      setFn(22 + dx, 22 + dy, d != 1);
    }
  // format areas are reserved (drawn below)
  auto reserve = [&](int x, int y) { if (!fn[y][x]) setFn(x, y, false); };  // keep the timing pattern
  for (int i = 0; i < 9; i++) { reserve(8, i); reserve(i, 8); }
  for (int i = 0; i < 8; i++) { reserve(N - 1 - i, 8); reserve(8, N - 1 - i); }

  // ---- data placement (zigzag) with mask 0 ----
  int bit = 0;
  for (int right = N - 1; right >= 1; right -= 2) {
    if (right == 6) right = 5;
    for (int vert = 0; vert < N; vert++)
      for (int j = 0; j < 2; j++) {
        int x = right - j;
        bool upward = ((right + 1) & 2) == 0;
        int y = upward ? N - 1 - vert : vert;
        if (fn[y][x]) continue;
        bool dark = bit < (DATA_CW + ECC_CW) * 8 && ((all[bit >> 3] >> (7 - (bit & 7))) & 1);
        bit++;
        if (((x + y) & 1) == 0) dark = !dark;
        q.m[y][x] = dark;
      }
  }

  // ---- format bits: level M (00) + mask 0 ----
  uint32_t fd = (0u << 3) | 0u, rem = fd;
  for (int i = 0; i < 10; i++) rem = (rem << 1) ^ ((rem >> 9) * 0x537);
  uint32_t bits = ((fd << 10) | rem) ^ 0x5412;
  auto b = [&](int i) { return ((bits >> i) & 1) != 0; };
  for (int i = 0; i <= 5; i++) q.m[i][8] = b(i);
  q.m[7][8] = b(6);
  q.m[8][8] = b(7);
  q.m[8][7] = b(8);
  for (int i = 9; i < 15; i++) q.m[8][14 - i] = b(i);
  for (int i = 0; i < 8; i++) q.m[8][N - 1 - i] = b(i);
  for (int i = 8; i < 15; i++) q.m[N - 15 + i][8] = b(i);
  q.m[N - 8][8] = 1;  // always-dark module
  return true;
}
