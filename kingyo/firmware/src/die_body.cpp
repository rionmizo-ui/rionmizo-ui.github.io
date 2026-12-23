// die_body.cpp — 死に際の体（sprites.js の buildSkeleton）
#include "spr.h"
#include "sprites.h"
#include <map>
#include <string>

namespace kingyo {

// ---- 骨になった（sprites.js 1598行） ----
Grid* buildSkeleton(Grid* g, const Opts& o, real ph, const Stage& S, const real* splitExt) {
  const Col BN = C(0xf4ecd8), BS = C(0xd4c8a8), K = O;
  real cx = S.cx, ry = S.ry;
  int skx = (int)R(cx + S.rx - 8);
  if (!splitExt) {
    real box[4] = {S.tb - S.tl - 1, -S.tl, S.tb + 1, S.tl};
    g->stamp([&](int x, int y) -> Col {
      real d = S.tb - x; if (d < 0 || d > S.tl - 1) return 0;
      for (int r = -3; r <= 3; r++) if (y == R(r * d * 0.34 + r * 0.3 + 0.5) - (r < 0 ? 1 : 0)) return fmod(d, 2) != 0 ? BN : BS;
      return 0;
    }, K, box);
  }
  real x0s = !splitExt ? S.tb : S.tb - *splitExt;
  for (real x = x0s; x <= skx - 7; x++) { g->set(x, 0, BN); g->set(x, 1, fmod(x, 2) != 0 ? BS : BN); g->set(x, -1, K); g->set(x, 2, K); }
  for (real v = S.tb + 1; v <= skx - 8; v += 3) { g->set(v, -1, BS); g->set(v, 2, BS); }
  int n = 0;
  for (int rx = skx - 9; rx > S.tb + 3; rx -= 3) {
    int hgt = std::max(2, (int)R(ry * 0.8) - n);
    for (int k = 1; k <= hgt; k++) {
      int cxx = rx + (int)R(sin((real)k / hgt * 1.4) * 2);
      g->set(cxx, -1 - k, BN); g->set(cxx + 1, -1 - k, K);
      g->set(cxx, 2 + k, BN); g->set(cxx + 1, 2 + k, K);
    }
    n++;
  }
  for (int k2 = 1; k2 <= 5; k2++) g->set(cx - 2 - k2, -R(ry) - (k2 & 1), BS);
  real hr = ry * 0.8;
  { real box[4] = {(real)skx - 10, -hr - 2, (real)skx + 11, hr + 2};
    g->stamp([&](int x, int y) -> Col {
      real px = x + 0.5, py = y + 0.5;
      if ((px - skx) * (px - skx) / 64 + py * py / (hr * hr) <= 1) return py > 3 ? BS : BN;
      if (x >= skx + 6 && x <= skx + 9 && y >= 1 && y <= 3) return BN;
      return 0;
    }, K, box); }
  Eyes E = eyeCenters(S, o); real er = std::min(2.7, hr * 0.38); int ey = (int)R(-hr * 0.35);
  real ex = std::min(E.ex1 - 1, (real)skx + 3);
  for (int yy = ey - 3; yy <= ey + 2; yy++) for (real xx = ex - 3; xx <= ex + 2; xx++) {
    real dx = xx + 0.5 - ex, dy = yy + 0.5 - ey;
    if (dx * dx + dy * dy <= er * er) g->set(xx, yy, C(0x2a3a38));
  }
  const int JAW[7][2] = {{skx + 2, 4}, {skx + 3, 4}, {skx + 4, 3}, {skx + 5, 3}, {skx + 6, 3}, {skx + 7, 3}, {skx + 8, 3}};
  for (auto& j : JAW) g->set(j[0], j[1], K);
  g->set(skx + 6, 2, BN); g->set(skx + 8, 2, BN);
  g->set(skx - 4, 5, K); g->set(skx - 3, 5, K);
  return g;
}


}  // namespace kingyo
