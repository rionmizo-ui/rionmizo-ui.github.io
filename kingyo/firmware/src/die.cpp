// die.cpp — 死に際のコマ（sprites.js 2262〜3100行：dieSeq の表・中割り・mixPal・compose・dieMods・dieAnchor・DIE_FX・drawDie）
// 表は tools/die_export.js が sprites.js から作る die_data.h（中割り済み 1300 コマ）
#include "spr.h"
#include "sprites.h"
#include "die_data.h"
#include "die_codex_data.h"
#include <map>
#include <string>

namespace kingyo {

// ---------- 表を引く ----------
int dieSeqIndex(const char* k) {
  if (!k) return -1;
  for (int i = 0; i < DIE_NSEQ; i++) if (!strcmp(DIE_SEQ[i].k, k)) return i;
  return -1;
}
bool dieExists(int k) { return k >= 0 && k < DIE_NSEQ; }
int dieHold(int k) { return dieExists(k) ? DIE_SEQ[k].hold : 0; }
int dieSub(int k) { return dieExists(k) ? DIE_SEQ[k].sub : 1; }
int dieFps(int k) { return dieExists(k) ? DIE_SEQ[k].fps : 12; }

// ---------- 色 ----------
static Col hexMix(Col a, Col b, real k) {
  int r = (int)R(((a >> 16) & 255) * (1 - k) + ((b >> 16) & 255) * k);
  int g = (int)R(((a >> 8) & 255) * (1 - k) + ((b >> 8) & 255) * k);
  int bl = (int)R((a & 255) * (1 - k) + (b & 255) * k);
  return C((uint32_t)(r << 16 | g << 8 | bl));
}
// RED_P DUCK_P MOSS_P BUG_P BOIL_P（die_export.js の名前と同じ）
static const Pal* diePal(const char* n) {
  static const Pal RED = {C(0xff4a3a), C(0xd0281e), C(0xff9a7a), C(0xffc4a8), C(0xff6040), C(0xfffaf0), O, 0, 0, 0, 0};
  static const Pal DUCK = {C(0xffd83a), C(0xe0a820), C(0xfff27a), C(0xfff4b0), C(0xffe060), C(0xfffaf0), O, 0, 0, 0, 0};
  static const Pal MOSS = {C(0x6a9a3a), C(0x4a7a2a), C(0x9ac25a), C(0xc8dc98), C(0x7aaa4a), C(0xfffaf0), O, 0, 0, 0, 0};
  static const Pal BUG = {C(0xff2aa0), C(0x20e8ff), C(0xffff40), C(0xffffff), C(0x20e8ff), C(0xffffff), C(0x000000), 0, 0, 0, 0};
  static const Pal BOIL = {C(0xff5040), C(0xd8302a), C(0xff9a80), C(0xffd0c0), C(0xff6a50), C(0xffffff), FK, 0, 0, 0, 0};
  if (!strcmp(n, "red")) return &RED; if (!strcmp(n, "duck")) return &DUCK; if (!strcmp(n, "moss")) return &MOSS;
  if (!strcmp(n, "bug")) return &BUG; if (!strcmp(n, "boil")) return &BOIL;
  return nullptr;
}
static const Pal* dieTarget(const char* t, int col) {
  if (t[0] == '@') { const Pal* p = diePal(t + 1); if (p) return p; }
  if (!strcmp(t, "old")) return &PAL[OLDPAL[col]];
  if (const Pal* p = fishPal(t)) return p;
  int id = palIdByName(t); if (id >= 0) return &PAL[id];
  return &FISH_PALETTES[CO_orange];
}
static const Pal* mixPal(int col, const char* t, real k) {
  const Pal* from = &FISH_PALETTES[col];
  const Pal* to = dieTarget(t, col);
  if (k >= 1) return to;
  static std::map<std::string, Pal> memo;
  char key[64]; snprintf(key, sizeof key, "%d|%s|%.17g", col, t, k);
  auto it = memo.find(key); if (it != memo.end()) return &it->second;
  Pal r; memset(&r, 0, sizeof r);
  r.B = hexMix(from->B, to->B, k); r.D = hexMix(from->D, to->D, k); r.L = hexMix(from->L, to->L, k);
  r.P = hexMix(from->P, to->P, k); r.F = hexMix(from->F, to->F, k); r.W = hexMix(from->W, to->W, k);
  r.VF = hexMix(from->VF, to->VF ? to->VF : to->F, k);
  r.K = k > 0.6 ? to->K : from->K;
  return &(memo[key] = r);
}

// ---------- 体の作りかえ（dieMods）。いま描いているコマを g_pose で受けわたす ----------
static const DiePose* g_pose = nullptr;
static Grid* compose(Grid* A, Grid* B, real th) {   // x のしきい値で A と B を合成（wipe 用）
  const int* a = bbox(A); int a0 = a[0], a1 = a[1], a2 = a[2], a3 = a[3];
  const int* b = bbox(B);
  int x0 = std::min(a0, b[0]) - 1, y0 = std::min(a1, b[1]) - 1, x1 = std::max(a2, b[2]) + 1, y1 = std::max(a3, b[3]) + 1;
  Grid* G = new Grid(x1 - x0, y1 - y0, -x0, -y0);
  G->K = A->K; G->keep[0] = A->keep[0]; G->keep[1] = A->keep[1]; G->nkeep = A->nkeep; G->keepSep = A->keepSep;
  for (int y = y0; y < y1; y++) for (int x = x0; x < x1; x++) {
    bool pick = x + 0.5 + 1.6 * sin(y * 0.9) < th;
    Col c = pick ? B->get(x, y) : A->get(x, y);
    if (c) G->set(x, y, c);
  }
  return G;
}
static Grid* dieGm(Grid* g, const Opts& o, const Stage& S, int frame, int tframe, bool isFront) {
  const DiePose* P = g_pose; if (!P) return g;
  if (P->wipe) {
    Opts w; w.parse(P->wipe);
    Opts ob = merge(o, w); ob.pal = nullptr; ob.v[F__pal].t = V_NULL; ob.gm = nullptr; ob.v[F__gm].t = V_NULL;
    Grid* gB = isFront ? buildFront(ob, frame, S, tframe) : buildFish(ob, frame, S, nullptr, tframe);
    real lo = S.tb - S.tl - 5, hi = S.cx + S.rx + 5, th = lo + (hi - lo) * P->wipeK;
    Grid* gc = compose(g, gB, th); delete g; delete gB; g = gc;   // 元の2枚はもう使わない（キャッシュに入るのは合成したほう）
  }
  if (P->beak) {
    int L = P->beak; Eyes E = eyeCenters(S, o); real my = R(S.ry * 0.16) + 1, bx = E.front - 2 + L * 0.5;
    real box[4] = {bx - L - 3, my - 5, bx + L + 3, my + 5};
    g->stamp([&](int x, int y) -> Col {
      real dx = (x + 0.5 - bx) / (L * 0.62 + 1.5), dy = (y + 0.5 - my) / (1.6 + L * 0.2);
      if (dx * dx + dy * dy > 1) return 0;
      return y + 0.5 > my + 0.3 ? C(0xe0761a) : (y + 0.5 < my - 1 && x < bx) ? C(0xffc060) : C(0xff9a2a);
    }, O, box);
    for (int k = 1; k < L; k++) g->set((int)R(bx - L * 0.62 + k), (int)my, C(0xb85a10));
  }
  if (P->wing) {
    int n = P->wing; real wx = S.cx - 9 + n * 0.5, wy = 2, ru = 3 + n * 1.5, rv = 2 + n * 0.6, a = 0.25 + n * 0.08, c = cos(a), s = sin(a);
    real box[4] = {wx - ru - 2, wy - ru - 2, wx + ru + 2, wy + ru + 2};
    g->stamp([&](int x, int y) -> Col {
      real dx = x + 0.5 - wx, dy = y + 0.5 - wy, u = c * dx + s * dy, v = -s * dx + c * dy;
      if (u * u / (ru * ru) + v * v / (rv * rv) > 1) return 0;
      if (u < -ru * 0.3 && (x & 1) == 0 && v > -rv * 0.3) return C(0xe0a820);
      return v < -rv * 0.3 ? C(0xfff6b0) : C(0xffe060);
    }, O, box);
  }
  if (P->spikes) {
    int n = P->spikes; const Col* AC = ACCENT[colorOf(o)]; real top = -R(S.ry) + 1;
    Pt tri[4][3];
    for (int i = 0; i < 4; i++) { real bx = S.cx - 13 + i * 5; tri[i][0] = {bx - 2, top + 1}; tri[i][1] = {bx + 2, top + 1}; tri[i][2] = {bx - 1, top - n - (i == 1 ? 1 : 0)}; }
    real box[4] = {S.cx - 18, top - n - 3, S.cx + 8, top + 2};
    g->stamp([&](int x, int y) -> Col { for (int j = 0; j < 4; j++) if (inPoly(x + 0.5, y + 0.5, tri[j], 3)) return (x & 1) ? AC[0] : AC[1]; return 0; }, O, box);
    Eyes E = eyeCenters(S, o); int hx = (int)E.ex2, hy = (int)(E.ey - R(E.r) - 1);
    for (int k = 0; k < std::min(4, n); k++) { g->set(hx - 1 - k, hy - k, C(0xfff0b0)); g->set(hx - k, hy - k, C(0xc8a040)); }
    int my = (int)R(S.ry * 0.16) + 2;
    for (int w = 0; w < n + 1; w++) g->set((int)E.front + w, my + 1 + (w >> 1), AC[1]);
  }
  return g;
}

// ---------- 魚の各部の画面位置（dieAnchor） ----------
struct DieA { real x, y, y0, sc, w, h; int dir; real nose[2], top[2], tail[2], tip[2], eye[2], belly[2]; };
static DieA dieAnchor(const Opts& q, real X, real Y) {
  const Stage& S = STAGES[stageOf(q)];
  int dir = q.num(F_dir) < 0 ? -1 : 1; real sc = q.num(F_scale);
  real fx = q.isNull(F_sx) ? 1 : q.nor(F_sx, 1), fy = q.isNull(F_sy) ? 1 : q.nor(F_sy, 1);
  real rot = q.b(F_rot) ? q.num(F_rot) : 0, cs = cos(rot), sn = sin(rot); bool front = q.b(F_front), flip = q.b(F_flip);
  auto pt = [&](real dx, real dy, real* out) { real u = dir * dx * fx * sc, v = (flip ? -dy : dy) * fy * sc; out[0] = R(X + cs * u - sn * v); out[1] = R(Y + sn * u + cs * v); };
  DieA A; A.x = R(X); A.y = R(Y); A.dir = dir; A.sc = sc;
  if (front) { A.nose[0] = X; A.nose[1] = R(Y + 3 * sc); } else pt(S.cx + S.rx - S.vc, R(S.ry * 0.16) + 1, A.nose);
  if (front) { A.top[0] = X; A.top[1] = R(Y - (S.ry + 2) * sc * fy); } else pt(S.cx - 2 - S.vc, -S.ry - 3, A.top);
  Eyes E = eyeCenters(S, q);
  if (front) { A.tip[0] = X; A.tip[1] = Y; } else pt(S.tb - S.tl - S.vc, 0, A.tip);
  if (front) { A.tail[0] = X; A.tail[1] = Y; } else pt(S.tb - S.tl * 0.6 - S.vc, 0, A.tail);
  if (front) { A.eye[0] = X; A.eye[1] = R(Y + E.ey * sc); } else pt(E.ex1 - S.vc, E.ey, A.eye);
  if (front) { A.belly[0] = X; A.belly[1] = R(Y + S.ry * 0.6 * sc); } else pt(S.cx - S.vc, S.ry * 0.7, A.belly);
  A.w = (S.rx + 10) * sc * fx; A.h = (S.ry + 2) * sc * fy;
  return A;
}

// ---------- コマごとの演出（DIE_FX） ----------
static void star4(Canvas& ctx, real x, real y, real r, Col col, Col c2 = 0) {
  rectc(ctx, x, y - r, 1, r * 2 + 1, col); rectc(ctx, x - r, y, r * 2 + 1, 1, col);
  if (c2) rectc(ctx, x, y, 1, 1, c2);
}
static Grid* SKULL() {
  static Grid* g = nullptr;
  if (!g) g = artL({".ooooo.", "oWWWWWo", "oWKWKWo", "oWWWWWo", ".oWKWo.", ".oWWWo.", "..ooo.."}, Legend()('o', C(0x2a1a40))('W', C(0xf4f0ff))('K', C(0x2a1a40)));
  return g;
}
static Grid* SCALE1() {
  static Grid* g = nullptr;
  if (!g) g = artL({"..ooo..", ".oLLBo.", "oLBBBDo", "oBBDBDo", "oBDBDDo", ".oDDDo.", "..ooo.."}, Legend()('o', C(0x9a4a10))('L', C(0xffc070))('B', C(0xf08a30))('D', C(0xd4661f)));
  return g;
}
void drawScale(Canvas& ctx, real x, real y, real rot) { BlitOpt bo; bo.rot = rot; blit(ctx, SCALE1(), x, y, bo); }
static void alphaEllipse(Canvas& ctx, real x, real y, real rx, real ry, Col col, real a) {
  real a0 = ctx.globalAlpha; ctx.globalAlpha = a0 * a; ellipse(ctx, x, y, rx, ry, col); ctx.globalAlpha = a0;
}

static void dieFx(Canvas& ctx, int id, const DieA& A, int k) {
  const Col WH = C(0xffffff);
  switch (id) {
    case DFX_snip: {
      real tx = A.tail[0], ty = A.tail[1];
      for (int i = 0; i < 3; i++) rectc(ctx, tx - 3 + i * 3, ty - 6 - (i & 1) * 2 - k, 2, 1, WH);
      rectc(ctx, tx - 1, ty - 9 - k, 1, 3, WH); rectc(ctx, tx + 2, ty - 9 - k, 1, 3, WH);
      for (int j = 0; j < 2 + k; j++) { real fx = tx + R((hash(j, 31) - 0.5) * 14), fy = ty + 4 + j * 4 + k * 2; rectc(ctx, fx, fy, 2, 1, C(0xff9512)); rectc(ctx, fx + 1, fy + 1, 1, 1, C(0xe06a00)); }
      break;
    }
    case DFX_zap: {
      real x0 = A.top[0] + 5, y0 = A.top[1] - 34, x1 = A.top[0], y1 = A.top[1] - 2, pts[7][2];
      pts[0][0] = x0; pts[0][1] = y0;
      for (int i = 1; i < 6; i++) { pts[i][0] = R(x0 + (x1 - x0) * i / 6 + ((i & 1) ? 4 : -4)); pts[i][1] = R(y0 + (y1 - y0) * i / 6); }
      pts[6][0] = x1; pts[6][1] = y1;
      if (k) alphaEllipse(ctx, A.x, A.y, A.w * 0.9 + 6, A.h + 8, C(0xfff8a0), 0.35);
      struct Ly { int w; Col c; } LS[3] = {{k ? 4 : 3, C(0xc88a00)}, {k ? 2 : 1, C(0xffe23a)}, {1, WH}};
      for (auto& L : LS) for (int j = 0; j < 6; j++) {
        real* p0 = pts[j]; real* p1 = pts[j + 1]; real n = std::max(fabs(p1[0] - p0[0]), fabs(p1[1] - p0[1]));
        for (int s = 0; s <= n; s++) rectc(ctx, R(p0[0] + (p1[0] - p0[0]) * s / n) - (L.w >> 1), R(p0[1] + (p1[1] - p0[1]) * s / n), L.w, 1, L.c);
      }
      break;
    }
    case DFX_shiver:
      for (int s = -1; s <= 1; s += 2) for (int i = 0; i < 3; i++) rectc(ctx, A.x + s * R(A.w * 0.8 + 3 + ((i + k) & 1)), A.y - 4 + i * 4, 1, 2, WH);
      break;
    case DFX_drops:
      for (int i = 0; i < 6; i++) { real an = -JS_PI * (0.15 + i * 0.14), d = 8 + k * 6 + (i & 1) * 3; drawDrop(ctx, A.x + R(cos(an) * (A.w * 0.6 + d)), A.y + R(sin(an) * (A.h * 0.6 + d)) + k * 2); }
      break;
    case DFX_burst: {
      real r0 = R(A.w * 0.75 + 2), L = 4 + k * 3;
      if (k) alphaEllipse(ctx, A.x, A.y, A.w * 0.9 + 4, A.h + 6, WH, 0.3);
      for (int i = 0; i < 8; i++) {
        real an = i / 8.0 * JS_PI * 2 + 0.2, ca = cos(an), sa = sin(an);
        for (int d = 0; d < L; d++) rectc(ctx, R(A.x + ca * (r0 + d)), R(A.y + sa * (r0 * 0.7 + d)), 1, 1, d < L / 2 ? WH : C(0xfff27a));
      }
      star4(ctx, A.x - R(A.w * 0.6), A.y - R(A.h + 2), 2 + k, WH, C(0xfff27a)); star4(ctx, A.x + R(A.w * 0.55), A.y + R(A.h * 0.4), 1 + k, WH);
      break;
    }
    case DFX_glint: {
      real gx = A.x - R(A.w * 0.55) + k * 6, gy = A.y - R(A.h + 1) + k * 2;
      star4(ctx, gx, gy, 3 - k, WH, C(0xc4eaf8));
      for (int i = 0; i < 4; i++) rectp(ctx, gx + 3 + i + k * 10, gy + 4 + i, 1, 1, RGBA(255, 255, 255, 0.8));
      break;
    }
    case DFX_frost:
      for (int i = 0; i < 3 + k * 2; i++) {
        real fx2 = A.tail[0] + R((hash(i, 11) - 0.5) * 20 * A.sc) + A.dir * R(i * 3 * A.sc), fy2 = A.y + R((hash(i, 13) - 0.5) * A.h * 2);
        star4(ctx, fx2, fy2, i % 3 == 0 ? 1 : 0, WH);
      }
      break;
    case DFX_petals:
      for (int i = 0; i < 8; i++) {
        real px = A.top[0] + R((hash(i, 21) - 0.5) * 30 * A.sc + (k ? (i - 4) * 2 : 0)), py = A.top[1] - R(10 * A.sc) + R(hash(i, 23) * 10 * A.sc) + k * 6 + (i & 1) * k * 3;
        rectc(ctx, px, py, 2, 1, (i & 1) ? C(0xff8ab0) : C(0xffd0e0)); rectc(ctx, px + (i & 1), py + 1, 1, 1, C(0xe8508a));
      }
      break;
    case DFX_steam:
      for (int i = 0; i <= k; i++) {
        real sx = A.top[0] - A.dir * R((4 - i * 3) * A.sc), sy = A.top[1] - R((2 + i * 5 + k * 2) * A.sc), r = 1.5 + i * 0.5 + k * 0.4;
        ellipse(ctx, sx, sy, r + 1, r + 0.6, C(0xc8d8e0)); ellipse(ctx, sx, sy - 1, r, r, WH);
      }
      break;
    case DFX_flame:
      drawFlame(ctx, A.nose[0] + A.dir * 2, A.nose[1], A.dir, 0.15 + k * 0.2);
      if (k) drawFlame(ctx, A.nose[0] + A.dir * 8, A.nose[1] - 1, A.dir, 0.45);
      for (int i = 0; i < 3; i++) rectc(ctx, A.tail[0] - A.dir * (6 + i * 4), A.y - 4 + i * 4, 3 + k * 2, 1, WH);
      break;
    case DFX_puff:
      for (int i = 0; i < 6; i++) {
        real an = i / 6.0 * JS_PI * 2 + 0.4, px = A.x + R(cos(an) * A.w * 0.8), py = A.y + R(sin(an) * (A.h + 3));
        ellipse(ctx, px, py, 3, 2.4, C(0x5a5048)); ellipse(ctx, px - 1, py - 1, 2, 1.6, C(0x8a8078));
      }
      break;
    case DFX_spark:
      for (int i = 0; i < 6; i++) {
        real an = i / 6.0 * JS_PI * 2 + k * 0.7, px = A.x + R(cos(an) * (A.w * 0.7 + 4)), py = A.y + R(sin(an) * (A.h + 4));
        rectc(ctx, px, py, 2, 1, C(0xfff27a)); rectc(ctx, px + 1, py + 1, 2, 1, C(0xffd83a)); rectc(ctx, px + 2, py + 2, 1, 1, WH);
      }
      break;
    case DFX_bubbles:
      for (int i = 0; i < 4; i++) drawBubble(ctx, A.x + R((hash(i, 31 + k) - 0.5) * A.w * 2), A.y - R(hash(i, 33) * A.h * 1.4) - k * 3, (i & 1) ? 1 : 2);
      star4(ctx, A.x + R((k - 1) * 8), A.y - R(A.h + 3), 1, WH);
      break;
    case DFX_spin:
      for (int i = 0; i < 10; i++) {
        real an = k * 2.1 + i * 0.22, px = A.x + R(cos(an) * (A.w * 0.8 + 3)), py = A.y + R(sin(an) * (A.h + 3));
        rectc(ctx, px, py, 1, 1, i < 5 ? WH : C(0xbff4ea));
      }
      break;
    case DFX_squeeze:
      for (int i = -1; i <= 1; i += 2) for (int j = 0; j < 3; j++) rectc(ctx, A.x + i * R(A.w * 0.75 + 2 + j), A.y - 3 + j * 3, 2, 1, WH);
      break;
    case DFX_speed: {
      real bx = k ? A.nose[0] + A.dir * 3 : A.tail[0] - A.dir * 6;
      for (int i = 0; i < 4; i++) { real L = 6 + (i & 1) * 4; rectc(ctx, k ? (A.dir > 0 ? bx : bx - L) : (A.dir > 0 ? bx - L : bx), A.y - 7 + i * 4, L, 1, WH); }
      break;
    }
    case DFX_stars: drawStars(ctx, A.nose[0] - A.dir * 3, A.top[1] - 2, 0.2 + k * 0.3); break;
    case DFX_sneeze:
      for (int i = 0; i < 9; i++) { real d = 3 + hash(i, 41) * 14, px = A.nose[0] + A.dir * R(d), py = A.nose[1] + R((hash(i, 43) - 0.5) * d * 0.7); rectc(ctx, px, py, (i & 1) ? 2 : 1, 1, C(0xe8fff8)); }
      for (int j = 0; j < 3; j++) rectc(ctx, A.nose[0] + A.dir * (4 + j * 5), A.nose[1] - 5 - j, 1, 3, WH);
      break;
    case DFX_soul: {
      real a0 = ctx.globalAlpha; ctx.globalAlpha = a0 * (0.45 + k * 0.3);
      drawSoul(ctx, A.top[0], A.top[1] - R((2 + k * 8) * A.sc), 0.3 + k * 0.4, (0.45 + k * 0.25) * std::min(1.0, A.sc));
      ctx.globalAlpha = a0;
      break;
    }
    case DFX_skull: {
      real bx = A.top[0] + A.dir * 2, by = A.top[1] - 6 - k * 6;
      drawBubble(ctx, bx, by, 6); blit(ctx, SKULL(), bx, by);
      if (k) drawBubble(ctx, bx - A.dir * 9, by + 8, 2);
      break;
    }
    case DFX_gulp:
      ellipse(ctx, A.belly[0], A.belly[1] - 2, 2.5, 2, C(0xffe0b0));
      rectc(ctx, A.nose[0] - A.dir * 4, A.nose[1] - 9, 1, 3, WH); rectc(ctx, A.nose[0] - A.dir * 2, A.nose[1] - 10, 1, 3, WH);
      break;
    case DFX_growl: {
      real gx = A.belly[0], gy = A.belly[1] + 6 + k;
      for (int i = 0; i < 7; i++) rectc(ctx, gx - 6 + i * 2, gy + ((i + k) & 1), 2, 1, WH);
      for (int j = 0; j < 5; j++) rectc(ctx, gx - 4 + j * 2, gy + 3 + ((j + k + 1) & 1), 2, 1, C(0xe8fff8));
      break;
    }
    case DFX_sparkle: drawSparkles(ctx, A.x, A.y, 0.1 + k * 0.3, R(A.w * 0.9)); break;
    case DFX_sand:
      for (int i = 0; i < 8; i++) { real px = A.x + R((hash(i, 61) - 0.5) * 30 * A.sc), py = A.y0 - R(hash(i, 63) * 10 * A.sc) - k * 2 + R(i * 0.5); rectc(ctx, px, py, 1 + (i & 1), 1, i % 3 ? SAND : SAND_D); }
      break;
    case DFX_spores:
      for (int i = 0; i < 6 + k * 2; i++) rectc(ctx, A.x + R((hash(i, 71) - 0.5) * A.w * 2), A.y + R((hash(i, 73) - 0.5) * A.h * 2.4) - k * 2, 1, 1, (i & 1) ? C(0x9ac25a) : C(0x5a8a2a));
      break;
    case DFX_pops:
      for (int i = 0; i <= k; i++) { real px = A.belly[0] + A.dir * R((i - 1) * 9 * A.sc), py = A.belly[1] + R((6 + i * 3) * A.sc); drawPop(ctx, px, py, 5 + i, 0.3 + k * 0.2); }
      drawMark(ctx, A.top[0] - A.dir * 8, A.top[1] - 2, "heart", 0, A.sc);
      break;
    default: break;   // DIE_FX にない名前（poof など）は JS でも何も描かない
  }
}

// ---------- 小物（完成形の代わりに描く絵） ----------
static Grid* hermitMound() {
  static Grid* g = nullptr;
  if (g) return g;
  g = new Grid(52, 17, 26, 5);
  for (int x = -26; x < 26; x++) {
    int top = (int)R(-4 + 12 * pow(fabs(x + 0.5) / 26, 2));
    for (int y = top; y < 12; y++) {
      real hv = hash(x + 50, y + 50);
      g->set(x, y, y == top ? C(0x8a5228) : hv > 0.88 ? SAND_D : hv < 0.08 ? C(0xffd8a0) : SAND);
    }
  }
  return g;
}
static Grid* EYEBALL() {
  static Grid* g = nullptr;
  if (!g) g = artL({"...ooo...", "..oWWWo..", ".oWWWWWo.", "oWrWKKKWo", "oWWKKhKWo", "orWKKKKWo", "oWrWKKWWo", ".oWWWrWo.", "..ooooo.."},
    Legend()('o', O)('W', C(0xffffff))('K', C(0x111111))('h', C(0xffffff))('r', C(0xe06060)));
  return g;
}
static bool pE(int x, int y, real cx, real cy, real rx, real ry) { real a = (x + 0.5 - cx) / rx, b = (y + 0.5 - cy) / ry; return a * a + b * b <= 1; }
static Col shade3(int x, int y, real cx, real cy, real ry, Col base, Col dark, Col light) { real py = y + 0.5 - cy; return py > ry * 0.38 ? dark : (py < -ry * 0.45 && x + 0.5 < cx) ? light : base; }
static void popEye(Grid* g, real cx, real cy, real r, real look) {
  real box[4] = {cx - r - 2, cy - r - 2, cx + r + 2, cy + r + 2};
  g->stamp([&](int x, int y) -> Col { return pE(x, y, cx, cy, r, r) ? C(0xffffff) : 0; }, FK, box);
  real lx = R(cx - 1 + look), ly = R(cy - 0.5);
  g->set(lx, ly, FK); g->set(lx + 1, ly, FK); g->set(lx, ly + 1, FK); g->set(lx + 1, ly + 1, FK); g->set(lx, ly, C(0xffffff));
}
static Grid* duckToy() {   // buildDuckToy
  static Grid* g = nullptr;
  if (g) return g;
  g = new Grid(36, 30, 17, 16); const Col Y = C(0xffd83a), D = C(0xf0a818), Lc = C(0xfff6a8);
  { real b[4] = {-16, -6, 14, 13}; g->stamp([&](int x, int y) -> Col { return pE(x, y, 0, 4, 12, 7.5) || pE(x, y, -10, -1, 4, 4) ? shade3(x, y, 0, 4, 7.5, Y, D, Lc) : 0; }, FK, b); }
  { real b[4] = {-4, -14, 12, 2}; g->stamp([&](int x, int y) -> Col { return pE(x, y, 4, -6, 6.5, 6) ? shade3(x, y, 4, -6, 6, Y, D, Lc) : 0; }, FK, b); }
  { real b[4] = {6, -8, 18, 0}; g->stamp([&](int x, int y) -> Col { return pE(x, y, 12, -4, 4.5, 2.3) ? (y + 0.5 > -4 ? C(0xe86a20) : C(0xff9a3a)) : 0; }, FK, b); }
  for (int i = 9; i <= 15; i++) g->set(i, -4, C(0xc04a10));
  popEye(g, 4, -8, 3.5, 1); popEye(g, 9, -8, 2.9, 1); g->set(4, -4, C(0xff8aa0)); g->set(5, -4, C(0xff8aa0));
  { real b[4] = {-7, 0, 5, 8}; g->stamp([&](int x, int y) -> Col { return pE(x, y, -1, 4, 5, 3) ? (y + 0.5 > 4 ? C(0xf0a818) : C(0xffe060)) : 0; }, FK, b); }
  g->set(-6, 1, C(0xffffff)); g->set(-5, 0, C(0xffffff)); g->set(1, -10, C(0xffffff)); g->set(2, -11, C(0xffffff));
  return g;
}
static Grid* STARF() {
  static Grid* g = nullptr;
  if (g) return g;
  g = new Grid(30, 30, 15, 15); Pt pts[10];
  for (int i = 0; i < 10; i++) { real a = -JS_PI / 2 + i * JS_PI / 5, r = (i & 1) ? 5.5 : 12; pts[i] = {cos(a) * r, sin(a) * r + 1}; }
  { real b[4] = {-13, -12, 13, 13}; g->stamp([&](int x, int y) -> Col { real px = x + 0.5, py = y + 0.5; return inPoly(px, py, pts, 10) ? (py < -2 && px < 0 ? C(0xfff27a) : py > 4 ? C(0xf0b020) : C(0xffd23a)) : 0; }, C(0x8a5a08), b); }
  { real b[4] = {-6, -4, 6, 2}; g->stamp([&](int x, int y) -> Col { real px = x + 0.5, py = y + 0.5; return ((px + 3) * (px + 3) + (py + 1) * (py + 1) < 5.5 || (px - 3) * (px - 3) + (py + 1) * (py + 1) < 5.5) ? C(0xffffff) : 0; }, FK, b); }
  g->set(-3, -1, C(0x000000)); g->set(3, -1, C(0x000000));
  { real b[4] = {-3, 2, 3, 6}; g->stamp([&](int x, int y) -> Col { real px = x + 0.5, py = y + 0.5; return px * px / 7 + (py - 4) * (py - 4) / 2.5 < 1 ? LIP : 0; }, FK, b); }
  g->set(-1, 4, SLIT); g->set(0, 4, SLIT); g->set(-6, 2, BLUSH); g->set(6, 2, BLUSH);
  return g;
}
void drawFishStar(Canvas& ctx, real x, real y, real t, real s) {
  if (!std::isfinite(t)) t = 0; if (!s) s = 1; int tw = (int)floor(t * 4) % 4;
  BlitOpt bo; bo.scale = s; blit(ctx, STARF(), x, y, bo);
  real L = R((3 + (tw == 1 ? 3 : tw == 3 ? 1 : 2)) * s), x0 = R(x + 12 * s), y0 = R(y - 11 * s);
  star4(ctx, x0, y0, L, C(0xffffff), C(0xfff27a));
  if (tw & 1) star4(ctx, R(x - 13 * s), R(y + 8 * s), R(2 * s), C(0xfff8c0));
}

// ---------- ゆでられた：赤い体＋頭に手ぬぐい＋湯気（sprites.js 2611・2710行） ----------
static void drawTowel(Canvas& ctx, real x, real y) {
  x = R(x); y = R(y);
  rectc(ctx, x - 7, y - 4, 15, 5, O); rectc(ctx, x - 6, y - 5, 13, 1, O);
  rectc(ctx, x - 6, y - 4, 13, 4, C(0xffffff)); rectc(ctx, x - 6, y - 2, 13, 1, C(0x5a9ae8)); rectc(ctx, x - 6, y - 1, 13, 1, C(0xdfe8f4));
}
static real toFixed2(real a) { char b[32]; snprintf(b, sizeof b, "%.2f", a); return strtod(b, nullptr); }
void drawBoiled(Canvas& ctx, real x, real y, const Opts& o) {
  real sc = o.isTrue(F_scale) ? 2 : o.nor(F_scale, 1);
  Opts q = o; q.setb(F_boiled, false); q.pal = diePal("boil"); q.v[F__pal].t = V_NUM;
  char dk[64]; snprintf(dk, sizeof dk, "%sbo", o.str(F__dk) ? o.str(F__dk) : ""); q.set(F__dk, intern(dk));
  drawFish(ctx, x, y, q);
  Opts qa = q; qa.set(F_scale, sc);
  DieA A = dieAnchor(qa, x, y);
  drawTowel(ctx, A.top[0] - A.dir * R(1 * sc), A.top[1] + R(3 * sc));
  if (!o.isFalse(F_fx) && !o.isFalse(F_steam)) {
    real tt = o.nor(F_t, 0);
    for (int i = 0; i < 3; i++) {
      real ph = fmod(tt * 0.8 + i / 3.0, 1.0), rr = R(1 + ph * 2);
      ellipseP(ctx, A.top[0] + R((i - 1) * 7 * sc + sin(ph * 6 + i) * 2), A.top[1] - R((4 + ph * 14) * sc), rr, rr, RGBA(255, 255, 255, toFixed2(0.8 * (1 - ph))));
    }
  }
}
// ---------- 写真になった：ポラロイド（2632行） ----------
void drawPolaroid(Canvas& ctx, real x, real y, const Opts& o) {
  real sc = o.isTrue(F_scale) ? 2 : o.nor(F_scale, 1);
  real sxv = o.num(F_sx), sxm = o.isNull(F_sx) || !std::isfinite(sxv) ? 1 : std::max(0.15, std::min(2.0, o.nor(F_sx, 1)));
  x = R(x); y = R(y);
  real hw = std::max(1.0, R(15 * sc * sxm)), hh = R(18 * sc), py0 = y - hh + R(3 * sc), ph = R(25 * sc);
  rectc(ctx, x - hw - 1, y - hh, hw * 2 + 3, hh * 2 + 1, O); rectc(ctx, x - hw, y - hh - 1, hw * 2 + 1, hh * 2 + 3, O);
  rectc(ctx, x - hw, y - hh, hw * 2 + 1, hh * 2 + 1, CREAM);
  real iw = std::max(0.0, hw - R(3 * sc));
  if (iw > 0) {
    rectc(ctx, x - iw, py0, iw * 2 + 1, ph, C(0x7ad8c4)); rectc(ctx, x - iw, py0 + ph - R(5 * sc), iw * 2 + 1, R(5 * sc), C(0xf0b070));
    ctx.save(); ctx.beginPath(); ctx.rect(x - iw, py0, iw * 2 + 1, ph); ctx.clip();
    Opts f; f.copyField(o, F_color); f.copyField(o, F_stage); f.setb(F_front, true);
    f.set(F_eyes, o.b(F_photoEyes) ? o.str(F_photoEyes) : "surprised"); f.set(F_mouth, o.b(F_photoMouth) ? o.str(F_photoMouth) : "o");
    f.set(F_scale, 0.62 * sc).set(F_sx, sxm).set(F_t, 0);
    drawFish(ctx, x, py0 + R(13 * sc), f);
    ctx.restore();
    if (sxm > 0.6) { rectp(ctx, x - iw + 1, py0 + 1, 3, 1, RGBA(255, 255, 255, 0.8)); rectp(ctx, x - iw + 1, py0 + 2, 1, 2, RGBA(255, 255, 255, 0.8)); }
    rectc(ctx, x - iw, py0 + ph, iw * 2 + 1, 1, C(0xba9e84));
  }
  if (sxm > 0.7 && sc >= 1) {
    rectc(ctx, x - R(8 * sc), y + hh - R(5 * sc), R(5 * sc), 1, C(0x8a7a6a)); rectc(ctx, x - R(1 * sc), y + hh - R(6 * sc), R(9 * sc), 1, C(0x8a7a6a));
  }
}

// ---------- Codex が描いた死に際のコマ（die_codex_data.h。tools/codex_die2h.py） ----------
extern bool useSpriteFish;   // fish_draw.cpp。PC のテスト（JS と同じ絵か比べる）では false → 今までの描き方
bool useCodexDie = false;    // 2026-12-21 ユーザーの希望で Codex の前の絵に戻した。true にすると Codex の新しい絵（カード 46 枚・死ぬ場面 44 種）
static int codexSeq(const char* k) {
  for (int i = 0; i < DCX_N; i++) if (!strcmp(DCX[i].k, k)) return i;
  return -1;
}
bool codexHasSeq(const char* k) { return useSpriteFish && useCodexDie && codexSeq(k) >= 0; }   // 台本が「新しい絵のコマで動かすか」を決めるのに使う
static void codexMap(Col* map, int col) {   // 色の番号 → 色。だいだいは絵の色のまま、ほかの体色は体とお腹を塗りかえる
  for (int i = 0; i < DCX_NPAL; i++) map[i] = C(DCX_PAL[i]);
  if (col > CO_orange && col < CO_COUNT) { map[DCX_BODY] = FISH_PALETTES[col].B; map[DCX_BELLY] = FISH_PALETTES[col].P; }
}
static Grid* codexFrame(int s, int m, int col) {   // s 番の m コマ目を体色 col で
  static std::map<int, Grid*> memo;
  int key = (s * 64 + m) * CO_COUNT + col;
  auto it = memo.find(key);
  if (it != memo.end()) return it->second;
  const DcxSeq& D = DCX[s];
  Grid* g = new Grid(D.w, D.h, D.ox, D.oy);
  Col map[256];
  codexMap(map, col);
  map[0] = 0;   // 透明
  const uint8_t* p = DCX_RLE + D.ofs[m];
  for (int i = 0, N = D.w * D.h; i < N; p += 2) for (int r = p[0] + 1; r-- && i < N;) g->c[i++] = map[p[1]];
  memo[key] = g;
  return g;
}
// 新しい絵があれば描いて true。コマは死に際の長さ（n コマ）に合わせてのばす
static bool drawCodexDie(Canvas& ctx, real x, real y, const Opts& o, const DieSeq& Q, int f) {
  if (!useSpriteFish || !useCodexDie) return false;
  int s = codexSeq(Q.k);
  if (s < 0) return false;
  const DcxSeq& D = DCX[s];
  int m = f * D.n / Q.n; if (m >= D.n) m = D.n - 1;
  static const int STAGE_W[4] = {32, 32, 38, 44};   // 金魚の絵の幅（fish_sprite_data.h の FSP[段階][idle].w）。新しい絵の金魚は 44
  int st = stageOf(o); if (st < 0 || st > 3) st = 3;
  real sc = (o.isTrue(F_scale) ? 2 : o.nor(F_scale, 1)) * STAGE_W[st] / 44.0;
  BlitOpt bo; bo.scale = sc; bo.mirror = o.nor(F_dir, 1) >= 0;   // 絵は左向き
  blit(ctx, codexFrame(s, m, colorOf(o)), x, y, bo);
  return true;
}

// 死んだあと（浮く・沈む）の見た目：variant が新しい絵のある死に方なら、最後のコマで描く（傾き rot はそのまま）
bool drawCodexAfter(Canvas& ctx, real x, real y, const Opts& o) {
  if (!useSpriteFish || !useCodexDie || o.has(F_die) || !o.b(F_variant)) return false;
  int s = codexSeq(o.str(F_variant));
  if (s < 0) return false;
  const DcxSeq& D = DCX[s];
  static const int STAGE_W[4] = {32, 32, 38, 44};
  int st = stageOf(o); if (st < 0 || st > 3) st = 3;
  real sc = (o.isTrue(F_scale) ? 2 : o.nor(F_scale, 1)) * STAGE_W[st] / 44.0;
  BlitOpt bo; bo.scale = sc; bo.mirror = o.nor(F_dir, 1) >= 0; bo.rot = o.nor(F_rot, 0);
  blit(ctx, codexFrame(s, D.n - 1, colorOf(o)), x, y, bo);
  return true;
}

// コマ表（アセット）の名前 → 新しい絵の名前。コマ表で動く 12 種（寿司・おばけ・ハト・磨きすぎ・結末 7 種）
static const char* codexAssetKey(const char* name) {
  if (!name) return nullptr;
  if (!strcmp(name, "possessed_ghost")) return "possessed";
  static const char* const SAME[] = {"overpolished", "sushi", "pigeon", "stone", "split", "overeat", "fishman", "oldage", "dragon", "giant",
                                     "squashed", "kicked", "loach"};   // この 3 つは台本（game_event.cpp）が fish.asset にじかに入れる
  for (auto k : SAME) if (!strcmp(name, k)) return k;
  return nullptr;
}
// 巨大化：前の絵（46x67）は 1.8 倍で再生していた。新しい絵は 120x150 で、コマの中で大きくなるので小さめに
static real codexAssetK(const char* key) { return !strcmp(key, "giant") ? 0.45 : 1.0; }
bool codexAssetBox(const char* name, real* w, real* h, real* ax, real* ay, int* n) {
  const char* k = codexAssetKey(name); if (!k || !codexHasSeq(k)) return false;
  const DcxSeq& D = DCX[codexSeq(k)]; real K = codexAssetK(k);
  *w = D.w * K; *h = D.h * K; *ax = (real)D.ox / D.w; *ay = (real)D.oy / D.h; *n = D.n;
  return true;
}
// drawAsset の代わり（色・向き・大きさ・回転・コマ・うすさ）。絵は左向き
bool drawCodexAsset(Canvas& ctx, const char* name, real x, real y, const AssetOpt& a) {
  const char* k = codexAssetKey(name); if (!k || !codexHasSeq(k)) return false;
  int s = codexSeq(k); const DcxSeq& D = DCX[s];
  int fr = a.frame == INT_MIN ? D.n - 1 : std::max(0, std::min(D.n - 1, a.frame));
  Opts co; if (a.color) co.set(F_color, a.color);
  BlitOpt bo; bo.scale = (a.scale ? a.scale : 1) * codexAssetK(k); bo.mirror = (a.dir ? a.dir : -1) > 0; bo.rot = a.rot;
  real a0 = ctx.globalAlpha;
  if (a.alpha >= 0) ctx.globalAlpha = a0 * a.alpha;
  blit(ctx, codexFrame(s, fr, colorOf(co)), x, y, bo);
  ctx.globalAlpha = a0;
  return true;
}
// 金魚の「コマ表」用：新しい絵があればそれ、なければ今までの絵
bool fishAssetBox(const char* name, real* w, real* h, real* ax, real* ay, int* n) { return codexAssetBox(name, w, h, ax, ay, n) || assetBox(name, w, h, ax, ay, n); }
bool drawFishAsset(Canvas& ctx, const char* name, real x, real y, const AssetOpt& a) { return drawCodexAsset(ctx, name, x, y, a) || drawAsset(ctx, name, x, y, a); }

// 死亡カードの絵の窓（126x83）。key の絵があれば (x,y) に描いて true。体色は color（orange lime …）
bool drawCodexCard(Canvas& ctx, const char* key, int x, int y, const char* color) {
  if (!useSpriteFish || !useCodexDie || !key) return false;
  const DcxCard* D = nullptr;
  for (int i = 0; i < DCX_NCARD; i++) if (!strcmp(DCX_CARD[i].k, key)) D = &DCX_CARD[i];
  if (!D) return false;
  int col = 0;
  for (int i = 0; i < CO_COUNT; i++) if (color && !strcmp(color, COLOR_NAMES[i])) col = i;
  Col map[256];
  codexMap(map, col);
  const int W = 126, N = 126 * 83;
  const uint8_t* p = DCX_RLE + D->ofs;
  for (int i = 0; i < N; p += 2) {   // 続きは行をまたぐことがある：行ごとに切って塗る
    int n = p[0] + 1; Col c = map[p[1]];
    while (n > 0 && i < N) { int xx = i % W, run = std::min(n, W - xx); rectc(ctx, x + xx, y + i / W, run, 1, c); i += run; n -= run; }
  }
  return true;
}

// ---------- drawDie ----------
void drawDie(Canvas& ctx, real x, real y, const Opts& o) {
  int k = o.dieK; const DieSeq& Q = DIE_SEQ[k]; int n = Q.n;
  int f = o.dieF; f = f < 0 ? 0 : f >= n ? n - 1 : f;
  if (drawCodexDie(ctx, x, y, o, Q, f)) return;
  const DiePose& P = DIE_POSE[Q.start + f]; bool hold = f == n - 1;
  Opts q;
  static const F KEEP[] = {F_color, F_stage, F_dir, F_scale, F_rot, F_sx, F_sy, F_t, F_fx, F_legLen, F_wag};
  for (F kf : KEEP) if (!o.undef(kf)) q.copyField(o, kf);
  q.parse(P.opts);
  int dir = q.nor(F_dir, 1) < 0 ? -1 : 1;
  real sc0 = q.isTrue(F_scale) ? 2 : q.nor(F_scale, 1);
  real Psc = std::isnan(P.sc) ? 0 : P.sc;
  q.set(F_dir, dir);
  if (q.has(F_scale) || Psc) q.set(F_scale, sc0 * (Psc ? Psc : 1));
  if (!std::isnan(P.r) && P.r) q.set(F_rot, q.nor(F_rot, 0) + dir * (real)P.r);
  if (!std::isnan(P.sx)) q.set(F_sx, (q.isNull(F_sx) ? 1 : q.nor(F_sx, 1)) * (real)P.sx);
  if (!std::isnan(P.sy)) q.set(F_sy, (q.isNull(F_sy) ? 1 : q.nor(F_sy, 1)) * (real)P.sy);
  if (!hold && !P.hasT) q.set(F_t, (real)f / (Q.fps ? Q.fps : 12));
  if (!std::isnan(P.legK)) q.set(F_legLen, std::max(2.0, R((o.isNull(F_legLen) ? 24 : o.nor(F_legLen, 24)) * (real)P.legK)));
  int col = colorOf(q);
  if (P.mix) { q.pal = mixPal(col, P.mix, P.mixK); q.v[F__pal].t = V_NUM; }
  bool gm = P.wipe || P.beak || P.wing || P.spikes;
  if (gm) { q.gm = dieGm; q.v[F__gm].t = V_NUM; }
  if (!std::isnan(P.roll)) {
    real ra = std::max(0.0, std::min(1.0, (real)P.roll));
    if (ra > 0 && ra < 1) q.set(F__rollA, ra <= 0.5 ? ra : 1 - ra);
    real rs = sin(JS_PI * ra); if (rs) q.set(F__roll, rs);
    if (ra > 0.5) q.setb(F_flip, true);
  }
  char dk[48]; snprintf(dk, sizeof dk, "%s#%d", Q.k, P.pid ? P.pid : f);
  q.set(F__dk, intern(dk));
  real sc = sc0 * (Psc ? Psc : 1);
  real X = x + dir * (std::isnan(P.dx) ? 0 : P.dx) * sc, Y = y + (std::isnan(P.dy) ? 0 : P.dy) * sc;
  Opts qa = q; qa.set(F_scale, sc);
  DieA A = dieAnchor(qa, X, Y); A.y0 = R(y - sc);
  real a0 = ctx.globalAlpha; bool clip = !std::isnan(P.clipT) || !std::isnan(P.clipB);
  if (!std::isnan(P.a)) ctx.globalAlpha = a0 * P.a;
  if (clip) {
    ctx.save(); ctx.beginPath();
    if (!std::isnan(P.clipB)) ctx.rect(X - 200, y - 400, 400, 400 + R(P.clipB * sc)); else ctx.rect(X - 200, y + R(P.clipT * sc), 400, 400);
    ctx.clip();
  }
  const DiePose* prev = g_pose; g_pose = &P;
  if (P.draw == 1) {
    BlitOpt bo; bo.scale = sc; bo.mirror = dir < 0; blit(ctx, duckToy(), X, Y + R(sin(q.nor(F_t, 0) * 3)), bo);
  } else if (P.draw == 3) { BlitOpt bo; bo.scale = sc; blit(ctx, EYEBALL(), A.eye[0], A.eye[1], bo); }
  else if (P.draw == 2) drawFishStar(ctx, X, Y, q.nor(F_t, 0), sc);
  else {
    drawFish(ctx, X, Y, q);
    if (!std::isnan(P.twin)) {   // 体のうしろから逆向きの頭がもう一つ
      real ts = R((0.35 + 0.65 * P.twin) * 20) / 20 * sc, Xr = R(X);
      ctx.save(); ctx.beginPath();
      if (dir > 0) ctx.rect(Xr - 400, Y - 400, 401, 800); else ctx.rect(Xr, Y - 400, 400, 800);
      ctx.clip();
      Opts t2 = q; t2.set(F_dir, -dir).set(F_scale, ts).set(F_turn, 0).set(F_sx, 1).set(F_sy, 1);
      drawFish(ctx, X, Y, t2);
      ctx.restore();
    }
  }
  g_pose = prev;
  if (clip) ctx.restore();
  ctx.globalAlpha = a0;
  if (P.mound) { BlitOpt bo; bo.scale = sc; blit(ctx, hermitMound(), x, y, bo); }
  if (!o.isFalse(F_fx)) for (auto& fr : P.fx) if (fr.id != 255) dieFx(ctx, fr.id, A, fr.k);
}

}  // namespace kingyo

namespace kingyo {
// ---------- 結末で使う小物（main.js の drawDuck / drawBaby） ----------
void drawDuck(Canvas& ctx, real x, real y, real t) {
  real by = R(sin(t * 3) * 1);
  BlitOpt bo; blit(ctx, duckToy(), x, y + by, bo);
}
static Grid* buildBaby(int col, int fr) {   // 稚魚：まんまるの体・大きな目2つ・赤いくちびる・二股の尾
  static Grid* cache[CO_COUNT][2] = {};
  if (cache[col][fr]) return cache[col][fr];
  static const PalId PID[CO_COUNT] = {PL_normal, PL_lime, PL_pink, PL_yellow, PL_sky, PL_purple};
  const Pal& p = PAL[PID[col]]; real wv = fr ? 0.7 : -0.3;
  Grid* g = new Grid(16, 13, 8, 6);
  real b[4] = {-7, -5, 6, 5};
  g->stamp([&](int x, int y) -> Col {
    real px = x + 0.5, py = y + 0.5, bx = (px - 1) / 3.3, byy = py / 3.1;
    if (bx * bx + byy * byy <= 1) return py > 1.4 ? p.P : p.B;
    real t1 = py + 1.3 - wv, t2 = py - 1.3 - wv;
    if (px < -1.6 && px > -5.6 && (fabs(t1) < 1.2 || fabs(t2) < 1.2)) return p.F;
    return 0;
  }, FK, b);
  g->set(3, -2, C(0xffffff)); g->set(4, -2, C(0xffffff)); g->set(4, -1, PUPIL); g->set(3, -1, C(0xffffff));
  g->set(0, -1, C(0xffffff)); g->set(1, -1, PUPIL);
  g->set(3, 1, LIP); g->set(4, 1, LIP); g->set(4, 2, FK);
  g->K = FK; g->keep[0] = PUPIL; g->nkeep = 1;
  return cache[col][fr] = g;
}
void drawBaby(Canvas& ctx, real x, real y, real t, const char* color, int dir, real phase) {
  int col = 0; for (int i = 0; i < CO_COUNT; i++) if (color && !strcmp(color, COLOR_NAMES[i])) col = i;
  int fr = ((int)floor(t * 6 + phase * 3)) & 1;
  real hop = -R(fabs(sin(t * 5 + phase)) * 2);
  BlitOpt bo; bo.mirror = dir < 0;
  blit(ctx, buildBaby(col, fr), x, y + hop, bo);
}
}  // namespace kingyo
