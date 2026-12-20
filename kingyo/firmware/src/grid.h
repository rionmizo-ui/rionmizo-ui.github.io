// grid.h — sprites.js の Grid（ローカル座標のドット集合）と、縮小・回転・描画（minify / xform / blit）
#pragma once
#include "real.h"
#include <stdint.h>
#include <math.h>
#include <vector>
#include "canvas.h"
#include "jsmath.h"

namespace kingyo {

// 色：0xAARRGGBB。0 = 塗らない（JS の null）
typedef uint32_t Col;
constexpr Col C(uint32_t rgb) { return 0xFF000000u | rgb; }
inline Col CA(int r, int g, int b, real a) { int a8 = (int)floor(a * 255 + 0.5); if (a8 < 1) a8 = 1; return (Col)a8 << 24 | (Col)(r & 255) << 16 | (Col)(g & 255) << 8 | (Col)(b & 255); }
inline Paint paintOf(Col c) { return Paint{c & 0xffffff, (c >> 24) == 255 ? 1.f : (float)((c >> 24) / 255.0)}; }

static const Col O_ = C(0x1d4d4a);   // 濃い縁（sprites.js の O）
static const Col OL_DEFAULT = 0;     // stamp の輪郭：省略（O_）
static const Col OL_NONE = 1;        // stamp の輪郭：false（付けない）

extern bool gSoftOutline;   // やわらかい輪郭を使うか（JS と比べるテストでは false）

struct Grid {
  int w, h, ox, oy;
  Col* c;
  // 縮小用の情報（sprites.js の g.K / g.keep / g.keepSep）
  Col K = 0; Col keep[2] = {0, 0}; int nkeep = 0; Col keepSep = 0;
  // キャッシュ
  struct Mini { int s20; Grid* g; };
  std::vector<Mini> mini;
  Grid* up = nullptr;
  struct Xf { int rq, s20; uint8_t mf; real offx, offy; Grid* g; };
  std::vector<Xf> xf;
  bool hasBB = false; int bb[4];
  // やわらかい輪郭：soft が 0 でなければ、描くときに外側の soft 色の縁を「となりの体の色を濃くした色」に変えた写し（softG）で描く
  Col soft = 0; Grid* softG = nullptr;

  Grid(int w_, int h_, int ox_, int oy_);
  static size_t liveBytes;   // いま生きている Grid の画素の合計バイト（キャッシュの上限に使う）
  static size_t derivedBytes;   // そのうち mini・up・xf（縮小・拡大・回転の写し）の分。上限をこえたら blit の頭で全部捨てる
  bool derivedListed = false;   // 写しを持っている Grid の一覧に入っているか
  ~Grid();
  Grid(const Grid&) = delete;
  Grid& operator=(const Grid&) = delete;
  void clearCaches();

  inline Col get(int x, int y) const {
    x += ox; y += oy;
    if (x < 0 || y < 0 || x >= w || y >= h) return 0;
    return c[y * w + x];
  }
  // JS の get にそのまま小数を渡したとき（配列の外 → null）
  inline Col getd(real x, real y) const {
    if (x != floor(x) || y != floor(y)) return 0;
    return get((int)x, (int)y);
  }
  inline void set(real x, real y, Col col) {
    int X = (int)floor(x) + ox, Y = (int)floor(y) + oy;
    if (X < 0 || Y < 0 || X >= w || Y >= h) return;
    c[Y * w + X] = col;
  }
  inline void seti(int x, int y, Col col) {
    x += ox; y += oy;
    if (x < 0 || y < 0 || x >= w || y >= h) return;
    c[y * w + x] = col;
  }
  // fn(x,y) が色を返すセルを塗り、外周（4近傍）に輪郭。box=[x0,y0,x1,y1]（両端含む）
  template <class F> void stamp(F fn, Col outline = OL_DEFAULT, const real* box = nullptr);
  int keepIndex(Col col) const { for (int i = 0; i < nkeep; i++) if (keep[i] == col) return i; return -1; }
};

// ASCII アート → Grid。legend は文字→色の表（256 個）
Grid* art(const char* const* rows, int nrows, const Col* legend256);
Grid* minify(Grid* g, real s);
Grid* scale2x(const Grid* g);
const int* bbox(Grid* g);
Grid* crop(const Grid* g, const int* bb);
Grid* xform(Grid* g, int rq, int s20, bool mirror, bool flip, real offx, real offy);

struct BlitOpt {
  real scale = 1, rot = 0; bool mirror = false, flip = false; real offx = 0, offy = 0;
};
void blit(Canvas& ctx, Grid* g, real cx, real cy, const BlitOpt& o = BlitOpt());
// rect(ctx,x,y,w,h,c)：fillStyle を c にして fillRect(x|0, y|0, w, h)
inline void rectc(Canvas& ctx, real x, real y, real w, real h, Col c) {
  ctx.setFill(paintOf(c));
  ctx.fillRect((real)toInt32(x), (real)toInt32(y), w, h);
}
inline void rectp(Canvas& ctx, real x, real y, real w, real h, Paint p) {
  ctx.setFill(p);
  ctx.fillRect((real)toInt32(x), (real)toInt32(y), w, h);
}

template <class F> void Grid::stamp(F fn, Col outline, const real* box) {
  int X0 = 0, Y0 = 0, X1 = w - 1, Y1 = h - 1;
  if (box) {
    X0 = (int)floor(box[0]) + ox; if (X0 < 0) X0 = 0;
    Y0 = (int)floor(box[1]) + oy; if (Y0 < 0) Y0 = 0;
    X1 = (int)ceil(box[2]) + ox; if (X1 > w - 1) X1 = w - 1;
    Y1 = (int)ceil(box[3]) + oy; if (Y1 > h - 1) Y1 = h - 1;
  }
  int mw = X1 - X0 + 3, mh = Y1 - Y0 + 3;
  if (mw <= 2 || mh <= 2) return;
  std::vector<Col> mask((size_t)mw * mh, 0);
  for (int y = Y0; y <= Y1; y++)
    for (int x = X0; x <= X1; x++) mask[(y - Y0 + 1) * mw + (x - X0 + 1)] = fn(x - ox, y - oy);
  if (outline != OL_NONE) {
    Col oc = outline ? outline : O_;
    for (int y = 0; y < mh; y++)
      for (int x = 0; x < mw; x++) {
        int i = y * mw + x;
        if (mask[i]) continue;
        if ((x > 0 && mask[i - 1]) || (x < mw - 1 && mask[i + 1]) || (y > 0 && mask[i - mw]) || (y < mh - 1 && mask[i + mw])) {
          int gx = x + X0 - 1, gy = y + Y0 - 1;
          if (gx >= 0 && gy >= 0 && gx < w && gy < h) c[gy * w + gx] = oc;
        }
      }
  }
  for (int y = 1; y < mh - 1; y++)
    for (int x = 1; x < mw - 1; x++) {
      int i = y * mw + x;
      if (mask[i]) c[(y + Y0 - 1) * w + (x + X0 - 1)] = mask[i];
    }
}

}  // namespace kingyo
