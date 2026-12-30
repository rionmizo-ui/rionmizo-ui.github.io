// decor.cpp — 図鑑を埋めると水槽にふえる飾り（sprites.js の drawDecor から移植。2026-12-22）
// ユーザーの決定：4 種ごとに 1 段・全 10 段。サンゴ・宝箱・スイレンはお客さんがくれる飾りと重なるので、ここには入れない
#include "sprites.h"
#include "grid.h"
#include "jsmath.h"
#include <initializer_list>
#include <string.h>
#include <vector>

namespace kingyo {

#define R(v) jround(v)
static const int FAR_LINE = 58, FAR_FILL = 28;   // 水の色へ寄せる割合（％）：輪郭／中の色。上げるほど薄い
static const Col PK = C(0x2a1408);
static bool pE(int x, int y, real cx, real cy, real rx, real ry) { real a = (x + (real)0.5 - cx) / rx, b = (y + (real)0.5 - cy) / ry; return a * a + b * b <= 1; }
static bool pSeg(int x, int y, real x0, real y0, real x1, real y1, real r) {
  real px = x + (real)0.5, py = y + (real)0.5, dx = x1 - x0, dy = y1 - y0, L = dx * dx + dy * dy, t = L > 0 ? ((px - x0) * dx + (py - y0) * dy) / L : 0;
  t = t < 0 ? 0 : t > 1 ? 1 : t; real qx = x0 + dx * t - px, qy = y0 + dy * t - py; return qx * qx + qy * qy <= r * r;
}
template <class F> static void shape(Grid* g, F fill) {   // 1px 広げた形を縁の色で → その上に本体
  g->stamp([&](int x, int y) -> Col { return fill(x, y) || fill(x - 1, y) || fill(x + 1, y) || fill(x, y - 1) || fill(x, y + 1) ? PK : 0; }, PK);
  g->stamp(fill, OL_NONE);
}
static void box(Grid* g, int x, int y, int w, int h, Col c) { for (int j = 0; j < h; j++) for (int i = 0; i < w; i++) g->seti(x + i, y + j, c); }
static void eyes(Grid* g, int y) {
  box(g, -5, y, 4, 3, C(0xfff8e8)); box(g, 1, y, 4, 3, C(0xfff8e8)); box(g, -3, y + 1, 1, 2, PK); box(g, 3, y + 1, 1, 2, PK); g->seti(0, y + 4, PK);
}
static Grid* shell() {
  Grid* g = new Grid(24, 16, 12, 12);
  shape(g, [](int x, int y) -> Col { if (y > 0 || !pE(x, y, 0, -1, 9, 8)) return 0; return y >= -2 || (y <= -6 && (x == -4 || x == 3)) ? C(0xe66c9c) : C(0xffacd0); });
  eyes(g, -5); return g;
}
static Grid* star() {
  Grid* g = new Grid(26, 24, 13, 13);
  shape(g, [](int x, int y) -> Col {
    real px = x + 0.5, py = y + 1.5, k = cos((atan2(py, px) + JS_PI / 2) * 2.5), tip = 5 + 4 * k * k;
    if (px * px + py * py > tip * tip) return 0;
    return y >= 1 && fabs(x + 0.5) > 2 ? C(0xe77b28) : C(0xffb748); });
  eyes(g, -3); return g;
}
static Grid* pebble(uint32_t c, uint32_t d) {
  Grid* g = new Grid(12, 10, 6, 6);
  shape(g, [&](int x, int y) -> Col { return pE(x, y, 0, 0, 3.5, 2.5) ? y >= 1 ? C(d) : C(c) : 0; }); return g;
}
static Grid* anemone(int f) {
  Grid* g = new Grid(30, 23, 15, 20); real arm[5][3];
  for (int i = 0; i < 5; i++) { real a = -JS_PI * (0.15 + i * 0.175); arm[i][0] = cos(a) * 4; arm[i][1] = cos(a) * 10 + sin(f * JS_PI / 4 + i); arm[i][2] = -4 + sin(a) * 10; }
  shape(g, [&](int x, int y) -> Col {
    if (y > 0) return 0;
    if (pE(x, y, 0, -3, 8, 5)) return y >= -2 ? C(0x9e56b4) : C(0xe394ee);
    for (auto& a : arm) if (pSeg(x, y, a[0], -4, a[1], a[2], 1.5)) return y >= -8 ? C(0x9e56b4) : C(0xe394ee);
    return 0; });
  eyes(g, -5); return g;
}
static Grid* castle(bool gold) {
  Grid* g = new Grid(44, 55, 22, 52); const Col cream = C(0xffe8bb), stone = C(0xd5aa81);
  shape(g, [&](int x, int y) -> Col {
    if (x < -11 || x > 11 || y > 0 || y < -23) return 0;
    if (y < -20 && (x < -10 || (x + 10) % 4 >= 2)) return 0;
    return y >= -3 ? stone : cream; });
  for (int tw : {-14, 14}) {
    shape(g, [&](int x, int y) -> Col { int dx = x - tw; if (dx > 4 || dx < -4 || y < -30 || y > 0) return 0; return dx >= 2 || y >= -3 ? stone : cream; });
    shape(g, [&](int x, int y) -> Col { real dx = x + 0.5 - tw; if (y < -42 || y > -31 || fabs(dx) > 1 + (y + 42) * 5 / 12.0) return 0; return dx >= 1 ? C(0xd9527e) : C(0xff85a7); });
    const real b[4] = {(real)(tw - 3), -28, (real)(tw + 3), -20};
    g->stamp([&](int x, int y) -> Col { return pE(x, y, tw, -24, 1.6, 2.4) ? C(0x80c7dc) : 0; }, PK, b);
  }
  shape(g, [](int x, int y) -> Col { return y <= 0 && pE(x, y, 0, -3, 4, 6) ? C(0xa95b2a) : 0; });
  g->seti(2, -4, C(0xffd34e)); box(g, -15, -50, 2, 8, PK);
  shape(g, [&](int x, int y) -> Col { return x >= -13 && x <= -8 && y >= -50 && y <= -47 ? gold ? C(0xffd34e) : C(0xff6b66) : 0; });
  if (gold) shape(g, [](int x, int y) -> Col { if (y < -50 || y > -45 || x < 11 || x > 17) return 0; return y >= -46 || (x >= 13 && x <= 15) ? C(0xffd34e) : 0; });
  return g;
}
static Grid* lighthouse(int f) {
  Grid* g = new Grid(20, 34, 10, 31);
  shape(g, [](int x, int y) -> Col {
    if (y > 0 || y < -21 || fabs(x + 0.5) > 3.5 + (y + 21) * 0.06) return 0;
    return ((y + 21) / 5) % 2 ? x >= 2 ? C(0xdac0a2) : C(0xfff0d8) : x >= 2 ? C(0xce423c) : C(0xff6b59); });
  box(g, -5, -29, 10, 10, PK); box(g, -3, -26, 6, 5, f ? C(0xffe885) : C(0xf4b744)); box(g, -4, -31, 8, 2, PK);
  box(g, -2, -12, 4, 5, PK); box(g, -1, -11, 2, 3, C(0x80c7dc)); return g;
}
static Grid* torii() {
  Grid* g = new Grid(28, 26, 14, 23);
  shape(g, [](int x, int y) -> Col {
    int dx = x < 0 ? -x : x; const Col a = C(0xff6851), b = C(0xcb4032);
    if (y >= -20 && y <= -17 && dx <= 11 - (y >= -18 ? 1 : 0)) return y >= -18 ? b : a;
    if (y >= -13 && y <= -12 && dx <= 8) return a;
    if (y >= -16 && y <= 0 && dx >= 4 && dx <= 6) return y >= -3 || x == 6 ? b : a;
    return 0; });
  return g;
}

// 遠くの景色に見えるように、水の色へ寄せる。輪郭も薄くなり、金魚・お客さん・死体（こい輪郭）が必ず手前に目立つ
static Grid* far(Grid* g) {
  static const int WR = 0x58, WG = 0xc4, WB = 0xb0;
  for (int i = 0; i < g->w * g->h; i++) if (Col c = g->c[i]) {
    const int K = c == PK ? FAR_LINE : FAR_FILL; int r = c >> 16 & 255, q = c >> 8 & 255, b = c & 255;
    g->c[i] = C((uint32_t)((r * (100 - K) + WR * K) / 100) << 16 | (uint32_t)((q * (100 - K) + WG * K) / 100) << 8 | (uint32_t)((b * (100 - K) + WB * K) / 100));
  }
  return g;
}

static int gLv = 0;
void setDecor(int lv) { gLv = lv < 0 ? 0 : lv > DECOR_MAX ? DECOR_MAX : lv; }
int decorLv() { return gLv; }

// 飾りの使い回し：下の色で変わらない（透けない）絵を 1 回だけ描き、横に続くドットのまとまりで覚えて、つぎからは写すだけにする（2026-12-24。答えは同じ）
struct Stamp { struct Run { uint16_t at; uint8_t n; }; std::vector<Run> run; std::vector<pix_t> px; int state = 0; };   // state：0＝まだ 1＝使える 2＝使えない
template <class F> static void stamped(Canvas& ctx, Stamp& s, F draw) {
  const int N = Canvas::W * Canvas::H, FROM = Canvas::W * 136;   // 飾りはぜんぶ 136 行目より下（お城の旗でも 146 行目）。そこだけ調べて、最初の 1 回を軽くする
  if (!s.state) {
    s.state = 2; pix_t* a = (pix_t*)malloc(sizeof(pix_t) * N); pix_t* b = (pix_t*)malloc(sizeof(pix_t) * N);
    if (a && b) {
      const pix_t Z = (pix_t) ~(pix_t)0; for (int i = FROM; i < N; i++) { a[i] = 0; b[i] = Z; }   // 黒と白の上に描いてくらべる。同じ色になった所が、塗った所
      { Canvas c; c.attach(a); draw(c); } { Canvas c; c.attach(b); draw(c); }
      size_t np = 0, nr = 0; bool ok = true;
      auto hit = [&](int i) { return a[i] != 0 || b[i] != Z; };
      for (int i = FROM; i < N; i++) if (hit(i)) { if (a[i] != b[i]) { ok = false; break; } np++; if (i % Canvas::W == 0 || !hit(i - 1)) nr++; }
      if (ok) {
        s.run.reserve(nr); s.px.reserve(np);
        for (int i = FROM; i < N; i++) if (hit(i)) { if (i % Canvas::W == 0 || !hit(i - 1)) s.run.push_back({(uint16_t)i, 0}); s.run.back().n++; s.px.push_back(a[i]); }
        s.state = 1;
      }
    }
    free(a); free(b);
  }
  if (s.state != 1 || !ctx.fb || !ctx.isIdentity() || ctx.hasClip() || ctx.globalAlpha < 1) { draw(ctx); return; }
  const pix_t* q = s.px.data(); for (const auto& r : s.run) { memcpy(ctx.fb + r.at, q, sizeof(pix_t) * r.n); q += r.n; }
}

// 奥の砂の丘：図鑑の飾りはこの上、お客さんにもらった飾りは手前の砂に置いて、重ならないようにする（ユーザーの希望 2026-12-23）
// 左のヒトデ・水草・岩（x < 28）は、ユーザーが「これでいい」と言ったので、丘にかからないようにしてある
static const int HILL = 21;   // もらった飾りの高さ（ふちどりこみで 12）＋奥の列の上げ幅（game_event.cpp の GIFT_UP の最大 8）より高く
static int hillY(int x) { int up = x < 28 ? 0 : x > 41 ? HILL : R(HILL * sin((x - 28) / 14.0 * JS_PI / 2)); return (int)sandY(x) - up; }
static void drawHill(Canvas& to) {
  static Stamp st; stamped(to, st, [](Canvas& ctx) {
  for (int x = 28; x < 160; x++) {
    const int y = hillY(x), b = (int)sandY(x); if (y >= b) continue;
    rectc(ctx, x, y, 1, 1, C(0x77937a)); rectc(ctx, x, y + 1, 1, b - y, C(0xc3bd8e));   // 砂の色を水の色へ寄せたもの（遠くに見えるように）
    if ((x * 7) % 11 < 2) rectc(ctx, x, y + 3 + (x * 5) % 8, 1, 1, C(0xa9ab84));
  } });
}

// 1 貝　2 ヒトデ　3 小石　4 イソギンチャク　5 鳥居　6 お城　7 差しこむ光　8 きらきら　9 灯台　10 虹・金色の旗
// layer：0 光　1 虹　2 ほか全部。背景は 3 回に分けて描くので、重さが 1 コマにかたよらないように 1 つずつ入れる
void drawDecor(Canvas& ctx, real t, int layer) {
  const int lv = gLv; if (!lv) return;
  const int SY = 220, CX = 78; const real al = ctx.globalAlpha; const int f2 = (int)floor(t * 2) & 1;
  if (layer == 0) { if (lv < 7) return;
    const bool fast = ctx.isIdentity() && !ctx.hasClip();
    static const int RAY[4][3] = {{30, 53, 208}, {65, 83, 198}, {105, 116, 201}, {136, 145, 194}};
    for (int r = 0; r < 4; r++) {
      real x0 = RAY[r][0] + R(sin(t * 0.6 + r) * 2), y0 = tankSurfaceY(x0, t) + 1;
      const real glow = 0.15 + 0.03 * sin(t * 1.3 + r);
      for (real y = y0; y < RAY[r][2]; y += 2) {
        real p = (y - y0) / (RAY[r][2] - y0);
        const real a = al * glow * (1 - p * 0.65);
        if (fast) { const int X = (int)R(x0 + (RAY[r][1] - x0) * p), n = 3 + (int)R(p * 3); ctx.hspan((int)y, X, X + n, 0xfff8dc, a); ctx.hspan((int)y + 1, X, X + n, 0xfff8dc, a); }
        else { ctx.globalAlpha = a; rectc(ctx, R(x0 + (RAY[r][1] - x0) * p), y, 3 + R(p * 3), 2, C(0xfff8dc)); }
      }
    }
    ctx.globalAlpha = al; return;
  }
  if (layer == 1) { if (lv < 10) { drawHill(ctx); return; }   // 低い虹。手前のお城と灯台が根もとをかくす
    static const uint32_t RB[6] = {0xff727a, 0xffad50, 0xffe76a, 0x87d978, 0x66c9ff, 0xba9bff};
    ctx.globalAlpha = al * 0.32;
    static uint8_t top[6][117]; static bool made = false;
    if (!made) { made = true; for (int c = 0; c < 6; c++) for (int w = 58 - c * 2, x = -w; x <= w; x++) { real u = (real)x / w; top[c][x + 58] = (uint8_t)(SY - R((66 - c * 2) * sqrt(1 - u * u))); } }
    if (ctx.isIdentity() && !ctx.hasClip()) {   // 横に続くドットをまとめて塗る（たて 1×2 を 700 回塗るのと同じ絵）
      struct Run { uint8_t c, y, x, n; }; static std::vector<Run> run;
      if (run.empty()) for (int c = 0; c < 6; c++) for (int w = 58 - c * 2, y = 0; y < Canvas::H; y++) for (int x = -w; x <= w; x++) {
        const int d = y - (top[c][x + 58] - HILL); if (d != 0 && d != 1) continue;
        if (!run.empty() && run.back().c == c && run.back().y == y && run.back().x + run.back().n == CX + x) run.back().n++; else run.push_back({(uint8_t)c, (uint8_t)y, (uint8_t)(CX + x), 1});
      }
      for (const auto& r : run) ctx.hspan(r.y, r.x, r.x + r.n, RB[r.c], ctx.globalAlpha);
    } else
    for (int c = 0; c < 6; c++) { ctx.setFill(paintOf(C(RB[c]))); for (int w = 58 - c * 2, x = -w; x <= w; x++) ctx.fillRect(CX + x, top[c][x + 58] - HILL, 1, 2); }
    ctx.globalAlpha = al; drawHill(ctx); return;
  }
  if (lv >= 8) {
    static const int GL[6][2] = {{58, 178}, {83, 160}, {104, 186}, {116, 172}, {142, 178}, {128, 190}};
    for (int i = 0; i < 6; i++) if (sin(t * 2 + i * 1.7) > 0.2) { rectc(ctx, GL[i][0] - 1, GL[i][1], 3, 1, C(0xfff1a0)); rectc(ctx, GL[i][0], GL[i][1] - 1, 1, 3, C(0xfff8e8)); }
  }
  // 動かないものはまとめて 1 つ、動くものは 1 コマずつ覚える
  if (lv >= 5) {
    static Stamp st[3]; const int k = lv >= 10 ? 2 : lv >= 6 ? 1 : 0;
    stamped(ctx, st[k], [k](Canvas& c) {
      Grid* g = far(torii()); blit(c, g, 46, hillY(46)); delete g;
      if (k) { g = far(castle(k == 2)); blit(c, g, CX, hillY(CX)); delete g; } });
  }
  if (lv >= 9) {
    if (f2) { ctx.globalAlpha = al * 0.25; for (int q = 0; q < 14; q++) rectc(ctx, 142 - q * 2, SY - HILL - 25 - R(q * 0.4), 2, 2 + R(q * 0.3), C(0xfff6a0)); ctx.globalAlpha = al; }
    static Stamp st[2]; stamped(ctx, st[f2], [f2](Canvas& c) { Grid* g = far(lighthouse(f2)); blit(c, g, 145, hillY(145)); delete g; });
  }
  if (lv >= 4) { static Stamp st[8]; const int f = (int)floor(t * 3) & 7; stamped(ctx, st[f], [f](Canvas& c) { Grid* g = far(anemone(f)); blit(c, g, 114, hillY(114)); delete g; }); }
  static Stamp low[4]; const int k = lv >= 3 ? 3 : lv;
  stamped(ctx, low[k], [k](Canvas& c) {
    static const struct { int x; uint32_t c, d; } P[3] = {{31, 0xffb67a, 0xdb824b}, {61, 0xff919e, 0xd95c72}, {90, 0xffe06a, 0xdeaa3c}};   // 7 個だと砂の上が混むので 3 個
    if (k >= 3) for (int i = 0; i < 3; i++) { Grid* g = far(pebble(P[i].c, P[i].d)); blit(c, g, P[i].x, (i ? hillY(P[i].x) : (int)sandY(P[i].x)) - 3); delete g; }
    if (k >= 2) { Grid* g = far(star()); blit(c, g, 17, sandY(17) - 6); delete g; }
    Grid* g = far(shell()); blit(c, g, 132, hillY(132)); delete g; });
}

}  // namespace kingyo
