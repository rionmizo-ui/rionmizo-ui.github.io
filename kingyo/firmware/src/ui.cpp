// ui.cpp — sprites.js の UI 部品（アイコン・吹き出し・アイコン枠・名札・ブラシ）
#include "spr.h"
#include "sprites.h"
#include "icon_data.h"
#include <string.h>

namespace kingyo {

static Grid* iconGrid(const char* icon) {
  static Grid *food, *dirty, *heart, *zzz, *angry, *note, *clean, *touch, *net, *duck;
  if (!food) {
    food = artL({"....ooo.....", "...oLBBo....", "...oBBDo....", "...oBDDo....", ".ooo.ooo.ooo", "oLBBooLBBoBo", "oBBDooBBDoDo", "oBDDooBDDoDo", ".ooo..ooo.o."},
      Legend()('o', O)('L', C(0xecc276))('B', C(0xc8903c))('D', C(0x9a6a2a)));
    dirty = artL({".s..s...s...", "s..s...s....", ".s..s...s...", "............", "...oooo.....", "..oGGgGoo...", ".oGgGGGGGo..", "oGGGGgGGGGo.", "oGgGGGGGgGGo", ".ooooooooooo"},
      Legend()('o', C(0x3a4a20))('G', C(0x7a8a3a))('g', C(0xa0a050))('s', C(0x8a9a50)));
    heart = artL({".ooo...ooo.", "oRWRo.oRRRo", "oWRRRoRRRRo", "oRRRRRRRRRo", ".oRRRRRRRo.", "..oRRRRRo..", "...oRRRo...", "....oRo....", ".....o....."},
      Legend()('o', O)('R', C(0xf05a6a))('W', C(0xffc0c8)));
    zzz = artL({"......ZZZZZ", ".........Z.", "........Z..", ".......Z...", "..zzz.ZZZZZ", "....z......", "...z.......", "..zzz......", "zz.........", ".z.........", "zz........."},
      Legend()('Z', O)('z', C(0x3a7a74)));
    angry = artL({"..oo...oo..", ".oRRo.oRRo.", ".oRRo.oRRo.", "..ooo.ooo..", "ooo.....ooo", "oRRo...oRRo", "ooo.....ooo", "..ooo.ooo..", ".oRRo.oRRo.", ".oRRo.oRRo.", "..oo...oo.."},
      Legend()('o', C(0x8a1a1a))('R', C(0xf04040)));
    note = artL({"....oooooo", "....oooooo", "....o....o", "....o....o", "....o....o", "....o....o", ".ooNo..ooo", "oNNNo.oNNo", "oNNNo.oNNo", ".ooo...oo."},
      Legend()('o', O)('N', C(0x3a7a74)));
    clean = artL({".......oo..s", "......oHo...", ".....oHo..s.", "....oHo.....", ".ooooo......", "oWWWWWo.....", "oooooooo....", "oBbBbBbo....", "oBbBbBbo..s.", ".oooooo..sss", "..........s."},
      Legend()('o', O)('H', C(0xe8a868))('W', C(0xc87a40))('B', C(0xfff4dc))('b', C(0xdccfb0))('s', C(0xffd83a)));
    touch = artL({"...oo.......", "..oSSo......", "..oSSo......", "..oSSoooo...", "..oSSoSSoo..", "oooSSoSSoSo.", "oSoSSSSSSSo.", "oSSSSSSSSSo.", ".oSSSSSSSso.", "..oSSSSSso..", "...oSSSSo...", "...oooooo..."},
      Legend()('o', O)('S', C(0xffe0c0))('s', C(0xe8b890)));
    net = artL({".........oo", "........oHo", ".......oHo.", "..oooooHo..", ".oBwBwBo...", "oBwBwBwBo..", "owBwBwBwo..", "oBwBwBwBo..", ".oBwBwBo...", "..ooooo...."},
      Legend()('o', O)('H', C(0xe0a060))('B', C(0x4a8ad0))('w', C(0xe8f4ff)));
    duck = artL({".....ooo....", "....oYYYo...", "....oYKYoo..", "....oYYYBBo.", ".o...oYYoo..", "oYo.oYYYYo..", "oYYoYYYYYYo.", "oYyyYYYYYYo.", ".oYYYYYYYo..", "..ooooooo..."},
      Legend()('o', O)('Y', C(0xffd83a))('y', C(0xf0b020))('K', O)('B', C(0xf08030)));
  }
  if (!icon) return nullptr;
  if (!strcmp(icon, "food")) return food; if (!strcmp(icon, "dirty")) return dirty; if (!strcmp(icon, "heart")) return heart;
  if (!strcmp(icon, "zzz")) return zzz; if (!strcmp(icon, "angry")) return angry; if (!strcmp(icon, "note")) return note;
  if (!strcmp(icon, "clean")) return clean; if (!strcmp(icon, "touch")) return touch; if (!strcmp(icon, "net")) return net;
  if (!strcmp(icon, "duck")) return duck;
  return nullptr;
}
void drawIcon(Canvas& ctx, real x, real y, const char* icon) { Grid* g = iconGrid(icon); if (g) blit(ctx, g, x, y); }

// ドット絵の数字と記号（文字のフォントを使わない。言語を変えても絵のまま）。3x5 を scale 倍で、左上 (x,y) から描く
static const char GLYPH_CH[] = "0123456789xv/s?^_+!.<>";
static const char* const GLYPH[] = {
  "111101101101111", "010110010010111", "111001111100111", "111001111001111", "101101111001001",
  "111100111001111", "111100111101111", "111001001010010", "111101111101111", "111101111001111",
  "000101010101000",   // x かける
  "000001001110010",   // v チェック
  "001001010100100",   // /
  "011100010001110",   // s
  "111001011000010",   // ?
  "000010111000000",   // ^ 以上（上向きの三角）
  "000111010000000",  // _ 以下（下向きの三角）
  "000010111010000",  // +
  "010010010000010",  // !
  "000000000000010",  // .
  "001011111011001",  // < 左
  "100110111110100"}; // > 右
void drawGlyph(Canvas& c, real x, real y, char ch, int scale, uint32_t col) {
  const char* p = strchr(GLYPH_CH, ch);
  if (!p || !ch) return;
  const char* g = GLYPH[p - GLYPH_CH];
  c.setFill(col);
  for (int r = 0; r < 5; r++) for (int q = 0; q < 3; q++) if (g[r * 3 + q] == '1') c.fillRect(x + q * scale, y + r * scale, scale, scale);
}

// 式のアイコン 1 つ（中心 x,y、12x12 のつもり）。ui の絵 → PNG のアイコン → 仮の「？」枠 の順に探す
const uint32_t BTN_COL[4] = {0xff9a2e, 0x2ec4e6, 0xff7ab0, 0x4ac85a};

static void drawFormulaIcon(Canvas& c, real x, real y, const char* name) {
  if (iconGrid(name)) { drawIcon(c, x, y, name); return; }
  for (const PngIcon* p = PNG_ICONS; p->name; p++) if (!strcmp(p->name, name)) {
    real x0 = R(x - p->w / 2.0), y0 = R(y - p->h / 2.0);
    for (int j = 0; j < p->h; j++) for (int i = 0; i < p->w; i++) {
      uint32_t v = p->px[j * p->w + i];
      if (v >> 24) { c.setFill(v & 0xffffff); c.fillRect(x0 + i, y0 + j, 1, 1); }
    }
    return;
  }
  if (name[0] == 'b' && name[1] >= '0' && name[1] < '4' && !name[2]) {   // b0〜b3：本物のボタンと同じ色の丸
    real bx = R(x - 5), by = R(y - 5);
    c.setFill(O & 0xffffff); c.fillRect(bx + 3, by, 5, 11); c.fillRect(bx, by + 3, 11, 5); c.fillRect(bx + 1, by + 1, 9, 9);
    c.setFill(BTN_COL[name[1] - '0']); c.fillRect(bx + 3, by + 1, 5, 9); c.fillRect(bx + 1, by + 3, 9, 5); c.fillRect(bx + 2, by + 2, 7, 7);
    c.setFill(0xffffff); c.fillRect(bx + 3, by + 2, 2, 1); c.fillRect(bx + 2, by + 3, 1, 2);
    return;
  }
  if (!strcmp(name, "zukan")) {   // 図鑑：マスのならんだ本（仮の絵）
    real bx = R(x - 6), by = R(y - 5);
    c.setFill(O & 0xffffff); c.fillRect(bx, by, 12, 11); c.setFill(0xfff8e0); c.fillRect(bx + 1, by + 1, 10, 9);
    static const uint32_t K[6] = {0xe0503a, 0x3a9a8a, 0xffd23a, 0x4ab8ff, 0xff7ab0, 0x9a6bff};
    for (int i = 0; i < 6; i++) { c.setFill(K[i]); c.fillRect(bx + 2 + i % 3 * 3, by + 2 + i / 3 * 4, 2, 3); }
    return;
  }
  real x0 = R(x - 5), y0 = R(y - 5);
  c.setFill(0x9a8a6a);
  for (int i = 0; i < 11; i += 2) { c.fillRect(x0 + i, y0, 1, 1); c.fillRect(x0 + i, y0 + 10, 1, 1); c.fillRect(x0, y0 + i, 1, 1); c.fillRect(x0 + 10, y0 + i, 1, 1); }
  drawGlyph(c, x0 + 4, y0 + 3, '?', 1, 0x9a8a6a);
}

// 式の幅。トークンの間は 3 ドット、アイコンは 12、文字は 1 つ (3+1)*scale（最後のすき間は数えない）
static int tokenW(const char* t, int n, int sc) { return t[0] == '@' ? 12 : n * 4 * sc - sc; }
int formulaWidth(const char* f, int sc) {
  int w = 0; bool first = true;
  for (const char* p = f; *p;) {
    while (*p == ' ') p++;
    if (!*p) break;
    const char* q = p; while (*q && *q != ' ') q++;
    w += (first ? 0 : 3) + tokenW(p, (int)(q - p), sc); first = false; p = q;
  }
  return w;
}
// 式を、中心 cx・高さの中心 cy で描く。col は数字と記号の色
void drawFormula(Canvas& c, real cx, real cy, const char* f, uint32_t col, int sc) {
  real x = R(cx - formulaWidth(f, sc) / 2.0);
  for (const char* p = f; *p;) {
    while (*p == ' ') p++;
    if (!*p) break;
    const char* q = p; while (*q && *q != ' ') q++;
    int n = (int)(q - p);
    if (p[0] == '@') {
      char name[24]; bool cross = p[n - 1] == '!';
      int m = n - 1 - (cross ? 1 : 0); if (m > 23) m = 23;
      memcpy(name, p + 1, m); name[m] = 0;
      drawFormulaIcon(c, x + 6, cy, name);
      if (cross) {   // 赤い ×（2 ドットの太さ）
        c.setFill(0xe0453a);
        for (int i = 0; i < 11; i++) { c.fillRect(x + i, cy - 5 + i, 2, 1); c.fillRect(x + 10 - i, cy - 5 + i, 2, 1); }
      }
    } else {
      for (int i = 0; i < n; i++) drawGlyph(c, x + i * 4 * sc, cy - R(2.5 * sc), p[i], sc, col);
    }
    x += tokenW(p, n, sc) + 3; p = q;
  }
}

static Grid* CLOUD() {
  static Grid* g = nullptr;
  if (g) return g;
  g = new Grid(46, 38, 21, 15);
  static const real circ[8][3] = {{-9, 1, 6.5}, {-2, -4, 7.5}, {7, -2, 7}, {11, 3, 5.5}, {3, 5, 6.5}, {-6, 6, 5.5}, {-13, 15, 2.4}, {-17, 19, 1.5}};
  auto inside = [](real x, real y, real grow) {
    for (auto& c : circ) { real dx = x + 0.5 - c[0], dy = y + 0.5 - c[1], r = c[2] + grow; if (dx * dx + dy * dy <= r * r) return true; }
    return false;
  };
  g->stamp([&](int x, int y) -> Col { return inside(x, y, 1) ? FK : 0; }, FK);
  g->stamp([&](int x, int y) -> Col { return inside(x, y, 0) ? CREAM : 0; }, OL_NONE);
  return g;
}
void drawThought(Canvas& ctx, real x, real y, const char* icon, bool mirror) {
  BlitOpt bo; bo.mirror = mirror;
  blit(ctx, CLOUD(), x, y, bo);
  if (icon && !strcmp(icon, "food")) {
    x = R(x); y = R(y);
    rectc(ctx, x - 6, y + 2, 13, 1, FK); rectc(ctx, x - 7, y + 3, 1, 1, FK); rectc(ctx, x + 7, y + 3, 1, 1, FK);
    rectc(ctx, x - 6, y + 4, 13, 1, FK); rectc(ctx, x - 6, y + 3, 13, 1, C(0xfff4dc));
    drawPellet(ctx, x, y, "normal", 0);
    rectc(ctx, x - 4, y - 7, 1, 2, C(0xf0a040)); rectc(ctx, x, y - 8, 1, 2, C(0xf0a040)); rectc(ctx, x + 4, y - 7, 1, 2, C(0xf0a040));
    return;
  }
  drawIcon(ctx, x, y, icon);
}
void drawIconSlot(Canvas& ctx, const char* icon, uint32_t col) {
  real x = 136, y = 4, w = 20, h = 20;
  rectc(ctx, x + 1, y, w - 2, h, FK); rectc(ctx, x, y + 1, w, h - 2, FK);
  rectc(ctx, x + 1, y + 1, w - 2, h - 2, CREAM);
  rectc(ctx, x + 2, y + h - 2, w - 4, 1, C(0xe8dcc0));
  if (col) { rectc(ctx, x + 1, y + 1, w - 2, 2, C(col)); rectc(ctx, x + 1, y + h - 3, w - 2, 2, C(col)); rectc(ctx, x + 1, y + 1, 2, h - 2, C(col)); rectc(ctx, x + w - 3, y + 1, 2, h - 2, C(col)); }   // 押したボタンの色
  if (icon) drawIcon(ctx, x + 10, y + 10, icon);
}
void drawBadge(Canvas& ctx, real x, real y, const char* label) {
  if (!label) label = "";
  int f0 = ctx.fontPx; FontFace ff = ctx.fontFace; bool fb = ctx.fontBold; TextAlign a0 = ctx.textAlign; TextBase b0 = ctx.textBaseline;
  ctx.font(8, F_GOTH, true);
  real tw = ceil(ctx.measureText(label));
  real w = jmax(8.0, tw + 6), h = 11, x0 = R(x - w / 2), y0 = R(y - h / 2);
  rectc(ctx, x0 + 1, y0, w - 2, 1, FK); rectc(ctx, x0 + 1, y0 + h - 1, w - 2, 1, FK);
  rectc(ctx, x0, y0 + 1, 1, h - 2, FK); rectc(ctx, x0 + w - 1, y0 + 1, 1, h - 2, FK);
  rectc(ctx, x0 + 1, y0 + 1, w - 2, h - 2, CREAM);
  rectc(ctx, x0 + 1, y0 + h - 2, w - 2, 1, C(0xecdcb8));
  rectp(ctx, x0 + 1, y0 + h, w - 1, 1, RGBA(42, 20, 8, 0.3));
  ctx.setFill(FK & 0xffffff); ctx.textAlign = TA_CENTER; ctx.textBaseline = TB_MIDDLE;
  ctx.fillText(label, x0 + w / 2, y0 + h / 2);
  ctx.font(f0, ff, fb); ctx.textAlign = a0; ctx.textBaseline = b0;
}

// ブラシ（約2倍）。原点 (0,0) = 毛先の中心
static Grid* BRUSH() {
  static Grid* g = nullptr;
  if (g) return g;
  g = new Grid(30, 56, 15, 50);
  Col H = C(0xe8a868), Hm = C(0xd89050), h = C(0xb87040), W = C(0xc87a40), Wl = C(0xe09a58), w = C(0xa05a30), B = C(0xfff4dc), b = C(0xdccfb0);
  g->stamp([&](int xd, int yd) -> Col {
    int x = (int)xd, y = (int)yd;
    if (y >= -10 && y <= 0 && x >= -11 && x <= 10) {
      if (y >= -1) { int tuft = ((x + 12) % 4); if (y == 0 && tuft == 3) return 0; if (y == -1 && tuft == 3 && (x & 4)) return 0; }
      return (((x + 12) >> 1) & 1) ? b : B;
    }
    if (y >= -18 && y <= -11 && x >= -12 && x <= 11) {
      if ((y == -18 || y == -11) && (x == -12 || x == 11)) return 0;
      if (y == -17) return Wl;
      if (y == -11 || y == -12) return w;
      return W;
    }
    if (y >= -44 && y <= -19 && x >= -3 && x <= 2) {
      if (y == -44 && (x == -3 || x == 2)) return 0;
      if (y >= -40 && y <= -38 && (x == -1 || x == 0)) return O;
      return x <= -2 ? H : x == 2 ? h : Hm;
    }
    return 0;
  }, O);
  for (int x = -4; x <= 3; x++) { g->set(x, -19, C(0x9aa8a8)); g->set(x, -20, x < -1 ? C(0xe8f0f0) : C(0xc4d0d0)); }
  g->set(-5, -19, O); g->set(-5, -20, O); g->set(4, -19, O); g->set(4, -20, O);
  return g;
}
void drawBrush(Canvas& ctx, real x, real y, real t) {
  real dx = R(sin(t * 18) * 3);
  BlitOpt bo; bo.rot = 0.55;
  blit(ctx, BRUSH(), x + dx, y, bo);
}

}  // namespace kingyo
