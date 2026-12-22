#include <stdio.h>
#include <stdlib.h>
// tank.cpp — sprites.js の水槽・小物・演出（drawTank / drawBubble / drawPellet / drawGauge ほか）
#include "spr.h"
#include "sprites.h"
#include <algorithm>

namespace kingyo {

// toFixed(2) 相当（2進の値そのものを10進に丸める。a*100 の丸め誤差で 0.005 境界がずれないよう printf を使う）
#ifndef KINGYO_FLOAT
static inline real fix2(real a) {
  char b[32]; snprintf(b, sizeof b, "%.2f", a); real r = strtod(b, nullptr);
  real up = r + 0.01; if (fabs((long double)a - ((long double)r + 0.005L)) == 0) r = up;   // ちょうど半分は JS では大きいほう
  return r;
}
#else
static inline real fix2(real a) { return roundf(a * 100) * 0.01f; }   // 本体用：速さ優先
#endif

void ellipse(Canvas& ctx, real cx, real cy, real rx, real ry, Col col) {
  for (int y = -(int)ceil(ry); y <= (int)ceil(ry); y++) {
    real yy = (y + 0.5 - 0.5) / ry; if (fabs(yy) > 1) continue;
    real hw = rx * sqrt(1 - yy * yy);
    real x0 = R(cx - hw), x1 = R(cx + hw);
    if (x1 > x0) rectc(ctx, x0, cy + y, x1 - x0, 1, col);
  }
}
void ellipseP(Canvas& ctx, real cx, real cy, real rx, real ry, Paint p) {
  for (int y = -(int)ceil(ry); y <= (int)ceil(ry); y++) {
    real yy = (y + 0.5 - 0.5) / ry; if (fabs(yy) > 1) continue;
    real hw = rx * sqrt(1 - yy * yy);
    real x0 = R(cx - hw), x1 = R(cx + hw);
    if (x1 > x0) rectp(ctx, x0, cy + y, x1 - x0, 1, p);
  }
}
static void disc(Canvas& ctx, real cx, real cy, real r, Paint p) { ellipseP(ctx, R(cx), R(cy), r, r, p); }

static void drawSeaweed(Canvas& ctx, real bx, real by, real len, real phase, real t, real amp) {
  real top = by - len;
  struct P3 { real x, y, w; };
  static P3 pts[512]; int n = 0;
  for (real y = by; y >= top; y--) {
    real k = (by - y) / len;
    real cx = bx + sin(y * 0.07 + t * 1.6 + phase) * amp * k + sin(y * 0.15 + phase) * 1.5;
    real w = jmax(1.0, R(7 * (1 - k * 0.8)));
    if (k > 0.94) w = 1;
    pts[n++] = {R(cx - w / 2), y, w};
  }
  for (int i = 0; i < n; i++) rectc(ctx, pts[i].x - 1, pts[i].y, pts[i].w + 2, 1, O);
  rectc(ctx, pts[n - 1].x, top - 1, 1, 1, O);
  for (int j = 0; j < n; j++) {
    P3& q = pts[j];
    rectc(ctx, q.x, q.y, q.w, 1, WEED);
    if (q.w >= 3) rectc(ctx, q.x + 1, q.y, jmax(1.0, q.w - 3), 1, WEED_L);
    else if (q.w == 2 && (toInt32(q.y) & 1)) rectc(ctx, q.x, q.y, 1, 1, WEED_L);
  }
}
static void leaf(Canvas& ctx, real cx, real cy, real rx, real ry) {
  ellipse(ctx, cx, cy, rx + 1, ry + 1, O);
  ellipse(ctx, cx, cy, rx, ry, WEED_L);
  rectc(ctx, R(cx - rx / 2), cy, R(rx), 1, WEED);
}
static void rock(Canvas& ctx, real cx, real cy, real rx, real ry) {
  ellipse(ctx, cx, cy, rx + 1, ry + 1, O);
  ellipse(ctx, cx, cy, rx, ry, C(0x9e9286));
  ellipse(ctx, cx - 1, cy - 1, rx - 2, ry - 2, C(0xb4a89a));
  rectc(ctx, cx - R(rx / 2), cy - R(ry / 2), 2, 1, C(0xd0c4b4));
}

real tankSurfaceY(real x, real t) {
  return 22 + R(sin(x * 0.13 + t * 2.2) * 1.1 + sin(x * 0.31 - t * 1.3) * 0.6);
}

static const int SAND_Y = 220;
static Grid* sandFront = nullptr;
static int sandHeights[160];
static void initSand() {
  if (sandFront) return;
  sandFront = new Grid(160, 23, 0, 0);
  for (int sx = 0; sx < 160; sx++) {
    int top = SAND_Y + (int)R(1.6 * sin(sx * 0.085) + 0.65 * sin(sx * 0.22));
    sandHeights[sx] = top;
    for (int sy = top; sy < 240; sy++) {
      real grain = hash(sx, sy);
      sandFront->set(sx, sy - 217, sy == top ? C(0x8a5228) :
        grain > 0.93 ? SAND_D : grain < 0.06 ? C(0xffd8a0) : sy >= 235 ? SAND_B : SAND);
    }
  }
}
real sandY(real x) { initSand(); int i = (int)jmax(0.0, jmin(159.0, R(x))); return sandHeights[i]; }

void drawSandFront(Canvas& ctx, real t, int dirt, const Crater* crater) {
  initSand();
  // 手前の砂は毎コマ同じ絵なので、1回だけ描いて「塗るドットとその色」を覚えて写す（速さのため。答えは同じ）
  static pix_t* sfPix = nullptr; static uint8_t* sfMask = nullptr; static int sfState = 0;   // 0=未 1=使える 2=使えない（半透明あり）
  if (sfState == 0) {
    const int N = Canvas::W * Canvas::H;
    pix_t* a = (pix_t*)malloc(sizeof(pix_t) * N); pix_t* b = (pix_t*)malloc(sizeof(pix_t) * N);
    sfState = 2;
    if (a && b) {
      Canvas ca, cb; ca.attach(a); cb.attach(b);
      for (int i = 0; i < N; i++) { a[i] = 0; b[i] = (pix_t)~(pix_t)0; }
      blit(ca, sandFront, 0, 217); blit(cb, sandFront, 0, 217);
      sfPix = (pix_t*)malloc(sizeof(pix_t) * N); sfMask = (uint8_t*)malloc(N);
      if (sfPix && sfMask) {
        sfState = 1;
        for (int i = 0; i < N; i++) {
          bool ta = a[i] != 0, tb = b[i] != (pix_t)~(pix_t)0;
          sfMask[i] = ta || tb; sfPix[i] = a[i];
          if (ta != tb || (ta && a[i] != b[i])) { sfState = 2; break; }   // 下の色で変わる＝半透明
        }
      }
    }
    free(a); free(b);
  }
  if (sfState == 1 && ctx.isIdentity() && !ctx.hasClip() && ctx.globalAlpha >= 1 && ctx.fb) {
    for (int i = 217 * Canvas::W; i < Canvas::W * Canvas::H; i++) if (sfMask[i]) ctx.fb[i] = sfPix[i];
  } else blit(ctx, sandFront, 0, 217);
  if (dirt >= 3) {
    ctx.setFill(RGBA(70, 90, 30, 0.55));
    for (int x = 0; x < 160; x += 2) if (hash(x, 99) > 0.4) ctx.fillRect(x, sandY(x) + 1, 2, 2 + (dirt - 3) * 2);
  }
  if (crater) {
    ctx.save(); ctx.beginPath();
    for (int i = (int)jmax(0.0, crater->x - 28); i < jmin(160.0, crater->x + 28); i++) {
      real y = sandY(i);
      ctx.rect(i, y, 1, 240 - y);
    }
    ctx.clip(); drawCrater(ctx, crater->x, crater->y, t); ctx.restore();
  }
}

void drawTank(Canvas& ctx, real t, int dirt) { for (int p = 0; p < TANK_PARTS; p++) drawTankPart(ctx, t, dirt, p); }
// 水槽の背景を順番に分けて描く（0 → 1 → 2 と全部描けば drawTank と同じ絵）。1 コマに 1 つずつ描いて、重さをならすため
void drawTankPart(Canvas& ctx, real t, int dirt, int part) {
  if (part == 0) {
  rectc(ctx, 0, 0, 160, 24, AIR);
  rectc(ctx, 0, 22, 160, 218, WATER);
  rectc(ctx, 0, 150, 160, 90, WATER_D);
  for (int x = 0; x < 160; x += 2) if (((x >> 1) & 1)) rectc(ctx, x, 149, 2, 1, WATER_D);
  ctx.setFill(RGBA(255, 255, 255, 0.13));
  for (int i = 0; i < 26; i++) { ctx.fillRect(14 + i, 40 - i, 3, 1); ctx.fillRect(26 + i, 40 - i, 1, 1); }
  for (int i2 = 0; i2 < 20; i2++) ctx.fillRect(130 + i2, 140 - i2, 2, 1);
  for (int wx = 0; wx < 160; wx++) {
    real wy = tankSurfaceY(wx, t);
    rectc(ctx, wx, 18, 1, wy - 18, AIR);
    rectc(ctx, wx, wy, 1, 1, C(0xf4f0d8));
    rectc(ctx, wx, wy + 1, 1, 2, C(0x3fb8ac));
    rectc(ctx, wx, wy + 3, 1, 1, C(0x4cc2b0));
  }
  for (int k = 0; k < 9; k++) {
    real lx = fmod(k * 23 + R(t * 6), 176) - 8, ly = 28 + (k % 3) * 2;
    rectc(ctx, lx, ly, 5 + (k % 3) * 2, 1, C(0x8ee0cc));
    if (k % 2) rectc(ctx, lx + 2, ly + 1, 3, 1, C(0xf4f0d8));
  }
  drawDecor(ctx, t, 0);
  return; }
  if (part == 1) {
  drawDecor(ctx, t, 1);
  static const int BX[7] = {138, 146, 26, 120, 60, 150, 40};
  for (int b = 0; b < 7; b++) {
    real spd = 8 + b * 2, yy = 220 - fmod(t * spd + b * 37, 190);
    real r = (b % 3 == 0) ? 2 : 1;
    drawBubble(ctx, BX[b] + R(sin(t * 2 + b) * 1.5), yy, r);
  }
  drawSeaweed(ctx, 20, sandY(20) + 2, 112, 0, t, 5);
  drawSeaweed(ctx, 32, sandY(32) + 2, 84, 1.7, t, 4);
  drawSeaweed(ctx, 12, sandY(12) + 2, 78, 3.1, t, 3);
  drawSeaweed(ctx, 40, sandY(40) + 2, 50, 4.4, t, 3);
  return; }
  real sw = R(sin(t * 1.2) * 1);
  static const int ST[4][3] = {{132, 128, 196}, {142, 146, 184}, {124, 116, 200}, {150, 156, 204}};
  for (int i = 0; i < 4; i++) {
    real ex = ST[i][1] + (i % 2 ? sw : -sw);
    real root = sandY(ST[i][0]) + 2, n = root - ST[i][2];
    for (int j = 0; j <= n; j++) {
      real px = R(ST[i][0] + (ex - ST[i][0]) * j / n), py = root - j;
      rectc(ctx, px - 1, py, 3, 1, O); rectc(ctx, px, py, 1, 1, WEED);
    }
  }
  static const int LV[9][4] = {{128, 194, 6, 3}, {146, 182, 6, 4}, {114, 199, 5, 3}, {156, 203, 5, 3}, {136, 206, 5, 3}, {122, 212, 5, 3}, {150, 214, 6, 3}, {140, 196, 4, 3}, {132, 186, 4, 3}};
  for (int i = 0; i < 9; i++) leaf(ctx, LV[i][0] + (i % 2 ? sw : -sw), LV[i][1], LV[i][2], LV[i][3]);
  rock(ctx, 24, sandY(24) - 3, 8, 5); rock(ctx, 40, sandY(40) - 2, 6, 4);
  rock(ctx, 136, sandY(136) - 3, 8, 5); rock(ctx, 151, sandY(151) - 2, 5, 4);
  if (dirt > 0) {
    ctx.setFill(RGBA(110, 120, 40, 0.06 * dirt));
    ctx.fillRect(0, 24, 160, 200);
    int n = dirt * 45;
    for (int d = 0; d < n; d++) {
      real px = floor(hash(d, 11) * 160), py = 26 + floor(hash(d, 29) * 196);
      real sz = 1 + floor(hash(d, 3) * (1 + dirt * 0.7));
      ctx.setFill(hash(d, 5) > 0.5 ? RGBA(80, 110, 40, 0.45) : RGBA(120, 96, 50, 0.4));
      ctx.fillRect(px, py, sz, sz);
      if (sz > 2) ctx.fillRect(px + 1, py + sz, sz - 2, 1);
    }
    if (dirt >= 2) {
      ctx.setFill(RGBA(90, 100, 40, 0.35));
      for (int s2 = 0; s2 < dirt * 4; s2++) {
        real sx2 = floor(hash(s2, 77) * 160), l = 6 + floor(hash(s2, 78) * dirt * 10);
        ctx.fillRect(sx2, 26, 1, l); ctx.fillRect(sx2, 26 + l, 2, 2);
      }
    }
  }
  drawSandFront(ctx, t, dirt, nullptr);
  drawDecor(ctx, t, 2);   // 図鑑の飾り。背景の写しに入れておくので、毎コマは描かない
}

// ---------- 演出 ----------
void drawSmoke(Canvas& ctx, real x, real y, real t) {
  for (int i = 0; i < 4; i++) {
    real ph = fmod(t * 0.55 + i / 4.0, 1);
    real px = x + sin(ph * 6 + i * 2) * 3 + (i - 1.5) * 2, py = y - ph * 26;
    real r = 1.5 + ph * 3.5, a = (1 - ph) * 0.85;
    disc(ctx, px, py, r + 1, RGBA(40, 40, 40, fix2(a * 0.6)));
    disc(ctx, px, py, r, RGBA(150, 150, 150, fix2(a)));
    disc(ctx, px - r * 0.3, py - r * 0.3, jmax(0.6, r * 0.45), RGBA(205, 205, 205, fix2(a)));
  }
}
static Grid* SKULL() { static Grid* g = artL({".ooooo.", "oWWWWWo", "oWKWKWo", "oWWWWWo", ".oWKWo.", ".oWWWo.", "..ooo.."}, Legend()('o', C(0x2a1a40))('W', C(0xf4f0ff))('K', C(0x2a1a40))); return g; }
void drawFumes(Canvas& ctx, real x, real y, real t) {
  x = R(x); y = R(y);
  for (int i = 0; i < 3; i++) {
    real bx = x + (i - 1) * 6;
    for (int k = 0; k < 12; k++) {
      real ph = fmod(k + t * 10, 12);
      real yy = y - ph * 1.2 - 1;
      real xx = bx + sin(ph * 0.7 + i + t * 3) * 1.6;
      ctx.setFill(k % 3 == 0 ? RGBA(200, 140, 240, 0.85) : RGBA(160, 90, 210, 0.7));
      ctx.fillRect(R(xx), R(yy), 1, 1);
    }
  }
  real sp = fmod(t * 0.5, 1);
  real a0 = ctx.globalAlpha; ctx.globalAlpha = a0 * jmax(0.0, 1 - sp);
  blit(ctx, SKULL(), x + R(sin(t * 2) * 3), y - 12 - R(sp * 8));
  ctx.globalAlpha = a0;
}
static Grid* STAR() { static Grid* g = artL({"...o...", "..oYo..", "ooYYYoo", "oYYWYYo", ".oYYYo.", "oYYoYYo", "oo...oo"}, Legend()('o', C(0x8a5a10))('Y', C(0xffd83a))('W', C(0xfff8c0))); return g; }
static Grid* CHICK() { static Grid* g = artL({".oooo..", "oYYYYo.", "oYKYYoo", "oYYYYBB", "oYYYYoo", ".oYYo..", "..oo..."}, Legend()('o', C(0x8a5a10))('Y', C(0xffe060))('K', O)('B', C(0xf08030))); return g; }
void drawStars(Canvas& ctx, real x, real y, real t) {
  struct It { real s, x, y; Grid* g; };
  It list[4];
  for (int i = 0; i < 4; i++) {
    real a = t * 3 + i * JS_PI / 2;
    list[i] = {sin(a), x + cos(a) * 11, y + sin(a) * 3, (i & 1) ? CHICK() : STAR()};
  }
  std::stable_sort(list, list + 4, [](const It& p, const It& q) { return p.s < q.s; });
  for (auto& it : list) {
    if (it.s < -0.3) { real a0 = ctx.globalAlpha; ctx.globalAlpha = a0 * 0.6; blit(ctx, it.g, it.x, it.y); ctx.globalAlpha = a0; }
    else blit(ctx, it.g, it.x, it.y);
  }
}
void drawLightning(Canvas& ctx, real x, real y, real t) {
  x = R(x); y = R(y);
  int f = (int)floor(t * 12);
  if (f % 4 == 3) return;
  real px[7], py[7];
  px[0] = 0; py[0] = -14;
  for (int k = 1; k <= 6; k++) { px[k] = (k & 1) ? 3 + R(hash(f, k) * 2) : -3 - R(hash(k, f) * 2); py[k] = -14 + k * 4; }
  px[6] = 0;
  auto seg = [&](Col col, int w) {
    for (int i = 0; i < 6; i++) {
      real ax = px[i], ay = py[i], bx = px[i + 1], by = py[i + 1], n = jmax(fabs(bx - ax), fabs(by - ay));
      for (int s = 0; s <= n; s++) rectc(ctx, x + R(ax + (bx - ax) * s / n) - (w >> 1), y + R(ay + (by - ay) * s / n), w, 1, col);
    }
  };
  seg(C(0xc88a00), 4); seg(C(0xffe23a), 2); seg(C(0xffffff), 1);
  if (f & 1) { rectc(ctx, x - 6, y - 10, 1, 1, C(0xfff27a)); rectc(ctx, x + 6, y + 4, 1, 1, C(0xfff27a)); rectc(ctx, x + 5, y - 6, 1, 1, C(0xffffff)); }
}
static Grid* BOLT() { static Grid* g = artL({"...oooo", "..oYYo.", "..oYo..", ".oYYooo", ".oYYYYo", "ooooYo.", "...oYo.", "...oo..", "..oo..."}, Legend()('o', C(0x6a4a00))('Y', C(0xffe23a))); return g; }
static Grid* BOLT2() { static Grid* g = artL({"....ooooo", "...oYYYo.", "...oYWo..", "..oYYo...", "..oYWoooo", ".oYYYYYYo", ".ooooYYo.", "....oYo..", "...oYo...", "...oo....", "..oo....."}, Legend()('o', C(0x6a4a00))('Y', C(0xffe23a))('W', C(0xffffff))); return g; }
void drawBolt(Canvas& ctx, real x, real y, real sc, int ph, bool) {
  x = R(x); y = R(y);
  Grid* b = sc >= 0.9 ? BOLT2() : BOLT();
  blit(ctx, b, x, y - (b->h >> 1));
  Col c = ph ? C(0xfff27a) : C(0xffd000);
  static const int Q[4][4] = {{-9, -6, -6, -3}, {8, -8, 5, -4}, {-11, 1, -7, 0}, {10, 0, 6, 0}};
  for (int i = 0; i < 4; i++) {
    if ((i + ph) % 3 == 2) continue;
    const int* q = Q[i];
    real n = jmax(abs(q[2] - q[0]), abs(q[3] - q[1]));
    for (int k = 0; k <= n; k++) rectc(ctx, x + R(q[0] + (q[2] - q[0]) * k / n), y + R(q[1] + (q[3] - q[1]) * k / n) - 4, 1, 1, c);
  }
}
void drawSparkles(Canvas& ctx, real x, real y, real t, real r) {
  if (!r) r = 16; x = R(x); y = R(y);
  for (int i = 0; i < 5; i++) {
    real a = i * 2.4 + 0.5, ph = fmod(t * 1.6 + i * 0.37, 1);
    real s = R(sin(ph * JS_PI) * 3);
    if (s <= 0) continue;
    real px = x + R(cos(a) * r * (0.7 + 0.3 * hash(i, 1))), py = y + R(sin(a) * r * 0.6);
    rectc(ctx, px - s, py, s * 2 + 1, 1, C(0xffffff)); rectc(ctx, px, py - s, 1, s * 2 + 1, C(0xffffff));
    if (s >= 2) { rectc(ctx, px - 1, py - 1, 3, 3, C(0xfffbe0)); rectc(ctx, px, py, 1, 1, C(0xffffff)); }
  }
}
void drawDrop(Canvas& ctx, real x, real y) {
  x = R(x); y = R(y);
  Col d = C(0x2a6a9a);
  rectc(ctx, x, y - 1, 1, 1, d); rectc(ctx, x - 1, y, 3, 1, d); rectc(ctx, x - 2, y + 1, 5, 2, d); rectc(ctx, x - 1, y + 3, 3, 1, d);
  rectc(ctx, x, y, 1, 1, C(0xbfe8ff)); rectc(ctx, x - 1, y + 1, 3, 2, C(0x8ad0ff)); rectc(ctx, x - 1, y + 1, 1, 1, C(0xffffff));
}
void drawSuctionLines(Canvas& ctx, real x, real y, real t) {
  x = R(x); y = R(y);
  for (int i = 0; i < 7; i++) {
    real a = JS_PI * (0.18 + i * 0.64 / 6);
    real ca = cos(a), sa = sin(a);
    for (int d = 7; d < 34; d++) {
      real m = fmod(d + t * 50 + i * 3, 9);
      if (m < 4) { ctx.setFill(RGBA(255, 255, 255, fix2(1 - d / 60.0))); ctx.fillRect(x + R(ca * d), y + R(sa * d), 1, 1); }
    }
    real dd = 30 - fmod(t * 30 + i * 11, 26);
    ctx.setFill(i % 2 ? RGBA(90, 110, 40, 0.9) : RGBA(120, 90, 50, 0.9));
    ctx.fillRect(x + R(ca * dd), y + R(sa * dd), 2, 2);
  }
  ctx.setFill(RGBA(255, 255, 255, 0.9));
  int sp = ((int)floor(t * 10)) % 4;
  ctx.fillRect(x - 4 + sp, y + 2, 2, 1); ctx.fillRect(x + 3 - sp, y + 4, 2, 1);
}
void drawSplash(Canvas& ctx, real x, real y, real t) {
  t = jmax(0.0, jmin(1.0, t)); x = R(x); y = R(y);
  real h = sin(t * JS_PI);
  for (int i = -3; i <= 3; i++) {
    if (!i) continue;
    real px = x + i * (2 + t * 4), py = y - R(h * (9 - abs(i) * 2));
    rectc(ctx, R(px), py, 2, 2, C(0xffffff)); rectc(ctx, R(px), py + 2, 2, 1, C(0xbff4ea));
  }
  real rw = R(4 + t * 12);
  rectc(ctx, x - rw, y, rw * 2, 1, C(0xe8fff8));
  if (t > 0.3) { rectc(ctx, x - rw - 2, y + 1, 3, 1, C(0xbff4ea)); rectc(ctx, x + rw - 1, y + 1, 3, 1, C(0xbff4ea)); }
}
void drawFlame(Canvas& ctx, real x, real y, int dir, real t) {
  dir = dir < 0 ? -1 : 1; x = R(x); y = R(y);
  int f = (int)floor(t * 14), L = 22;
  for (int d = 0; d <= L; d++) {
    real w = 1 + d * 0.32 + sin(d * 0.9 + f) * 0.8;
    real wave = R(sin(d * 0.5 - t * 20) * d * 0.06);
    for (int yy = -(int)ceil(w); yy <= (int)ceil(w); yy++) {
      real ay = abs(yy) / w;
      if (ay > 1) continue;
      if (d > L - 4 && hash(d * 7 + yy, f) > 0.5) continue;
      bool core = ay < 0.35 && d < L * 0.6, mid = ay < 0.7 && d < L * 0.85;
      rectc(ctx, x + dir * d, y + yy + wave, 1, 1, core ? C(0xfff6a0) : mid ? C(0xffa020) : C(0xe03a18));
    }
  }
  for (int k = 0; k < 5; k++) { real e = hash(k, f); rectc(ctx, x + dir * R(L * (0.6 + e * 0.6)), y + R((hash(f, k) - 0.5) * 14), 1, 1, e > 0.5 ? C(0xffd040) : C(0xff6a20)); }
}
void drawPop(Canvas& ctx, real x, real y, real r, real t) {
  if (!r) r = 12; t = jmax(0.0, jmin(1.0, t)); x = R(x); y = R(y);
  for (int i = 0; i < 10; i++) {
    real a = i / 10.0 * JS_PI * 2 + 0.2, d0 = r * (0.7 + t * 0.6);
    for (int k = 0; k < 3; k++) rectc(ctx, x + R(cos(a) * (d0 + k)), y + R(sin(a) * (d0 + k)), 1, 1, k ? C(0xe8fff8) : C(0xffffff));
  }
  for (int j = 0; j < 6; j++) { real b = j * 1.05; rectc(ctx, x + R(cos(b) * r * (0.3 + t)), y + R(sin(b) * r * (0.3 + t)), 2, 2, C(0xd4f8ee)); }
}

// ---------- 小物 ----------
static Grid* PELLET(const char* type) {
  static Grid *normal, *poison, *ice, *seed, *fire, *spark;
  if (!normal) {
    normal = artL({".oooo.", "oLLBBo", "oLBBBo", "oBBBDo", "oBBDDo", ".oooo."}, Legend()('o', O)('L', C(0xecc276))('B', C(0xc8903c))('D', C(0x9a6a2a)));
    poison = artL({"..ooooo..", ".oLLPPPo.", "oLPWWWPPo", "oPWKWKWPo", "oPWWWWWDo", "oPPWKWPDo", "oPgWWWDDo", ".oPPDgDo.", "..ooooo.."},
      Legend()('o', C(0x2a1a40))('L', C(0xd8a8f8))('P', C(0x9a4ac8))('D', C(0x6a2a90))('W', C(0xf4f0ff))('K', C(0x2a1a40))('g', C(0x7cf04a)));
    ice = artL({"oooooo", "oWWLLo", "oWLLBo", "oLLLBo", "oLBBBo", "oooooo"}, Legend()('o', C(0x2a6a90))('W', C(0xffffff))('L', C(0xc8f0ff))('B', C(0x88c8ec)));
    seed = artL({".oo.", "oDWo", "oDWo", "oWDo", "oDWo", ".oo."}, Legend()('o', O)('D', C(0x4a3a28))('W', C(0xf0ead0)));
    fire = artL({"..r..", ".rr.r", "rYrrr", "rYYOr", "rOYOr", ".rrr."}, Legend()('r', C(0xc83020))('O', C(0xff8a20))('Y', C(0xffe060)));
    spark = artL({"y.....y", "..ooo..", ".oYYYo.", "yoYWYoy", ".oYYYo.", "..ooo..", "y.....y"}, Legend()('o', O)('Y', C(0xffd83a))('W', C(0xffffff))('y', C(0xfff27a)));
  }
  if (!type) return normal;
  if (!strcmp(type, "poison")) return poison;
  if (!strcmp(type, "ice")) return ice;
  if (!strcmp(type, "seed")) return seed;
  if (!strcmp(type, "fire")) return fire;
  if (!strcmp(type, "spark")) return spark;
  return normal;
}
static Grid* GOLD_PELLET() { static Grid* g = artL({"..oooo..", ".oWLLYo.", "oWLYYYDo", "oLYYYYDo", "oYYYYDDo", "oYYYDDDo", ".oDDDDo.", "..oooo.."}, Legend()('o', C(0x7a4a10))('W', C(0xffffff))('L', C(0xfff2a0))('Y', C(0xffd030))('D', C(0xd89a18))); return g; }
void drawGoldPellet(Canvas& ctx, real x, real y, real t) {
  x = R(x); y = R(y);
  blit(ctx, GOLD_PELLET(), x, y);
  real ph = fmod(fmod(t * 1.6, 1) + 1, 1);
  if (ph < 0.35) {
    int L = ph < 0.12 ? 2 : ph < 0.24 ? 3 : 1; real gx = x + 2, gy = y - 3;
    rectc(ctx, gx, gy, 1, 1, C(0xffffff));
    for (int k = 1; k <= L; k++) { Col c = k == L ? C(0xfff27a) : C(0xffffff); rectc(ctx, gx - k, gy, 1, 1, c); rectc(ctx, gx + k, gy, 1, 1, c); rectc(ctx, gx, gy - k, 1, 1, c); rectc(ctx, gx, gy + k, 1, 1, c); }
  } else {
    int j = ((int)floor(ph * 6)) % 3;
    rectc(ctx, x - 5 + j * 4, y + 3 - j * 3, 1, 1, C(0xfff27a));
  }
}
void drawPellet(Canvas& ctx, real x, real y, const char* type, real t) {
  if (type && !strcmp(type, "gold")) { drawGoldPellet(ctx, x, y, t); return; }
  blit(ctx, PELLET(type), x, y);
  if (type && !strcmp(type, "poison")) {
    x = R(x); y = R(y);
    for (int i = 0; i < 2; i++) for (int k = 0; k < 7; k++) {
      real ph = fmod(k + t * 8, 7);
      ctx.setFill(k & 1 ? RGBA(210, 150, 250, 0.9) : RGBA(150, 80, 200, 0.75));
      ctx.fillRect(x - 2 + i * 4 + R(sin(ph * 0.9 + i * 2 + t * 4) * 1.2), y - 6 - R(ph * 1.3), 1, 1);
    }
  } else if (type && !strcmp(type, "spark") && (toInt32(floor(t * 10)) & 1)) {
    rectc(ctx, R(x) - 5, R(y) - 1, 1, 1, C(0xfff27a)); rectc(ctx, R(x) + 5, R(y) + 1, 1, 1, C(0xfff27a));
  }
}
static Grid* POOP() { static Grid* g = artL({".o..", "oBo.", "oBo.", ".oBo", ".oBo", "oBo.", "oBo.", "oBo.", ".oBo", ".oo."}, Legend()('o', C(0x7a3a18))('B', C(0xc87038))); return g; }
void drawPoop(Canvas& ctx, real x, real y) { blit(ctx, POOP(), x, y); }

void drawBubble(Canvas& ctx, real x, real y, real r) {
  x = R(x); y = R(y);
  if (r <= 1) {
    ctx.setFill(0xd4f8ee);
    ctx.fillRect(x, y - 1, 1, 1); ctx.fillRect(x - 1, y, 1, 1); ctx.fillRect(x + 1, y, 1, 1); ctx.fillRect(x, y + 1, 1, 1);
    return;
  }
  real px = r, py = 0, err = 1 - r;
  ellipseP(ctx, x, y, r, r, RGBA(220, 255, 245, 0.18));
  ctx.setFill(0xe4fff6);
  while (px >= py) {
    real pts[8][2] = {{px, py}, {py, px}, {-py, px}, {-px, py}, {-px, -py}, {-py, -px}, {py, -px}, {px, -py}};
    for (int i = 0; i < 8; i++) ctx.fillRect(x + pts[i][0], y + pts[i][1], 1, 1);
    py++;
    if (err < 0) err += 2 * py + 1; else { px--; err += 2 * (py - px) + 1; }
  }
  ctx.setFill(0xffffff);
  ctx.fillRect(x - R(r * 0.5), y - R(r * 0.5), 1, 1);
  if (r >= 4) ctx.fillRect(x - R(r * 0.5) + 1, y - R(r * 0.5) - 1, 1, 1);
  if (r >= 8) {
    for (int a = 0; a < 14; a++) {
      real an = JS_PI * (1.05 + a * 0.045), rr2 = r - 2;
      ctx.setFill(0xffffff); ctx.fillRect(x + R(cos(an) * rr2), y + R(sin(an) * rr2), 1, 1);
    }
    static const uint32_t cols[3] = {0xffb0e0, 0xb0d0ff, 0xc0ffb0};
    for (int b = 0; b < 9; b++) {
      real an2 = JS_PI * (0.1 + b * 0.05);
      ctx.setFill(cols[b % 3]); ctx.fillRect(x + R(cos(an2) * (r - 1)), y + R(sin(an2) * (r - 1)), 1, 1);
    }
    ctx.setFill(0xffffff); ctx.fillRect(x - R(r * 0.45), y - R(r * 0.55), 2, 2);
  }
}


// ---- 隕石と砂のくぼみ ----
void drawMeteor(Canvas& ctx, real x, real y, real t, real size) {
  if (!size) size = 1;
  real r = 5.5 * size; int fr = (int)floor(t * 10);
  for (int i = 12; i >= 0; i--) {
    real k = i / 12.0, d = r * (0.4 + k * 4.4);
    real cx = x + d * 0.74, cy = y - d * 0.67;
    real rr = jmax(0.7, r * (1 - k * 0.83) * (0.8 + hash(i, fr) * 0.32));
    disc(ctx, cx, cy, rr + size, P_(0xff4927));
    disc(ctx, cx, cy, rr * 0.66, P_(0xffdd28));
  }
  disc(ctx, x, y, r + 1, P_(O & 0xffffff));
  disc(ctx, x, y, r, P_(0xb8a1b9));
  disc(ctx, x - r * 0.38, y - r * 0.2, r * 0.26, P_(0x775467));
  disc(ctx, x + r * 0.35, y + r * 0.15, r * 0.29, P_(0x775467));
  disc(ctx, x - r * 0.1, y + r * 0.55, r * 0.2, P_(0x775467));
}
void drawCrater(Canvas& ctx, real x, real y, real t) {
  x = R(x); y = R(y);
  ellipse(ctx, x, y, 22, 6, O);
  ellipse(ctx, x, y, 21, 5, SAND_D);
  ellipse(ctx, x, y - 1, 20, 4, C(0xffd8a0));
  ellipse(ctx, x, y, 16, 3.4, C(0xa86a3a));
  ellipse(ctx, x, y + 1, 12, 2.4, C(0x7a4a2a));
  ellipse(ctx, x, y + 1, 7, 1.4, C(0x3a2820));
  static const int Q[5][2] = {{-24, -1}, {-21, 2}, {23, 0}, {26, -2}, {-27, 3}};
  for (int i = 0; i < 5; i++) rectc(ctx, x + Q[i][0], y + Q[i][1], i & 1 ? 1 : 2, 1, i & 1 ? C(0xa86a3a) : SAND_D);
  int fr = (int)floor(t * 8);
  for (int e = 0; e < 3; e++) if (hash(e, fr) > 0.4) rectc(ctx, x + R((hash(e + 5, fr) - 0.5) * 16), y + R(hash(fr, e) * 2), 1, 1, e & 1 ? C(0xffd040) : C(0xff6a20));
  rectc(ctx, x - 15, y - 6, 3, 2, C(0xffd8a0));
  rectc(ctx, x + 17, y - 7, 2, 2, C(0xffd8a0));
}

// ---------- UI ----------
void drawGauge(Canvas& ctx, real value, real max) {
  if (!max) max = 25; value = jmax(0.0, jmin(max, value));
  real x = 4, y = 30, w = 8, h = 111;
  rectc(ctx, x + 1, y, w - 2, h, FK); rectc(ctx, x, y + 1, w, h - 2, FK);
  rectc(ctx, x + 1, y + 1, w - 2, h - 2, CREAM);
  real ih = h - 4, fh = R(ih * value / max);
  bool full = value >= max;
  if (fh > 0) {
    real fy = y + 2 + ih - fh;
    Col main = full ? C(0xffd83a) : C(0x5ce0d6), hi = full ? C(0xfff6a0) : C(0xb8f8f2), sh = full ? C(0xe0b020) : C(0x2fb3aa);
    rectc(ctx, x + 2, fy, 4, fh, main);
    rectc(ctx, x + 2, fy, 1, fh, hi);
    rectc(ctx, x + 5, fy, 1, fh, sh);
    rectc(ctx, x + 2, fy, 4, 1, hi);
    if (full) for (real k = fy + 6; k < fy + fh - 2; k += 14) rectc(ctx, x + 3, k, 1, 3, C(0xffffff));
  }
}

}  // namespace kingyo
