// howto_dump.cpp — ゲームの中の「遊び方」2 ページを、そのまま PPM（160×240）に出す。字は標準出力へ（ページ・そろえ・x・上の y・大きさ・色・文。単位は画面のドット。大きさの決め方は native/web.cpp と同じ）。引数：出力フォルダ。make_howto.py から呼ぶ
#define private public
#include "../firmware/src/game.h"
#undef private
#include "../firmware/src/sprites.h"
#include <stdio.h>
#include <string>
using namespace kingyo;
static pix_t fb[160 * 240];
static int page = 0;
struct Rec : TextEngine {
  real measure(const char*, int, FontFace, bool) override { return 0; }   // 0 なので、中央そろえの x は「まん中」のまま届く
  void draw(Canvas& c, const char* t, real x, real y, int px, FontFace, bool) override {
    int f = 2 * px / 4 * 4; if (f < 12) f = 12;
    printf("%d\t%d\t%g\t%g\t%g\t%06x\t%s\n", page, c.textAlign == TA_CENTER, (double)x, (double)(y + (2 * px - f) * 0.25), f / 2.0, (unsigned)(c.fill.rgb & 0xffffff), t);
  }
};
int main(int, char** argv) {
  Rec rec; Canvas c; c.attach(fb); c.text = &rec; seedRandom(5); Game g; gLang = 2;   // 2＝中文
  for (int i = 0; i < 200; i++) g.update(1.0 / 30);
  g.ctx = &c; g.T = 0.1;   // T：ハートの札がまっすぐ見える時
  for (int p = 0; p < 2; p++) {
    c.resetTransform(); c.setFill(0x5dcdb7); c.fillRect(0, 0, 160, 240); page = g.helpPage = p; g.drawHelp();
    FILE* f = fopen((std::string(argv[1]) + "/p" + char('0' + p) + ".ppm").c_str(), "wb"); fprintf(f, "P6\n160 240\n255\n");
    for (auto v : fb) { fputc(v >> 16 & 255, f); fputc(v >> 8 & 255, f); fputc(v & 255, f); } fclose(f);
  }
}
