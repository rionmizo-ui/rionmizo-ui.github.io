// soundlog.cpp — ゲームの中で「いつ、どの音が鳴ったか」を標準エラーに書き出す（パソコン用。ゲーム側は変えない）
// cardshot／visitshot と一緒にリンクする：
//   g++ … native/cardshot.cpp native/soundlog.cpp src の .o -Wl,--wrap=_ZN6kingyo5Audio4playEPKc,--wrap=_ZN6kingyo5Audio4toneEddNS_4WaveEdddNS_3BusE,--wrap=_ZN6kingyo5Audio10noiseBurstEddd,--wrap=_ZN6kingyo4Game6updateEd
//   出力の 1 行：snd 秒（撮り始めから） 音の名前
#include "../src/game.h"
#include "../src/audio.h"
#include <stdio.h>
using namespace kingyo;
static double t = 0;
extern "C" {
void soundMark() { t = 0; fprintf(stderr, "snd 0.00 __start\n"); }
void __real__ZN6kingyo5Audio4playEPKc(Audio*, const char*);
void __wrap__ZN6kingyo5Audio4playEPKc(Audio* a, const char* n) { fprintf(stderr, "snd %.2f %s\n", t, n); __real__ZN6kingyo5Audio4playEPKc(a, n); }
void __real__ZN6kingyo5Audio4toneEddNS_4WaveEdddNS_3BusE(Audio*, double, double, Wave, double, double, double, Bus);
void __wrap__ZN6kingyo5Audio4toneEddNS_4WaveEdddNS_3BusE(Audio* a, double f, double d, Wave w, double v, double wh, double sl, Bus b) { fprintf(stderr, "snd %.2f tone%.0f\n", t, f); __real__ZN6kingyo5Audio4toneEddNS_4WaveEdddNS_3BusE(a, f, d, w, v, wh, sl, b); }
void __real__ZN6kingyo5Audio10noiseBurstEddd(Audio*, double, double, double);
void __wrap__ZN6kingyo5Audio10noiseBurstEddd(Audio* a, double d, double f, double v) { fprintf(stderr, "snd %.2f noise%.0f\n", t, f); __real__ZN6kingyo5Audio10noiseBurstEddd(a, d, f, v); }
void __real__ZN6kingyo4Game6updateEd(Game*, double);
void __wrap__ZN6kingyo4Game6updateEd(Game* g, double dt) { __real__ZN6kingyo4Game6updateEd(g, dt); t += dt; }
}
