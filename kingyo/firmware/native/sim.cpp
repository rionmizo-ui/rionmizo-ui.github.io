// sim.cpp — Game をパソコンで動かし、決めた時刻にボタンを押して、画面を PPM で書き出す
// ./sim out_dir "t:btn t:btn ..." "shot_t shot_t ..."
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <vector>
#include <sstream>
#include "../src/game.h"
#include "../src/audio.h"
using namespace kingyo;
static pix_t fb[160 * 240];
int main(int argc, char** argv) {
  const char* out = argc > 1 ? argv[1] : "/tmp";
  std::vector<std::pair<double, int>> presses; std::vector<double> shots;
  if (argc > 2) { std::istringstream is(argv[2]); std::string tk; while (is >> tk) { double t; int b; sscanf(tk.c_str(), "%lf:%d", &t, &b); presses.push_back({t, b}); } }
  if (argc > 3) { std::istringstream is(argv[3]); double t; while (is >> t) shots.push_back(t); }
  double end = argc > 4 ? atof(argv[4]) : 60;
  Game game; Canvas c; c.attach(fb);
  double now = 0; size_t pi = 0, si = 0; int frames = 0;
  static int16_t abuf[1024];
  // SIM_CARD="死因番号,秒[,図鑑に先に入れる番号...]"：その時刻にカードを出す（確認用）
  int cardId = -1; double cardAt = 1e9;
  if (const char* e = getenv("SIM_CARD")) {
    std::stringstream ss(e); std::string tk; std::getline(ss, tk, ','); cardId = atoi(tk.c_str()); std::getline(ss, tk, ','); cardAt = atof(tk.c_str());
    while (std::getline(ss, tk, ',')) game.g->record((CauseId)atoi(tk.c_str()));
  }
  // SIM_DEATH="死因番号,秒"：その時刻に突然死させる（確認用）
  int deathId = -1; double deathAt = 1e9;
  // SIM_END="結末の番号,秒"：その時刻に結末を始める（確認用）
  int endId = -1; double endAt = 1e9;
  if (const char* e = getenv("SIM_END")) sscanf(e, "%d,%lf", &endId, &endAt);
  if (const char* e = getenv("SIM_DEATH")) sscanf(e, "%d,%lf", &deathId, &deathAt);
  while (now < end) {
    if (endId >= 0 && now >= endAt) { game.debugEnding((CauseId)endId); endId = -1; }
    if (deathId >= 0 && now >= deathAt) { game.debugDeath((CauseId)deathId); deathId = -1; }
    if (cardId >= 0 && now >= cardAt) { game.debugCard((CauseId)cardId); cardId = -1; }
    while (pi < presses.size() && presses[pi].first <= now) { game.press((Button)presses[pi].second); pi++; }
    game.frame(1.0 / 30); now += 1.0 / 30; frames++;
    audio.render(abuf, 735, 48000);
    if (si < shots.size() && shots[si] <= now) {
      game.render(c);
      char fn[256]; snprintf(fn, sizeof fn, "%s/f%06.2f.ppm", out, now);
      FILE* f = fopen(fn, "wb"); fprintf(f, "P6\n160 240\n255\n");
      for (int i = 0; i < 160 * 240; i++) { uint32_t p = fb[i]; fputc(p >> 16 & 255, f); fputc(p >> 8 & 255, f); fputc(p & 255, f); }
      fclose(f); si++;
    } else if (frames % 3 == 0) game.render(c);   // 描画でも落ちないか確かめる
  }
  printf("ok T=%.2f mode=%d\n", game.T, (int)game.mode);
}
