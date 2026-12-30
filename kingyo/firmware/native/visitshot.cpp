// visitshot.cpp — 生き物（お客さん）の普段の動きと、仲よしになる動きを、ゲームの中で本当に起こして撮る（確認ページの動画用。パソコン用）
// 使い方: ./visitshot 出力フォルダ 種類(0〜6) look|friend 間隔(秒)
//   look＝来てから帰るまで、何も押さない　friend＝ハートが出た時に、ふれあいを押す
//   出力：vis<種類>_<look|friend>.raw（160×240×RGB のコマの続き）と .txt（時刻 生き物x 生き物y 金魚x 金魚y。1 行 1 コマ）
#define private public
#include "../src/game.h"
#undef private
#include <stdio.h>
#include <string.h>
using namespace kingyo;
static pix_t fb[160 * 240];
static const double DT = 1.0 / 30;
int main(int argc, char** argv) {
  if (argc < 5) return 1;
  int kind = atoi(argv[2]); bool fr = !strcmp(argv[3], "friend"); double every = atof(argv[4]);
  Canvas c; c.attach(fb); Game* g = nullptr;
  for (int r = 0; r < 40; r++) {   // 生まれてすぐ死んだ金魚に当たったら、別の金魚で撮る
    seedRandom(700 + kind + r * 1000); delete g; g = new Game(); g->press(B_FEED); g->press(B_FEED);
    for (int i = 0; i < 360 && !(g->mode == M_PLAY && !g->busy); i++) g->update(DT);
    if (g->mode == M_PLAY && strcmp(g->fish.eyes, "x")) break;
  }
  g->evAt = g->gestAt = g->visitAt = g->T + 999; g->g->s.gauge = GAUGE_MAX * 0.8; g->fish.color = "orange";
  for (int i = 0; i < 60; i++) g->update(DT);
  g->forceVisitor = kind; g->visitAt = g->T;
  std::string b = std::string(argv[1]) + "/vis" + argv[2] + "_" + argv[3]; FILE *f = fopen((b + ".raw").c_str(), "wb"), *t = fopen((b + ".txt").c_str(), "w");
  double el = 0, next = 0, start = -1, end = 60; bool pressed = false, friendly = false;
  while (el < end && g->mode == M_PLAY) {
    g->evAt = g->T + 999; g->gestAt = g->T + 999;
    if (!friendly) g->g->s.gauge = jmin(g->g->s.gauge, GAUGE_MAX * 0.8);   // 満タンになって結末が始まらないように
    if (fr && !pressed && g->visReady()) { pressed = true; g->pressNow(B_TOUCH); }
    g->update(DT); el += DT;
    if (start < 0) { if (g->hasVis) { start = el; next = el; end = el + 45; } else continue; }
    if (fr && !friendly && g->vis.friendDone) { friendly = true; end = el + 4; }
    if (!fr && !g->hasVis && end > el + 1) end = el + 0.8;
    if (el < next) continue;
    next = el + every - 1e-6; g->render(c);
    uint8_t px[160 * 240 * 3]; for (int i = 0; i < 160 * 240; i++) { px[i * 3] = fb[i] >> 16; px[i * 3 + 1] = fb[i] >> 8; px[i * 3 + 2] = fb[i]; }
    fwrite(px, 1, sizeof px, f); fprintf(t, "%.2f %.0f %.0f %.0f %.0f\n", el - start, (double)g->vis.x, (double)g->vis.y, (double)g->fish.x, (double)g->fish.y);
  }
  fclose(f); fclose(t); printf("vis%d %s mode=%d friend=%d sec=%.1f\n", kind, argv[3], (int)g->mode, (int)friendly, el - start); return 0;
}
