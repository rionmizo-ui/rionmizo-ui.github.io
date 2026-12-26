// soundpeak.cpp — 全部の場面（死に方 40・イベント 9×2・お客さん 7×2）の音の大きさを、本体の最大音量で測る（パソコン用）
// 使い方: ./soundpeak    1 行 1 場面：いちばん大きい値（32767 で割れる）・割れた点・効果音の声の最大・その時に鳴っていた効果音
#define private public
#include "../src/audio.h"
#include "../src/game.h"
#undef private
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <algorithm>
#include <string>
using namespace kingyo;
static const double DT = 1 / 48.0; static const int VOL = 160000;
struct R { int peak = 0, clip = 0, voices = 0; std::string who; double at = 0; };
static double au = 0, tm_ = 0;
static void step(Game* g, R& r) {
  g->frame(DT); au += Audio::SR * DT; tm_ += DT; int16_t b[64];
  while (au >= 64) {
    au -= 64; audio.render(b, 64, VOL); int mx = 0; for (int16_t v : b) { mx = std::max(mx, abs((int)v)); r.clip += abs((int)v) >= 32760; }
    int n = 0; for (auto& q : audio.v_) n += q.live && q.bus == BUS_SFX && (int32_t)(audio.clock_ - q.start) > 0; r.voices = std::max(r.voices, n);
    if (mx > r.peak) { r.peak = mx; r.at = tm_; r.who = ""; for (auto& q : audio.v_) if (q.live && q.bus == BUS_SFX && (int32_t)(audio.clock_ - q.start) > 0) { char k[40]; snprintf(k, 40, " %c%.0f*%.2f", "SQTWN"[q.wave], q.f0, q.v0); r.who += k; } }
  }
}
static Game* fresh(int seed) {
  audio.~Audio(); new (&audio) Audio(); audio.init(); tm_ = 0; Game* g = nullptr;
  for (int k = 0; k < 40; k++) { seedRandom(seed + k * 1000); g = new Game(); g->g->fishNo = 10; g->press(B_FEED); for (int i = 0; i < 700 && !(g->mode == M_PLAY && !g->busy); i++) g->update(DT); if (g->mode == M_PLAY && strcmp(g->fish.eyes, "x")) break; delete g->g; delete g; }
  R r; for (int i = 0; i < 96; i++) step(g, r); g->evAt = g->visitAt = g->gestAt = g->T + 999; return g;
}
static int bad = 0;
static void out(const std::string& n, const R& r, Game* g) { printf("%-20s 最大 %5d 割れ %3d 声 %2d  %.1f秒 %s\n", n.c_str(), r.peak, r.clip, r.voices, r.at, r.who.substr(0, 130).c_str()); bad += r.clip > 0; delete g->g; delete g; }
int main() {
  static const Button NEED[9] = {B_CLEAN, B_TOUCH, B_NET, B_NET, B_CLEAN, B_FEED, B_FEED, B_CLEAN, B_TOUCH};
  for (int k = 0; k < C_COUNT; k++) if (!causeRetired(k) && k != C_NETTED) { R r; Game* g = fresh(60 + k); if (CAUSES[k].kind == ENDING) g->debugEnding((CauseId)k); else g->debugDeath((CauseId)k); int cd = 0; for (int i = 0; i < 2200 && cd < 96; i++) { if (g->netReady && i % 48 == 0) g->pressNow(B_NET); cd += g->mode == M_CARD; step(g, r); } out(std::string("die ") + CAUSES[k].id, r, g); }
  for (int e = 0; e < 9; e++) for (int ok = 0; ok < 2; ok++) { R r; Game* g = fresh(20 + e); g->startEvent(e); bool pr = false; for (int i = 0; i < 1500 && g->mode != M_CARD && (g->ev || g->mode != M_PLAY); i++) { if (g->evT0 > 0 && g->T - g->evT0 > (pr ? 1.6 : 0.6)) { pr = true; g->pressNow(ok ? NEED[e] : (Button)((NEED[e] + 1) % 4)); } if (g->netReady && i % 48 == 0) g->pressNow(B_NET); step(g, r); } out("event " + std::to_string(e) + (ok ? " ok" : " ng"), r, g); }
  for (int v = 0; v < 7; v++) for (int ng = 0; ng < 2; ng++) { R r; Game* g = fresh(40 + v); g->forceVisitor = v; g->visitAt = g->T; bool pr = false; for (int i = 0; i < 1900 && g->mode != M_CARD; i++) { if (!pr && (ng ? i > 60 && g->visTouchable() && !g->visReady(0.3) : g->visReady())) { g->pressNow(B_TOUCH); pr = g->vis.touched; } if (g->netReady && i % 48 == 0) g->pressNow(B_NET); step(g, r); } out("visitor " + std::to_string(v) + (ng ? " ng" : " ok"), r, g); }
  printf("割れた場面 %d\n", bad); return bad > 0;
}
