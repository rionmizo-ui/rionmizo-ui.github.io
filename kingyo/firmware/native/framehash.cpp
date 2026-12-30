// framehash.cpp — 全部の場面（死に方 40・イベント 9×2・お客さん 7×2・図鑑・メニュー・ふだんの遊び）の全コマの絵を 1 つの数にする（パソコン用）
// 絵を変えないはずの直し（いらない処理を消す・速くする）の前と後で動かし、結果のファイルを diff する。1 ドットでもちがえば数が変わる
// 使い方: ./framehash 組(0〜3) > out.txt   （4 つに分けて同時に動かせる）
#define private public
#include "../src/game.h"
#undef private
#include "../src/sprites.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
using namespace kingyo;
static pix_t fb[160 * 240]; static Canvas c; static const double DT = 1 / 24.0; static uint64_t h; static int frames;
static void frame(Game* g) { g->frame(DT); g->render(c); for (pix_t p : fb) { h ^= p; h *= 1099511628211ull; } frames++; }
static Game* fresh(int seed, double gauge) {
  h = 1469598103934665603ull; frames = 0; Game* g = nullptr;
  for (int r = 0; r < 40; r++) {
    seedRandom(seed + r * 1000); g = new Game(); g->g->fishNo = 10; g->press(B_FEED);
    for (int i = 0; i < 500 && !(g->mode == M_PLAY && !g->busy); i++) g->update(DT);
    if (g->mode == M_PLAY && strcmp(g->fish.eyes, "x")) break;
    delete g->g; delete g;
  }
  g->evAt = g->visitAt = g->gestAt = g->T + 999; g->g->s.gauge = GAUGE_MAX * gauge; return g;
}
int main(int n, char** v) {
  int part = n > 1 ? atoi(v[1]) : 0, job = 0; c.attach(fb); auto mine = [&] { return job++ % 4 == part; };
  static const Button NEED[9] = {B_CLEAN, B_TOUCH, B_NET, B_NET, B_CLEAN, B_FEED, B_FEED, B_CLEAN, B_TOUCH};
  auto out = [&](std::string s, Game* g) { printf("%s\t%d\t%016llx\n", s.c_str(), frames, (unsigned long long)h); fflush(stdout); delete g->g; delete g; };
  for (int k = 0; k < C_COUNT; k++) for (int st = 0; st < 3; st++) if (!causeRetired(k) && k != C_NETTED && mine()) {
    Game* g = fresh(60 + k + st * 77, 0.2 + st * 0.3); if (CAUSES[k].kind == ENDING) g->debugEnding((CauseId)k); else g->debugDeath((CauseId)k);
    int cd = 0; for (int i = 0; i < 900 && cd < 40; i++) { if (g->netReady && i % 30 == 0) g->pressNow(B_NET); if (g->mode == M_CARD) cd++; frame(g); }
    out(std::string("die ") + CAUSES[k].id + " " + std::to_string(st), g); }
  for (int e = 0; e < 9; e++) for (int ok = 0; ok < 2; ok++) for (int st = 0; st < 2; st++) if (mine()) {
    Game* g = fresh(20 + e + st * 50, 0.2 + st * 0.5); g->startEvent(e); bool pr = false;
    for (int i = 0; i < 700 && g->mode != M_CARD && (g->ev || g->mode != M_PLAY); i++) { if (g->evT0 > 0 && g->T - g->evT0 > (pr ? 1.6 : 0.6)) { pr = true; g->pressNow(ok ? NEED[e] : (Button)((NEED[e] + 1) % 4)); } if (g->netReady && i % 30 == 0) g->pressNow(B_NET); frame(g); }
    out("event " + std::to_string(e) + (ok ? " ok " : " ng ") + std::to_string(st), g); }
  for (int k = 0; k < 7; k++) for (int ng = 0; ng < 2; ng++) if (mine()) {
    Game* g = fresh(40 + k, 0.5); g->forceVisitor = k; g->visitAt = g->T; bool pr = false;
    for (int i = 0; i < 800 && g->mode != M_CARD; i++) { if (!pr && (ng ? i > 40 && g->visTouchable() && !g->visReady(0.3) : g->visReady())) { g->pressNow(B_TOUCH); pr = g->vis.touched; } if (g->netReady && i % 30 == 0) g->pressNow(B_NET); frame(g); }
    out("visitor " + std::to_string(k) + (ng ? " ng" : " ok"), g); }
  if (mine()) { Game* g = fresh(5, 0.5); g->g->zukan = (1ULL << C_COUNT) - 1; g->openZukan(M_PLAY); for (int i = 0; i < 90; i++) { if (i % 2) g->pressNow(B_TOUCH); frame(g); } out("zukan", g); }
  for (int L = 0; L < 3; L++) if (mine()) { gLang = L; Game* g = fresh(6, 0.5); g->mode = M_TITLE; g->bootT = -1; for (int p = 0; p < 6; p++) { g->titlePage = p == 5 ? 2 : p; g->helpPage = p == 5; for (int i = 0; i < 12; i++) frame(g); } out("title " + std::to_string(L), g); gLang = 0; }
  for (int s = 0; s < 16; s++) if (mine()) {   // ふだんの遊び：図鑑の埋まり方・おみやげも変える
    Game* g = fresh(300 + s, 0.0); g->evAt = g->T + 10; g->visitAt = g->T + 25; g->gestAt = g->T + 3; g->g->zukan = (1ULL << (s * 3)) - 1; g->g->gifts = s * 9 & 127; uint32_t x = s * 7919 + 13; double next = 1;
    for (int i = 0; i < 24 * 150; i++) { double t = i * DT; if (t > next) { x ^= x << 13; x ^= x >> 17; x ^= x << 5; next = t + (s % 4 == 3 ? 0.2 : 0.7) + (x % 20) / 10.0; if (g->mode == M_DEAD) g->press(B_NET); else if (g->ev && g->evT0 > 0 && !g->evResult) g->press(g->evNeed); else g->press((Button)((x >> 8) % (g->mode == M_PLAY ? 3 : 4))); } frame(g); }
    out("play " + std::to_string(s), g); }
}
