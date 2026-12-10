// die_body.cpp — 死に際の体（sprites.js：stampTail 1696・pathSamples 1715・tube 1745・buildKnot 1797・buildFlat 1847行）
#include "spr.h"
#include "sprites.h"
#include <map>
#include <string>

namespace kingyo {

// 尾びれ（buildFish と同じ形）を付け根 (tb, ty) から左へ
static void stampTail(Grid* g, double tb, double ty, double tl, double hp, double pht, const Pal* p, Col K) {
  double dL = tl * 0.6, yL = tl * 0.36 * (1 + 0.07 * sin(pht + 1)), rL = tl * 0.41 * (1 + 0.05 * sin(pht)), hp0 = hp + 0.3;
  double box[4] = {tb - tl - 4, ty - tl - 6, tb + 2, ty + tl + 6};
  g->stamp([&](int x, int y) -> Col {
    double d = tb - (x + 0.5); if (d < -1.5 || d > tl + 2) return 0;
    double k = std::max(0.0, d) / tl, wv = sin(pht - k * 2.4) * 2.0 * k * k, yy = y + 0.5 - ty - wv;
    bool ins = false;
    if (d <= dL) { double hw = hp0 + (yL + rL * 0.62 - hp0) * pow(std::max(0.0, d) / dL, 0.9); ins = fabs(yy) <= hw; }
    if (!ins) { double ex = d - dL, e1 = yy - yL, e2 = yy + yL; ins = ex * ex + e1 * e1 <= rL * rL || ex * ex + e2 * e2 <= rL * rL; }
    if (!ins) return 0;
    if (d < 1.5) return p->B;
    double a = atan2(yy, d + 2) * 6 / JS_PI + 20;
    if (d > 3 && fmod(a, 1.0) < 0.28) return p->L;
    return p->F;
  }, K, box);
}

struct PS { double x, y, s, tx, ty, nx, ny, f, r, z; };
static std::vector<PS> pathSamples(const double (*ctrl)[2], int n, double step) {
  std::vector<PS> pts;
  for (int i = 0; i < n - 1; i++) {
    const double *p0 = ctrl[std::max(0, i - 1)], *p1 = ctrl[i], *p2 = ctrl[i + 1], *p3 = ctrl[std::min(n - 1, i + 2)];
    double len = sqrt((p2[0] - p1[0]) * (p2[0] - p1[0]) + (p2[1] - p1[1]) * (p2[1] - p1[1]));
    int m = std::max(2, (int)ceil(len / step));
    for (int j = 0; j < m; j++) {
      double t = (double)j / m, t2 = t * t, t3 = t2 * t;
      PS q = {};
      q.x = 0.5 * (2 * p1[0] + (-p0[0] + p2[0]) * t + (2 * p0[0] - 5 * p1[0] + 4 * p2[0] - p3[0]) * t2 + (-p0[0] + 3 * p1[0] - 3 * p2[0] + p3[0]) * t3);
      q.y = 0.5 * (2 * p1[1] + (-p0[1] + p2[1]) * t + (2 * p0[1] - 5 * p1[1] + 4 * p2[1] - p3[1]) * t2 + (-p0[1] + 3 * p1[1] - 3 * p2[1] + p3[1]) * t3);
      pts.push_back(q);
    }
  }
  PS last = {}; last.x = ctrl[n - 1][0]; last.y = ctrl[n - 1][1]; pts.push_back(last);
  double s = 0;
  for (size_t i = 0; i < pts.size(); i++) {
    if (i) { double ddx = pts[i].x - pts[i - 1].x, ddy = pts[i].y - pts[i - 1].y; s += sqrt(ddx * ddx + ddy * ddy); }
    pts[i].s = s;
  }
  int N = (int)pts.size();
  for (int i = 0; i < N; i++) {
    const PS &a = pts[std::max(0, i - 1)], &b = pts[std::min(N - 1, i + 1)];
    double tx = b.x - a.x, ty = b.y - a.y, tl = sqrt(tx * tx + ty * ty); if (!tl) tl = 1;
    tx /= tl; ty /= tl;
    double nx = ty, ny = -tx; if (ny > 0 || (ny == 0 && nx < 0)) { nx = -nx; ny = -ny; }
    pts[i].tx = tx; pts[i].ty = ty; pts[i].nx = nx; pts[i].ny = ny; pts[i].f = pts[i].s / (s ? s : 1);
  }
  return pts;
}

// 太さのある管を描く（重なりは z、つなぎ目の縁は K）
template <class CF> static void tube(Grid* g, const std::vector<PS>& pts, CF colFn, Col K, double thr, Col shade) {
  int W = g->w, H = g->h, N = W * H;
  std::vector<float> bz(N, -1e9f), bd(N, 0.f); std::vector<int> bi(N, -1);
  for (int i = 0; i < (int)pts.size(); i++) {
    const PS& q = pts[i]; double r = q.r, z = q.z; int rc = (int)ceil(r) + 1, x0 = (int)floor(q.x), y0 = (int)floor(q.y);
    for (int dy = -rc; dy <= rc; dy++) for (int dx = -rc; dx <= rc; dx++) {
      int px = x0 + dx, py = y0 + dy; double ex = px + 0.5 - q.x, ey = py + 0.5 - q.y, d2 = ex * ex + ey * ey;
      if (d2 > r * r) continue;
      int gx = px + g->ox, gy = py + g->oy; if (gx < 0 || gy < 0 || gx >= W || gy >= H) continue;
      int k = gy * W + gx;
      if (z > (double)bz[k] + 1e-6 || (z > (double)bz[k] - 1e-6 && d2 < (double)bd[k])) { bz[k] = (float)z; bd[k] = (float)d2; bi[k] = i; }
    }
  }
  std::vector<Col> out(N, 0);
  for (int k = 0; k < N; k++) {
    if (bi[k] < 0) continue;
    const PS& q2 = pts[bi[k]]; int lx = (k % W) - g->ox, ly = (k / W) - g->oy;
    double v = ((lx + 0.5 - q2.x) * q2.nx + (ly + 0.5 - q2.y) * q2.ny) / q2.r;
    out[k] = colFn(v, q2);
  }
  for (int k = 0; k < N; k++) {
    if (bi[k] < 0) continue;
    int x = k % W; double sA = pts[bi[k]].s; double zA = bz[k]; int nb[4] = {x > 0 ? k - 1 : -1, x < W - 1 ? k + 1 : -1, k - W, k + W};
    for (int j = 0; j < 4; j++) {
      int m = nb[j]; if (m < 0 || m >= N || bi[m] < 0) continue;
      double sB = pts[bi[m]].s;
      if (fabs(sA - sB) > thr && (zA < (double)bz[m] - 1e-6 || (fabs(zA - (double)bz[m]) < 1e-6 && sA < sB))) { out[k] = K; break; }
    }
  }
  if (shade) {
    std::vector<Col> sh = out;
    for (int k = 0; k < N; k++) {
      if (bi[k] < 0 || out[k] != K) continue;
      double sk = pts[bi[k]].s;
      for (int d2y = -2; d2y <= 2; d2y++) for (int d2x = -2; d2x <= 2; d2x++) {
        int mm = k + d2y * W + d2x; if (mm < 0 || mm >= N || bi[mm] < 0 || out[mm] == K) continue;
        if (fabs(pts[bi[mm]].s - sk) < thr && bz[mm] < 0.5f) sh[mm] = shade;
      }
    }
    out = sh;
  }
  for (int k = 0; k < N; k++) {
    if (bi[k] >= 0) { g->c[k] = out[k]; continue; }
    int x2 = k % W;
    if ((x2 > 0 && bi[k - 1] >= 0) || (x2 < W - 1 && bi[k + 1] >= 0) || (k >= W && bi[k - W] >= 0) || (k + W < N && bi[k + W] >= 0)) g->c[k] = K;
  }
  g->hasBB = false;
}

// ---- 結んじゃった：胴がひと結び ----
struct KnotBody { Grid* g; double hx, hy; };
static KnotBody buildKnotBody(const Pal* p, Col K, int frame, const Stage& S, int tframe) {
  Grid* g = new Grid(100, 80, 50, 40);
  double ph = frame / 8.0 * JS_PI * 2, pht = (tframe < 0 ? frame : tframe) / 8.0 * JS_PI * 2;
  g->K = K;
  double k0 = S.ry / 10.3;
  static const double ctrl[13][2] = {{-20, 6}, {-11, 6}, {-3, 4}, {5, -2}, {8, -9}, {3, -15}, {-4, -14}, {-8, -8}, {-6, -1}, {0, 4}, {8, 7}, {15, 6}, {22, 3}};
  std::vector<PS> pts = pathSamples(ctrl, 13, 0.5);
  double rb = 4.3 * k0, rh = S.ry * 0.84;
  for (auto& q : pts) {
    double f = q.f;
    q.r = f < 0.07 ? 2.8 + (rb - 2.8) * f / 0.07 : f > 0.84 ? rb + (rh - rb) * std::min(1.0, pow((f - 0.84) / 0.14, 0.7)) : rb;
    q.z = (f > 0.66 && f < 0.92) ? 1 : 0;
  }
  stampTail(g, -19, 6, S.tl * 0.85, 2.6, pht, p, K);
  double dw = sin(ph) * 1;
  Pt dors[4] = {{6, -16}, {4 + dw, -22}, {-1 + dw, -23}, {-5, -17}};
  { double b[4] = {-8, -26, 9, -12}; g->stamp([&](int x, int y) -> Col { return inPoly(x + 0.5, y + 0.5, dors, 4) ? ((((x - y + 60) % 3) == 0) ? p->L : p->F) : 0; }, K, b); }
  tube(g, pts, [&](double v, const PS& q) -> Col {
    if (v > 0.66) return p->D;
    if (v < -0.32) return p->P;
    if (v > 0.18 && v < 0.44 && (((int)q.s) % 7) < 3) return p->L;
    return p->B;
  }, K, 12, p->D);
  { double b[4] = {8, 9, 18, 15}; g->stamp([&](int x, int y) -> Col { double dx = x + 0.5 - 13, dy = y + 0.5 - 12; return dx * dx / 7 + dy * dy / 3 <= 1 ? p->F : 0; }, K, b); }
  thicken(g, K);
  const PS& hq = pts.back();
  g->set(-2, -3, p->D); g->set(-1, -2, p->D); g->set(2, 8, p->D); g->set(3, 9, p->D);
  return {g, hq.x, hq.y};
}
static std::map<std::string, KnotBody> knotBody;
Grid* buildKnot(const Opts& o, int frame, const Stage& S, int tframe) {
  const Pal* p = palOf(o); Col K = p->K;
  char key[160]; snprintf(key, sizeof key, "%x|%x|%x|%x|%x|%x|%.17g|%.17g|%d|%d", p->B, p->D, p->L, p->P, p->F, K, S.ry, S.tl, frame, tframe);
  auto it = knotBody.find(key);
  if (it == knotBody.end()) {
    if (knotBody.size() > 12) { for (auto& e : knotBody) delete e.second.g; knotBody.clear(); }
    it = knotBody.emplace(key, buildKnotBody(p, K, frame, S, tframe)).first;
  }
  const KnotBody& B = it->second; Grid* g0 = B.g;
  Grid* g = new Grid(g0->w, g0->h, g0->ox, g0->oy); memcpy(g->c, g0->c, sizeof(Col) * g0->w * g0->h);
  g->K = K; g->keep[0] = PUPIL; g->nkeep = 1; g->keepSep = p->W;
  double rh = S.ry * 0.84, hx = B.hx, hy = B.hy, er = S.er;
  double ex1 = R(hx + rh - er + 0.6);
  Eyes E = {}; E.ex1 = ex1; E.ex2 = ex1 - R(2 * er + 0.36 * rh); E.ey = R(hy - rh * 0.4); E.r = er; E.front = R(hx + rh); E.ey2 = E.ey + 1; E.hasEy2 = true;
  gillLine(g, E.ex2 - er - 2.2, E.ey2 - 0.5, R(hy + rh * 0.5), p, K);
  drawEyesOnGrid(g, o, p, E, false);
  putMouth(g, mouthOf(o), R(hx + rh * 0.44), R(hy + rh * 0.26) + 1, false, p, K, false);
  return g;
}

// ---- ぺらぺら：正面顔を横に平たくしたステッカー ----
Grid* buildFlat(const Opts& o, const Stage& S) {
  const Pal* p = palOf(o);
  Opts of = o; of.setb(F_flat, false).setb(F_front, true);
  Grid* g0 = buildFront(of, 0, S, 0);
  for (int i = 0; i < g0->w * g0->h; i++) if (g0->c[i] == p->D) g0->c[i] = p->B;
  double er = S.er * 1.02; int esp = (int)R(er + 0.4), eyy = (int)R(-S.ry * 0.3); Col K0 = g0->K;
  for (int ex : {esp, -esp}) for (int yy = eyy - 7; yy <= eyy + 7; yy++) for (int xx = ex - 7; xx <= ex + 7; xx++) {
    double dx = xx + 0.5 - ex, dy = yy + 0.5 - eyy; Col c = g0->get(xx, yy);
    if (c && dx * dx + dy * dy <= (er + 1.6) * (er + 1.6)) g0->set(xx, yy, c == K0 && dx * dx + dy * dy > (er + 1) * (er + 1) ? K0 : p->B);
  }
  g0->hasBB = false;
  Grid* sq = squeeze(g0, 1.6, 0.85, 0, 0);
  delete g0;
  sq->hasBB = false;
  const char* eyes = o.b(F_eyes) ? o.str(F_eyes) : "x"; if (!eyes) eyes = "x";
  for (int ex : {esp, -esp}) drawEye(sq, R(ex * 1.6), R(eyy * 0.85), er, eyes, p, "fc", false);
  sq->hasBB = false;
  const int* bbp = bbox(sq); int bb[4] = {bbp[0], bbp[1], bbp[2], bbp[3]};
  Grid* g = new Grid(bb[2] - bb[0] + 10, bb[3] - bb[1] + 10, -bb[0] + 5, -bb[1] + 5);
  for (int y = bb[1]; y < bb[3]; y++) for (int x = bb[0]; x < bb[2]; x++) { Col c = sq->get(x, y); if (c) g->set(x, y, c); }
  delete sq;
  const Col WH = C(0xffffff), ED = C(0x8aaab4), FL = C(0xe4ecee);
  int Wd = g->w, NN = g->w * g->h;
  std::vector<Col> c0(NN);
  for (int pass = 0; pass < 2; pass++) {
    memcpy(c0.data(), g->c, sizeof(Col) * NN);
    for (int k = 0; k < NN; k++) {
      if (c0[k]) continue;
      int xx = k % Wd; bool hit = false;
      for (int dy = -1; dy <= 1 && !hit; dy++) for (int dx = -1; dx <= 1; dx++) {
        if (xx + dx < 0 || xx + dx >= Wd) continue;
        int m = k + dy * Wd + dx; if (m >= 0 && m < NN && c0[m]) { hit = true; break; }
      }
      if (hit) g->c[k] = WH;
    }
  }
  memcpy(c0.data(), g->c, sizeof(Col) * NN);
  for (int k2 = 0; k2 < NN; k2++) {
    if (c0[k2]) continue;
    int x1 = k2 % Wd;
    if ((x1 > 0 && c0[k2 - 1]) || (x1 < Wd - 1 && c0[k2 + 1]) || (k2 - Wd >= 0 && c0[k2 - Wd]) || (k2 + Wd < NN && c0[k2 + Wd])) g->c[k2] = ED;
  }
  g->hasBB = false;
  const int* b2p = bbox(g); int b2[4] = {b2p[0], b2p[1], b2p[2], b2p[3]}, cc = b2[2] + b2[3] - 15;
  std::vector<std::pair<int, int>> flap;
  for (int y = b2[1]; y < b2[3]; y++) for (int x = b2[0]; x < b2[2]; x++) if (x + y > cc && g->get(x, y)) { flap.push_back({cc - y, cc - x}); g->set(x, y, 0); }
  for (auto& q : flap) g->set(q.first, q.second, FL);
  static const int D4[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
  for (auto& q : flap) for (auto& d : D4) {
    int nx = q.first + d[0], ny = q.second + d[1];
    if (nx + ny > cc - 0.5 || !g->get(nx, ny)) { if (nx + ny <= cc) { if (!g->get(nx, ny)) g->set(nx, ny, ED); } }
  }
  for (int x = b2[0]; x < b2[2]; x++) { int yy = cc - x; if (g->get(x, yy)) g->set(x, yy, ED); }
  g->K = ED; g->keep[0] = PUPIL; g->nkeep = 1;
  g->hasBB = false;
  return g;
}

// ---- 骨になった（sprites.js 1598行） ----
Grid* buildSkeleton(Grid* g, const Opts& o, double ph, const Stage& S, const double* splitExt) {
  const Col BN = C(0xf4ecd8), BS = C(0xd4c8a8), K = O;
  double cx = S.cx, ry = S.ry;
  int skx = (int)R(cx + S.rx - 8);
  if (!splitExt) {
    double box[4] = {S.tb - S.tl - 1, -S.tl, S.tb + 1, S.tl};
    g->stamp([&](int x, int y) -> Col {
      double d = S.tb - x; if (d < 0 || d > S.tl - 1) return 0;
      for (int r = -3; r <= 3; r++) if (y == R(r * d * 0.34 + r * 0.3 + 0.5) - (r < 0 ? 1 : 0)) return fmod(d, 2) != 0 ? BN : BS;
      return 0;
    }, K, box);
  }
  double x0s = !splitExt ? S.tb : S.tb - *splitExt;
  for (double x = x0s; x <= skx - 7; x++) { g->set(x, 0, BN); g->set(x, 1, fmod(x, 2) != 0 ? BS : BN); g->set(x, -1, K); g->set(x, 2, K); }
  for (double v = S.tb + 1; v <= skx - 8; v += 3) { g->set(v, -1, BS); g->set(v, 2, BS); }
  int n = 0;
  for (int rx = skx - 9; rx > S.tb + 3; rx -= 3) {
    int hgt = std::max(2, (int)R(ry * 0.8) - n);
    for (int k = 1; k <= hgt; k++) {
      int cxx = rx + (int)R(sin((double)k / hgt * 1.4) * 2);
      g->set(cxx, -1 - k, BN); g->set(cxx + 1, -1 - k, K);
      g->set(cxx, 2 + k, BN); g->set(cxx + 1, 2 + k, K);
    }
    n++;
  }
  for (int k2 = 1; k2 <= 5; k2++) g->set(cx - 2 - k2, -R(ry) - (k2 & 1), BS);
  double hr = ry * 0.8;
  { double box[4] = {(double)skx - 10, -hr - 2, (double)skx + 11, hr + 2};
    g->stamp([&](int x, int y) -> Col {
      double px = x + 0.5, py = y + 0.5;
      if ((px - skx) * (px - skx) / 64 + py * py / (hr * hr) <= 1) return py > 3 ? BS : BN;
      if (x >= skx + 6 && x <= skx + 9 && y >= 1 && y <= 3) return BN;
      return 0;
    }, K, box); }
  Eyes E = eyeCenters(S, o); double er = std::min(2.7, hr * 0.38); int ey = (int)R(-hr * 0.35);
  double ex = std::min(E.ex1 - 1, (double)skx + 3);
  for (int yy = ey - 3; yy <= ey + 2; yy++) for (double xx = ex - 3; xx <= ex + 2; xx++) {
    double dx = xx + 0.5 - ex, dy = yy + 0.5 - ey;
    if (dx * dx + dy * dy <= er * er) g->set(xx, yy, C(0x2a3a38));
  }
  const int JAW[7][2] = {{skx + 2, 4}, {skx + 3, 4}, {skx + 4, 3}, {skx + 5, 3}, {skx + 6, 3}, {skx + 7, 3}, {skx + 8, 3}};
  for (auto& j : JAW) g->set(j[0], j[1], K);
  g->set(skx + 6, 2, BN); g->set(skx + 8, 2, BN);
  g->set(skx - 4, 5, K); g->set(skx - 3, 5, K);
  return g;
}

// ---- 人間不信：砂に潜って目だけ出す（1902・1964行） ----
static Grid* buildHermit(const char* look, int sink, int flick) {
  static std::map<std::string, Grid*> cache;
  char key[48]; snprintf(key, sizeof key, "%s|%d|%d", look, sink, flick);
  auto it = cache.find(key); if (it != cache.end()) return it->second;
  if (cache.size() > 24) { for (auto& e : cache) delete e.second; cache.clear(); }
  Grid* g = new Grid(48, 30, 24, 20); const Col K = C(0x8a5228); const Pal* p = &PAL[PL_normal];
  if (flick) { double b[4] = {11, -10, 20, 0}; g->stamp([&](int x, int y) -> Col {
    double dx = x + 0.5 - 15, dy = y + 0.5 + 4;
    return (dx * dx / 5 + (dy + 2) * (dy + 2) / 3 <= 1 || dx * dx / 5 + (dy - 1.5) * (dy - 1.5) / 3 <= 1) && dx > -1.5 ? p->F : 0;
  }, O, b); }
  Grid e(48, 30, 24, 20); int sy = sink;
  stampDorsalV15(&e, 1, -14 + sy, 6, 0.9, 0, p, FK);
  { double b[4] = {-11, -18, 11, 0}; e.stamp([&](int x, int y) -> Col { double dx = (x + 0.5) / 9, dy = (y + 0.5 + 9 - sy) / 6; return dx * dx + dy * dy <= 1 ? (y + 0.5 + 9 - sy < -3 ? p->L : p->B) : 0; }, FK, b); }
  Pal ep; memset(&ep, 0, sizeof ep); ep.B = p->B; ep.D = p->D; ep.L = p->L; ep.W = p->W; ep.K = FK;
  for (int ex : {-4, 5}) {
    drawEye(&e, ex, -11 + sy, 4.1, "normal", &ep, look, false);
    for (int i = -5; i <= 5; i++) for (int ly = -16; ly <= -14; ly++) { Col cc = e.get(ex + i, ly + sy); if (cc == p->W || cc == PUPIL) e.set(ex + i, ly + sy, p->B); }
    for (int j = -4; j <= 3; j++) { Col c3 = e.get(ex + j, -13 + sy); if (c3) e.set(ex + j, -13 + sy, FK); }
  }
  { double b[4] = {-24, -12, 24, 3}; g->stamp([&](int x, int y) -> Col {
    double px = x + 0.5, py = y + 0.5;
    if (py > 3) return 0;
    double dx = px / 15, dy = (py + 0.5) / 8.5;
    if (py <= 0.5 && dx * dx + dy * dy > 1) return 0;
    if (py > 0.5 && fabs(px) > 15 + py * 2.5) return 0;
    double hv = hash(x + 50, y + 50);
    if (hv > 0.86) return SAND_D;
    if (hv < 0.07) return C(0xffd8a0);
    return (py < -4 && px < 3) ? C(0xf8c488) : SAND;
  }, K, b); }
  for (int x = -24; x < 24; x++) for (int y = 1; y <= 4; y++) if (g->get(x, y) == K) g->set(x, y, 0);
  int rimY = -8;
  for (int yy = -20; yy < rimY; yy++) for (int xx = -12; xx <= 12; xx++) { Col c = e.get(xx, yy); if (c) g->set(xx, yy, c); }
  for (int k = -8; k <= 8; k++) { g->set(k, rimY, abs(k) > 6 ? K : C(0x6a3a18)); g->set(k, rimY + 1, abs(k) > 7 ? SAND_D : C(0xa86a3a)); }
  g->set(-9, rimY + 1, K); g->set(9, rimY + 1, K);
  g->K = K; g->keep[0] = PUPIL; g->nkeep = 1;
  return cache[key] = g;
}
void drawHermit(Canvas& ctx, double x, double y, double t) {
  if (!std::isfinite(t)) t = 0; x = R(x); y = R(y);
  double c = fmod(fmod(t, 5) + 5, 5); const char* look = "back"; int sink = 0;
  if (c < 1.2) look = "back"; else if (c < 2.4) look = "front"; else if (c < 3.0) look = "center";
  else if (c < 3.4) { look = "center"; sink = (int)R((c - 3.0) / 0.4 * 8); }
  else if (c < 4.2) sink = 8;
  else { sink = (int)R((5 - c) / 0.8 * 8); look = "front"; }
  int fl = (int)fmod(floor(t * 3), 5); int flick = fl == 0 ? 1 : 0;
  blit(ctx, buildHermit(look, sink, flick), x, y - 1);
  if (c >= 3.0 && c < 3.6) for (int i = 0; i < 4; i++) { double a = (c - 3.0) * 5; rectc(ctx, x - 6 + i * 4, y - 10 - R(sin(a + i) * 3), 1, 1, SAND_D); }
}

}  // namespace kingyo
