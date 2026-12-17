// jsmath.h — JS の Math と数のふるまいを C++ でまねる小道具（sprites.js / main.js の移植用）
#pragma once
#include <math.h>
#include <stdint.h>
#include "real.h"

namespace kingyo {

static const double JS_PI = 3.141592653589793;
static const double JS_TAU = 6.283185307179586;

// Math.round（.5 は +∞ 方向）
inline real jround(real x) { return floor(x + 0.5); }
inline int iround(real x) { return (int)floor(x + 0.5); }
// ToInt32（x|0）/ ToUint32（x>>>0）
inline int32_t toInt32(double x) {
  if (!(x == x) || x == INFINITY || x == -INFINITY) return 0;
  double t = trunc(x);
  double m = fmod(t, 4294967296.0);
  if (m < 0) m += 4294967296.0;
  uint32_t u = (uint32_t)m;
  return (int32_t)u;
}
inline uint32_t toUint32(double x) { return (uint32_t)toInt32(x); }
#ifdef KINGYO_FLOAT
// 本体用：float のまま整数にする（double に直すとソフト計算で遅い）。範囲内なら JS の x|0 と同じ
inline int32_t toInt32(float x) {
  if (x > -2147483648.0f && x < 2147483648.0f) return (int32_t)x;
  return toInt32((double)x);
}
inline int32_t toInt32(int x) { return x; }
#endif
inline real jmax(real a, real b) { return a > b ? a : b; }
inline real jmin(real a, real b) { return a < b ? a : b; }
inline real jclamp(real v, real a, real b) { return jmax(a, jmin(b, v)); }
inline real jsign(real v) { return v > 0 ? 1 : v < 0 ? -1 : v; }
// JS の % （符号は左側に従う。fmod と同じ）
inline real jmod(real a, real b) { return fmod(a, b); }
inline bool truthy(real v) { return v != 0 && v == v; }

// sprites.js の hash(a, b)（JS の倍精度の掛け算をそのまま再現）
inline double jhash(double a, double b) {
  int32_t h = toInt32(a * 374761393.0 + b * 668265263.0);
  int32_t t = h ^ (int32_t)((uint32_t)h >> 13);
  int32_t h2 = toInt32((double)t * 1274126177.0);
  uint32_t r = (uint32_t)(h2 ^ (int32_t)((uint32_t)h2 >> 16));
  return (double)r / 4294967296.0;
}

}  // namespace kingyo
