// playcheck.cpp — ふつうに遊ぶ人をまねて長く遊ばせ、「ちゃんと全部出るか」を数える（パソコン用）
// 使い方: ./playcheck たね 時間（ゲームの中の時間） [お客さんの相手に失敗する % ＝ 0]
//   お客さん 7・イベント 9 の回数、仲よし、もらった飾り、図鑑の数と飾りの段が増えた時刻、鳴った音の種類・曲を出す
#define private public
#include "../src/game.h"
#include "../src/audio.h"
#undef private
#include <stdio.h>
#include <stdlib.h>
#include <map>
#include <string>
using namespace kingyo;
static std::map<std::string, long> snd;
extern "C" { void __real__ZN6kingyo5Audio4playEPKc(Audio*, const char*); void __wrap__ZN6kingyo5Audio4playEPKc(Audio* a, const char* n) { snd[n]++; __real__ZN6kingyo5Audio4playEPKc(a, n); } }
int main(int argc, char** argv) {
  int seed = atoi(argv[1]); double hours = atof(argv[2]); int miss = argc > 3 ? atoi(argv[3]) : 0; seedRandom(seed); srand(seed);
  Game* g = new Game(); static int16_t b[256]; long vis[7] = {0}, ev[9] = {0}, over = 0, fr = 0; int cards = 0; std::map<std::string, long> song; std::map<int, int> died; bool hv = false, he = false, fd = false; int lv = 0, gifts = 0; Mode was = g->mode; double next = 0, react = 0.3 + (rand() % 100) / 100.0;
  const double DT = 1 / 30.0; long N = (long)(hours * 108000);
  for (long i = 0; i < N; i++) {
    double t = i * DT;
    if (t > next) {
      next = t + react + (rand() % 100) / 60.0;
      if (g->ev && !g->evResult && g->evT0 > 0) g->press((Button)(rand() % 4 ? g->evNeed : rand() % 4));
      else if (g->hasVis && g->mode == M_PLAY) { if (g->visReady()) { if (rand() % 100 >= miss) g->press(B_TOUCH); else if (rand() % 2) g->press((Button)(rand() % 3)); else next = t + 30; } else if (rand() % 100 < miss) g->press((Button)(rand() % 3)); }
      else if (g->mode == M_PLAY) { Fish& s = g->g->s; g->press(rand() % 5 == 0 ? (Button)(rand() % 4) : s.satiety < 6 ? B_FEED : s.dirt >= 2 ? B_CLEAN : (Button)(rand() % 3)); next += 1.5; }
      else g->press(g->mode == M_DEAD ? B_NET : B_FEED);
    }
    g->frame(DT); if (g->hasVis && (g->ev || g->napping)) over++; if (i % 8 == 0) audio.render(b, 256, 100);
    if (g->hasVis && !hv) { vis[g->vis.kind]++; fd = false; } hv = g->hasVis; if (hv && g->vis.friendDone && !fd) { fr++; fd = true; }
    if (g->ev && !he) ev[g->evKind]++; he = g->ev;
    if (g->mode == M_CARD && was != M_CARD) { cards++; if (g->causeId >= 0) died[g->causeId]++; } was = g->mode;
    if (i % 300 == 0 && audio.song()) song[audio.song()]++;
    int l = g->g->zukanCount() / 4; if (l != lv) { printf("  飾り %d 段目 %.1f 時間（図鑑 %d・%d 匹目）\n", l, t / 3600, g->g->zukanCount(), cards); lv = l; }
    if (g->g->gifts != gifts) { printf("  おみやげ %02x %.1f 時間\n", g->g->gifts, t / 3600); gifts = g->g->gifts; }
  }
  printf("seed %d  %.0f 時間  %d 匹  図鑑 %d  仲よし %ld　お客さんとイベント・うたた寝の重なり %ld コマ\n 客", seed, hours, cards, g->g->zukanCount(), fr, over); for (long v : vis) printf(" %ld", v); printf("  イベント"); for (long v : ev) printf(" %ld", v);
  printf("\n 曲"); for (auto& q : song) printf(" %s:%ld", q.first.c_str(), q.second); printf("\n 音 %zu 種:", snd.size()); for (auto& q : snd) printf(" %s:%ld", q.first.c_str(), q.second);
  printf("\n お客さんの死因:"); for (int c : {C_HAIRCUT, C_SQUASHED, C_KICKED, C_LOACH, C_CATFISH, C_FROG}) printf(" %d", died[c]);
  printf("\n まだの死因:"); for (int i = 0; i < C_COUNT; i++) if (!causeRetired(i) && !g->g->inZukan((CauseId)i)) printf(" %s", CAUSES[i].id); printf("\n");
}
