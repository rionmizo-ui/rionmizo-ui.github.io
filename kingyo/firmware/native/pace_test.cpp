// pace_test.cpp — src/pace.h（描く間隔の決め方）を、作りものの仕事時間で確かめる
//   g++ -std=c++20 -O1 -Isrc native/pace_test.cpp -o /tmp/pace_test && /tmp/pace_test
#include "pace.h"
#include <math.h>
#include <stdio.h>
#include <functional>
#include <vector>
using namespace kingyo;
static int fails = 0;
struct Res { double fps, worst, sd; int level, changes; };
// main.cpp の loop と同じ形。upd＝更新 1 回、drw(秒)＝描画＋転送（マイクロ秒）
static Res run(double sec, uint32_t upd, std::function<uint32_t(double)> drw, uint32_t t0 = 0) {
  Pace p; uint32_t t = t0, last = 0, acc = 0, prev = 0; bool has = false; std::vector<double> gap; int ch = 0, lv = 0; double el = 0;
  while (el < sec) {
    uint32_t a = t;
    if (has && t - last < 1000000 / 48 && !p.due(t)) { t += 1000; el += (t - a) / 1e6; continue; }
    has = true; last = t; t += upd; acc += upd;
    if (p.due(last)) {
      uint32_t s = last; p.begin(s); if (prev && el > sec * 0.4) gap.push_back((s - prev) / 1000.0); prev = s;
      uint32_t d = drw(el); t += d; acc += d; p.end(t, acc); acc = 0; if (p.level != lv) { ch++; lv = p.level; }
    } else t += 1000;
    el += (t - a) / 1e6;
  }
  double sum = 0, w = 0, v = 0; for (double g : gap) { sum += g; w = fmax(w, g); } double m = sum / gap.size(); for (double g : gap) v += (g - m) * (g - m);
  return {1000 / m, w, sqrt(v / gap.size()), p.fps(), ch};
}
static void want(const char* n, Res r, double lo, double hi, int maxCh) {
  bool ok = r.fps >= lo && r.fps <= hi && r.changes <= maxCh; if (!ok) fails++;
  printf("%s %-34s fps=%.1f 目標=%d 最長=%.0fms ばらつき=%.1fms 切りかえ=%d\n", ok ? "OK" : "NG", n, r.fps, r.level, r.worst, r.sd, r.changes);
}
int main() {
  auto c = [](uint32_t us) { return [us](double) { return us; }; };
  want("軽い 17ms", run(20, 1500, c(14000)), 23.5, 24.5, 0);
  want("記録の中くらい 27ms", run(20, 1500, c(24000)), 23.5, 24.5, 0);
  want("記録でいちばん重い 33ms", run(20, 1500, c(30000)), 23.5, 24.5, 0);
  want("重い 42ms → 20", run(20, 1500, c(39000)), 19, 20.5, 2);
  want("60ms → 15", run(20, 1500, c(57000)), 14, 15.5, 3);
  want("とても重い 200ms", run(20, 1500, c(200000)), 4, 6.5, 6);
  want("1 回だけ 120ms（3 秒ごと）", run(30, 1500, [](double t) { return fmod(t, 3) < 0.03 ? 120000u : 22000u; }), 23, 24.5, 0);
  want("境目 35〜40ms を行き来", run(60, 1500, [](double t) { return (uint32_t)(34500 + 2500 * sin(t * 2)); }), 19, 24.5, 2);
  want("重い 5 秒のあと軽い → 24 に戻る", run(30, 1500, [](double t) { return t < 5 ? 50000u : 15000u; }), 23.5, 24.5, 6);
  want("時計が一周する", run(20, 1500, c(14000), 0xffffffffu - 8000000u), 23.5, 24.5, 0);
  puts(fails ? "NG" : "ALL OK"); return fails ? 1 : 0;
}
