// main.cpp — ESP32-S3 本体版。ゲーム画面を 2 倍で表示、ボタン 4 つ、I2S で音
#ifdef ARDUINO
#include <Arduino.h>
// LovyanGFX を先に読む（ESP_I2S.h の #define i2s_port_t とぶつかるため）
#include "lgfx_config.h"
#include <ESP_I2S.h>
#include <Preferences.h>
#include "pins.h"
#include "game.h"
#include "audio.h"
#include "sprites.h"

using namespace kingyo;

SET_LOOP_TASK_STACK_SIZE(48 * 1024);   // 金魚の絵を作る処理が深いので、loop のスタックを広げる

static LGFX lcd;
static I2SClass i2s;
static const int VOLUME = 48000;   // 合成の出力が小さいので大きめ（中で 16bit に丸める）

// ---------- 文字（LovyanGFX の日本語フォントで形を作って、Canvas に 1 ドットずつ置く） ----------
struct LgfxText : TextEngine {
  LGFX_Sprite spr;
  LgfxText() : spr(&lcd) {}
  void begin() { spr.setColorDepth(1); spr.createSprite(200, 20); }
  static const lgfx::IFont* pick(int px) {
    if (px <= 8) return &fonts::lgfxJapanGothic_8;
    if (px <= 11) return &fonts::efontJA_10;
    if (px <= 14) return &fonts::lgfxJapanGothic_12;
    return &fonts::lgfxJapanGothic_16;
  }
  real measure(const char* s, int px, FontFace, bool) override {
    spr.setFont(pick(px));
    return spr.textWidth(s);
  }
  void draw(Canvas& c, const char* s, real x, real y, int px, FontFace, bool) override {
    const lgfx::IFont* f = pick(px);
    spr.setFont(f);
    int w = spr.textWidth(s), h = spr.fontHeight();
    if (w <= 0) return;
    if (w > spr.width() || h > spr.height()) { spr.deleteSprite(); spr.createSprite(max(w, (int)spr.width()), max(h, (int)spr.height())); spr.setFont(f); }
    spr.fillSprite(0);
    spr.setTextColor(1);
    spr.setTextDatum(lgfx::top_left);
    spr.drawString(s, 0, 0);
    // 文字の高さをゲームの px に合わせて上下中央に置く
    real oy = y + (px - h) * 0.5;
    int bx = (int)floor(x + 0.5), by = (int)floor(oy + 0.5);
    for (int j = 0; j < h; j++)
      for (int i = 0; i < w; i++)
        if (spr.readPixel(i, j)) c.fillRect(bx + i, by + j, 1, 1);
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
    lcd.setAddrWindow(xa * 2, y0 * 2, w * 2, BAND * 2);
    lcd.writePixelsDMA((lgfx::swap565_t*)out, w * 2 * BAND * 2);
    cur ^= 1;
  }
  lcd.waitDMA();
  lcd.endWrite();
}

// ---------- 音（コア 0 で回す） ----------
static void audioTask(void*) {
  static int16_t buf[256];
  for (;;) {
    audio.render(buf, 256, VOLUME);
    i2s.write((uint8_t*)buf, sizeof(buf));   // DMA が空くまで待つので、これが時計になる
  }
}

// ---------- ボタン ----------
struct Btn { int pin; Button b; bool idle, last; uint32_t changedAt; };
static Btn btns[4] = {
  {PIN_BTN_FEED, B_FEED, true, true, 0},
  {PIN_BTN_CLEAN, B_CLEAN, true, true, 0},
  {PIN_BTN_TOUCH, B_TOUCH, true, true, 0},
  {PIN_BTN_NET, B_NET, true, true, 0},
};

static Preferences prefs;
static void saveGame(const Logic& g) {
  // 変わったときだけ書く（フラッシュの書き込み回数を減らす）
  if (prefs.getULong64("zukan", 0) != g.zukan) prefs.putULong64("zukan", g.zukan);
  if (prefs.getInt("fishNo", 0) != g.fishNo) prefs.putInt("fishNo", g.fishNo);
  Serial.printf("saved  zukan=%d fishNo=%d\n", g.zukanCount(), g.fishNo);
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

  for (auto& b : btns) pinMode(b.pin, INPUT_PULLUP);
  delay(50);
  for (auto& b : btns) {   // 押していない時の電圧を覚える（部品によって HIGH/LOW が違う）
    int hi = 0;
    for (int k = 0; k < 20; k++) { hi += digitalRead(b.pin); delay(2); }
    b.idle = hi >= 10; b.last = b.idle;
  }

  i2s.setPins(PIN_I2S_BCLK, PIN_I2S_LRC, PIN_I2S_DIN);
  if (!i2s.begin(I2S_MODE_STD, Audio::SR, I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_MONO)) Serial.println("I2S init failed");
  { static int16_t z[512] = {0}; for (int k = 0; k < 8; k++) i2s.write((uint8_t*)z, sizeof(z)); }   // 最初に無音を流して「プツッ」を防ぐ
  xTaskCreatePinnedToCore(audioTask, "audio", 8192, nullptr, 5, nullptr, 0);

  seedRandom(esp_random());
  game = new Game();
  // セーブ：図鑑と匹数だけ（NVS の "kingyo"）。電源を切っても残る
  prefs.begin("kingyo", false);
  game->g->zukan = prefs.getULong64("zukan", 0) & ((1ULL << C_COUNT) - 1);
  game->g->fishNo = prefs.getInt("fishNo", 0);
  game->onSave = saveGame;
  Serial.printf("save loaded  zukan=%d fishNo=%d\n", game->g->zukanCount(), game->g->fishNo);
  game->render(canvas);
  pushScreen(true);
  Serial.printf("ready  free=%u psram_free=%u\n", (unsigned)ESP.getFreeHeap(), (unsigned)ESP.getFreePsram());
}

static uint32_t lastUs = 0, statAt = 0; static int nFrames = 0; static uint32_t tUpd = 0, tDraw = 0, tPush = 0;

void loop() {
  uint32_t now = millis();
  serialCommand();
  for (auto& b : btns) {
    bool v = digitalRead(b.pin);
    if (v != b.last && now - b.changedAt > 20) {   // 20ms のチャタリング除去
      b.last = v; b.changedAt = now;
      if (v != b.idle) game->press(b.b);
    }
  }
  uint32_t us = micros();
  double dt = lastUs ? (us - lastUs) / 1e6 : 0; lastUs = us;
  game->frame(dt);
  uint32_t u1 = micros(); tUpd += u1 - us;
  if (game->needRender()) {
    game->render(canvas);
    uint32_t u2 = micros(); tDraw += u2 - u1;
    pushScreen(false);
    tPush += micros() - u2;
    nFrames++;
  } else delay(1);
  if (now - statAt >= 5000) {
    if (nFrames) Serial.printf("fps=%.1f upd=%ums draw=%ums push=%ums sent=%u%% heap=%u min=%u psram=%u\n", nFrames / ((now - statAt) / 1000.0),
      (unsigned)(tUpd / nFrames / 1000), (unsigned)(tDraw / nFrames / 1000), (unsigned)(tPush / nFrames / 1000), (unsigned)(pxSent * 100 / nFrames / (GAME_W * GAME_H)), (unsigned)ESP.getFreeHeap(), (unsigned)ESP.getMinFreeHeap(), (unsigned)ESP.getFreePsram());
    statAt = now; nFrames = 0; tUpd = tDraw = tPush = 0; pxSent = 0;
  }
}
#endif
