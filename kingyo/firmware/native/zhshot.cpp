// zhshot.cpp — 繁体字版の全画面を、本体と同じ字体・同じ描き方で 320×480 に出す。無い字と、画面からのはみ出しも数える（パソコン用）
// 使い方: ./zhshot 出力ファイル.rgb   （順番：タイトル・メニュー・説明 2 枚・消す確認・消した・カード 40 枚・図鑑 40 枚）
#define private public
#include "../src/game.h"
#undef private
#include "../src/sprites.h"
#include "../src/zhfont.h"
#include <stdio.h>
#include <math.h>
#include <vector>
using namespace kingyo;
static pix_t fb[160 * 240]; static uint8_t out[320 * 480 * 3]; static int miss = 0, over = 0, scaled = 0, shots = 0;
struct It { std::string s; int x, y, f; uint32_t c; }; static std::vector<It> its;
struct TE : TextEngine {
  static int size(real v) { int f = (int)(v / 4) * 4; return f < 12 ? 12 : f > 32 ? 32 : f; }
  real measure(const char* s, int px, FontFace, bool) override { return zhWidth(s, size(2 * px)) * 0.5; }
  void draw(Canvas& c, const char* s, real x, real y, int px, FontFace, bool) override {
    real sc = fabs(c.m[0]) > 0.01 ? fabs(c.m[0]) : 1; int f = size(2 * px * sc), w = zhWidth(s, f), h = zhHeight(f);
    int X = (int)floor((c.m[0] * x + c.m[4]) * 2 + 0.5), Y = (int)floor((c.m[3] * y + c.m[5]) * 2 + (2 * px * sc - h) * 0.5 + 0.5);
    for (const char* p = s; *p;) { uint16_t cp = zhNext(p); ZhHit k = zhFind(cp, f); if (!k.set) { miss++; printf("無い字 U+%04X「%s」\n", cp, s); } else if (k.set->size != f) { scaled++; printf("縮めた字 %d「%s」\n", f, s); } }
    if (X < 2 || X + w > 318) { over++; printf("はみ出し x=%d w=%d「%s」\n", X, w, s); }
    its.push_back({s, X, Y, f, c.fill.rgb});
  }
};
static void shot(Game* g, Canvas& c, FILE* o) {
  its.clear(); g->render(c);
  for (int y = 0; y < 480; y++) for (int x = 0; x < 320; x++) for (int k = 0; k < 3; k++) out[(y * 320 + x) * 3 + k] = fb[y / 2 * 160 + x / 2] >> (16 - 8 * k);
  for (auto& t : its) {
    int w = zhWidth(t.s.c_str(), t.f), h = zhHeight(t.f); std::vector<uint8_t> px(w * h + 1); zhRender(t.s.c_str(), t.f, px.data(), w, h);
    for (int j = 0; j < h; j++) for (int i = 0; i < w; i++) { int x = t.x + i, y = t.y + j; if (px[j * w + i] && x >= 0 && x < 320 && y >= 0 && y < 480) for (int k = 0; k < 3; k++) out[(y * 320 + x) * 3 + k] = t.c >> (16 - 8 * k); }
  }
  fwrite(out, 1, sizeof out, o); shots++;
}
int main(int, char** v) {
  FILE* o = fopen(v[1], "wb"); static TE te; static Canvas c; c.attach(fb); c.text = &te; gLang = 2; seedRandom(1); Game* g = new Game();
  for (int i = 0; i < 100; i++) g->frame(1 / 30.0);
  shot(g, c, o); g->titlePage = 1; shot(g, c, o);
  g->titlePage = 2; g->helpPage = 0; g->helpStart = true; shot(g, c, o); g->helpPage = 1; shot(g, c, o);
  g->titlePage = 3; shot(g, c, o); g->titlePage = 4; shot(g, c, o); g->titlePage = 0;
  for (int id = 0; id < C_COUNT; id++) if (!causeRetired(id)) { g->mode = M_CARD; g->causeId = (CauseId)id; g->cardNew = false; g->g->fishNo = 1; g->fish.color = "orange"; g->T = 100; g->cardT = 95; shot(g, c, o); }
  g->g->zukan = (1ULL << C_COUNT) - 1; g->openZukan(M_TITLE);
  for (int i = 0; i < 90; i++) g->frame(1 / 30.0);
  for (int n = 0; n < 40; n++) { shot(g, c, o); g->pressNow(B_TOUCH); for (int i = 0; i < 12; i++) g->frame(1 / 30.0); }
  fclose(o); printf("%d 画面  無い字 %d  はみ出し %d  縮めた字 %d\n", shots, miss, over, scaled); return miss + over ? 1 : 0;
}
