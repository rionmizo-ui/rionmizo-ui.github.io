// deadwait_test.cpp — 死んだ画面と死因カードで 60 秒さわらないと、図鑑に入れてからスタート画面へもどる試験
//   g++ -std=gnu++20 -O1 -DCANVAS_RGB888 -Isrc native/deadwait_test.cpp $(ls src/*.cpp | grep -v main.cpp) -o /tmp/deadwait && /tmp/deadwait
#define private public
#include "game.h"
#undef private
#include <stdio.h>
#include <string.h>
using namespace kingyo;
static int ng = 0, saves = 0; static pix_t fb[160 * 240];
static void ck(bool ok, const char* s) { if (!ok) ng++; printf("%s %s\n", ok ? "  OK" : "NG", s); }
static void run(Game* g, double t) { Canvas c; c.attach(fb); for (int i = 0; i < t * 24; i++) { g->frame(1 / 24.0); if (i % 6 == 0) g->render(c); } }
static Game* dead(CauseId id, int have) {   // 図鑑に have 種ある状態で死なせて、すくえるまで進める
  for (int r = 0;; r++) {
    seedRandom(62 + r * 1000); Game* g = new Game(); g->g->fishNo = 10; int n = 0; for (int p = 0; n < have; p++) if (zukanAt(p) != id) { g->g->record(zukanAt(p)); n++; }
    g->onSave = [](const Logic&) { saves++; }; g->press(B_FEED); for (int i = 0; i < 500 && !(g->mode == M_PLAY && !g->busy); i++) g->update(1 / 24.0);
    if (g->mode != M_PLAY || g->busy || !strcmp(g->fish.eyes, "x")) continue;
    g->debugDeath(id); for (int i = 0; i < 24 * 40 && !(g->mode == M_DEAD && g->netReady); i++) g->frame(1 / 24.0); return g;
  }
}
int main() {
  { Game* g = dead(C_CAT, 3); saves = 0; ck(g->mode == M_DEAD && g->netReady && !g->g->inZukan(C_CAT), "死んだ直後は、まだ図鑑に入っていない"); run(g, 58); ck(g->mode == M_DEAD, "58 秒では、もどらない"); run(g, 3); ck(g->mode == M_TITLE && g->titlePage == 0, "60 秒でスタート画面"); ck(g->g->inZukan(C_CAT) && g->g->zukanCount() == 4 && saves == 1, "図鑑に入って、セーブされる"); run(g, 90); ck(g->mode == M_TITLE, "スタート画面のまま"); g->press(B_FEED); run(g, 5); ck(g->mode == M_PLAY, "つぎの金魚で遊べる"); }
  { Game* g = dead(C_CAT, 3); run(g, 55); g->press(B_FEED); run(g, 55); ck(g->mode == M_DEAD, "どれか押すと数え直し"); g->openCombo(false); run(g, 100); ck(g->mode == M_ZUKAN, "図鑑を見ている間は、もどらない"); g->press(B_NET); run(g, 50); ck(g->mode == M_DEAD, "図鑑を閉じても、数え直し"); g->press(B_NET); run(g, 15); ck(g->mode == M_CARD, "すくうとカード"); int n = g->g->zukanCount();
    g->press(B_NET); run(g, 100); ck(g->mode == M_ZUKAN, "カードから開いた図鑑では、もどらない"); g->press(B_NET); run(g, 55); ck(g->mode == M_CARD, "閉じると、カードで数え直し"); run(g, 6); ck(g->mode == M_TITLE && g->g->zukanCount() == n, "カードでも 60 秒でスタート画面"); }
  { Game* g = dead(C_CAT, 29); g->press(B_NET); run(g, 15); ck(g->mode == M_CARD, "30 種目のカード"); run(g, 60); ck(g->mode == M_ROLL, "カードで待っても、エンドロールへ"); }
  { Game* g = dead(C_CAT, 29); run(g, 61); ck(g->mode == M_ROLL && !g->rollFull, "30 種目なら、短いエンドロールへ"); run(g, 30); ck(g->mode == M_TITLE, "そのあとスタート画面"); }
  { Game* g = dead(C_CAT, 39); run(g, 61); ck(g->mode == M_ROLL && g->rollFull, "40 種目なら、全部のエンドロールへ"); }
  puts(ng ? "NG" : "ALL OK"); return ng != 0;
}
