// grid.cpp — Grid の縮小（minify）・拡大回転（scale2x×2 → 最近傍）・描画（blit）。sprites.js 213〜505 行の移植
#include "grid.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#ifdef ARDUINO
#include <Arduino.h>
#endif

namespace kingyo {

void freeAssetCaches();   // assets.cpp
static Col* allocCols(size_t n) {
#ifdef ARDUINO
  Col* c = (Col*)ps_calloc(n, sizeof(Col));
  if (!c) c = (Col*)calloc(n, sizeof(Col));
  return c;
#else
  return (Col*)calloc(n, sizeof(Col));
#endif
}

Grid::Grid(int w_, int h_, int ox_, int oy_) : w(w_), h(h_), ox(ox_), oy(oy_) {
  if (w < 1) w = 1;
  if (h < 1) h = 1;
  c = allocCols((size_t)w * h);
  if (!c) { freeAssetCaches(); c = allocCols((size_t)w * h); }   // 足りなければ色ちがいの絵を捨ててもう一度
  if (!c) {   // それでもだめ：こわれたまま描くより、記録して再起動する（本体の起動の行で reset の番号が分かる）
#ifdef ARDUINO
    Serial.printf("OOM grid %dx%d heap=%u psram=%u\n", w, h, (unsigned)ESP.getFreeHeap(), (unsigned)ESP.getFreePsram());
    Serial.flush();
#else
    fprintf(stderr, "OOM grid %dx%d\n", w, h);
#endif
    abort();
  }
  liveBytes += (size_t)w * h * sizeof(Col);
}
size_t Grid::liveBytes = 0;
size_t Grid::derivedBytes = 0;
// 縮小・拡大・回転の写しの置き場の上限（2026-12-20：金魚の大きさや傾きが変わり続けると、元の絵ごとに
// 写しが最大 24 枚ずつたまり、金魚の絵のキャッシュの上限の外で増え続けていた）
#ifndef GRID_DERIVED_BYTES
#ifdef ARDUINO
#define GRID_DERIVED_BYTES (1536u << 10)   // ESP32：1.5MB
#else
#define GRID_DERIVED_BYTES (64u << 20)
#endif
#endif
static std::vector<Grid*> derivedOwners;   // 写しを持っている Grid
static size_t bytesOf(const Grid* g) { return (size_t)g->w * g->h * sizeof(Col); }
static void addDerived(Grid* owner, const Grid* d) {
  Grid::derivedBytes += bytesOf(d);
  if (!owner->derivedListed) { owner->derivedListed = true; derivedOwners.push_back(owner); }
}
// 写しを全部捨てる。blit のいちばん外の呼び出しの頭でだけ呼ぶ（写しを使っている最中には捨てない）
static void dropDerived() {
  std::vector<Grid*> owners; owners.swap(derivedOwners);
  for (Grid* g : owners) { g->derivedListed = false; g->clearCaches(); }
}
Grid::~Grid() {
  clearCaches();
  if (derivedListed) {
    for (size_t i = 0; i < derivedOwners.size(); i++)
      if (derivedOwners[i] == this) { derivedOwners[i] = derivedOwners.back(); derivedOwners.pop_back(); break; }
  }
  liveBytes -= (size_t)w * h * sizeof(Col);
  free(c);
}
void Grid::clearCaches() {
  for (auto& m : mini) { derivedBytes -= bytesOf(m.g); delete m.g; }
  mini.clear();
  for (auto& x : xf) { derivedBytes -= bytesOf(x.g); delete x.g; }
  xf.clear();
  if (up) { derivedBytes -= bytesOf(up); delete up; up = nullptr; }
  if (softG) { derivedBytes -= bytesOf(softG); delete softG; softG = nullptr; }
}
bool gSoftOutline = true;
// 外側の縁（soft 色で、上下左右のどれかが空き）を、近くの体の色を濃くした色にする（1 ドットのままで細く見える）。
// 縁が 2 ドットの厚さの所は外側の 1 本を消して 1 ドットにする。目・口など中の線は空きに触れていないのでそのまま
static inline bool bodyCol(Col q, Col k) {
  if (!q || q == k || (q >> 24) != 255) return false;
  int r = (q >> 16) & 255, gg = (q >> 8) & 255, b = q & 255, mx = r > gg ? (r > b ? r : b) : (gg > b ? gg : b), mn = r < gg ? (r < b ? r : b) : (gg < b ? gg : b);
  return !(mn > 225 || mx < 70);   // 白目・白・黒目は使わない（灰色・黒の縁になる）
}
static Grid* softCopy(Grid* g) {
  if (g->softG) return g->softG;
  Grid* s = new Grid(g->w, g->h, g->ox, g->oy);
  s->K = g->K;
  const int W = g->w, H = g->h; const Col k = g->soft;
  std::vector<Col> c(g->c, g->c + W * H);
  auto at = [&](int x, int y) -> Col { return x < 0 || y < 0 || x >= W || y >= H ? 0 : c[y * W + x]; };
  static const int D4[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
  // 1. 厚い縁をうすく：空きのとなりの縁で、内側が縁・その奥が体なら消す
  std::vector<Col> t = c;
  for (int y = 0; y < H; y++)
    for (int x = 0; x < W; x++) {
      if (c[y * W + x] != k) continue;
      for (auto& d : D4)
        if (!at(x + d[0], y + d[1]) && at(x - d[0], y - d[1]) == k && bodyCol(at(x - 2 * d[0], y - 2 * d[1]), k)) { t[y * W + x] = 0; break; }
    }
  c.swap(t);
  // 2. 外側の縁の色を、近い体の色（2 マス先まで。近いほど重い）を濃くした色に
  for (int i = 0; i < W * H; i++) s->c[i] = c[i];
  for (int y = 0; y < H; y++)
    for (int x = 0; x < W; x++) {
      int i = y * W + x;
      if (c[i] != k) continue;
      if (at(x - 1, y) && at(x + 1, y) && at(x, y - 1) && at(x, y + 1)) continue;   // 空きに触れていない＝中の線
      Col cols[24]; int wt[24], n = 0, bi = -1;
      for (int dy = -2; dy <= 2; dy++)
        for (int dx = -2; dx <= 2; dx++) {
          if (!dx && !dy) continue;
          Col q = at(x + dx, y + dy);
          if (!bodyCol(q, k)) continue;
          int w8 = (dx * dx + dy * dy) <= 2 ? 3 : 1;
          int j = 0; while (j < n && cols[j] != q) j++;
          if (j == n) { cols[n] = q; wt[n] = 0; n++; }
          wt[j] += w8; if (bi < 0 || wt[j] > wt[bi]) bi = j;
        }
      if (bi < 0) continue;
      Col q = cols[bi];
      int r = (q >> 16) & 255, gg = (q >> 8) & 255, b = q & 255;
      s->c[i] = C((uint32_t)(r * 50 / 100) << 16 | (uint32_t)(gg * 50 / 100) << 8 | (uint32_t)(b * 50 / 100));
    }
  // 消した所は空きに
  for (int i = 0; i < W * H; i++) if (!c[i]) s->c[i] = 0;
  g->softG = s;
  addDerived(g, s);
  return s;
}

Grid* art(const char* const* rows, int nrows, const Col* legend) {
  int h = nrows, w = 0;
  for (int i = 0; i < h; i++) { int L = (int)strlen(rows[i]); if (L > w) w = L; }
  Grid* g = new Grid(w, h, w >> 1, h >> 1);
  for (int j = 0; j < h; j++) {
    int L = (int)strlen(rows[j]);
    for (int i = 0; i < L; i++) {
      unsigned char ch = (unsigned char)rows[j][i];
      if (ch != '.' && ch != ' ' && legend[ch]) g->c[j * w + i] = legend[ch];
    }
  }
  return g;
}

Grid* minify(Grid* g, real s) {
  int s20 = iround(s * 20);
  for (auto& m : g->mini) if (m.s20 == s20) return m.g;
  Col K = g->K ? g->K : O_;
  int x0 = (int)floor(-g->ox * s) - 1, x1 = (int)ceil((g->w - g->ox) * s) + 1;
  int y0 = (int)floor(-g->oy * s) - 1, y1 = (int)ceil((g->h - g->oy) * s) + 1;
  Grid* m = new Grid(x1 - x0 + 2, y1 - y0 + 2, -x0 + 1, -y0 + 1);
  Col cols[64]; int cnts[64];
  for (int v = y0; v < y1; v++)
    for (int u = x0; u < x1; u++) {
      int sx0 = (int)floor(u / s), sx1 = (int)floor((u + 1) / s - 1e-6); if (sx1 < sx0) sx1 = sx0;
      int sy0 = (int)floor(v / s), sy1 = (int)floor((v + 1) / s - 1e-6); if (sy1 < sy0) sy1 = sy0;
      int n = 0, nn = 0, nk = 0, ncol = 0, bc = 0, kr = 99;
      Col best = 0, kept = 0; bool sep = false;
      for (int yy = sy0; yy <= sy1; yy++)
        for (int xx = sx0; xx <= sx1; xx++) {
          n++;
          Col c = g->get(xx, yy);
          if (!c) continue;
          nn++;
          if (g->nkeep) { int ki = g->keepIndex(c); if (ki >= 0 && ki < kr) { kr = ki; kept = c; } }
          if (c == K) {
            nk++;
            Col lc = g->get(xx - 1, yy), rc = g->get(xx + 1, yy);
            if (lc == g->keepSep && rc == g->keepSep) sep = true;
            continue;
          }
          int k = 0;
          while (k < ncol && cols[k] != c) k++;
          if (k == ncol) { if (ncol < 64) { cols[ncol] = c; cnts[ncol] = 0; ncol++; } else k = 63; }
          cnts[k]++;
          if (cnts[k] > bc) { bc = cnts[k]; best = c; }
        }
      if (nn * 2 < n) continue;
      Col col = kept ? kept : ((!best || sep || nk > nn * 0.6) ? K : best);
      m->seti(u, v, col);
    }
  int W = m->w, N = m->w * m->h;
  std::vector<Col> c0(m->c, m->c + N);
  for (int i = 0; i < N; i++) {
    if (c0[i]) continue;
    int x = i % W;
    if ((x > 0 && c0[i - 1]) || (x < W - 1 && c0[i + 1]) || (i - W >= 0 && c0[i - W]) || (i + W < N && c0[i + W])) m->c[i] = K;
  }
  m->soft = g->soft;
  g->mini.push_back(Grid::Mini{s20, m});
  addDerived(g, m);
  return m;
}

Grid* scale2x(const Grid* g) {
  int w = g->w, h = g->h, W = w * 2;
  Grid* o = new Grid(W, h * 2, g->ox * 2, g->oy * 2);
  const Col* c = g->c; Col* oc = o->c;
  for (int y = 0; y < h; y++)
    for (int x = 0; x < w; x++) {
      int i = y * w + x; Col P = c[i];
      Col A = y > 0 ? c[i - w] : 0, D = y < h - 1 ? c[i + w] : 0;
      Col L = x > 0 ? c[i - 1] : 0, Rr = x < w - 1 ? c[i + 1] : 0;
      Col e0 = P, e1 = P, e2 = P, e3 = P;
      if (A != D && L != Rr) {
        if (L == A) e0 = L;
        if (A == Rr) e1 = Rr;
        if (L == D) e2 = L;
        if (D == Rr) e3 = Rr;
      }
      int j = (2 * y) * W + 2 * x;
      oc[j] = e0; oc[j + 1] = e1; oc[j + W] = e2; oc[j + W + 1] = e3;
    }
  return o;
}

const int* bbox(Grid* g) {
  if (g->hasBB) return g->bb;
  int x0 = g->w, y0 = g->h, x1 = -1, y1 = -1;
  for (int y = 0; y < g->h; y++)
    for (int x = 0; x < g->w; x++)
      if (g->c[y * g->w + x]) {
        if (x < x0) x0 = x;
        if (x > x1) x1 = x;
        if (y < y0) y0 = y;
        if (y > y1) y1 = y;
      }
  if (x1 < 0) { x0 = y0 = 0; x1 = y1 = -1; }
  g->bb[0] = x0 - g->ox; g->bb[1] = y0 - g->oy; g->bb[2] = x1 + 1 - g->ox; g->bb[3] = y1 + 1 - g->oy;
  g->hasBB = true;
  return g->bb;
}

Grid* crop(const Grid* g, const int* bb) {
  int w = bb[2] - bb[0], h = bb[3] - bb[1];
  if (w < 1) w = 1;
  if (h < 1) h = 1;
  Grid* c = new Grid(w, h, -bb[0], -bb[1]);
  for (int y = 0; y < h; y++)
    for (int x = 0; x < w; x++) c->c[y * w + x] = g->get(x + bb[0], y + bb[1]);
  return c;
}

Grid* xform(Grid* g, int rq, int s20, bool mirror, bool flip, real offx, real offy) {
  uint8_t mf = (mirror ? 1 : 0) | (flip ? 2 : 0);
  if (g->xf.size() > 24) { for (auto& x : g->xf) { Grid::derivedBytes -= bytesOf(x.g); delete x.g; } g->xf.clear(); }
  for (auto& x : g->xf)
    if (x.rq == rq && x.s20 == s20 && x.mf == mf && x.offx == offx && x.offy == offy) return x.g;
  real rot = rq / 256.0 * JS_TAU;
  real s = s20 / 20.0;
  if (s < 0.05) s = 0.05;
  const int* bb = bbox(g);
  if (!g->up) {
    Grid* cr = crop(g, bb);
    Grid* u1 = scale2x(cr);
    g->up = scale2x(u1);
    delete cr; delete u1;
    addDerived(g, g->up);
  }
  Grid* up = g->up;
  real cs = cos(rot), sn = sin(rot);
  real minx = 1e9, miny = 1e9, maxx = -1e9, maxy = -1e9;
  real pts[4][2] = {{(real)bb[0], (real)bb[1]}, {(real)bb[2], (real)bb[1]}, {(real)bb[0], (real)bb[3]}, {(real)bb[2], (real)bb[3]}};
  for (int k = 0; k < 4; k++) {
    real ux = pts[k][0] - offx, uy = pts[k][1] - offy;
    if (mirror) ux = -ux;
    if (flip) uy = -uy;
    ux *= s; uy *= s;
    real X = cs * ux - sn * uy, Y = sn * ux + cs * uy;
    if (X < minx) minx = X;
    if (X > maxx) maxx = X;
    if (Y < miny) miny = Y;
    if (Y > maxy) maxy = Y;
  }
  int X0 = (int)floor(minx) - 1, Y0 = (int)floor(miny) - 1, X1 = (int)ceil(maxx) + 1, Y1 = (int)ceil(maxy) + 1;
  Grid* out = new Grid(X1 - X0, Y1 - Y0, -X0, -Y0);
  Col* oc = out->c; int W = out->w;
  int uw = up->w, uh = up->h, uox = up->ox, uoy = up->oy; const Col* uc = up->c;
  real k4 = 4 / s;
  for (int oy = Y0; oy < Y1; oy++) {
    real py = oy + 0.5;
    for (int ox = X0; ox < X1; ox++) {
      real px = ox + 0.5;
      real ux2 = (cs * px + sn * py) * k4, uy2 = (-sn * px + cs * py) * k4;
      int sx = (int)floor(offx * 4 + (mirror ? -ux2 : ux2)) + uox;
      int sy = (int)floor(offy * 4 + (flip ? -uy2 : uy2)) + uoy;
      if (sx < 0 || sy < 0 || sx >= uw || sy >= uh) continue;
      Col c = uc[sy * uw + sx];
      if (c) oc[(oy - Y0) * W + (ox - X0)] = c;
    }
  }
  g->xf.push_back(Grid::Xf{rq, s20, mf, offx, offy, out});
  out->soft = g->soft;
  addDerived(g, out);
  return out;
}

static int blitDepth = 0;
static void blitIn(Canvas& ctx, Grid* g, real cx, real cy, const BlitOpt& o);
void blit(Canvas& ctx, Grid* g, real cx, real cy, const BlitOpt& o) {
  if (blitDepth == 0 && Grid::derivedBytes > GRID_DERIVED_BYTES) dropDerived();
  blitDepth++;
  blitIn(ctx, g, cx, cy, o);
  blitDepth--;
}
static void blitIn(Canvas& ctx, Grid* g, real cx, real cy, const BlitOpt& o) {
  real s0 = o.scale ? o.scale : 1, rot0 = o.rot;
  if (s0 < 1 && !rot0) {
    real sc = jround(s0 * 20) / 20;
    BlitOpt q; q.mirror = o.mirror; q.flip = o.flip; q.offx = jround(o.offx * sc); q.offy = jround(o.offy * sc);
    blit(ctx, minify(g, sc), cx, cy, q);
    return;
  }
  bool mirror = o.mirror, flip = o.flip;
  real offx = o.offx, offy = o.offy;
  cx = jround(cx); cy = jround(cy);
  if (rot0 || s0 != 1) {
    real TAU = JS_TAU;
    int rq = (int)jround(fmod(fmod(rot0, TAU) + TAU, TAU) / TAU * 256) % 256;
    real sq = jmax(0.05, jround(s0 * 20) / 20);
    if (rq == 0 && sq == 1) {
      BlitOpt q; q.mirror = mirror; q.flip = flip; q.offx = offx; q.offy = offy;
      blit(ctx, g, cx, cy, q);
      return;
    }
    g = xform(g, rq, iround(sq * 20), mirror, flip, offx, offy);
    mirror = flip = false; offx = offy = 0;
  }
  // 変換が整数の平行移動だけなら（ほとんどの場合）、rectc→fillRect を通さず 1 行ずつ直接塗る（答えは同じ。速さのため）
  if (g->soft && gSoftOutline) g = softCopy(g);
  int tx = 0, ty = 0; const bool fast = ctx.intOffset(tx, ty);
  const real ga = ctx.globalAlpha;
  for (int y = 0; y < g->h; y++) {
    int ly = y - g->oy;
    real sy = flip ? -ly - 1 + 2 * offy : ly;
    Col run = 0; int rs = 0, row = y * g->w;
    int Y = fast ? toInt32(cy + sy - offy) + ty : 0;
    if (fast && (Y < 0 || Y >= Canvas::H)) continue;   // 画面の外の行は塗るものがない
    for (int x = 0; x <= g->w; x++) {
      Col col = x < g->w ? g->c[row + x] : 0;
      if (col != run) {
        if (run) {
          int lx0 = rs - g->ox, lx1 = x - 1 - g->ox;
          real a = mirror ? -lx1 - 1 + 2 * offx : lx0;
          if (fast) {
            real al = paintOf(run).a * ga;
            if (al > 0) { int X = toInt32(cx + a - offx) + tx; ctx.hspan(Y, X, X + (x - rs), run & 0xffffff, al); }
          } else rectc(ctx, cx + a - offx, cy + sy - offy, x - rs, 1, run);
        }
        run = col; rs = x;
      }
    }
  }
}

}  // namespace kingyo
