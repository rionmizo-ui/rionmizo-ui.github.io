// canvas.cpp — canvas.h の中身。塗りの規則：ドットの中心が図形の中に入っていれば塗る（ふちのぼかしはしない）
#include "canvas.h"
#include <math.h>
#include <stdlib.h>

namespace kingyo {

Canvas::Canvas() : fb(nullptr) {
  for (int i = 0; i < MAXCLIP; i++) clipMask[i] = nullptr;
}

static inline uint32_t toRGB(pix_t p) {
#ifdef CANVAS_RGB888
  return p;
#else
  uint32_t r = (p >> 11) & 31, g = (p >> 5) & 63, b = p & 31;
  return ((r * 527 + 23) >> 6) << 16 | ((g * 259 + 33) >> 6) << 8 | ((b * 527 + 23) >> 6);
#endif
}
static inline pix_t fromRGB(uint32_t c) {
#ifdef CANVAS_RGB888
  return c & 0xffffff;
#else
  return (pix_t)(((c >> 8) & 0xf800) | ((c >> 5) & 0x07e0) | ((c >> 3) & 0x001f));
#endif
}

void Canvas::blend(int x, int y, uint32_t rgb, real a) {
  if (!clipOk(x, y)) return;
  pix_t& p = fb[y * W + x];
  if (a >= 1) { p = fromRGB(rgb); return; }
  int a8 = (int)(a * 255 + 0.5);
  if (a8 <= 0) return;
  uint32_t d = toRGB(p);
  int ia = 255 - a8;
  int r = (((rgb >> 16) & 255) * a8 + ((d >> 16) & 255) * ia + 127) / 255;
  int g = (((rgb >> 8) & 255) * a8 + ((d >> 8) & 255) * ia + 127) / 255;
  int b = ((rgb & 255) * a8 + (d & 255) * ia + 127) / 255;
  p = fromRGB((uint32_t)(r << 16 | g << 8 | b));
}

#ifndef CANVAS_RGB888
// 半透明の早見表：同じ色・同じこさなら、答えは下の色の 32/64/32 通りしかない。表を 1 回作れば、割り算なしで塗れる（答えは同じ）
// 図鑑・お知らせの前の暗幕（画面全体）と、網の目（同じ色の点が数百個）のため
struct BlendLut {
  uint32_t rgb = 0; int a8 = -1; uint32_t missRgb = 0; int missA = -1, miss = 0;
  uint16_t r[32], g[64], b[32];
  // n ドット塗る前に呼ぶ。true なら表が使える。同じ色で 128 ドットたまるまでは表を作らない（作るほうが高いので）
  bool ready(uint32_t c, int a, int n) {
    if (c == rgb && a == a8) return true;
    if (c != missRgb || a != missA) { missRgb = c; missA = a; miss = 0; }
    miss += n;
    if (miss < 128) return false;
    miss = 0; rgb = c; a8 = a;
    int ia = 255 - a, sr = ((c >> 16) & 255) * a + 127, sg = ((c >> 8) & 255) * a + 127, sb = (c & 255) * a + 127;
    for (int i = 0; i < 32; i++) {
      int v = (i * 527 + 23) >> 6;
      r[i] = (uint16_t)(((sr + v * ia) / 255 >> 3) << 11); b[i] = (uint16_t)((sb + v * ia) / 255 >> 3);
    }
    for (int i = 0; i < 64; i++) g[i] = (uint16_t)(((sg + ((i * 259 + 33) >> 6) * ia) / 255 >> 2) << 5);
    return true;
  }
  pix_t at(pix_t p) const { return (pix_t)(r[p >> 11] | g[(p >> 5) & 63] | b[p & 31]); }
};
static BlendLut lut;
#endif

// 横に n ドット、同じ色で埋める（2 ドットずつまとめて書く。1 ドットずつより速い）
static inline void fillRow(pix_t* p, int n, pix_t v) {
#ifndef CANVAS_RGB888
  if (n >= 8) {
    if ((uintptr_t)p & 2) { *p++ = v; n--; }
    typedef uint32_t __attribute__((may_alias)) u32a;
    u32a* q = (u32a*)p; const uint32_t vv = (uint32_t)v << 16 | v;
    for (int k = n >> 1; k > 0; k--) *q++ = vv;
    if (n & 1) *(pix_t*)q = v;
    return;
  }
#endif
  while (n-- > 0) *p++ = v;
}

void Canvas::fillSpan(int y, int x0, int x1, uint32_t rgb, real a) {
  if (y < 0 || y >= H) return;
  if (x0 < 0) x0 = 0;
  if (x1 > W) x1 = W;
  if (x0 >= x1) return;
  pix_t* row = fb + y * W;
  const uint8_t* mk = clipIdx >= 0 ? clipMask[clipIdx] + y * W : nullptr;
  if (a >= 1) {
    pix_t v = fromRGB(rgb);
    if (!mk) fillRow(row + x0, x1 - x0, v);
    else for (int x = x0; x < x1; x++) if (mk[x]) row[x] = v;
    return;
  }
  // blend() と同じ計算を、行の中で1回だけ準備して回す（速さのため。答えは同じ）
  int a8 = (int)(a * 255 + 0.5);
  if (a8 <= 0) return;
#ifndef CANVAS_RGB888
  if (lut.ready(rgb, a8, x1 - x0)) {
    if (!mk) { for (int x = x0; x < x1; x++) row[x] = lut.at(row[x]); }
    else for (int x = x0; x < x1; x++) if (mk[x]) row[x] = lut.at(row[x]);
    return;
  }
#endif
  int ia = 255 - a8;
  int sr = ((rgb >> 16) & 255) * a8 + 127, sg = ((rgb >> 8) & 255) * a8 + 127, sb = (rgb & 255) * a8 + 127;
  for (int x = x0; x < x1; x++) {
    if (mk && !mk[x]) continue;
    uint32_t d = toRGB(row[x]);
    int r = (sr + ((d >> 16) & 255) * ia) / 255;
    int g = (sg + ((d >> 8) & 255) * ia) / 255;
    int b = (sb + (d & 255) * ia) / 255;
    row[x] = fromRGB((uint32_t)(r << 16 | g << 8 | b));
  }
}

void Canvas::save() {
  if (nst >= MAXS) return;
  State& s = st[nst++];
  memcpy(s.m, m, sizeof(m));
  s.alpha = globalAlpha; s.fill = fill; s.ta = textAlign; s.tb = textBaseline;
  s.fpx = fontPx; s.ff = fontFace; s.fb = fontBold; s.clip = clipIdx;
}
void Canvas::restore() {
  if (nst <= 0) return;
  State& s = st[--nst];
  memcpy(m, s.m, sizeof(m));
  globalAlpha = s.alpha; fill = s.fill; textAlign = s.ta; textBaseline = s.tb;
  fontPx = s.fpx; fontFace = s.ff; fontBold = s.fb;
  // 自分より後に作った clip マスクは捨てる
  clipIdx = s.clip;
  clipUsed = clipIdx + 1;
}
void Canvas::setTransform(real a, real b, real c, real d, real e, real f) {
  m[0] = a; m[1] = b; m[2] = c; m[3] = d; m[4] = e; m[5] = f;
}
void Canvas::translate(real x, real y) {
  m[4] += m[0] * x + m[2] * y;
  m[5] += m[1] * x + m[3] * y;
}
void Canvas::scale(real x, real y) {
  m[0] *= x; m[1] *= x; m[2] *= y; m[3] *= y;
}
void Canvas::rotate(real r) {
  real c = cos(r), s = sin(r);
  real a = m[0], b = m[1], cc = m[2], d = m[3];
  m[0] = a * c + cc * s; m[1] = b * c + d * s;
  m[2] = a * -s + cc * c; m[3] = b * -s + d * c;
}

// [lo, hi) のうちドット中心が入る範囲
static inline int pixCeil(real v) {   // ceil(v - 0.5)。整数のときは計算を省く（答えは同じ）
  if (v > -1e6 && v < 1e6) { int i = (int)v; if ((real)i == v) return i; }
  return (int)ceil(v - 0.5);
}
static inline void spanOf(real a, real b, int& i0, int& i1) {
  if (a > b) { real t = a; a = b; b = t; }
  i0 = pixCeil(a);
  i1 = pixCeil(b);
}

void Canvas::clearRect(real x, real y, real w, real h) {
  // ゲームは画面全体を消すときだけ使う。黒（透明）で埋める
  (void)x; (void)y; (void)w; (void)h;
  memset(fb, 0, sizeof(pix_t) * W * H);
}

void Canvas::fillRect(real x, real y, real w, real h) {
  real a = fill.a * globalAlpha;
  if (a <= 0 || w == 0 || h == 0) return;
  if (m[1] == 0 && m[2] == 0) {
    int x0, x1, y0, y1;
    if (m[0] == 1 && m[3] == 1) {   // 平行移動だけ（いちばん多い）：かけ算を省く
      spanOf(x + m[4], x + w + m[4], x0, x1);
      spanOf(y + m[5], y + h + m[5], y0, y1);
    } else {
      spanOf(m[0] * x + m[4], m[0] * (x + w) + m[4], x0, x1);
      spanOf(m[3] * y + m[5], m[3] * (y + h) + m[5], y0, y1);
    }
    if (y0 < 0) y0 = 0;
    if (y1 > H) y1 = H;
    if (a >= 1 && clipIdx < 0) {   // 不透明・切りぬきなし（ほとんどがこれ。1 コマに数千回）：1 行ずつ fillSpan を呼ばずに直接塗る
      if (x0 < 0) x0 = 0;
      if (x1 > W) x1 = W;
      if (x0 >= x1 || y0 >= y1) return;
      const pix_t v = fromRGB(fill.rgb); const int n = x1 - x0;
      pix_t* p = fb + y0 * W + x0;
      for (int k = y1 - y0; k > 0; k--, p += W) { if (n == 1) *p = v; else fillRow(p, n, v); }
      return;
    }
    for (int yy = y0; yy < y1; yy++) fillSpan(yy, x0, x1, fill.rgb, a);
    return;
  }
  // 回転中：四隅を囲む範囲のドットを逆変換で確かめる
  real xs[4] = {x, x + w, x, x + w}, ys[4] = {y, y, y + h, y + h};
  real mnx = 1e9, mny = 1e9, mxx = -1e9, mxy = -1e9;
  for (int i = 0; i < 4; i++) {
    real X = m[0] * xs[i] + m[2] * ys[i] + m[4], Y = m[1] * xs[i] + m[3] * ys[i] + m[5];
    if (X < mnx) mnx = X; if (X > mxx) mxx = X; if (Y < mny) mny = Y; if (Y > mxy) mxy = Y;
  }
  real det = m[0] * m[3] - m[1] * m[2];
  if (det == 0) return;
  real ia = m[3] / det, ib = -m[1] / det, ic = -m[2] / det, id = m[0] / det;
  real lx0 = w < 0 ? x + w : x, lx1 = w < 0 ? x : x + w, ly0 = h < 0 ? y + h : y, ly1 = h < 0 ? y : y + h;
  for (int py = (int)floor(mny); py <= (int)ceil(mxy); py++) {
    if (py < 0 || py >= H) continue;
    for (int px = (int)floor(mnx); px <= (int)ceil(mxx); px++) {
      if (px < 0 || px >= W) continue;
      real dx = px + 0.5 - m[4], dy = py + 0.5 - m[5];
      real lx = ia * dx + ic * dy, ly = ib * dx + id * dy;
      if (lx >= lx0 && lx < lx1 && ly >= ly0 && ly < ly1) blend(px, py, fill.rgb, a);
    }
  }
}

void Canvas::rect(real x, real y, real w, real h) {
  if (npath >= MAXPATH) return;
  PathShape& p = path[npath++];
  p.kind = 0; p.a = x; p.b = y; p.c = w; p.d = h; memcpy(p.m, m, sizeof(m));
}
void Canvas::arc(real cx, real cy, real r) {
  if (npath >= MAXPATH) return;
  PathShape& p = path[npath++];
  p.kind = 1; p.a = cx; p.b = cy; p.c = r; p.d = 0; memcpy(p.m, m, sizeof(m));
}

void Canvas::clip() {
  int idx = clipUsed;
  if (idx >= MAXCLIP) idx = MAXCLIP - 1;
  if (!clipMask[idx]) clipMask[idx] = (uint8_t*)malloc(W * H);
  if (!clipMask[idx]) return;   // メモリが足りない：切りぬかずに描く（落ちるよりよい）
  uint8_t* mk = clipMask[idx];
  memset(mk, 0, W * H);
  for (int i = 0; i < npath; i++) {
    PathShape& p = path[i];
    const real* t = p.m;
    if (p.kind == 0) {
      int x0, x1, y0, y1;
      spanOf(t[0] * p.a + t[4], t[0] * (p.a + p.c) + t[4], x0, x1);
      spanOf(t[3] * p.b + t[5], t[3] * (p.b + p.d) + t[5], y0, y1);
      for (int y = y0 < 0 ? 0 : y0; y < y1 && y < H; y++)
        for (int x = x0 < 0 ? 0 : x0; x < x1 && x < W; x++) mk[y * W + x] = 1;
    } else {
      real cx = t[0] * p.a + t[2] * p.b + t[4], cy = t[1] * p.a + t[3] * p.b + t[5];
      real r = p.c * sqrt(fabs(t[0] * t[3] - t[1] * t[2]));
      int y0 = (int)floor(cy - r - 1), y1 = (int)ceil(cy + r + 1);
      int x0 = (int)floor(cx - r - 1), x1 = (int)ceil(cx + r + 1);
      for (int y = y0 < 0 ? 0 : y0; y <= y1 && y < H; y++)
        for (int x = x0 < 0 ? 0 : x0; x <= x1 && x < W; x++) {
          real dx = x + 0.5 - cx, dy = y + 0.5 - cy;
          if (dx * dx + dy * dy <= r * r) mk[y * W + x] = 1;
        }
    }
  }
  // いまの clip との重なり
  if (clipIdx >= 0 && clipIdx != idx) {
    uint8_t* old = clipMask[clipIdx];
    for (int i = 0; i < W * H; i++) mk[i] &= old[i];
  }
  clipIdx = idx;
  clipUsed = idx + 1;
}

void Canvas::drawImage(const Image& img, real sx, real sy, real sw, real sh, real dx, real dy, real dw, real dh) {
  if (sw <= 0 || sh <= 0 || dw == 0 || dh == 0) return;
  // 画面上の範囲
  real xs[4] = {dx, dx + dw, dx, dx + dw}, ys[4] = {dy, dy, dy + dh, dy + dh};
  real mnx = 1e9, mny = 1e9, mxx = -1e9, mxy = -1e9;
  for (int i = 0; i < 4; i++) {
    real X = m[0] * xs[i] + m[2] * ys[i] + m[4], Y = m[1] * xs[i] + m[3] * ys[i] + m[5];
    if (X < mnx) mnx = X; if (X > mxx) mxx = X; if (Y < mny) mny = Y; if (Y > mxy) mxy = Y;
  }
  real det = m[0] * m[3] - m[1] * m[2];
  if (det == 0) return;
  real ia = m[3] / det, ib = -m[1] / det, ic = -m[2] / det, id = m[0] / det;
  int px0 = (int)floor(mnx), px1 = (int)ceil(mxx), py0 = (int)floor(mny), py1 = (int)ceil(mxy);
  if (px0 < 0) px0 = 0;
  if (py0 < 0) py0 = 0;
  if (px1 > W - 1) px1 = W - 1;
  if (py1 > H - 1) py1 = H - 1;
  real ga = globalAlpha;
  if (m[1] == 0 && m[2] == 0) {   // 回転なし（ほとんどの場合）：横の対応は 1 回だけ計算する。はっきりした点は直接塗る（答えは下と同じ。速さのため）
    int16_t ix[W];
    for (int px = px0; px <= px1; px++) { real u = (ia * (px + 0.5 - m[4]) - dx) / dw; int i = u < 0 || u >= 1 ? -1 : (int)floor(sx + u * sw); ix[px] = i >= img.w ? -1 : i; }
    for (int py = py0; py <= py1; py++) {
      real v = (id * (py + 0.5 - m[5]) - dy) / dh; if (v < 0 || v >= 1) continue;
      int iy = (int)floor(sy + v * sh); if (iy < 0 || iy >= img.h) continue;
      const uint32_t* src = img.px + iy * img.w; pix_t* row = fb + py * W;
      for (int px = px0; px <= px1; px++) {
        if (ix[px] < 0) continue;
        uint32_t c = src[ix[px]]; int aa = c >> 24;
        if (aa == 255 && ga >= 1) { if (clipOk(px, py)) row[px] = fromRGB(c & 0xffffff); }
        else if (aa) blend(px, py, c & 0xffffff, ga * aa / 255.0);
      }
    }
    return;
  }
  for (int py = py0; py <= py1; py++) {
    for (int px = px0; px <= px1; px++) {
      real qx = px + 0.5 - m[4], qy = py + 0.5 - m[5];
      real lx = ia * qx + ic * qy, ly = ib * qx + id * qy;   // ローカル座標
      real u = (lx - dx) / dw, v = (ly - dy) / dh;
      if (u < 0 || v < 0 || u >= 1 || v >= 1) continue;
      int ix = (int)floor(sx + u * sw), iy = (int)floor(sy + v * sh);
      if (ix < 0 || iy < 0 || ix >= img.w || iy >= img.h) continue;
      uint32_t c = img.px[iy * img.w + ix];
      int aa = c >> 24;
      if (!aa) continue;
      blend(px, py, c & 0xffffff, ga * aa / 255.0);
    }
  }
}

void Canvas::copyFrom(const pix_t* src, int tx, int ty) {
  if (tx || ty) {
    const int x0 = tx > 0 ? tx : 0, n = W - abs(tx); if (n <= 0) return;
    for (int y = ty > 0 ? ty : 0; y < H && y - ty < H; y++) memcpy(fb + y * W + x0, src + (y - ty) * W + x0 - tx, sizeof(pix_t) * n);
    return;
  }
  if (clipIdx < 0) { memcpy(fb, src, sizeof(pix_t) * W * H); return; }
  const uint8_t* mk = clipMask[clipIdx];
  for (int i = 0; i < W * H; i++) if (mk[i]) fb[i] = src[i];
}

real Canvas::measureText(const char* s) {
  if (!text) return 0;
  return text->measure(s, fontPx, fontFace, fontBold);
}
void Canvas::fillText(const char* s, real x, real y) {
  if (!text) return;
  real w = text->measure(s, fontPx, fontFace, fontBold);
  if (textAlign == TA_CENTER) x -= w / 2;
  else if (textAlign == TA_RIGHT) x -= w;
  // y はベースライン。上端へ（ascent ≒ 0.88em、middle は 0.5em 下げる）
  real asc = fontPx * 0.88;
  if (textBaseline == TB_MIDDLE) y += fontPx * 0.35;
  else if (textBaseline == TB_TOP) y += asc;
  else if (textBaseline == TB_BOTTOM) y -= fontPx * 0.12;
  text->draw(*this, s, x, y - asc, fontPx, fontFace, fontBold);
}

}  // namespace kingyo
