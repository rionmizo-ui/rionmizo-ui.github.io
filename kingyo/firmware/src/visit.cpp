// visit.cpp — sprites.js のお客さん（巻貝・カニ・エビ・カメ・ドジョウ・ナマズ）と、
// イベントの小物（猫・UFO・板前の手・おばけ・なぞの粒・合図・釣り針・太陽・温度計・氷・カメラ・帽子・手袋）
#include "sprites.h"
#include "spr.h"
#include "jsmath.h"
#include <algorithm>
#include <cstring>
#include <string>

namespace kingyo {

static const Col PK = C(0x2a1408), FRIEND_CREAM = C(0xffe2ab), FRIEND_RED = C(0xff5033), WHITE = C(0xffffff);
static inline real clampd(real v, real a, real b) { return v < a ? a : v > b ? b : v; }

// ---------- ポップなお客さん用の小道具（sprites.js 5099〜5118） ----------
static bool pE(int x, int y, real cx, real cy, real rx, real ry) { real a = (x + 0.5 - cx) / rx, b = (y + 0.5 - cy) / ry; return a * a + b * b <= 1; }
static bool pSeg(int x, int y, real x0, real y0, real x1, real y1, real r) {
  real px = x + 0.5, py = y + 0.5, dx = x1 - x0, dy = y1 - y0, L2 = dx * dx + dy * dy; if (!L2) L2 = 1;
  real t = std::max((real)0, std::min((real)1, ((px - x0) * dx + (py - y0) * dy) / L2));
  real qx = x0 + dx * t - px, qy = y0 + dy * t - py; return qx * qx + qy * qy <= r * r;
}
struct Box { real b[4]; };
static Box pBox(real cx, real cy, real rx, real ry) { return Box{{cx - rx - 2, cy - ry - 2, cx + rx + 2, cy + ry + 2}}; }
static void popEye(Grid* g, real cx, real cy, real r, real look) {
  Box b = pBox(cx, cy, r, r);
  g->stamp([&](int x, int y) -> Col { return pE(x, y, cx, cy, r, r) ? WHITE : 0; }, PK, b.b);
  real lx = R(cx - 1 + look), ly = R(cy - 0.5);
  g->set(lx, ly, PK); g->set(lx + 1, ly, PK); g->set(lx, ly + 1, PK); g->set(lx + 1, ly + 1, PK); g->set(lx, ly, WHITE);
}
static void friendOval(Grid* g, real x, real y, real rx, real ry, Col color, bool outline = true) {
  Box b = pBox(x, y, rx, ry);
  g->stamp([&](int px, int py) -> Col { return pE(px, py, x, y, rx, ry) ? color : 0; }, outline ? PK : OL_NONE, b.b);
}
static void friendMouth(Grid* g, real x, real y, real w, real h) {
  friendOval(g, x, y, w + 1, h + 1, PK);
  friendOval(g, x, y, w, h, FRIEND_RED, false);
}
static void gline(Grid* g, real x0, real y0, real x1, real y1, Col col) {
  int n = (int)std::max(fabs(x1 - x0), fabs(y1 - y0)); if (!n) n = 1;
  for (int i = 0; i <= n; i++) g->set(R(x0 + (x1 - x0) * i / n), R(y0 + (y1 - y0) * i / n), col);
}
static void gpts(Grid* g, std::initializer_list<std::pair<int, int>> pts, Col col) { for (auto& p : pts) g->set(p.first, p.second, col); }
static real segDist2(real px, real py, real x0, real y0, real x1, real y1) {
  real dx = x1 - x0, dy = y1 - y0, L2 = dx * dx + dy * dy;
  real t = L2 ? std::max((real)0, std::min((real)1, ((px - x0) * dx + (py - y0) * dy) / L2)) : 0;
  real qx = x0 + dx * t - px, qy = y0 + dy * t - py; return qx * qx + qy * qy;
}
static void star4(Canvas& ctx, real x, real y, real r, Col col, Col c2 = 0) {
  rectc(ctx, x, y - r, 1, r * 2 + 1, col); rectc(ctx, x - r, y, r * 2 + 1, 1, col);
  if (c2) rectc(ctx, x, y, 1, 1, c2);
}
static void outEllipse(Canvas& ctx, real x, real y, real rx, real ry, Col col) { ellipse(ctx, x, y, rx + 1, ry + 1, O); ellipse(ctx, x, y, rx, ry, col); }
static void roundRect(Canvas& ctx, real x, real y, real w, real h, Col c) {   // cardRoundRect
  rectc(ctx, x + 2, y, w - 4, 1, c); rectc(ctx, x + 1, y + 1, w - 2, 1, c); rectc(ctx, x, y + 2, w, h - 4, c);
  rectc(ctx, x + 1, y + h - 2, w - 2, 1, c); rectc(ctx, x + 2, y + h - 1, w - 4, 1, c);
}
static void alphaRect(Canvas& ctx, real x, real y, real w, real h, int r, int g, int b, real a) { rectp(ctx, x, y, w, h, RGBA(r, g, b, a)); }

// ================= 猫 =================
void drawCatPaw(Canvas& ctx, real x, real y, bool withFish, const char* color) {   // (x,y)＝肉球
  x = R(x); y = R(y);
  if (hasProp("catpaw")) {   // ユーザーの絵の手（die_art.cpp）：水槽の外から黒い腕がのびてくる。つかんだら金魚ごと「catgrab」
    static Col fur = propMainColor("catpaw");
    const char* k = withFish ? "catgrab" : "catpaw";
    real top = withFish ? y + 12 - 21 : y - 18;   // 手の絵の上のはし（ここまで腕をのばす）
    if (top > -2) {
      real aw = 22;
      rectc(ctx, x - aw / 2, -2, aw, top + 4, fur);
      rectc(ctx, x - aw / 2 - 1, -2, 1, top + 4, C(0x140e10)); rectc(ctx, x + aw / 2, -2, 1, top + 4, C(0x140e10));
      rectc(ctx, x - aw / 2 + 3, -2, 1, top + 4, C(0x5a5058));   // 毛のつや
    }
    drawProp(ctx, k, x, withFish ? y + 12 : y, color);
    return;
  }
  if (withFish) { Opts o; o.parse("scale=0.7 eyes=x t=0 rot=0.2 dir=1 fx=false"); if (color) o.set(F_color, color); drawFish(ctx, x + 1, y + 13, o); }
  real top = y - 43;
  if (top > 0) { rectc(ctx, x - 7, 0, 14, top + 1, FK); rectc(ctx, x - 5, 0, 10, top + 1, C(0x3a3036)); }
  drawAsset(ctx, "catpaw", x, y);
}
void drawCatShadow(Canvas& ctx, real x, real y, real t, bool angry, bool flee) {   // (x,y)=水面
  x = R(x); y = R(y);
  real bob = R(sin(t * 1.7));
  AssetOpt a; a.scale = 0.75;
  drawAsset(ctx, "cat", x, y + 10 + bob, a);
  if (angry && !flee) drawMark(ctx, x + 18, y - 30 + bob, "anger", t, 1);
}

// ================= なぞの粒 =================
static const Col RAINBOW[7] = {C(0xff5a6a), C(0xffa23a), C(0xffe24a), C(0x6ae06a), C(0x4ac8ff), C(0x8a7aff), C(0xe06aff)};
void drawMysteryPellet(Canvas& ctx, real x, real y, real t) {
  x = R(x); y = R(y);
  real a0 = ctx.globalAlpha, ph = t * 6;
  real rr = 7.5 + sin(t * 5) * 1.2;
  for (int k = 0; k < 20; k++) {
    real a = k / 20.0 * JS_PI * 2 + t * 1.5;
    ctx.globalAlpha = a0 * 0.55;
    rectc(ctx, x + R(cos(a) * rr), y + R(sin(a) * rr), 1, 1, RAINBOW[(k + (int)floor(ph)) % 7]);
  }
  ctx.globalAlpha = a0 * (0.3 + 0.12 * sin(t * 5)); ellipse(ctx, x, y, 6.5, 6.5, C(0xfff6c8));
  ctx.globalAlpha = a0 * 0.35; ellipse(ctx, x, y, 5.5, 5.5, RAINBOW[(int)floor(ph * 0.5) % 7]);
  ctx.globalAlpha = a0;
  for (int yy = -4; yy <= 4; yy++) for (int xx = -4; xx <= 4; xx++) {
    int d = xx * xx + yy * yy;
    if (d > 21) continue;
    Col col = d > 13 ? C(0x2a1a40) : RAINBOW[((xx + yy + 16 + (int)floor(ph)) / 2) % 7];
    rectc(ctx, x + xx, y + yy, 1, 1, col);
  }
  rectc(ctx, x - 2, y - 2, 2, 1, WHITE); rectc(ctx, x - 2, y - 1, 1, 1, WHITE);
  rectc(ctx, x, y, 1, 1, C(0x2a1a40)); rectc(ctx, x + 1, y - 1, 1, 1, C(0x2a1a40));
  static const int SXY[4][2] = {{7, -7}, {-8, -4}, {6, 6}, {-6, 8}};
  int sp = (int)floor(t * 4) % 4; Col sc = RAINBOW[(sp * 2) % 7];
  rectc(ctx, x + SXY[sp][0], y + SXY[sp][1] - 1, 1, 3, sc); rectc(ctx, x + SXY[sp][0] - 1, y + SXY[sp][1], 3, 1, sc); rectc(ctx, x + SXY[sp][0], y + SXY[sp][1], 1, 1, WHITE);
}

// ================= イベントの合図（赤枠の吹き出し＋！＋ボタンのアイコン） =================
static const Col ALERT_R = C(0xe8363a), ALERT_RL = C(0xff8a7a), ALERT_Y = C(0xffe44a);
static Grid* BANG() {
  static Grid* g = nullptr;
  if (!g) g = artL({".oooo.", "oRRRRo", "oRrRRo", "oRRRRo", "oRRRRo", ".oRRo.", ".oRRo.", ".oRRo.", "..oo..", ".oooo.", "oRRRRo", "oRRRRo", ".oooo."},
                   Legend()('o', C(0x7a1014))('R', ALERT_R)('r', ALERT_RL));
  return g;
}
void drawAlert(Canvas& ctx, real x, real y, real t, const char* icon, uint32_t col) {
  x = R(x); y = R(y);
  bool on = ((int)floor(t * 4) & 1) == 0;
  y += R(-fabs(sin(t * JS_PI * 2)) * 3);
  real w = 30, h = 34, x0 = x - 15, y0 = y - 17;
  Col fr = col ? (on ? C(col) : C((col >> 1 & 0x7f7f7f) + (col >> 2 & 0x3f3f3f))) : on ? ALERT_R : C(0xb81e24), inner = on ? CREAM : C(0xfff0d0);
  alphaRect(ctx, x0 + 2, y0 + 3, w, h, 29, 77, 74, 0.35);
  rectc(ctx, x0 + 2, y0, w - 4, h, fr); rectc(ctx, x0, y0 + 2, w, h - 4, fr); rectc(ctx, x0 + 1, y0 + 1, w - 2, h - 2, fr);
  rectc(ctx, x0 + 3, y0 + 2, w - 6, h - 4, inner); rectc(ctx, x0 + 2, y0 + 3, w - 4, h - 6, inner);
  for (int k = 0; k < 5; k++) rectc(ctx, x - 3 + k, y0 + h + k, 7 - 2 * k > 0 ? 7 - 2 * k : 1, 1, fr);
  rectc(ctx, x - 2, y0 + h - 2, 5, 1, inner); rectc(ctx, x - 1, y0 + h - 1, 3, 1, inner);
  rectc(ctx, x0 + 3, y0 + 2, w - 6, 1, WHITE);
  blit(ctx, BANG(), x, y0 + 9);
  rectc(ctx, x0 + 5, y0 + 17, w - 10, 1, on ? ALERT_RL : C(0xe8c0b0));
  if (icon) drawIcon(ctx, x, y0 + 25, icon);
  if (on) {
    rectc(ctx, x0 - 3, y0 + 4, 2, 1, ALERT_Y); rectc(ctx, x0 - 4, y0 + 8, 2, 1, ALERT_Y); rectc(ctx, x0 - 3, y0 + 12, 2, 1, ALERT_Y);
    rectc(ctx, x0 + w + 1, y0 + 4, 2, 1, ALERT_Y); rectc(ctx, x0 + w + 2, y0 + 8, 2, 1, ALERT_Y); rectc(ctx, x0 + w + 1, y0 + 12, 2, 1, ALERT_Y);
  }
}

// ================= UFO と光の柱 =================
static Grid* buildUFO(int fr) {
  static Grid* cache[6] = {};
  if (cache[fr]) return cache[fr];
  Grid* g = new Grid(56, 32, 28, 20);
  const Col HL = C(0xf1e9ff), HB = C(0xbbb0cb), HD = C(0x82748f), HDD = C(0x62546d);
  friendOval(g, 0, -6, 11.4, 7.3, C(0x41d9ba));
  gpts(g, {{-7, -10}, {-5, -12}, {-2, -12}}, C(0xdcfff2));
  gpts(g, {{0, -12}, {0, -17}}, O);
  friendOval(g, 0, -17, 1.8, 1.8, C(0xffdd32));
  { real b[4] = {-24, -6, 24, 6};
    g->stamp([&](int x, int y) -> Col {
      real dx = (x + 0.5) / 22, dy = (y + 0.5) / 4.6; if (dx * dx + dy * dy > 1) return 0;
      real py = y + 0.5;
      if (py < -2) return (x < -6 && x > -16) ? HL : HB;
      if (py > 2.2) return HDD;
      if (py > 0.8) return HD;
      return HB;
    }, O, b); }
  gpts(g, {{-12, -3}, {-11, -3}, {-10, -3}, {-9, -3}}, WHITE);
  static const int LX[7] = {-18, -12, -6, 0, 6, 12, 18};
  const Col c0 = C(0xfff04f), c1 = C(0xf5ba26);
  for (int i = 0; i < 7; i++) {
    int lx = LX[i]; bool on = ((i + fr) % 3) == 0;
    g->set(lx - 1, 0, on ? c0 : c1); g->set(lx, 0, on ? c0 : c1); g->set(lx - 1, 1, on ? c0 : c1); g->set(lx, 1, on ? WHITE : c1);
  }
  popEye(g, -4, -6, 3.5, 1); popEye(g, 4, -6, 3.5, 1);
  { real b[4] = {-7, 3, 7, 7};
    g->stamp([&](int x, int y) -> Col { real dx = (x + 0.5) / 6, dy = (y + 0.5 - 5) / 1.6; return dx * dx + dy * dy <= 1 ? (fr & 1 ? C(0xeaffb0) : C(0xd0ff8a)) : 0; }, O, b); }
  g->K = O; g->keep[0] = C(0x111111); g->nkeep = 1;
  return cache[fr] = g;
}
void drawUFO(Canvas& ctx, real x, real y, real t, bool withFish, const char* color) {
  if (drawProp(ctx, withFish && hasProp("ufofish") ? "ufofish" : "ufo", x, y + 4 + R(sin(t * 3)), color)) return;   // ユーザーの絵の UFO
  int fr = (((int)floor(t * 8) % 6) + 6) % 6;
  blit(ctx, buildUFO(fr), x, y + R(sin(t * 3)));
}
void drawBeam(Canvas& ctx, real x, real y, real len, real t) {
  x = R(x); y = R(y); len = std::max((real)1, R(len)); real w = 50;   // 2026-12-21: 光線を太く（前は 26）
  real fl = 0.04 * sin(t * 9);
  for (int yy = 0; yy < len; yy++) {
    real k = yy / len, hw = R((w * 0.5 + w * 0.5 * k) / 2);
    alphaRect(ctx, x - hw, y + yy, hw * 2 + 1, 1, 13, 200, 152, 0.6 + fl);
    alphaRect(ctx, x - R(hw * 0.4), y + yy, R(hw * 0.8) + 1, 1, 207, 255, 221, 0.63);
    alphaRect(ctx, x - hw, y + yy, 1, 1, 41, 225, 170, 0.75); alphaRect(ctx, x + hw, y + yy, 1, 1, 41, 225, 170, 0.75);
  }
  for (int i = 0; i < 3; i++) {
    real ph = fmod(t * 0.7 + i / 3.0, 1.0), ry = R(len * (1 - ph)), hw2 = R((w * 0.5 + w * 0.5 * (ry / len)) / 2);
    for (real xx = -hw2; xx <= hw2; xx += 2) alphaRect(ctx, x + xx, y + ry, 1, 1, 231, 255, 232, 0.55 * (1 - ph * 0.6));
  }
  for (int j = 0; j < 10; j++) { real pp = fmod(t * 0.5 + j / 10.0, 1.0), kx = (hash(j, 3) - 0.5) * w * 0.7; rectc(ctx, x + R(kx * (0.5 + pp * 0.5)), y + R(len * (1 - pp)), 1, 1, (j & 1) ? WHITE : C(0xf0ffb0)); }
}

// ================= 板前の手 =================
static const Col SKIN = C(0xf8d2aa), SKIN_D = C(0xe2aa80), SKIN_L = C(0xffe6cc);
static Grid* buildChefHand(bool knife) {
  static Grid* cache[2] = {};
  if (cache[knife]) return cache[knife];
  Grid* g = new Grid(64, 26, 46, 12);
  if (knife) {
    const Col BL = C(0xe4eaf0), BLL = WHITE, BLE = C(0xa8b4c0);
    { real b[4] = {-42, -5, 12, 5};
      g->stamp([&](int x, int y) -> Col {
        real px = x + 0.5, py = y + 0.5;
        if (px <= -7 && px >= -40) {
          real tip = px < -34 ? (px + 40) / 6 : 1;
          if (py >= -2 + (1 - tip) * 3 && py <= 2.6) return py > 1.6 ? BLE : py < -0.8 ? BLL : BL;
        }
        if (px > -7 && px <= -5 && py >= -2.5 && py <= 2.5) return C(0x4a3a30);
        if (px > -5 && px <= 10 && py >= -2 && py <= 2) return py < -0.8 ? C(0xe0b070) : py > 1 ? C(0x8a5a2a) : C(0xc89050);
        return 0;
      }, O, b); }
    { real b[4] = {-6, -8, 9, 6};
      g->stamp([&](int x, int y) -> Col {
        real dx = (x + 0.5 - 1.5) / 5.8, dy = (y + 0.5 + 0.5) / 5.2;
        if (dx * dx + dy * dy > 1) return 0;
        return (y + 0.5 > 2.5) ? SKIN_D : (dx < -0.3 && dy < -0.3 ? SKIN_L : SKIN);
      }, O, b); }
    for (int fx : {-2, 1, 4}) { g->set(fx, 1, SKIN_D); g->set(fx, 2, O); }
    g->set(-3, -2, O); g->set(-3, -1, O); g->set(-3, 0, SKIN_D);
  } else {
    real b[4] = {-7, -8, 9, 9};
    g->stamp([&](int x, int y) -> Col {
      real px = x + 0.5, py = y + 0.5, dx = px / 5.4, dy = (py + 2) / 4.4;
      if (dx * dx + dy * dy <= 1) return dy > 0.5 ? SKIN_D : SKIN;
      static const real fs2[4][2] = {{-3.6, 6}, {-1.2, 7.2}, {1.2, 7}, {3.6, 5.8}};
      for (int i = 0; i < 4; i++) if (segDist2(px, py, fs2[i][0], 0, fs2[i][0], fs2[i][1]) <= 0.9) return py > fs2[i][1] - 1 ? SKIN_L : SKIN;
      if (segDist2(px, py, 4.5, -2, 7.5, 2.5) <= 1.1) return SKIN;
      return 0;
    }, O, b);
  }
  g->K = O; g->nkeep = 0;
  return cache[knife] = g;
}
[[maybe_unused]] static Grid* chefFace() {   // 2026-12-21: 今は使わない（板前は手だけ）。顔をもどすときのために残す
  static Grid* g = nullptr;
  if (g) return g;
  g = new Grid(28, 24, 14, 12);
  friendOval(g, 0, 0, 9.4, 8.2, C(0xffc28c));
  real b[4] = {-12, -11, 12, 0};
  g->stamp([](int x, int y) -> Col {
    if (y >= -1 || y < -10 || fabs(x + 0.5) > (y < -7 ? 8 : 10)) return 0;
    return y >= -5 ? C(0xe6e0ee) : C(0xfffaf2);
  }, O, b);
  popEye(g, -4, 0, 3.4, 1); popEye(g, 4, 0, 3.4, 1);
  friendMouth(g, 0, 5, 3.1, 1.4);
  return g;
}
void drawChefHand(Canvas& ctx, real x, real y, real t, bool knife) {
  x = R(x); y = R(y + sin(t * 4) * 1);
  int dir = -1;
  real len = std::max((real)10, y + 4), sw = 14, top = y - R(len), bot = y - 5;
  real x0 = x - ((int)sw >> 1) + (knife ? -dir : 0);
  rectc(ctx, x0 - 1, top, sw + 2, bot - top + 1, O);
  rectc(ctx, x0, top, sw, bot - top, WHITE);
  rectc(ctx, x0 + sw - 3, top, 3, bot - top, C(0xdfe6ee));
  for (real fy = bot - 4; fy > top; fy -= 7) rectc(ctx, x0 + 1, fy, R(sw * 0.4), 1, C(0xe6ecf2));
  rectc(ctx, x0, bot - 2, sw, 2, C(0xcfd8e2));
  BlitOpt bo; bo.mirror = dir > 0;
  // 2026-12-21: 板前は手だけ（顔は出さない）
  blit(ctx, buildChefHand(knife), x, y, bo);
  if (knife) {
    real gp = fmod(fmod(t * 0.8, 1.0) + 1, 1.0), gx = x + dir * R(8 + gp * 28);
    if (gp < 0.8) { rectc(ctx, gx, y - 1, 1, 1, WHITE); rectc(ctx, gx - dir, y - 1, 1, 1, WHITE); }
  }
}

// ================= おばけ =================
static Grid* hitoGrid(int fr) {
  static Grid* g[2] = {};
  if (!g[fr]) {
    Legend L; L('o', C(0x3a7ad8))('B', C(0x6ac8ff))('L', C(0xbfefff))('W', WHITE);
    g[fr] = fr ? artL({"...o.", "..oBo", ".oBLo", "oLWLo", "oLWLo", ".oLo.", "..o.."}, L)
               : artL({"..o..", ".oBo.", "oBLBo", "oLWLo", "oLWLo", ".oLo.", "..o.."}, L);
  }
  return g[fr];
}
static void drawHitodamaAt(Canvas& ctx, real x, real y, real t, real s) {
  real a0 = ctx.globalAlpha; int fr = (int)floor(t * 6) & 1;
  ctx.globalAlpha = a0 * 0.3; ellipse(ctx, R(x), R(y + 1), 4 * s, 4 * s, C(0x9adcff));
  ctx.globalAlpha = a0 * 0.9; BlitOpt bo; bo.scale = s; blit(ctx, hitoGrid(fr), x, y, bo);
  ctx.globalAlpha = a0;
}
void drawGhost(Canvas& ctx, real x, real y, real t, bool angry, int dir) {
  real px = x + R(sin(t * 1.3) * 2), py = y + R(sin(t * 2.4) * 2);
  real a0 = ctx.globalAlpha;
  ctx.globalAlpha = a0 * (0.72 + 0.12 * sin(t * 4));
  AssetOpt a; a.dir = dir < 0 ? -1 : 1; a.scale = 0.75;
  a.tint = angry ? 0xff6a6a : 0xf4f8ff; a.tintA = angry ? 0.3 : 0.45;
  a.wave = true; a.waveT = t; a.waveAmp = 2.5; a.waveLen = 0.22; a.waveSpeed = 5;
  drawAsset(ctx, "possessed_ghost", px, py + 4, a);
  ctx.globalAlpha = a0;
  if (angry) drawMark(ctx, R(px + 13), R(py - 18), "anger", t, 1);
  drawHitodamaAt(ctx, px + R(cos(t * 1.6) * 20), py + R(sin(t * 1.6) * 5 - 10), t, 1);
}

// ================= お客さん =================
void drawSnail(Canvas& ctx, real x, real y, real t, real rot, bool hide) {
  int fr = (int)floor(t * 4) & 3;
  AssetOpt a; a.frame = hide ? 6 : fr; a.rot = rot; a.scale = 1;
  drawAsset(ctx, "tanishi_sheet", x, y + 7, a);
  if (hide && ((int)floor(t * 3) & 1)) drawDrop(ctx, R(x) + 9, R(y) - 12);
}

// カニ（2026-12-21 作り直し）：目は金魚と同じギョロ目、甲羅・はさみ・足はリアル寄り。
// 甲羅は横長で左右に小さなトゲ、みぞとつぶつぶ。はさみは太い手のひら＋先の黒い 2 本の指。足は関節のある 4 対
static Grid* buildCrab(int fr, bool pinch, bool angry) {
  static Grid* cache[8] = {};
  int key = fr | (pinch ? 2 : 0) | (angry ? 4 : 0);
  if (cache[key]) return cache[key];
  Grid* g = new Grid(70, 46, 35, 37);
  const Col MID = C(0xe24a30), LIGHT = C(0xff8058), DARK = C(0xa82c1c), LEG = C(0xe0563a), LEGD = C(0xb8361f), TIP = C(0x4a1a12), BELLY = C(0xf6c49a);
  // 足（奥から）
  for (int side = -1; side <= 1; side += 2)
    for (int i = 3; i >= 0; i--) {
      real lift = ((i + fr) & 1) ? 1 : 0;
      real rx = side * (8 + i * 1.6), ry = -4.5 + i * 0.4, kx = side * (13.5 + i * 4.2), ky = -10.5 + i * 1.6 - lift, tx = side * (16 + i * 5.0), ty = 3 - lift;
      real b[4] = {std::min(rx, tx) - 3, ky - 3, std::max(rx, tx) + 3, ty + 2};
      g->stamp([&](int x, int y) -> Col {
        if (pSeg(x, y, rx, ry, kx, ky, 1.15)) return y + 0.5 > ry + (kx - x) * 0 + 0.9 ? LEGD : LEG;
        if (pSeg(x, y, kx, ky, tx, ty, 0.95)) return y + 0.5 > ty - 1.8 ? TIP : (x + 0.5 - kx) * side > 1.2 ? LEGD : LEG;
        return 0;
      }, PK, b);
    }
  // うで＋はさみ
  for (int side = -1; side <= 1; side += 2) {
    real up = angry ? -2 : pinch ? -1 : -((fr + (side > 0)) & 1);
    real sx = side * 12, sy = -8, ex = side * 18, ey = -11 + up * 0.5, wx = side * 21, wy = -15 + up;
    { real b[4] = {std::min(sx, wx) - 4, wy - 4, std::max(sx, wx) + 4, sy + 4};
      g->stamp([&](int x, int y) -> Col {
        if (pSeg(x, y, sx, sy, ex, ey, 2.0) || pSeg(x, y, ex, ey, wx, wy, 1.8)) return (y + 0.5 - (sy + ey) / 2) * side > 0.8 * side && y + 0.5 > ey ? DARK : MID;
        return 0;
      }, PK, b); }
    // はさみ：本物のカニのように、ふくらんだ大きな手のひら（掌節）が斜め上を向き、その先に
    // 下の指（動かない指）と上の指（動く指）。2 本とも内側へ曲がり、内側にぎざぎざの歯、先は黒い
    { const real cxw = side * 22, cyw = wy - 2.5;
      const real ax = side * 0.5, ay = -0.866, nx = -side * 0.866, ny = -0.5;   // a＝はさみの向き、n＝体の側
      auto toUV = [&](int x, int y, real& u, real& v) { real dx = x + 0.5 - cxw, dy = y + 0.5 - cyw; u = dx * ax + dy * ay; v = dx * nx + dy * ny; };
      // 指を折れ線で：u,v の点の列と、根元・先の太さ
      auto finger = [&](real u, real v, const real (*P)[2], int n, real r0, real r1, real& t) -> bool {
        real L = 0, tot = 0;
        for (int i = 0; i + 1 < n; i++) tot += hypot(P[i + 1][0] - P[i][0], P[i + 1][1] - P[i][1]);
        for (int i = 0; i + 1 < n; i++) {
          real sx0 = P[i][0], sy0 = P[i][1], sx1 = P[i + 1][0], sy1 = P[i + 1][1], dx = sx1 - sx0, dy = sy1 - sy0, l2 = dx * dx + dy * dy, seg = sqrt(l2);
          real k = std::max((real)0, std::min((real)1, ((u - sx0) * dx + (v - sy0) * dy) / l2));
          real qx = sx0 + dx * k - u, qy = sy0 + dy * k - v, tt = (L + seg * k) / tot, r = r0 + (r1 - r0) * tt;
          if (qx * qx + qy * qy <= r * r) { t = tt; return true; }
          L += seg;
        }
        return false;
      };
      static const real FIX[4][2] = {{3.8, -2.4}, {8.0, -2.3}, {11.2, -1.0}, {13.2, 1.0}};          // 下の指（手のひらの続き）
      static const real MOVC[4][2] = {{3.4, 2.8}, {7.2, 3.1}, {10.6, 2.3}, {12.8, 1.3}};            // 上の指：とじた
      static const real MOVO[4][2] = {{3.4, 2.8}, {6.2, 5.2}, {8.8, 7.0}, {11.2, 6.8}};            // 上の指：ひらいた
      const real (*MOV)[2] = pinch ? MOVC : MOVO;
      Box bb = pBox(cxw + side * 4, cyw - 8, 12, 12);
      g->stamp([&](int x, int y) -> Col {
        real u, v, t; toUV(x, y, u, v);
        if ((u + 0.4) * (u + 0.4) / 33.6 + v * v / 21.2 <= 1) {   // 手のひら（ふくらんだ楕円）
          if (v < -3.0) return DARK;                                   // 外側の下のかげ
          if (v > 1.6 && u < 2.5) return LIGHT;                        // 上のつや
          if (((int)floor(u * 1.3 + 9) + (int)floor(v + 9)) % 5 == 0 && v > -1.5) return LIGHT;   // つぶつぶ
          return MID;
        }
        if (finger(u, v, FIX, 4, 2.7, 0.7, t)) {
          if (t > 0.72) return TIP;
          if (t > 0.15 && v > (FIX[1][1] + 1.0) && ((int)floor(u * 1.6) & 1)) return BELLY;   // 内側の歯
          return v < -2.8 ? DARK : MID;
        }
        if (finger(u, v, MOV, 4, 2.2, 0.6, t)) {
          if (t > 0.7) return TIP;
          real mid = MOV[1][1] - 0.9;
          if (t > 0.15 && v < mid && ((int)floor(u * 1.6) & 1)) return BELLY;                   // 内側の歯
          return LIGHT;
        }
        return 0;
      }, PK, bb.b); }
  }
  // 甲羅（左右のトゲごと）
  { real b[4] = {-19, -18, 19, 1};
    g->stamp([&](int x, int y) -> Col {
      real px = x + 0.5, py = y + 0.5, u = px / 15, uu = u * u;
      real top = -15 + 3.5 * uu, bot = -2 - 2.5 * uu;
      bool in = fabs(u) <= 1 && py >= top && py <= bot && !(fabs(u) > 0.88 && (py < top + 1.2 || py > bot - 1.2));
      bool spine = false;
      for (int sd = -1; sd <= 1; sd += 2)
        for (int k = 0; k < 2; k++) spine = spine || pSeg(x, y, sd * (12.5 + k * 1.6), -12.2 + k * 2.4, sd * (16.2 + k * 0.9), -13.2 + k * 2.2, 0.7);
      if (!in) return spine ? MID : 0;
      if (py > bot - 1.3 && fabs(u) < 0.72) return BELLY;                      // 下のふち（腹側が見える）
      if (py > bot - 3.0) return DARK;
      if (fabs(fabs(px) - 4) < 0.55 && py > -12.5 && py < -7.5) return DARK;    // まん中のみぞ（H の形）
      if (fabs(px) < 4 && fabs(py + 9.5) < 0.5) return DARK;
      if (py < top + 2.2 && fabs(u) < 0.78) return LIGHT;
      return MID;
    }, PK, b); }
  gpts(g, {{-10, -10}, {-8, -12}, {9, -11}, {11, -9}, {-1, -13}, {1, -12}, {-12, -7}, {12, -7}}, LIGHT);   // つぶつぶ
  // 目の柄＋ギョロ目
  for (int side = -1; side <= 1; side += 2) {
    real b[4] = {side * 4.0 - 4, -22, side * 4.0 + 4, -12};
    g->stamp([&](int x, int y) -> Col { return pSeg(x, y, side * 3.5, -13, side * 5, -18.5, 1.0) ? MID : 0; }, PK, b);
  }
  popEye(g, -5.5, -21, 3.4, 0);
  popEye(g, 5.5, -21, 3.4, 0);
  if (angry) { gline(g, -9, -26, -3, -23, PK); gline(g, -9, -25, -3, -22, PK); gline(g, 9, -26, 3, -23, PK); gline(g, 9, -25, 3, -22, PK); }
  // 口：本物のカニのように、甲羅の前の下に四角い口。外側に顎脚（あごあし）の板が2枚、
  // 上のすき間から口の中（暗い）が見える。怒るとひらく
  { const Col MOUTH = C(0x5a1612), PLATE = C(0xf0b888), PLATED = C(0xc88a5e);
    int open = angry ? 3 : 2;
    for (int y = -9; y <= -2; y++) for (int x = -4; x <= 4; x++) {
      bool edge = x == -4 || x == 4 || y == -9 || y == -2;
      if (edge) { if (!((x == -4 || x == 4) && (y == -9 || y == -2))) g->set(x, y, PK); continue; }
      if (y < -8 + open) g->set(x, y, MOUTH);                         // 口の中
      else if (x == 0) g->set(x, y, PK);                              // 2枚の板の合わせ目
      else g->set(x, y, (y == -3 || abs(x) == 3) ? PLATED : PLATE);   // 板（下と外は少し濃い）
    }
    g->set(-2, -8 + open, PLATED); g->set(2, -8 + open, PLATED);       // 板の上のふちの毛
    if (!angry) { g->set(-1, -7, PLATE); g->set(1, -7, PLATE); }     // 小さなあご（大あご）の先
  }
  return cache[key] = g;
}
void drawCrab(Canvas& ctx, real x, real y, real t, bool pinch, bool angry) {
  int fr = (int)floor(t * 8) & 1;
  static const char* CR[3] = {"crab0", "crab1", "crab2"};   // ユーザーの絵のカニ（正面。0,1＝ふだん 2＝はさみを上げる）
  if (hasProp("crab0")) drawProp(ctx, CR[pinch ? 2 : fr], x, y);
  else blit(ctx, buildCrab(fr, pinch, angry), x, y);
  if (angry && ((int)floor(t * 4) & 1)) drawMark(ctx, R(x) + 16, R(y) - 24, "anger", 0, 1);
}

static Grid* buildShrimp(int fr, bool jump) {
  static Grid* cache[8] = {};
  int key = fr | (jump ? 4 : 0);
  if (cache[key]) return cache[key];
  Grid* g = new Grid(48, 34, 24, 17);
  const Col orange = C(0xff7231), dark = C(0xdf4821);
  static const int PJ[7][2] = {{8, -4}, {4, -5}, {0, -4}, {-4, -1}, {-5, 3}, {-3, 7}, {1, 9}};
  int P[7][2] = {{10, -2}, {6, -3}, {2, -3}, {-2, -2}, {-6, -1}, {-9, 1}, {-12, 2 + (fr & 1)}};
  if (jump) memcpy(P, PJ, sizeof P);
  for (int i = 1; i < 5; i++) {
    int step = ((i + fr) & 1) ? 1 : -1;
    gline(g, P[i][0], P[i][1] + 2, P[i][0] + 2, P[i][1] + 4, PK);
    gline(g, P[i][0] + 2, P[i][1] + 4, P[i][0] + 2 + step, P[i][1] + 6, PK);
  }
  real tx = P[6][0], ty = P[6][1]; int fan = jump ? 1 : -1;
  { Box b = pBox(tx, ty, 6, 5);
    g->stamp([&](int x, int y) -> Col { return pSeg(x, y, tx, ty, tx + fan * 4, ty - 2, 1.7) || pSeg(x, y, tx, ty, tx + fan * 3, ty + 3, 1.7) ? orange : 0; }, PK, b.b); }
  gline(g, tx, ty, tx + fan * 4, ty, PK);
  { real b[4] = {-18, -12, 17, 13};
    g->stamp([&](int x, int y) -> Col {
      for (int j = 0; j < 7; j++) {
        real r = 4.8 - j * 0.43;
        if (pE(x, y, P[j][0], P[j][1], r, r * 0.9)) return j & 1 ? FRIEND_CREAM : y > P[j][1] + 1 ? dark : orange;
      }
      return 0;
    }, PK, b); }
  real hx = P[0][0], hy = P[0][1]; int flick = fr & 1;
  gline(g, hx + 3, hy - 1, hx + 5, hy - 7, PK);
  gline(g, hx + 5, hy - 7, hx + 9, hy - 10 + flick, PK);
  gline(g, hx + 9, hy - 10 + flick, hx + 13, hy - 10 + flick, PK);
  gline(g, hx + 3, hy, hx + 8, hy - 5, PK);
  gline(g, hx + 8, hy - 5, hx + 12, hy - 6 - flick, PK);
  popEye(g, hx - 2, hy - 4, 3.0, 1);
  popEye(g, hx + 4, hy - 3, 3.2, 1);
  friendMouth(g, hx + 3, hy + 2, 2.1, 1);
  return cache[key] = g;
}
void drawShrimp(Canvas& ctx, real x, real y, real t, int dir, bool jump) {
  int fr = (int)floor(t * 8) & 3;
  BlitOpt bo; bo.mirror = dir < 0; bo.scale = 1.5;   // 2026-12-21: エビをひとまわり大きく
  blit(ctx, buildShrimp(jump ? 0 : fr, jump), x, y, bo);
  // 目：1.5 倍の絵では黒目がつぶれるので、上から描き直す（白い丸＋縁＋前を見る黒目）
  int d = dir < 0 ? -1 : 1, hx = jump ? 8 : 10, hy = jump ? -4 : -2; bool wink = fmod(t, 3.7) < 0.14;
  for (int i = 0; i < 2; i++) {
    int ex = (int)R(x + d * (hx + (i ? 4.4 : -2.2)) * 1.5), ey = (int)R(y + (hy + (i ? -3.2 : -4.4)) * 1.5);
    ellipse(ctx, ex, ey, 5, 5, PK); ellipse(ctx, ex, ey, 4, 4, wink ? C(0xff7231) : WHITE);
    if (wink) rectc(ctx, ex - 3, ey, 7, 1, PK); else rectc(ctx, d > 0 ? ex + 1 : ex - 2, ey - 1, 2, 3, PK);
  }
}

void drawTurtle(Canvas& ctx, real x, real y, real t, int dir) {
  static const char* TU[4] = {"turtle0", "turtle1", "turtle2", "turtle3"};   // ユーザーの絵のカメ（左向き）
  if (hasProp("turtle0")) { drawProp(ctx, TU[(int)floor(t * 5) & 3], x, y, nullptr, dir > 0); return; }
  AssetOpt a; a.dir = dir < 0 ? -1 : 1; a.scale = 1; a.frame = (int)floor(t * 5) & 3; a.sy = 1;
  drawAsset(ctx, "turtle", x, y, a);
}
void drawTurtleLook(Canvas& ctx, real x, real y, int dir, bool blink) {   // カメが正面を向いて、じっと見る
  int d = dir < 0 ? -1 : 1;
  if (hasProp("turtle0")) { drawProp(ctx, "turtle0", x, y, nullptr, d > 0); return; }   // ユーザーの絵のカメは、もともとこっちを見ている
  AssetOpt a; a.dir = d; a.scale = 1; a.frame = 0;
  drawAsset(ctx, "turtle", x, y, a);
  real hx = R(x + d * 14), hy = R(y - 10), k = 1.15;
  auto E = [&](real dx, real dy, real rx, real ry, Col c) { ellipse(ctx, hx + R(dx * k), hy + R(dy * k), std::max((real)1, R(rx * k)), std::max((real)1, R(ry * k)), c); };
  auto Q = [&](real dx, real dy, real w, real h, Col c) { rectc(ctx, hx + R(dx * k), hy + R(dy * k), std::max((real)1, R(w * k)), std::max((real)1, R(h * k)), c); };
  const Col K = C(0x2a1408);
  E(0, 0, 10, 8, K); E(0, 0, 9, 7, C(0xcce43c)); E(0, 3, 8, 4, C(0xb4d030)); E(-2, -4, 4, 2, C(0xe4f48c));
  Q(-10, 1, 2, 3, C(0xfc4830)); Q(8, 1, 2, 3, C(0xfc4830));
  if (blink) { Q(-6, -1, 5, 1, K); Q(2, -1, 5, 1, K); }
  else {
    E(-4, -1, 3.5, 3.5, K); E(4, -1, 3.5, 3.5, K); E(-4, -1, 2.5, 2.5, WHITE); E(4, -1, 2.5, 2.5, WHITE);
    Q(-5, -1, 2, 2, K); Q(4, -1, 2, 2, K);
    Q(-6, -3, 5, 1, K); Q(2, -3, 5, 1, K);
  }
  Q(-2, 4, 4, 1, K);
}

// ドジョウ：細長い体・まだらの模様・口のまわりのひげ（本物に寄せる）。目は魚と同じギョロ目
// dig（0〜1）で体を砂にしずめる。頭は砂の上に出したまま（もぐっていても見える）
static Grid* buildLoach(int fr, real dig, bool happy) {
  static Grid* cache[8] = {};   // もぐっていない形（4コマ × よろこび）
  static Grid* last = nullptr; static int lastKey = -1;
  int key = fr * 100 + (int)R(dig * 6) * 2 + (happy ? 1 : 0);
  bool still = dig <= 0;
  if (still && cache[(fr & 3) * 2 + happy]) return cache[(fr & 3) * 2 + happy];
  if (!still && last && key == lastKey) return last;
  const Col BACK = C(0x7c6236), SIDE = C(0xb8925a), BELLY = C(0xf0dcaa), SPOT = C(0x4e3a1e), FIN = C(0xc8a468), FIND = C(0x8a6a3c), WHISK = C(0x6a4a28);
  Grid* g = new Grid(64, 34, 32, 18);
  const int HEAD = 22, LEN = 44;   // 頭の先 x=22、尾のつけね x=-22
  real phase = fr * JS_PI / 2, amp = 1 - dig * 0.75;
  auto spineY = [&](real u) { return sin(phase - u * 5) * (0.3 + u * 1.9) * amp + dig * 7 * std::min((real)1, u / 0.3); };
  auto rad = [](real u) { return u < 0.16 ? 2.4 + u / 0.16 * 2.0 : u < 0.6 ? 4.4 : 4.4 - (u - 0.6) / 0.4 * 2.3; };
  auto uOf = [&](int x) { return std::max((real)0, std::min((real)1, (HEAD - (x + 0.5)) / LEN)); };
  // 尾びれ（丸いうちわ形・点の帯）と背びれ・胸びれ（体より奥）
  { real ty = spineY(1), tx = -HEAD - 2.5;
    Box b = pBox(tx, ty, 5, 6);
    g->stamp([&](int x, int y) -> Col {
      if (!pE(x, y, tx, ty, 3.6, 5.2)) return 0;
      return ((x + 40) % 2 == 0 && (y + 40) % 3 == 0) ? FIND : FIN;
    }, PK, b.b); }
  { real du = 0.6, dx = HEAD - du * LEN, dy = spineY(du) - rad(du);
    Box b = pBox(dx, dy, 4, 3);
    g->stamp([&](int x, int y) -> Col { return pE(x, y, dx, dy, 3.4, 2.4) && y + 0.5 < dy + 1 ? FIN : 0; }, PK, b.b); }
  // 体
  { real b[4] = {-HEAD - 1, -10, (real)HEAD + 1, 16};
    g->stamp([&](int x, int y) -> Col {
      real u = uOf(x), r = rad(u), dy = y + 0.5 - spineY(u);
      if (x + 0.5 > HEAD || x + 0.5 < -HEAD) return 0;
      if (u < 0.1) { real tip = (HEAD - (x + 0.5)) / (0.1 * LEN); if (fabs(dy) > r * (0.55 + 0.45 * tip)) return 0; }   // 鼻先は丸く細く
      else if (fabs(dy) > r) return 0;
      real k = dy / r; int i = HEAD - x;
      if (k > 0.38) return BELLY;
      bool spot = ((i * 7 + (int)floor(dy + 8) * 5) % 9) == 0 || (k < -0.3 && (i * 3 + (int)floor(dy + 8)) % 7 == 0);
      if (fabs(k) < 0.14 && i % 3 == 0 && u > 0.2) spot = true;   // 体の横の点線
      if (spot && u > 0.12) return SPOT;
      return k < -0.32 ? BACK : SIDE;
    }, PK, b); }
  // 胸びれ（体の手前・頭のうしろの下）
  { real pu = 0.2, px = HEAD - pu * LEN, py = spineY(pu) + 2.2;
    Box b = pBox(px - 1, py, 3, 2);
    g->stamp([&](int x, int y) -> Col { return pE(x, y, px - 1.5, py, 2.6, 1.5) ? FIN : 0; }, PK, b.b); }
  // 口（鼻先の下にある小さな口）とひげ 3 対
  real hy = spineY(0);
  gline(g, HEAD - 3, hy + 1.5, HEAD - 1, hy + 1.5, PK);
  g->set(HEAD - 2, hy + 2.5, C(0xd88a6a));
  gline(g, HEAD - 1, hy + 0.5, HEAD + 3, hy - 0.5 + (fr & 1), WHISK);      // 上のひげ（前へ）
  gline(g, HEAD - 1, hy + 2, HEAD + 2, hy + 4 + (fr & 1), WHISK);          // 下のひげ
  gline(g, HEAD - 3, hy + 2.5, HEAD - 2, hy + 5, WHISK);                   // あごのひげ
  // 目（魚と同じギョロ目）
  popEye(g, HEAD - 11, hy - 3.5, 2.7, 1);
  popEye(g, HEAD - 5, hy - 3, 3.0, 1);
  if (happy) { g->set(HEAD - 9, hy + 1.5, C(0xff906c)); g->set(HEAD - 8, hy + 1.5, C(0xff906c)); }
  // もぐっている間：体の上に砂がかぶさる（頭の前は出たまま）
  if (dig > 0) {
    real b[4] = {-HEAD - 8, -6, (real)HEAD - 9, 15};
    g->stamp([&](int x, int y) -> Col {
      real e = x < -HEAD - 3 ? (x + HEAD + 8) / 5.0 : x > HEAD - 13 ? (HEAD - 9 - x) / 4.0 : 1;
      if (e <= 0) return 0;
      int top = (int)R(7 - dig * 3.6 * std::min((real)1, e) + ((x & 3) == 1 ? 0.6 : 0));
      if (y < top || y > 15) return 0;
      real gr = hash(x + 400, y + 400);
      return y == top ? C(0x8a5228) : gr > 0.9 ? SAND_D : gr < 0.08 ? C(0xffd8a0) : SAND;
    }, OL_NONE, b);
  }
  if (still) return cache[(fr & 3) * 2 + happy] = g;
  delete last; last = g; lastKey = key;
  return g;
}
const char* loachKey(real t, real open, bool belly) { return open > 0.6 ? "loachm1" : open > 0.05 ? "loachm0" : belly ? "loachb" : "loach0"; }
bool drawMouthFront(Canvas& ctx, const char* key, real x, real y, int dir) {
  std::string k = std::string(key) + "f";
  return hasProp(k.c_str()) && drawProp(ctx, k.c_str(), x, y, nullptr, dir > 0);
}
void drawLoach(Canvas& ctx, real x, real y, real t, int dir, real dig, bool happy, real open, bool belly) {
  int fr = (int)floor(t * 6) & 3;
  dig = R(std::max((real)0, std::min((real)1, dig)) * 6) / 6;
  static const char* LO[4] = {"loach0", "loach1", "loach2", "loach3"};   // ユーザーの絵のドジョウ（左向き）。もぐるときは頭を下へかたむける
  if (hasProp("loach0") && (open > 0.05 || belly)) { drawProp(ctx, loachKey(t, open, belly), x, y, nullptr, dir > 0); return; }
  if (hasProp("loach0")) { drawProp(ctx, LO[fr], x, y + dig * 5, nullptr, dir > 0, dig * 0.5); return; }   // かたむきは左右反転の前にかかる
  BlitOpt bo; bo.mirror = dir < 0;
  blit(ctx, buildLoach(fr, dig, happy), x, y, bo);
}
// カエル（水槽にいそうな、緑のカエル）。横向き・右向きで作る。目は魚と同じギョロ目
// jump：足をのばした形（跳ぶ・泳ぐ）。puff：のどのふくろ（0〜3）。open：口をあける。belly：おなかがふくれる
static Grid* buildFrog(bool jump, int puff, bool open, bool belly) {
  static Grid* cache[32] = {};
  int key = (jump ? 16 : 0) | (puff & 3) << 2 | (open ? 2 : 0) | (belly ? 1 : 0);
  if (cache[key]) return cache[key];
  Grid* g = new Grid(80, 40, 44, 28);
  const real K = 1.3;   // 下の座標は小さめの設計図。K 倍して描く
  const Col G = C(0x5fae3e), GL = C(0x9ad86a), GD = C(0x3c7a2a), SP = C(0x2f5e22), BELLY = C(0xf2eec0), EAR = C(0x8a6a34), MOUTH = C(0x6a1a22), PINK = C(0xf08aa0);
  auto E = [&](int x, int y, real cx, real cy, real rx, real ry) { real a = ((x + 0.5) / K - cx) / rx, b = ((y + 0.5) / K - cy) / ry; return a * a + b * b <= 1; };
  auto S = [&](int x, int y, real x0, real y0, real x1, real y1, real r) { return segDist2((x + 0.5) / K, (y + 0.5) / K, x0, y0, x1, y1) <= r * r; };
  auto BX = [&](real x0, real y0, real x1, real y1) { return Box{{x0 * K - 2, y0 * K - 2, x1 * K + 2, y1 * K + 2}}; };
  real by = belly ? 0.8 : 0, bry = belly ? 7.0 : 5.6;
  // うしろ足：すわり＝たたむ（もも・すね・水かきの足）、跳ぶ＝うしろへのばす
  auto leg = [&](real dx, real dy, Col c) {
    Box b = BX(-30, -8, 6, 8);
    g->stamp([&](int x, int y) -> Col {
      if (!jump) {
        if (E(x, y, -6 + dx, 0.5 + dy, 5.0, 3.4)) return c;                                   // もも
        if (S(x, y, -2 + dx, 3.6 + dy, -10 + dx, 4.3 + dy, 1.4)) return c;                    // すね
        if (S(x, y, -10 + dx, 4.8 + dy, 0.5 + dx, 5.3 + dy, 0.9)) return GD;                  // 足（水かき）
        return 0;
      }
      if (S(x, y, -6 + dx, -1 + dy, -14 + dx, 2 + dy, 2.5)) return c;
      if (S(x, y, -14 + dx, 2 + dy, -22 + dx, 0 + dy, 1.5)) return c;
      if (S(x, y, -22 + dx, 0 + dy, -28 + dx, -2.2 + dy, 1.0) || S(x, y, -22 + dx, 0 + dy, -28 + dx, 2.2 + dy, 1.0)) return GD;
      return 0;
    }, PK, b.b);
  };
  leg(1.5, -1, GD);   // 奥の足は暗く
  // 体＋頭
  { Box b = BX(-12, -10, 14, 6);
    g->stamp([&](int x, int y) -> Col {
      real px = (x + 0.5) / K, py = (y + 0.5) / K;
      bool body = E(x, y, -2, -2 + by, 9.5, bry), head = E(x, y, 7, -4, 7, 4.8);
      if (!body && !head) return 0;
      real topB = -2 + by - bry * sqrt(std::max((real)0, 1 - (px + 2) * (px + 2) / 90.25));
      real topH = -4 - 4.8 * sqrt(std::max((real)0, 1 - (px - 7) * (px - 7) / 49));
      real top = head && body ? std::min(topB, topH) : head ? topH : topB;
      real bot = std::max(head ? -4 + 4.8 * sqrt(std::max((real)0, 1 - (px - 7) * (px - 7) / 49)) : -99, body ? -2 + by + bry * sqrt(std::max((real)0, 1 - (px + 2) * (px + 2) / 90.25)) : -99);
      real k = (py - top) / std::max((real)1, bot - top);
      if (k > 0.64) return BELLY;
      if (k > 0.54) return GD;
      if (E(x, y, 1.2, -4.6, 1.5, 1.5)) return EAR;                                         // 鼓膜
      if (fabs(py - (top + 1.6)) < 0.45 && px < 2 && px > -9) return GL;                    // 背中のすじ（ひだ）
      if (E(x, y, -6, -4 + by, 1.3, 1.1) || E(x, y, -2, -5.5 + by, 1.1, 1.0) || E(x, y, -8.5, -1 + by, 1.0, 1.0) || E(x, y, -3.5, -1.5 + by, 1.0, 0.9)) return SP;   // 斑点
      return k < 0.2 ? GL : G;
    }, PK, b.b); }
  // 前足
  { Box b = BX(2, -1, 11, 7);
    g->stamp([&](int x, int y) -> Col {
      if (S(x, y, 5, 0.5, 6.5, 4.6, 1.1)) return G;
      if (S(x, y, 5.8, 5.3, 9.6, 5.3, 0.8)) return GD;
      return 0;
    }, PK, b.b); }
  leg(0, 0, G);       // 手前の足
  // のどのふくろ
  if (puff) { real r = 1.4 + puff * 1.1; Box b = BX(8 - r - 1, 1 - r, 8 + r + 1, 1 + 1.4 * r);
    g->stamp([&](int x, int y) -> Col { real cy = 1 + r * 0.4; return E(x, y, 8, cy, r + 0.8, r * 0.85) ? ((y + 0.5) / K < cy - r * 0.2 ? C(0xfffbe0) : C(0xe8e2b0)) : 0; }, PK, b.b); }
  // 口：鼻先からうしろへのびる長い口（カエルらしく横に長い）。あけると中が見える
  if (open) {
    Box b = BX(3, -4, 15, 3);
    g->stamp([&](int x, int y) -> Col {
      real px = (x + 0.5) / K, py = (y + 0.5) / K, t = (px - 4) / 10;
      if (t < 0 || t > 1) return 0;
      real up = -2.6 - t * 0.5, dn = -2.4 + t * 3.0;
      if (py < up || py > dn) return 0;
      return py > dn - 1.1 && t < 0.8 ? PINK : MOUTH;
    }, PK, b.b);
  } else {
    gline(g, R(4.5 * K), R(-2 * K), R(9 * K), R(-2 * K), PK); gline(g, R(9 * K), R(-2 * K), R(13 * K), R(-3 * K), PK);
    g->set(R(4 * K), R(-2.6 * K), PK);
  }
  g->set(R(12.4 * K), R(-6 * K), PK);   // 鼻のあな
  // 目（頭の上に出っぱるギョロ目。魚と同じ形）
  popEye(g, R(4.6 * K), R(-8.2 * K), 3.4, 1);
  popEye(g, R(10.4 * K), R(-7.8 * K), 3.6, 1);
  return cache[key] = g;
}
// ユーザーの絵のカエル（左向き）：0 すわる 1 泳ぐ 2 大口 3 おなかまん丸 4 口を半分とじた 5 とじた 6 おなかがへってきた
const char* frogKey(bool jump, real puff, real open, int full) {
  if (open > 0.5) return "frog2";
  if (open > 0.05) return "frog4";
  if (full) return full == 1 ? "frog5" : full == 2 ? "frog3" : "frog6";
  return jump ? "frog1" : puff > 0.45 ? "frog6" : "frog0";   // 鳴くときは、のどとおなかがふくらんだ絵
}
void drawFrog(Canvas& ctx, real x, real y, real t, int dir, bool jump, real puff, real open, int full) {
  if (hasProp("frog0")) { drawProp(ctx, frogKey(jump, puff, open, full), x, y, nullptr, dir > 0); return; }
  BlitOpt bo; bo.mirror = dir < 0;
  bool belly = full > 0;
  int pf = puff <= 0.02 ? 0 : std::min(3, 1 + (int)(puff * 3));
  blit(ctx, buildFrog(jump, pf, open > 0, belly), x, y, bo);
}
// カエルの舌：口 (mx,my) から (tx,ty) まで。k（0〜1）はのびぐあい
void drawFrogTongue(Canvas& ctx, real mx, real my, real tx, real ty, real k) {
  if (k <= 0) return;
  real ex = mx + (tx - mx) * k, ey = my + (ty - my) * k;
  int n = (int)std::max(fabs(ex - mx), fabs(ey - my)); if (n < 1) n = 1;
  auto X = [&](int i) { return R(mx + (ex - mx) * i / n); }; auto Y = [&](int i) { return R(my + (ey - my) * i / n + sin(i * JS_PI / n) * 2); };   // 太くて、少したわむ舌
  for (int i = 0; i <= n; i++) rectc(ctx, X(i) - 3, Y(i) - 3, 7, 7, PK);
  ellipse(ctx, R(ex), R(ey), 6, 6, PK); ellipse(ctx, R(ex), R(ey), 5, 5, C(0xff8ab4));
  for (int i = 0; i <= n; i++) rectc(ctx, X(i) - 2, Y(i) - 2, 5, 5, C(0xff8ab4));
  for (int i = 0; i <= n; i++) rectc(ctx, X(i), Y(i) - 1, 1, 1, C(0xffc0d8));
}
const char* catfishKey(real t, real open, bool belly) {   // cf0,1＝泳ぐ　2〜5＝口をあける
  static const char* CF[6] = {"cf0", "cf1", "cf2", "cf3", "cf4", "cf5"};
  real op = std::max((real)0, std::min((real)1, open));
  return CF[op > 0.05 ? 2 + std::min(3, (int)floor(op * 4)) : belly ? 0 : (int)floor(t * 3) & 1];
}
void drawCatfish(Canvas& ctx, real x, real y, real t, int dir, real open, bool belly) {
  real op = std::max((real)0, std::min((real)1, open));
  int f = op > 0.05 ? 2 + std::min(3, (int)floor(op * 4)) : (belly ? 6 : ((int)floor(t * 3) & 1));
  if (hasProp("cf0")) { drawProp(ctx, catfishKey(t, open, belly), x, y + (belly || op > 0.05 ? 0 : R(sin(t * 2.2))), nullptr, dir > 0); return; }
  AssetOpt a; a.dir = dir < 0 ? -1 : 1; a.scale = 1; a.frame = f; a.sy = belly ? 1.08 : 1;
  drawAsset(ctx, "catfish", x, y + (belly ? 1 : 0), a);
}

// ================= v16 の小物 =================
static std::vector<std::pair<int, int>> hookPts() {
  std::vector<std::pair<int, int>> p;
  for (int i = -16; i <= -3; i++) p.push_back({4, i});
  for (int i = 0; i <= 9; i++) { real a = i / 9.0 * JS_PI * 1.1; p.push_back({(int)R(cos(a) * 4), (int)R(-3 + sin(a) * 4)}); }
  p.push_back({-4, -4}); p.push_back({-4, -5}); p.push_back({-3, -6});
  return p;
}
void drawHook(Canvas& ctx, real x, real y, real t, bool worm, bool mir) {
  static const std::vector<std::pair<int, int>> HP = hookPts();
  x = R(x); y = R(y);
  auto X = [&](real dx, real w) { return x + (mir ? 1 - dx - w : dx); };   // 軸は口の外側（mir なら左）に来る
  alphaRect(ctx, X(4, 1), 0, 1, std::max((real)0, y - 17), 255, 255, 255, 0.8);
  for (auto& q : HP) rectc(ctx, X(q.first - 1, 3), y + q.second, 3, 1, O);
  for (size_t i = 0; i < HP.size(); i++) rectc(ctx, X(HP[i].first, 1), y + HP[i].second, 1, 1, i < 6 ? C(0xe8eef4) : C(0xa8b4c0));
  rectc(ctx, X(2, 5), y - 18, 5, 2, O); rectc(ctx, X(3, 3), y - 18, 3, 1, C(0xc8d0dc));
  rectc(ctx, X(-4, 1), y - 7, 1, 1, O); rectc(ctx, X(-5, 1), y - 6, 1, 1, O);
  if (worm) {
    for (int k = 0; k < 13; k++) {
      real wx = x + R(sin(k * 0.8 + t * 10) * 3) - 1, wy = y - 12 + k;
      rectc(ctx, wx - 2, wy, 6, 1, O); rectc(ctx, wx - 1, wy, 4, 1, k % 3 == 0 ? C(0xe0607e) : C(0xff9ab0)); rectc(ctx, wx - 1, wy, 1, 1, C(0xffc8d4));
    }
    rectc(ctx, x + R(sin(12 * 0.8 + t * 10) * 3) - 2, y + 1, 4, 1, O);
    real wx = x + R(sin(t * 10) * 3);
    outEllipse(ctx, wx - 2, y - 14, 2, 2, WHITE);
    outEllipse(ctx, wx + 2, y - 13, 2, 2, WHITE);
    rectc(ctx, wx - 2, y - 14, 1, 1, O); rectc(ctx, wx + 2, y - 13, 1, 1, O);
  }
}
void drawSun(Canvas& ctx, real x, real y, real t) {
  x = R(x); y = R(y);
  int ph = (int)floor(t * 6) % 2;
  for (int i = 0; i < 8; i++) {
    real a = i * JS_PI / 4, rx = x + R(cos(a) * 11), ry = y + R(sin(a) * 11);
    rectc(ctx, rx - 2, ry - 2, 6 + (ph & i), 5, O);
    rectc(ctx, rx - 1, ry - 1, 4 + (ph & i), 3, C(0xffdf29));
  }
  ellipse(ctx, x, y, 10, 10, O); ellipse(ctx, x, y, 9, 9, C(0xffb12b));
  outEllipse(ctx, x - 4, y - 2, 3, 3, WHITE); outEllipse(ctx, x + 4, y - 2, 3, 3, WHITE);
  rectc(ctx, x - 4, y - 3, 1, 2, O); rectc(ctx, x + 4, y - 3, 1, 2, O);
  outEllipse(ctx, x, y + 4, 3, 1.8, LIP); rectc(ctx, x - 1, y + 4, 3, 1, O);
  drawDrop(ctx, x + 9, y - 6);
}
void drawThermo(Canvas& ctx, real x, real y, real lv) {
  x = R(x); y = R(y); lv = clampd(lv, 0, 1);
  rectc(ctx, x - 3, y - 44, 7, 42, O); rectc(ctx, x - 2, y - 43, 5, 41, C(0xfff7e0));
  ellipse(ctx, x, y, 5, 5, O); ellipse(ctx, x, y, 4, 4, C(0xff4128));
  rectc(ctx, x - 2, y, 1, 2, C(0xfff7e0));
  real h = R(38 * lv); rectc(ctx, x - 1, y - 2 - h, 3, h + 2, C(0xe8302a)); rectc(ctx, x - 1, y - 2 - h, 1, h + 2, C(0xff8a7a));
  for (int k = 0; k < 6; k++) rectc(ctx, x + 2, y - 8 - k * 6, 2, 1, O);
}
void drawIce(Canvas& ctx, real x, real y, real s) {
  x = R(x); y = R(y); if (!s) s = 5;
  roundRect(ctx, x - s - 1, y - s - 1, 2 * s + 3, 2 * s + 3, O);
  roundRect(ctx, x - s, y - s, 2 * s + 1, 2 * s + 1, C(0x72e2ed));
  real side = std::max((real)2, R(s * 0.4));
  rectc(ctx, x + s - side + 1, y - s + 2, side, 2 * s - 3, C(0x08a7c2));
  rectc(ctx, x - s + 2, y - s + 1, 2 * s - side - 1, 2, C(0xeeffff));
  rectc(ctx, x - s + 2, y - s + 3, 2, std::max((real)1, R(s * 0.65)), C(0xeeffff));
  rectc(ctx, x + s - side, y + s - 2, side - 1, 1, C(0xceffff));
}
void drawCamera(Canvas& ctx, real x, real y, real t, bool flash, bool rec) {
  x = R(x); y = R(y);
  rectc(ctx, x - 19, y - 12, 39, 25, O); rectc(ctx, x - 18, y - 13, 37, 27, O);
  rectc(ctx, x - 18, y - 12, 37, 25, C(0xff792b)); rectc(ctx, x - 18, y - 12, 37, 4, CREAM); rectc(ctx, x - 18, y + 9, 37, 4, CREAM);
  rectc(ctx, x - 18, y - 8, 37, 1, O); rectc(ctx, x - 18, y + 8, 37, 1, O);
  rectc(ctx, x + 12, y - 4, 5, 5, O); rectc(ctx, x + 13, y - 3, 3, 3, C(0xffde3a));
  rectc(ctx, x + 8, y - 17, 9, 5, O); rectc(ctx, x + 9, y - 16, 7, 4, flash ? WHITE : C(0xe8f0f8));
  rectc(ctx, x - 14, y - 15, 6, 3, O); rectc(ctx, x - 13, y - 14, 4, 2, C(0xe84a3a));
  ellipse(ctx, x, y, 10, 10, O); ellipse(ctx, x, y, 9, 9, CREAM); ellipse(ctx, x, y, 7, 7, O); ellipse(ctx, x, y, 5, 5, C(0x0d8191));
  rectc(ctx, x - 3, y - 3, 2, 2, WHITE); rectc(ctx, x + 2, y + 2, 1, 1, C(0x9ac8ff));
  if (rec && ((int)floor(t * 3) & 1)) rectc(ctx, x + 14, y - 9, 2, 2, C(0xff3a3a));
  if (flash) { real a0 = ctx.globalAlpha; ctx.globalAlpha = a0 * 0.6; ellipse(ctx, x + 12, y - 15, 14, 9, C(0xffffe0)); ctx.globalAlpha = a0; }
}
static Grid* HAT() {
  static Grid* g = nullptr;
  if (g) return g;
  g = new Grid(40, 34, 20, 30);
  real b[4] = {-18, -29, 18, 2};
  g->stamp([](int x, int y) -> Col {
    real px = x + 0.5;
    if (y >= -3 && y <= 0 && fabs(px) <= 16) return y == -3 ? C(0x81758b) : C(0x362a37);
    if (y < -3 && y >= -26 && fabs(px) <= 10) {
      if (y >= -9 && y <= -6) return C(0xff4e53);
      if (px < -6) return C(0x4a4a60);
      return C(0x2a2a3a);
    }
    if (y == -27 && fabs(px) <= 9) return C(0x4a4a60);
    return 0;
  }, O, b);
  for (int y = -24; y < -10; y += 3) g->set(-8, y, C(0x7a7a96));
  return g;
}
void drawTopHat(Canvas& ctx, real x, real y, real rot) { BlitOpt bo; bo.rot = rot; blit(ctx, HAT(), x, y, bo); }
// 上から差しこむ白手袋。(x,y)=手の中心。wand=NAN ならステッキなし（数はステッキの角度）
void drawGlove(Canvas& ctx, real x, real y, real wand, bool spark) {
  x = R(x); y = R(y);
  for (real yy = std::max((real)0, y - 120); yy < y - 6; yy++) { rectc(ctx, x - 5, yy, 11, 1, O); rectc(ctx, x - 4, yy, 9, 1, yy > y - 12 ? WHITE : C(0x2a2a3a)); }
  rectc(ctx, x - 6, y - 12, 13, 3, O); rectc(ctx, x - 5, y - 11, 11, 1, WHITE);
  ellipse(ctx, x + 5, y + 1, 3, 3, O); ellipse(ctx, x, y, 7, 6, O); ellipse(ctx, x, y, 6, 5, C(0xfff9ec));
  ellipse(ctx, x + 5, y + 1, 2, 2, C(0xfff9ec));
  for (int k = -1; k <= 1; k++) { rectc(ctx, x + k * 3 - 1, y + 4, 3, 3, O); rectc(ctx, x + k * 3, y + 4, 1, 2, C(0xf0f0f8)); }
  rectc(ctx, x + 2, y - 3, 3, 1, C(0xd8d8e8)); rectc(ctx, x + 2, y + 1, 3, 1, C(0xd8d8e8));
  if (!std::isnan(wand)) {
    real ca = cos(wand), sa = sin(wand);
    for (int d = -2; d < 20; d++) rectc(ctx, x + R(ca * d) - 1, y + R(sa * d) - 1, 3, 3, O);
    for (int d = -2; d < 20; d++) rectc(ctx, x + R(ca * d), y + R(sa * d), 1, 1, d > 15 ? C(0xffda38) : C(0x6c5b7c));
    if (spark) { real sx2 = x + R(ca * 22), sy2 = y + R(sa * 22); star4(ctx, sx2, sy2, 3, C(0xfff27a), WHITE); rectc(ctx, sx2 + 3, sy2 - 4, 1, 1, WHITE); }
  }
}


// ================= お客さんがくれる飾り（オリジナル。四角を重ねて、外側をこげ茶でふちどる） =================
void drawGift(Canvas& ctx, int kind, real x, real yb) {
  struct B { int8_t x, y, w, h; uint32_t c; };
  static const B G0[] = {{-4, -5, 8, 4, 0xf2d6a2}, {-3, -7, 5, 2, 0xf2d6a2}, {-1, -9, 2, 2, 0xf2d6a2}, {-3, -4, 6, 1, 0xc98a52}, {-2, -6, 3, 1, 0xc98a52}, {-3, -5, 1, 1, 0xfff6e0}, {-1, -9, 1, 1, 0xfff6e0}};
  static const B G1[] = {{-1, -8, 2, 8, 0xff6b6b}, {-4, -7, 2, 4, 0xff6b6b}, {-3, -4, 3, 1, 0xff6b6b}, {2, -9, 2, 5, 0xff6b6b}, {1, -5, 2, 1, 0xff6b6b}, {-4, -7, 1, 1, 0xffc0b8}, {2, -9, 1, 1, 0xffc0b8}, {-1, -8, 1, 1, 0xffc0b8}};
  static const B G2[] = {{-2, -6, 4, 6, 0x4aa8ff}, {-3, -5, 6, 4, 0x4aa8ff}, {0, -3, 2, 1, 0x9ad8ff}, {-1, -2, 2, 1, 0x2a78d8}, {-1, -5, 1, 1, 0xffffff}};
  static const B G3[] = {{-4, -5, 8, 5, 0xb07a3a}, {-4, -7, 8, 2, 0x8a5a2b}, {-4, -5, 8, 1, 0xffd23a}, {-1, -7, 2, 4, 0xffd23a}, {-3, -2, 6, 1, 0x8a5a2b}};
  static const B G4[] = {{-3, -7, 6, 7, 0xc8734a}, {-2, -9, 4, 2, 0xc8734a}, {-3, -10, 6, 1, 0x9a5236}, {-1, -9, 2, 1, 0x5a2e1e}, {-2, -6, 1, 3, 0xe8a070}, {-3, -2, 6, 1, 0x9a5236}};
  static const B G5[] = {{-1, -9, 2, 9, 0xb48cff}, {-3, -6, 2, 6, 0x9a6ee8}, {2, -7, 2, 7, 0x9a6ee8}, {-1, -8, 1, 3, 0xece2ff}, {2, -7, 1, 1, 0xece2ff}};
  static const B G6[] = {{-5, -2, 10, 2, 0x4aa84a}, {-4, -3, 3, 1, 0x4aa84a}, {2, -3, 3, 1, 0x4aa84a}, {-1, -2, 1, 1, 0x2e7a34},   // スイレン（葉の上に花）
    {-3, -6, 6, 3, 0xff9ac8}, {-1, -8, 2, 2, 0xff9ac8}, {-4, -5, 1, 2, 0xffc8e0}, {3, -5, 1, 2, 0xffc8e0}, {-1, -5, 2, 1, 0xffe14a}};
  static const B* const GS[7] = {G0, G1, G2, G3, G4, G5, G6};
  static const int GN[7] = {7, 8, 5, 5, 6, 5, 9};
  if (kind < 0 || kind > 6) return;
  x = R(x); yb = R(yb);
  const B* b = GS[kind];
  for (int i = 0; i < GN[kind]; i++) rectc(ctx, x + b[i].x - 1, yb + b[i].y - 1, b[i].w + 2, b[i].h + 2, O);   // ふちどり
  for (int i = 0; i < GN[kind]; i++) rectc(ctx, x + b[i].x, yb + b[i].y, b[i].w, b[i].h, C(b[i].c));
}

// ================= ふれあいの合図：ふつうは手のアイコン、押しどきはピンクにハート =================
void drawTouchCue(Canvas& ctx, real x, real y, bool ready, real t) {
  x = R(x); y = R(y);
  if (ready) y += R(-fabs(sin(t * JS_PI * 3)) * 2);
  real w = 18, h = 16, x0 = x - 9, y0 = y - 4 - h;
  Col fr = ready ? C(0xd8487a) : O, in = ready ? C(0xffc8dc) : CREAM;
  rectc(ctx, x0 + 1, y0, w - 2, h, fr); rectc(ctx, x0, y0 + 1, w, h - 2, fr);
  rectc(ctx, x0 + 1, y0 + 1, w - 2, h - 2, in);
  for (int k = 0; k < 4; k++) rectc(ctx, x - 3 + k, y0 + h + k - 1, 7 - 2 * k > 0 ? 7 - 2 * k : 1, 1, fr);   // しっぽ
  rectc(ctx, x - 2, y0 + h - 1, 5, 1, in); rectc(ctx, x - 1, y0 + h, 3, 1, in);
  drawIcon(ctx, x, y0 + h / 2, ready ? "heart" : "touch");
  if (ready && ((int)floor(t * 6) & 1)) { rectc(ctx, x0 - 3, y0 + 3, 2, 1, C(0xffd23a)); rectc(ctx, x0 + w + 1, y0 + 3, 2, 1, C(0xffd23a)); rectc(ctx, x0 - 2, y0 + 9, 1, 1, C(0xffd23a)); rectc(ctx, x0 + w + 1, y0 + 9, 1, 1, C(0xffd23a)); }
}

}  // namespace kingyo
