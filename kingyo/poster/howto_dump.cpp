// howto_dump.cpp — A5 の遊び方に使う場面を、ゲームをそのまま動かして撮る。引数：出力フォルダ。make_howto.py が動かして、背景を抜いて使う
// want_food / want_clean / want_touch … 吹き出しでほしがっている所。net … 死んだ金魚を網ですくう所（どれも 160×240 の PPM）
#define private public
#include "../firmware/src/game.h"
#undef private
#include <stdio.h>
#include <string>
using namespace kingyo;
static pix_t fb[160 * 240];
static std::string out;
static void save(const char* n) { FILE* f = fopen((out + "/" + n + ".ppm").c_str(), "wb"); fprintf(f, "P6\n160 240\n255\n"); for (auto p : fb) { fputc(p >> 16 & 255, f); fputc(p >> 8 & 255, f); fputc(p & 255, f); } fclose(f); }
static const double DT = 1.0 / 30;
static Game* start(int seed) {
  seedRandom(seed); Game* g = new Game(); for (int i = 0; i < 3; i++) g->press(B_FEED);
  for (int i = 0; i < 360 && !(g->mode == M_PLAY && !g->busy); i++) g->update(DT);
  g->evAt = g->visitAt = g->gestAt = g->T + 999; g->fish.color = "orange"; return g;
}
int main(int, char** argv) {
  out = argv[1]; Canvas c; c.attach(fb);
  const char* W[3] = {"food", "clean", "touch"}; const char* IC[3] = {"food", "dirty", "touch"};
  for (int k = 0; k < 3; k++) {
    Game* g = start(77 + k); for (int i = 0; i < 40; i++) g->update(DT);
    g->bubbles.clear(); g->sceneOnly = false; g->fish.x = 70; g->fish.y = 130; g->fish.face = 1; g->fish.dir = 1; g->g->s.dirt = 0; g->questT0 = -99;
    g->hasThought = true; g->thought.icon = IC[k]; g->thought.until = g->T + 9; g->thought.urgent = false; g->render(c); save((std::string("want_") + W[k]).c_str());
  }
  Game* g = start(502); g->fish.x = 80; g->fish.y = 115; g->debugDeath(C_FROZEN);
  int ready = 0, in = 0;
  for (int i = 0; i < 30 * 30; i++) {
    g->update(DT); if (g->netReady && ++ready == 30) g->pressNow(B_NET);
    if (g->fish.inNet && ++in == 24) { g->bubbles.clear(); g->render(c); save("net"); break; }
  }
}
