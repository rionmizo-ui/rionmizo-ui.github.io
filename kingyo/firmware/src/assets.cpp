// assets.cpp — ユーザーが描いた画像（assets/*.png）を描く。sprites.js の drawAsset / assetRecolor / tintCanvas
#ifdef ARDUINO
#include <Arduino.h>
#endif
#include "spr.h"
#include "sprites.h"
#include "assets_data.h"
#include <string>
#include <unordered_map>

namespace kingyo {

struct AssetInfo { const char* name; int face; real ax, ay; bool recolor; int frames; bool end; };
static const AssetInfo ASSET_INFO[] = {
  {"giant", -1, 0.593, 0.578, true, 6, true}, {"overeat", -1, 0.577, 0.506, true, 6, true},
  {"fishman", -1, 0.581, 0.533, true, 6, true}, {"split", -1, 0.556, 0.475, true, 6, true},
  {"possessed_ghost", -1, 0.571, 0.565, true, 6, true}, {"dragon", -1, 0.555, 0.541, true, 6, true},
  {"skeleton", -1, 0.5, 0.5, false, 1, false}, {"loach_fish", -1, 0.5, 0.5, false, 1, false},
  {"catfish", -1, 0.514, 0.622, false, 8, false}, {"turtle", -1, 0.539, 0.524, false, 4, false},
  {"catpaw", 1, 0.5, 0.8, false, 1, false}, {"cat", 1, 0.5, 1, false, 1, false},
  {"overpolished", -1, 0.572, 0.559, true, 6, true}, {"stone", -1, 0.55, 0.52, true, 6, true},
  {"oldage", -1, 0.512, 0.476, true, 6, true}, {"sushi", 1, 0.504, 0.634, true, 6, true},
  {"pigeon", -1, 0.583, 0.629, true, 6, true}, {"gull", -1, 0.487, 0.492, false, 4, false},
  {"tanishi_sheet", 1, 0.5, 1, false, 8, false},
};
static const AssetInfo* infoOf(const char* name) {
  for (auto& a : ASSET_INFO) if (!strcmp(a.name, name)) return &a;
  return nullptr;
}
static const AssetRaw* rawOf(const char* name) {
  for (int i = 0; i < ASSET_RAW_N; i++) if (!strcmp(ASSET_RAW[i].name, name)) return &ASSET_RAW[i];
  return nullptr;
}

static void rgbHsl(real r, real g, real b, real* o) {
  r /= 255; g /= 255; b /= 255; real mx = jmax(r, jmax(g, b)), mn = jmin(r, jmin(g, b)), l = (mx + mn) / 2, h = 0, sat = 0, d = mx - mn;
  if (d) { sat = l > 0.5 ? d / (2 - mx - mn) : d / (mx + mn); h = mx == r ? (g - b) / d + (g < b ? 6 : 0) : mx == g ? (b - r) / d + 2 : (r - g) / d + 4; h /= 6; }
  o[0] = h; o[1] = sat; o[2] = l;
}
static void hslRgb(real h, real sat, real l, real* o) {
  if (!sat) { o[0] = o[1] = o[2] = l * 255; return; }
  real q = l < 0.5 ? l * (1 + sat) : l + sat - l * sat, p = 2 * l - q;
  auto f = [&](real t) { t = fmod(t + 1, 1); return t < 1 / 6.0 ? p + (q - p) * 6 * t : t < 0.5 ? q : t < 2 / 3.0 ? p + (q - p) * (2 / 3.0 - t) * 6 : p; };
  o[0] = f(h + 1 / 3.0) * 255; o[1] = f(h) * 255; o[2] = f(h - 1 / 3.0) * 255;
}
static inline uint32_t clamp8(real v) { if (!(v > 0)) return 0; if (v > 255) return 255; return (uint32_t)nearbyint(v); }

static uint32_t assetColorHex(const char* color) {
  if (!color) return 0;
  if (!strcmp(color, "lime")) return 0x7ccc2c; if (!strcmp(color, "pink")) return 0xff86a8;
  if (!strcmp(color, "yellow")) return 0xffc81e; if (!strcmp(color, "sky")) return 0x4cb8f4;
  if (!strcmp(color, "purple")) return 0xac80ec; if (!strcmp(color, "gold")) return 0xf6c42a;
  return 0;
}

// 色ちがい・色を重ねた絵の置き場（PSRAM）。上限をこえたら全部捨てて作り直す（2026-12-20：上限なしで最大 6MB をこえるおそれがあった）
#ifndef ASSET_CACHE_BYTES
#ifdef ARDUINO
#define ASSET_CACHE_BYTES (2u << 20)   // ESP32：色ちがい 2MB（PSRAM 8MB のうち。金魚の絵のキャッシュ 3MB と合わせても 5MB）
#else
#define ASSET_CACHE_BYTES (64u << 20)
#endif
#endif
static std::unordered_map<std::string, uint32_t*> variants;   // 名前+色 → 色ちがい
static std::unordered_map<std::string, uint32_t*> tints;      // 元の画素+色+濃さ → 色を重ねた絵
static size_t assetCacheBytes = 0;
static uint32_t* newPixels(size_t n) {
#ifdef ARDUINO
  return (uint32_t*)ps_malloc(n * 4);
#else
  return (uint32_t*)malloc(n * 4);
#endif
}
static size_t tintBytes = 0;   // assetCacheBytes のうち tints の分
static void freeTints() {
  for (auto& kv : tints) free(kv.second);
  tints.clear();
  assetCacheBytes -= tintBytes; tintBytes = 0;
}
// 色ちがいと色を重ねた絵を全部捨てる（描いている途中の絵を消さないよう、色ちがいを作る前にだけ呼ぶ）
void freeAssetCaches() {
  freeTints();
  for (auto& kv : variants) free(kv.second);
  variants.clear();
  assetCacheBytes = 0;
}
// 置き場に n 画素とる。上限をこえるなら先に捨てる。とれなければ nullptr（そのときは元の絵で描く）
//   forTint：色を重ねた絵用。元の色ちがいを使っている最中なので、捨てるのは tints だけ
static uint32_t* cachePixels(size_t n, bool forTint) {
  size_t b = n * 4;
  if (assetCacheBytes + b > ASSET_CACHE_BYTES) { if (forTint) freeTints(); else freeAssetCaches(); }
  if (assetCacheBytes + b > ASSET_CACHE_BYTES) return nullptr;
  uint32_t* d = newPixels(n);
  if (!d) { if (forTint) freeTints(); else freeAssetCaches(); d = newPixels(n); }
  if (d) { assetCacheBytes += b; if (forTint) tintBytes += b; }
  return d;
}
static const uint32_t* assetPixels(const AssetRaw* a, const AssetInfo* inf, const char* color) {
  uint32_t hex = (inf && inf->recolor) ? assetColorHex(color) : 0;
  if (!hex) return a->px;
  std::string key = std::string(a->name) + "/" + color;
  auto it = variants.find(key); if (it != variants.end()) return it->second;
  int n = a->w * a->h; uint32_t* d = cachePixels(n, false);
  if (!d) return a->px;   // メモリが足りない：色はちがうが落ちないように元の絵
  real th[3]; rgbHsl(hex >> 16, (hex >> 8) & 255, hex & 255, th);
  for (int i = 0; i < n; i++) {
    uint32_t c = a->px[i]; d[i] = c;
    if ((c >> 24) < 8) continue;
    real hsl[3]; rgbHsl((c >> 16) & 255, (c >> 8) & 255, c & 255, hsl);
    real hdeg = hsl[0] * 360;
    if (hdeg < 14 || hdeg > 48 || hsl[1] < 0.45 || hsl[2] < 0.22 || hsl[2] > 0.8) continue;
    real nl = jmax(0.12, jmin(0.9, th[2] + (hsl[2] - 0.5) * 0.9));
    real o[3]; hslRgb(th[0], jmin(1.0, th[1] * 0.95 + 0.05), nl, o);
    d[i] = (c & 0xff000000) | clamp8(o[0]) << 16 | clamp8(o[1]) << 8 | clamp8(o[2]);
  }
  variants[key] = d;
  return d;
}
static const uint32_t* tinted(const uint32_t* src, int n, uint32_t tint, real ta) {
  char kb[48]; snprintf(kb, sizeof kb, "%p/%06x/%g", (const void*)src, tint, ta);
  auto it = tints.find(kb); if (it != tints.end()) return it->second;
  uint32_t* d = cachePixels(n, true);   // src（色ちがい）を使っている最中なので、色ちがいは捨てない
  if (!d) return src;
  int a8 = (int)floor(ta * 255 + 0.5), ia = 255 - a8;
  for (int i = 0; i < n; i++) {
    uint32_t c = src[i]; if (!(c >> 24)) { d[i] = 0; continue; }
    uint32_t r = ((tint >> 16 & 255) * a8 + (c >> 16 & 255) * ia + 127) / 255;
    uint32_t g = ((tint >> 8 & 255) * a8 + (c >> 8 & 255) * ia + 127) / 255;
    uint32_t b = ((tint & 255) * a8 + (c & 255) * ia + 127) / 255;
    d[i] = (c & 0xff000000) | r << 16 | g << 8 | b;
  }
  tints[kb] = d;
  return d;
}

bool hasAsset(const char* name) { return rawOf(name) != nullptr; }
// 色ちがいを先に作っておく（2026-12-21：寿司の変身の始まりで一度だけ重くなるのを、板前の手が下りてくる間にすませる）
void warmAsset(const char* name, const char* color) { const AssetRaw* a = rawOf(name); if (a) assetPixels(a, infoOf(name), color ? color : "orange"); }
bool assetBox(const char* name, real* w, real* h, real* ax, real* ay, int* n) {
  const AssetRaw* a = rawOf(name); if (!a) return false;
  const AssetInfo* inf = infoOf(name); int fr = inf ? inf->frames : 1;
  *w = a->w / fr; *h = a->h; *ax = inf ? inf->ax : 0.5; *ay = inf ? inf->ay : 0.5; *n = fr;
  return true;
}

bool drawAsset(Canvas& ctx, const char* name, real x, real y, const AssetOpt& o) {
  const AssetRaw* a = rawOf(name); if (!a) return false;
  const AssetInfo* inf = infoOf(name);
  int n = inf ? inf->frames : 1; real fw = a->w / n, fh = a->h;
  bool end = inf && inf->end; int face = inf ? inf->face : 1;
  int fr = 0;
  if (n > 1) fr = (o.frame == INT_MIN && end) ? n - 1 : jmin(n - 1, jmax(0, o.frame == INT_MIN ? 0 : o.frame));
  if (n > 1 && !end && o.frame != INT_MIN) fr = ((o.frame % n) + n) % n;
  real sc = o.scale ? o.scale : 1; bool flip = (o.dir ? o.dir : face) != face;
  const uint32_t* px = assetPixels(a, inf, o.color ? o.color : "orange");
  ctx.save();
  if (o.alpha >= 0) ctx.globalAlpha *= o.alpha;
  ctx.translate(R(x), R(y));
  if (o.rot) ctx.rotate(o.rot);
  ctx.scale((flip ? -1 : 1) * sc * (o.sx ? o.sx : 1), sc * (o.sy ? o.sy : 1));
  real ax = !std::isnan(o.ax) ? o.ax : inf ? inf->ax : 0.5, ay = !std::isnan(o.ay) ? o.ay : inf ? inf->ay : 0.5;
  ctx.translate(-R(fw * ax), -R(fh * ay));
  if (o.tintA > 0) px = tinted(px, a->w * a->h, o.tint, o.tintA);
  Image img{a->w, a->h, px};
  if (o.wave) {
    real amp = o.waveAmp, fq = o.waveLen ? o.waveLen : 0.25, ph = o.waveT * (o.waveSpeed ? o.waveSpeed : 8);
    for (int sx = 0; sx < fw; sx++) {
      real tl = face < 0 ? sx / fw : 1 - sx / fw;
      ctx.drawImage(img, fr * fw + sx, 0, 1, fh, sx, R(sin(ph - sx * fq) * amp * tl), 1, fh);
    }
  } else ctx.drawImage(img, fr * fw, 0, fw, fh, 0, 0, fw, fh);
  ctx.restore();
  return true;
}

}  // namespace kingyo
