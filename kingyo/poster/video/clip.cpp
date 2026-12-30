// clip.cpp — PR 動画の素材を録る。ゲームの中身は変えず、死に方を 1 つ起こして、画面と音を 1 コマずつ書き出す（文字は出ない）
// 使い方： clip 場面 秒数 出力の名前  → 名前.rgb（160×240 の RGB、30fps）と 名前.pcm（22050Hz 16bit モノラル）
// 場面：title（スタート画面と曲）/ swim（泳ぐだけ）/ care（餌→ふれあい→そうじ→網）/ 死因の番号（src/logic.h の CauseId）
#define private public
#include "../../firmware/src/game.h"
#undef private
#include "../../firmware/src/sprites.h"
#include "../../firmware/src/audio.h"
#include <stdio.h>
#include <stdlib.h>
#include <string>
using namespace kingyo;
static pix_t fb[160 * 240]; static int16_t ab[4096];
int main(int argc, char** argv) {
  std::string sc = argv[1]; int N = (int)(atof(argv[2]) * 30); bool title = sc == "title"; int id = isdigit(sc[0]) ? atoi(sc.c_str()) : sc == "net" ? (int)C_POISON : -1;   // net：死んだ金魚を、網ですくう所まで
  Canvas c; c.attach(fb); std::string o = argv[3]; FILE* v = fopen((o + ".rgb").c_str(), "wb"); FILE* p = fopen((o + ".pcm").c_str(), "wb");
  const int S = Audio::SR / 30; Game* g = nullptr; auto step = [&] { g->frame(1.0 / 30); audio.render(ab, S, 32000); };
  audio.init();
  for (int seed = 1; seed < 200; seed++) {   // オレンジの金魚が来るまで、始めからやり直す
    seedRandom(seed); delete g; g = new Game(); if (title) break;
    g->g->fishNo = 3; for (int i = 0; i < 1500 && g->mode != M_PLAY; i++) { if (i % 30 == 29 && g->mode == M_TITLE) g->press(B_FEED); step(); }
    if (g->mode == M_PLAY && g->g->s.color == 0) { for (int i = 0; i < 400 && (g->busy || !g->fish.vis || i < 100); i++) step(); if (g->g->s.phase == ALIVE && g->mode == M_PLAY) break; }
  }
  g->sceneOnly = true; if (!title) audio.bgmOn = false;
  if (id >= 0) { if (CAUSES[id].kind == ENDING) g->debugEnding((CauseId)id); else g->debugDeath((CauseId)id); }
  int cardAt = -1;
  for (int f = 0; f < N; f++) {
    if (sc == "care") { if (f == 15) g->press(B_FEED); if (f == 135) g->press(B_CLEAN); if (f == 225) g->press(B_TOUCH); if (f == 330) g->press(B_NET); }
    if (sc == "net" && cardAt >= 0 && f == cardAt + 15) g->press(B_NET);
    step(); g->render(c);
    for (int i = 0; i < 160 * 240; i++) { uint32_t q = fb[i]; unsigned char t[3] = {(unsigned char)(q >> 16), (unsigned char)(q >> 8), (unsigned char)q}; fwrite(t, 1, 3, v); }
    fwrite(ab, 2, S, p);
    if (cardAt < 0 && g->netReady) cardAt = f;
    if (f % 15 == 0) fprintf(stderr, "%d,%d ", (int)g->fish.x, (int)g->fish.y);
  }
  fprintf(stderr, "\n%s mode=%d netReady=%.1fs\n", argv[1], g->mode, cardAt / 30.0); fflush(v); fflush(p); _exit(0);
}
