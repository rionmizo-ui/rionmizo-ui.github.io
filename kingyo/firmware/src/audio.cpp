// audio.cpp — main.js の A（WebAudio）を自前のシンセに移したもの
#include "audio.h"
#include <math.h>
#include <string.h>
#include <stdlib.h>
#include <initializer_list>

namespace kingyo {

Audio audio;

static inline double midi(double n) { return 440 * pow(2, (n - 69) / 12); }
static double rnd(double a, double b) { return a + (rand() / (RAND_MAX + 1.0)) * (b - a); }

void Audio::push(const AudioCmd& c) {
  const uint16_t h = rh_.load(std::memory_order_relaxed), nh = (h + 1) & 511;
  if (nh == rt_.load(std::memory_order_acquire)) return;   // いっぱい：捨てる
  ring_[h] = c; rh_.store(nh, std::memory_order_release);
}
void Audio::tone(double f, double dur, Wave type, double vol, double when, double slide, Bus bus) {
  if (!on) return;
  AudioCmd c{}; c.op = 0; c.wave = type; c.bus = bus; c.filt = F_NONE;
  c.start = clock_ + (uint32_t)(when * SR); c.dur = dur; c.f = f; c.slide = slide; c.vol = vol;
  push(c);
}
void Audio::noiseBurst(double dur, double freq, double vol) {
  if (!on) return;
  AudioCmd c{}; c.op = 0; c.wave = W_NOISE; c.bus = BUS_SFX; c.filt = F_BANDPASS;
  c.start = clock_; c.dur = dur; c.vol = vol; c.ffreq = freq; c.f = 0;
  push(c);
}
void Audio::noise(double dur, double freq, double vol, double when) {
  if (!on) return;
  AudioCmd c{}; c.op = 0; c.wave = W_NOISE; c.bus = BUS_BGM; c.filt = F_HIGHPASS;
  c.start = clock_ + (uint32_t)(when * SR); c.dur = dur; c.vol = vol; c.ffreq = freq;
  push(c);
}
void Audio::duck(double sec) { if (!on) return; double t = now() + sec; if (t > duckUntil_) duckUntil_ = t; }

void Audio::play(const char* name) {
  if (!on) return;
  auto seq = [&](std::initializer_list<int> notes, double len = 0.1, Wave type = W_SQUARE, double vol = 0.15) {
    int i = 0; for (int n : notes) { if (n) tone(midi(n), len * 0.9, type, vol, i * len); i++; }
  };
  auto is = [&](const char* s) { return !strcmp(name, s); };
  if (is("boot")) { seq({72, 76, 79, 84, 0, 79, 84}, 0.09); duck(1.2); }
  else if (is("plop")) { tone(500, 0.25, W_SINE, 0.4, 0, 0.3); tone(900, 0.12, W_SINE, 0.2, 0.05, 0.5); }
  else if (is("drop")) { for (double w : {0.0, 0.1, 0.2}) tone(1200, 0.05, W_SINE, 0.15, w, 0.7); }
  else if (is("eat")) tone(300, 0.06, W_SQUARE, 0.12, 0, 1.6);
  else if (is("munch")) { for (double w : {0.0, .12, .24, .36}) tone(180, 0.06, W_SQUARE, 0.1, w, 1.4); }
  else if (is("nope")) { tone(400, 0.08, W_TRIANGLE, 0.15); tone(300, 0.1, W_TRIANGLE, 0.15, 0.1); }
  else if (is("brush")) noiseBurst(0.15, 2500, 0.15);
  else if (is("suck")) { tone(80, 1.0, W_SAW, 0.12, 0, 4); noiseBurst(1.0, 800, 0.2); duck(2); }
  else if (is("bubble")) tone(600, 0.12, W_SINE, 0.2, 0, 2);
  else if (is("pop")) tone(900, 0.05, W_SQUARE, 0.15, 0, 0.4);
  else if (is("jump")) tone(300, 0.25, W_SQUARE, 0.12, 0, 3);
  else if (is("splash")) noiseBurst(0.3, 1500, 0.25);
  else if (is("pet")) seq({84, 88}, 0.08, W_TRIANGLE, 0.15);
  else if (is("spin")) seq({72, 74, 76, 77, 79, 81, 83, 84}, 0.05, W_SQUARE, 0.08);
  else if (is("puff")) tone(200, 0.4, W_TRIANGLE, 0.2, 0, 2);
  else if (is("net")) noiseBurst(0.2, 1200, 0.15);
  else if (is("smug")) seq({79, 0, 84}, 0.08, W_SQUARE, 0.12);
  else if (is("death")) { seq({67, 66, 65, 64}, 0.18, W_SQUARE, 0.12); duck(1.5); }
  else if (is("zap")) { for (int i = 0; i < 8; i++) tone(rnd(800, 2000), 0.04, W_SAW, 0.1, i * 0.05); duck(1.5); }
  else if (is("meow")) { tone(700, 0.35, W_TRIANGLE, 0.2, 0, 0.6); duck(1.5); }
  else if (is("tweet")) seq({96, 98, 96}, 0.06, W_SINE, 0.15);
  else if (is("fanfare")) { seq({72, 72, 72, 76, 0, 79, 0, 84}, 0.11); duck(2); }
  else if (is("pu")) tone(260, 0.1, W_SQUARE, 0.15, 0, 0.8);
  else if (is("koton")) { tone(150, 0.15, W_TRIANGLE, 0.35, 0, 0.5); tone(120, 0.1, W_TRIANGLE, 0.2, 0.15, 0.5); }
  else if (is("card")) seq({76, 79, 84}, 0.09, W_TRIANGLE, 0.18);
  else if (is("grow")) { tone(100, 1.5, W_SQUARE, 0.1, 0, 3); duck(2); }
  else if (is("blink")) tone(1500, 0.03, W_SINE, 0.05);
  else if (is("chapon")) { tone(900, 0.12, W_SINE, 0.18, 0, 0.35); tone(1400, 0.06, W_SINE, 0.08, 0.06, 0.5); }
  else if (is("mogu")) { tone(220, 0.07, W_TRIANGLE, 0.16, 0, 0.7); tone(200, 0.07, W_TRIANGLE, 0.14, 0.18, 0.7); }
  else if (is("gulp")) tone(160, 0.12, W_SINE, 0.3, 0, 2.2);
  else if (is("ribbit")) { tone(190, 0.07, W_SAW, 0.12, 0, 1.5); tone(230, 0.09, W_SAW, 0.12, 0.1, 1.4); }
  else if (is("hic")) tone(900, 0.06, W_SQUARE, 0.1, 0, 1.5);
  else if (is("sneeze")) { noiseBurst(0.08, 3000, 0.12); tone(700, 0.15, W_SQUARE, 0.12, 0.25, 0.4); noiseBurst(0.25, 1500, 0.2); }
  else if (is("yawn")) tone(300, 0.7, W_TRIANGLE, 0.12, 0, 0.6);
  else if (is("bonk")) { tone(180, 0.12, W_SQUARE, 0.2, 0, 0.5); tone(1200, 0.05, W_SINE, 0.1, 0.05); }
  else if (is("boing")) tone(200, 0.3, W_SINE, 0.2, 0, 2.5);
  else if (is("snore")) tone(120, 0.5, W_SAW, 0.04, 0, 1.3);
  else if (is("twinkle")) { for (int i = 0; i < 3; i++) tone(1800 + i * 400, 0.12, W_SINE, 0.1, i * 0.08); }
  else if (is("dance")) seq({72, 76, 79, 76, 72, 0, 79, 84}, 0.09, W_SQUARE, 0.08);
}

// ---- BGM ----
struct Note { int8_t n, d; };
struct Song { const char* name; int bpm; Wave lead; const Note* mel; int nmel; const int8_t (*chords)[3]; const int8_t* bass; int nbar; const char* drum; };
static const int8_t C_[3] = {60, 64, 67}, Am[3] = {57, 60, 64}, F_[3] = {53, 57, 60}, G_[3] = {55, 59, 62}, Dm[3] = {50, 53, 57}, E_[3] = {52, 56, 59};
#define CH(a) {a[0], a[1], a[2]}
static const Note M_MAIN[] = {{76, 2}, {79, 2}, {81, 1}, {79, 1}, {76, 2}, {72, 2}, {74, 1}, {76, 1}, {74, 4},
  {69, 2}, {72, 2}, {74, 1}, {72, 1}, {69, 2}, {71, 2}, {74, 2}, {67, 4},
  {76, 1}, {77, 1}, {79, 2}, {84, 2}, {83, 1}, {81, 1}, {79, 2}, {76, 2}, {72, 4},
  {74, 1}, {76, 1}, {77, 2}, {76, 1}, {74, 1}, {72, 2}, {74, 2}, {71, 2}, {72, 4}};
static const int8_t K_MAIN[8][3] = {CH(C_), CH(Am), CH(F_), CH(G_), CH(C_), CH(Am), CH(F_), CH(G_)};
static const int8_t B_MAIN[8] = {48, 45, 41, 43, 48, 45, 41, 43};
static const Note M_CARD[] = {{74, 3}, {72, 1}, {70, 2}, {69, 2}, {69, 4}, {0, 4}, {70, 2}, {69, 1}, {67, 1}, {65, 2}, {64, 2}, {62, 6}, {0, 2}};
static const int8_t K_CARD[4][3] = {CH(Dm), CH(E_), CH(Dm), CH(E_)};
static const int8_t B_CARD[4] = {38, 40, 38, 40};
static const Note M_HAPPY[] = {{72, 1}, {76, 1}, {79, 1}, {84, 1}, {83, 2}, {79, 2}, {81, 1}, {79, 1}, {77, 1}, {76, 1}, {74, 4},
  {72, 1}, {74, 1}, {76, 1}, {79, 1}, {77, 2}, {74, 2}, {76, 1}, {74, 1}, {71, 1}, {74, 1}, {72, 4}};
static const int8_t K_HAPPY[4][3] = {CH(C_), CH(F_), CH(G_), CH(C_)};
static const int8_t B_HAPPY[4] = {48, 41, 43, 48};
static const Note M_TENSE[] = {{69, 1}, {0, 1}, {69, 1}, {72, 1}, {71, 2}, {68, 2}, {69, 1}, {0, 1}, {69, 1}, {76, 1}, {74, 4},
  {72, 1}, {0, 1}, {71, 1}, {69, 1}, {68, 2}, {64, 2}, {65, 2}, {68, 2}, {69, 4}};
static const int8_t K_TENSE[4][3] = {CH(Am), CH(E_), CH(Am), CH(E_)};
static const int8_t B_TENSE[4] = {45, 40, 45, 40};
// スタート画面：「バイ・バイ」と手をふるような、2 つずつ下がる音で始まる。20 秒でひとまわり
static const Note M_TITLE_[] = {{79, 2}, {76, 2}, {79, 2}, {76, 2}, {81, 1}, {79, 1}, {76, 1}, {74, 1}, {72, 4},
  {77, 2}, {72, 2}, {77, 2}, {72, 2}, {79, 1}, {77, 1}, {74, 1}, {72, 1}, {71, 4},
  {79, 2}, {76, 2}, {84, 3}, {83, 1}, {81, 2}, {84, 1}, {81, 1}, {77, 4},
  {77, 1}, {76, 1}, {74, 2}, {71, 2}, {74, 2}, {72, 4}, {0, 4}};
static const int8_t K_TITLE[8][3] = {CH(C_), CH(Am), CH(F_), CH(G_), CH(C_), CH(F_), CH(G_), CH(C_)};
static const int8_t B_TITLE[8] = {48, 45, 41, 43, 48, 41, 43, 48};
#define N(a) (int)(sizeof(a) / sizeof(a[0]))
static const Song SONGS[] = {
  {"title", 96, W_TRIANGLE, M_TITLE_, N(M_TITLE_), K_TITLE, B_TITLE, 8, "k---h---k---h-h-"},
  {"roll", 72, W_TRIANGLE, M_TITLE_, N(M_TITLE_), K_TITLE, B_TITLE, 8, "k-------k-------"},   // エンドロール：スタート画面の曲をゆっくり
  {"main", 104, W_TRIANGLE, M_MAIN, N(M_MAIN), K_MAIN, B_MAIN, 8, "k-h-s-h-k-hkh-s-h"},
  {"card", 84, W_SQUARE, M_CARD, N(M_CARD), K_CARD, B_CARD, 4, "k---h---k---h---"},
  {"happy", 128, W_SQUARE, M_HAPPY, N(M_HAPPY), K_HAPPY, B_HAPPY, 4, "k-h-shh-k-hks-hh"},
  {"tense", 112, W_SQUARE, M_TENSE, N(M_TENSE), K_TENSE, B_TENSE, 4, "k-hhk-h-k-hhkshh"},
};
static const Song* songOf(const char* n) { if (!n) return nullptr; for (auto& s : SONGS) if (!strcmp(s.name, n)) return &s; return nullptr; }

void Audio::setSong(const char* name) {
  if ((song_ && name && !strcmp(song_, name)) || (!song_ && !name)) return;
  const Song* s = songOf(name); song_ = s ? s->name : nullptr;
  step_ = 0; melIdx_ = 0; melLeft_ = 0;
  if (on) nextT_ = now() + 0.05;
}
void Audio::schedule() {
  if (!on) return;
  double cur = now();
  // 時計（clock_）は約 54 時間で 0 にもどる。前の時刻が遠い先に残ると BGM が止まったままになるので、合わせ直す
  if (nextT_ > cur + 60) nextT_ = cur + 0.02;
  if (duckUntil_ > cur + 60) duckUntil_ = 0;
  bool ducked = cur < duckUntil_;
  bool son = song_ && bgmOn;
  AudioCmd g{}; g.op = 2; g.vol = son ? (ducked ? 0.12 : 0.42) : 0; push(g);
  const Song* s = songOf(song_); if (!s || !bgmOn) return;
  double len = 60.0 / s->bpm / 2;
  if (nextT_ < cur) nextT_ = cur + 0.02;
  int barLen = 8, total = s->nbar * barLen, dl = strlen(s->drum);
  while (nextT_ < cur + 0.25) {
    int i = step_ % total, bar = i / barLen, b8 = i % barLen; double w = nextT_ - cur;
    if (melLeft_ <= 0) {
      Note nt = s->mel[melIdx_ % s->nmel]; melIdx_++;
      melLeft_ = nt.d;
      if (nt.n) { tone(midi(nt.n), len * nt.d * 0.92, s->lead, s->lead == W_TRIANGLE ? 0.16 : 0.07, w, 0, BUS_BGM); tone(midi(nt.n) * 2, len * nt.d * 0.5, W_SINE, 0.025, w, 0, BUS_BGM); }
    }
    melLeft_--;
    int root = s->bass[bar];
    if (b8 == 0 || b8 == 4) tone(midi(root), len * 1.8, W_TRIANGLE, 0.2, w, 0, BUS_BGM);
    if (b8 == 6) tone(midi(root + 7), len * 0.9, W_TRIANGLE, 0.12, w, 0, BUS_BGM);
    const int8_t* ch = s->chords[bar];
    tone(midi(ch[b8 % 3] + 12), len * 0.45, W_SQUARE, 0.022, w, 0, BUS_BGM);
    tone(midi(ch[(b8 + 1) % 3] + 12), len * 0.4, W_SQUARE, 0.016, w + len / 2, 0, BUS_BGM);
    for (int h2 = 0; h2 < 2; h2++) {
      char c = s->drum[(b8 * 2 + h2) % dl]; double ww = w + h2 * len / 2;
      if (c == 'k') tone(120, 0.12, W_SINE, 0.35, ww, 0.35, BUS_BGM);
      else if (c == 's') noise(0.08, 2200, 0.08, ww);
      else if (c == 'h') noise(0.03, 7000, 0.04, ww);
    }
    step_++; nextT_ += len;
  }
}

// ---- 音の計算 ----
static void biquad(Filt t, double f, double* b, double q = 1) {   // RBJ、Q=1（WebAudio の既定）
  double w0 = 2 * M_PI * f / Audio::SR, cw = cos(w0), sw = sin(w0), al = sw / (2 * q), a0 = 1 + al;
  double b0, b1, b2, a1 = -2 * cw, a2 = 1 - al;
  if (t == F_BANDPASS) { b0 = al; b1 = 0; b2 = -al; }
  else if (t == F_HIGHPASS) { b0 = (1 + cw) / 2; b1 = -(1 + cw); b2 = (1 + cw) / 2; }
  else { b0 = (1 - cw) / 2; b1 = 1 - cw; b2 = (1 - cw) / 2; }
  b[0] = b0 / a0; b[1] = b1 / a0; b[2] = b2 / a0; b[3] = a1 / a0; b[4] = a2 / a0;
}
void Audio::startVoice(const AudioCmd& c) {
  if (c.op == 2) { bgmTarget_ = c.vol; return; }
  int k = -1;
  for (int i = 0; i < 96; i++) if (!v_[i].live) { k = i; break; }
  if (k < 0) return;
  Voice& v = v_[k];
  v.live = true; v.wave = c.wave; v.bus = c.bus; v.filt = c.filt;
  v.start = c.start; v.len = (uint32_t)(c.dur * SR) + 1; v.end = c.start + (uint32_t)((c.dur + 0.02) * SR);
  v.f0 = c.f; v.f1 = c.slide ? fmaxf(30, c.f * c.slide) : c.f; v.v0 = c.vol; v.ph = 0;
  v.x1 = v.x2 = v.y1 = v.y2 = 0; v.rnd = rand() | 1;
  if (c.filt != F_NONE) { double b[5]; biquad(c.filt, c.ffreq, b); v.b0 = b[0]; v.b1 = b[1]; v.b2 = b[2]; v.a1 = b[3]; v.a2 = b[4]; }
}

static const uint32_t ATTACK = Audio::SR * 3 / 1000;
void Audio::render(int16_t* out, int n, int volume) {
  for (; n > 512; out += 512, n -= 512) render(out, 512, volume);   // 512 個ずつに分ける（前は残りを捨てていて、web 版の音がとぎれた）
  for (uint16_t t = rt_.load(std::memory_order_relaxed); t != rh_.load(std::memory_order_acquire);) { startVoice(ring_[t]); t = (t + 1) & 511; rt_.store(t, std::memory_order_release); }
  static float sfxBuf[512], bgmBuf[512];
  memset(sfxBuf, 0, n * 4); memset(bgmBuf, 0, n * 4);
  uint32_t t0 = clock_;
  for (int k = 0; k < 96; k++) {
    Voice& v = v_[k]; if (!v.live) continue;
    float* buf = v.bus == BUS_BGM ? bgmBuf : sfxBuf;
    int i0 = (int32_t)(v.start - t0); if (i0 >= n) continue; if (i0 < 0) i0 = 0;   // まだ始まらない音は飛ばす
    // 音量と高さの変わり方（指数）は、かたまりの頭で 1 回だけ powf。あとは 1 個ごとに掛け算（powf は重い）
    const float p0 = fminf(1, (float)(t0 + i0 - v.start) / v.len), ge = 0.001f / v.v0, fe = v.f1 / v.f0;
    const bool sl = v.wave != W_NOISE && v.f0 != v.f1;
    float g = v.v0 * powf(ge, p0), f = sl ? v.f0 * powf(fe, p0) : v.f0;
    const float gk = powf(ge, 1.0f / v.len), fk = sl ? powf(fe, 1.0f / v.len) : 1;
    for (int i = i0; i < n; i++) {
      uint32_t t = t0 + i;
      if ((int32_t)(t - v.end) >= 0) { v.live = false; break; }
      if (i > i0 && t - v.start <= v.len) { g *= gk; f *= fk; }
      float s;
      if (v.wave == W_NOISE) {
        v.rnd ^= v.rnd << 13; v.rnd ^= v.rnd >> 17; v.rnd ^= v.rnd << 5;
        float x = (v.rnd & 0xffff) / 32768.0f - 1;
        if (v.filt != F_NONE) {
          float y = v.b0 * x + v.b1 * v.x1 + v.b2 * v.x2 - v.a1 * v.y1 - v.a2 * v.y2;
          v.x2 = v.x1; v.x1 = x; v.y2 = v.y1; v.y1 = y; x = y;
        }
        s = x;
      } else {
        v.ph += f / SR; if (v.ph >= 1) v.ph -= floorf(v.ph);
        float ph = v.ph;
        switch (v.wave) {
          case W_SINE: s = sinf(ph * 6.2831853f); break;
          case W_SQUARE: s = ph < 0.5f ? 1 : -1; break;
          case W_TRIANGLE: s = ph < 0.25f ? ph * 4 : ph < 0.75f ? 2 - ph * 4 : ph * 4 - 4; break;
          default: s = ph < 0.5f ? ph * 2 : ph * 2 - 2; break;
        }
      }
      const uint32_t age = t - v.start;   // 音の頭の 3ms はだんだん大きく（いきなり最大で始めると、小さいスピーカーでプツッと鳴る）
      buf[i] += age < ATTACK ? s * g * (age * (1.0f / ATTACK)) : s * g;
    }
  }
  static const float kb = 1 - expf(-1.0f / (SR * 0.1f));
  static float amb[5]; static bool ambInit = false;   // float で計算する（本体は double が遅く、1 サンプルに 9 回かかっていた）
  if (!ambInit) { double b[5]; biquad(F_LOWPASS, 350, b); for (int i = 0; i < 5; i++) amb[i] = (float)b[i]; ambInit = true; }
  // 水の音：ボタンを押して音が始まってから、1.5秒かけて小さく入れる（電源を入れた直後のサーッを消す）
  static const float AMB = 0.025f, ka = 1 - expf(-1.0f / (SR * 1.5f));
  // 低い音（200Hz より下）を弱める：小さいスピーカーではほとんど聞こえないのに、曲の電気の半分以上を使い、3.3V がゆれて画面がちらつき、アンプの音が消えたため（2026-12-27 ユーザーの希望）
  // LOW だけ元の音を残す。0（全部弱める）では音圧がなくなった（ユーザーの返事）。1 で元の音
  static const float LOW = 0.6f;
  static float hpc[5], hps[4]; static bool hpInit = false;
  if (!hpInit) { double b[5]; biquad(F_HIGHPASS, 200, b, 0.7071); for (int i = 0; i < 5; i++) hpc[i] = (float)b[i]; hpInit = true; }
  const float ambT = water ? AMB : 0;
  for (int i = 0; i < n; i++) {
    bgmGain_ += (bgmTarget_ - bgmGain_) * kb;
    ambG_ += (ambT - ambG_) * ka;
    ambRnd_ ^= ambRnd_ << 13; ambRnd_ ^= ambRnd_ >> 17; ambRnd_ ^= ambRnd_ << 5;
    float x = (ambRnd_ & 0xffff) / 32768.0f - 1;
    float y = amb[0] * x + amb[1] * ambS_[0] + amb[2] * ambS_[1] - amb[3] * ambS_[2] - amb[4] * ambS_[3];
    ambS_[1] = ambS_[0]; ambS_[0] = x; ambS_[3] = ambS_[2]; ambS_[2] = y;
    float m = 0.5f * (sfxBuf[i] * 0.8f + bgmBuf[i] * bgmGain_ + y * ambG_);
    const float hy = hpc[0] * m + hpc[1] * hps[0] + hpc[2] * hps[1] - hpc[3] * hps[2] - hpc[4] * hps[3];
    hps[1] = hps[0]; hps[0] = m; hps[3] = hps[2]; hps[2] = hy;
    float o = (hy + LOW * (m - hy)) * volume;
    const float a = fabsf(o);   // 上限の手前（79%）から上はなめらかにおさえ、94% より上には行かない：音がたくさん重なっても、バリッと割れない
    if (a > 26000) o = copysignf(26000 + 4800 * tanhf((a - 26000) * (1.0f / 4800)), o);
    out[i] = (int16_t)o;
  }
  clock_ = t0 + n;
}

}  // namespace kingyo
