// rescue_test.cpp — 助けた場面・お客さん・芸・ふだんのお世話で、金魚が瞬間移動しないか、画面の外へ出ないか、急に消えないかを測る（パソコン用）
//   手・網・ブラシなどが、画面の途中でふっと消えないかも見る。お客さんは一生に 1 回までか、も数える
// 使い方: ./rescue_test [くり返し] [ふつうに遊ぶ匹数]
#define private public
#include "../src/game.h"
#undef private
#include "../src/audio.h"
#include "../src/jsmath.h"
#include <stdio.h>
#include <stdlib.h>
#include <map>
#include <string>
#include <functional>
using namespace kingyo;
static std::map<std::string, std::pair<int, double>> bad;
static void add(const std::string& k, double v) { auto& b = bad[k]; b.first++; if (v > b.second) b.second = v; }
struct Obj { const char* n; bool on; double x, y, rx, ry; };
struct Watch {
  bool has = false, vis = false; double x = 0, y = 0; Obj o[10]; bool ho = false; double ga = 0, tw = 0;
  void see(Game* g, const std::string& w) {
    if (g->mode != M_PLAY || g->g->s.phase != ALIVE || g->causeId >= 0) { has = ho = false; return; }
    double nx = g->fish.x + g->fish.ox, ny = g->fish.y + g->fish.oy;
    if (has && vis && g->fish.vis) { double d = hypot(nx - x, ny - y); if (d > jmax(14.0, 600 * (g->T - tw)) /* ロケットの芸は速い */) add(w + "：金魚が瞬間移動（ドット）", d); }
    if (has && vis != g->fish.vis && ny > 0) add(w + "：金魚が急に消えた・出た", 1);
    if (has && g->fish.vis && (nx < 8 || nx > 152 || ny > 226)) add(w + "：金魚が画面の外（ドット）", ny > 226 ? ny - 226 : 8);
    Obj q[10] = {{"網", g->hasNet, g->net.x, g->net.y, 16, 14}, {"ブラシ", g->hasBrush, g->brush.x, g->brush.y, 10, 22}, {"指", g->hasFinger, g->finger.x, g->finger.y, 6, 4}, {"UFO", g->hasUfo, g->ufoX, g->ufoY, 18, 8},
      {"板前の手", g->hasChef, g->chefX, g->chefY, 14, 10}, {"おばけ", g->hasGhost, g->ghostX, g->ghostY, 10, 10}, {"猫", g->hasCat, g->catX, g->catY, 16, -5 /* 235 より下は砂の奥 */}, {"釣り針", g->hasHook, g->hookX, g->hookY, 3, 3}, {"カメラ", g->hasCamera, g->camX, g->camY, 16, 14}, {"太陽", g->hasSun, g->sunX, g->sunY, 10, 12}};
    if (ho) for (int i = 0; i < 10; i++) if (o[i].on && !q[i].on && !(i == 5 && ga < 0.15) && o[i].x + o[i].rx > 0 && o[i].x - o[i].rx < 160 && o[i].y + o[i].ry > 0 && o[i].y - o[i].ry < 240) { char b[60]; snprintf(b, 60, "（%.0f,%.0f）", o[i].x, o[i].y); add(w + "：" + o[i].n + "が画面の途中で消えた", 1); if (getenv("V")) printf("%s %s%s\n", w.c_str(), o[i].n, b); }
    for (int i = 0; i < 10; i++) o[i] = q[i];
    ga = g->ghostA; tw = g->T; ho = has = true; x = nx; y = ny; vis = g->fish.vis;
  }
};
static Game* start(uint32_t seed) {
  seedRandom(seed); Game* g = new Game(); g->g->fishNo = 10; g->press(B_FEED);
  for (int i = 0; i < 900 && !(g->mode == M_PLAY && !g->busy); i++) g->update(1 / 48.0);
  g->evAt = g->visitAt = g->gestAt = g->T + 999; return g;
}
int main(int n, char** a) {
  int rep = n > 1 ? atoi(a[1]) : 20, lives = n > 2 ? atoi(a[2]) : 0;
  static const Button NEED[9] = {B_CLEAN, B_TOUCH, B_NET, B_NET, B_CLEAN, B_FEED, B_FEED, B_CLEAN, B_TOUCH};
  static const char* EN[9] = {"猫", "停電", "なぞの粒", "UFO", "板前", "おばけ", "釣り針", "猛暑", "カメラ"}; static const char* VN[7] = {"巻貝", "カニ", "エビ", "カメ", "ドジョウ", "ナマズ", "カエル"};
  static const double DTS[3] = {1 / 48.0, 1 / 30.0, 1 / 20.0};
  if (rep) for (int k = 0; k < 9; k++) for (int r = 0; r < rep; r++) {
    Game* g = start(100 + k * 50 + r); g->g->s.gauge = r % 5; for (int i = 0; i < (r * 37) % 300; i++) g->update(1 / 48.0);
    if (g->busy || g->gest.live) { g->gestAt = g->T + 999; }
    g->fish.x = 24 + (r * 29) % 113; g->fish.y = 34 + (r * 47) % 176;
    g->startEvent(k); Watch w; bool p = false; double dt = DTS[r % 3], late = 0.2 + (r % 6) * 0.6;
    for (double t = 0; t < 20; t += dt) { if (!p && g->evT0 > 0 && g->T - g->evT0 > late) { p = true; g->pressNow(NEED[k]); } g->evAt = g->T + 99; g->update(dt); w.see(g, EN[k]); if (p && !g->busy && t > 12) break; }
    delete g;
  }
  if (rep) for (int k = 0; k < 7; k++) for (int r = 0; r < rep; r++) {
    Game* g = start(900 + k * 50 + r); g->forceVisitor = k; g->visitAt = g->T; Watch w; bool p = false; double dt = DTS[r % 3];
    for (double t = 0; t < 30; t += dt) { if (!p && t > 1 && g->visReady()) { p = true; g->pressNow(B_TOUCH); } g->evAt = g->T + 99; g->update(dt); w.see(g, std::string("お客さん ") + VN[k]); }
    delete g;
  }
  if (rep) for (int k = 0; k < REACTION_COUNT; k++) for (int r = 0; r < rep; r++) {   // 芸：元気に泳いでいる最中に始める
    Game* g = start(2000 + k * 50 + r); g->fish.x = 24 + (r * 29) % 113; g->fish.y = 34 + (r * 47) % 176; g->fish.free = true; g->fish.tx = 160 - g->fish.x; g->fish.ty = 240 - g->fish.y; g->fish.speed = 90; for (int i = 0; i < 12; i++) g->update(1 / 48.0);
    g->busy = true; g->startTask(g->trick((Reaction)k)); Watch w; double dt = DTS[r % 3]; char nm[40]; snprintf(nm, 40, "芸 %d", k);
    for (double t = 0; t < 14; t += dt) { g->evAt = g->visitAt = g->T + 99; g->update(dt); w.see(g, nm); }
    delete g;
  }
  if (lives) {   // ふつうに遊ぶ：なんでも
    seedRandom(lives * 7 + 1); Game* g = new Game(); g->g->fishNo = 10; Watch w; double t = 0, next = 0; int fish = -1, cnt = 0, hist[6] = {}, seen = 0, vs = 0, evs = 0; bool ev = false; uint32_t q = lives * 2654435761u + 9;
    auto rr = [&] { q ^= q << 13; q ^= q >> 17; q ^= q << 5; return q; };
    while (seen <= lives && t < 200000) {
      if (g->mode == M_MENU) g->pressNow(B_NET);
      if (t > next) { next = t + 0.4 + rr() % 200 / 100.0;
        if (g->mode != M_PLAY) g->pressNow(rr() % 2 ? B_NET : B_FEED); else if (g->ev && g->evT0 > 0) g->pressNow(rr() % 10 ? g->evNeed : B_FEED); else if (g->hasVis) { if (g->visReady()) g->pressNow(B_TOUCH); }
        else { int s = g->g->s.satiety, d = (int)g->g->s.dirt; g->pressNow(d >= 2 ? B_CLEAN : s < 2 ? B_FEED : B_TOUCH); } }
      g->update(1 / 48.0); t += 1 / 48.0;
      if (g->ev && !ev) evs++; ev = g->ev;
      if (g->g->fishNo != fish) { if (fish >= 0) hist[cnt < 5 ? cnt : 5]++; fish = g->g->fishNo; cnt = 0; seen++; vs = g->visSeq; } cnt = g->visSeq - vs;
      w.see(g, std::string("ふだん ") + (g->ev ? EN[g->evKind] : g->hasVis ? "お客さん" : g->gest.live ? "しぐさ" : g->busy ? "お世話・芸" : "泳ぎ"));
    }
    printf("%d 匹・1 匹 平均 %.0f 秒・イベント %.2f 回/匹。お客さんの回数 0 回 %d・1 回 %d・2 回 %d・3 回以上 %d\n", seen - 1, t / jmax(1.0, (double)seen - 1), evs / (double)(seen - 1), hist[0], hist[1], hist[2], hist[3] + hist[4] + hist[5]);
  }
  for (auto& b : bad) printf("%5d 回  最大 %6.0f  %s\n", b.second.first, b.second.second, b.first.c_str());
  printf(bad.empty() ? "異常 0\n" : "異常 %d 種\n", (int)bad.size()); return bad.empty() ? 0 : 1;
}
