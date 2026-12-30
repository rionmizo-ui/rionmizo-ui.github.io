// textshot.cpp — 3 つの言語の全画面を、本体と同じ字体・同じ描き方で 320×480 に出し、無い字とはみ出しを数える（パソコン用）
// 使い方: ./textshot 言語(0 日本語・1 英語・2 繁体字) 出力ファイル.rgb [遊ぶ秒数]
//   順番：タイトル・メニュー・説明 2 枚・消す確認・消した・カード 40 枚・図鑑 40 枚・途中のメニュー 3 枚。そのあと、でたらめに遊んで出てきた文字も全部調べる
#define private public
#include "../src/game.h"
#undef private
#include "../src/sprites.h"
#include "../src/zhfont.h"
#include <stdio.h>
#include <math.h>
#include <vector>
#include <set>
#include <map>
#include <stdlib.h>
using namespace kingyo;
static pix_t fb[160 * 240]; static uint8_t out[320 * 480 * 3]; static int miss = 0, over = 0, scaled = 0, shots = 0;
static std::set<std::string> told; static void tell(const std::string& m) { if (told.insert(m).second) printf("%s\n", m.c_str()); }
static bool hasGlyph(uint16_t cp, int f) { return zhFind(cp, f, gLang == 2).set != nullptr; }
static int tW(const char* s, int f) { return zhWidth(s, f, gLang == 2); }
static int tH(const char*, int f) { return zhHeight(f); }
static void tR(const char* s, int f, uint8_t* px, int w, int h) { zhRender(s, f, gLang == 2, px, w, h); }
static bool badUtf8(const char* s) { const uint8_t* p = (const uint8_t*)s; while (*p) { int k = *p < 0x80 ? 1 : (*p >> 5) == 6 ? 2 : (*p >> 4) == 14 ? 3 : 0; if (!k) return true; for (int i = 1; i < k; i++) if ((p[i] & 0xc0) != 0x80) return true; p += k; } return false; }
static std::map<std::string, int> seen;
struct It { std::string s; int x, y, f; uint32_t c; }; static std::vector<It> its;
struct TE : TextEngine {
  static int size(real v) { int f = (int)(v / 4) * 4; return f < 12 ? 12 : f > 32 ? 32 : f; }
  real measure(const char* s, int px, FontFace, bool) override { return tW(s, size(2 * px)) * 0.5; }
  void draw(Canvas& c, const char* s, real x, real y, int px, FontFace, bool) override {
    real sc = fabs(c.m[0]) > 0.01 ? fabs(c.m[0]) : 1; int f = size(2 * px * sc), w = tW(s, f), h = tH(s, f);
    int X = (int)floor((c.m[0] * x + c.m[4]) * 2 + 0.5), Y = (int)floor((c.m[3] * y + c.m[5]) * 2 + (2 * px * sc - h) * 0.5 + 0.5);
    seen[s]++; if (badUtf8(s)) { miss++; tell(std::string("こわれた文字列「") + s + "」"); return; }
    for (const char* p = s; *p;) { uint16_t cp = zhNext(p); if (!hasGlyph(cp, f)) { miss++; char m[40]; snprintf(m, 40, "無い字 U+%04X 大きさ%d", cp, f); tell(std::string(m) + "「" + s + "」"); } else if (zhFind(cp, f, gLang == 2).set->size != f) scaled++; }
    if (sc == 1 && (X < 2 || X + w + 1 > 318)) { over++; tell(std::string("はみ出し「") + s + "」"); }
    its.push_back({s, X, Y, f, c.fill.rgb});
  }
};
static void shot(Game* g, Canvas& c, FILE* o) {
  its.clear(); g->render(c);
  for (int y = 0; y < 480; y++) for (int x = 0; x < 320; x++) for (int k = 0; k < 3; k++) out[(y * 320 + x) * 3 + k] = fb[y / 2 * 160 + x / 2] >> (16 - 8 * k);
  for (auto& t : its) {
    int w = tW(t.s.c_str(), t.f) + 1, h = tH(t.s.c_str(), t.f); std::vector<uint8_t> px(w * h + 1); tR(t.s.c_str(), t.f, px.data(), w, h);   // THIN=1：太くする前、THIN1=1：横の線を太くする前
    for (int j = 0; j < h; j++) for (int i = 0; i < w; i++) { int x = t.x + i, y = t.y + j; if (px[j * w + i] && x >= 0 && x < 320 && y >= 0 && y < 480) for (int k = 0; k < 3; k++) out[(y * 320 + x) * 3 + k] = t.c >> (16 - 8 * k); }
  }
  fwrite(out, 1, sizeof out, o); shots++;
}
int main(int n, char** v) {
  if (n < 3) return 2;
  FILE* o = fopen(v[2], "wb"); static TE te; static Canvas c; c.attach(fb); c.text = &te; gLang = atoi(v[1]); seedRandom(1); Game* g = new Game();
  for (int i = 0; i < 100; i++) g->frame(1 / 30.0);
  shot(g, c, o); g->titlePage = 1; shot(g, c, o);
  g->titlePage = 2; g->helpPage = 0; g->helpStart = true; shot(g, c, o); g->helpPage = 1; shot(g, c, o);
  g->titlePage = 3; shot(g, c, o); g->titlePage = 4; shot(g, c, o); g->titlePage = 0;
  for (int id = 0; id < C_COUNT; id++) if (!causeRetired(id)) { g->mode = M_CARD; g->causeId = (CauseId)id; g->cardNew = false; g->g->fishNo = 1; g->fish.color = "orange"; g->T = 100; g->cardT = 95; shot(g, c, o); }
  g->g->zukan = (1ULL << C_COUNT) - 1; g->openZukan(M_TITLE);
  for (int i = 0; i < 90; i++) g->frame(1 / 30.0);
  for (int n = 0; n < 40; n++) { shot(g, c, o); g->pressNow(B_TOUCH); for (int i = 0; i < 12; i++) g->frame(1 / 30.0); }
  // 使う文は、どの大きさで描かれても出るか（カードは開く時に大きさが変わる）
  for (int id = 0; id < C_COUNT; id++) if (!causeRetired(id)) for (const char* s : {causeName(id), causeLine(id)}) for (int f = 12; f <= 32; f += 4) for (const char* p = s; *p;) { uint16_t cp = zhNext(p); if (!hasGlyph(cp, f)) { miss++; tell(std::string("無い字（別の大きさ）「") + s + "」"); } }
  // 途中のメニュー・そこから見るあそびかた（全部で 3 枚。いちばん最後）
  { delete g; seedRandom(3); g = new Game(); g->g->fishNo = 10; g->press(B_FEED); for (int i = 0; i < 400; i++) g->frame(1 / 30.0); g->mode = M_PLAY; g->press(B_CLEAN); g->press(B_NET);
    if (g->mode != M_MENU) { over++; tell("途中のメニューが開かない"); } shot(g, c, o); g->press(B_CLEAN); shot(g, c, o); g->press(B_CLEAN); shot(g, c, o); }
  // でたらめに遊ぶ：文字だけ集める
  long fr = n > 3 ? atol(v[3]) * 30 : 0; delete g; seedRandom(7); g = new Game(); uint32_t r = 12345;
  for (long i = 0; i < fr; i++) { r ^= r << 13; r ^= r >> 17; r ^= r << 5; if (r % 50 == 0) g->press((Button)(r / 50 % 4)); g->frame(1 / 30.0); if (i % 5 == 0) { its.clear(); g->render(c); } }
  printf("出てきた文 %d 種\n", (int)seen.size());
  fclose(o); printf("%d 画面  無い字 %d  はみ出し %d  縮めた字 %d\n", shots, miss, over, scaled); return miss + over ? 1 : 0;
}
