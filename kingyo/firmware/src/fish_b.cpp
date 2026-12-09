// fish_b.cpp — sprites.js 1000〜1590 行の移植：泡の魚・横顔/正面/斜めの金魚・伸縮・氷・グリッチ・目
#include "spr.h"
#include <string.h>
#include <climits>

namespace kingyo {

LookV lookOf(const char* look) {
  if (look) {
    if (!strcmp(look, "fwd")) return {0.6, 0.15};
    if (!strcmp(look, "up")) return {0.15, -1};
    if (!strcmp(look, "down")) return {0.3, 0.95};
    if (!strcmp(look, "back")) return {-0.8, -0.3};
    if (!strcmp(look, "front")) return {1, 0};
    if (!strcmp(look, "center")) return {0, 0};
    if (!strcmp(look, "fc")) return {0, 0.1};
    if (!strcmp(look, "q")) return {0.6, 0.1};
  }
  return {0.6, 0.15};
}
static bool knownLook(const char* look) {
  static const char* const L[] = {"fwd", "up", "down", "back", "front", "center", "fc", "q"};
  if (!look) return false;
  for (auto s : L) if (!strcmp(s, look)) return true;
  return false;
}

// ---------- 泡と消えた ----------
static const Col BUB_R = C(0x7fd4ee), BUB_W = C(0xffffff), BUB_D = C(0x4aa8d0);
static Col BUB_F() { static Col c = CA(214, 246, 255, 0.42); return c; }
static void bubbleDot(Grid* g, double cx, double cy, double r) {
  int rc = (int)ceil(r) + 1;
  for (int y = -rc; y <= rc; y++)
    for (int x = -rc; x <= rc; x++) {
      double dx = x + 0.5 - (cx - floor(cx)), dy = y + 0.5 - (cy - floor(cy)), d = sqrt(dx * dx + dy * dy);
      int X = (int)floor(cx) + x, Y = (int)floor(cy) + y;
      if (d > r + 0.45) continue;
      if (d >= r - 0.6) g->seti(X, Y, (dx < -0.2 && dy < -0.2) ? BUB_W : (dx > 0.3 && dy > 0.3) ? BUB_D : BUB_R);
      else if (r >= 2 && fabs(dx + r * 0.4) < 0.7 && fabs(dy + r * 0.4) < 0.7) g->seti(X, Y, BUB_W);
      else if (!g->get(X, Y) || g->get(X, Y) == BUB_F()) g->seti(X, Y, BUB_F());
    }
}
static Grid* buildBubbleFish(const Opts& o, const Stage& S) {
  Opts o2 = o;
  o2.setb(F_bubbly, false).set(F_eyes, "normal").set(F_mouth, 0.0).setb(F_sweat, false);
  o2.v[F__gm].t = V_NULL; o2.gm = nullptr;
  Grid* ref = buildFish(o2, 0, S, nullptr, 0);
  Grid* g = new Grid(100, 84, 52, 42);
  Col K = ref->K; const int* bb = bbox(ref);
  g->K = BUB_D; g->keep[0] = PUPIL; g->nkeep = 1;
  Eyes E = eyeCenters(S, o); Lips LP = lipsAt(S, o);
  auto nearFace = [&](double x, double y) {
    double a = x - E.ex1, b = y - E.ey, c = x - E.ex2, d = x - LP.x, e = y - LP.y;
    return a * a + b * b < 30 || c * c + b * b < 30 || d * d * 0.5 + e * e < 14;
  };
  for (int y = bb[1]; y < bb[3]; y++)
    for (int x = bb[0]; x < bb[2]; x++) {
      if (ref->get(x, y) != K || nearFace(x, y)) continue;
      bool out = !ref->get(x - 1, y) || !ref->get(x + 1, y) || !ref->get(x, y - 1) || !ref->get(x, y + 1);
      if (!out || hash(x * 7 + 3, y * 11) > 0.34) continue;
      bubbleDot(g, x + 0.5, y + 0.5, hash(x, y + 5) > 0.7 ? 1.9 : hash(x + 9, y) > 0.4 ? 1.3 : 0.9);
    }
  for (int gy = bb[1]; gy < bb[3]; gy += 5)
    for (int gx = bb[0]; gx < bb[2]; gx += 5) {
      int jx = gx + (int)R(hash(gx, gy + 3) * 4), jy = gy + (int)R(hash(gx + 5, gy) * 4);
      Col c = ref->get(jx, jy);
      if (!c || c == K || nearFace(jx, jy)) continue;
      bool nb = ref->get(jx - 2, jy) && ref->get(jx + 2, jy) && ref->get(jx, jy - 2) && ref->get(jx, jy + 2);
      if (!nb) continue;
      bubbleDot(g, jx + 0.5, jy + 0.5, hash(jx, jy) > 0.6 ? 2.3 : 1.3);
    }
  LookV lk = lookOf(knownLook(o.str(F_look)) ? o.str(F_look) : "fwd");
  double qs[2][2] = {{E.ex2, E.ey2}, {E.ex1, E.ey}};
  for (auto& q : qs) {
    bubbleDot(g, q[0], q[1], E.r + 0.6);
    double px = R(q[0] + lk.x * 1.2 - 1), py = R(q[1] + lk.y * 1.2 - 1);
    g->set(px, py, PUPIL); g->set(px + 1, py, PUPIL); g->set(px, py + 1, PUPIL); g->set(px + 1, py + 1, PUPIL);
  }
  double mx = LP.x + 1, my = LP.y;
  for (int yy = -3; yy <= 3; yy++)
    for (int xx = -5; xx <= 5; xx++) {
      double e2 = (xx + 0.5) * (xx + 0.5) / 25 + (yy + 0.5) * (yy + 0.5) / 10.5;
      if (e2 > 1.05) continue;
      static Col pinkA = CA(255, 200, 215, 0.5);
      g->set(mx + xx, my + yy, e2 > 0.62 ? (yy < -1 && xx < 0 ? C(0xffd0dc) : C(0xff8aa8)) : e2 > 0.3 ? C(0xd85a80) : pinkA);
    }
  delete ref;
  return g;
}

// ---------- 横顔 ----------
Grid* buildFish(const Opts& o, int frame, Stage S, const double* splitExt, int tframe) {
  if (o.b(F_bubbly)) return buildBubbleFish(o, S);
  Grid* g = new Grid(100, 84, 52, 42);
  const Pal* p = palOf(o);
  Col K = p->K;
  bool still = o.b(F_stone) || o.b(F_frozen);
  double ph = still ? 0 : frame / 8.0 * JS_PI * 2;
  double pht = still ? 0 : (tframe < 0 ? frame : tframe) / 8.0 * JS_PI * 2;
  bool puff = o.b(F_puff) || o.b(F_balloon);
  g->K = K; g->keep[0] = PUPIL; g->nkeep = 1; g->keepSep = p->W;
  if (o.b(F_bones)) return buildSkeleton(g, o, ph, S, splitExt);
  bool skel = o.b(F_skeleton) && !(o.b(F_puff) || o.b(F_balloon));
  double cut = S.cx - S.rx * 0.12;
  double rollA = o.num(F__rollA);
  double rA = !puff && rollA > 0 ? jmin(0.5, rollA) : 0, rC = cos(JS_PI * rA), rS = sin(JS_PI * rA);
  if (o.has(F__shrink) && !puff) {
    double k1 = o.shrink[0], k2 = o.shrink[1];
    S.cx *= k1; S.rx *= k1; S.ry *= k2; S.tb *= k1; S.tl *= k1; S.hp *= k2; S.ft *= k2;
  }
  double rsy = o.num(F__rsy);
  if (o.b(F__rsy) && !puff && !rA) {
    double ry0 = S.ry;
    S.ry = ry0 * rsy; S.hp = S.hp * (0.5 + 0.5 * rsy); S.er = jmin(S.er, ry0 * rsy * 0.6); S.ft = S.ft * (0.6 + 0.4 * rsy);
  }
  Eyes E = eyeCenters(S, o);
  double ry = puff ? 15 : S.ry; bool thick = ry >= 13 && !skel;
  auto inBody = [&](double x, double y) { return bodyIn(x, y, S, o); };
  double cx = S.cx; bool hasFp = o.has(F__fp); const FP& fp = o.fp;
  if (rA) { E.ey = R(E.ey * rC - S.ry * 0.8 * rS); E.ey2 = E.ey + (rS > 0.6 ? 0 : 1); E.ex2 = E.ex2 + R(rS * 2); }

  // 尾 / 分裂の胴
  double neckH = S.ry * 0.5, neckX1 = R(S.cx - S.rx * 0.35);
  double nx0 = floor(S.tb) - (splitExt ? *splitExt : 0);
  auto inNeck = [&](double x, double y) {
    if (x > neckX1 || x < nx0) return false;
    double py = y + 0.5, hh = neckH * (1 + 0.25 * jmax(0, (x - S.tb) / (neckX1 - S.tb)));
    return py >= -hh && py <= hh + 1;
  };
  auto neckCol = [&](double x, double y) -> Col { return y + 0.5 > neckH * 0.3 ? p->P : (y + 0.5 < -neckH + 2 && (fmod(x + 40, 4) == 0)) ? p->D : p->B; };
  if (splitExt) {
    double box[4] = {nx0 - 1, -S.ry, neckX1 + 2, S.ry};
    g->stamp([&](int x, int y) -> Col { return inNeck(x, y) ? neckCol(x, y) : 0; }, K, box);
  } else {
    double tb = puff ? S.cx - 13 : S.tb;
    double L = puff ? (o.b(F_round) ? 7 : 10) : S.tl, H = L * (puff ? 1.02 : S.th), bend, ty;
    if (hasFp) { L *= (fp.hasTl && fp.tl ? fp.tl : 1) * jmin(1.15, fp.tr ? fp.tr : 1); H *= jmax(0.5, jmin(1.2, fp.ts)); bend = fp.bend * 0.55; ty = fp.ty; }
    else { L *= 0.7 + 0.3 * fabs(cos(pht)); bend = sin(pht) * 1.6; ty = 0; }
    if (puff) H = jmin(H, 12);
    if (rA) { H = jmax(2.6, H * rC); bend *= rC; L *= 0.85 + 0.15 * rC; }
    if (o.b(F_spiky)) {
      double sk = o.isTrue(F_spiky) ? 1 : jmax(0, jmin(1, o.nor(F_spiky, 0)));
      stampFan(g, tb + 2, 0, JS_PI - 0.45 - 0.55 * sk, JS_PI + 0.45 + 0.55 * sk, 6, 2 + S.tl * (0.85 + 0.35 * sk), 1.5, p->F, K, true, 1);
    } else stampTailV15(g, tb, 0, L, H, S.hp * (rA ? jmax(0.5, rC) : 1), bend, ty, p, K, !puff && stageOf(o) < 3);
  }
  // 背びれ
  double dw = hasFp ? fp.dl * 0.6 : sin(ph) * 0.8;
  double dh = hasFp ? fp.dh : 1;
  double dbx = puff ? cx - 4 : cx - S.rx * 0.28;
  if (rA) dh *= rC;
  if (o.b(F_spiky) && !skel) {
    double sk2 = o.isTrue(F_spiky) ? 1 : jmax(0, jmin(1, o.nor(F_spiky, 0)));
    stampFan(g, cx - 1, 0, -JS_PI / 2 - 0.8 - 0.2 * sk2, -JS_PI / 2 + 0.4 + 0.2 * sk2, 6, ry + 4 + 6 * sk2, 1.7, p->F, K, true, ry - 4);
  } else if (!skel && (!rA || rC > 0.35)) stampDorsalV15(g, dbx, colTop(R(dbx), S, o, 30), puff ? 9 : S.rx * 0.7, dh * 0.86, -dw, p, K);

  // 足びれ
  double fw = hasFp ? fp.fw : sin(ph + 1) * 0.8;
  double rxx = puff ? 14 : S.rx;
  double fxA = R(cx + rxx * 0.42), fxB = R(cx - rxx * 0.3);
  if (o.b(F_belly)) { fxA = R(cx + rxx * 0.5); fxB = R(cx - rxx * 0.45); }
  double ftl = (S.ft ? S.ft : 4) * (hasFp ? fp.ps : 1);
  if (o.b(F_spiky)) { ftl *= 1.4; fw = 0.9; }
  Foot feetL[2] = {{fxA, colBot(fxA, S, o, 50), ftl, -fw * 1.3}, {fxB, colBot(fxB, S, o, 50), ftl, fw * 1.3}};
  int nfeet = skel ? 1 : 2;
  if (rA > 0.12) {
    for (int i = 0; i < nfeet; i++) { Foot& f = feetL[i]; f.x -= R(rS * 4); f.y = R(f.y * rC + S.ry * 0.42 * rS); f.len = rS > 0.85 ? 2.4 : jmax(2.6, f.len * (0.5 + 0.5 * rC)); f.off *= rC; }
  } else if (!o.b(F_legs)) stampFeetV15(g, feetL, nfeet, p, K);
  if (skel) {
    Col BNs = C(0xf4ecd8), BSs = C(0xd8ccb0); double sx0 = S.tb - 1, sx1 = R(cut) + 2;
    double box[4] = {sx0 - 1, -3, sx1 + 1, 3};
    g->stamp([&](int x, int y) -> Col {
      if (x >= sx0 && x <= sx1 && (y == 0 || y == -1)) return y ? BNs : BSs;
      return 0;
    }, K, box);
    for (double rx9 = sx1 - 2; rx9 > sx0 + 1; rx9 -= 3) {
      double hh9 = R(S.ry * 0.72 * (0.5 + 0.5 * (rx9 - sx0) / (sx1 - sx0)));
      for (int sg = -1; sg <= 1; sg += 2)
        for (double k9 = 1; k9 <= hh9; k9++) {
          double yy9 = sg < 0 ? -1 - k9 : k9, xx9 = rx9 - R(k9 * k9 / hh9 * 0.9);
          g->set(xx9, yy9, BNs);
          if (!g->getd(xx9 - 1, yy9)) g->set(xx9 - 1, yy9, K);
          if (!g->getd(xx9 + 1, yy9)) g->set(xx9 + 1, yy9, K);
          if (k9 == hh9) { if (!g->getd(xx9, yy9 + sg)) g->set(xx9, yy9 + sg, K); }
        }
    }
  }
  // 胴体
  double rollK = o.b(F__roll) ? o.num(F__roll) : 0;
  {
    double box1[4] = {cx - 18, -17, cx + 16, 17}, box2[4] = {cx - S.rx - 2, -S.ry - 2, cx + S.rx + 2, S.ry * 2.6 + 2};
    g->stamp([&](int x, int y) -> Col {
      if (!inBody(x, y) || (skel && x + 0.5 < cut - 3 * sqrt(jmax(0, 1 - (y + 0.5) * (y + 0.5) / (S.ry * S.ry))))) return 0;
      double bl = o.b(F_belly) ? jmin(bellyY(x, S, o), S.ry * 0.3) : bellyY(x, S, o);
      if (rA) {
        double uu = (x + 0.5 - S.cx) / S.rx, vv = (y + 0.5) / S.ry, zz = sqrt(jmax(0, 1 - uu * uu - vv * vv));
        return fishBodyColor(inBody, x, y, p, thick, vv * rC + zz * rS > bl / S.ry, false);
      }
      if (rollK) bl -= ry * 0.62 * rollK;
      return fishBodyColor(inBody, x, y, p, thick, y + 0.5 > bl, !skel && x < cx - S.rx * 0.6);
    }, K, puff ? box1 : box2);
  }
  if (rA > 0.12) stampFeetV15(g, feetL, nfeet, p, K);
  if (splitExt)
    for (double ny = -R(S.ry); ny <= R(S.ry); ny++)
      for (double nx = nx0; nx <= neckX1; nx++) {
        if (inNeck(nx, ny) && inNeck(nx, ny - 1) && inNeck(nx, ny + 1) && inNeck(nx - 1, ny) && inNeck(nx + 1, ny) && (nx < S.cx - S.rx + 3 || !bodyIn(nx, ny, S, o) || g->getd(nx, ny) == K)) g->set(nx, ny, neckCol(nx, ny));
      }
  if (o.b(F_belly) && !puff) {
    double bcy = R(S.ry * 1.25), bcx = cx - 1;
    double L1[5][2] = {{bcx - 7, bcy - 3}, {bcx - 6, bcy - 4}, {bcx - 5, bcy - 4}, {bcx - 4, bcy - 5}, {bcx - 3, bcy - 5}};
    for (auto& q : L1) g->set(q[0], q[1], C(0xffffff));
    g->set(bcx - 7, bcy - 2, C(0xffffff)); g->set(bcx - 1, bcy - 5, C(0xfff4e0));
    g->set(bcx + 1, bcy + 2, C(0xe8a878)); g->set(bcx + 1, bcy + 3, C(0xe8a878));
    g->set(bcx - 10, bcy + 5, C(0xeab48a)); g->set(bcx - 9, bcy + 6, C(0xeab48a)); g->set(bcx + 9, bcy + 6, C(0xeab48a)); g->set(bcx + 10, bcy + 5, C(0xeab48a));
    g->set(bcx + 3, bcy + 10, C(0xeab48a)); g->set(bcx + 4, bcy + 11, C(0xeab48a));
  }
  // S.gaunt は使われていない（常に false）
  double e2y = E.hasEy2 ? E.ey2 : E.ey;
  if (rS < 0.75) gillLine(g, E.ex2 - E.r - 3.2, e2y - 0.5, jmin(R(bellyY(cx - 4, S, o)) - 1, e2y + ry * 0.7), p, K);
  Lips LP = lipsAt(S, o);
  Anchor A{};
  A.cx = cx; A.top = -R(ry); A.bot = R(ry); A.front = E.front; A.back = S.tb - 4; A.E = E; A.fxm = LP.x + 5; A.mx = LP.x; A.my = LP.y; A.isFront = false; A.S = &S; A.ry = ry; A.tb = S.tb;
  if (!o.b(F_stuck)) drawFace(g, o, p, A);
  decorate(g, o, p, A, frame, ph);
  if (o.b(F_stuck)) stuckCut(g, S, p, K);
  return g;
}

// 正面・斜めで使う体の内外（超楕円 2.2 乗）
struct FrontBody {
  double bw, bh, bx; bool belly; double bxk, bxo;   // belly の楕円：x 方向の倍率・ずれ
  bool operator()(double x, double y) const {
    double px = (x + 0.5) / bw, py = (y + 0.5) / (y + 0.5 > 0 ? bh * 1.03 : bh);
    if (belly) { double qx = (x + 0.5 + bxo) / (bw * bxk), qy = (y + 0.5 - bh * 0.6) / (bh * 1.1); if (qx * qx + qy * qy <= 1) return true; }
    return fdpow(fabs(px), 2.2) + fdpow(fabs(py), 2.2) <= 1;
  }
};

// ---------- 正面顔 ----------
Grid* buildFront(const Opts& o, int frame, const Stage& S, int tframe) {
  Grid* g = new Grid(100, 84, 50, 42);
  const Pal* p = palOf(o); Col K = p->K;
  bool still = o.b(F_stone) || o.b(F_frozen);
  double ph = still ? 0 : frame / 8.0 * JS_PI * 2;
  double pht = still ? 0 : (tframe < 0 ? frame : tframe) / 8.0 * JS_PI * 2;
  bool puff = o.b(F_puff) || o.b(F_balloon), gaunt = o.b(F_skeleton);
  g->K = K; g->keep[0] = PUPIL; g->nkeep = 1; g->keepSep = p->W;
  double bw = puff ? 15.5 : S.ry * (gaunt ? 0.85 : 1.04), bh = puff ? 15 : S.ry;
  if (o.b(F__rsy)) bh *= o.num(F__rsy);
  if (o.has(F__shrink)) { bw *= o.shrink[0]; bh *= o.shrink[1]; }
  double top = -bh; bool hasFp = o.has(F__fp); const FP& fpF = o.fp;
  double sw = hasFp ? fpF.sway : sin(pht) * 1.6;
  if (fabs(sw) > 0.5) {
    double sd = sw > 0 ? 1 : -1, tlx = sd * (bw - 2 + fabs(sw) * 1.2), tly = -bh * 0.15;
    double box[4] = {tlx - 5, tly - S.tl, tlx + 5, tly + S.tl};
    g->stamp([&](int x, int y) -> Col {
      double dx = (x + 0.5 - tlx) * sd, dy = y + 0.5 - tly;
      if (dx < -3 || dx > 3.2) return 0;
      double hh = S.tl * 0.55 * (1 - jmax(0, dx) / 6);
      if (fabs(dy) > hh) return 0;
      if (fabs(dy) < 1.2 && dx > 1.2) return 0;
      return p->F;
    }, K, box);
  }
  double dw = hasFp ? -fpF.sway * 0.5 : sin(ph) * 0.8;
  double dhF = hasFp ? fpF.dh : 1;
  stampDorsalV15(g, 0, R(top), 5, dhF * 0.82, dw, p, K);
  double fl = hasFp ? fpF.fw : sin(ph + 1) * 0.8;
  double fq = hasFp ? fpF.ps : 1;
  double fxs = R(bw * 0.42);
  FrontBody inB{bw, bh, 0, o.b(F_belly), 1.08, 0};
  auto fbot = [&](double x) { for (double y = 60; y > -60; y--) if (inB(x, y)) return y; return 0.0; };
  Foot ft[2] = {{-fxs, fbot(-fxs) - 1, (S.ft ? S.ft : 4) * fq, -fl}, {fxs, fbot(fxs) - 1, (S.ft ? S.ft : 4) * fq, fl}};
  stampFeetV15(g, ft, 2, p, K);
  if (puff) {
    double box[4] = {-bw - 4, -2, bw + 4, 6};
    g->stamp([&](int x, int y) -> Col {
      for (int s = -1; s <= 1; s += 2) { double dx = x + 0.5 - s * (bw + 0.5), dy = y + 0.5 - 2; if (dx * dx / 4 + dy * dy / 6 <= 1) return p->F; }
      return 0;
    }, K, box);
  }
  {
    double box[4] = {-bw - 2, -bh - 2, bw + 2, bh * 2.4 + 2};
    double roll = o.b(F__roll) ? o.num(F__roll) : 0;
    g->stamp([&](int x, int y) -> Col {
      if (!inB(x, y)) return 0;
      double px = (x + 0.5) / bw, bl = (o.b(F_belly) ? 0.25 : 0.26 + 0.23 * (1 - px * px)) * bh;
      if (roll) bl -= bh * 0.62 * roll;
      return fishBodyColor(inB, x, y, p, bh >= 13 && !gaunt, y + 0.5 > bl, false);
    }, K, box);
  }
  if (o.b(F_belly)) {
    double bcy = R(bh * 1.15);
    g->set(-8, bcy - 3, C(0xffffff)); g->set(-7, bcy - 4, C(0xffffff)); g->set(-6, bcy - 4, C(0xffffff)); g->set(-5, bcy - 5, C(0xffffff));
    g->set(0, bcy + 2, C(0xe8a878)); g->set(0, bcy + 3, C(0xe8a878));
  }
  if (gaunt)
    for (double ryb = 2; ryb < bh; ryb += 3)
      for (int s2 = -1; s2 <= 1; s2 += 2)
        for (double k = 3; k < bw - 1; k++)
          if (inB(s2 * k, ryb + R(k * 0.2)) && inB(s2 * k, ryb + R(k * 0.2) + 1)) g->set(s2 * k, ryb + R(k * 0.2), C(0xfff6e4));
  double r = S.er * (gaunt ? 0.95 : 1.0);
  if (o.b(F__rsy)) r = jmin(r, bh * 0.5);
  double esp = R(bw * 0.43);
  Eyes E{esp, -esp, jround(-bh * 0.3), 0, r, R(bw), false};
  double my = R(bh * 0.27) + 1;
  if (puff) my = 5;
  Anchor A{};
  A.cx = 0; A.top = R(top); A.bot = R(bh); A.front = R(bw); A.back = -R(bw); A.E = E; A.fxm = 0; A.mx = 0; A.my = my; A.isFront = true; A.S = &S; A.ry = bh; A.tb = -R(bw); A.cw = R(bw - 1.5);
  drawFace(g, o, p, A);
  if (gaunt) {
    double exs[2] = {E.ex1, E.ex2};
    for (double ex : exs) for (int k = -2; k <= 1; k++) { double yy = E.ey + ceil(E.r) + 1; if (g->getd(ex + k, yy) != K) g->set(ex + k, yy, C(0x8a5a40)); }
  }
  decorate(g, o, p, A, frame, ph);
  return g;
}

// ---------- 斜め45° ----------
Grid* buildQuarter(const Opts& o, int frame, const Stage& S, int tframe) {
  Grid* g = new Grid(100, 84, 50, 42);
  const Pal* p = palOf(o); Col K = p->K;
  bool still = o.b(F_stone) || o.b(F_frozen);
  double ph = still ? 0 : frame / 8.0 * JS_PI * 2;
  double pht = still ? 0 : (tframe < 0 ? frame : tframe) / 8.0 * JS_PI * 2;
  bool gaunt = o.b(F_skeleton), hasFp = o.has(F__fp); const FP& fp = o.fp;
  g->K = K; g->keep[0] = PUPIL; g->nkeep = 1; g->keepSep = p->W;
  double bw = S.ry * (gaunt ? 0.95 : 1.07), bh = S.ry;
  if (o.b(F__rsy)) bh *= o.num(F__rsy);
  if (o.has(F__shrink)) { bw *= o.shrink[0]; bh *= o.shrink[1]; }
  double top = -bh;
  double L = S.tl * 0.55 * ((hasFp && fp.hasTl && fp.tl) ? fp.tl : 1), H = S.tl * 0.85 * (hasFp ? fp.ts : 1);
  double bend = hasFp ? fp.bend * 0.4 + fp.ty : sin(pht) * 1.2;
  stampTailV15(g, -R(bw) + 3, -1, L, H, S.hp, bend, 0, p, K, stageOf(o) < 3);
  double dl = hasFp ? fp.dl * 0.6 : sin(ph) * 0.8, dh = hasFp ? fp.dh : 1;
  FrontBody inB{bw, bh, 0, o.b(F_belly), 1.05, 1};
  auto ctop = [&](double x) { for (double y = -60; y < 60; y++) if (inB(x, y)) return y; return 0.0; };
  auto cbot = [&](double x) { for (double y = 60; y > -60; y--) if (inB(x, y)) return y; return 0.0; };
  double dbx = -R(bw * 0.25);
  stampDorsalV15(g, dbx, ctop(dbx), bw * 0.55, dh * 0.86, -dl, p, K);
  double fw = hasFp ? fp.fw : sin(ph + 1) * 0.8, fq = hasFp ? fp.ps : 1;
  double fa = R(bw * 0.42), fb = -R(bw * 0.3);
  Foot ft[2] = {{fa, cbot(fa) - 1, (S.ft ? S.ft : 4) * fq, -fw * 1.2}, {fb, cbot(fb) - 1, (S.ft ? S.ft : 4) * fq, fw * 1.2}};
  stampFeetV15(g, ft, 2, p, K);
  {
    double box[4] = {-bw - 2, -bh - 2, bw + 2, bh * 2.4 + 2};
    double roll = o.b(F__roll) ? o.num(F__roll) : 0;
    g->stamp([&](int x, int y) -> Col {
      if (!inB(x, y)) return 0;
      double px = (x + 0.5 - bw * 0.15) / bw, bl = (o.b(F_belly) ? 0.25 : 0.26 + 0.23 * (1 - px * px)) * bh;
      if (roll) bl -= bh * 0.62 * roll;
      return fishBodyColor(inB, x, y, p, bh >= 13 && !gaunt, y + 0.5 > bl, x < -bw * 0.6);
    }, K, box);
  }
  if (o.b(F_belly)) { double bcy = R(bh * 1.15); g->set(-7, bcy - 3, C(0xffffff)); g->set(-6, bcy - 4, C(0xffffff)); g->set(-5, bcy - 4, C(0xffffff)); g->set(-4, bcy - 5, C(0xffffff)); }
  double r = S.er * (gaunt ? 0.95 : 1.0);
  if (o.b(F__rsy)) r = jmin(r, bh * 0.5);
  double ex1 = R(bw - r * 0.88), ex2 = ex1 - R(2 * r + 2.5), ey = R(-bh * 0.38);
  Eyes E{ex1, ex2, ey, ey + 1, r, R(bw), true, r, true};
  gillLine(g, ex2 - r - 2.2, ey + 0.5, jmin(R(bh * 0.5), ey + bh * 0.7), p, K);
  double mx = ex1 - 5, my = R(bh * 0.24) + 1;
  Anchor A{};
  A.cx = 0; A.top = R(top); A.bot = R(bh); A.front = R(bw); A.back = -R(bw); A.E = E; A.fxm = mx + 5; A.my = my; A.isFront = true; A.q = true; A.mx = mx; A.S = &S; A.ry = bh; A.tb = -R(bw); A.cw = R(bw * 0.62);
  drawFace(g, o, p, A);
  if (gaunt) {
    double exs[2] = {E.ex1, E.ex2};
    for (double ex : exs) for (int k = -2; k <= 1; k++) { double yy = E.ey + ceil(E.r) + 1; if (g->getd(ex + k, yy) != K) g->set(ex + k, yy, C(0x8a5a40)); }
  }
  decorate(g, o, p, A, frame, ph);
  return g;
}

// ---------- 伸縮 ----------
Grid* squeeze(Grid* g, double fx, double fy, double cxp, double cyp) {
  const int* bb = bbox(g);
  int x0 = (int)floor(cxp + (bb[0] - cxp) * fx) - 2, x1 = (int)ceil(cxp + (bb[2] - cxp) * fx) + 2;
  int y0 = (int)floor(cyp + (bb[1] - cyp) * fy) - 2, y1 = (int)ceil(cyp + (bb[3] - cyp) * fy) + 2;
  Grid* m = new Grid(x1 - x0, y1 - y0, -x0, -y0);
  Col K = g->K ? g->K : O; int W = m->w;
  for (int v = y0; v < y1; v++)
    for (int u = x0; u < x1; u++) {
      int sx = (int)floor(cxp + (u + 0.5 - cxp) / fx), sy = (int)floor(cyp + (v + 0.5 - cyp) / fy);
      Col c = g->get(sx, sy);
      if (c && (fx < 1 || fy < 1)) {
        int ax0 = fx < 1 ? (int)floor(cxp + (u - cxp) / fx + 0.01) : sx, ax1 = fx < 1 ? (int)ceil(cxp + (u + 1 - cxp) / fx - 0.01) - 1 : sx;
        int ay0 = fy < 1 ? (int)floor(cyp + (v - cyp) / fy + 0.01) : sy, ay1 = fy < 1 ? (int)ceil(cyp + (v + 1 - cyp) / fy - 0.01) - 1 : sy;
        int nK = 0, nA = 0; bool hasP = false;
        for (int yy = ay0; yy <= ay1; yy++)
          for (int xx = ax0; xx <= ax1; xx++) { Col q = g->get(xx, yy); nA++; if (q == PUPIL) hasP = true; else if (q == K) nK++; }
        if (hasP) c = PUPIL;
        else if (nK * 2 > nA) c = K;
        else if (c == K && nK * 2 < nA) {
          for (int yy = ay0; yy <= ay1 && c == K; yy++)
            for (int xx = ax0; xx <= ax1; xx++) { Col q = g->get(xx, yy); if (q && q != K) { c = q; break; } }
        }
      }
      if (c) m->c[(v - y0) * W + (u - x0)] = c;
    }
  int N = m->w * m->h;
  std::vector<Col> c0(m->c, m->c + N);
  for (int i = 0; i < N; i++) {
    if (c0[i]) continue;
    int x = i % W;
    Col n[4] = {x > 0 ? c0[i - 1] : 0, x < W - 1 ? c0[i + 1] : 0, i - W >= 0 ? c0[i - W] : 0, i + W < N ? c0[i + W] : 0};
    for (int j = 0; j < 4; j++) if (n[j] && n[j] != K && (n[j] >> 24) == 255) { m->c[i] = K; break; }
  }
  m->K = K; m->nkeep = g->nkeep; m->keep[0] = g->keep[0]; m->keep[1] = g->keep[1]; m->keepSep = g->keepSep;
  return m;
}

// ---------- 氷 ----------
void addIce(Grid* g) {
  const int* bb0 = bbox(g); int bb[4] = {bb0[0], bb0[1], bb0[2], bb0[3]}; g->hasBB = false;
  Col ice = CA(200, 240, 255, 0.45), iceE = C(0xe8fbff), iceO = C(0x4a8ab8);
  int x0 = bb[0] - 3, x1 = bb[2] + 2, y0 = bb[1] - 3, y1 = bb[3] + 2;
  for (int iy = y0; iy <= y1; iy++)
    for (int ix = x0; ix <= x1; ix++) {
      Col cur = g->get(ix, iy);
      bool edge = (ix == x0 || ix == x1 || iy == y0 || iy == y1);
      if (edge) { if (!((ix == x0 || ix == x1) && (iy == y0 || iy == y1))) g->seti(ix, iy, iceO); continue; }
      int d1 = ix - x0 - (iy - y0);
      bool hl = (d1 == 6 || d1 == 7 || d1 == 11) && iy < y0 + 12;
      bool hl2 = (x1 - ix) + (y1 - iy) == 7;
      if (hl || hl2) { g->seti(ix, iy, iceE); continue; }
      if (!cur) g->seti(ix, iy, ice);
      if (ix == x0 + 1 || iy == y0 + 1) g->seti(ix, iy, iceE);
    }
  for (int ic = x0 + 4; ic < x1 - 2; ic += 7) {
    int L = 2 + (int)floor(hash(ic, 3) * 3);
    for (int k = 1; k <= L; k++) g->seti(ic, y1 + k, k == L ? iceO : iceE);
    g->seti(ic - 1, y1 + 1, iceO); g->seti(ic + 1, y1 + 1, iceO);
    if (L > 2) { g->seti(ic - 1, y1 + 2, iceO); g->seti(ic + 1, y1 + 2, iceO); }
    for (int k2 = 2; k2 < L; k2++) { g->seti(ic - 1, y1 + k2, iceO); g->seti(ic + 1, y1 + k2, iceO); }
    g->seti(ic, y1 + L + 1, iceO);
  }
  int ss[3][2] = {{x0 + 3, y0 + 3}, {x1 - 4, y0 + 5}, {x0 + 6, y1 - 3}};
  for (auto& s : ss) { g->seti(s[0], s[1], C(0xffffff)); g->seti(s[0] - 1, s[1], iceE); g->seti(s[0] + 1, s[1], iceE); g->seti(s[0], s[1] - 1, iceE); g->seti(s[0], s[1] + 1, iceE); }
  int bs[5][3] = {{x0 + 5, y1 - 7, 2}, {x1 - 6, y0 + 10, 2}, {x1 - 9, y1 - 5, 1}, {x0 + 11, y0 + 6, 1}, {x1 - 13, y0 + 4, 1}};
  for (auto& b : bs) {
    int r = b[2];
    for (int dy = -r - 1; dy <= r + 1; dy++)
      for (int dx = -r - 1; dx <= r + 1; dx++) {
        double d2 = dx * dx + dy * dy;
        if (d2 > (r + 0.6) * (r + 0.6) || d2 < (r - 0.6) * (r - 0.6)) continue;
        g->seti(b[0] + dx, b[1] + dy, (dx <= 0 && dy <= 0) ? C(0xffffff) : C(0xa8dcf0));
      }
  }
  int sx0 = x0 + 1, sy0 = y0 + 1;
  static const int DS[15][2] = {{0, 0}, {1, 0}, {-1, 0}, {0, 1}, {0, -1}, {2, 0}, {-2, 0}, {0, 2}, {0, -2}, {1, 1}, {-1, -1}, {1, -1}, {-1, 1}, {3, 0}, {0, 3}};
  for (auto& d : DS) g->seti(sx0 + d[0], sy0 + d[1], C(0xffffff));
  g->seti(sx0 + 2, sy0 + 2, iceE); g->seti(sx0 + 3, sy0 + 3, C(0xffffff));
}

void glitchGrid(Grid* g, int frame) {
  int W = g->w, N = g->w * g->h;
  std::vector<Col> c0(g->c, g->c + N);
  for (int gy = 0; gy < g->h; gy++) {
    int band = gy / 4;
    int sh2 = hash(band, frame) > 0.6 ? (hash(band + 5, frame) > 0.5 ? 3 : -3) : 0;
    for (int gx = 0; gx < W; gx++) {
      int srcx = gx - sh2;
      g->c[gy * W + gx] = (srcx >= 0 && srcx < W) ? c0[gy * W + srcx] : 0;
    }
  }
  int mx0 = (int)floor(hash(frame, 77) * 20) - 14, my0 = (int)floor(hash(frame, 78) * 10) - 7;
  for (int my = 0; my < 6; my++)
    for (int mx = 0; mx < 8; mx++)
      if (g->get(mx0 + mx, my0 + my)) g->seti(mx0 + mx, my0 + my, (((mx >> 1) + (my >> 1)) & 1) ? C(0x000000) : C(0xff00ff));
  static const Col QC[4] = {C(0xff00ff), C(0x00ffff), C(0xffff00), C(0x000000)};
  for (int q = 0; q < 30; q++) {
    int qx = (int)floor(hash(q, frame + 3) * 56) - 36, qy = (int)floor(hash(q + 40, frame) * 30) - 15;
    if (g->get(qx, qy)) g->seti(qx, qy, QC[q & 3]);
  }
}

// ---------- 目 ----------
void drawEye(Grid* g, double ex, double ey, double r, const char* type, const Pal* p, const char* look, bool smallPupil) {
  Col K = p->K;
  auto is = [&](const char* s) { return !strcmp(type, s); };
  if (is("half")) {
    drawEye(g, ex, ey, r, "normal", p, (look && (!strcmp(look, "fc") || !strcmp(look, "q"))) ? "center" : "front", smallPupil);
    double rh = ceil(r);
    for (double hy = ey - rh - 1; hy <= ey - 1; hy++)
      for (double hx = ex - rh - 1; hx <= ex + rh; hx++) {
        double hdx = hx + 0.5 - ex, hdy = hy + 0.5 - ey;
        if (hdx * hdx + hdy * hdy > r * r) continue;
        g->set(hx, hy, hy < ey - 1 ? p->B : K);
      }
    return;
  }
  if (is("shut")) {
    double ms = jmax(2, floor(r));
    for (double sk = -ms; sk < ms; sk++) {
      double sa = fabs(sk + 0.5), sy = ey + 1 + (sa > ms - 1.5 ? 1 : 0);
      g->set(ex + sk, sy, K);
      if (sa < ms - 1.5) g->set(ex + sk, sy - 1, K);
    }
    return;
  }
  if (is("tightL") || is("tightR")) {
    double tr2 = r - 0.3;
    double box[4] = {ex - r - 2, ey - r - 2, ex + r + 2, ey + r + 2};
    g->stamp([&](int x, int y) -> Col { double dx = x + 0.5 - ex, dy = y + 0.5 - ey; return dx * dx + dy * dy <= tr2 * tr2 ? p->B : 0; }, K, box);
    int th = r >= 4 ? 2 : 1, sgn = is("tightL") ? 1 : -1;
    for (int tj = -th; tj <= th; tj++) {
      double tx = ex + sgn * (th - abs(tj)) - (sgn > 0 ? 1 : 0);
      g->set(tx, ey + tj, K); g->set(tx - sgn, ey + tj, K);
    }
    return;
  }
  if (is("calm")) {
    double m1 = jmax(2, floor(r) - 1);
    for (double k1 = -m1; k1 < m1; k1++) {
      double a1 = fabs(k1 + 0.5), y1 = ey - R(a1 * a1 / m1 * 0.9) + 1;
      g->set(ex + k1, y1, K);
      if (a1 < m1 - 1) g->set(ex + k1, y1 + 1, K);
    }
    return;
  }
  if (is("closed")) {
    double m0 = jmax(2, floor(r) - 1);
    for (double k0 = -m0; k0 < m0; k0++) { double a0 = fabs(k0 + 0.5), y0 = ey + R(a0 * 0.9) - 1; g->set(ex + k0, y0, K); g->set(ex + k0, y0 + 1, K); }
    return;
  }
  bool lid = is("sleepy") || is("stone") || is("blink");
  double rr = is("wide") ? r + 0.6 : is("surprised") ? r + 0.9 : r;
  Col base = lid ? p->B : p->W;
  double box[4] = {ex - rr - 2, ey - rr - 2, ex + rr + 2, ey + rr + 2};
  g->stamp([&](int x, int y) -> Col { double dx = x + 0.5 - ex, dy = y + 0.5 - ey; return dx * dx + dy * dy <= rr * rr ? base : 0; }, K, box);
  auto inEye = [&](double x, double y) { double dx = x + 0.5 - ex, dy = y + 0.5 - ey; return dx * dx + dy * dy <= rr * rr; };
  auto put = [&](double x, double y, Col c) { if (inEye(x, y)) g->set(x, y, c); };
  double m = floor(r) - 1;
  const char* lk = knownLook(look) ? look : "fwd";
  if (is("normal") || is("wide") || is("angry") || is("teary") || is("side")) {
    LookV L = lookOf(lk);
    if (is("side")) L = {-1, 0.1};
    int big = is("teary") ? 1 : 0;
    double ps = is("wide") ? 2 : (smallPupil ? 2 : r >= 5.5 ? 4 : r >= 3.7 ? 3 : 2) + big;
    double off = is("wide") ? 0.3 : is("side") ? rr - ps / 2 - 0.4 : jmax(0.5, r - ps / 2 - 1.3);
    double pcx = ex + L.x * off, pcy = ey + L.y * off;
    double px0 = R(pcx - ps / 2), py0 = R(pcy - ps / 2);
    for (int j = 0; j < ps; j++) for (int i = 0; i < ps; i++) put(px0 + i, py0 + j, PUPIL);
    if (ps >= 4) { put(px0, py0, p->W); put(px0 + ps - 1, py0, p->W); put(px0, py0 + ps - 1, p->W); put(px0 + ps - 1, py0 + ps - 1, p->W); }
    if (is("teary")) {
      put(px0 + ps - 1, py0 + ps - 2, p->W);
      for (double i = -ceil(rr); i <= ceil(rr); i++) {
        put(ex + i, ey + ceil(rr) - 1, TEAR);
        if (g->getd(ex + i, ey + ceil(rr) - 2) == p->W) put(ex + i, ey + ceil(rr) - 2, TEAR);
      }
    }
    if (is("wide")) put(ex - 2, ey - 2, p->W);
    if (is("side")) for (double i = -ceil(rr); i <= ceil(rr); i++) { put(ex + i, ey - ceil(rr) + 1, p->B); put(ex + i, ey - ceil(rr) + 2, K); }
    if (is("angry")) for (double i = -ceil(rr); i <= ceil(rr); i++) put(ex + i, ey - ceil(rr) + 1, p->B);
  } else if (is("surprised")) {
    LookV L = lookOf(lk);
    double pcx = ex + L.x * 0.4, pcy = ey + L.y * 0.4;
    double px0 = R(pcx - 1), py0 = R(pcy - 1);
    put(px0, py0, PUPIL); put(px0 + 1, py0, PUPIL); put(px0, py0 + 1, PUPIL); put(px0 + 1, py0 + 1, PUPIL);
  } else if (is("annoyed") || is("smug")) {
    double lidY = is("annoyed") ? ey : ey - 1;
    for (double y = ey - ceil(rr) - 1; y <= ey + ceil(rr); y++)
      for (double x = ex - ceil(rr) - 1; x <= ex + ceil(rr); x++) {
        if (!inEye(x, y)) continue;
        if (y < lidY) g->set(x, y, p->B);
        else if (y == lidY) g->set(x, y, K);
      }
    if (is("smug")) {
      put(ex + 1, ey, PUPIL); put(ex + 2, ey, PUPIL); put(ex + 1, ey + 1, PUPIL); put(ex + 2, ey + 1, PUPIL);
      put(ex + 1, ey - 2, p->D); put(ex - 2, ey - 2, p->D);
    } else {
      for (int i = -1; i <= 1; i++) { put(ex + i, ey + 1, PUPIL); put(ex + i, ey + 2, PUPIL); }
      put(ex - 1, ey + 1, p->W);
    }
  } else if (is("love")) {
    static const char* const H7[] = {".RR.RR.", "RRRRRRR", "RWRRRRR", ".RRRRR.", "..RRR..", "...R..."};
    static const char* const H5[] = {".R.R.", "RRRRR", "RWRRR", ".RRR.", "..R.."};
    int hw = r >= 4.8 ? 7 : 5;
    const char* const* H = hw == 7 ? H7 : H5; int nh = hw == 7 ? 6 : 5;
    double hx = ex - (hw >> 1), hy = ey - (nh >> 1);
    for (int j = 0; j < nh; j++)
      for (int i = 0; H[j][i]; i++) {
        char ch = H[j][i];
        if (ch == '.') continue;
        put(hx + i, hy + j, ch == 'W' ? HEART_L : HEART);
      }
  } else if (is("sparkle")) {
    LookV L = lookOf(lk);
    double sr = jmax(1.6, rr - 1.4);
    double pcx = ex + L.x * 0.5, pcy = ey + L.y * 0.5;
    for (double j = -ceil(rr); j <= ceil(rr); j++)
      for (double i = -ceil(rr); i <= ceil(rr); i++) {
        double ddx = ex + i + 0.5 - pcx, ddy = ey + j + 0.5 - pcy;
        if (ddx * ddx + ddy * ddy <= sr * sr) put(ex + i, ey + j, ddy > sr * 0.35 ? C(0x3a5ab0) : SPARK_P);
      }
    double scx = R(pcx - 1), scy = R(pcy - 1);
    put(scx, scy, p->W); put(scx - 1, scy, p->W); put(scx + 1, scy, p->W); put(scx, scy - 1, p->W); put(scx, scy + 1, p->W);
    put(scx + 2, scy + 2, C(0xffe14a)); put(R(pcx + 1), R(pcy + 1), p->W);
  } else if (is("blink")) {
    for (double k = -m - 1; k <= m; k++) put(ex + k, ey + (fabs(k + 0.5) > m - 0.5 ? 0 : 1), K);
    for (double k = -m + 1; k < m - 1; k++) put(ex + k, ey - 2, p->L);
  } else if (is("x")) {
    for (double k = -m; k < m; k++) { put(ex + k, ey + k, K); put(ex + k, ey - 1 - k, K); }
  } else if (is("dizzy") && smallPupil) {
    static const char* const SP[] = {".KKKK.", "K....K", "K.KK.K", "K..K.K", "K.KK.K", ".K...."};
    for (int j = 0; j < 6; j++)
      for (int i = 0; SP[j][i]; i++)
        if (SP[j][i] == 'K') put(ex + i - 3, ey + j - 3, K);
  } else if (is("dizzy")) {
    for (double a = 0; a < JS_PI * 4.2; a += 0.12) {
      double sr2 = 0.3 + a * (r - 1.6) / (JS_PI * 4.2);
      put(floor(ex + cos(a) * sr2), floor(ey + sin(a) * sr2), K);
    }
  } else if (is("happy")) {
    for (double k = -m; k < m; k++) { double ak = fabs(k + 0.5), yk = ey + R(ak * 0.9); put(ex + k, yk, K); put(ex + k, yk + 1, K); }
  } else if (is("sleepy")) {
    for (double k = -m; k < m; k++) { double bk = fabs(k + 0.5); put(ex + k, ey - (R(bk) - 2), K); }
    put(ex - m - 1, ey - (R(m + 0.5) - 2) - 1, K);
  } else if (is("stone")) {
    for (double k = -m; k < m; k++) put(ex + k, ey, K);
    for (double k = -m + 1; k < m - 1; k++) put(ex + k, ey + 1, p->D);
  }
}

static const char* const EYE_TYPES[] = {"normal", "happy", "x", "dizzy", "smug", "sleepy", "wide", "stone", "angry", "blink", "surprised", "annoyed", "love", "teary", "sparkle", "closed", "side", "calm", "tight"};
static bool eyeTypeKnown(const char* t) { if (!t) return false; for (auto s : EYE_TYPES) if (!strcmp(s, t)) return true; return false; }
static bool openEye(const char* t) {
  static const char* const OE[] = {"normal", "wide", "angry", "teary", "side", "surprised", "sparkle", "half"};
  for (auto s : OE) if (!strcmp(s, t)) return true;
  return false;
}

void drawEyesOnGrid(Grid* g, const Opts& o, const Pal* p, const Eyes& E, bool isFront) {
  const char* type = o.b(F__eye) ? o.str(F__eye) : o.b(F_eyes) ? o.str(F_eyes) : "normal";
  if (!type) type = "normal";
  if (!eyeTypeKnown(type) && !o.b(F__eye)) type = "normal";
  const char* look = o.b(F_look) ? o.str(F_look) : "fwd";
  if (!look) look = "fwd";
  if (isFront && !strcmp(look, "fwd")) look = E.q ? "q" : "fc";
  const char* t2 = !strcmp(type, "tight") ? "tightL" : type;
  const char* t1 = !strcmp(type, "tight") ? "tightR" : type;
  double ey2 = E.hasEy2 ? E.ey2 : E.ey;
  if (E.q) {
    drawEye(g, E.ex1, E.ey, E.r1 ? E.r1 : E.r, t1, p, look, true);
    drawEye(g, E.ex2, ey2, E.r, t2, p, look, true);
  } else {
    drawEye(g, E.ex2, ey2, E.r, t2, p, look, true);
    drawEye(g, E.ex1, E.ey, E.r, t1, p, look, true);
  }
  if (o.b(F__squint) && openEye(type)) {
    double ers[2][3] = {{E.ex2, E.r, ey2}, {E.ex1, E.q ? (E.r1 ? E.r1 : E.r) : E.r, E.ey}};
    for (auto& er : ers) {
      double ex = er[0], rr = er[1], eyy = er[2], rc = ceil(rr) + 2;
      for (double yy = eyy - 1; yy <= eyy + rc; yy++)
        for (double xx = ex - rc; xx <= ex + rc; xx++) {
          double dx = xx + 0.5 - ex, dy = yy + 0.5 - eyy, d2 = dx * dx + dy * dy;
          double lidv = eyy - (fabs(dx) < rr * 0.45 ? 1 : 0);
          if (d2 <= rr * rr) { if (yy > lidv) g->set(xx, yy, p->B); else if (yy == lidv) g->set(xx, yy, p->K); }
          else if (d2 <= (rr + 1.2) * (rr + 1.2) && yy > lidv + 1 && g->getd(xx, yy) == p->K && g->getd(xx, yy + 1) && g->getd(xx, yy - 1)) g->set(xx, yy, p->B);
        }
    }
  }
  if (!strcmp(type, "teary")) {
    double exs[2] = {E.ex2, E.ex1};
    for (int i = 0; i < 2; i++) {
      if (!isFront && i == 0) continue;
      double tx = exs[i] + (isFront ? (i ? 2 : -3) : -2), ty = (i ? E.ey : ey2) + ceil(E.r) + 1;
      g->set(tx, ty, TEAR); g->set(tx, ty + 1, TEAR); g->set(tx + 1, ty + 1, TEAR_D); g->set(tx, ty + 2, TEAR_D);
    }
  }
  const char* brows = o.b(F_brows) ? o.str(F_brows) : nullptr;
  if (!brows && !strcmp(type, "annoyed")) brows = "he";
  if (!brows && !strcmp(type, "angry")) brows = "angry";
  if (!strcmp(type, "smug") && !brows) {
    double c = ceil(E.r);
    g->set(E.ex1 - 2, E.ey - c - 1, p->K); g->set(E.ex1 - 1, E.ey - c - 2, p->K); g->set(E.ex1, E.ey - c - 2, p->K); g->set(E.ex1 + 1, E.ey - c - 2, p->K);
  }
  if (brows && !o.b(F_wrinkles)) drawBrows(g, brows, E, p->K, isFront);
}

}  // namespace kingyo
