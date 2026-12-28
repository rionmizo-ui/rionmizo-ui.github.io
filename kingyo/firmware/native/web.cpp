// web.cpp — 本体と同じ C++（src/）をブラウザで動かすための入口（WebAssembly）
// ビルド：tools/build_web.sh。画面は 160x240 を 2 倍、文字は本体と同じように 320x480 の細かさで上に重ねる（ブラウザのフォント）
#include <string.h>
#include <math.h>
#include "../src/game.h"
#include "../src/sprites.h"
#include "../src/audio.h"
#include "../src/buttons.h"
using namespace kingyo;

#define IMPORT(n) __attribute__((import_module("env"), import_name(#n)))
#define EXPORT(n) __attribute__((export_name(#n)))
extern "C" {
// 例外は使わない（-fno-exceptions）。libc++ の new が失敗したときの throw だけ残るので、止めるだけにする
void* __cxa_allocate_exception(size_t) { __builtin_trap(); }
void __cxa_throw(void*, void*, void (*)(void*)) { __builtin_trap(); }
IMPORT(js_measure) double js_measure(const char* s, int len, int px);
IMPORT(js_text) void js_text(const char* s, int len, int x, int y, int px, uint32_t rgb, int a);
IMPORT(js_save) void js_save(uint32_t zlo, uint32_t zhi, int fishNo, int gifts, int lang);
}

// 本体の LgfxText（main.cpp）と同じ決め方：文字の大きさは 12〜32 の 4 刻み、位置は画面（320x480）のドット
struct WebText : TextEngine {
  static int screenPx(int px, real sc) {
    int f = (int)(2 * px * sc / 4) * 4;
    return f < 12 ? 12 : f > 32 ? 32 : f;
  }
  real measure(const char* s, int px, FontFace, bool) override { return (real)(js_measure(s, (int)strlen(s), screenPx(px, 1)) * 0.5); }
  void draw(Canvas& c, const char* s, real x, real y, int px, FontFace, bool) override {
    real a = c.fill.a * c.globalAlpha;
    if (a < 0.05f || !*s) return;
    real sc = fabs(c.m[0]) > 0.01f ? fabs(c.m[0]) : 1;
    int f = screenPx(px, sc);
    real gx = c.m[0] * x + c.m[2] * y + c.m[4], gy = c.m[1] * x + c.m[3] * y + c.m[5];
    int X = (int)floor(gx * 2 + 0.5), Y = (int)floor(gy * 2 + (2 * px * sc - f) * 0.5 + 0.5);
    js_text(s, (int)strlen(s), X, Y, f, c.fill.rgb, a >= 1 ? 255 : (int)(a * 255));
  }
};

static pix_t fb[160 * 240];
static Canvas canvas;
static WebText text;
static Game* game = nullptr;
static int16_t abuf[8192];

static void saveGame(const Logic& g) { js_save((uint32_t)g.zukan, (uint32_t)(g.zukan >> 32), g.fishNo, g.gifts, gLang); }

extern "C" {
EXPORT(kg_init) void kg_init(uint32_t seed, uint32_t zlo, uint32_t zhi, int fishNo, int gifts, int zv, int lang) {   // zv：図鑑の並びの版（2 = 47 種。0 = それより前の 49 種）
  gLang = lang >= 0 && lang < LANG_N ? lang : 0;
  canvas.attach(fb);
  canvas.text = &text;
  seedRandom(seed);
  game = new Game();
  uint64_t z = ((uint64_t)zhi << 32) | zlo;
  game->g->zukan = (zv >= 2 ? z : zukanFromLegacy(z)) & ((1ULL << C_COUNT) - 1);
  game->g->fishNo = fishNo;
  game->g->gifts = (uint8_t)(gifts & 0x7f);
  game->onSave = saveGame;
  audio.init();
}
EXPORT(kg_frame) void kg_frame(double dt) { game->frame(dt); }
// 確認用：遊んでいる最中（M_PLAY）に、死に方 id をすぐ起こす（結末は結末の流れ）。起こせたら 1。公開のページからは呼ばない
EXPORT(kg_debug) int kg_debug(int id) {
  if (!game || id < 0 || id >= C_COUNT || causeRetired(id) || game->mode != M_PLAY) return 0;
  if (CAUSES[id].kind == ENDING) game->debugEnding((CauseId)id); else game->debugDeath((CauseId)id);
  return 1;
}
EXPORT(kg_need_render) int kg_need_render() { return game->needRender() ? 1 : 0; }
EXPORT(kg_render) pix_t* kg_render() { game->render(canvas); return fb; }
EXPORT(kg_press) void kg_press(int b) { if (b >= 0 && b < BUTTON_COUNT) game->press((Button)b); }
// 同時押し（iPad 版 web/ipad.html が使う）。決め方は本体と同じ buttons.h。音量の組なら 1 を返す（音量はページの側で変える）
static BtnCombo combo;
static void giveGame(int b, bool waited) { game->press((Button)b, waited); }
EXPORT(kg_button) int kg_button(int b, int down, uint32_t t) {
  if (b < 0 || b >= BUTTON_COUNT) return 0;
  int vol = 0; combo.tick(t, giveGame);
  combo.event(BtnEvent{t, (int8_t)b, down != 0}, game->comboMode(), giveGame, [&](ComboKind k) { if (k == CB_VOL) vol = 1; else game->openCombo(k == CB_MENU); });
  return vol;
}
EXPORT(kg_tick) void kg_tick(uint32_t t) { combo.tick(t, giveGame); }
EXPORT(kg_vol_beep) void kg_vol_beep() { audio.init(); audio.tone(880, 0.08, W_SQUARE, 0.15); }
// ランキング用：図鑑の 40 種を、ビット 0 = No.1 の順に詰めた数（消した死に方は入らない。2^40 未満なので double で正確に渡せる）
EXPORT(kg_cards) double kg_cards() { double v = 0, w = 1; for (int p = 0; p < ZUKAN_N; p++, w *= 2) if (game->g->inZukan(zukanAt(p))) v += w; return v; }
EXPORT(kg_mode) int kg_mode() { return (int)game->mode; }   // 確認用
EXPORT(kg_audio) int16_t* kg_audio(int n, int vol) { if (n > 8192) n = 8192; audio.render(abuf, n, vol); return abuf; }
EXPORT(kg_sample_rate) int kg_sample_rate() { return Audio::SR; }
EXPORT(kg_pix_bytes) int kg_pix_bytes() { return (int)sizeof(pix_t); }
}
