// cardface.cpp — ゲームの死因カードの画面（文字つき）を、40 枚ぶん出す（確認ページ用。パソコン用）
// 使い方: ./cardface 出力フォルダ   → faces.rgb（160×240×RGB を 1 枚ずつ）と faces.txt（番号・id／文字の場所・大きさ・色・中身）
//   文字は本体と同じく画面の 2 倍の細かさでのせる（tools/make_review_page.py がフォントで描く）
#define private public
#include "../src/game.h"
#undef private
#include "../src/sprites.h"
#include <stdio.h>
#include <math.h>
#include <string>
using namespace kingyo;
static pix_t fb[160 * 240]; static FILE *o, *tx; static int N = 0;
struct TE : TextEngine {
  static int size(int px) { int f = 2 * px / 4 * 4; return f < 12 ? 12 : f > 32 ? 32 : f; }
  real measure(const char* s, int px, FontFace, bool) override { real w = 0; for (const char* p = s; *p; p++) if ((*p & 0xC0) != 0x80) w += (*p & 0x80) ? size(px) : size(px) * 0.5; return w / 2; }
  void draw(Canvas& c, const char* s, real x, real y, int px, FontFace, bool) override { fprintf(tx, "T\t%d\t%f\t%f\t%d\t%06x\t%s\n", N, (double)(c.m[0] * x + c.m[4]), (double)(c.m[3] * y + c.m[5]), size(px), (unsigned)c.fill.rgb, s); }
};
int main(int argc, char** argv) {
  std::string d = argc > 1 ? argv[1] : "."; o = fopen((d + "/faces.rgb").c_str(), "wb"); tx = fopen((d + "/faces.txt").c_str(), "w");
  static TE te; static Canvas c; c.attach(fb); c.text = &te; gLang = 0; seedRandom(1); Game* g = new Game();
  for (int i = 0; i < 30; i++) g->update(1 / 30.0);
  for (int id = 0; id < C_COUNT; id++) if (!causeRetired(id)) {
    g->mode = M_CARD; g->causeId = (CauseId)id; g->cardNew = false; g->g->fishNo = 1; g->fish.color = "orange"; g->T = 100; g->cardT = 95;
    fprintf(tx, "I\t%d\t%s\n", N, CAUSES[id].id); g->render(c);
    for (int i = 0; i < 160 * 240; i++) { uint8_t p[3] = {(uint8_t)(fb[i] >> 16), (uint8_t)(fb[i] >> 8), (uint8_t)fb[i]}; fwrite(p, 1, 3, o); }
    N++;
  }
  fclose(o); fclose(tx); printf("%d\n", N); return 0;
}
