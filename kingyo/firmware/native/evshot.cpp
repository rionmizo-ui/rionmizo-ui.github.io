// evshot.cpp — イベント（12種）とお客さん（6種）を1つずつ起こして、コマを並べた絵（PPM）に書き出す（パソコン用の確認）
// 使い方: ./evshot outdir
//   outdir/ev_<番号>_ok.ppm / ev_<番号>_ng.ppm  … イベント（正しいボタン／ちがうボタン）
//   outdir/vis_<番号>_ok.ppm / vis_<番号>_ng.ppm … お客さん（なかよし／事故）
#define private public
#include "../src/game.h"
#undef private
#include <stdio.h>
#include <vector>
using namespace kingyo;

static pix_t fb[160 * 240];
static void writePPM(const char* fn, const std::vector<std::vector<pix_t>>& frames, int cols) {
  int n = frames.size(); if (!n) return;
  int rows = (n + cols - 1) / cols, W = cols * 162, H = rows * 242;
  std::vector<uint8_t> img(W * H * 3, 40);
  for (int k = 0; k < n; k++) {
    int ox = (k % cols) * 162 + 1, oy = (k / cols) * 242 + 1;
    for (int y = 0; y < 240; y++) for (int x = 0; x < 160; x++) {
      uint32_t p = frames[k][y * 160 + x]; uint8_t* d = &img[((oy + y) * W + ox + x) * 3];
      d[0] = p >> 16 & 255; d[1] = p >> 8 & 255; d[2] = p & 255;
    }
  }
  FILE* f = fopen(fn, "wb"); fprintf(f, "P6\n%d %d\n255\n", W, H); fwrite(img.data(), 1, img.size(), f); fclose(f);
}
static const double DT = 1.0 / 30;
static Game* startGame(uint32_t seed) {
  seedRandom(seed);
  Game* g = new Game();
  g->press(B_FEED); g->press(B_FEED);
  for (int i = 0; i < 30 * 12 && !(g->mode == M_PLAY && !g->busy); i++) g->update(DT);
  g->evAt = g->T + 999; g->visitAt = g->T + 999; g->gestAt = g->T + 999;
  for (int i = 0; i < 30 * 2; i++) g->update(DT);
  return g;
}
static void shoot(Game* g, Canvas& c, double sec, double every, std::vector<std::vector<pix_t>>& fr, std::function<void(double)> hook) {
  double t = 0, next = 0;
  while (t < sec) {
    hook(t);
    g->update(DT); t += DT;
    if (t >= next) { next += every; g->render(c); fr.emplace_back(fb, fb + 160 * 240); }
  }
}
static const Button NEED[9] = {B_CLEAN, B_TOUCH, B_NET, B_NET,   // 2026-12-22: 隕石・手品師も消したので 9 種
  B_CLEAN, B_FEED, B_FEED, B_CLEAN, B_TOUCH};
static const CauseId VDEATH[Game::VK_COUNT] = {C_NONE, C_HAIRCUT, C_KICKED, C_SQUASHED, C_LOACH, C_CATFISH, C_FROG};

int main(int argc, char** argv) {
  const char* out = argc > 1 ? argv[1] : ".";
  Canvas c; c.attach(fb);
  char fn[256];
  for (int k = 0; k < 9; k++) for (int ok = 0; ok < 2; ok++) {
    Game* g = startGame(100 + k);
    g->g->s.gauge = 1; g->startEvent(k);
    std::vector<std::vector<pix_t>> fr; bool pressed = false;
    shoot(g, c, k == 7 ? 18 : 9, k == 7 ? 0.6 : 0.3, fr, [&](double t) {
      if (!pressed && g->evT0 > 0 && g->T - g->evT0 > 0.6) { pressed = true; g->pressNow(ok ? NEED[k] : (Button)((NEED[k] + 1) % 4)); }
    });
    snprintf(fn, sizeof fn, "%s/ev_%02d_%s.ppm", out, k, ok ? "ok" : "ng"); writePPM(fn, fr, 10);
    printf("ev %d %s mode=%d cause=%d\n", k, ok ? "ok" : "ng", (int)g->mode, (int)g->causeId);
    delete g;
  }
  for (int v = 0; v < Game::VK_COUNT; v++) for (int ok = 0; ok < 2; ok++) {
    Game* g = startGame(200 + v);
    g->forceVisitor = v; g->visitAt = g->T;
    std::vector<std::vector<pix_t>> fr; bool pressed = false;
    shoot(g, c, ok ? 18 : v == Game::VK_TURTLE ? 30 : 20, 0.5, fr, [&](double t) {
      // ふれあいボタン：ok はハートが出たときに、ng はハートが出ていないときに押す
      if (!pressed && t > 1.0 && g->visTouchable() && (ok ? g->visReady() : !g->visReady(0.3))) { pressed = true; g->pressNow(B_TOUCH); printf("  vis %d pressed at %.2f\n", v, t); }
    });
    snprintf(fn, sizeof fn, "%s/vis_%d_%s.ppm", out, v, ok ? "ok" : "ng"); writePPM(fn, fr, 10);
    printf("vis %d %s mode=%d cause=%d\n", v, ok ? "ok" : "ng", (int)g->mode, (int)g->causeId);
    delete g;
  }
  return 0;
}
