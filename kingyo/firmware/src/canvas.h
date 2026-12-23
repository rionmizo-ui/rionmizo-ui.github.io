// canvas.h — ブラウザの CanvasRenderingContext2D のうち、ゲームが使う分だけをまねた描画先（160×240）
// fillRect / globalAlpha / save・restore / translate・scale・rotate / clip（四角・円） / drawImage / fillText
// 色は 0xRRGGBB。ESP32 では RGB565、パソコンのテストでは RGB888 で持つ（CANVAS_RGB888 を定義）。
#pragma once
#include "real.h"
#include <stdint.h>
#include <string.h>

namespace kingyo {

#ifdef CANVAS_RGB888
typedef uint32_t pix_t;
#else
typedef uint16_t pix_t;
#endif

// 色。a=1 が不透明。rgba() 文字列のかわり
struct Paint {
  uint32_t rgb; real a;
};
inline Paint P_(uint32_t rgb) { return Paint{rgb, 1.0}; }
inline Paint RGBA(int r, int g, int b, real a) { return Paint{(uint32_t)((r & 255) << 16 | (g & 255) << 8 | (b & 255)), a}; }

// 画像（assets/*.png を変換したもの）。px は 0xAARRGGBB
struct Image {
  int w, h;
  const uint32_t* px;
};

enum TextAlign : uint8_t { TA_LEFT, TA_CENTER, TA_RIGHT };
enum TextBase : uint8_t { TB_ALPHABETIC, TB_MIDDLE, TB_TOP, TB_BOTTOM };
enum FontFace : uint8_t { F_GOTH, F_MARU };

class Canvas;
// 文字の描き方（ESP32 では LovyanGFX のフォント、パソコンのテストでは描かない）
// 文字を少しだけ太く（2026-12-23 のユーザーの希望）。px：w*h、1=塗る。縦の線を右へ 1 ドット足す。
// 線と線のすき間が 1 ドットしかない所は足さないので、こみ入った漢字もつぶれない。右の余白用に、w は字の幅＋1 で作っておく
inline void thickenText(uint8_t* px, int w, int h) {
  for (int j = 0; j < h; j++) { uint8_t* r = px + j * w;
    for (int i = w - 1; i > 0; i--) if (!r[i] && r[i - 1] && !(i + 1 < w && r[i + 1])) r[i] = 1; }   // 右から見るので、足した点からは広がらない
}
// 日本語と英語だけ、もう少し太く（2026-12-24 のユーザーの希望。繁体字はそのまま）：横の線も下へ 1 ドット足す。すき間が 1 ドットの所は足さない。下の余白用に、h は字の高さ＋1 で作っておく
inline void thickenDown(uint8_t* px, int w, int h) {
  for (int i = 0; i < w; i++) for (int j = h - 1; j > 0; j--) if (!px[j * w + i] && px[(j - 1) * w + i] && !(j + 1 < h && px[(j + 1) * w + i])) px[j * w + i] = 1;
}
struct TextEngine {
  virtual ~TextEngine() {}
  // 文字の形を mask(w×h, 1=塗る) に描いて返す。基準点は左上 (0,0)＝文字列の左端・ベースライン-ascent
  virtual real measure(const char* s, int px, FontFace f, bool bold) = 0;
  virtual void draw(Canvas& c, const char* s, real x, real y, int px, FontFace f, bool bold) = 0;
};

class Canvas {
 public:
  static const int W = 160, H = 240;
  pix_t* fb;                 // W*H
  TextEngine* text = nullptr;

  Canvas();
  void attach(pix_t* buf) { fb = buf; }

  // 状態
  real globalAlpha = 1;
  Paint fill = {0, 1};
  TextAlign textAlign = TA_LEFT;
  TextBase textBaseline = TB_ALPHABETIC;
  int fontPx = 10; FontFace fontFace = F_GOTH; bool fontBold = true;

  void setFill(uint32_t rgb) { fill = Paint{rgb, 1.0}; }
  void setFill(Paint p) { fill = p; }
  void font(int px, FontFace f = F_GOTH, bool bold = true) { fontPx = px; fontFace = f; fontBold = bold; }

  void save();
  void restore();
  void setTransform(real a, real b, real c, real d, real e, real f);
  void resetTransform() { setTransform(1, 0, 0, 1, 0, 0); }
  void translate(real x, real y);
  void scale(real x, real y);
  void rotate(real r);

  void clearRect(real x, real y, real w, real h);
  void fillRect(real x, real y, real w, real h);
  void rect(real x, real y, real w, real h);     // パスに四角を足す
  void arc(real cx, real cy, real r);              // パスに円を足す（全周だけ）
  void beginPath() { npath = 0; }
  void moveTo(real, real) {}
  void clip();

  void drawImage(const Image& img, real sx, real sy, real sw, real sh, real dx, real dy, real dw, real dh);
  void fillText(const char* s, real x, real y);
  // 160×240 の絵をそのまま写す（clip は守る。変換は無視）。tx, ty＝ずらす数（ずらす時は clip なしの時だけ使う）
  void copyFrom(const pix_t* src, int tx = 0, int ty = 0);
  bool hasClip() const { return clipIdx >= 0; }
  bool isIdentity() const { return m[0] == 1 && m[1] == 0 && m[2] == 0 && m[3] == 1 && m[4] == 0 && m[5] == 0; }
  real measureText(const char* s);
  // 変換が整数だけの平行移動なら true（tx, ty にずれ）。blit などが fillRect を通さず直接塗るため（答えは同じ）
  bool intOffset(int& tx, int& ty) const {
    if (m[0] != 1 || m[1] != 0 || m[2] != 0 || m[3] != 1) return false;
    tx = (int)m[4]; ty = (int)m[5];
    return tx == m[4] && ty == m[5];
  }
  // 画面のドットで 1 行（y, x0..x1-1）を塗る。fillRect(x0, y, x1-x0, 1) を整数の平行移動で呼んだのと同じ
  void hspan(int y, int x0, int x1, uint32_t rgb, real a) { fillSpan(y, x0, x1, rgb, a); }

  // 変換（ローカル→画面）
  real m[6] = {1, 0, 0, 1, 0, 0};

 private:
  struct State {
    real m[6]; real alpha; Paint fill; TextAlign ta; TextBase tb; int fpx; FontFace ff; bool fb;
    int clip;   // clip マスクの番号（-1=なし）
  };
  static const int MAXS = 16, MAXCLIP = 6, MAXPATH = 64;
  State st[MAXS]; int nst = 0;
  int clipIdx = -1;
  uint8_t* clipMask[MAXCLIP];   // W*H、1=描ける
  int clipUsed = 0;
  struct PathShape { uint8_t kind; real a, b, c, d; real m[6]; };
  PathShape path[MAXPATH]; int npath = 0;

  inline bool clipOk(int x, int y) const { return clipIdx < 0 || clipMask[clipIdx][y * W + x]; }
  void blend(int x, int y, uint32_t rgb, real a);
  void fillSpan(int y, int x0, int x1, uint32_t rgb, real a);
};

}  // namespace kingyo
