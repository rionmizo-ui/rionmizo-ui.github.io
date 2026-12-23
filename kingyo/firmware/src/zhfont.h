// zhfont.h — 繁体字の小さな字体。字は zhfont_data.h（tools/make_zh_font.py が、ゲームで使う字だけを 1 ドット 1 ビットで入れる）
#pragma once
#include <stdint.h>
#include <string.h>
#include "zhfont_data.h"
namespace kingyo {
// UTF-8 を 1 字読む（3 バイトまで）
inline uint16_t zhNext(const char*& s) {
  uint8_t a = (uint8_t)*s++;
  if (a < 0x80) return a;
  if (a < 0xe0) { uint16_t r = (a & 31) << 6; if (*s) r |= *s++ & 63; return r; }
  uint16_t r = (uint16_t)(a << 12); if (*s) r |= (*s++ & 63) << 6; if (*s) r |= *s++ & 63; return r;
}
// この字体で描くか：繁体字と、いちばん小さい大きさの英数字だけの文（もとの字体は m が n に、M が W に見える。2026-12-23）
inline bool zhUse(const char* s, int f, bool zh) { if (zh) return true; if (f != 12) return false; for (; *s; s++) if ((uint8_t)*s >= 0x80) return false; return true; }
struct ZhHit { const ZhSet* set; int i; };
inline int zhIn(const ZhSet& z, uint16_t cp) { int a = 0, b = z.n - 1; while (a <= b) { int m = (a + b) / 2; if (z.cp[m] == cp) return m; if (z.cp[m] < cp) a = m + 1; else b = m - 1; } return -1; }
// ちょうどの大きさ → 無ければ大きい方の近い大きさ → それも無ければ小さい方（ZH_SETS は小さい順）。描く時に縮める・のばす
inline ZhHit zhFind(uint16_t cp, int f) {
  ZhHit low = {nullptr, -1};
  for (const ZhSet& z : ZH_SETS) { int i = zhIn(z, cp); if (i < 0) continue; if (z.size >= f) return {&z, i}; low = {&z, i}; }
  return low;
}
inline int zhHeight(int f) { return f + 2 * (f >= 20 ? 2 : 1); }
inline int zhAdv(const ZhHit& h, int f) { return h.set ? (h.set->adv[h.i] * f + h.set->size / 2) / h.set->size : f / 2; }
inline int zhWidth(const char* s, int f) { int w = 0; while (*s) w += zhAdv(zhFind(zhNext(s), f), f); return w; }
inline void zhRender(const char* s, int f, uint8_t* px, int w, int h) {   // px：w*h、1=塗る
  memset(px, 0, w * h); int x0 = 0;
  while (*s) {
    ZhHit k = zhFind(zhNext(s), f); int adv = zhAdv(k, f);
    if (k.set) {
      const int H = zhHeight(k.set->size), rb = (k.set->size + 7) / 8; const uint8_t* b = k.set->bits + k.i * H * rb;
      for (int y = 0; y < h; y++) { int sy = y * H / h; for (int x = 0; x < adv + 1 && x0 + x < w; x++) { int sx = x * k.set->size / f; if (sx < k.set->size && b[sy * rb + sx / 8] >> (7 - sx % 8) & 1) px[y * w + x0 + x] = 1; } }
    }
    x0 += adv;
  }
}
}  // namespace kingyo
