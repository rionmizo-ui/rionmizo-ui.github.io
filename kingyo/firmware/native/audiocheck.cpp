// audiocheck.cpp — 本体の最大音量で遊び続け、音の大きさ・割れ・重なり・同じ音の連打・取りこぼしを測る（パソコン用）
// 使い方: ./audiocheck [種] [回数] [1 回の秒数]
//   前の loadcheck は音量 100 で測っていたので、割れても見つからなかった。ここでは本体と同じ 9000／17000／26000 で測る
#define private public
#include "../src/audio.h"
#include "../src/game.h"
#undef private
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <algorithm>
#include <map>
#include <string>
using namespace kingyo;
int main(int n, char** v) {
  int seed = n > 1 ? atoi(v[1]) : 1, runs = n > 2 ? atoi(v[2]) : 20; double sec = n > 3 ? atof(v[3]) : 200;
  const int VOL = 26000; int16_t b[256]; long total = 0, hard = 0, loud = 0, flat = 0; int peak = 0, voicesMax = 0, sfxMax = 0; double jump = 0; int prev = 0; long hist[12] = {0}; std::map<std::string, int> at;
  for (int r = 0; r < runs; r++) {
    seedRandom(seed + r); uint32_t x = (seed + r) * 2654435761u | 1; auto rr = [&] { x ^= x << 13; x ^= x >> 17; x ^= x << 5; return (x >> 8) / 16777216.0; };
    Game* g = new Game(); g->g->fishNo = 10; double next = 0.5, au = 0; const bool mash = r % 3 == 2;
    for (double t = 0; t < sec; t += 1 / 48.0) {
      if (t > next) { next = t + (mash ? 0.08 + rr() * 0.3 : 0.5 + rr() * 2.5); if (g->mode == M_DEAD) g->press(B_NET); else if (g->ev && g->evT0 > 0 && !g->evResult && rr() < 0.7) g->press(g->evNeed); else g->press((Button)(int)(rr() * (g->mode == M_PLAY ? 3 : 4))); }
      g->frame(1 / 48.0); au += Audio::SR / 48.0;
      while (au >= 256) {
        au -= 256; audio.render(b, 256, VOL); int mx = 0, sfx = 0, all = 0; for (auto& q : audio.v_) if (q.live) { all++; sfx += q.bus == BUS_SFX && (int32_t)(audio.clock_ - q.start) >= 0; }
        voicesMax = std::max(voicesMax, all); sfxMax = std::max(sfxMax, sfx);
        for (int i = 0; i < 256; i++) { int a = abs(b[i]); mx = std::max(mx, a); hard += a >= 32760; flat += a >= 32760 && b[i] == prev; jump = std::max(jump, fabs((double)b[i] - prev)); prev = b[i]; total++; hist[std::min(11, a / 3000)]++; }
        if (mx >= 32760) { loud++; char k[64]; snprintf(k, 64, "mode%d busy%d ev%d vis%d", g->mode, g->busy, g->ev ? g->evKind : -1, g->hasVis ? g->vis.kind : -1); at[k]++; }
        peak = std::max(peak, mx);
      }
    }
    delete g->g; delete g;
  }
  printf("種 %d：%.0f 秒ぶん  最大 %d（上限 32767） 割れた点 %ld  割れたかたまり %ld  声の最大 %d（効果音だけ %d） 段差の最大 %.0f\n", seed, total / 22050.0, peak, hard, loud, voicesMax, sfxMax, jump);
  printf("  大きさの分布(3000 きざみ %%)："); for (long h : hist) printf(" %.3f", 100.0 * h / total); puts("");
  for (auto& a : at) printf("  割れた場面 %s %d\n", a.first.c_str(), a.second);
  return hard ? 1 : 0;
}
