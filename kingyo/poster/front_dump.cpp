// front_dump.cpp — 正面のポスターの絵：ゲームのタイトル画面から「開始」と「選單」の枠をなくしたもの（160×240 の RGB を標準出力へ）
// 使い方：make_front.py から呼ぶ。題名・水槽・金魚は本体のコードをそのまま使う
#define private public
#include "../firmware/src/game.h"
#undef private
#include "../firmware/src/sprites.h"
#include "../firmware/src/title_data.h"
#include <stdio.h>
#include <math.h>
using namespace kingyo;
static pix_t fb[160 * 240];
int main() {
  Canvas c; c.attach(fb); seedRandom(7);
  Game* g = new Game(); g->ctx = &c;
  const real T = 1.0;
  drawTank(c, T, 0);
  for (auto& r : TITLE_RUN) { c.setFill(TITLE_PAL[r[3]]); c.fillRect((160 - TITLE_W) / 2 + r[0], 34 + r[1], r[2], 1); }
  Opts o; o.set(F_dir, 1).set(F_t, T).set(F_mouth, 0).set(F_eyes, "normal");
  drawFish(c, 80, 178, o);
  for (int i = 0; i < 160 * 240; i++) { uint32_t p = fb[i]; putchar(p >> 16 & 255); putchar(p >> 8 & 255); putchar(p & 255); }
}
