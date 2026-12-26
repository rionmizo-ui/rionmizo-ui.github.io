// die_props.cpp — 死に際で使う小物（sprites.js：SOUL / drawSoul 2019〜2049行、addBump 4849行）
#include "spr.h"
#include "sprites.h"

#include <algorithm>
#include <vector>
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


// ---------- 天使の羽・光る輪（sprites.js 1977〜2017行） ----------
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
  // 形は大きさだけで決まるので、作った点を取っておく（大きさのちがうひびが同時に出ても作り直さないよう 4 つまで）
  typedef std::vector<std::pair<int, int>> Pts;
  struct Crack { real size = 0; Pts shadow, white; }; static Crack memo[4]; static int nextSlot = 0;
  Crack* k = nullptr;
  for (auto& m : memo) if (m.size == size) k = &m;
  if (!k) {
  k = &memo[nextSlot]; nextSlot = (nextSlot + 1) % 4; k->size = size;
  Pts pts;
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
  // 同じ所の白は 1 回だけ。白で上から隠れる影は描かない（見た目は同じで、描く数が減る）
  k->white = pts; std::sort(k->white.begin(), k->white.end(), [](auto& a, auto& b) { return a.second != b.second ? a.second < b.second : a.first < b.first; });
  k->white.erase(std::unique(k->white.begin(), k->white.end()), k->white.end());
  k->shadow.clear();
  for (auto& q : pts) { std::pair<int, int> s(q.first + 1, q.second + 1); if (!std::binary_search(k->white.begin(), k->white.end(), s, [](auto& a, auto& b) { return a.second != b.second ? a.second < b.second : a.first < b.first; })) k->shadow.push_back(s); }
  }
  ctx.setFill(RGBA(20, 60, 70, 0.35)); for (auto& q : k->shadow) ctx.fillRect(x + q.first, y + q.second, 1, 1);
  ctx.setFill(paintOf(C(0xffffff))); for (auto& q : k->white) ctx.fillRect(x + q.first, y + q.second, 1, 1);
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
