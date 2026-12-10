// spr.h — sprites.js の移植で共通に使う色・パレット・段階・小道具
#pragma once
#include "real.h"
#include <vector>
#include "grid.h"
#include "opts.h"
#include "fdpow.h"
#include <climits>

namespace kingyo {

// ---------- 色（sprites.js 先頭） ----------
static const Col O = C(0x1d4d4a), FK = C(0x2a1408);
static const Col WATER = C(0x5fcfb8), WATER_D = C(0x56c4ae), AIR = C(0xa6e6d6);
static const Col CREAM = C(0xfff8e8), PAPER = C(0xf8f0d8);
static const Col SAND = C(0xf0b070), SAND_D = C(0xc98a50), SAND_B = C(0xe49c5c);
static const Col WEED = C(0x3d9a3a), WEED_L = C(0x7cc24a);
static const Col BLUSH = C(0xff7a8a), BLUSH_S = C(0xffa890), TONGUE = C(0xff6a7a), MOUTH_IN = C(0x5a1a12), LIP = C(0xff4a14), TOOTH = C(0xffffff);
static const Col LIP_L = C(0xff8a5a), SLIT = C(0x6e6262);
static const Col TEAR = C(0x8ad8ff), TEAR_D = C(0x3a9ad8), HEART = C(0xff3a6a), HEART_L = C(0xffa0b8), SPARK_P = C(0x203070);
extern const Col PUPIL;

enum PalId { PL_normal, PL_white, PL_frozen, PL_burnt, PL_poison, PL_gaunt, PL_xray, PL_old, PL_gold, PL_lime, PL_pink, PL_yellow,
  PL_oldLime, PL_oldPink, PL_oldYellow, PL_sky, PL_purple, PL_oldSky, PL_oldPurple, PL_himono, PL_loach, PL_ghost, PL_COUNT };
extern const Pal PAL[PL_COUNT];
extern const char* const PAL_NAMES[PL_COUNT];
int palIdByName(const char* n);   // なければ -1
// 体色（orange lime pink yellow sky purple）
enum ColorId { CO_orange, CO_lime, CO_pink, CO_yellow, CO_sky, CO_purple, CO_COUNT };
extern const char* const COLOR_NAMES[CO_COUNT];
extern const Col ACCENT[CO_COUNT][3];
extern const PalId OLDPAL[CO_COUNT];
extern Pal FISH_PALETTES[CO_COUNT];   // normal lime pink yellow sky purple（体色用に作り直したもの）
const Pal* fishPal(const char* name);  // FISH_PALETTES[name]（normal/lime/...）なければ null
int colorOf(const Opts& o);            // ColorId（既定 orange）

// ---------- 段階 ----------
struct Stage { real cx, rx, ry, tb, hp, tl, th, er, vc, ft; bool gaunt; };
extern const Stage STAGES[4];   // 1..3
int stageOf(const Opts& o);
const Pal* palOf(const Opts& o);

// ---------- 小道具 ----------
struct Pt { real x, y; };
bool inPoly(real x, real y, const Pt* pts, int n);
inline real R(real v) { return jround(v); }
#ifndef KINGYO_FLOAT
inline real hash(real a, real b) { return jhash(a, b); }
#else
// 本体用：jhash と同じ形の混ぜ方を整数だけで行う（模様は JS 版と少し変わる）。a, b は 1/256 単位まで見る
inline real hash(real a, real b) {
  int64_t A = (int64_t)(a * 256.0f), B = (int64_t)(b * 256.0f);
  uint32_t h = (uint32_t)((A * 374761393LL + B * 668265263LL) >> 8);
  uint32_t t = h ^ (h >> 13);
  uint32_t h2 = t * 1274126177u;
  return (real)((h2 ^ (h2 >> 16)) >> 8) * (1.0f / 16777216.0f);
}
#endif
// 文字の表（legend）。'.' と ' ' は透明
struct Legend {
  Col c[128];
  Legend() { for (int i = 0; i < 128; i++) c[i] = 0; }
  Legend& operator()(char k, Col v) { c[(unsigned char)k & 127] = v; return *this; }
};
Grid* artL(std::initializer_list<const char*> rows, const Legend& lg);
void stampArt(Grid* g, const char* const* rows, int n, int x0, int y0, const Legend& lg);

// 目
struct Eyes { real ex1, ex2, ey, ey2, r, front; bool hasEy2; real r1 = 0; bool q = false; };
Eyes eyeCenters(const Stage& S, const Opts& o);
struct Lips { real x, y; };
Lips lipsAt(const Stage& S, const Opts& o);
// decorate / drawFace の位置の手がかり
struct Anchor {
  real cx, top, bot, front, back, fxm, mx, my, ry, tb, cw; bool isFront, q; Eyes E; const Stage* S;
};

bool bodyIn(real x, real y, const Stage& S, const Opts& o);
real bellyY(real x, const Stage& S, const Opts& o);
// 胴の色（輪郭 2px・お腹・尾側の影）。inBody(x,y) は体の内外
template <class IB> Col fishBodyColor(IB inBody, real x, real y, const Pal* p, bool thick, bool belly, bool tailSide) {
  bool edge = !inBody(x - 1, y) || !inBody(x + 1, y) || !inBody(x, y - 1) || !inBody(x, y + 1);
  if (thick && edge) return p->K;
  if (belly) return p->P;
  if (tailSide && (thick ? !inBody(x - 2, y) : edge)) return p->D;
  return p->B;
}
const char* mouthOf(const Opts& o);
real cheekBob(const Opts& o);
void putMouth(Grid* g, const char* key, real mcx, real mcy, bool front, const Pal* p, Col K, bool fishFace);
void thicken(Grid* g, Col K);
void puffCheek(Grid* g, real cx0, real cy0, real r, const Pal* p, Col K);
void drawBrows(Grid* g, const char* type, const Eyes& E, Col K, bool front);
Grid* markArt(const char* name);
void drawMark(Canvas& ctx, real x, real y, const char* name, real t, real sc);
void decorate(Grid* g, const Opts& o, const Pal* p, const Anchor& A, int frame, real ph);
void drawFace(Grid* g, const Opts& o, const Pal* p, const Anchor& A);
void stampTailV15(Grid* g, real tb, real ty0, real L, real H, real hp, real bend, real ty, const Pal* p, Col K, bool tucked);
void stampDorsalV15(Grid* g, real bx, real top, real w, real dh, real dl, const Pal* p, Col K);
struct Foot { real x, y, len, off; };
void stampFeetV15(Grid* g, const Foot* feet, int n, const Pal* p, Col K);
real colTop(real x, const Stage& S, const Opts& o, real lim);
real colBot(real x, const Stage& S, const Opts& o, real lim);
void gillLine(Grid* g, real x0, real y0, real y1, const Pal* p, Col K);
void stampFan(Grid* g, real ox, real oy, real a0, real a1, int n, real len, real bw, Col fill, Col K, bool jag, real r0);
// 目（fish_eyes.cpp）
void drawEye(Grid* g, real ex, real ey, real r, const char* type, const Pal* p, const char* look, bool smallPupil);
void drawEyesOnGrid(Grid* g, const Opts& o, const Pal* p, const Eyes& E, bool isFront);
void addIce(Grid* g);
Grid* squeeze(Grid* g, real fx, real fy, real cxp, real cyp);
Grid* buildFish(const Opts& o, int frame, Stage S, const real* splitExt, int tframe);
Grid* buildFront(const Opts& o, int frame, const Stage& S, int tframe);
Grid* buildQuarter(const Opts& o, int frame, const Stage& S, int tframe);
Grid* buildSkeleton(Grid* g, const Opts& o, real ph, const Stage& S, const real* splitExt);
void stuckCut(Grid* g, const Stage& S, const Pal* p, Col K);
struct LookV { real x, y; };
LookV lookOf(const char* look);
void glitchGrid(Grid* g, int frame);

}  // namespace kingyo
