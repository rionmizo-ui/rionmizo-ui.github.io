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
static real segDist2(real px, real py, real x0, real y0, real x1, real y1) {
  real dx = x1 - x0, dy = y1 - y0, L2 = dx * dx + dy * dy;
  real t = L2 ? std::max((real)0, std::min((real)1, ((px - x0) * dx + (py - y0) * dy) / L2)) : 0;
  real qx = x0 + dx * t - px, qy = y0 + dy * t - py; return qx * qx + qy * qy;
}
static void outEllipse(Canvas& ctx, real x, real y, real rx, real ry, Col col) { ellipse(ctx, x, y, rx + 1, ry + 1, O); ellipse(ctx, x, y, rx, ry, col); }
static void roundRect(Canvas& ctx, real x, real y, real w, real h, Col c) {   // cardRoundRect
  rectc(ctx, x + 2, y, w - 4, 1, c); rectc(ctx, x + 1, y + 1, w - 2, 1, c); rectc(ctx, x, y + 2, w, h - 4, c);
  rectc(ctx, x + 1, y + h - 2, w - 2, 1, c); rectc(ctx, x + 2, y + h - 1, w - 4, 1, c);
}
static void alphaRect(Canvas& ctx, real x, real y, real w, real h, int r, int g, int b, real a) { rectp(ctx, x, y, w, h, RGBA(r, g, b, a)); }

// ================= 猫 =================
// (x,y)＝手の先。うでと手は 1 枚の絵（tools/user_props2h.py cat_items）。つかんだら、指のあいだから金魚の顔が見える
void drawCatPaw(Canvas& ctx, real x, real y, bool withFish, const char* color) {
  x = R(x); y = R(y);
  drawProp(ctx, "catarm", x, y);
  if (!withFish) return;   // つかんだ：手のひら → 金魚 → 指、の順にかさねる
  Opts o; o.parse("scale=0.8 eyes=wide mouth=wavy t=0 rot=0 dir=1 wag=0 fx=false"); if (color) o.set(F_color, color);
  drawFish(ctx, x - 1, y - 20, o); drawProp(ctx, "cathold", x, y + 3);
}
// 水槽の奥から、のぞきこむ大きな顔（うすさは ctx.globalAlpha）。黒目は (lx,ly) を追う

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
void drawUFO(Canvas& ctx, real x, real y, real t, bool withFish, const char* color) {
  drawProp(ctx, withFish && hasProp("ufofish") ? "ufofish" : "ufo", x, y + 4 + R(sin(t * 3)), color);   // ユーザーの絵の UFO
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

void drawCrab(Canvas& ctx, real x, real y, real t, bool pinch, bool angry) {
  int fr = (int)floor(t * 8) & 1;
  static const char* CR[3] = {"crab0", "crab1", "crab2"};   // ユーザーの絵のカニ（正面。0,1＝ふだん 2＝はさみを上げる）
  drawProp(ctx, CR[pinch ? 2 : fr], x, y);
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

bool drawMouthFront(Canvas& ctx, const char* key, real x, real y, int dir) {
  std::string k = std::string(key) + "f";
  return hasProp(k.c_str()) && drawProp(ctx, k.c_str(), x, y, nullptr, dir > 0);
}
void drawLoach(Canvas& ctx, real x, real y, real t, int dir, real dig, bool happy) {
  int fr = (int)floor(t * 6) & 3;
  dig = R(std::max((real)0, std::min((real)1, dig)) * 6) / 6;
  static const char* LO[4] = {"loach0", "loach1", "loach2", "loach3"};   // ユーザーの絵のドジョウ（左向き）。もぐるときは頭を下へかたむける
  drawProp(ctx, LO[fr], x, y + dig * 5, nullptr, dir > 0, dig * 0.5);   // かたむきは左右反転の前にかかる
}
// ユーザーの絵のカエル（左向き）：0 すわる 1 泳ぐ 2 大口 3 おなかまん丸 4 口を半分とじた 5 とじた 6 おなかがへってきた
const char* frogKey(bool jump, real puff, real open, int full) {
  if (open > 0.5) return "frog2";
  if (open > 0.05) return "frog4";
  if (full) return full == 1 ? "frog5" : full == 2 ? "frog3" : "frog6";
  return jump ? "frog1" : puff > 0.45 ? "frog6" : "frog0";   // 鳴くときは、のどとおなかがふくらんだ絵
}
void drawFrog(Canvas& ctx, real x, real y, real t, int dir, bool jump, real puff, real open, int full, real kick, real tilt) {
  if (jump && open <= 0.05 && !full && hasProp("frogs0")) {   // 平泳ぎ：ちぢめる → ける → のびて進む → もどす（ユーザーの v3/frog_swim の絵）
    static const real UNTIL[16] = {0.04, 0.08, 0.12, 0.16, 0.20, 0.24, 0.29, 0.34, 0.39, 0.45, 0.58, 0.72, 0.80, 0.87, 0.94, 1.01};
    static const char* FS[17] = {"frogs0", "frogs1", "frogs2", "frogs3", "frogs4", "frogs5", "frogs6", "frogs7", "frogs8", "frogs9", "frogs10", "frogs11", "frogs12", "frogs13", "frogs14", "frogs15", "frogs16"};
    real p = kick < 0 ? fmod(t, 0.9) / 0.9 : kick; int f = 0; while (f < 15 && p >= UNTIL[f]) f++;
    if (f == 11 && (int)(t / 3) % 2) f = 16;   // のびている間に、ときどきまばたき
    drawProp(ctx, FS[f], x, y, nullptr, dir > 0, dir > 0 ? -tilt : tilt); return;   // かたむきは反転のあとにかかる
  }
  drawProp(ctx, frogKey(jump, puff, open, full), x, y, nullptr, dir > 0);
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
// 上から差しこむ白手袋。(x,y)=手の中心。wand=NAN ならステッキなし（数はステッキの角度）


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
  else x += R(sin(t * 40));   // ぷるぷる怒る
  real w = 18, h = 16, x0 = x - 9, y0 = y - 4 - h;
  Col fr = ready ? C(0xb87a10) : C(0xc81e14), in = ready ? C(BTN_COL[2]) : C(0xfff0ea);   // ハートの時は、ふれあいボタンと同じ色
  rectc(ctx, x0 + 1, y0, w - 2, h, fr); rectc(ctx, x0, y0 + 1, w, h - 2, fr);
  rectc(ctx, x0 + 1, y0 + 1, w - 2, h - 2, in);
  for (int k = 0; k < 4; k++) rectc(ctx, x - 3 + k, y0 + h + k - 1, 7 - 2 * k > 0 ? 7 - 2 * k : 1, 1, fr);   // しっぽ
  rectc(ctx, x - 2, y0 + h - 1, 5, 1, in); rectc(ctx, x - 1, y0 + h, 3, 1, in);
  if (ready) drawIcon(ctx, x, y0 + h / 2, "heart"); else drawFormula(ctx, x, y0 + h / 2, "@angry", 0xffffff);
  if (ready && ((int)floor(t * 6) & 1)) { rectc(ctx, x0 - 3, y0 + 3, 2, 1, C(0xffd23a)); rectc(ctx, x0 + w + 1, y0 + 3, 2, 1, C(0xffd23a)); rectc(ctx, x0 - 2, y0 + 9, 1, 1, C(0xffd23a)); rectc(ctx, x0 + w + 1, y0 + 9, 1, 1, C(0xffd23a)); }
}

}  // namespace kingyo
