// textshot.cpp — 3 つの言語の全画面を、本体と同じ字体・同じ描き方で 320×480 に出し、無い字とはみ出しを数える（パソコン用）
// 使い方: ./textshot 言語(0 日本語・1 英語・2 繁体字) 出力ファイル.rgb [遊ぶ秒数]
//   順番：タイトル・メニュー・説明 2 枚・消す確認・消した・カード 40 枚・図鑑 40 枚・途中のメニュー 3 枚。そのあと、でたらめに遊んで出てきた文字も全部調べる
//   日本語・英語は LovyanGFX 1.3.1 の src/lgfx/Fonts/IPA/lgfx_font_japan.c を一緒にビルドする（本体に入る実物。U8g2 形式を下で読む）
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
extern "C" { extern const uint8_t lgfx_font_japan_gothic_12[], lgfx_font_japan_gothic_16[], lgfx_font_japan_gothic_20[], lgfx_font_japan_gothic_24[], lgfx_font_japan_gothic_28[], lgfx_font_japan_gothic_32[]; }
using namespace kingyo;
static pix_t fb[160 * 240]; static uint8_t out[320 * 480 * 3]; static int miss = 0, over = 0, scaled = 0, shots = 0;
static std::set<std::string> told; static void tell(const std::string& m) { if (told.insert(m).second) printf("%s\n", m.c_str()); }
// ---- LovyanGFX の U8g2font::getGlyph と drawChar と同じ読み方 ----
static const uint8_t* jaFont(int f) { return f == 12 ? lgfx_font_japan_gothic_12 : f == 16 ? lgfx_font_japan_gothic_16 : f == 20 ? lgfx_font_japan_gothic_20 : f == 24 ? lgfx_font_japan_gothic_24 : f == 28 ? lgfx_font_japan_gothic_28 : lgfx_font_japan_gothic_32; }
static const uint8_t* jaGlyph(const uint8_t* F, uint16_t cp) {
  const uint8_t* p = F + 23; auto be = [](const uint8_t* q) { return q[0] << 8 | q[1]; };
  if (cp <= 255) { p += cp >= 'a' ? be(F + 19) : cp >= 'A' ? be(F + 17) : 0; for (; p[1]; p += p[1]) if (p[0] == cp) return p + 2; return nullptr; }
  p += be(F + 21); const uint8_t* l = p; int e; do { p += be(l); e = be(l + 2); l += 4; } while (e < cp);
  for (; (e = be(p)); p += p[2]) if (e == cp) return p + 3;
  return nullptr;
}
struct Bits { const uint8_t* p; int b = 0; int u(int n) { int v = 0; for (int i = 0; i < n; i++) { v |= (p[b >> 3] >> (b & 7) & 1) << i; b++; } return v; } int s(int n) { return u(n) - (1 << (n - 1)); } };
static int jaHeight(int f) { return jaFont(f)[10]; }
static int jaDraw(uint16_t cp, int f, uint8_t* px, int x0, int W, int H) {   // px が無ければ幅だけ
  const uint8_t* F = jaFont(f); const uint8_t* g = jaGlyph(F, cp); if (!g) return F[9];
  Bits d{g}; int w = d.u(F[4]), h = d.u(F[5]), xo = d.s(F[6]), yo = d.s(F[7]), adv = d.s(F[8]); if (!px) return adv;
  int top = F[10] + (int8_t)F[12] - yo - h, n = 0;
  while (n < w * h) { int a = d.u(F[2]), b = d.u(F[3]); do { n += a; for (int i = 0; i < b; i++, n++) { int x = x0 + xo + n % w, y = top + n / w; if (x >= 0 && x < W && y >= 0 && y < H) px[y * W + x] = 1; } } while (d.u(1)); }
  return adv;
}
static bool hasGlyph(uint16_t cp, int f, bool z) { return z ? zhFind(cp, f).set != nullptr : jaGlyph(jaFont(f), cp) != nullptr; }
static int tW(const char* s, int f) { if (zhUse(s, f, gLang == 2)) return zhWidth(s, f); int w = 0; while (*s) w += jaDraw(zhNext(s), f, nullptr, 0, 0, 0); return w; }
static int tH(const char* s, int f) { return zhUse(s, f, gLang == 2) ? zhHeight(f) : jaHeight(f); }
static void tR(const char* s, int f, uint8_t* px, int w, int h) { if (zhUse(s, f, gLang == 2)) { zhRender(s, f, px, w, h); return; } int x = 0; while (*s) x += jaDraw(zhNext(s), f, px, x, w, h); }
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
    for (const char* p = s; *p;) { uint16_t cp = zhNext(p); if (!hasGlyph(cp, f, zhUse(s, f, gLang == 2))) { miss++; char m[40]; snprintf(m, 40, "無い字 U+%04X 大きさ%d", cp, f); tell(std::string(m) + "「" + s + "」"); } else if (gLang == 2 && zhFind(cp, f).set->size != f) scaled++; }
    if (sc == 1 && (X < 2 || X + w + 1 > 318)) { over++; tell(std::string("はみ出し「") + s + "」"); }
    its.push_back({s, X, Y, f, c.fill.rgb});
  }
};
static void shot(Game* g, Canvas& c, FILE* o) {
  its.clear(); g->render(c);
  for (int y = 0; y < 480; y++) for (int x = 0; x < 320; x++) for (int k = 0; k < 3; k++) out[(y * 320 + x) * 3 + k] = fb[y / 2 * 160 + x / 2] >> (16 - 8 * k);
  for (auto& t : its) {
    int w = tW(t.s.c_str(), t.f) + 1, h = tH(t.s.c_str(), t.f); std::vector<uint8_t> px(w * h + 1); tR(t.s.c_str(), t.f, px.data(), w, h); if (!getenv("THIN")) thickenText(px.data(), w, h); if (gLang != 2 && !getenv("THIN1")) { px.resize(w * (h + 1)); thickenDown(px.data(), w, ++h); }   // THIN=1：太くする前、THIN1=1：横の線を太くする前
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
  for (int id = 0; id < C_COUNT; id++) if (!causeRetired(id)) for (const char* s : {causeName(id), causeLine(id)}) for (int f = 12; f <= 32; f += 4) for (const char* p = s; *p;) { uint16_t cp = zhNext(p); if (!hasGlyph(cp, f, zhUse(s, f, gLang == 2))) { miss++; tell(std::string("無い字（別の大きさ）「") + s + "」"); } }
  // 途中のメニュー・そこから見るあそびかた（全部で 3 枚。いちばん最後）
  { delete g; seedRandom(3); g = new Game(); g->g->fishNo = 10; g->press(B_FEED); for (int i = 0; i < 400; i++) g->frame(1 / 30.0); g->mode = M_PLAY; g->press(B_CLEAN); g->press(B_NET);
    if (g->mode != M_MENU) { over++; tell("途中のメニューが開かない"); } shot(g, c, o); g->press(B_CLEAN); shot(g, c, o); g->press(B_CLEAN); shot(g, c, o); }
  // でたらめに遊ぶ：文字だけ集める
  long fr = n > 3 ? atol(v[3]) * 30 : 0; delete g; seedRandom(7); g = new Game(); uint32_t r = 12345;
  for (long i = 0; i < fr; i++) { r ^= r << 13; r ^= r >> 17; r ^= r << 5; if (r % 50 == 0) g->press((Button)(r / 50 % 4)); g->frame(1 / 30.0); if (i % 5 == 0) { its.clear(); g->render(c); } }
  printf("出てきた文 %d 種\n", (int)seen.size());
  fclose(o); printf("%d 画面  無い字 %d  はみ出し %d  縮めた字 %d\n", shots, miss, over, scaled); return miss + over ? 1 : 0;
}
