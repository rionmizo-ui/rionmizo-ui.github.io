// sprites.h — sprites.js（GoldfishSprites）の C++ 版の入口
#pragma once
#include "canvas.h"
#include "grid.h"
#include "opts.h"
#include <climits>
#include <cmath>

namespace kingyo {
struct Stage;

// 毎フレームの最初に呼ぶ（捨てたキャッシュの後片付け）
void spritesFrameStart();
const Opts* variantOf(const char* id);

// 金魚
void drawFish(Canvas& ctx, double x, double y, const Opts& o);

// まわりの演出・小物（fx.cpp ほか）
void drawSmoke(Canvas& ctx, double x, double y, double t);
void drawFumes(Canvas& ctx, double x, double y, double t);
void drawStars(Canvas& ctx, double x, double y, double t);
void drawLightning(Canvas& ctx, double x, double y, double t);
void drawBolt(Canvas& ctx, double x, double y, double sc, int ph, bool flip);
void drawSparkles(Canvas& ctx, double x, double y, double t, double r);
void drawDrop(Canvas& ctx, double x, double y);
void drawBubble(Canvas& ctx, double x, double y, double r);
void drawHalo(Canvas& ctx, double x, double y, double s, double t);
void drawSoul(Canvas& ctx, double x, double y, double t, double s);
void drawCrack(Canvas& ctx, double x, double y, double size);
void drawButterfly(Canvas& ctx, double x, double y, double t);
void drawFly(Canvas& ctx, double x, double y, double t);
void drawPolaroid(Canvas& ctx, double x, double y, const Opts& o);
void drawBoiled(Canvas& ctx, double x, double y, const Opts& o);
void drawHermit(Canvas& ctx, double x, double y, double t);
void drawWings(Canvas& ctx, double x, double y, const Opts& o, double sc, const Stage& S, double t, bool front, double fx, double fy, bool mirror);
Grid* buildFlat(const Opts& o, const Stage& S);
Grid* buildKnot(const Opts& o, int frame, const Stage& S, int tframe);
Grid* buildLegs(const Opts& o, int frame, const Stage& S, double legLen);
Grid* addBump(Grid* g0, const Stage& S, bool isFront, double offx, double qx);
bool dieExists(int k);
int dieSeqIndex(const char* k);   // 死に方の名前 → 表の番号（なければ -1）
int dieHold(int k); int dieFps(int k); int dieSub(int k);

// 画像（assets.cpp）。frame=INT_MIN は「指定なし」、alpha<0 は「指定なし」、ax/ay=NAN は「絵の基準点」
struct AssetOpt {
  const char* color = nullptr; int dir = 0; double scale = 0, sx = 0, sy = 0, rot = 0; int frame = INT_MIN; double alpha = -1;
  double ax = NAN, ay = NAN; uint32_t tint = 0; double tintA = 0;
  bool wave = false; double waveT = 0, waveAmp = 2, waveLen = 0.25, waveSpeed = 8;
};
bool hasAsset(const char* name);
bool assetBox(const char* name, double* w, double* h, double* ax, double* ay, int* n);
bool drawAsset(Canvas& ctx, const char* name, double x, double y, const AssetOpt& o = AssetOpt());

// UI（ui.cpp）
void drawIcon(Canvas& ctx, double x, double y, const char* icon);
void drawThought(Canvas& ctx, double x, double y, const char* icon, bool mirror);
void drawIconSlot(Canvas& ctx, const char* icon);
void drawBadge(Canvas& ctx, double x, double y, const char* label);
void drawBrush(Canvas& ctx, double x, double y, double t);

// 金魚すくいの網（net.cpp）。(x,y)＝輪の中心。Back → 中身 → Front の順に描く
struct NetOpt { double t = 0, sag = 0.45, tilt = 0; bool wet = false, drip = false; double handle = 0; };
void drawNetBack(Canvas& ctx, double x, double y, const NetOpt& o);
void drawNetFront(Canvas& ctx, double x, double y, const NetOpt& o);

// 死亡カード・図鑑（card.cpp）。死因の絵は cards_data.h に焼いたもの
void drawBaked(Canvas& ctx, int img, int x, int y, int w);
void drawCard(Canvas& ctx, int causeId, bool isNew, int no, int total, const char* color);
void drawZukan(Canvas& ctx, uint64_t found, int cursor);
void drawZukanUI(Canvas& ctx, uint64_t found, int cur);
const char* causeHint(int id);
const char* causeRecipe(int id, int line);   // 「おしかた」の行（なければ nullptr）

// 水槽・小物（tank.cpp）
struct Crater { double x, y; };
void drawTank(Canvas& ctx, double t, int dirt);
void drawSandFront(Canvas& ctx, double t, int dirt, const Crater* crater);
double tankSurfaceY(double x, double t);
double sandY(double x);
void ellipse(Canvas& ctx, double cx, double cy, double rx, double ry, Col col);
void ellipseP(Canvas& ctx, double cx, double cy, double rx, double ry, Paint p);
void drawSuctionLines(Canvas& ctx, double x, double y, double t);
void drawSplash(Canvas& ctx, double x, double y, double t);
void drawFlame(Canvas& ctx, double x, double y, int dir, double t);
void drawPop(Canvas& ctx, double x, double y, double r, double t);
void drawPellet(Canvas& ctx, double x, double y, const char* type, double t);
void drawGoldPellet(Canvas& ctx, double x, double y, double t);
void drawPoop(Canvas& ctx, double x, double y);
void drawGauge(Canvas& ctx, double value, double max);
void drawMeteor(Canvas& ctx, double x, double y, double t, double size);
void drawCrater(Canvas& ctx, double x, double y, double t);
void drawDie(Canvas& ctx, double x, double y, const Opts& o);

}  // namespace kingyo
