// fish_draw.cpp — sprites.js 2092〜2262（VARIANTS・キャッシュ・手描きコマ）と 3098〜3268（drawFish・頭上の記号・まわりの演出）
#include <algorithm>
#include "spr.h"
#include "sprites.h"
#include "fish_sprite_data.h"
#include <string>
#include <unordered_map>
#include <string.h>
#include <stdio.h>
#ifdef ARDUINO
#include <esp_heap_caps.h>
#endif

namespace kingyo {

// ---------- VARIANTS（死因ごとの下敷き） ----------
struct VariantDef { const char* id; const char* spec; };
static const VariantDef VARIANT_DEFS[] = {
  {"haircut", "trim=1 eyes=x mouth=tongue flip=true"}, {"squashed", "eyes=tight mouth=wavy sx=1.35 sy=0.4 wag=0"},
  {"loach", "eyes=side mouth=o"}, {"giant", "eyes=closed mouth=o wag=0"}, {"catfish", "eyes=x mouth=o scale=0.5"}, {"frog", "eyes=x mouth=o scale=0.5"},
  {"instant", "eyes=x flip=true mouth=tongue"}, {"poison", "eyes=x palette=poison flip=true fumes=true mouth=tongue"},
  {"frozen", "frozen=true eyes=wide"}, {"flower", "flower=true flowerStage=3 eyes=happy butterfly=true"},
  {"burnt", "burnt=true eyes=x smoke=true"}, {"shock", "eyes=x spiky=true bolt=true spark=true flip=true"},
  {"sucked", "eyes=dizzy gone=true icon=nozzle"}, {"overpolished", "white=true shine=true sparkle=true eyes=x mouth=o"},
  {"cat", "gone=true icon=cat"}, {"bird", "gone=true icon=feather"}, {"dizzy", "eyes=dizzy flip=true stars=true mouth=tongue"},
  {"bubblegone", "gone=true icon=bubble"}, {"floataway", "balloon=true eyes=dizzy rot=-0.15"}, {"netted", "gone=true icon=net"},
  {"bug", "glitch=true eyes=wide"}, {"duck", "gone=true icon=duck"}, {"moss", "moss=true eyes=sleepy"},
  {"split", "splitBody=18 eyes=wide sweat=true"}, {"skeleton", "bones=true eyes=x"}, {"overeat", "belly=true eyes=happy mouth=1 sweat=true"},
  {"fishman", "legs=true drown=true eyes=wide"}, {"stuck", "stuck=true"}, {"hiccupfly", "halo=true wings=true eyes=closed mouth=smile"},
  {"knotted", "knot=true eyes=dizzy mouth=wavy"}, {"flat", "flat=true eyes=x mouth=o"}, {"nowake", "eyes=closed soul=true"},
  {"overhere", "gone=true eyes=wide"}, {"jumpout", "eyes=surprised sweat=true"}, {"golden", "palette=gold shine=true sparkle=true eyes=smug"},
  {"hermit", "hermit=true"}, {"abducted", "eyes=surprised mouth=o"}, {"meteor", "meteor=true"}, {"possessed", "ghost=true"},
  {"babies", "mom=true"}, {"fished", "eyes=x mouth=o rot=-1.57 gone=true"}, {"boiled", "boiled=true eyes=x mouth=smile blush=true"},
  {"photo", "photo=true"}, {"pigeon", "gone=true"}, {"star", "gone=true"}};
static const int NVAR = sizeof(VARIANT_DEFS) / sizeof(VARIANT_DEFS[0]);
const Opts* variantOf(const char* id) {
  static Opts* table = nullptr;
  if (!id) return nullptr;
  if (!table) { table = new Opts[NVAR]; for (int i = 0; i < NVAR; i++) table[i].parse(VARIANT_DEFS[i].spec); }
  for (int i = 0; i < NVAR; i++) if (!strcmp(VARIANT_DEFS[i].id, id)) return &table[i];
  return nullptr;
}

static const F FLAG_KEYS[] = {F_bubbly, F_spiky, F_white, F_frozen, F_burnt, F_flower, F_moss, F_stone, F_skeleton, F_bones, F_belly, F_wrinkles, F_puff, F_balloon,
  F_spark, F_shine, F_glitch, F_blush, F_stuck, F_knot, F_flat, F_bald, F_round, F_sushi, F_zen, F_meteor};

// ---------- キャッシュ（600 枚をこえたら捨てる。捨てた絵は次の drawFish まで生かしておく） ----------
static std::unordered_map<std::string, Grid*> fishCache;
static std::vector<Grid*> graveyard;
static int fishCacheN = 0;
void spritesFrameStart() {
  for (Grid* g : graveyard) delete g;
  graveyard.clear();
}
static void dropTintMemo();
template <class FN> static Grid* cached(const std::string& key, FN fn) {
  auto it = fishCache.find(key);
  if (it != fishCache.end() && it->second) return it->second;
#ifndef FISH_CACHE_BYTES
#ifdef ARDUINO
#define FISH_CACHE_BYTES (3u << 20)   // ESP32：3MB（PSRAM 8MB のうち）
#else
#define FISH_CACHE_BYTES (64u << 20)
#endif
#endif
#ifdef ARDUINO
  // 本体：キャッシュの見出し（文字列・Grid 本体）は内蔵 RAM を使うので、枚数を少なめにし、内蔵 RAM が減ったら捨てる
  bool full = fishCacheN > 260 || Grid::liveBytes > FISH_CACHE_BYTES || heap_caps_get_free_size(MALLOC_CAP_INTERNAL) < 70000;
#else
  bool full = fishCacheN > 600 || Grid::liveBytes > FISH_CACHE_BYTES;
#endif
  if (full) {
    for (auto& kv : fishCache) graveyard.push_back(kv.second);
    fishCache.clear(); fishCacheN = 0;
    dropTintMemo();
  }
  Grid* g = fn();
  fishCache[key] = g; fishCacheN++;
  return g;
}
// 単色化した複製（グリッチの色ずれ用）
//   2026-12-20：捨てるときに delete していなかった（メモリ漏れ）。元の絵がキャッシュから捨てられた後に
//   同じ住所の別の絵が来ると古い複製を返していたので、金魚の絵のキャッシュを捨てるときに一緒に捨てる
static std::vector<std::pair<std::pair<Grid*, Col>, Grid*>> tintMemo;   // 小さいので線形で十分
static void dropTintMemo() {
  for (auto& m : tintMemo) graveyard.push_back(m.second);   // この絵を描いている最中かもしれないので、消すのは次のフレームの頭
  tintMemo.clear();
}
static Grid* tinted(Grid* g, Col col) {
  for (auto& m : tintMemo) if (m.first.first == g && m.first.second == col) return m.second;
  if (tintMemo.size() >= 64) dropTintMemo();
  Grid* t = new Grid(g->w, g->h, g->ox, g->oy);
  for (int i = 0; i < g->w * g->h; i++) if (g->c[i]) t->c[i] = col;
  t->K = col; t->nkeep = 0;
  tintMemo.push_back({{g, col}, t});
  return t;
}

// ---------- 手描きコマ ----------
static int kfI(const Opts& o, F f, int n, bool wrap) {
  const V& v = o.v[f];
  if (v.t <= V_NULL || v.t == V_BOOL || (v.t == V_STR && (!v.s || !v.s[0]))) return -1;
  real x = floor(o.num(f));
  if (!std::isfinite(x)) return -1;
  int iv = (int)x;
  return wrap ? ((iv % n) + n) % n : (int)jmax(0, jmin(n - 1, iv));
}
static const FP BASE_FP = {0, 1, 1, 1, 0, 0, 1, 0.55, 1, 0, 0, 0, false};
struct FPdef { real bend, ts, tr, tl, ty, dl, dh, pa, ps, fw, sway, dy; bool hasTl; };
static const FPdef SWIM_FP[4] = {
  {-3.6, 1.04, 1.04, 0, 0, 1.8, 0.92, 1.05, 1, 0.9, 2, 0, false},
  {0, 0.78, 0.94, 0.86, 1, 0.3, 1.06, 0.5, 1.05, 0, 0, -1, true},
  {3.6, 1.04, 1.04, 0, 0, -1.5, 0.92, 0.0, 1, -0.9, -2, 0, false},
  {0, 0.78, 0.94, 0.86, -1, 0.3, 1.06, 0.5, 1.05, 0, 0, 1, true}};
static FP SWIM_FP8[8];
static void initSwim() {
  static bool done = false;
  if (done) return;
  done = true;
  static const int DY[8] = {0, -1, -1, -1, 0, 1, 1, 1};
  for (int i = 0; i < 8; i++) {
    const FPdef& a = SWIM_FP[i >> 1]; const FPdef& b = SWIM_FP[((i >> 1) + 1) & 3];
    real u = (i & 1) ? 0.5 : 0;
    FP q; memset(&q, 0, sizeof(q));
    auto mix = [&](real va, real vb) { return va + (vb - va) * u; };
    q.bend = mix(a.bend, b.bend); q.ts = mix(a.ts, b.ts); q.tr = mix(a.tr, b.tr); q.ty = mix(a.ty, b.ty); q.dl = mix(a.dl, b.dl);
    q.dh = mix(a.dh, b.dh); q.pa = mix(a.pa, b.pa); q.ps = mix(a.ps, b.ps); q.fw = mix(a.fw, b.fw); q.sway = mix(a.sway, b.sway);
    if (a.hasTl || b.hasTl) { q.hasTl = true; q.tl = mix(a.hasTl ? a.tl : 1, b.hasTl ? b.tl : 1); }
    if (u) { q.ty = jround(q.ty); q.sway = jround(q.sway); }
    q.dy = DY[i];
    SWIM_FP8[i] = q;
  }
}
struct SurpFP { real ts, tr, dh, ps, pa, sx, sy; };
static const SurpFP SURP_FP[3] = {{0.6, 0.82, 0.55, 0.8, 1.3, 0.86, 0.88}, {1.35, 1.15, 1.45, 1.3, -0.45, 1.06, 1.14}, {1.1, 1.05, 1.15, 1.1, 0.2, 0.98, 1.04}};
static bool blinkOk(const char* e) {
  static const char* const B[] = {"normal", "wide", "angry", "teary", "side", "surprised", "sparkle", "smug", "annoyed"};
  if (!e) return false;
  for (auto s : B) if (!strcmp(s, e)) return true;
  return false;
}
struct KF { int sw, sw8, tu; real sx, sy, dy; bool flip, tailAnchor; real ay; Opts ov; std::string key; };
static bool keyframes(const Opts& o, KF& K) {
  initSwim();
  int sw8 = !o.isNull(F_swimF8) ? kfI(o, F_swimF8, 8, true) : -1;
  int sw = sw8 >= 0 ? sw8 >> 1 : kfI(o, F_swimF, 4, true), tu = kfI(o, F_turnF, 5, false), ch = kfI(o, F_chewF, 4, true), bl = kfI(o, F_blinkF, 3, false),
      ea = kfI(o, F_eatF, 3, false), ro = kfI(o, F_rollF, 6, false), su = kfI(o, F_surpF, 3, false);
  real tr = jmax(0, jmin(1, o.nor(F_trim, 0)));
  if (!tr && sw < 0 && sw8 < 0 && tu < 0 && ch < 0 && bl < 0 && ea < 0 && ro < 0 && su < 0) return false;
  if (sw8 < 0 && sw >= 0) sw8 = sw * 2;
  K.sw = sw; K.sw8 = sw8; K.tu = tu; K.sx = 1; K.sy = 1; K.dy = 0; K.flip = false; K.tailAnchor = false; K.ay = 0;
  Opts& ov = K.ov;
  bool hasFp = false; FP fp;
  const char* eyes0 = o.b(F_eyes) ? o.str(F_eyes) : "normal";
  if (!eyes0) eyes0 = "normal";
  bool dead = !strcmp(eyes0, "x") || !strcmp(eyes0, "dizzy") || !strcmp(eyes0, "stone");
  if (sw8 >= 0) { fp = SWIM_FP8[sw8]; hasFp = true; K.dy += fp.dy; }
  if (su >= 0) {
    const SurpFP& sp = SURP_FP[su];
    if (!hasFp) { fp = BASE_FP; hasFp = true; }
    fp.ts *= sp.ts; fp.tr *= sp.tr; fp.dh *= sp.dh; fp.ps *= sp.ps; fp.pa = sp.pa; fp.bend *= 0.4; fp.dl *= 0.5;
    if (su == 0) { ov.v[F__shrink].t = V_BOOL; ov.v[F__shrink].n = 1; ov.shrink[0] = sp.sx; ov.shrink[1] = sp.sy; }
    else { K.sx *= sp.sx; K.sy *= sp.sy; }
    static const char* const EY[3] = {"tight", "surprised", "wide"};
    static const char* const MO[3] = {"wavy", "o", "o"};
    if (!dead) ov.set(F__eye, EY[su]);
    ov.set(F__mouth, MO[su]);
  }
  if (ch >= 0) {
    static const int BOB[4] = {0, 0, -1, 1};
    static const char* const CM[4] = {"c0", "c1", "c0", "c0"};
    ov.setb(F__cheeks, true); ov.set(F__bob, BOB[ch]); ov.set(F__mouth, CM[ch]);
    if (ch == 2) ov.setb(F__squint, true);
  }
  if (ea >= 0) {
    if (ea == 0) ov.set(F__mouth, "gulp"); else if (ea == 1) ov.set(F__mouth, "c0"); else ov.unset(F__mouth);
    static const real SX[3] = {1.12, 0.88, 0.97}, SY[3] = {0.93, 1.1, 1.03};
    K.sx *= SX[ea]; K.sy *= SY[ea]; K.tailAnchor = true;
    if (ea == 1) { ov.setb(F__cheeks, true); ov.set(F__bob, 1); }
  }
  if (ro > 0) {
    if (!hasFp) { fp = BASE_FP; hasFp = true; }
    static const real RA[6] = {0, 0.25, 0.5, 0.25, 0, 0}, RL[6] = {0, 0.55, 1, 0.55, 0, 0}, PS[6] = {1, 0.9, 0.8, 0.9, 1, 1};
    if (RA[ro]) ov.set(F__rollA, RA[ro]); else ov.unset(F__rollA);
    if (RL[ro]) ov.set(F__roll, RL[ro]); else ov.unset(F__roll);
    fp.ps *= PS[ro];
    K.sy *= ro == 5 ? 0.84 : ro == 2 ? 0.94 : 1; K.sx *= ro == 5 ? 1.08 : ro == 2 ? 1.03 : 1;
    K.flip = ro >= 3;
    if (ro == 5) { K.ay = -1; K.dy += 2; }
  }
  if (bl > 0 && blinkOk(ov.b(F__eye) ? ov.str(F__eye) : eyes0)) ov.set(F__eye, bl == 1 ? "half" : "shut");
  if (tr) {
    if (!hasFp) { fp = BASE_FP; hasFp = true; }
    fp.tl = (fp.hasTl && fp.tl ? fp.tl : 1) * (1 - 0.7 * tr); fp.hasTl = true;
    fp.tr = (fp.tr ? fp.tr : 1) * (1 - 0.3 * tr); fp.ts *= 1 - 0.5 * tr; fp.dh *= 1 - 0.85 * tr; fp.ps *= 1 - 0.75 * tr;
  }
  if (hasFp) { ov.v[F__fp].t = V_BOOL; ov.v[F__fp].n = 1; ov.fp = fp; }
  char buf[96];
  snprintf(buf, sizeof buf, "|KF%d,%d,%d,%d,%d,%d,%d,%d", sw8, tu, ch, bl, ea, ro, su, (int)R(tr * 20));
  K.key = buf;
  return true;
}

// JS の数を文字列にしたとき（キー用）。整数はそのまま、小数は最短表記
static std::string jnum(real v) {
  if (v == floor(v) && fabs(v) < 1e15) { char b[32]; snprintf(b, sizeof b, "%lld", (long long)v); return b; }
  char b[40];
  for (int p = 1; p <= 17; p++) { snprintf(b, sizeof b, "%.*g", p, v); if (strtod(b, nullptr) == v) break; }
  return b;
}
static std::string jstr(const Opts& o, F f) {   // String(o.x)（キー用）
  const V& v = o.v[f];
  switch (v.t) { case V_STR: return v.s ? v.s : ""; case V_NUM: return jnum(v.n); case V_BOOL: return v.n ? "true" : "false"; case V_NULL: return "null"; default: return "undefined"; }
}

static real q20(real v, real lo, real hi) {
  if (!std::isfinite(v) || v == 0) v = 1;
  v = jmax(lo, jmin(hi, v));
  return jround(v * 20) / 20;
}
static Opts newCauseOpts(const Opts& o) {
  Opts a;
  auto dflt = [&](F f, const char* d) { if (o.isNull(f)) a.set(f, d); else a.copyField(o, f); };
  auto dfltN = [&](F f, real d) { if (o.isNull(f)) a.set(f, d); else a.copyField(o, f); };
  auto dfltB = [&](F f, bool d) { if (o.isNull(f)) a.setb(f, d); else a.copyField(o, f); };
  if (o.b(F_meteor)) {
    a.setb(F_burnt, true); dflt(F_eyes, "dizzy"); dflt(F_mouth, "wavy"); dfltB(F_stars, true); dfltB(F_smoke, true); dfltN(F_wag, 0);
    a.set(F_sx, (o.isNull(F_sx) ? 1 : o.nor(F_sx, 1)) * 1.3); a.set(F_sy, (o.isNull(F_sy) ? 1 : o.nor(F_sy, 1)) * 0.55);
  }
  if (o.b(F_sushi)) { dflt(F_eyes, "x"); dfltN(F_wag, 0); dfltN(F_mouth, 0); }
  if (o.b(F_ghost)) { dflt(F_eyes, "sleepy"); dflt(F_mouth, "wavy"); dflt(F_brows, "worried"); }
  if (o.b(F_zen)) { dflt(F_eyes, "calm"); dflt(F_mouth, "smile"); dfltN(F_wag, 0.3); if (o.isNull(F_front) && o.isNull(F_turn)) a.setb(F_front, true); }
  if (o.b(F_mom)) { dflt(F_eyes, "closed"); dflt(F_mouth, "smile"); dfltB(F_sweat, true); dfltB(F_blush, true); }
  return merge(o, a);
}

// ---------- 魚のまわり ----------
struct HeadInfo { bool front; real fx, fy; bool mirror; };
struct HeadPos { real dir, hh, headX; };
static HeadPos headPos(real x, real y, const Opts& o, real sc, const Stage& S, const HeadInfo* info) {
  (void)y;
  real dir = info && info->mirror ? -1 : 1;
  real fx = info ? info->fx : 1, fy = info ? info->fy : 1;
  real hh = (o.b(F_puff) ? 16 : S.ry + 2) * sc * fy;
  real headX = info && info->front ? x : x + dir * (S.cx + S.rx - S.vc - 6) * sc * fx;
  return HeadPos{dir, hh, R(headX)};
}
static void drawFishMark(Canvas& ctx, real x, real y, const Opts& o, real sc, const Stage& S, real t, const HeadInfo* info) {
  x = R(x); y = R(y);
  HeadPos H = headPos(x, y, o, sc, S, info);
  const char* m = o.isTrue(F_mark) ? "!" : o.str(F_mark);
  if (!m) return;
  real top = o.b(F_flip) ? y + H.hh + 9 : y - H.hh - 6;
  if (o.b(F_flower) && !o.b(F_flip)) top -= 12 * sc;
  // MARK_ALIAS[m] || m
  const char* ma = m;
  if (!strcmp(m, "♪")) ma = "note"; else if (!strcmp(m, "💢")) ma = "anger"; else if (!strcmp(m, "♥") || !strcmp(m, "❤")) ma = "heart";
  else if (!strcmp(m, "z") || !strcmp(m, "Z") || !strcmp(m, "zz")) ma = "zzz";
  if (!strcmp(ma, "sweat")) drawMark(ctx, H.headX - H.dir * R(3 * sc), y - H.hh + R(5 * sc), "sweat", t, sc);
  else if (!strcmp(ma, "zzz")) drawMark(ctx, H.headX + H.dir * R(2 * sc), top, "zzz", t, sc);
  else drawMark(ctx, H.headX + H.dir * R(5 * sc), top - R(2 * sc), m, t, sc);
}
static void drawFishFx(Canvas& ctx, real x, real y, const Opts& o, real sc, const Stage& S, real t, const HeadInfo* info) {
  x = R(x); y = R(y);
  HeadPos H = headPos(x, y, o, sc, S, info);
  real dir = H.dir, hh = H.hh, headX = H.headX;
  if (o.b(F_smoke)) drawSmoke(ctx, x - dir * 3 * sc, y - hh - 2, t);
  if (o.b(F_fumes)) drawFumes(ctx, x, y - hh - 1, t);
  if (o.b(F_stars)) drawStars(ctx, headX - dir * 2, y - hh - 6 * sc, t);
  if (o.b(F_lightning)) { drawLightning(ctx, x - 22 * sc, y - 4, t); drawLightning(ctx, x + 22 * sc, y + 2, t + 0.37); }
  if (o.b(F_bolt)) drawBolt(ctx, headX - dir * R(4 * sc), y - hh - R(o.b(F_spiky) ? 13 : 6) * sc, jmin(1, sc), (int)floor(t * 6) & 1, o.b(F_flip));
  if (o.b(F_sparkle)) drawSparkles(ctx, x, y, t, 22 * sc);
  if (o.b(F_sweat)) {
    real sy = y - hh - 2 + fmod(R(t * 6), 3);
    real swx = o.b(F_split) ? x : headX + dir * 2;
    drawDrop(ctx, swx - 4 * sc, sy); drawDrop(ctx, swx + 5 * sc, sy + 2);
  }
  if (o.b(F_bubbly))
    for (int bk = 0; bk < 4; bk++) { real bq = fmod(t * 0.5 + bk / 4.0, 1); drawBubble(ctx, x + R((hash(bk, 3) - 0.5) * 36 * sc + sin(bq * 7 + bk) * 2), y - R((6 + bq * 30) * sc), bk & 1 ? 1 : 2); }
  if (o.b(F_balloon))
    for (int k = 0; k < 3; k++) { real bp = fmod(t * 0.6 + k / 3.0, 1); drawBubble(ctx, x + dir * R((k - 1) * 9 * sc) + R(sin(bp * 6 + k) * 1.5), y - R((10 + bp * 14) * sc), k == 1 ? 2 : 1); }
  if (o.b(F_zen))
    for (int zk = 0; zk < 5; zk++) { real zp = fmod(t * 0.35 + zk / 5.0, 1); rectc(ctx, x + R((hash(zk, 7) - 0.5) * 34 * sc + sin(zp * 7 + zk) * 2), y + R((10 - zp * 34) * sc), 1, 1, zk & 1 ? C(0xfff6b0) : C(0xffe14a)); }
  if (o.b(F_halo)) drawHalo(ctx, headX - dir * R(2 * sc), o.b(F_flip) ? y + hh + R(5 * sc) : y - hh - R(5 * sc), sc, t);
  if (o.b(F_soul)) drawSoul(ctx, x + dir * R(4 * sc), y - hh - R(14 * sc), t, sc < 0.9 ? jmax(0.4, sc) : 1);
  if (o.b(F_stuck)) { real ckx = x + dir * R((S.cx - 1 - S.vc) * sc * info->fx); drawCrack(ctx, ckx, y - R(2 * sc), 0.55 * sc); }
  if (o.b(F_butterfly)) drawButterfly(ctx, headX + R(cos(t * 1.7) * 12 * sc), (o.b(F_flip) ? y + hh + 16 * sc : y - hh - 16 * sc) + R(sin(t * 3.4) * 4), t);
  if (o.b(F_fly)) { real fa = t * 4; drawFly(ctx, x + R(cos(fa) * 20 * sc), y - hh + R(sin(fa * 1.3) * 6 * sc) - 4, t); }
  if (o.b(F_burnt) && o.b(F_smoke))
    for (int ak = 0; ak < 4; ak++) { real ap = fmod(t * 0.4 + ak / 4.0, 1); rectc(ctx, x + R((hash(ak, 3) - 0.5) * 30 * sc + sin(ap * 9 + ak) * 2), y - hh + R(ap * 30 * sc), 2, 1, ak & 1 ? C(0xc8c0b8) : C(0x8a8078)); }
  if (o.b(F_spark) && ((int)floor(t * 12) & 1))
    for (int sk = 0; sk < 5; sk++) rectc(ctx, x + R((hash(sk, floor(t * 12)) - 0.5) * 50 * sc), y + R((hash(floor(t * 12), sk) - 0.5) * 34 * sc), 1, 1, sk & 1 ? C(0xffffff) : C(0xfff27a));
  if (o.b(F_shine) && o.b(F_sparkle) && !o.is(F_palette, "gold"))
    for (int bb2 = 0; bb2 < 3; bb2++) { real bp = fmod(t * 0.5 + bb2 / 3.0, 1); drawBubble(ctx, x + R((bb2 - 1) * 12 * sc + sin(bp * 8) * 2), y - R(bp * 26 * sc), bb2 == 1 ? 2 : 1); }
  if (o.b(F_stars))
    for (int sw2 = 0; sw2 < 2; sw2++)
      for (int sa = 0; sa < 7; sa++) {
        real an2 = t * 5 + sw2 * JS_PI + sa * 0.12;
        real a = floor((0.9 - sa * 0.12) * 100 + 0.5) / 100;   // toFixed(2)
        rectp(ctx, x + R(cos(an2) * 22 * sc), y + R(sin(an2) * 9 * sc), 1, 1, RGBA(255, 255, 255, a));
      }
  if (o.b(F_drown)) {
    real mx = headX + dir * 8 * sc, my = y + 2;
    for (int b = 0; b < 4; b++) {
      real ph2 = fmod(t * 1.4 + b * 0.25, 1);
      drawBubble(ctx, mx + dir * R(sin((ph2 + b) * 9) * 2), my - R(ph2 * 26), b % 2 ? 1 : 2);
    }
  }
}

static void glitchGhosts(Canvas& ctx, Grid* g, real x, real y, const BlitOpt& bo, int frame) {
  real a0 = ctx.globalAlpha;
  real d1 = 1 + floor(hash(frame, 1) * 3), d2 = 1 + floor(hash(frame, 2) * 3);
  ctx.globalAlpha = a0 * 0.7;
  blit(ctx, tinted(g, C(0xff2aa0)), x - d1, y, bo);
  blit(ctx, tinted(g, C(0x20e8ff)), x + d2, y + (frame & 1), bo);
  ctx.globalAlpha = a0;
  real sc = bo.scale ? bo.scale : 1;
  static const Col GC[4] = {C(0xff00ff), C(0x00ffff), C(0xffff00), C(0xffffff)};
  for (int k = 0; k < 4; k++) {
    if (hash(k, frame + 9) < 0.45) continue;
    real by = R(y + (hash(k + 3, frame) - 0.5) * 30 * sc), bx = R(x + (hash(k + 7, frame) - 0.5) * 40 * sc);
    real bw = 4 + floor(hash(k, frame + 4) * 14 * sc);
    rectc(ctx, bx, by, bw, 1, GC[(k + frame) & 3]);
    if (hash(k, frame + 5) > 0.6) rectc(ctx, bx + 2, by + 1, jmax(1, bw - 4), 1, C(0x000000));
  }
}

// ---------- drawFish ----------

// ---------- 新しい金魚（ドット絵の切り出し。tools/fish_sprites.py） ----------
bool drawCodexAfter(Canvas& ctx, real x, real y, const Opts& o);
bool useSpriteFish = true;   // PC のテスト（JS と同じ絵か比べる）では false
static Grid* spriteGrid(int st, int id, const Pal* p) {
  char k[48]; snprintf(k, sizeof k, "SP|%d|%d|%p", st, id, (const void*)p);
  return cached(k, [&]() {
    const FishSpr& f = FSP[st][id];
    Grid* g = new Grid(f.w, f.h, f.ox, f.oy);
    Col map[12];
    for (int i = 0; i < 12; i++) map[i] = i ? C(FSP_PAL[i]) : 0;
    if (p) { map[2] = p->B; map[3] = p->D; map[4] = p->L; map[5] = p->P; if (p->K && p->K != FK) map[1] = p->K; }
    for (int y = 0; y < f.h; y++) for (int x = 0; x < f.w; x++) { uint8_t v = f.px[y * f.w + x]; if (v) g->c[y * f.w + x] = map[v]; }
    return g;
  });
}
// 形が変わる飾り（とげ・苔・骨・花など）があるときは、前の描き方のまま
// 新しい金魚の上に「飾り」として重ねられるもの（体の形は変えないもの）
static const F OVERLAY[] = {F_bubbly, F_spiky, F_flower, F_moss, F_belly, F_meteor, F_wings, F_glitch, F_frozen, F_legs, F_sushi, F_zen};
static bool overlayOutsideOnly(const Opts& o) { return o.b(F_frozen) || o.b(F_legs) || o.b(F_sushi) || o.b(F_zen); }   // 体の内側は新しい絵のまま
static bool spriteOk(const Opts& o) {
  static const F SHAPE[] = {F_bubbly, F_spiky, F_flower, F_moss, F_stone, F_skeleton, F_bones, F_belly, F_glitch, F_knot, F_flat,
    F_bald, F_round, F_sushi, F_zen, F_meteor, F_legs, F_wings, F_hermit, F_split, F_splitBody, F_trim, F_frozen};   // ふくらむ（puff・balloon）は新しい絵をふくらませる。凍ったときは新しい絵を凍った色で、氷の箱だけ重ねる
  for (F f : SHAPE) if (o.b(f)) return false;
  if (o.gm) return false;   // 死に際のコマ（_dk・色まぜ・裏返り）は、新しい絵に色と傾きをのせて描く
  return true;
}
static int pickSprite(const Opts& o, bool isFront, int frame, const char* mk, int st) {
  if (isFront) return FSP_front;
  const char* e = o.str(F_eyes); if (!e || !o.b(F_eyes)) e = "normal";
  auto is = [&](const char* a) { return !strcmp(e, a); };
  int bf = o.b(F_blinkF) ? (int)o.num(F_blinkF) : 0;
  if (!strcmp(mk, "c1")) return FSP_puff;
  if (!strcmp(mk, "c0") || !strcmp(mk, "c2")) return FSP_chew;
  if (o.b(F_cheeks)) return FSP_puff;
  if (!strcmp(mk, "o")) return (is("surprised") || is("wide")) ? FSP_o : FSP_open;
  if (is("closed") || is("happy")) return o.b(F_blush) ? FSP_blush : (!strcmp(mk, "smile") || !strcmp(mk, "grin")) ? FSP_happy : FSP_closed;
  if (is("sleepy")) return FSP_half;
  if (is("annoyed")) return FSP_annoyed;
  if (is("x")) return FSP_x;
  if (is("dizzy")) return FSP_dizzy;
  if (is("wide") || is("surprised")) return FSP_wide;
  if (is("side")) return FSP_side;
  if (is("teary")) return FSP_teary;
  if (is("sparkle") || is("smug")) return FSP_sparkle;
  if (bf == 1) return FSP_half;
  if (bf >= 2) return FSP_closed;
  if (o.is(F_look, "up")) return FSP_up;
  if (FSP_HAS_NEW_SWIM[st]) { static const int SEQ[8] = {0, 1, 2, 3, 3, 2, 1, 0}; return FSP_tail0 + SEQ[frame]; }   // 尾びれ 4 段階
  return (frame & 4) ? FSP_swim : FSP_idle;
}

void drawFish(Canvas& ctx, real x, real y, const Opts& opts) {
  Opts o = opts;
  if (o.has(F_die) && dieExists(o.dieK)) { drawDie(ctx, x, y, o); return; }
  if (drawCodexAfter(ctx, x, y, o)) return;   // die.cpp：Codex が描いた死に方の、死んだあとの絵
  if (o.is(F_variant, "split") && o.isFalse(F_split) && o.v[F_turn].t == V_NUM && o.num(F_turn) == 0 && o.nor(F_scale, 1) < 1 && o.v[F_sx].t == V_NUM && o.num(F_sx) == 1 && o.v[F_sy].t == V_NUM && o.num(F_sy) == 1) return;
  if (o.b(F_variant)) { const Opts* vd = variantOf(o.str(F_variant)); if (vd) o = merge(*vd, o); }
  if (o.b(F_photo)) { drawPolaroid(ctx, x, y, o); return; }
  if (o.b(F_boiled)) { drawBoiled(ctx, x, y, o); return; }
  if (o.b(F_balloon) && !o.b(F_puff)) o.setb(F_puff, true);
  if (o.b(F_bubble) && !o.b(F_mark)) o.copyField(o, F_bubble), o.v[F_mark] = o.v[F_bubble];
  if (o.b(F_meteor) || o.b(F_sushi) || o.b(F_ghost) || o.b(F_zen) || o.b(F_mom)) o = newCauseOpts(o);
  KF KFv; bool hasKF = keyframes(o, KFv);
  if (hasKF) o = merge(o, KFv.ov);
  int st = stageOf(o); const Stage& S = STAGES[st];
  real tt = o.nor(F_t, 0);
  int frame = (int)floor(tt * 8) & 7;
  real wag = o.isNull(F_wag) ? 1 : o.num(F_wag);
  if (!std::isfinite(wag)) wag = 1;
  int tframe = toInt32(floor(tt * 8 * wag)) & 7;
  if (o.b(F_stone) || o.b(F_frozen) || o.b(F_flat)) frame = tframe = 0;
  if (o.b(F_stuck)) tframe = ((int)fmod(floor(tt * 7), 5) < 2) ? ((int)floor(tt * 16) & 1) * 2 : 0;
  if (hasKF && KFv.sw8 >= 0 && !(o.b(F_stone) || o.b(F_frozen) || o.b(F_flat))) frame = tframe = KFv.sw8;
  real tv = o.b(F_front) ? 0.5 : o.nor(F_turn, 0);
  tv = jmax(0, jmin(1, tv));
  if (hasKF && KFv.tu >= 0) { static const real TU[5] = {0, 0.25, 0.5, 0.75, 1}; tv = TU[KFv.tu]; }
  if (o.b(F_sushi)) tv = tv > 0.5 ? 1 : 0;
  real cs = cos(JS_PI * tv), ac = fabs(cs);
  bool noFront = o.b(F_stone) || o.b(F_bones) || o.b(F_split) || o.b(F_splitBody) || o.b(F_stuck) || o.b(F_knot) || o.b(F_sushi);
  bool isQ = hasKF && (KFv.tu == 1 || KFv.tu == 3) && !noFront && !(o.b(F_puff) || o.b(F_legs) || o.b(F_ghost) || o.b(F_moss) || o.b(F_flower) || o.b(F_flat) || o.b(F_wings) || o.b(F_hermit) || o.b(F_dragon));
  bool isFront = !isQ && ac < 0.35 && !noFront;
  bool turnBack = cs < 0 && !isFront;
  real tsx = isFront || isQ ? 1 : jmax(0.3, ac);
  bool shrinkT = o.has(F__shrink) && (o.b(F_flat) || o.b(F_knot) || o.b(F_split));
  if (shrinkT) tsx *= o.shrink[0];
  real shY = shrinkT ? o.shrink[1] : 1;
  real qx = q20(tsx * (o.isNull(F_sx) ? 1 : o.num(F_sx)) * (hasKF ? KFv.sx : 1), 0.15, 3);
  real qy = q20((o.isNull(F_sy) ? 1 : o.num(F_sy)) * (hasKF ? KFv.sy : 1) * shY, 0.15, 3);
  const char* mk = mouthOf(o);
  std::string key = std::to_string(st) + "|" + std::to_string(frame) + "|" + (o.b(F_eyes) ? jstr(o, F_eyes) : "normal") + "|" + mk + "|" +
                    (o.b(F_palette) ? jstr(o, F_palette) : "") + "|" + (o.b(F_look) ? jstr(o, F_look) : "");
  for (F f : FLAG_KEYS) if (o.b(f)) { key += "|"; key += F_NAMES[f]; }
  if (o.b(F_spiky)) key += "|sk" + jstr(o, F_spiky);
  if (o.b(F_legs)) key += "|L";
  if (o.type(F_moss) == V_NUM && o.num(F_moss) < 1) key += "|ms" + std::to_string((int)jround(o.num(F_moss) * 20));   // 生えかけのコケ（5% きざみ）
  if (o.b(F_flower)) key += "|fs" + (o.isNull(F_flowerStage) ? std::string("3") : jnum(R(o.nor(F_flowerStage, 0))));
  if (tframe != frame) key += "|w" + std::to_string(tframe);
  if (o.b(F_brows)) key += "|b" + jstr(o, F_brows);
  if (o.b(F_cheeks)) key += "|ch" + jnum(cheekBob(o));
  if (isFront) key += "|FRONT";
  if (isQ) key += "|Q";
  if (hasKF) key += KFv.key;
  if (o.b(F__dk)) key += "|D" + jstr(o, F__dk);
  int fcol = colorOf(o);
  if (fcol != CO_orange) { key += "|c"; key += COLOR_NAMES[fcol]; }
  real sc = o.isTrue(F_scale) ? 2 : o.nor(F_scale, 1);
  bool mirror = (o.nor(F_dir, 1) < 0) != turnBack;
  BlitOpt bo; bo.mirror = mirror; bo.flip = o.b(F_flip) != (hasKF && KFv.flip); bo.rot = o.nor(F_rot, 0); bo.scale = sc;
  bo.offx = isQ ? -2 : isFront ? 0 : S.vc; bo.offy = 0;
  HeadInfo fxInfo{isFront, isQ ? qx * 0.45 : qx, qy, mirror};
  if (hasKF && KFv.dy) y += KFv.dy * sc;
  real sqx = (hasKF && KFv.tailAnchor && !isFront && !isQ) ? S.tb - S.tl : bo.offx, sqy = hasKF && KFv.ay ? R(KFv.ay * S.ry) : 0;
  std::string sqk = (sqx != bo.offx || sqy) ? "@" + jnum(sqx) + "," + jnum(sqy) : "";
  if (o.b(F_hermit)) { drawHermit(ctx, x, y + R(8 * sc), tt); return; }
  const Col softK = palOf(o)->K == FK ? FK : 0;   // 輪郭を体の色の濃い色に（X線・おばけなど色のちがう縁はそのまま）
  if (useSpriteFish && spriteOk(o)) {
    int id = pickSprite(o, isFront || isQ, frame, mk, st);
    // 向きを変える途中（斜め）は、斜めの絵があれば縮めずにそれを使う（ふつうの顔のときだけ）
    bool turnArt = FSP_HAS_NEW_SWIM[st] && !isFront && !isQ && ac < 0.9 && (id == FSP_idle || id == FSP_swim || (id >= FSP_tail0 && id <= FSP_tail3));
    if (turnArt) id = FSP_turnq;
    const Pal* sp = (o.pal || o.b(F_ghost) || o.b(F_palette) || o.b(F_white) || o.b(F_frozen) || o.b(F_burnt) || fcol != CO_orange) ? palOf(o) : nullptr;
    Grid* g = spriteGrid(st, id, sp);
    real sqx2 = (isFront || isQ) ? 1 : turnArt ? qx / tsx : qx / tsx * jmax(0.55, tsx);   // 向きを変える途中は横を少し縮める
    // 死に際の裏返り（_roll）は、たてに縮めて「横に転がる」ように見せる
    real sqy2 = o.b(F__roll) ? q20(qy * jmax(0.5, 1 - 0.5 * fabs(o.num(F__roll))), 0.15, 3) : qy;
    if (o.b(F_puff) || o.b(F_balloon)) { sqx2 = q20(sqx2 * 1.15, 0.15, 3); sqy2 = q20(sqy2 * 1.4, 0.15, 3); }   // ふくらんだ
    if (sqx2 != 1 || sqy2 != 1) { Grid* g0 = g; char k2[64]; snprintf(k2, sizeof k2, "SP|%d|%d|%p|q%d,%d", st, id, (const void*)sp, (int)jround(sqx2 * 20), (int)jround(sqy2 * 20)); g = cached(k2, [&]() { return squeeze(g0, jround(sqx2 * 20) / 20, jround(sqy2 * 20) / 20, 0, 0); }); }
    BlitOpt sbo = bo; sbo.mirror = (isFront || isQ) ? false : !mirror; sbo.offx = 0;   // 絵は左向き
    real ga0 = ctx.globalAlpha;
    if (o.b(F_ghost)) ctx.globalAlpha = ga0 * (0.78 + 0.08 * sin(tt * 3));
    g->soft = softK;
    const bool cut = o.b(F_stuck) && !isFront && !isQ;   // ガラスに刺さった：頭の先をガラスの向こうに（見えなくする）
    if (cut) {
      real d = mirror ? -1 : 1, cx = R(x + d * (S.cx - 1 - S.vc) * sc);
      ctx.save(); ctx.beginPath();
      if (d > 0) ctx.rect(x - 200, y - 200, cx - (x - 200), 400); else ctx.rect(cx, y - 200, 200 + (x - cx) + 200, 400);
      ctx.clip();
    }
    blit(ctx, g, x, y, sbo);
    if (cut) ctx.restore();
    ctx.globalAlpha = ga0;
    if (!o.isFalse(F_fx)) drawFishFx(ctx, x, y, o, sc, S, tt, &fxInfo);
    if (o.b(F_mark)) drawFishMark(ctx, x, y, o, sc, S, tt, &fxInfo);
    return;
  }
  static int overlayDepth = 0;
  if (useSpriteFish && !overlayDepth) {
    // 古い描き方で「飾りあり」と「飾りなし」を作り、ちがう画素（＝飾り）だけを、新しい金魚の上に重ねる
    Opts ob = o; bool any = false;
    for (F f : OVERLAY) if (o.b(f)) { ob.unset(f); any = true; }
    if (o.gm) { ob.gm = nullptr; ob.v[F__gm].t = V_NULL; any = true; }   // 死に際の小物（くちばし・羽・とげ・色の切りかえ）
    if (any && spriteOk(ob)) {
      const Pal* po = palOf(o);
      if (po != palOf(ob)) { ob.pal = po; ob.v[F__pal].t = V_NUM; }   // 凍った色・苔の色などは体にも入れる
      if (o.b(F_wings) && !o.isFalse(F_fx)) drawWings(ctx, x, y, o, sc, S, tt, fxInfo.front, fxInfo.fx, fxInfo.fy, fxInfo.mirror);
      if (o.b(F_legs) && !o.b(F_skeleton)) {
        real ll = o.isNull(F_legLen) ? 24 : jmax(2, R(o.nor(F_legLen, 0)));
        std::string lkey = std::to_string(st) + "|legs|" + std::to_string(frame) + "|" + jnum(ll) + "|" + (fcol != CO_orange ? std::string("c") + COLOR_NAMES[fcol] : "") + (o.b(F__dk) ? "|D" + jstr(o, F__dk) : "");
        Grid* lg = cached(lkey, [&]() { return buildLegs(o, frame, S, ll); });
        BlitOpt lbo = bo;
        if (isFront) { lbo.offx = S.cx - 1; lbo.mirror = false; }
        real lqx = isFront ? q20(o.isNull(F_sx) ? 1 : o.num(F_sx), 0.15, 3) : qx;
        if (lqx != 1 || qy != 1) { Grid* lg0 = lg; real lofx = lbo.offx; lg = cached(lkey + "|q" + jnum(lqx) + "," + jnum(qy) + (isFront ? "F" : ""), [&]() { return squeeze(lg0, lqx, qy, lofx, 0); }); }
        blit(ctx, lg, x, y, lbo);
      }
      Opts os = ob; os.setb(F_fx, false); os.unset(F_mark); os.unset(F_variant);   // variant はもう o に混ぜてある（混ぜ直すと飾りがもどる）
      overlayDepth++; drawFish(ctx, x, y, os); overlayDepth--;
      std::string qk = "|q" + jnum(qx) + "," + jnum(qy) + sqk + (o.b(F_meteor) ? "|bump" : "");
      Grid* deco = cached(key + qk + "|deco", [&]() -> Grid* {
        std::vector<Grid*> tmp;   // とちゅうで作った写し（あとで消す）
        auto proc = [&](const Opts& q, const std::string& k) {
          Grid* g0 = cached(k, [&]() {
            Grid* gb0 = isQ ? buildQuarter(q, frame, S, tframe) : isFront ? buildFront(q, frame, S, tframe) : buildFish(q, frame, S, nullptr, tframe);
            return q.gm ? q.gm(gb0, q, S, frame, tframe, isFront) : gb0;
          });
          if (qx != 1 || qy != 1) { g0 = squeeze(g0, qx, qy, sqx, sqy); tmp.push_back(g0); }
          if (q.b(F_meteor)) { g0 = addBump(g0, S, isFront, bo.offx, qx); tmp.push_back(g0); }
          return g0;
        };
        Grid* gf = proc(o, key);
        Grid* gb = proc(ob, key + "|base");
        Grid* d = new Grid(gf->w, gf->h, gf->ox, gf->oy);
        // 体の内側は、古い金魚に使われている色（目・口・体）以外だけ（苔・花びらなど）。古い顔が新しい顔に重ならないように
        const bool outOnly = overlayOutsideOnly(o);
        std::vector<Col> fishCols;
        for (int i = 0; i < gb->w * gb->h; i++) { Col q = gb->c[i]; if (q && std::find(fishCols.begin(), fishCols.end(), q) == fishCols.end()) fishCols.push_back(q); }
        for (int yy = 0; yy < gf->h; yy++)
          for (int xx = 0; xx < gf->w; xx++) {
            Col cf = gf->c[yy * gf->w + xx];
            int bx = xx - gf->ox + gb->ox, by = yy - gf->oy + gb->oy;
            Col cb = (bx >= 0 && by >= 0 && bx < gb->w && by < gb->h) ? gb->c[by * gb->w + bx] : 0;
            if (cf && cf != cb && (!cb || (!outOnly && std::find(fishCols.begin(), fishCols.end(), cf) == fishCols.end()))) d->c[yy * gf->w + xx] = cf;
          }
        for (Grid* t : tmp) delete t;
        return d;
      });
      blit(ctx, deco, x, y, bo);
      if (!o.isFalse(F_fx)) drawFishFx(ctx, x, y, o, sc, S, tt, &fxInfo);
      if (o.b(F_mark)) drawFishMark(ctx, x, y, o, sc, S, tt, &fxInfo);
      return;
    }
  }
  if (o.b(F_wings) && !o.isFalse(F_fx)) drawWings(ctx, x, y, o, sc, S, tt, fxInfo.front, fxInfo.fx, fxInfo.fy, fxInfo.mirror);
  if (o.b(F_flat) || o.b(F_knot)) {
    std::string k1 = key + (o.b(F_flat) ? "|flat" : "|knot");
    Grid* gk = cached(k1, [&]() { Grid* gk1 = o.b(F_flat) ? buildFlat(o, S) : buildKnot(o, frame, S, tframe); return o.gm ? o.gm(gk1, o, S, frame, tframe, false) : gk1; });
    if (o.b(F_flat)) { bo.mirror = false; fxInfo.front = true; }
    bo.offx = 0;
    if (qx != 1 || qy != 1) { Grid* gk0 = gk; gk = cached(k1 + "|q" + jnum(qx) + "," + jnum(qy), [&]() { return squeeze(gk0, qx, qy, 0, 0); }); }
    gk->soft = softK;
    blit(ctx, gk, x, y, bo);
    if (!o.isFalse(F_fx)) drawFishFx(ctx, x, y, o, sc, S, tt, &fxInfo);
    if (o.b(F_mark)) drawFishMark(ctx, x, y, o, sc, S, tt, &fxInfo);
    return;
  }
  if (o.b(F_legs) && !o.b(F_skeleton)) {
    real ll = o.isNull(F_legLen) ? 24 : jmax(2, R(o.nor(F_legLen, 0)));
    std::string lkey = std::to_string(st) + "|legs|" + std::to_string(frame) + "|" + jnum(ll) + "|" + (o.b(F_palette) ? jstr(o, F_palette) : "") +
                       (o.b(F_white) ? "w" : "") + (o.b(F_frozen) ? "f" : "") + (o.b(F_burnt) ? "b" : "") + (o.b(F_stone) ? "s" : "") + (o.b(F_wrinkles) ? "o" : "") +
                       (o.b(F_drown) ? "d" : "") + (fcol != CO_orange ? std::string("|c") + COLOR_NAMES[fcol] : "") + (o.b(F__dk) ? "|D" + jstr(o, F__dk) : "");
    Grid* lg = cached(lkey, [&]() { return buildLegs(o, frame, S, ll); });
    BlitOpt lbo = bo;
    if (isFront) { lbo.offx = S.cx - 1; lbo.mirror = false; }
    real lqx = isFront ? q20(o.isNull(F_sx) ? 1 : o.num(F_sx), 0.15, 3) : qx;
    if (lqx != 1 || qy != 1) { Grid* lg0 = lg; real lofx = lbo.offx; lg = cached(lkey + "|q" + jnum(lqx) + "," + jnum(qy) + (isFront ? "F" : ""), [&]() { return squeeze(lg0, lqx, qy, lofx, 0); }); }
    lg->soft = softK;
    blit(ctx, lg, x, y, lbo);
  }
  Grid* g = cached(key, [&]() {
    Grid* gb = isQ ? buildQuarter(o, frame, S, tframe) : isFront ? buildFront(o, frame, S, tframe) : buildFish(o, frame, S, nullptr, tframe);
    if (o.gm) gb = o.gm(gb, o, S, frame, tframe, isFront);
    return gb;
  });
  if (qx != 1 || qy != 1) { Grid* g0 = g; g = cached(key + "|q" + jnum(qx) + "," + jnum(qy) + sqk, [&]() { return squeeze(g0, qx, qy, sqx, sqy); }); }
  if (o.b(F_meteor)) { Grid* g1 = g; real ofx = bo.offx; g = cached(key + "|q" + jnum(qx) + "," + jnum(qy) + "|bump", [&]() { return addBump(g1, S, isFront, ofx, qx); }); }
  if (o.b(F_glitch)) glitchGhosts(ctx, g, x, y, bo, frame);
  real ga0 = ctx.globalAlpha;
  if (o.b(F_ghost)) ctx.globalAlpha = ga0 * (0.78 + 0.08 * sin(tt * 3));
  g->soft = softK;
  blit(ctx, g, x, y, bo);
  ctx.globalAlpha = ga0;
  if (!o.isFalse(F_fx)) drawFishFx(ctx, x, y, o, sc, S, tt, &fxInfo);
  if (o.b(F_mark)) drawFishMark(ctx, x, y, o, sc, S, tt, &fxInfo);
}

}  // namespace kingyo
