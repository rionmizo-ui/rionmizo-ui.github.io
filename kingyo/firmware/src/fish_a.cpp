// fish_a.cpp — sprites.js 60〜1000 行の移植：パレット・段階・体の形・口・ほっぺ・眉・頭上の記号・飾り・顔・尾・背びれ・足びれ
#include "spr.h"
#include <string.h>

namespace kingyo {

const Col PUPIL = C(0x111111);

// ---------- パレット ----------
#define PL(B, D, L, P_, F_, W, K, M, ML, MS) Pal{C(B), C(D), C(L), C(P_), C(F_), C(W), K, M, ML, MS, 0}
const Pal PAL[PL_COUNT] = {
  /*normal*/ PL(0xff8a00, 0xe06a00, 0xffb24a, 0xffc890, 0xff9512, 0xffffff, FK, 0, 0, 0),
  /*white*/ PL(0xf8fafc, 0xd4dce2, 0xffffff, 0xeef2f6, 0xffffff, 0xffffff, FK, 0, 0, 0),
  /*frozen*/ PL(0xd8a07a, 0xb07c60, 0xecc4a4, 0xf0d8c4, 0xdca888, 0xe8f8ff, C(0x3a3a5a), C(0xe07070), C(0xf0a0a0), 0),
  /*burnt*/ PL(0xd8883a, 0x7a3a14, 0xeaa45a, 0xe8b070, 0xd07a30, 0xffffff, FK, C(0xe0402a), 0, 0),
  /*poison*/ PL(0x9a4ad0, 0x6e2ea4, 0xc08ae8, 0xf0c8a0, 0xff8a00, 0xffffff, FK, 0, 0, 0),
  /*gaunt*/ PL(0xe8964a, 0xc07038, 0xf4b87a, 0xf4d4b0, 0xe0904a, 0xffffff, FK, 0, 0, 0),
  /*xray*/ PL(0x1c2c5a, 0x14204a, 0x2a3e74, 0x22346a, 0x1a2a58, 0x9fe8ff, C(0xbff4ff), C(0x3a5a9a), C(0x5a7ab8), C(0xbff4ff)),
  /*old*/ PL(0xe8883a, 0xc06a2a, 0xf4aa6a, 0xf4d0a8, 0xec9448, 0xffffff, FK, 0, 0, 0),
  /*gold*/ PL(0xf6c42a, 0xc88a14, 0xfff27a, 0xffe58a, 0xeeb420, 0xffffff, C(0x5a3008), C(0xff7a1a), C(0xffb060), 0),
  /*lime*/ PL(0x7ccc2c, 0x58a020, 0xb4ec6a, 0xf2f6c4, 0x8cd83c, 0xffffff, FK, 0, 0, 0),
  /*pink*/ PL(0xff86a8, 0xe05a82, 0xffbccc, 0xffe2ea, 0xff96b4, 0xffffff, FK, 0, 0, 0),
  /*yellow*/ PL(0xffc81e, 0xe09a00, 0xfff070, 0xfff2c4, 0xffd23a, 0xffffff, FK, 0, 0, 0),
  /*oldLime*/ PL(0x98c662, 0x709a46, 0xc2e294, 0xf4f0d0, 0xacd47c, 0xffffff, FK, 0, 0, 0),
  /*oldPink*/ PL(0xe0989e, 0xbc727c, 0xf2c0c4, 0xf8e2e2, 0xeaaab0, 0xffffff, FK, 0, 0, 0),
  /*oldYellow*/ PL(0xe8c45a, 0xc09c3a, 0xf6e09a, 0xf8f0d4, 0xeed070, 0xffffff, FK, 0, 0, 0),
  /*sky*/ PL(0x4cb8f4, 0x2a88d0, 0xa6e0ff, 0xfff0d0, 0x68c6fa, 0xffffff, FK, 0, 0, 0),
  /*purple*/ PL(0xac80ec, 0x8458cc, 0xd8c4ff, 0xf4e8ff, 0xbc96f2, 0xffffff, FK, 0, 0, 0),
  /*oldSky*/ PL(0x86b6d2, 0x628eae, 0xbcdcec, 0xf6f0dc, 0x9cc6de, 0xffffff, FK, 0, 0, 0),
  /*oldPurple*/ PL(0xb0a0c8, 0x8a7aa6, 0xd6cce6, 0xf4eef4, 0xc2b4d8, 0xffffff, FK, 0, 0, 0),
  /*himono*/ PL(0xc8965a, 0x8a5a2a, 0xe8bf86, 0xf2dcb4, 0xb07a42, 0xfffaf0, C(0x4a2a10), 0, 0, 0),
  /*loach*/ PL(0xc4a454, 0x866a30, 0xe4cc84, 0xf4e8c0, 0xa88a44, 0xffffff, FK, 0, 0, 0),
  /*ghost*/ PL(0xf2faff, 0xcfe4f0, 0xffffff, 0xe6f2fa, 0xe2f0f8, 0xffffff, C(0x6a9ab8), C(0xffb0c0), C(0xffd8e0), 0),
};
#undef PL
const char* const PAL_NAMES[PL_COUNT] = {"normal", "white", "frozen", "burnt", "poison", "gaunt", "xray", "old", "gold", "lime", "pink", "yellow",
  "oldLime", "oldPink", "oldYellow", "sky", "purple", "oldSky", "oldPurple", "himono", "loach", "ghost"};
int palIdByName(const char* n) {
  if (!n) return -1;
  for (int i = 0; i < PL_COUNT; i++) if (!strcmp(PAL_NAMES[i], n)) return i;
  return -1;
}
const char* const COLOR_NAMES[CO_COUNT] = {"orange", "lime", "pink", "yellow", "sky", "purple"};
const Col ACCENT[CO_COUNT][3] = {
  {C(0xff7a3a), C(0xe8442a), C(0xff8a4a)}, {C(0x4ac0a0), C(0x2a8a7a), C(0x6ad8b0)}, {C(0xff6a9a), C(0xd83a6a), C(0xff8ab0)},
  {C(0xff9a2a), C(0xe86a1a), C(0xffb040)}, {C(0x5a6cf0), C(0x3a3cc0), C(0x8a9cff)}, {C(0xff6ac8), C(0xc8389a), C(0xff96dc)}};
const PalId OLDPAL[CO_COUNT] = {PL_old, PL_oldLime, PL_oldPink, PL_oldYellow, PL_oldSky, PL_oldPurple};
// 金魚本体の通常色（FISH_COLORS → FISH_PALETTES）
static Pal makeFishPal(PalId base, uint32_t b, uint32_t d) {
  Pal p = PAL[base];
  p.B = C(b); p.D = C(d); p.F = C(b); p.P = C(0xffd2a8); p.VF = C(0xff890a);
  return p;
}
Pal FISH_PALETTES[CO_COUNT] = {
  makeFishPal(PL_normal, 0xff890a, 0xe06a00), makeFishPal(PL_lime, 0xbdf51c, 0x89c017), makeFishPal(PL_pink, 0xff82ac, 0xdc5987),
  makeFishPal(PL_yellow, 0xffda29, 0xe5a719), makeFishPal(PL_sky, 0x60ddf3, 0x32afce), makeFishPal(PL_purple, 0xdf9bf4, 0xb471ce)};
const Pal* fishPal(const char* name) {
  if (!name) return nullptr;
  if (!strcmp(name, "normal")) return &FISH_PALETTES[CO_orange];
  for (int i = 1; i < CO_COUNT; i++) if (!strcmp(name, COLOR_NAMES[i])) return &FISH_PALETTES[i];
  return nullptr;
}
int colorOf(const Opts& o) {
  const char* c = o.str(F_color);
  if (c) for (int i = 0; i < CO_COUNT; i++) if (!strcmp(c, COLOR_NAMES[i])) return i;
  return CO_orange;
}

// ---------- 段階 ----------
const Stage STAGES[4] = {
  {1, 13, 12, -10.5, 4, 10, 0.68, 3.6, -3, 4, false},   // 0 は使わない（1 と同じ）
  {1, 13, 12, -10.5, 4, 10, 0.68, 3.6, -3, 4, false},
  {2, 15.5, 13.8, -12, 4.5, 12.5, 0.83, 4.1, -3, 4.5, false},
  {3, 17, 14.4, -12.5, 4.8, 14, 1.02, 4.3, -3, 5, false}};
int stageOf(const Opts& o) {
  real v = o.num(F_stage);
  real s = jround((v != 0 && v == v) ? v : 2);
  return s < 1 ? 1 : s > 3 ? 3 : (int)s;
}
const Pal* palOf(const Opts& o) {
  if (o.pal) return o.pal;
  const char* pn = o.str(F_palette);
  if (pn && o.b(F_palette)) {
    int id = palIdByName(pn);
    if (id >= 0) { const Pal* fp = fishPal(pn); return fp ? fp : &PAL[id]; }
  }
  if (o.b(F_ghost)) return &PAL[PL_ghost];
  if (o.b(F_burnt)) return &PAL[PL_burnt];
  // PAL.stone はない（undefined）ので o.stone は素通り
  if (o.b(F_frozen)) return &PAL[PL_frozen];
  if (o.b(F_white)) return &PAL[PL_white];
  return &FISH_PALETTES[colorOf(o)];
}

bool inPoly(real x, real y, const Pt* pts, int n) {
  bool c = false;
  for (int i = 0, j = n - 1; i < n; j = i++) {
    real xi = pts[i].x, yi = pts[i].y, xj = pts[j].x, yj = pts[j].y;
    if (((yi > y) != (yj > y)) && (x < (xj - xi) * (y - yi) / (yj - yi) + xi)) c = !c;
  }
  return c;
}

Grid* artL(std::initializer_list<const char*> rows, const Legend& lg) {
  int h = (int)rows.size(), w = 0;
  for (const char* r : rows) { int L = (int)strlen(r); if (L > w) w = L; }
  Grid* g = new Grid(w, h, w >> 1, h >> 1);
  int j = 0;
  for (const char* r : rows) {
    int L = (int)strlen(r);
    for (int i = 0; i < L; i++) {
      unsigned char ch = (unsigned char)r[i];
      if (ch != '.' && ch != ' ' && lg.c[ch & 127]) g->c[j * w + i] = lg.c[ch & 127];
    }
    j++;
  }
  return g;
}
void stampArt(Grid* g, const char* const* rows, int n, int x0, int y0, const Legend& lg) {
  for (int j = 0; j < n; j++) {
    int L = (int)strlen(rows[j]);
    for (int i = 0; i < L; i++) {
      unsigned char ch = (unsigned char)rows[j][i];
      if (ch == '.') continue;
      g->set(x0 + i, y0 + j, lg.c[ch & 127]);
    }
  }
}

// ---------- 体の形 ----------
bool bodyIn(real x, real y, const Stage& S, const Opts& o) {
  real px = x + 0.5, py = y + 0.5;
  if (o.b(F_puff)) { real qx = px - (S.cx - 1); return qx * qx + py * py <= 15.2 * 15.2; }
  real t = (px - S.cx) / S.rx;
  if (t >= -1 && t <= 1) {
    real ryy = py > 0 ? S.ry * 1.03 : S.ry;
    if (S.gaunt && py > 0) ryy = S.ry * (1 - 0.45 * jmax(0, 1 - fabs(t + 0.1) * 1.5));
    real v = py / ryy;
    if (superIn(fabs(t), fabs(v), 2.05)) return true;
  }
  if (o.b(F_belly)) {
    real bx = (px - S.cx + 1) / (S.rx * 1.02), by = (py - S.ry * 0.7) / (S.ry * 1.45);
    if (bx * bx + by * by <= 1) return true;
  }
  return false;
}
real bellyY(real x, const Stage& S, const Opts& o) {
  bool puff = o.b(F_puff);
  real R0 = puff ? 15 : S.rx, H0 = puff ? 15 : S.ry;
  real tt = (x + 0.5 - S.cx) / R0;
  return H0 * (0.26 + 0.23 * (1 - tt * tt));
}
Eyes eyeCenters(const Stage& S, const Opts& o) {
  bool puff = o.b(F_puff);
  real r = S.er, front = puff ? S.cx + 14 : S.cx + S.rx;
  real ex1 = R(front - r - 0.4);
  real ex2 = ex1 - R(2 * r + 0.22 * (puff ? 14 : S.rx));
  real ey = R(puff ? -6 : -S.ry * 0.39);
  return Eyes{ex1, ex2, ey, ey + R(S.ry * 0.17), r, R(front), true};
}
Lips lipsAt(const Stage& S, const Opts& o) {
  if (o.b(F_puff)) return Lips{S.cx + 8, 4};
  return Lips{R(S.cx + S.rx * 0.38), R(S.ry * 0.26) + 1};
}

// ---------- 口 ----------
struct MouthArt { const char* name; const char* const* a; int n; int dy, ax; };
#define ROWS(...) (const char* const[]){__VA_ARGS__}
static const char* const M0[] = {"..KKKKKKK..", ".KpplppppK.", "KppKKKKKppK", "KppKgggKppK", "KppKKKKKppK", ".KpppppppK.", "..KKKKKKK.."};
static const char* const M1[] = {"..KKKKKKK..", ".KpplppppK.", "KppKKKKKppK", "KpKdddddKpK", "KpKddrddKpK", "KppKKKKKppK", ".KpppppppK.", "..KKKKKKK.."};
static const char* const MO_[] = {"..KKKKKKK..", ".KpplppppK.", "KppKKKKKppK", "KpKdddddKpK", "KpKdddddKpK", "KpKddrddKpK", "KppKKKKKppK", ".KpppppppK.", "..KKKKKKK.."};
static const char* const MYAWN[] = {"..KKKKKKK..", ".KpplppppK.", "KppKKKKKppK", "KpKdddddKpK", "KpKdddddKpK", "KpKdddddKpK", "KpKdddddKpK", "KpKdrrrdKpK", "KppKKKKKppK", ".KpppppppK.", "..KKKKKKK.."};
static const char* const MGRIN[] = {".KKKKKKKKK.", "KpplppppppK", "KpKKKKKKKpK", "KpKwwwwwKpK", "KpKdddddKpK", ".KpKdrdKpK.", "..KpKKKpK..", "...KKKKK..."};
static const char* const MPOUT[] = {"..KKKKK..", ".KpplppK.", "KppKKKppK", "KpKgggKpK", "KppKKKppK", ".KpppppK.", "..KKKKK.."};
static const char* const MSMILE[] = {"..KKKKKKK..", ".KpplppppK.", "KpKpppppKpK", "KppKKKKKppK", ".KpppppppK.", "..KKKKKKK.."};
static const char* const MWAVY[] = {"..KKKKKKK..", ".KpplppppK.", "KpKppKppKpK", "KppKKpKKppK", ".KpppppppK.", "..KKKKKKK.."};
static const char* const MTONGUE[] = {".KKKKKKKKK.", "KpplppppppK", "KpKKKKKKKpK", "KpKdrrrdKpK", "KppKrrrKppK", ".KKKrrrKKK.", "...KrrrK...", "....KKK...."};
static const char* const MFROWN[] = {"...KKKKK...", "..KpplppK..", ".KppKKKppK.", "KppK...KppK", "KpK.....KpK", ".K.......K."};
static const char* const MC0[] = {".KKKKKKK.", "KpplppppK", "KpKKKKKpK", "KpppppppK", ".KKKKKKK."};
static const char* const MC1[] = {".KKKKKKK.", "KpplppppK", "KpKKKKKpK", "KpKdddKpK", "KppKKKppK", ".KKKKKKK."};
static const char* const MC2[] = {".KKKKKKK.", "KpKKKKKpK", "KKdddddKK", "KKddrddKK", "KpKKKKKpK", ".KKKKKKK."};
static const char* const MGULP[] = {"..KKKKKKK..", ".KpppppppK.", "KppKKKKKppK", "KpKdddddKpK", "KpKdddddKpK", "KpKdddddKpK", "KpKdddddKpK", "KppKKKKKppK", ".KpppppppK.", "..KKKKKKK.."};
static const MouthArt MOUTHS[] = {
  {"0", M0, 7, 0, 0}, {"1", M1, 8, 0, 0}, {"o", MO_, 9, 0, 0}, {"yawn", MYAWN, 11, -1, 0}, {"grin", MGRIN, 8, 0, 0},
  {"pout", MPOUT, 7, 0, 2}, {"smile", MSMILE, 6, 0, 0}, {"wavy", MWAVY, 6, 0, 0}, {"tongue", MTONGUE, 8, 1, 0},
  {"frown", MFROWN, 6, 0, 0}, {"c0", MC0, 5, 0, 0}, {"c1", MC1, 6, 0, 0}, {"c2", MC2, 6, 0, 0}, {"gulp", MGULP, 10, 0, 2}};
static const MouthArt* mouthArt(const char* k) {
  if (!k) return nullptr;
  for (auto& m : MOUTHS) if (!strcmp(m.name, k)) return &m;
  return nullptr;
}
const char* mouthOf(const Opts& o) {
  if (o.b(F__mouth)) return o.str(F__mouth);
  if (!o.isNull(F_chew) && !o.isFalse(F_chew) && std::isfinite(o.num(F_chew))) {
    real cp = fmod(fmod(o.num(F_chew), 1) + 1, 1), op = 0.5 - 0.5 * cos(cp * JS_PI * 2);
    return op < 0.3 ? "c0" : op < 0.75 ? "c1" : "c2";
  }
  const char* m = o.str(F_mouth);
  if (m && mouthArt(m) && strcmp(m, "c0") && strcmp(m, "c1") && strcmp(m, "c2")) return m;
  if (o.b(F_mouth) && !(m && !strcmp(m, "0"))) return "1";
  if (o.is(F_eyes, "happy") && !o.b(F_wrinkles)) return "grin";
  if (o.is(F_eyes, "annoyed") && !o.b(F_wrinkles)) return "frown";
  return "0";
}
real cheekBob(const Opts& o) {
  if (!o.isNull(F__bob)) return o.num(F__bob);
  if (!o.b(F_cheeks) || o.isNull(F_chew) || !std::isfinite(o.num(F_chew))) return 0;
  return R(sin(fmod(fmod(o.num(F_chew), 1) + 1, 1) * JS_PI * 2) * 1);
}
void putMouth(Grid* g, const char* key, real mcx, real mcy, bool front, const Pal* p, Col K, bool fishFace) {
  const MouthArt* M = mouthArt(key);
  if (!M) M = &MOUTHS[0];
  int w = (int)strlen(M->a[0]), h = M->n;
  Legend lg;
  lg('K', K)('d', MOUTH_IN)('r', p == &PAL[PL_poison] ? C(0x7cf04a) : (p->M ? p->D : TONGUE))('w', TOOTH)
    ('p', p->M ? p->M : (fishFace ? C(0xe8452c) : LIP))('l', p->ML ? p->ML : (fishFace ? C(0xf36444) : LIP_L))('g', p->MS ? p->MS : (fishFace ? C(0x45251b) : SLIT));
  real x0 = mcx - (w >> 1) + (front ? 0 : M->ax), y0 = mcy - (h >> 1) + M->dy;
  stampArt(g, M->a, h, (int)x0, (int)y0, lg);
}

void thicken(Grid* g, Col K) {
  int W = g->w, N = g->w * g->h;
  std::vector<Col> c0(g->c, g->c + N);
  for (int i = 0; i < N; i++) {
    if (c0[i]) continue;
    int x = i % W;
    if ((x > 0 && c0[i - 1] == K) || (x < W - 1 && c0[i + 1] == K) || (i >= W && c0[i - W] == K) || (i + W < N && c0[i + W] == K)) g->c[i] = K;
  }
}

void puffCheek(Grid* g, real cx0, real cy0, real r, const Pal* p, Col K) {
  real box[4] = {cx0 - r - 2, cy0 - r - 2, cx0 + r + 2, cy0 + r + 2};
  struct BC { int x, y; Col c; };
  std::vector<BC> before;
  for (int y = (int)floor(box[1]); y <= box[3]; y++)
    for (int x = (int)floor(box[0]); x <= box[2]; x++) before.push_back(BC{x, y, g->get(x, y)});
  g->stamp([&](int x, int y) -> Col {
    real dx = x + 0.5 - cx0, dy = y + 0.5 - cy0, d2 = dx * dx + dy * dy;
    if (d2 > r * r) return 0;
    if (dy > -1 && dy < 1.5 && dx > -2 && dx < 1.5) return BLUSH;
    if (dx < -r * 0.3 && dy < -r * 0.3 && d2 > r * r * 0.35) return p->L;
    return p->B;
  }, K, box);
  for (auto& b : before) {
    if (!b.c || b.c == K) continue;
    if (g->get(b.x, b.y) == K) g->seti(b.x, b.y, p->D);
  }
}

void drawBrows(Grid* g, const char* type, const Eyes& E, Col K, bool front) {
  (void)front;
  if (!type || !type[0] || !strcmp(type, "none")) return;
  real rt = ceil(E.r);
  real ey2 = E.hasEy2 ? E.ey2 : E.ey;
  real ees[2][3] = {{E.ex2, 1, ey2}, {E.ex1, -1, E.ey}};
  for (auto& ee : ees) {
    real ex = ee[0], inward = ee[1], ey = ee[2];
    for (int dx = -3; dx <= 2; dx++) {
      int din = inward > 0 ? dx + 3 : 2 - dx;
      real y0; int thick = 2;
      if (!strcmp(type, "up")) { y0 = ey - rt - 4 + ((din == 0 || din == 5) ? 1 : 0); thick = 1; }
      else if (!strcmp(type, "down")) y0 = ey - rt + 1;
      else if (!strcmp(type, "worried")) y0 = ey - rt + 2 - R(din * 0.5);
      else if (!strcmp(type, "angry")) y0 = ey - rt + R(din * 0.6);
      else if (!strcmp(type, "he")) { static const int HE[6] = {2, 1, 0, 0, 1, 2}; y0 = ey - rt + HE[din]; thick = 1; }
      else y0 = ey - rt;
      for (int k = 0; k < thick; k++) g->set(ex + dx, y0 + k, K);
    }
  }
}

// ---------- 頭上の記号 ----------
static const char* markAlias(const char* m) {
  if (!m) return m;
  if (!strcmp(m, "♪")) return "note";
  if (!strcmp(m, "💢")) return "anger";
  if (!strcmp(m, "♥") || !strcmp(m, "❤")) return "heart";
  if (!strcmp(m, "z") || !strcmp(m, "Z") || !strcmp(m, "zz")) return "zzz";
  return m;
}
Grid* markArt(const char* name) {
  struct E { const char* n; Grid* g; };
  static std::vector<E> cache;
  for (auto& e : cache) if (!strcmp(e.n, name)) return e.g;
  Col Y = C(0xffe14a), Wt = C(0xffffff), Rd = C(0xff3a3a), Rk = C(0xa01a2a);
  Grid* a = nullptr;
  if (!strcmp(name, "!")) a = artL({"KKK", "KYK", "KYK", "KYK", "KYK", "KKK", "...", "KKK", "KYK", "KKK"}, Legend()('K', O)('Y', Y));
  else if (!strcmp(name, "?")) a = artL({".KKKKK.", "KWWWWWK", "KWKKKWK", "KKK.KWK", "...KWWK", "..KWWK.", "..KWK..", "..KKK..", "..KWK..", "..KKK.."}, Legend()('K', O)('W', Wt));
  else if (!strcmp(name, "note")) a = artL({"...KKKK", "...KWWK", "...KKKK", "...K..K", ".KKK..K", "KKKK.KK", ".KK.KKK", ".....K."}, Legend()('K', O)('W', C(0xbff4ff)));
  else if (!strcmp(name, "anger")) a = artL({".KK.KK.", "KRK.KRK", "KRRKRRK", ".......", "KRRKRRK", "KRK.KRK", ".KK.KK."}, Legend()('K', Rk)('R', Rd));
  else if (!strcmp(name, "heart")) a = artL({".KK.KK.", "KRRKRRK", "KRWRRRK", "KRRRRRK", ".KRRRK.", "..KRK..", "...K..."}, Legend()('K', Rk)('R', C(0xff4a7a))('W', Wt));
  else if (!strcmp(name, "sweat")) a = artL({"..K..", ".KBK.", "KBWBK", "KBBBK", "KBBBK", ".KKK."}, Legend()('K', TEAR_D)('B', TEAR)('W', Wt));
  else if (!strcmp(name, "z1")) a = artL({"KKKK", "..K.", ".K..", "KKKK"}, Legend()('K', O));
  else if (!strcmp(name, "z2")) a = artL({"KKKKK", "...K.", "..K..", ".K...", "KKKKK"}, Legend()('K', O));
  cache.push_back(E{intern(name), a});
  return a;
}
// name が true のときは "!"（呼ぶ側で変換）
void drawMark(Canvas& ctx, real x, real y, const char* name, real t, real sc) {
  name = markAlias(name);
  if (!name) return;
  real s = sc > 1.4 ? 2 : 1, bob = R(sin(t * 5) * 1);
  if (!strcmp(name, "zzz")) {
    for (int i = 0; i < 3; i++) {
      real ph = fmod(t * 0.7 + i / 3.0, 1);
      real zx = x + R((i * 4 + ph * 4) * s), zy = y - R((ph * 10 + i * 2) * s);
      Grid* z = markArt(ph > 0.45 ? "z2" : "z1");
      BlitOpt bo; if (s > 1) bo.scale = s;
      blit(ctx, z, zx, zy, bo);
    }
    return;
  }
  Grid* a = markArt(name);
  if (!a) return;
  if (!strcmp(name, "anger")) {
    int big = (int)floor(t * 6) & 1;
    BlitOpt bo; if (s > 1 || big) bo.scale = s + (big ? 0.25 : 0);
    blit(ctx, a, x, y, bo);
    return;
  }
  BlitOpt bo; if (s > 1) bo.scale = s;
  if (!strcmp(name, "sweat")) { blit(ctx, a, x, y + R(fmod(t * 4, 1) * 3), bo); return; }
  blit(ctx, a, x, y + bob, bo);
}

// ---------- 飾り ----------
void decorate(Grid* g, const Opts& o, const Pal* p, const Anchor& A, int frame, real ph) {
  Col K = p->K; const Eyes& E = A.E; real cx = A.cx, ry = A.ry;
  // 毒
  if (p == &PAL[PL_poison]) {
    for (int py2 = -20; py2 < 26; py2++)
      for (int px2 = -40; px2 < 26; px2++) {
        Col pc = g->get(px2, py2);
        if ((pc == p->B || pc == p->D || pc == p->L) && hash(px2 >> 1, (py2 >> 1) + 50) > 0.93) g->seti(px2, py2, hash(px2, py2) > 0.5 ? C(0x7cf04a) : C(0x4ab02a));
      }
    real dx0 = A.isFront ? 1 : A.fxm - 2;
    g->set(dx0, A.my + 3, C(0x7cf04a)); g->set(dx0, A.my + 4, C(0x7cf04a)); g->set(dx0, A.my + 5, C(0x4ab02a)); g->set(dx0 - 1, A.my + 6, C(0x7cf04a));
  }
  // 苔
  if (o.b(F_moss)) {
    Col MD = C(0x2a6a2a), MO = C(0x1a4a20);
    // 2026-12-21: moss に 0〜1 の数を入れると、その割合だけ生える（もわもわ広がる途中）。true は全部
    real amt = o.type(F_moss) == V_NUM ? jclamp(jround(o.num(F_moss) * 20) / 20, 0, 1) : 1;
    bool full = amt >= 1;
    std::vector<Col> cells(g->c, g->c + g->w * g->h);
    for (int my2 = -g->oy; my2 < g->h - g->oy; my2++)
      for (int mx2 = -g->ox; mx2 < g->w - g->ox; mx2++) {
        Col col = cells[(my2 + g->oy) * g->w + mx2 + g->ox];
        if (!col || col == p->W || col == PUPIL || col == MOUTH_IN || col == TONGUE) continue;
        if (!full && hash((mx2 >> 2) + 31, (my2 >> 2) + 17) * 0.75 + hash(mx2 + 5, my2 + 9) * 0.25 > amt) continue;
        if (col == K) { g->seti(mx2, my2, MO); continue; }
        real n = hash(mx2 >> 1, my2 >> 1) * 0.6 + hash(mx2, my2) * 0.4;
        g->seti(mx2, my2, n > 0.82 ? MD : n > 0.42 ? WEED : n > 0.2 ? WEED_L : C(0xa8d860));
      }
    if (!full) {   // 途中：ふさを少しだけ。目と飾りはまだ
      for (int ti = 0; ti < (int)cells.size(); ti++) {
        if (cells[ti] != K) continue;
        int tx3 = (ti % g->w) - g->ox, ty3 = (ti / g->w) - g->oy;
        if (hash(tx3 * 7, ty3 * 13) > 1 - 0.12 * amt * amt && hash((tx3 >> 2) + 31, (ty3 >> 2) + 17) * 0.75 < amt) {
          real box[4] = {(real)tx3 - 2, (real)ty3 - 2, (real)tx3 + 2, (real)ty3 + 2};
          g->stamp([&](int x, int y) -> Col { real dx = x + 0.5 - tx3, dy = y + 0.5 - ty3; return dx * dx + dy * dy > 2.2 ? 0 : dy < -0.5 ? WEED_L : WEED; }, MO, box);
        }
      }
    } else {
    std::vector<Pt> tufts;
    for (int ti = 0; ti < (int)cells.size(); ti++) {
      if (cells[ti] != K) continue;
      int tx3 = (ti % g->w) - g->ox, ty3 = (ti / g->w) - g->oy;
      if (hash(tx3 * 7, ty3 * 13) > 0.88) tufts.push_back(Pt{(real)tx3, (real)ty3});
    }
    for (auto& tp : tufts) {
      real dxe = tp.x - E.ex1, dye = tp.y - E.ey, dxe2 = tp.x - E.ex2;
      if ((dxe * dxe + dye * dye < 40) || (dxe2 * dxe2 + dye * dye < 40)) continue;
      real rr = 1.3 + hash(tp.x, tp.y) * 1.2;
      real box[4] = {tp.x - 3, tp.y - 3, tp.x + 3, tp.y + 3};
      g->stamp([&](int x, int y) -> Col {
        real dx = x + 0.5 - tp.x, dy = y + 0.5 - tp.y;
        if (dx * dx + dy * dy > rr * rr) return 0;
        return dy < -0.5 ? WEED_L : WEED;
      }, MO, box);
    }
    real s2s[4][2] = {{cx - 8, R(ry * 0.8)}, {cx - 2, R(ry) - 1}, {cx + 5, R(ry * 0.85)}, {A.tb - 3, 2}};
    for (int i = 0; i < 4; i++)
      for (int k = 1; k <= 3 + i; k++) g->set(s2s[i][0] + ((k & 1) ? 0 : 1), s2s[i][1] + k + 1, (k & 1) ? WEED : WEED_L);
    static Pal mossEye;
    mossEye = Pal{C(0xa8d860), MD, C(0xd0f090), 0, 0, C(0xffffff), MO, 0, 0, 0, 0};
    drawEyesOnGrid(g, o, &mossEye, E, A.isFront);
    for (int fy8 = -26; fy8 <= 26; fy8++)
      for (int fx8 = -46; fx8 <= 30; fx8++) {
        Col fc8 = g->get(fx8, fy8);
        if ((fc8 == WEED || fc8 == WEED_L) && hash(fx8 * 11, fy8 * 17) > 0.975) g->seti(fx8, fy8, hash(fx8, fy8 * 3) > 0.5 ? C(0xffd84a) : C(0xffffff));
      }
    real fqs[4][2]; int nfq;
    if (A.isFront) { real t[3][2] = {{-8, 0}, {2, 1}, {8, 0}}; memcpy(fqs, t, sizeof(t)); nfq = 3; }
    else { real t[4][2] = {{cx - 9, 0}, {cx - 2, 1}, {A.tb, 0}, {cx + 6, 0}}; memcpy(fqs, t, sizeof(t)); nfq = 4; }
    for (int i = 0; i < nfq; i++) {
      real fx9 = fqs[i][0]; real ty9 = -g->oy;
      while (ty9 < 24 && !g->getd(fx9, ty9)) ty9++;   // 小数の x は JS では配列の外（null）
      if (ty9 >= 20) continue;
      if (fqs[i][1]) {
        real box[4] = {fx9 - 4, ty9 - 7, fx9 + 5, ty9 + 1};
        g->stamp([&](int x, int y) -> Col {
          real dx = x + 0.5 - (fx9 + 0.5), dy = y + 0.5 - (ty9 - 3);
          if (dy <= 0.5 && dx * dx / 12 + dy * dy / 5 <= 1) return ((x == fx9 - 1 && y == ty9 - 4) || (x == fx9 + 2 && y == ty9 - 3)) ? C(0xffffff) : C(0xe84a3a);
          if (dy > 0.5 && dy < 3.5 && fabs(dx) < 1.2) return C(0xf4ecd8);
          return 0;
        }, MO, box);
      } else {
        Col col9 = i == 0 ? C(0xffffff) : i == 2 ? C(0xff9ac8) : C(0xc8a0ff);
        real fyy = ty9 - 3;
        g->set(fx9, fyy + 1, WEED); g->set(fx9, fyy + 2, WEED);
        static const int D4[4][2] = {{0, -1}, {-1, 0}, {1, 0}, {0, 1}};
        for (auto& d : D4) g->set(fx9 + d[0], fyy + d[1], col9);
        static const int D7[7][2] = {{0, -2}, {-2, 0}, {2, 0}, {-1, -1}, {1, -1}, {-1, 1}, {1, 1}};
        for (auto& d : D7) if (!g->getd(fx9 + d[0], fyy + d[1])) g->set(fx9 + d[0], fyy + d[1], MO);
        g->set(fx9, fyy, C(0xffd84a));
      }
    }
    }   // full
  }
  // 焦げ
  if (o.b(F_burnt)) {
    Col GR = C(0x6a2c10), GR2 = C(0xa0501c);
    for (int cy8 = -30; cy8 <= 30; cy8++)
      for (int cx8 = -46; cx8 <= 30; cx8++) {
        Col cc8 = g->get(cx8, cy8);
        if (cc8 != p->B && cc8 != p->L && cc8 != p->P && cc8 != p->F) continue;
        int dg8 = (cx8 + cy8 + 300) % 9;
        if (dg8 == 0 || dg8 == 1) g->seti(cx8, cy8, cc8 == p->F ? GR2 : GR);
        else if (dg8 == 2 && hash(cx8, cy8) > 0.6) g->seti(cx8, cy8, GR2);
        else if (hash(cx8 * 3, cy8 * 5) > 0.93) g->seti(cx8, cy8, C(0xb86a28));
      }
    for (int by3 = -26; by3 <= 26; by3++)
      for (int bx3 = -44; bx3 <= 26; bx3++) {
        Col bc = g->get(bx3, by3);
        if ((bc == p->F || bc == GR2) && hash(bx3 * 5, by3 * 3) > 0.86) g->seti(bx3, by3, hash(bx3, by3) > 0.5 ? K : 0);
      }
  }
  // 頭の花
  if (o.b(F_flower)) {
    int fsg = o.isNull(F_flowerStage) ? 3 : (int)jmax(0, jmin(3, R(o.nor(F_flowerStage, 0))));
    real sw = R(sin(ph) * 1);
    real stx = A.isFront ? 0 : E.ex2 + 2, st0 = jmin(E.ey - ceil(E.r) - 1, A.top + 1);
    static const int SH[4] = {3, 7, 11, 12};
    real stemH = SH[fsg];
    real hy = st0 - stemH;
    Col STEM = C(0x2a8a2a), LEAF_O = C(0x1f6a2a);
    for (real k2 = st0; k2 >= hy; k2--) { real sx4 = stx + (k2 < hy + 4 ? sw : 0); g->set(sx4, k2, STEM); g->set(sx4 + 1, k2, LEAF_O); g->set(sx4 - 1, k2, LEAF_O); }
    g->set(stx - 2, st0 + 1, C(0x8a5a30)); g->set(stx + 2, st0 + 1, C(0x8a5a30)); g->set(stx - 1, st0 + 1, C(0x6a3a20)); g->set(stx + 1, st0 + 1, C(0x6a3a20));
    auto lf = [&](real lx, real ly, real dir2, real len) {
      real box[4] = {lx - len - 2, ly - len - 2, lx + len + 2, ly + 3};
      g->stamp([&](int x, int y) -> Col {
        real dx = (x - lx) * dir2, dy = y - ly;
        if (dx < 0 || dx > len) return 0;
        real hw = sin(dx / len * JS_PI) * (len * 0.32);
        return fabs(dy + dx * 0.35 + 0.5) <= hw + 0.3 ? ((dy + dx * 0.35 < 0) ? WEED_L : WEED) : 0;
      }, LEAF_O, box);
    };
    if (fsg == 0) { lf(stx, hy, 1, 3); lf(stx, hy, -1, 3); }
    else {
      lf(stx + 1, hy + R(stemH * 0.55), 1, fsg >= 2 ? 6 : 5);
      lf(stx - 1, hy + R(stemH * 0.35), -1, fsg >= 2 ? 5 : 4);
      if (fsg == 1) { lf(stx, hy, 1, 3); lf(stx, hy, -1, 3); }
    }
    real fx = stx + sw, fy = hy - (fsg == 3 ? 3 : 2);
    if (fsg == 2) {
      real box[4] = {fx - 4, fy - 6, fx + 4, fy + 3};
      g->stamp([&](int x, int y) -> Col {
        real dx = x + 0.5 - (fx + 0.5), dy = y + 0.5 - fy;
        real w2 = dy < 0 ? 2.2 * (1 + dy / 4.5) : 2.2 * sqrt(jmax(0, 1 - dy * dy / 4));
        if (dy < -4.5 || dy > 2 || fabs(dx) > w2) return 0;
        if (dy > 0.5) return WEED;
        return dx < 0 ? C(0xffb0c8) : C(0xff6a9a);
      }, C(0xa02a5a), box);
      g->set(fx, fy + 1, WEED_L);
    } else if (fsg == 3) {
      real box[4] = {fx - 6, fy - 6, fx + 6, fy + 6};
      g->stamp([&](int x, int y) -> Col {
        real dx = x - fx, dy = y - fy, d2 = dx * dx + dy * dy;
        if (d2 <= 2) return C(0xffd84a);
        if (d2 <= 22) {
          real a = atan2(dy, dx), pet = cos(a * 5 + 0.3);
          if (d2 <= 8 || pet > -0.35 + (d2 - 8) / 30) return pet > 0.55 && d2 > 6 ? C(0xffd0e0) : C(0xff7aa8);
        }
        return 0;
      }, C(0xa02a5a), box);
      g->set(fx, fy, C(0xffd84a)); g->set(fx - 1, fy, C(0xf0a020)); g->set(fx, fy + 1, C(0xf0a020)); g->set(fx - 1, fy - 1, C(0xfff6a0));
    }
  }
  // 感電スパーク
  if (o.b(F_spark)) {
    Col sp = C(0xfff27a), sp2 = C(0xffd000); real T0 = A.top, B0 = A.bot; int fl2 = frame & 1;
    auto zig = [&](std::initializer_list<Pt> pts) {
      for (auto& q : pts) g->set(q.x, q.y, fl2 ? sp : sp2);
      for (auto& q : pts) g->set(q.x + 1, q.y, fl2 ? sp2 : sp);
    };
    zig({{A.back - 3, T0 + 1}, {A.back - 1, T0 - 1}, {A.back, T0 + 1}, {A.back + 2, T0 - 2}, {A.back + 3, T0 - 4}});
    zig({{A.front + 1, T0 + 2}, {A.front + 3, T0}, {A.front + 3, T0 + 2}, {A.front + 5, T0 - 1}, {A.front + 6, T0 - 3}});
    zig({{cx - 6, B0 + 3}, {cx - 4, B0 + 5}, {cx - 3, B0 + 3}, {cx - 1, B0 + 6}, {cx, B0 + 8}});
    zig({{cx + 1, T0 - 5}, {cx + 2, T0 - 7}, {cx + 3, T0 - 5}, {cx + 4, T0 - 8}, {cx + 5, T0 - 10}});
  }
  // ぴかぴか
  if (o.b(F_shine)) {
    bool gold = p == &PAL[PL_gold];
    Col sh2 = gold ? C(0xffffff) : C(0xbfeaff);
    g->set(cx - 7, -1, sh2); g->set(cx - 6, -2, sh2); g->set(cx - 5, -3, sh2); g->set(cx - 4, -4, sh2);
    g->set(cx - 5, 0, sh2); g->set(cx - 4, -1, sh2);
    for (real bsx = A.back + 2; bsx < cx + 6; bsx += 4) { Col c = gold ? C(0xfff27a) : C(0xd8e8f0); g->set(bsx, 4, c); g->set(bsx + 1, 3, c); g->set(bsx + 2, 2, c); }
    real wx9 = A.isFront ? -6 : cx - 9, wy9 = A.isFront ? 2 : -6;
    static const int DD[4][2] = {{0, 0}, {3, 0}, {0, 3}, {3, 3}};
    for (auto& d : DD) { g->set(wx9 + d[0], wy9 + d[1], C(0xffffff)); g->set(wx9 + d[0] + 1, wy9 + d[1], C(0xffffff)); g->set(wx9 + d[0], wy9 + d[1] + 1, C(0xffffff)); g->set(wx9 + d[0] + 1, wy9 + d[1] + 1, p->L); }
  }
  // 風船
  if (o.b(F_balloon)) {
    real gx0 = A.isFront ? -2 : cx;
    real L1[5][2] = {{gx0 - 9, -9}, {gx0 - 8, -10}, {gx0 - 7, -11}, {gx0 - 6, -11}, {gx0 - 5, -12}};
    for (auto& q : L1) g->set(q[0], q[1], C(0xffffff));
    g->set(gx0 - 10, -7, C(0xffffff)); g->set(gx0 - 10, -6, C(0xffffff));
    g->set(gx0 - 3, -12, C(0xfff4e0));
  }
  // 河豚のトゲ
  if ((o.b(F_puff) || o.b(F_balloon)) && !o.b(F_balloon) && !o.b(F_round)) {
    for (int a2 = 0; a2 < 16; a2++) {
      real ang = a2 / 16.0 * JS_PI * 2 + 0.2;
      if (!A.isFront && cos(ang) < -0.8) continue;
      real bx = cos(ang), by = sin(ang), c0x = A.isFront ? 0 : cx - 1;
      for (int rr = 17; rr <= 20; rr++) g->set(c0x + R(bx * rr), R(by * rr), K);
      g->set(c0x + R(bx * 17 - by), R(by * 17 + bx), K); g->set(c0x + R(bx * 17 + by), R(by * 17 - bx), K);
    }
  }
  // 純金
  if (p == &PAL[PL_gold]) {
    for (int gy5 = -30; gy5 <= 30; gy5++)
      for (int gx5 = -45; gx5 <= 30; gx5++) {
        Col gc5 = g->get(gx5, gy5);
        if (gc5 != p->B && gc5 != p->F && gc5 != p->P && gc5 != p->D) continue;
        real dg = fmod(gx5 - gy5 - cx + 400, 13);
        if (dg == 0) g->seti(gx5, gy5, C(0xfffbe0));
        else if (dg == 1 || dg == 6) g->seti(gx5, gy5, p->L);
        else if (dg == 9 && gc5 == p->B) g->seti(gx5, gy5, C(0xe0a820));
      }
  }
  // 冷凍
  if (o.b(F_frozen)) {
    for (int fy7 = -26; fy7 <= 26; fy7++)
      for (int fx7 = -46; fx7 <= 30; fx7++) {
        Col fc7 = g->get(fx7, fy7);
        if ((fc7 == p->B || fc7 == p->L || fc7 == p->D || fc7 == p->F) && hash(fx7 * 7, fy7 * 3) > 0.88) g->seti(fx7, fy7, C(0xffffff));
      }
  }
  if (o.b(F_belly) && !A.isFront) {
    g->set(A.fxm + 2, A.my + 3, C(0xc8903c)); g->set(A.fxm + 1, A.my + 5, C(0x9a6a2a)); g->set(A.fxm + 3, A.my + 6, C(0xc8903c)); g->set(A.fxm - 1, A.my + 3, C(0xc8903c));
  }
  if (o.b(F_frozen)) addIce(g);
  if (o.b(F_glitch)) glitchGrid(g, frame);
}

void drawFace(Grid* g, const Opts& o, const Pal* p, const Anchor& A) {
  Col K = p->K; const Eyes& E = A.E;
  bool cheeks = (o.b(F_cheeks) || o.b(F__cheeks)) && !o.b(F_stone);
  real bob = cheekBob(o);
  const char* mk = mouthOf(o);
  real cr = jmax(3, E.r * 0.95);
  if (cheeks) {
    if (A.q) { puffCheek(g, A.mx + 5, A.my + 1 + bob, cr * 0.9, p, K); puffCheek(g, A.mx - 6, A.my + 1 + bob, cr, p, K); }
    else if (A.isFront) { puffCheek(g, -A.cw, A.my + bob, cr, p, K); puffCheek(g, A.cw, A.my + bob, cr, p, K); }
    else { puffCheek(g, A.fxm, A.my + 1 + bob, cr, p, K); puffCheek(g, A.mx - 7, A.my + 1 + bob, cr, p, K); }
  }
  drawEyesOnGrid(g, o, p, E, A.isFront);
  bool strong = (o.b(F_blush) || o.is(F_eyes, "happy") || o.b(F_split) || o.is(F_eyes, "love")) && !o.b(F_stone) && !o.b(F_burnt) && !o.b(F_frozen);
  if (!cheeks && strong) {
    real e2y = E.hasEy2 ? E.ey2 : E.ey;
    real spots[2][2]; int ns;
    if (A.isFront) { spots[0][0] = E.ex2 - 2; spots[0][1] = E.ey + ceil(E.r) + 2; spots[1][0] = E.ex1 - 1; spots[1][1] = E.ey + ceil(E.r) + 2; ns = 2; }
    else if (A.q) { spots[0][0] = E.ex2 - 2; spots[0][1] = e2y + ceil(E.r) + 2; ns = 1; }
    else { spots[0][0] = E.ex2 - 1; spots[0][1] = e2y + ceil(E.r) + 2; ns = 1; }
    for (int i = 0; i < ns; i++) {
      real sx = spots[i][0], sy = spots[i][1];
      for (int dx = -1; dx <= 2; dx++) {
        if (g->get((int)floor(sx + dx), (int)floor(sy)) != K) g->set(sx + dx, sy, BLUSH);
        if (dx >= 0 && dx <= 1 && g->get((int)floor(sx + dx), (int)floor(sy + 1)) != K) g->set(sx + dx, sy + 1, BLUSH);
      }
      if (o.b(F_blush)) { g->set(sx - 1, sy + 1, C(0xe04a6a)); g->set(sx + 1, sy, C(0xe04a6a)); g->set(sx + 3, sy - 1, C(0xe04a6a)); }
    }
  }
  putMouth(g, mk, A.mx, A.my, A.isFront && !A.q, p, K, true);
}

// ---------- 尾・背びれ・足びれ ----------
static const Pt TAIL_PTS[] = {{0.21, -0.55}, {0.49, -0.9}, {0.73, -1}, {0.92, -0.9}, {1, -0.65}, {0.97, -0.28}, {0.77, 0}, {0.98, 0.27}, {1, 0.59}, {0.89, 0.83}, {0.68, 0.91}, {0.45, 0.79}, {0.2, 0.53}};
static const Pt TUCKED_TAIL[] = {{0.29, -0.62}, {0.66, -0.94}, {0.9, -0.96}, {1, -0.69}, {0.95, 0}, {1, 0.66}, {0.91, 0.88}, {0.64, 0.88}, {0.26, 0.57}};
static const real TAIL_RAYS[] = {-1.03, 0, 0.93}, TUCKED_TAIL_RAYS[] = {-0.55, 0.5};
void stampTailV15(Grid* g, real tb, real ty0, real L, real H, real hp, real bend, real ty, const Pal* p, Col K, bool tucked) {
  Pt poly[16]; int np = 0;
  poly[np++] = Pt{-2, -hp};
  const Pt* pts = tucked ? TUCKED_TAIL : TAIL_PTS;
  int n = tucked ? 9 : 13;
  for (int i = 0; i < n; i++) poly[np++] = Pt{pts[i].x * L, pts[i].y * H};
  poly[np++] = Pt{-2, hp};
  auto off = [&](real d) { real k = jmax(0, d) / jmax(1, L); return bend * k * k + ty * k; };
  auto inside = [&](real x, real y) { real d = tb - (x + 0.5); if (d < -2 || d > L + 1) return false; return inPoly(d, y + 0.5 - ty0 - off(d), poly, np); };
  real box[4] = {tb - L - 3, ty0 - H - 8, tb + 3, ty0 + H + 8};
  g->stamp([&](int x, int y) -> Col { return inside(x, y) ? p->F : 0; }, K, box);
  const real* rays = tucked ? TUCKED_TAIL_RAYS : TAIL_RAYS;
  int nr = tucked ? 2 : 3;
  if (L >= 5 && H >= 4.5)
    for (int r = 0; r < nr; r++) {
      real s = rays[r]; long long last = LLONG_MIN;
      for (real d = L * 0.3; d <= L * 0.86; d += 0.25) {
        real x = floor(tb - d), y = floor(ty0 + s * (d + 1) * (H / L) * 0.62 + off(d));
        long long key = (long long)x * 100000 + (long long)y;
        if (key == last) continue;
        last = key;
        if (!inside(x, y) || !inside(x - 1, y) || !inside(x + 1, y) || !inside(x, y - 1) || !inside(x, y + 1)) continue;
        g->set(x, y, K);
      }
    }
}
void stampDorsalV15(Grid* g, real bx, real top, real w, real dh, real dl, const Pal* p, Col K) {
  real hw = w / 2;
  Pt poly[8] = {{bx + hw + 0.5, top + 2.5}, {bx + hw - 0.5, top - 1.6 * dh}, {bx + hw * 0.45 + dl * 0.2, top - 2.8 * dh}, {bx + hw * 0.1 + dl * 0.4, top - 4.6 * dh},
    {bx - hw * 0.35 + dl * 0.7, top - 4.5 * dh}, {bx - hw * 0.6 + dl, top - 3.2 * dh}, {bx - hw + dl, top - 1.6 * dh}, {bx - hw - 0.5, top + 2.5}};
  real box[4] = {bx - hw - 4, top - 8, bx + hw + 4, top + 4};
  g->stamp([&](int x, int y) -> Col { return inPoly(x + 0.5, y + 0.5, poly, 8) ? p->F : 0; }, K, box);
  real qs[2][3] = {{bx + hw * 0.35, 0.2, 2.6}, {bx - hw * 0.25, 0.55, 3.4}};
  for (auto& q : qs)
    for (real k = 0; k <= q[2] * dh; k += 0.5) {
      real x = floor(q[0] + dl * q[1] * k / 4), y = floor(top - k + 0.5);
      if (g->get((int)x, (int)y - 1) == p->F && g->get((int)x, (int)y) == p->F) g->set(x, y, K);
    }
}
void stampFeetV15(Grid* g, const Foot* feet, int n, const Pal* p, Col K) {
  Col finColor = p->VF ? p->VF : p->F;
  real x0 = 1e9, x1 = -1e9, y0 = 1e9, y1 = -1e9;
  for (int i = 0; i < n; i++) { const Foot& f = feet[i]; x0 = jmin(x0, f.x - 4); x1 = jmax(x1, f.x + 4); y0 = jmin(y0, f.y - 1); y1 = jmax(y1, f.y + f.len + 2); }
  real box[4] = {x0 - 2, y0, x1 + 2, y1};
  g->stamp([&](int x, int y) -> Col {
    for (int i = 0; i < n; i++) {
      const Foot& f = feet[i]; real v = y + 0.5 - f.y;
      if (v < 0 || v > f.len) continue;
      real c = f.x + f.off * v / f.len, w = v > f.len - 1 ? 1 : 1.65;
      if (fabs(x + 0.5 - c) <= w) return finColor;
    }
    return 0;
  }, K, box);
}
real colTop(real x, const Stage& S, const Opts& o, real lim) { for (real y = -lim; y < lim; y++) if (bodyIn(x, y, S, o)) return y; return 0; }
real colBot(real x, const Stage& S, const Opts& o, real lim) { for (real y = lim; y > -lim; y--) if (bodyIn(x, y, S, o)) return y; return 0; }
void gillLine(Grid* g, real x0, real y0, real y1, const Pal* p, Col K) {
  long long last = LLONG_MIN;
  for (real s = 0; s <= 1.0001; s += 0.02) {
    real x = floor(x0 - 1.3 * sin(s * JS_PI * 0.85) + 2.6 * s * s), y = floor(y0 + (y1 - y0) * s);
    long long key = (long long)x * 100000 + (long long)y;
    if (key == last) continue;
    last = key;
    Col c = g->get((int)x, (int)y);
    if (c == p->B || c == p->P) g->set(x, y, K);
  }
}
void stampFan(Grid* g, real ox, real oy, real a0, real a1, int n, real len, real bw, Col fill, Col K, bool jag, real r0) {
  std::vector<Pt> tris;
  if (!r0) r0 = 1;
  for (int i = 0; i < n; i++) {
    real a = n > 1 ? a0 + (a1 - a0) * i / (n - 1) : a0, ca = cos(a), sa = sin(a);
    real L = r0 + (len - r0) * (jag && (i & 1) ? 0.72 : 1), w1 = bw * 0.75, m = L - 2.6;
    tris.push_back(Pt{ox + ca * r0 - sa * bw, oy + sa * r0 + ca * bw}); tris.push_back(Pt{ox + ca * m - sa * w1, oy + sa * m + ca * w1});
    tris.push_back(Pt{ox + ca * L, oy + sa * L}); tris.push_back(Pt{ox + ca * m + sa * w1, oy + sa * m - ca * w1});
    tris.push_back(Pt{ox + ca * r0 + sa * bw, oy + sa * r0 - ca * bw});
  }
  real r = len + 2;
  real box[4] = {ox - r, oy - r, ox + r, oy + r};
  int nt = n;
  g->stamp([&](int x, int y) -> Col { for (int j = 0; j < nt; j++) if (inPoly(x + 0.5, y + 0.5, &tris[j * 5], 5)) return fill; return 0; }, K, box);
}

}  // namespace kingyo
