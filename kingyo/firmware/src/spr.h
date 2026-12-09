// spr.h — sprites.js の移植で共通に使う色・パレット・段階・小道具
#pragma once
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
struct Stage { double cx, rx, ry, tb, hp, tl, th, er, vc, ft; bool gaunt; };
extern const Stage STAGES[4];   // 1..3
int stageOf(const Opts& o);
const Pal* palOf(const Opts& o);

// ---------- 小道具 ----------
struct Pt { double x, y; };
bool inPoly(double x, double y, const Pt* pts, int n);
inline double R(double v) { return jround(v); }
inline double hash(double a, double b) { return jhash(a, b); }
// 文字の表（legend）。'.' と ' ' は透明
struct Legend {
  Col c[128];
  Legend() { for (int i = 0; i < 128; i++) c[i] = 0; }
  Legend& operator()(char k, Col v) { c[(unsigned char)k & 127] = v; return *this; }
};
Grid* artL(std::initializer_list<const char*> rows, const Legend& lg);
void stampArt(Grid* g, const char* const* rows, int n, int x0, int y0, const Legend& lg);

// 目
struct Eyes { double ex1, ex2, ey, ey2, r, front; bool hasEy2; double r1 = 0; bool q = false; };
Eyes eyeCenters(const Stage& S, const Opts& o);
struct Lips { double x, y; };
Lips lipsAt(const Stage& S, const Opts& o);
// decorate / drawFace の位置の手がかり
struct Anchor {
  double cx, top, bot, front, back, fxm, mx, my, ry, tb, cw; bool isFront, q; Eyes E; const Stage* S;
};

bool bodyIn(double x, double y, const Stage& S, const Opts& o);
double bellyY(double x, const Stage& S, const Opts& o);
// 胴の色（輪郭 2px・お腹・尾側の影）。inBody(x,y) は体の内外
template <class IB> Col fishBodyColor(IB inBody, double x, double y, const Pal* p, bool thick, bool belly, bool tailSide) {
  bool edge = !inBody(x - 1, y) || !inBody(x + 1, y) || !inBody(x, y - 1) || !inBody(x, y + 1);
  if (thick && edge) return p->K;
  if (belly) return p->P;
  if (tailSide && (thick ? !inBody(x - 2, y) : edge)) return p->D;
  return p->B;
}
const char* mouthOf(const Opts& o);
double cheekBob(const Opts& o);
void putMouth(Grid* g, const char* key, double mcx, double mcy, bool front, const Pal* p, Col K, bool fishFace);
void thicken(Grid* g, Col K);
void puffCheek(Grid* g, double cx0, double cy0, double r, const Pal* p, Col K);
void drawBrows(Grid* g, const char* type, const Eyes& E, Col K, bool front);
Grid* markArt(const char* name);
void drawMark(Canvas& ctx, double x, double y, const char* name, double t, double sc);
void decorate(Grid* g, const Opts& o, const Pal* p, const Anchor& A, int frame, double ph);
void drawFace(Grid* g, const Opts& o, const Pal* p, const Anchor& A);
void stampTailV15(Grid* g, double tb, double ty0, double L, double H, double hp, double bend, double ty, const Pal* p, Col K, bool tucked);
void stampDorsalV15(Grid* g, double bx, double top, double w, double dh, double dl, const Pal* p, Col K);
struct Foot { double x, y, len, off; };
void stampFeetV15(Grid* g, const Foot* feet, int n, const Pal* p, Col K);
double colTop(double x, const Stage& S, const Opts& o, double lim);
double colBot(double x, const Stage& S, const Opts& o, double lim);
void gillLine(Grid* g, double x0, double y0, double y1, const Pal* p, Col K);
void stampFan(Grid* g, double ox, double oy, double a0, double a1, int n, double len, double bw, Col fill, Col K, bool jag, double r0);
// 目（fish_eyes.cpp）
void drawEye(Grid* g, double ex, double ey, double r, const char* type, const Pal* p, const char* look, bool smallPupil);
void drawEyesOnGrid(Grid* g, const Opts& o, const Pal* p, const Eyes& E, bool isFront);
void addIce(Grid* g);
Grid* squeeze(Grid* g, double fx, double fy, double cxp, double cyp);
Grid* buildFish(const Opts& o, int frame, Stage S, const double* splitExt, int tframe);
Grid* buildFront(const Opts& o, int frame, const Stage& S, int tframe);
Grid* buildQuarter(const Opts& o, int frame, const Stage& S, int tframe);
Grid* buildSkeleton(Grid* g, const Opts& o, double ph, const Stage& S, const double* splitExt);
void stuckCut(Grid* g, const Stage& S, const Pal* p, Col K);
struct LookV { double x, y; };
LookV lookOf(const char* look);
void glitchGrid(Grid* g, int frame);

}  // namespace kingyo
