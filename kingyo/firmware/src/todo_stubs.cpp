// todo_stubs.cpp — まだ移していない関数の仮置き（移したらここから消す）
#include "spr.h"
#include "sprites.h"

namespace kingyo {

void drawSmoke(Canvas&, double, double, double) {}
void drawFumes(Canvas&, double, double, double) {}
void drawStars(Canvas&, double, double, double) {}
void drawLightning(Canvas&, double, double, double) {}
void drawBolt(Canvas&, double, double, double, int, bool) {}
void drawSparkles(Canvas&, double, double, double, double) {}
void drawDrop(Canvas&, double, double) {}
void drawBubble(Canvas&, double, double, double) {}
void drawHalo(Canvas&, double, double, double, double) {}
void drawSoul(Canvas&, double, double, double, double) {}
void drawCrack(Canvas&, double, double, double) {}
void drawButterfly(Canvas&, double, double, double) {}
void drawFly(Canvas&, double, double, double) {}
void drawPolaroid(Canvas&, double, double, const Opts&) {}
void drawBoiled(Canvas&, double, double, const Opts&) {}
void drawHermit(Canvas&, double, double, double) {}
void drawWings(Canvas&, double, double, const Opts&, double, const Stage&, double, bool, double, double, bool) {}
Grid* buildFlat(const Opts&, const Stage&) { return new Grid(1, 1, 0, 0); }
Grid* buildKnot(const Opts&, int, const Stage&, int) { return new Grid(1, 1, 0, 0); }
Grid* buildLegs(const Opts&, int, const Stage&, double) { return new Grid(1, 1, 0, 0); }
Grid* addBump(Grid* g0, const Stage&, bool, double, double) { Grid* g = new Grid(g0->w, g0->h, g0->ox, g0->oy); memcpy(g->c, g0->c, sizeof(Col) * g0->w * g0->h); return g; }
bool dieExists(int) { return false; }
void drawDie(Canvas&, double, double, const Opts&) {}
Grid* buildSkeleton(Grid* g, const Opts&, double, const Stage&, const double*) { return g; }
void stuckCut(Grid*, const Stage&, const Pal*, Col) {}

}  // namespace kingyo
