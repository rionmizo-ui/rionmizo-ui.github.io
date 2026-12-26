// menu_test.cpp — 途中のメニュー（掃除＋網）と同時押しのテスト（パソコン用）
//   ・どの順でも開く／時間が止まる／初期化はできない／もとの場面にもどる／連打（バグった）に数えない
//   ・同じたねで 2 回遊び、片方だけ途中で何度もメニューを開け閉めして、同じ一生になるか
#define private public
#include "../src/game.h"
#undef private
#include "../src/audio.h"
#include "../src/sprites.h"
#include <algorithm>
#include <stdio.h>
#include <string.h>
#include <string>
#include <vector>
using namespace kingyo;
static int ng = 0, okN = 0, saves = 0;
static void ck(bool b, const char* m) { if (b) okN++; else { ng++; printf("NG %s\n", m); } }
static void step(Game* g, int n) { for (int i = 0; i < n; i++) g->frame(1 / 30.0); }
static Game* start(uint32_t seed) { seedRandom(seed); Game* g = new Game(); g->g->fishNo = 10; g->press(B_FEED); for (int i = 0; i < 900 && (g->mode != M_PLAY || g->busy); i++) g->frame(1 / 30.0); return g; }
static std::string play(uint32_t seed, bool menus, int* opened) {
  Game* g = start(seed); uint32_t r = seed * 2654435761u + 1; std::string log; char b[160];
  auto rr = [&] { r ^= r << 13; r ^= r >> 17; r ^= r << 5; return r; };
  for (int i = 0; i < 30 * 150; i++) {
    uint32_t v = rr(); if (v % 45 == 0) g->press((Button)(v / 45 % 4));
    uint32_t w = rr();
    if (menus && w % 97 == 0 && (g->mode == M_PLAY || g->mode == M_DEAD) && g->pendingBtn < 0) {
      Mode m = g->mode; real T = g->T; int bug = g->g->s.bugPoints; bool f = w / 97 % 2;
      g->press(f ? B_CLEAN : B_NET); g->press(f ? B_NET : B_CLEAN);
      if (g->mode != M_MENU) { ck(false, "開かない"); continue; }
      ++*opened; for (int k = 0; k < 12; k++) { step(g, 3); g->press(B_FEED); }   // 言語
      g->press(B_CLEAN); step(g, 5); g->press(B_CLEAN); g->press(B_CLEAN); g->press(B_NET);
      if (g->mode != m || g->T != T || g->titlePage || g->g->s.bugPoints != bug) ck(false, "もどらない・時間が進んだ・連打に数えた");
    }
    g->frame(1 / 30.0);
    if (i % 30 == 0) { snprintf(b, sizeof b, "%d %.4f %.4f %d %d %.3f %d|", (int)g->mode, (double)g->fish.x, (double)g->fish.y, (int)g->causeId, g->g->fishNo, (double)g->g->s.satiety, g->g->s.bugPoints); log += b; }
  }
  delete g; return log;
}
int main() {
  for (int order = 0; order < 2; order++) for (int gap = 0; gap < 4; gap++) {   // 0〜100ms ずれても開く
    Game* g = start(5 + order); g->onSave = [](const Logic&) { saves++; }; g->g->zukan = 0xff; real x = g->fish.x;
    g->press(order ? B_NET : B_CLEAN); step(g, gap); real T = g->T; x = g->fish.x; g->press(order ? B_CLEAN : B_NET);
    ck(g->mode == M_MENU && g->titlePage == 1, "同時押しで開く"); step(g, 300); ck(g->T == T && g->fish.x == x && g->mode == M_MENU, "止まっている");
    g->press(B_CLEAN); g->press(B_FEED); g->press(B_FEED); ck(g->g->zukan == 0xff && g->g->fishNo >= 10 && g->mode == M_MENU, "初期化されない");
    int l = gLang, s = saves; g->press(B_FEED); ck(gLang == (l + 1) % LANG_N && saves == s + 1, "言語が変わって保存される"); gLang = 0;
    g->press(B_NET); ck(g->mode == M_PLAY && !g->titlePage, "もどる"); step(g, 20); ck(g->T > T && !g->busy, "続きから動く・網や掃除が出ない"); delete g;
  }
  { Game* g = start(9); g->press(B_FEED); step(g, 1); g->press(B_NET); ck(g->mode == M_ZUKAN, "餌＋網は図鑑のまま"); int b = g->g->s.bugPoints; for (int i = 0; i < 40; i++) g->press(B_TOUCH); ck(g->g->s.bugPoints == b, "図鑑めくりは連打に数えない"); g->press(B_NET); ck(g->mode == M_PLAY, "図鑑からもどる"); delete g; }
  { Game* g = start(10); g->press(B_FEED); g->press(B_CLEAN); ck(g->busy || g->feeding, "餌→掃除：餌が消えない"); step(g, 6); ck(g->queued == B_CLEAN || g->busy, "掃除は順番待ち"); delete g; }
  { Game* g = start(11); g->press(B_CLEAN); step(g, 6); ck(g->busy && g->mode == M_PLAY, "掃除だけ：掃除する"); delete g; }
  { Game* g = start(12); g->press(B_CLEAN, true); ck(g->busy, "本体で待ったあとは、もう待たない"); delete g; }
  // タイトルにもどる：生きている時・すくう前・死に際・お客さんやイベントの途中
  for (int k = 0; k < 40; k++) {
    Game* g = start(100 + k); g->onSave = [](const Logic&) { saves++; }; step(g, k * 23); if (g->mode != M_PLAY || g->busy) { delete g; continue; }
    int no = g->g->fishNo; bool dead = k % 4 == 1, dying = k % 4 == 2; if (k % 4 == 3) { g->forceVisitor = k % 7; g->visitAt = g->T; step(g, 90); }
    if (dead || dying) { g->g->zukan = 0; g->debugDeath(C_POISON); step(g, 20); if (dead) for (int i = 0; i < 900 && !g->netReady; i++) step(g, 1); }
    if (g->mode != M_PLAY && g->mode != M_DEAD) { delete g; continue; }
    g->press(B_CLEAN); g->press(B_NET); ck(g->mode == M_MENU, "タイトル前：メニュー"); g->press(B_TOUCH);
    if (dying) { ck(g->mode == M_MENU, "死に際はもどれない"); g->press(B_NET); ck(g->mode == M_DEAD, "死に際に続く"); delete g; continue; }
    ck(g->mode == M_TITLE && g->titlePage == 0, "タイトルにもどる"); if (dead) ck(g->g->inZukan(C_POISON), "死因は図鑑に入る");
    step(g, 200); ck(g->mode == M_TITLE && !g->hasVis && !g->ev && !g->busy && audio.song() && !strcmp(audio.song(), "title"), "タイトルのまま・曲");
    g->g->fishNo = no < 10 ? 10 : no; no = g->g->fishNo; g->press(B_FEED); for (int i = 0; i < 900 && (g->mode != M_PLAY || g->busy); i++) { step(g, 1); if (g->mode == M_DEAD || g->mode == M_CARD) break; }
    ck(g->g->fishNo == no + 1 && g->mode != M_TITLE && g->mode != M_BOOT, "新しい金魚で始まる"); ck(g->mode != M_PLAY || (g->g->s.feeds == 0 && g->g->s.gauge < 3), "はじめから"); delete g;
  }
  int op = 0, same = 0; const int N = 60;
  for (int i = 1; i <= N; i++) { gLang = 0; std::string a = play(i, false, &op), b = play(i, true, &op); if (a == b) same++; else { size_t k = 0; while (a[k] == b[k]) k++; printf("ちがう seed=%d %d 秒め\n", i, (int)std::count(a.begin(), a.begin() + k, '|')); } }
  ck(same == N, "メニューを開いても同じ一生"); printf("メニューを %d 回開け閉め、%d / %d 組が同じ一生\n%s（OK %d・NG %d）\n", op, same, N, ng ? "NG" : "ALL OK", okN, ng); return ng ? 1 : 0;
}
