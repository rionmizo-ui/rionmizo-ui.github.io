// ideas_dump.cpp — 図解（ideas/howto_b）用の遊んでいる画面を 1 枚撮る。引数：出力 PPM。firmware/src/*.cpp（main のほか）といっしょに clang++ -DCANVAS_RGB888 で作り、PNG にして ideas/art/screen.png へ
#define private public
#include "../firmware/src/game.h"
#undef private
#include <stdio.h>
using namespace kingyo;
static pix_t fb[160 * 240];
int main(int, char** argv) {
  Canvas c; c.attach(fb); seedRandom(77); Game g; const double DT = 1.0 / 30;
  for (int i = 0; i < 3; i++) g.press(B_FEED);
  for (int i = 0; i < 360 && !(g.mode == M_PLAY && !g.busy); i++) g.update(DT);
  const Button B[6] = {B_FEED, B_CLEAN, B_TOUCH, B_CLEAN, B_TOUCH, B_FEED};
  for (int k = 0; k < 6 && g.mode == M_PLAY; k++) { g.evAt = g.visitAt = g.gestAt = g.T + 999; g.pressNow(B[k]); for (int i = 0; i < 400 && (i < 30 || g.busy); i++) g.update(DT); }
  for (int i = 0; i < 60; i++) g.update(DT);
  g.fish.color = "orange"; g.bubbles.clear(); g.fish.x = 80; g.fish.y = 118; g.fish.face = g.fish.dir = 1; g.questT0 = g.T - 2;
  g.hasThought = true; g.thought = {"food", g.T + 9, false}; g.render(c);
  fprintf(stderr, "mode %d\n", (int)g.mode);
  FILE* f = fopen(argv[1], "wb"); fprintf(f, "P6\n160 240\n255\n"); for (auto v : fb) { fputc(v >> 16 & 255, f); fputc(v >> 8 & 255, f); fputc(v & 255, f); } fclose(f);
}
