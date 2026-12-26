// loadcheck.cpp — 全部の場面（死に方 40・お客さん 7・イベント 9・画面）の「1 コマの重さ」と、音の重なり・メモリを測る（パソコン用）
// 使い方: ./loadcheck [full]   full＝飾りを全部そろえた水槽（10 段＋おみやげ 7）
//   1 行 1 場面：名前 平均us 最大us（どちらも 描画＋動きの計算） 同時に鳴る声の最大 音割れしたサンプル数 音の計算の最大us（256 サンプルあたり。音量は本体の最大 26000） メモリの増え
#define private public
#include "../src/game.h"
#include "../src/audio.h"
#undef private
#include <chrono>
#include <malloc.h>
#include <stdio.h>
#include <string.h>
#include <algorithm>
using namespace kingyo;
static pix_t fb[160 * 240]; static Canvas c;
static const double DT = 1.0 / 30;
static double us() { return std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
struct Stat { double sum = 0, mx = 0, amx = 0; int n = 0, voices = 0, clip = 0; };
static void frame(Game* g, Stat& st) {
  double t0 = us(); g->frame(DT); double tu = us() - t0, tr = 1e9;
  for (int k = 0; k < 3; k++) { double a = us(); g->render(c); tr = std::min(tr, us() - a); }   // ほかのプログラムのじゃまを除くため、3 回のいちばん速いもの
  double t = std::min(tu, (double)3000.0) + tr; st.sum += t; st.mx = std::max(st.mx, tr); st.n++;
  static int16_t buf[256]; double am = 1e9; for (int left = 735; left > 0; left -= 256) { double a = us(); audio.render(buf, std::min(left, 256), 26000); am = std::min(am, us() - a); for (int i = 0; i < std::min(left, 256); i++) if (abs(buf[i]) >= 32700) st.clip++; }
  st.amx = std::max(st.amx, am); int v = 0; for (auto& q : audio.v_) v += q.live; st.voices = std::max(st.voices, v);
}
static Game* fresh(int seed, bool full) {
  Game* g = nullptr;
  for (int r = 0; r < 40; r++) {
    seedRandom(seed + r * 1000); g = new Game(); if (full) { g->g->zukan = (1ULL << C_COUNT) - 1; g->g->gifts = 0x7f; } g->g->fishNo = 10; g->press(B_FEED); g->press(B_FEED);
    for (int i = 0; i < 500 && !(g->mode == M_PLAY && !g->busy); i++) g->update(DT);
    if (g->mode == M_PLAY && strcmp(g->fish.eyes, "x")) break;
    delete g->g; delete g;
  }
  { static int16_t b[512]; for (int i = 0; i < 200; i++) audio.render(b, 512, 0); }   // 準備の間（音を鳴らさずに進めた分）にたまった音を流しておく。まとめて鳴って割れたように見えるため
  g->evAt = g->visitAt = g->gestAt = g->T + 999; g->g->s.gauge = GAUGE_MAX * 0.8; return g;
}
static void out(const char* kind, const char* nm, const Stat& s, size_t m0) {
  printf("%-6s %-14s avg %5.0f max %5.0f voices %2d clip %4d audio %3.0f mem %+ld\n", kind, nm, s.sum / s.n, s.mx, s.voices, s.clip, s.amx, (long)(mallinfo2().uordblks - m0) / 1024);
}
int main(int argc, char** argv) {
  bool full = argc > 1 && !strcmp(argv[1], "full"); c.attach(fb);
  static const char* EV[9] = {"cat", "blackout", "mystery", "ufo", "chef", "ghost", "hook", "heat", "camera"};
  static const char* VI[7] = {"snail", "crab", "shrimp", "turtle", "loach", "catfish", "frog"};
  static const Button NEED[9] = {B_CLEAN, B_TOUCH, B_NET, B_NET, B_CLEAN, B_FEED, B_FEED, B_CLEAN, B_TOUCH};
  for (int warm = 0; warm < 2; warm++) { size_t m = mallinfo2().uordblks; Stat s; Game* g = fresh(1, full); for (int i = 0; i < 600; i++) frame(g, s); if (warm) out("play", "swim", s, m); delete g->g; delete g; }
  for (int p = 0; p < 5; p++) { size_t m = mallinfo2().uordblks; Stat s; Game* g = new Game(); g->titlePage = p; g->helpPage = 1; for (int i = 0; i < 60; i++) frame(g, s); char b[16]; snprintf(b, 16, "title%d", p); out("screen", b, s, m); delete g->g; delete g; }
  { size_t m = mallinfo2().uordblks; Stat s; Game* g = fresh(2, true); g->openZukan(M_PLAY); for (int i = 0; i < 90; i++) { if (i % 2) g->pressNow(B_TOUCH); frame(g, s); } out("screen", "zukan", s, m); delete g->g; delete g; }
  for (int e = 0; e < 9; e++) for (int ok = 0; ok < 2; ok++) {
    size_t m = mallinfo2().uordblks; Stat s; Game* g = fresh(20 + e, full); g->g->s.gauge = 1; g->startEvent(e); bool pr = false;
    for (int i = 0; i < 900 && g->mode != M_CARD && (g->ev || g->mode != M_PLAY); i++) { if (!pr && g->evT0 > 0 && g->T - g->evT0 > 0.6) { pr = true; if (ok || e) g->pressNow(ok ? NEED[e] : (Button)((NEED[e] + 1) % 4)); } if (g->netReady && i % 30 == 0) g->pressNow(B_NET); frame(g, s); }
    out(ok ? "ev_ok" : "ev_ng", EV[e], s, m); delete g->g; delete g; }
  for (int v = 0; v < 7; v++) for (int ng = 0; ng < 2; ng++) {
    size_t m = mallinfo2().uordblks; Stat s; Game* g = fresh(40 + v, full); g->forceVisitor = v; g->visitAt = g->T; bool pr = false;
    for (int i = 0; i < 1300 && g->mode != M_CARD; i++) { if (!pr && (ng ? i > 40 && g->visTouchable() && !g->visReady(0.3) : g->visReady())) { g->pressNow(B_TOUCH); pr = g->vis.touched; } if (g->netReady && i % 30 == 0) g->pressNow(B_NET); g->g->s.gauge = std::min((double)g->g->s.gauge, (double)(GAUGE_MAX * 0.8)); frame(g, s); if (g->hasVis) g->visitAt = g->T + 999; else if (g->mode == M_PLAY && !g->busy && i > 60) break; }
    out(ng ? "vis_ng" : "vis_ok", VI[v], s, m); delete g->g; delete g; }
  for (int k = 0; k < C_COUNT; k++) if (!causeRetired(k)) {
    size_t m = mallinfo2().uordblks; Stat s; Game* g = fresh(60 + k, full);
    if (k == C_NETTED) { delete g->g; delete g; continue; }
    if (CAUSES[k].kind == ENDING) g->debugEnding((CauseId)k); else g->debugDeath((CauseId)k);
    int cd = 0; for (int i = 0; i < 1200 && cd < 30; i++) { if (g->netReady && i % 30 == 0) g->pressNow(B_NET); if (g->mode == M_CARD) cd++; frame(g, s); }
    out(cd ? "die" : "die?", CAUSES[k].id, s, m); delete g->g; delete g; }
}
