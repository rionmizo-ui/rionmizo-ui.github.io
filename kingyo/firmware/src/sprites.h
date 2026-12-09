// sprites.h — sprites.js（GoldfishSprites）の C++ 版の入口
#pragma once
#include "canvas.h"
#include "grid.h"
#include "opts.h"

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
