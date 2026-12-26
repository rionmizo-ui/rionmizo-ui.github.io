// zhfont.h — ゲームの丸い字体（3 言語とも。ユーザーの希望 2026-12-24）。字は zhfont_data.h（tools/make_zh_font.py が、使う字だけを 1 ドット 1 ビットで入れる）。tc：繁体字の字体で描く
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
struct ZhHit { const ZhSet* set; int i; };
inline int zhIn(const ZhSet& z, uint16_t cp) { int a = 0, b = z.n - 1; while (a <= b) { int m = (a + b) / 2; if (z.cp[m] == cp) return m; if (z.cp[m] < cp) a = m + 1; else b = m - 1; } return -1; }
// ちょうどの大きさ → 無ければ大きい方の近い大きさ → それも無ければ小さい方（SETS は小さい順）。描く時に縮める・のばす
inline ZhHit zhFind(uint16_t cp, int f, bool tc) {
  ZhHit low = {nullptr, -1};
  for (const ZhSet& z : tc ? ZH_SETS : JA_SETS) { int i = zhIn(z, cp); if (i < 0) continue; if (z.size >= f) return {&z, i}; low = {&z, i}; }
  return low;
}
inline int zhHeight(int f) { return f + 2 * (f >= 20 ? 2 : 1); }
inline int zhAdv(const ZhHit& h, int f) { return h.set ? (h.set->adv[h.i] * f + h.set->size / 2) / h.set->size : f / 2; }
inline int zhWidth(const char* s, int f, bool tc) { int w = 0; while (*s) w += zhAdv(zhFind(zhNext(s), f, tc), f); return w; }
inline void zhRender(const char* s, int f, bool tc, uint8_t* px, int w, int h) {   // px：w*h、1=塗る
  memset(px, 0, w * h); int x0 = 0;
  while (*s) {
    ZhHit k = zhFind(zhNext(s), f, tc); int adv = zhAdv(k, f);
    if (k.set) {
      const int H = zhHeight(k.set->size), rb = k.set->size / 8 + 1; const uint8_t* b = k.set->bits + k.i * H * rb;
      for (int y = 0; y < h; y++) { int sy = y * H / h; for (int x = 0; x < adv + 1 && x0 + x < w; x++) { int sx = x * k.set->size / f; if (sx <= k.set->size && b[sy * rb + sx / 8] >> (7 - sx % 8) & 1) px[y * w + x0 + x] = 1; } }
    }
    x0 += adv;
  }
}
}  // namespace kingyo
