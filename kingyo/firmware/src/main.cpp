// main.cpp — ESP32-S3 本体版。ゲーム画面を 2 倍で表示、ボタン 4 つ、I2S で音
#ifdef ARDUINO
#include <Arduino.h>
// LovyanGFX を先に読む（ESP_I2S.h の #define i2s_port_t とぶつかるため）
#include "lgfx_config.h"
#include <ESP_I2S.h>
#include <Preferences.h>
#include <vector>
#include <string>
#include "pins.h"
#include "game.h"
#include "audio.h"
#include "sprites.h"
#include "pace.h"
#include "buttons.h"
#include <esp_timer.h>
#include "zhfont.h"

using namespace kingyo;

SET_LOOP_TASK_STACK_SIZE(48 * 1024);   // 金魚の絵を作る処理が深いので、loop のスタックを広げる

static LGFX lcd;
static I2SClass i2s;
// 音量：網＋ふれあいの同時押しで（2026-12-24 ユーザーの決定。前は ふれあい＋掃除） 消音→小→中→大 と切り替える（NVS の "vol" に覚える）。
// 合成の出力が小さいので値は大きめ（中で 16bit に丸める）。大きすぎると電源が下がり画面が暗くなるので最大 26000
// 大＝いちばん大きい場面で上限（32767）の約 85%。音が重なっても 94% で止まる（audio.cpp）（ユーザーの希望 2026-12-24「上限の少し手前」。前は 26000 で 2 割弱）。中は小と大のまんなか
static const int VOL_LV[4] = {0, 9000, 38000, 160000};
static volatile int volLv = 2;

// ---------- 文字 ----------
// ゲームの絵は 160×240 を 2 倍にして出すので、8 ドットの字は漢字がつぶれて読めない。
// そこで文字だけは Canvas に描かず「どこに何を書くか」をためておき、画面へ送るときに
// 320×480 の本当の細かさ（2 倍の大きさのフォント）で上に重ねる。
struct TextGlyph { std::string key; int w, h; uint8_t* px; uint32_t used, id; };   // px: w*h、1=塗る。id は作った順の番号（同じ番号は 2 度使わない）
struct TextItem { TextGlyph* g; uint32_t id; int x, y, h; uint16_t col; uint8_t a; };          // x, y は画面（320×480）のドット
struct LgfxText : TextEngine {
  LGFX_Sprite spr;
  std::vector<TextGlyph*> cache;    // 同じ文字列は作り直さない
  std::vector<TextItem> items, prevItems;
  uint32_t frame = 0, nextId = 0;
  void beginFrame() { items.clear(); frame++; }
  LgfxText() : spr(&lcd) {}
  void begin() { spr.setColorDepth(1); spr.setPsram(true); spr.createSprite(320, 44); }
  static int screenPx(int px, real sc) {
    int f = (int)(2 * px * sc / 4) * 4;
    return f < 12 ? 12 : f > 32 ? 32 : f;
  }
  static const lgfx::IFont* font(int f) {
    switch (f) {
      case 12: return &fonts::lgfxJapanGothic_12; case 16: return &fonts::lgfxJapanGothic_16;
      case 20: return &fonts::lgfxJapanGothic_20; case 24: return &fonts::lgfxJapanGothic_24;
      case 28: return &fonts::lgfxJapanGothic_28; default: return &fonts::lgfxJapanGothic_32;
    }
  }
  // 戻り値はゲームのドット（画面の半分）
  real measure(const char* s, int px, FontFace, bool) override {
    if (zhUse(s, screenPx(px, 1), gLang == 2)) return zhWidth(s, screenPx(px, 1)) * 0.5f;   // 繁体字は、使う字だけの小さな字体（zhfont.h）
    spr.setFont(font(screenPx(px, 1)));
    return spr.textWidth(s) * 0.5f;
  }
  TextGlyph* glyph(const char* s, int f) {
    const bool zh = zhUse(s, f, gLang == 2);
    const bool more = gLang != 2;   // 日本語・英語：横の線も太く
    std::string key = (more ? "m" : zh ? "z" : "") + std::to_string(f) + ":" + s;
    for (auto* g : cache) if (g->key == key) { g->used = frame; return g; }
    int w, h;
    if (zh) { w = zhWidth(s, f); h = zhHeight(f); } else { spr.setFont(font(f)); w = spr.textWidth(s); h = spr.fontHeight(); }
    if (w <= 0 || h <= 0) return nullptr;
    if (!zh) {
    if (w > spr.width() || h > spr.height()) { spr.deleteSprite(); spr.createSprite(max(w, (int)spr.width()), max(h, (int)spr.height())); spr.setFont(font(f)); }
    spr.fillSprite(0); spr.setTextColor(1); spr.setTextDatum(lgfx::top_left);
    spr.drawString(s, 0, 0);
    }
    if (cache.size() >= 48) {   // いちばん長く使っていないものを捨てる（このコマで使っているものは捨てない）
      size_t k = 0; for (size_t i = 1; i < cache.size(); i++) if (cache[i]->used < cache[k]->used) k = i;
      if (cache[k]->used < frame) { free(cache[k]->px); delete cache[k]; cache.erase(cache.begin() + k); }
    }
    TextGlyph* g = new TextGlyph{key, w + 1, h + more, (uint8_t*)ps_calloc((w + 1) * (h + more), 1), frame, ++nextId};   // 幅と高さの +1 は太くするぶん
    if (!g->px) { delete g; return nullptr; }   // メモリが足りないとき：この字だけ出さない（落ちないように）
    if (zh) zhRender(s, f, g->px, w + 1, h);
    else for (int j = 0; j < h; j++) for (int i = 0; i < w; i++) g->px[j * (w + 1) + i] = spr.readPixel(i, j) ? 1 : 0;
    thickenText(g->px, w + 1, h);
    if (more) thickenDown(g->px, w + 1, h + 1);
    cache.push_back(g);
    return g;
  }
  void draw(Canvas& c, const char* s, real x, real y, int px, FontFace, bool) override {
    real a = c.fill.a * c.globalAlpha;
    if (a < 0.05f || !*s) return;
    real sc = fabsf(c.m[0]) > 0.01f ? fabsf(c.m[0]) : 1;
    int f = screenPx(px, sc);
    TextGlyph* g = glyph(s, f);
    if (!g) return;
    // ゲームの座標 → 画面のドット（変換の平行移動と拡大を使う）。文字の高さを px*sc に合わせて上下中央に置く
    real gx = c.m[0] * x + c.m[2] * y + c.m[4], gy = c.m[1] * x + c.m[3] * y + c.m[5];
    int X = (int)floorf(gx * 2 + 0.5f), Y = (int)floorf(gy * 2 + (2 * px * sc - (g->h - (gLang != 2))) * 0.5f + 0.5f);
    uint32_t rgb = c.fill.rgb;
    uint16_t col = (uint16_t)(((rgb >> 8) & 0xf800) | ((rgb >> 5) & 0x07e0) | ((rgb >> 3) & 0x001f));
    items.push_back(TextItem{g, g->id, X, Y, g->h, col, (uint8_t)(a >= 1 ? 255 : a * 255)});
  }
  // 画面の行 [sy0, sy1) に重なる文字の目印（前のコマと違えば、その帯を送り直す）
  static uint32_t sig(const std::vector<TextItem>& v, int sy0, int sy1) {
    uint32_t h = 2166136261u;
    for (auto& t : v) {
      if (t.y >= sy1 || t.y + t.h <= sy0) continue;   // g は捨てられて別の字に使い回されているかもしれないので、番号と h は自分で持つ
      uint32_t k[5] = {t.id, (uint32_t)t.x, (uint32_t)t.y, t.col, t.a};
      for (uint32_t q : k) { h ^= q; h *= 16777619u; }
    }
    return h;
  }
  // 送る直前の帯（画面の x0〜x0+w、y0〜y0+hh。中身は上位下位を入れ替えた RGB565）に重ねる
  void overlay(uint16_t* out, int x0, int y0, int w, int hh) {
    for (auto& t : items) {
      TextGlyph* g = t.g;
      int ja = max(0, y0 - t.y), jb = min(g->h, y0 + hh - t.y);
      int ia = max(0, x0 - t.x), ib = min(g->w, x0 + w - t.x);
      if (ja >= jb || ia >= ib) continue;
      uint16_t cs = (uint16_t)((t.col << 8) | (t.col >> 8));
      for (int j = ja; j < jb; j++) {
        const uint8_t* src = g->px + j * g->w;
        uint16_t* d = out + (t.y + j - y0) * w + (t.x - x0);
        for (int i = ia; i < ib; i++) {
          if (!src[i]) continue;
          if (t.a == 255) { d[i] = cs; continue; }
          uint16_t p = (uint16_t)((d[i] << 8) | (d[i] >> 8));
          int A = t.a, IA = 255 - A;
          int r = (((t.col >> 11) & 31) * A + ((p >> 11) & 31) * IA) / 255;
          int gg = (((t.col >> 5) & 63) * A + ((p >> 5) & 63) * IA) / 255;
          int b = ((t.col & 31) * A + (p & 31) * IA) / 255;
          uint16_t q = (uint16_t)(r << 11 | gg << 5 | b);
          d[i] = (uint16_t)((q << 8) | (q >> 8));
        }
      }
    }
  }
};
static LgfxText textEng;

// ---------- 画面 ----------
static uint16_t* fb;      // ゲームの絵（160×240、RGB565）
static uint16_t* prevFb;  // 前に送った絵（変わった所だけ送る）
static uint16_t* lineBuf[2];
static const int BAND = 4;   // 4 行ずつ比べて送る（画面では 8 行）
static Canvas canvas;
static Game* game;

static uint32_t pxSent = 0;
static void pushScreen(bool all) {
  lcd.startWrite();
  int cur = 0;
  for (int y0 = 0; y0 < GAME_H; y0 += BAND) {
    int xa = GAME_W, xb = -1;
    for (int y = y0; y < y0 + BAND; y++) {
      const uint16_t* a = fb + y * GAME_W; const uint16_t* b = prevFb + y * GAME_W;
      if (all) { xa = 0; xb = GAME_W - 1; break; }
      if (!memcmp(a, b, GAME_W * 2)) continue;
      int l = 0; while (a[l] == b[l]) l++;
      int r = GAME_W - 1; while (a[r] == b[r]) r--;
      if (l < xa) xa = l; if (r > xb) xb = r;
    }
    // 文字が変わった帯は横いっぱい送り直す（文字は fb に入っていないので）
    if (LgfxText::sig(textEng.items, y0 * 2, (y0 + BAND) * 2) != LgfxText::sig(textEng.prevItems, y0 * 2, (y0 + BAND) * 2)) { xa = 0; xb = GAME_W - 1; }
    if (xb < 0) continue;
    int w = xb - xa + 1;
    pxSent += w * BAND;
    uint16_t* out = lineBuf[cur];
    lcd.waitDMA();
    for (int y = 0; y < BAND; y++) {
      const uint16_t* src = fb + (y0 + y) * GAME_W + xa;
      uint16_t* d0 = out + (y * 2) * (w * 2);
      for (int i = 0; i < w; i++) { uint16_t p = (uint16_t)((src[i] << 8) | (src[i] >> 8)); d0[i * 2] = p; d0[i * 2 + 1] = p; }
      memcpy(d0 + w * 2, d0, w * 2 * 2);
      memcpy(prevFb + (y0 + y) * GAME_W + xa, src, w * 2);
    }
    textEng.overlay(out, xa * 2, y0 * 2, w * 2, BAND * 2);
    lcd.setAddrWindow(xa * 2, y0 * 2, w * 2, BAND * 2);
    lcd.writePixelsDMA((lgfx::swap565_t*)out, w * 2 * BAND * 2);
    cur ^= 1;
  }
  lcd.waitDMA();
  lcd.endWrite();
  textEng.prevItems = textEng.items;
}

// ---------- 音（コア 0 で回す） ----------
static volatile uint32_t auMax = 0, auLate = 0;   // 音の計算の最大（µs）と、次を渡すのがおくれた回数（DMA にたまる分は約 32ms。おくれるとプツッと鳴る）
static void audioTask(void*) {
  static int16_t buf[256], out[256 * 4]; int16_t prev = 0;
  for (;;) {
    const uint32_t a0 = micros(); static uint32_t prevA = 0; if (prevA && a0 - prevA > 28000) auLate = auLate + 1; prevA = a0;
    audio.render(buf, 256, VOL_LV[volLv]);
    Audio::toOut(buf, 256, out, prev);
    const uint32_t a1 = micros() - a0; if (a1 > auMax) auMax = a1;
    i2s.write((uint8_t*)out, sizeof(out));   // DMA が空くまで待つので、これが時計になる
  }
}

// ---------- ボタン ----------
static const int BTN_PIN[4] = {PIN_BTN_FEED, PIN_BTN_CLEAN, PIN_BTN_TOUCH, PIN_BTN_NET};   // Button の順（0 餌 1 掃除 2 ふれあい 3 網）
static bool btnIdle[4] = {true, true, true, true};   // 押していない時の値
static BtnScan btnScan; static BtnCombo btnCombo;
static void btnTimer(void*) {   // 2ms ごと（画面を描いている間も読む）
  bool d[4]; for (int i = 0; i < 4; i++) d[i] = digitalRead(BTN_PIN[i]) != btnIdle[i];
  btnScan.sample(millis(), d);
}

static Preferences prefs;

static uint32_t volShownAt = 0;   // 音量の表示を出した時刻（0 = 出していない）
static void giveGame(int b, bool waited) { game->press((Button)b, waited); }
static void nextVolume() {   // 音量を 1 段上げる（大の次は消音）
  volLv = (volLv + 1) % 4;
  prefs.putInt("vol", volLv);
  uint32_t now = millis(); volShownAt = now ? now : 1;
  audio.init();
  if (volLv) audio.tone(880, 0.08, W_SQUARE, 0.15);
  Serial.printf("volume=%d\n", volLv);
}
static void doCombo(ComboKind k) {
  Serial.printf("combo %s\n", k == CB_VOL ? "volume" : k == CB_ZUKAN ? "zukan" : "menu");
  if (k == CB_VOL) nextVolume(); else game->openCombo(k == CB_MENU);
}
static void readButtons() {   // 決め方は buttons.h
  for (BtnEvent e; btnScan.pop(e);) {
    btnCombo.tick(e.t, giveGame);
    if (e.down) Serial.printf("press %d t=%u\n", (int)e.b, (unsigned)e.t);   // 0餌 1掃除 2ふれあい 3網。押していないのに出たら、ボタンの線のノイズ
    else Serial.printf("release %d t=%u\n", (int)e.b, (unsigned)e.t);   // press との差＝押していた長さ。同時押しが出ない時に見る
    btnCombo.event(e, game->comboMode(), giveGame, doCombo);
  }
  btnCombo.tick(millis(), giveGame);
}

// 音量の表示：上のまん中にスピーカーと目盛り（1.5 秒）。ゲームの絵の上に直接描く
static void drawVolume(uint32_t now) {
  if (!volShownAt) return;
  if (now - volShownAt > 1500) { volShownAt = 0; return; }
  auto px = [](int x, int y, uint16_t c) { if (x >= 0 && x < GAME_W && y >= 0 && y < GAME_H) fb[y * GAME_W + x] = c; };
  auto box = [&](int x, int y, int w, int h, uint16_t c) { for (int j = 0; j < h; j++) for (int i = 0; i < w; i++) px(x + i, y + j, c); };
  const uint16_t BG = 0x2104, FG = 0xFFFF, DIM = 0x52AA, RED = 0xF800;
  const int X = GAME_W / 2 - 26, Y = 6;
  box(X, Y, 52, 18, BG);
  box(X + 5, Y + 6, 4, 6, FG);                                      // スピーカー
  for (int k = 0; k < 6; k++) box(X + 9 + k, Y + 6 - k / 2 - 1, 1, 8 + (k / 2) * 2, FG);
  if (volLv == 0) {                                                 // 消音：赤い ×
    for (int k = 0; k < 8; k++) { px(X + 20 + k, Y + 5 + k, RED); px(X + 21 + k, Y + 5 + k, RED); px(X + 27 - k, Y + 5 + k, RED); px(X + 28 - k, Y + 5 + k, RED); }
  }
  for (int k = 0; k < 3; k++) {                                     // 目盛り 3 本
    int h = 4 + k * 3;
    box(X + 32 + k * 6, Y + 14 - h, 4, h, k < volLv ? FG : DIM);
  }
}
static void saveGame(const Logic& g) {
  // 変わったときだけ書く（フラッシュの書き込み回数を減らす）
  if (prefs.getULong64("zukan2", 0) != g.zukan) prefs.putULong64("zukan2", g.zukan);   // 2026-12-21 から 47 種の並び（古い "zukan" は 49 種の並び）
  if (prefs.getUChar("lang", 0) != gLang) prefs.putUChar("lang", gLang);
  if (prefs.getInt("fishNo", 0) != g.fishNo) prefs.putInt("fishNo", g.fishNo);
  if (prefs.getUChar("gifts", 0) != g.gifts) prefs.putUChar("gifts", g.gifts);
  Serial.printf("saved  zukan=%d fishNo=%d gifts=%02x\n", g.zukanCount(), g.fishNo, g.gifts);
}
// シリアルで "kingyo-reset" と送るとセーブを消して再起動（確認用）
static void serialCommand() {
  static char line[32]; static int n = 0;
  while (Serial.available()) {
    char ch = Serial.read();
    if (ch == '\n' || ch == '\r') {
      line[n] = 0;
      if (!strcmp(line, "kingyo-reset")) { prefs.clear(); Serial.println("save cleared, restart"); delay(100); ESP.restart(); }
      n = 0;
    } else if (n < 31) line[n++] = ch;
  }
}

void setup() {
  Serial.begin(115200);
  delay(200);
  // reset= は前回止まった理由（1=電源 3=ソフト 4/5/6/7=落ちた・番犬 9=電圧低下 など。esp_reset_reason_t の番号）
  Serial.printf("kingyo start  psram=%u free=%u reset=%d float=%d\n", (unsigned)ESP.getPsramSize(), (unsigned)ESP.getFreeHeap(), (int)esp_reset_reason(), (int)(sizeof(kingyo::real) == 4));

  lcd.init();
  lcd.setRotation(0);
  lcd.fillScreen(TFT_BLACK);
  lcd.initDMA();

  fb = (uint16_t*)heap_caps_malloc(GAME_W * GAME_H * 2, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
  prevFb = (uint16_t*)ps_malloc(GAME_W * GAME_H * 2);
  for (int i = 0; i < 2; i++) lineBuf[i] = (uint16_t*)heap_caps_malloc(GAME_W * 2 * BAND * 2 * 2, MALLOC_CAP_DMA);
  canvas.attach(fb);
  textEng.begin();
  canvas.text = &textEng;

  for (int p : BTN_PIN) pinMode(p, INPUT_PULLUP);
  delay(50);
  for (int i = 0; i < 4; i++) {   // 押していない時の電圧を覚える（部品によって HIGH/LOW が違う）
    int hi = 0;
    for (int k = 0; k < 20; k++) { hi += digitalRead(BTN_PIN[i]); delay(2); }
    btnIdle[i] = hi >= 10;
  }

  i2s.setPins(PIN_I2S_BCLK, PIN_I2S_LRC, PIN_I2S_DIN);
  const bool i2sOk = i2s.begin(I2S_MODE_STD, Audio::OUT_SR, I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_STEREO);
  if (!i2sOk) Serial.println("I2S init failed");
  { static int16_t z[512] = {0}; for (int k = 0; k < 8; k++) i2s.write((uint8_t*)z, sizeof(z)); }   // 最初に無音を流して「プツッ」を防ぐ
  xTaskCreatePinnedToCore(audioTask, "audio", 8192, nullptr, 5, nullptr, 0);

  seedRandom(esp_random());
  game = new Game();
  // セーブ：図鑑と匹数と、お客さんにもらった飾り（NVS の "kingyo"）。電源を切っても残る
  prefs.begin("kingyo", false);
  if (prefs.isKey("zukan2")) game->g->zukan = prefs.getULong64("zukan2", 0) & ((1ULL << C_COUNT) - 1);
  else {   // 2026-12-21 より前のセーブ（49 種の並び）：今の並びに読みかえて書き直す。古いキーは消す
    game->g->zukan = zukanFromLegacy(prefs.getULong64("zukan", 0));
    prefs.putULong64("zukan2", game->g->zukan); prefs.remove("zukan");
  }
  game->g->fishNo = prefs.getInt("fishNo", 0);
  game->g->gifts = prefs.getUChar("gifts", 0) & 0x7f;   // 7 種（カエルのスイレンまで）
  gLang = prefs.getUChar("lang", 0); if (gLang >= LANG_N) gLang = 0;
  volLv = prefs.getInt("vol", 2) & 3;
  audio.init(false);   // スタート画面の曲は、ボタンを押す前から鳴らす
  Serial.printf("audio  i2s=%s rate=%d volume=%d (0=mute) bclk=%d lrc=%d din=%d\n", i2sOk ? "ok" : "NG", Audio::OUT_SR, volLv, PIN_I2S_BCLK, PIN_I2S_LRC, PIN_I2S_DIN);   // 音が出ない時に、消音か配線かを見分ける
  {  // 再起動の記録：直近 10 回のリセット理由（1=電源 3=ソフト 4=パニック 5,6,7=ウォッチドッグ 9=電圧低下 11=USB）
    String h = prefs.getString("rsth", "");
    h = String((int)esp_reset_reason()) + (h.length() ? "," : "") + h;
    int cut = -1, n = 0; for (int i = 0; i < (int)h.length(); i++) if (h[i] == ',' && ++n == 10) { cut = i; break; }
    if (cut >= 0) h = h.substring(0, cut);
    prefs.putString("rsth", h);
    int boots = prefs.getInt("boots", 0) + 1; prefs.putInt("boots", boots);
    Serial.printf("boots=%d reset_history=%s\n", boots, h.c_str());
  }
  game->onSave = saveGame;
  Serial.printf("save loaded  zukan=%d fishNo=%d\n", game->g->zukanCount(), game->g->fishNo);
  textEng.beginFrame();
  game->render(canvas);
  pushScreen(true);
  { esp_timer_create_args_t a = {}; a.callback = btnTimer; a.name = "btn"; a.skip_unhandled_events = true; esp_timer_handle_t h = nullptr;
    const bool ok = esp_timer_create(&a, &h) == ESP_OK && esp_timer_start_periodic(h, 2000) == ESP_OK; Serial.printf("buttons  timer=%s idle=%d%d%d%d\n", ok ? "ok" : "NG", btnIdle[0], btnIdle[1], btnIdle[2], btnIdle[3]); }   // idle は 4 つとも同じ数のはず（ちがう数＝起動の時に押していた・線の不良）
  Serial.printf("ready  free=%u psram_free=%u\n", (unsigned)ESP.getFreeHeap(), (unsigned)ESP.getFreePsram());
}

static Pace pace; static uint32_t workAcc = 0;   // workAcc：前に描いてからの更新の時間
static uint32_t lastUs = 0, statAt = 0; static int nFrames = 0; static uint32_t tUpd = 0, tDraw = 0, tPush = 0;

void loop() {
  uint32_t now = millis();
  serialCommand();
  readButtons();
  uint32_t us = micros();
  // 2026-12-20：前は loop のたび（約 1ms ごと）に更新していて、1 コマ描く間に 20〜40 回動かしていた（upd=7〜11ms の正体）。
  // 1/48 秒ごとにまとめて動かす（1 コマに 2 回ずつ。ボタンは上で毎回読むので反応は変わらない。音は 0.25 秒先まで予約するので平気）
  // ただし次に描く時刻が来ていたら待たずに動かして描く（S#24：待つとコマの間隔がばらつく）
  static const uint32_t UPDATE_US = 1000000 / 48;
  const bool want = pace.due(us);
  if (lastUs && us - lastUs < UPDATE_US && !want) { delay(1); return; }
  double dt = lastUs ? (us - lastUs) / 1e6 : 0; lastUs = us;
  game->frame(dt);
  uint32_t u1 = micros(); tUpd += u1 - us;
  workAcc += u1 - us;
  // 2026-12-22：24 コマ/秒で間隔をそろえる。続けて間に合わない場面だけ 20・15… と落とす（決め方は pace.h）
  if (want) {
    pace.begin(us);
    textEng.beginFrame();
    game->render(canvas);
    drawVolume(now);
    uint32_t u2 = micros(); tDraw += u2 - u1;
    pushScreen(false);
    uint32_t u3 = micros(); tPush += u3 - u2;
    nFrames++;
    pace.end(u3, workAcc + (u3 - u1)); workAcc = 0;
  } else delay(1);
  if (now - statAt >= 5000) {
    if (nFrames) Serial.printf("fps=%.1f goal=%d upd=%ums draw=%ums push=%ums sent=%u%% heap=%u min=%u psram=%u audio=%uus late=%u\n", nFrames / ((now - statAt) / 1000.0), pace.fps(),
      (unsigned)(tUpd / nFrames / 1000), (unsigned)(tDraw / nFrames / 1000), (unsigned)(tPush / nFrames / 1000), (unsigned)(pxSent * 100 / nFrames / (GAME_W * GAME_H)), (unsigned)ESP.getFreeHeap(), (unsigned)ESP.getMinFreeHeap(), (unsigned)ESP.getFreePsram(), (unsigned)auMax, (unsigned)auLate);
    auMax = 0; statAt = now; nFrames = 0; tUpd = tDraw = tPush = 0; pxSent = 0;
  }
}
#endif
