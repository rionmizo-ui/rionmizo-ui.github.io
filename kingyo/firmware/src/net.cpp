// net.cpp — sprites.js の金魚すくいの網（drawNetBack / drawNetFront、3729〜3888行）
// drawNetBack → 中身（魚など）→ drawNetFront の順に描くと、中身が網に入って見える。
//
// 速さのため計算は単精度（float）。ESP32-S3 の FPU は float だけで、real の sin や sqrt は
// ソフトで1回数µsかかる（網1コマで sin 約1万回・水の判定 約1万ドット）。
// そのため JS と数ドットずれることがある（ずれ方は native/scenes.txt の網の場面で確かめる）。
#include "spr.h"
#include "sprites.h"
#include <string.h>

namespace kingyo {

typedef float nf;
static const nf NET_RX = 23.f, NET_S = 6.f / 23.f, PI_F = 3.14159265358979f, PI2_F = 6.28318530717959f;
static const Col NET_RIM = C(0x3f86d6), NET_RIM_D = C(0x2c5f9e), NET_RIM_L = C(0xa8dcff);

namespace {
inline int RI(nf v) { return (int)floorf(v + 0.5f); }   // Math.round
struct N {
  nf sag, tilt; bool wet, drip; nf c, s, D, handle;
  nf A, B;      // t*2.6 と t*2.1 を 2π で割った余り（t が大きくても float の sin が狂わないように）
  real t;
  nf rx, k;     // 輪の半径と、いつもの網（23）の何倍か ÷1.5（1 以上。もとの刻みは 1 ドットの約半分なので、1.5 倍までは同じ刻みで足りる）
};
N netOpts(const NetOpt& o) {
  N n;
  real sag = std::isfinite(o.sag) ? o.sag : 0.45; sag = jmax(0, jmin(1, sag));
  real tilt = std::isfinite(o.tilt) ? o.tilt : 0; tilt = jmax(-1.5, jmin(1.5, tilt));
  n.t = std::isfinite(o.t) ? o.t : 0;
  n.sag = (nf)sag; n.tilt = (nf)tilt; n.wet = o.wet; n.drip = o.drip;
  n.c = cosf(n.tilt); n.s = sinf(n.tilt); n.rx = o.rx > 0 ? (nf)o.rx : NET_RX; n.k = fmaxf(1.f, n.rx / NET_RX); n.D = o.deep > 0 ? (nf)o.deep : 17.f + 12.f * n.sag; n.k = fmaxf(1.f, fmaxf(n.k, n.D / 29.f) / 1.5f); n.handle = o.handle ? (nf)o.handle : 290.f;
  n.A = (nf)fmod(n.t * 2.6, 2 * JS_PI); n.B = (nf)fmod(n.t * 2.1, 2 * JS_PI);
  return n;
}
inline nf netR(nf v, const N& n) { nf b = sqrtf(fmaxf(0.f, 1.f - v * v)); return n.rx * b * (1.f + 0.1f * n.sag * sinf(PI_F * v)); }
// sin の早見表（1024 等分＋直線つなぎ）。ずれは 0.00001 以下＝網の大きさで 0.0003 ドット。網 1 コマで sin を約 1 万回呼ぶため
struct SinTab { nf v[1026]; SinTab() { for (int i = 0; i < 1026; i++) v[i] = sinf(i * (PI2_F / 1024.f)); } };
static const SinTab ST;   // 関数の中に置くと、呼ぶたびに「作ったか」の確認が入って遅い
inline nf fsin(nf a) {
  nf q = a * (1024.f / PI2_F); int i = (int)q; if (q < i) i--;
  nf f = q - i; i &= 1023;
  return ST.v[i] + (ST.v[i + 1] - ST.v[i]) * f;
}
inline nf fcos(nf a) { return fsin(a + PI_F / 2); }
inline void netPtR(nf th, nf v, nf r, const N& n, nf& px, nf& py) {   // r = netR(v, n)
  nf a = th + 0.12f * fsin(n.A + v * 3.2f + th) * v;
  px = r * fcos(a); py = n.D * v + NET_S * r * fsin(a) + 0.7f * v * fsin(n.B + th * 2.f);
}
inline void netPt(nf th, nf v, const N& n, nf& px, nf& py) { netPtR(th, v, netR(v, n), n, px, py); }
inline void netTo(nf x, nf y, const N& n, nf lx, nf ly, nf& qx, nf& qy) {
  qx = x + lx * n.c - ly * n.s; qy = y + lx * n.s + ly * n.c;
}
// sin(th) > 0 か（th は -1.6..約8.4 なので、割り算（fmodf）は使わず 1 周ぶん足すか引くだけ）
inline bool upper(nf r) { if (r >= PI2_F) r -= PI2_F; else if (r < 0) r += PI2_F; return r > 0.f && r < PI_F; }
// 点の重なりを1回にする（JS の seen{}）。(x,y) のまわり 192×192 だけ見る（大網でも足りる大きさ）。外は毎回描く（起きない）
struct Seen {
  static uint8_t m[192 * 192 / 8]; int ox, oy;   // 一度に 1 つだけ使う
  Seen(int x, int y) : ox(x - 96), oy(y - 48) { memset(m, 0, sizeof m); }
  bool add(int x, int y) {
    int i = x - ox, j = y - oy;
    if (i < 0 || j < 0 || i >= 192 || j >= 192) return true;
    int k = j * 192 + i; if (m[k >> 3] & (1 << (k & 7))) return false;
    m[k >> 3] |= 1 << (k & 7); return true;
  }
};
uint8_t Seen::m[192 * 192 / 8];
struct Pts {
  std::vector<int16_t> v;
  void push(int x, int y) { v.push_back((int16_t)x); v.push_back((int16_t)y); }
};
void plot(Canvas& ctx, const Pts& p, Paint col) {
  int tx, ty;
  if (ctx.intOffset(tx, ty)) {   // ずらすだけの時は四角の計算を省いて直接塗る（答えは同じ）
    real a = col.a * ctx.globalAlpha;
    if (a > 0) for (size_t i = 0; i < p.v.size(); i += 2) ctx.hspan(p.v[i + 1] + ty, p.v[i] + tx, p.v[i] + tx + 1, col.rgb, a);
    return;
  }
  ctx.setFill(col);
  for (size_t i = 0; i < p.v.size(); i += 2) ctx.fillRect(p.v[i], p.v[i + 1], 1, 1);
}
// JS の for (v = a; v <= b; v += d) の回数（real で数えて、毎回同じ）
int steps(real a, real b, real d) { int k = 0; for (real v = a; v <= b; v += d) k++; return k; }

void netMesh(nf x, nf y, const N& n, bool front, Pts& out) {
  Seen seen((int)x, (int)y);
  const int K = 9;
  static const int NV = steps(0.04, 0.985, 0.012), NT = steps(0, JS_PI * 2 - 1e-12, 0.03);
  nf px, py, qx, qy;
  const nf M = n.k; const int nv = (int)(NV * M), nt = (int)(NT * M); const nf dv = 0.012f / M, dt = 0.03f / M;
  static nf rv[96 * 6]; for (int iv = 0; iv < nv && iv < 576; iv++) rv[iv] = netR(0.04f + iv * dv, n);   // 深さごとの半径は 18 本の糸で同じ
  for (int j = 0; j < K; j++) for (int sg = -1; sg <= 1; sg += 2) {
    nf th0 = (nf)j / K * PI2_F;
    for (int iv = 0; iv < nv && iv < 576; iv++) {
      nf v = 0.04f + iv * dv;
      nf th = th0 + sg * 1.6f * v;
      if (upper(th) != front) continue;
      netPtR(th, v, rv[iv], n, px, py); netTo(x, y, n, px, py, qx, qy);
      int ix = RI(qx), iy = RI(qy);
      if (seen.add(ix, iy)) out.push(ix, iy);
    }
  }
  for (int it = 0; it < nt; it++) {   // 輪のすぐ下の横糸
    nf th = it * dt;
    if (upper(th) != front) continue;
    netPt(th, 0.3f, n, px, py); netTo(x, y, n, px, py, qx, qy);
    int ix = RI(qx), iy = RI(qy);
    if (seen.add(ix, iy)) out.push(ix, iy);
  }
}
// 輪（半分）。front=true で手前の太い縁
void netRim(Canvas& ctx, nf x, nf y, const N& n, bool front) {
  static const int NT = steps(0, JS_PI * 2 + 0.001, 0.025);
  struct P { int16_t x, y; nf c; };
  static P pts[600]; int np = 0; const nf M = n.k;
  nf qx, qy;
  for (int it = 0; it < NT * M && np < 600; it++) {
    nf th = it * (0.025f / M), sn = sinf(th);
    if (front ? sn < -0.02f : sn > 0.02f) continue;
    netTo(x, y, n, n.rx * cosf(th), NET_S * n.rx * sn, qx, qy);
    pts[np++] = {(int16_t)RI(qx), (int16_t)RI(qy), cosf(th)};
  }
  for (int i = 0; i < np; i++) rectc(ctx, pts[i].x - 1, pts[i].y - 1, 3, front ? 4 : 3, O);
  for (int i = 0; i < np; i++) {
    auto& p = pts[i];
    if (front) {
      rectc(ctx, p.x, p.y, 1, 2, NET_RIM);
      rectc(ctx, p.x, p.y + 1, 1, 1, NET_RIM_D);
      if (p.c > -0.7f && p.c < 0.25f) rectc(ctx, p.x, p.y, 1, 1, NET_RIM_L);
    } else rectc(ctx, p.x, p.y, 1, 1, NET_RIM_D);
  }
}
// 柄：輪の右端から右上へ。wood=true（奥の木）/ false（手前の金具）
void netHandle(Canvas& ctx, nf x, nf y, const N& n, bool wood) {
  const nf dx = cosf(-1.f), dy = sinf(-1.f), px = -dy, py = dx;
  nf bx = n.rx - 1, by = 0;
  int i0 = wood ? 14 : 0, i1 = (int)floorf((wood ? n.handle : 9.f) * 2.f);   // sv = i/2
  nf qx, qy;
  int tx = 0, ty = 0; bool direct = ctx.intOffset(tx, ty);   // ずらすだけの時は 1 点ずつ直接塗る（答えは同じ）
  // 画面の外の柄は描かない。中心がはみ出し幅より外なら、その段の7点も全部外
  const real* m = ctx.m;
  nf mg = (nf)(6 * (fabs(m[0]) + fabs(m[1]) + fabs(m[2]) + fabs(m[3])) + 2);
  for (int pass = 0; pass < 2; pass++) for (int i = i0; i <= i1; i++) {
    nf sv = i * 0.5f;
    netTo(x, y, n, bx + dx * sv, by + dy * sv, qx, qy);
    nf ex = (nf)(m[0] * qx + m[2] * qy + m[4]), ey = (nf)(m[1] * qx + m[3] * qy + m[5]);
    if (ex < -mg || ey < -mg || ex > Canvas::W + mg || ey > Canvas::H + mg) continue;
    nf hw = sv < 9 ? 2.5f : 2.f;
    for (int k = -3; k <= 3; k++) {
      int ak = abs(k);
      if (ak > hw + 0.6f) continue;
      bool edge = ak > hw - 0.5f;
      if ((pass == 0) != edge) continue;
      netTo(x, y, n, bx + dx * sv + px * k, by + dy * sv + py * k, qx, qy);
      Col col;
      if (edge) col = O;
      else if (sv < 9) {   // 金具
        col = k < 0 ? C(0xf4fbff) : k == 0 ? C(0xbccbd2) : C(0x7f939c);
        if (fabsf(sv - 3) < 0.6f || fabsf(sv - 7.5f) < 0.6f) col = C(0x5f737c);
      } else if (sv > 24 && sv < 46) {   // 握りのテープ（しましま）
        bool white = fmodf(sv + k * 0.8f, 5.f) < 2.4f;
        col = white ? C(0xffffff) : C(0xe8504a);
        if (k > 0) col = white ? C(0xd8d0cc) : C(0xb83a3a);
        if (sv < 25.2f || sv > 44.8f) col = C(0x8a2a2a);
      } else {   // 木
        col = k < 0 ? C(0xffd090) : k == 0 ? C(0xe8a860) : C(0xb8783c);
        if (k == 0 && i % 23 == 0) col = C(0xc88848);
      }
      if (direct) { Paint pc = paintOf(col); ctx.hspan(RI(qy) + ty, RI(qx) + tx, RI(qx) + tx + 1, pc.rgb, pc.a * ctx.globalAlpha); }
      else rectc(ctx, RI(qx), RI(qy), 1, 1, col);
    }
  }
}
// 袋の中の水（半透明の水色）
void netWater(Canvas& ctx, nf x, nf y, const N& n) {
  const nf vw = 0.55f, zw = n.D * vw;
  if (n.rx > NET_RX || n.D > 29.5f) {   // 大きい網：1 段ずつ横線で塗る（点ごとに調べると、画面いっぱいの網で重くなる）
    ctx.setFill(RGBA(120, 210, 255, 0.38));
    for (int j = (int)zw; j <= (int)n.D; j++) { int hw = RI(netR(fminf(1.f, (nf)j / n.D), n)) - 1; if (hw > 0) ctx.fillRect(x - hw, y + j, hw * 2 + 1, 1); }
    ctx.setFill(RGBA(230, 250, 255, 0.55)); int hw = RI(netR(vw, n)) - 1; ctx.fillRect(x - hw, y + (int)zw, hw * 2 + 1, 1);
    return;
  }
  static const int NV = steps(0.55, 1.0001, 0.04);
  nf vz[16], vr[16], rMax = 0; int nv = 0;
  for (int i = 0; i < NV && nv < 16; i++) { nf v = vw + i * 0.04f; vz[nv] = n.D * v; vr[nv] = netR(v, n); if (vr[nv] > rMax) rMax = vr[nv]; nv++; }
  auto hit = [&](nf lx, nf ly) {
    nf alx = fabsf(lx);
    if (alx > rMax) return false;
    for (int k = 0; k < nv; k++) {
      nf r = vr[k];
      if (alx > r) continue;
      if (ly < zw && k != 0) continue;
      nf d = fabsf(ly - vz[k]), h2 = NET_S * NET_S * (r * r - lx * lx);
      if (d * d <= h2) return true;   // |ly-z| <= NET_S*sqrt(r²-lx²) を2乗で
    }
    return false;
  };
  const nf extd = NET_RX + n.D + 4;   // JS と同じく小数のまま -ext..ext を 1 刻み
  const nf r0 = netR(vw, n), yLo = zw - NET_RX * NET_S - 1, yHi = n.D + 2;
  const nf ia = 1.f / r0, ib = 1.f / (NET_S * r0);
  ctx.setFill(RGBA(120, 210, 255, 0.38));
  int16_t tp[512]; int ntp = 0;
  int cnt = (int)floorf(2 * extd) + 1;
  for (int jj = 0; jj < cnt; jj++) {
    nf j = -extd + jj;
    int run = 0, run0 = 0, runTo = 0;
    auto flush = [&] { if (run) ctx.fillRect(x + (-extd + run0), y + j, run, 1); run = 0; };
    for (int ii = 0; ii < cnt; ii++) {
      nf i = -extd + ii;
      nf xs = i * n.c + j * n.s, ys = -i * n.s + j * n.c;
      if (ys < yLo || ys > yHi) continue;
      if (!hit(xs + 0.5f, ys + 0.5f)) continue;
      if (run && ii == runTo) { run++; runTo++; } else { flush(); run = 1; run0 = ii; runTo = ii + 1; }   // となり合う点は 1 本の線で塗る
      nf ex = xs * ia, ey = (ys - zw) * ib, e = ex * ex + ey * ey;
      if (e > 0.55f && e < 1.25f && ys < zw + 2 && ntp < 510) { tp[ntp++] = (int16_t)ii; tp[ntp++] = (int16_t)jj; }
    }
    flush();
  }
  ctx.setFill(RGBA(230, 250, 255, 0.55));
  for (int k = 0; k < ntp; k += 2) ctx.fillRect(x - extd + tp[k], y - extd + tp[k + 1], 1, 1);
}
}  // namespace

void drawNetBack(Canvas& ctx, real x0, real y0, const NetOpt& o) {
  nf x = (nf)R(x0), y = (nf)R(y0);
  N n = netOpts(o);
  netHandle(ctx, x, y, n, true);
  netRim(ctx, x, y, n, false);
  Pts mesh; mesh.v.reserve(1600); netMesh(x, y, n, false, mesh);
  plot(ctx, mesh, RGBA(190, 225, 222, 0.42));
  if (n.wet) netWater(ctx, x, y, n);
}

void drawNetFront(Canvas& ctx, real x0, real y0, const NetOpt& o) {
  nf x = (nf)R(x0), y = (nf)R(y0);
  N n = netOpts(o);
  Pts pts; pts.v.reserve(512); Seen seen((int)x, (int)y);
  nf px, py, qx, qy;
  static const int NV0 = steps(0.0, 1.0, 0.01); const nf M = n.k; const int NV = (int)(NV0 * M);
  for (int side = 0; side < 2; side++) for (int iv = 0; iv < NV; iv++) {   // 袋のふち（シルエット）をうっすら
    netPt(side ? PI_F : 0.f, iv * (0.01f / M), n, px, py); netTo(x, y, n, px, py, qx, qy);
    int ix = RI(qx), iy = RI(qy);
    if (seen.add(ix, iy)) pts.push(ix, iy);
  }
  plot(ctx, pts, RGBA(29, 77, 74, 0.5));
  Pts mesh; mesh.v.reserve(1600); netMesh(x, y, n, true, mesh);
  plot(ctx, mesh, RGBA(255, 255, 255, 0.45));
  netRim(ctx, x, y, n, true);
  netHandle(ctx, x, y, n, false);
  if (n.drip) {
    static const nf OX[3] = {-4, 1, 5}; static const real PH[3] = {0, 0.41, 0.73};
    for (int i = 0; i < 3; i++) {
      nf ox = OX[i]; real ph = fmod(n.t * 0.9 + PH[i], 1);
      netPt(PI_F / 2 + ox * 0.04f, 0.93f, n, px, py); netTo(x, y, n, px + ox * 0.6f, py, qx, qy);
      int dx = RI(qx), dy = RI(qy) + 1;
      if (ph < 0.25) {   // ふくらみかけ
        rectc(ctx, dx - 1, dy, 3, 2, O); rectc(ctx, dx, dy, 1, 1, C(0x8ad0ff));
      } else {
        real f = (ph - 0.25) / 0.75;
        dy += (int)R(3 + f * f * 34);
        rectc(ctx, dx - 1, dy - 1, 3, 1, O); rectc(ctx, dx - 2, dy, 5, 3, O); rectc(ctx, dx - 1, dy + 3, 3, 1, O);
        rectc(ctx, dx, dy - 1, 1, 1, C(0xbfe8ff)); rectc(ctx, dx - 1, dy, 3, 3, C(0x8ad0ff)); rectc(ctx, dx - 1, dy, 1, 1, C(0xffffff)); rectc(ctx, dx + 1, dy + 2, 1, 1, C(0x4aa0d8));
      }
    }
  }
}

}  // namespace kingyo
