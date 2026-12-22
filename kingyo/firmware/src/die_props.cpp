// die_props.cpp — 死に際で使う小物（sprites.js：SOUL / drawSoul 2019〜2049行、addBump 4849行）
#include "spr.h"
#include "sprites.h"

namespace kingyo {

static Grid* SOUL(int fr) {
  static Grid* G[4] = {nullptr, nullptr, nullptr, nullptr};
  if (G[fr]) return G[fr];
  Grid* g = new Grid(44, 30, 24, 15); real ph = fr / 4.0 * JS_PI * 2;
  const Col Wc = C(0xffffff), Wd = C(0xdff2fa), Ok = C(0x8ab8d0);
  g->stamp([&](int x, int y) -> Col {
    real px = x + 0.5, py = y + 0.5;
    real hx = px - 5, hy = py; if (hx * hx + hy * hy <= 44) return hy > 2.5 ? Wd : Wc;
    if (px < 5 && px > -16) {
      real k = (5 - px) / 21, yc = sin(k * 6 + ph) * 2.4 * k, hw = 6.6 * pow(1 - k, 0.8);
      if (fabs(py - yc) <= hw) return (py - yc) > hw * 0.4 ? Wd : Wc;
    }
    real tx = px + 17, ty = py - sin(6 + ph) * 2.4; if (tx * tx + ty * ty <= 2.2) return Wd;
    if (px > 0 && px < 4 && py < -5 && py > -9 + fabs(px - 2) * 0.8) return Wc;
    return 0;
  }, Ok);
  const Col E2 = C(0x5a7a90);
  const int EY[2][2] = {{3, -2}, {8, -2}};
  for (auto& e : EY) { g->set(e[0] - 1, e[1], E2); g->set(e[0], e[1] + 1, E2); g->set(e[0] + 1, e[1] + 1, E2); g->set(e[0] + 2, e[1], E2); }
  g->set(10, 3, E2); g->set(11, 3, E2); g->set(10, 4, E2); g->set(11, 4, E2);
  g->set(3, 2, C(0xffc8d0)); g->set(4, 2, C(0xffc8d0));
  g->K = Ok; g->keep[0] = E2; g->nkeep = 1;
  return G[fr] = g;
}
void drawSoul(Canvas& ctx, real x, real y, real t, real s) {
  if (!std::isfinite(t)) t = 0; if (!s) s = 1;
  real a0 = ctx.globalAlpha; int fr = (int)floor(t * 4) & 3;
  real px = R(x + sin(t * 1.3) * 2 * s), py = R(y + sin(t * 2.2) * 2 * s);
  ctx.globalAlpha = a0 * 0.5;
  for (int i = 0; i < 5; i++) {
    real ph = fmod(t * 0.8 + i / 5.0, 1.0);
    real cx = px - (18 + ph * 10) * s, cy = py + sin(ph * 6 + i) * 3 * s - ph * 4 * s;
    ellipse(ctx, R(cx), R(cy), std::max(0.6, (2.2 - ph * 1.6) * s), std::max(0.6, (2.2 - ph * 1.6) * s), C(0xffffff));
  }
  ctx.globalAlpha = a0 * 0.72;
  BlitOpt bo; bo.scale = s; blit(ctx, SOUL(fr), px, py, bo);
  ctx.globalAlpha = a0;
}

Grid* addBump(Grid* g0, const Stage& S, bool isFront, real offx, real qx) {
  Grid* g = new Grid(g0->w, g0->h + 8, g0->ox, g0->oy + 8);
  for (int i = 0; i < g0->w * g0->h; i++) if (g0->c[i]) g->c[i + 8 * g0->w] = g0->c[i];
  g->K = g0->K; g->keep[0] = g0->keep[0]; g->keep[1] = g0->keep[1]; g->nkeep = g0->nkeep; g->keepSep = g0->keepSep;
  int hx = isFront ? 1 : (int)R(offx + (S.cx + S.rx * 0.2 - offx) * qx);
  int ty = -g->oy; while (ty < g->h - g->oy && !g->get(hx, ty)) ty++;
  real cy = ty + 1;
  real box[4] = {(real)hx - 6, cy - 7, (real)hx + 6, cy + 1};
  g->stamp([&](int x, int y) -> Col {
    real dx = x + 0.5 - (hx + 0.5), dy = y + 0.5 - cy;
    if (dy > 0.5 || dx * dx / 16 + dy * dy / 20 > 1) return 0;
    return (dx < 0 && dy < -1.5 && dx > -2.6) ? C(0xe8a090) : (dy < -2 ? C(0xc8645a) : C(0xa8443e));
  }, g->K, box);
  g->set(hx - 1, cy - 3, C(0xffffff));
  return g;
}

// ---------- 天使の羽・光る輪（sprites.js 1977〜2017行） ----------
static Grid* WING() {
  static Grid* g = nullptr;
  if (!g) g = artL({"oo..........", "oWoo........", "oWWWoo......", ".oWWWWoo....", ".oWsWWWWoo..", "..oWWsWWWWo.", "..oWsWWsWWWo", "...oWWsWWWWo", "....ooWWsWWo", "......ooWWo.", "........oo.."},
    Legend()('o', C(0x5a7a8a))('W', C(0xffffff))('s', C(0xcfdde6)));
  return g;
}
static const real WINGF[6] = {0, 0.25, 0.5, 0.3, 0.05, -0.2};
void drawWings(Canvas& ctx, real x, real y, const Opts& o, real sc, const Stage& S, real t, bool front, real fx, real fy, bool mirror) {
  if (!std::isfinite(t)) t = 0;
  int fi = (int)floor(t * 12) % 6; if (fi < 0) fi += 6;
  real flap = WINGF[fi], s = sc * 1.7, a0 = ctx.globalAlpha;
  if (front) {
    BlitOpt b1; b1.rot = -flap; b1.offx = 5; b1.offy = 4; b1.scale = s;
    blit(ctx, WING(), R(x - (S.ry * 0.9) * sc), R(y - 2 * sc), b1);
    BlitOpt b2; b2.rot = flap; b2.offx = 5; b2.offy = 4; b2.scale = s; b2.mirror = true;
    blit(ctx, WING(), R(x + (S.ry * 0.9) * sc), R(y - 2 * sc), b2);
    return;
  }
  int dir = mirror ? -1 : 1; bool flip = o.b(F_flip);
  real rx = x + dir * ((S.cx - 2) - S.vc) * sc * fx, ry = y + (flip ? 1 : -1) * (S.ry + 1) * sc;
  ctx.globalAlpha = a0 * 0.75;
  BlitOpt b1; b1.rot = dir * (flap - 0.25); b1.offx = 5; b1.offy = 4; b1.scale = s * 0.9; b1.mirror = dir < 0; b1.flip = flip;
  blit(ctx, WING(), R(rx + dir * 5 * sc), R(ry), b1);
  ctx.globalAlpha = a0;
  BlitOpt b2; b2.rot = dir * (flap - 0.85); b2.offx = 5; b2.offy = 4; b2.scale = s; b2.mirror = dir < 0; b2.flip = flip;
  blit(ctx, WING(), R(rx), R(ry), b2);
}
void drawHalo(Canvas& ctx, real x, real y, real s, real t) {
  if (!std::isfinite(t)) t = 0;
  x = R(x); y = R(y + sin(t * 3) * 1.2);
  real rx = std::max(4.0, 6.5 * s), ry = std::max(1.6, 2.2 * s);
  ellipseP(ctx, x, y, rx + 3, ry + 2.5, RGBA(255, 240, 140, 0.22));
  for (int dy = -(int)ceil(ry) - 1; dy <= (int)ceil(ry) + 1; dy++) for (int dx = -(int)ceil(rx) - 1; dx <= (int)ceil(rx) + 1; dx++) {
    real ax = (dx + 0.5) / (rx + 1), ay = (dy + 0.5) / (ry + 1), e1 = ax * ax + ay * ay;
    if (e1 > 1) continue;
    real bx = (dx + 0.5) / (rx - 1.6), by = (dy + 0.5) / std::max(0.6, ry - 1.1);
    if (bx * bx + by * by <= 1) continue;
    rectc(ctx, x + dx, y + dy, 1, 1, e1 > 0.72 ? C(0xb88a10) : dy < 0 ? C(0xfff6b0) : C(0xffe14a));
  }
}
// ---------- 蝶・ハエ（2079〜2089行） ----------
void drawButterfly(Canvas& ctx, real x, real y, real t) {
  x = R(x); y = R(y); int f = (int)floor(t * 10) & 1;
  const Col P = C(0xff8ac0), Yc = C(0xffd84a), Dk = C(0xc03a7a), Bd = C(0x3a2a40);
  if (f) { rectc(ctx, x - 3, y - 2, 3, 2, P); rectc(ctx, x + 1, y - 2, 3, 2, P); rectc(ctx, x - 2, y, 2, 2, Yc); rectc(ctx, x + 1, y, 2, 2, Yc); rectc(ctx, x - 3, y - 2, 1, 1, Dk); rectc(ctx, x + 3, y - 2, 1, 1, Dk); }
  else { rectc(ctx, x - 1, y - 3, 1, 3, P); rectc(ctx, x + 1, y - 3, 1, 3, P); }
  rectc(ctx, x, y - 2, 1, 4, Bd); rectc(ctx, x - 1, y - 3, 1, 1, Bd); rectc(ctx, x + 1, y - 3, 1, 1, Bd);
}
void drawFly(Canvas& ctx, real x, real y, real t) {
  x = R(x); y = R(y); int f = (int)floor(t * 16) & 1;
  rectc(ctx, x - 1, y, 3, 2, C(0x2a2a30)); rectc(ctx, x + 2, y, 1, 1, C(0xc83a3a));
  rectp(ctx, x - (f ? 2 : 1), y - 2, 2, 2, RGBA(230, 250, 255, 0.85)); rectp(ctx, x + 1, y - (f ? 2 : 1), 2, 2, RGBA(230, 250, 255, 0.85));
}
// ---------- ガラスのひび（2052行） ----------
void drawCrack(Canvas& ctx, real x, real y, real size) {
  if (!size) size = 1; x = R(x); y = R(y);
  static std::vector<std::pair<int, int>> pts; static real made = 0;   // 形は大きさだけで決まるので、同じ大きさの間は使い回す（毎コマ計算し直すと重い）
  if (made != size) { pts.clear(); made = size;
  auto ray = [&](real a, real L, int seed) {
    for (int d = 1; d <= L; d++) {
      real jit = (hash(seed * 13 + (d >> 2), 5) - 0.5) * 1.6;
      pts.push_back({(int)R(cos(a) * d - sin(a) * jit), (int)R(sin(a) * d + cos(a) * jit)});
    }
  };
  for (int i = 0; i < 8; i++) {
    real a = i / 8.0 * JS_PI * 2 + hash(i, 7) * 0.5, L = (7 + hash(i, 3) * 9) * size;
    ray(a, L, i);
    real b0 = L * 0.5, bx = cos(a) * b0, by = sin(a) * b0, a2 = a + (hash(i, 11) > 0.5 ? 0.7 : -0.7);
    for (int d = 1; d <= L * 0.4; d++) pts.push_back({(int)R(bx + cos(a2) * d), (int)R(by + sin(a2) * d)});
  }
  for (int i = 0; i < 48; i++) { if (hash(i, 9) < 0.3) continue; real an = i / 48.0 * JS_PI * 2, rr = 4.5 * size * (1 + 0.15 * hash(i, 2)); pts.push_back({(int)R(cos(an) * rr), (int)R(sin(an) * rr)}); }
  }
  for (auto& q : pts) rectp(ctx, x + q.first + 1, y + q.second + 1, 1, 1, RGBA(20, 60, 70, 0.35));
  for (auto& q : pts) rectc(ctx, x + q.first, y + q.second, 1, 1, C(0xffffff));
  rectc(ctx, x - 1, y - 1, 3, 3, C(0xdff8ff)); rectc(ctx, x, y, 1, 1, C(0xffffff));
}
// ---------- ガラスに刺さった：頭から前を消す（1893行） ----------
void stuckCut(Grid* g, const Stage& S, const Pal* p, Col K) {
  int cut = (int)(S.cx - 1), Ry = (int)ceil(S.ry) + 9;
  for (int y = -g->oy; y < g->h - g->oy; y++) for (int x = cut; x < g->w - g->ox; x++) g->set(x, y, 0);
  for (int y = -Ry; y <= Ry; y++) {
    Col c = g->get(cut - 1, y);
    if (c && c != K) g->set(cut - 1, y, p->D);
    Col c2 = g->get(cut - 2, y);
    if (c && c != K && c2 && c2 != K && (y & 1)) g->set(cut - 2, y, p->D);
    g->set(cut, y, (y & 3) == 1 ? C(0xdff8ff) : C(0xffffff)); g->set(cut + 1, y, CA(200, 240, 255, 0.6));
  }
  g->hasBB = false;
}

}  // namespace kingyo
