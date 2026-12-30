// visgone_test.cpp — お客さんがいる時に「別の原因」で死んでも、お客さんが固まらずに帰るか（お客さん 7 × 死因）。お客さんの事故は、その動きのまま終わるか
//   g++ -std=gnu++20 -O1 -DCANVAS_RGB888 -Isrc native/visgone_test.cpp $(ls src/*.cpp | grep -v main.cpp) -o /tmp/visgone_test && /tmp/visgone_test
#define private public
#include "game.h"
#undef private
#include <stdio.h>
#include <math.h>
using namespace kingyo;
int main() {
  int ng = 0, n = 0; double worst = 0; int tries = 0;
  for (int v = 0; v < 7; v++) for (int k = 0; k < C_COUNT; k++) {
    if (causeRetired((CauseId)k) || k == C_NETTED || k == C_NONE) continue;
    bool own = k == C_KICKED || k == C_HAIRCUT || k == C_SQUASHED || k == C_LOACH || k == C_CATFISH || k == C_FROG; if (own) continue;
    seedRandom(v * 100 + k + 7 + tries * 10007); Game* g = new Game(); g->g->fishNo = 5;
    for (int i = 0; i < 2000 && !(g->mode == M_PLAY && !g->busy); i++) { if (g->mode == M_TITLE && i % 10 == 0) g->press(B_FEED); g->update(1 / 30.0); }
    g->evAt = 1e9; g->forceVisitor = v; g->visitAt = g->T; for (int i = 0; i < 30 * 40 && !g->hasVis; i++) { g->visitAt = fmin(g->visitAt, g->T); g->update(1 / 30.0); } for (int i = 0; i < 30 * 3; i++) g->update(1 / 30.0);
    if (!g->hasVis) { if (g->mode != M_PLAY && tries++ < 20) { delete g; k--; continue; } printf("お客さんが来ない %d\n", v); ng++; continue; }   // 来る前に即死のくじを引いた時は、たねを変えてやり直す
    if (CAUSES[k].kind == ENDING) g->debugEnding((CauseId)k); else g->debugDeath((CauseId)k);
    double t0 = g->T, still = 0, x = g->vis.x, y = g->vis.y; bool bad = false;
    while (g->T - t0 < 14 && g->hasVis) { g->update(1 / 30.0); if (g->mode == M_PLAY) { t0 = g->T; if (g->T > 200) break; continue; } if (hypot(g->vis.x - x, g->vis.y - y) < 0.05) still += 1 / 30.0; else still = 0; x = g->vis.x; y = g->vis.y; if (still > 2) bad = true; }
    n++; double d = g->T - t0; if (g->hasVis || bad) { ng++; printf("NG お客さん%d 死因%d 残る%d 固まる%d\n", v, k, g->hasVis, bad); } else if (d > worst) worst = d;
    delete g;
  }
  printf("%s %d 組・NG %d・帰るまで最大 %.1f 秒\n", ng ? "NG" : "ALL OK", n, ng, worst); return ng != 0;
}
