// deathshot.cpp — 死に方・結末を 1 つずつ起こして、死に際のコマを並べた絵（PPM）に書き出す（パソコン用の確認）
// 使い方: ./deathshot outdir [死因の id ...]   （id を書かなければ全部）
//   outdir/death_<番号>_<id>.ppm … 0.2 秒ごとのコマを 10 列に並べたもの（番号は図鑑の No.-1）
// ビルド（kingyo/firmware で）:
//   g++ -std=c++20 -O1 -DCANVAS_RGB888 -Isrc native/deathshot.cpp $(ls src/*.cpp | grep -v main.cpp) -o /tmp/deathshot
#define private public
#include "../src/game.h"
#undef private
#include <stdio.h>
#include <string.h>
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
static Game* startGame(uint32_t seed) {   // evshot.cpp と同じ：1 匹目を出して、イベント・お客さん・しぐさを止める
  seedRandom(seed);
  Game* g = new Game();
  g->press(B_FEED); g->press(B_FEED);
  for (int i = 0; i < 30 * 12 && !(g->mode == M_PLAY && !g->busy); i++) g->update(DT);
  g->evAt = g->T + 999; g->visitAt = g->T + 999; g->gestAt = g->T + 999;
  for (int i = 0; i < 30 * 2; i++) g->update(DT);
  return g;
}

int main(int argc, char** argv) {
  const char* out = argc > 1 ? argv[1] : ".";
  Canvas c; c.attach(fb);
  char fn[256];
  for (int id = 0; id < C_COUNT; id++) {
    if (causeRetired(id)) continue;
    if (argc > 2) { bool want = false; for (int a = 2; a < argc; a++) if (!strcmp(argv[a], CAUSES[id].id)) want = true; if (!want) continue; }
    Game* g = startGame(300 + id);
    if (id == C_NETTED) {   // 網ですくう：すくえるまで網を入れつづけ、最後の 50 コマを残す
      std::vector<std::vector<pix_t>> fr; double t = 0, next = 0, pressAt = 0;
      while (t < 240 && g->mode != M_CARD) {
        if (t >= pressAt && g->mode == M_PLAY && !g->busy) { g->pressNow(B_NET); pressAt = t + 2.5; }
        g->update(DT); t += DT;
        if (t >= next) { next += 0.2; g->render(c); fr.emplace_back(fb, fb + 160 * 240); if (fr.size() > 50) fr.erase(fr.begin()); }
      }
      snprintf(fn, sizeof fn, "%s/death_%02d_%s.ppm", out, id, CAUSES[id].id); writePPM(fn, fr, 10);
      printf("%2d %-12s frames=%zu mode=%d t=%.0f\n", id, CAUSES[id].id, fr.size(), (int)g->mode, t);
      delete g; continue;
    }
    if (CAUSES[id].kind == ENDING) g->debugEnding((CauseId)id); else g->debugDeath((CauseId)id);
    std::vector<std::vector<pix_t>> fr;
    double t = 0, next = 0;
    while (t < 14 && !(t > 1 && g->mode == M_CARD)) {
      g->update(DT); t += DT;
      if (t >= next) { next += 0.2; g->render(c); fr.emplace_back(fb, fb + 160 * 240); }
      if (g->netReady && t > 1) g->pressNow(B_NET);   // 結末は網で引きあげるとカードへ
    }
    snprintf(fn, sizeof fn, "%s/death_%02d_%s.ppm", out, id, CAUSES[id].id); writePPM(fn, fr, 10);
    printf("%2d %-12s frames=%zu mode=%d\n", id, CAUSES[id].id, fr.size(), (int)g->mode);
    delete g;
  }
  return 0;
}
