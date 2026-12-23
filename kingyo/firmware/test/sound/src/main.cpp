// 音だけの確認：「ド・ミ・ソ」→「ラー」1秒 → 1秒休み、をずっとくり返す
#include <Arduino.h>
#include <ESP_I2S.h>

#if CONFIG_IDF_TARGET_ESP32S3
static const int BCLK = 4, LRC = 5, DIN = 6;      // 本体と同じ
#elif CONFIG_IDF_TARGET_ESP32
static const int BCLK = 26, LRC = 25, DIN = 22;   // ただの ESP32 は 6 番が内部メモリ用で使えない
#else
#error "この基板のピンはまだ決めていない"
#endif

static const int RATE = 44100;    // アンプは 22050 に対応していない
static const int VOLUME = 6000;   // 最大 32767
static I2SClass i2s;
static bool ok = false;

static void tone_(int freq, int ms) {   // freq が 0 なら無音
  static int16_t buf[512];              // 左右同じ音
  const int n = RATE * ms / 1000, half = freq ? RATE / (2 * freq) : 1;
  for (int i = 0; i < n;) {
    const int c = min(256, n - i);
    for (int k = 0; k < c; k++) buf[k * 2] = buf[k * 2 + 1] = !freq ? 0 : (((i + k) / half) % 2) ? VOLUME : -VOLUME;
    i2s.write((uint8_t*)buf, c * 2 * sizeof(int16_t));
    i += c;
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  i2s.setPins(BCLK, LRC, DIN);
  ok = i2s.begin(I2S_MODE_STD, RATE, I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_STEREO);
}

void loop() {
  Serial.printf("sound test  chip=%s flash=%uMB i2s=%s rate=%d bclk=%d lrc=%d din=%d\n", ESP.getChipModel(),
                (unsigned)(ESP.getFlashChipSize() >> 20), ok ? "ok" : "NG", RATE, BCLK, LRC, DIN);
  if (!ok) { delay(2000); return; }
  tone_(523, 200); tone_(659, 200); tone_(784, 300); tone_(0, 300);
  tone_(440, 1000); tone_(0, 1000);
}
