#include <Arduino.h>
// LovyanGFX を先に読む。ESP_I2S.h は i2s_port_t を #define するので、後に読まないと LovyanGFX の typedef とぶつかる
#include "lgfx_config.h"
#include <ESP_I2S.h>
#include "pins.h"

static LGFX lcd;
static LGFX_Sprite canvas(&lcd);
static I2SClass i2s;

static const int SAMPLE_RATE = 44100;   // アンプ（MAX98357A）は 22050 に対応していない
static const int VOLUME = 6000;   // 最大 32767。うるさければ下げる（2000 で小さめ）

struct Btn {
  int pin;
  const char* name;
  uint16_t color;
  int freq;
  bool last;
  uint32_t changedAt;
  bool idle;   // 押していない時の電圧（起動時に測る）。ボタン部品（VCC/OUT/GND）は押すとHIGHになる物とLOWになる物があるため
};

static Btn btns[4] = {
  {PIN_BTN_FEED,  "FEED",  TFT_ORANGE, 523, true, 0, true},
  {PIN_BTN_CLEAN, "CLEAN", TFT_CYAN,   659, true, 0, true},
  {PIN_BTN_TOUCH, "TOUCH", TFT_PINK,   784, true, 0, true},
  {PIN_BTN_NET,   "NET",   TFT_GREEN,  988, true, 0, true},
};

static void beep(int freq, int ms) {
  const int n = SAMPLE_RATE * ms / 1000;
  static int16_t buf[512];   // 左右同じ音
  int i = 0;
  const int half = SAMPLE_RATE / (2 * freq);
  while (i < n) {
    int chunk = min(256, n - i);
    for (int k = 0; k < chunk; k++) {
      buf[k * 2] = buf[k * 2 + 1] = (((i + k) / half) % 2) ? VOLUME : -VOLUME;
    }
    i2s.write((uint8_t*)buf, chunk * 2 * sizeof(int16_t));
    i += chunk;
  }
}

static void drawScreen(const char* label, uint16_t color) {
  canvas.fillScreen(0x5E77);                     // 水色っぽい背景
  canvas.fillRect(0, 212, GAME_W, 28, 0xF58E);   // 砂
  canvas.fillCircle(80, 120, 20, color);
  canvas.setTextColor(TFT_BLACK);
  canvas.setTextDatum(middle_center);
  canvas.drawString(label, 80, 60);
  // 色の確認用：左から 赤・緑・青 の四角。赤と青が逆なら lgfx_config.h の rgb_order を true に
  canvas.fillRect(20, 160, 36, 36, TFT_RED);
  canvas.fillRect(62, 160, 36, 36, TFT_GREEN);
  canvas.fillRect(104, 160, 36, 36, TFT_BLUE);
  canvas.drawString("R", 38, 150); canvas.drawString("G", 80, 150); canvas.drawString("B", 122, 150);
  canvas.drawRect(0, 0, GAME_W, GAME_H, TFT_WHITE);  // 160x240 の枠
  canvas.pushRotateZoom(&lcd, PANEL_W / 2, PANEL_H / 2, 0, GAME_SCALE, GAME_SCALE);
}

void setup() {
  Serial.begin(115200);
  delay(300);
  Serial.println("bringup start");

  lcd.init();
  lcd.setRotation(0);
  lcd.fillScreen(TFT_BLACK);

  canvas.setColorDepth(16);
  canvas.createSprite(GAME_W, GAME_H);
  canvas.setTextSize(2);
  drawScreen("READY", TFT_WHITE);

  for (auto& b : btns) pinMode(b.pin, INPUT_PULLUP);
  delay(50);
  for (auto& b : btns) {   // 押していない時の状態を覚える（20回読んで多い方）
    int hi = 0;
    for (int k = 0; k < 20; k++) { hi += digitalRead(b.pin); delay(2); }
    b.idle = hi >= 10; b.last = b.idle;
    Serial.printf("button %s GPIO %d idle=%s\n", b.name, b.pin, b.idle ? "HIGH" : "LOW");
  }

  i2s.setPins(PIN_I2S_BCLK, PIN_I2S_LRC, PIN_I2S_DIN);
  if (!i2s.begin(I2S_MODE_STD, SAMPLE_RATE, I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_STEREO)) {
    Serial.println("I2S init failed");
  } else {
    Serial.println("I2S ok: start melody");
    beep(523, 150); beep(659, 150); beep(784, 250);   // 起動の「ド・ミ・ソ」
    delay(300);
    beep(440, 1000);   // 音の確認用：「ラー」を1秒
    Serial.println("sound test done");
  }
}

void loop() {
  const uint32_t now = millis();
  for (auto& b : btns) {
    bool v = digitalRead(b.pin);
    if (v != b.last && now - b.changedAt > 20) {   // 20ms のチャタリング除去
      b.last = v;
      b.changedAt = now;
      if (v != b.idle) {   // 押していない時と違う＝押した
        Serial.printf("pressed: %s (GPIO %d)\n", b.name, b.pin);
        drawScreen(b.name, b.color);
        beep(b.freq, 100);
      }
    }
  }
}
