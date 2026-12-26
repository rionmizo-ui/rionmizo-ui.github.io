// audio.h — main.js の音（WebAudio で作っていた効果音・BGM）を自前のシンセで鳴らす
// ゲーム側（play / setSong / schedule）は命令を ring に積むだけ。音の計算（render）は別タスクで呼ぶ。
#pragma once
#include <stdint.h>
#include <stddef.h>
#include <atomic>

namespace kingyo {

enum Wave : uint8_t { W_SINE, W_SQUARE, W_TRIANGLE, W_SAW, W_NOISE };
enum Bus : uint8_t { BUS_SFX, BUS_BGM };
enum Filt : uint8_t { F_NONE, F_BANDPASS, F_HIGHPASS, F_LOWPASS };

struct AudioCmd {
  uint8_t op;          // 0=音 2=BGM の音量
  Wave wave; Bus bus; Filt filt;
  uint32_t start;      // 始まる時刻（サンプル）
  float dur, f, slide, vol, ffreq;
};

class Audio {
 public:
  static const int SR = 22050;
  // アンプ（MAX98357A）は 22.05kHz に対応していない（資料：8・16・32・44.1・48・88.2・96kHz だけ）。
  // 計算は 22.05kHz のまま、出す時に 2 倍の 44.1kHz・左右同じ音にする（間の点は前後のまん中）。out は n*4 個。prev は前のかたまりの最後の点
  static const int OUT_SR = SR * 2;
  static void toOut(const int16_t* in, int n, int16_t* out, int16_t& prev) {
    for (int i = 0; i < n; i++) { int16_t m = (int16_t)(((int)prev + in[i]) / 2); out[0] = out[1] = m; out[2] = out[3] = in[i]; out += 4; prev = in[i]; }
  }
  bool on = false;           // init 済み
  bool water = false;        // 水の音（サーッ）。最初にボタンを押すまでは入れない（電源を入れた直後のスタート画面は曲だけ）
  bool bgmOn = true;
  // ---- ゲーム側から ----
  void init(bool w = true) { on = true; if (w) water = true; }
  double now() const { return clock_ / (double)SR; }
  void tone(double f, double dur, Wave type = W_SQUARE, double vol = 0.15, double when = 0, double slide = 0, Bus bus = BUS_SFX);
  void noiseBurst(double dur, double freq, double vol);                 // sfx・バンドパス
  void noise(double dur, double freq, double vol, double when);         // bgm・ハイパス
  void duck(double sec);
  void play(const char* name);
  void setSong(const char* name);
  const char* song() const { return song_; }
  void schedule();          // 50ms ごとくらいに呼ぶ（BGM の先読み）
  // ---- 音のタスクから ----
  void render(int16_t* out, int n, int volume);   // モノラル 16bit
 private:
  void push(const AudioCmd& c);
  volatile uint32_t clock_ = 0;   // 鳴らしたサンプルの数。約 54 時間で 0 にもどる
  AudioCmd ring_[512]; std::atomic<uint16_t> rh_{0}, rt_{0};   // ゲーム（コア 1）→ 音（コア 0）。中身を書いてから rh_ を進める
  // BGM の進み
  const char* song_ = nullptr; int step_ = 0, melIdx_ = 0, melLeft_ = 0; double nextT_ = 0; double duckUntil_ = 0;
  // 鳴っている音（render 側だけが触る）
  struct Voice {
    bool live; Wave wave; Bus bus; Filt filt; uint32_t start, end, len; float f0, f1, v0, ph;
    float b0, b1, b2, a1, a2, x1, x2, y1, y2; uint32_t rnd;
  };
  Voice v_[96];
  float bgmGain_ = 0, bgmTarget_ = 0;
  float ambS_[4] = {0}; uint32_t ambRnd_ = 12345; float ambG_ = 0;
  void startVoice(const AudioCmd& c);
};

extern Audio audio;

}  // namespace kingyo
