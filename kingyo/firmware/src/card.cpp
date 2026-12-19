// card.cpp — 死亡カード（sprites.js drawCard 4423行）と図鑑（drawZukan 4501行・main.js drawZukanUI 3350行）
// 死因の絵（drawCauseIcon）は動かない絵なので、ブラウザ版で描いたものを cards_data.h に焼いて使う
// （tools/bake_cards.js → tools/bake_cards.py）。枠と文字はここで描く。
#include "spr.h"
#include "sprites.h"
#include "logic.h"
#include "cards_data.h"
#include "recipe_icons.h"
#include <string>
#include <algorithm>

namespace kingyo {

static const Col FK_ = C(0x2a1408);
static void cr(Canvas& ctx, real x, real y, real w, real h, Paint p) {   // cardRoundRect
  rectp(ctx, x + 2, y, w - 4, 1, p);
  rectp(ctx, x + 1, y + 1, w - 2, 1, p);
  rectp(ctx, x, y + 2, w, h - 4, p);
  rectp(ctx, x + 1, y + h - 2, w - 2, 1, p);
  rectp(ctx, x + 2, y + h - 1, w - 4, 1, p);
}
static Paint pc(Col c) { return paintOf(c); }

// 焼いた絵を (x,y) に描く。w は幅
void drawBaked(Canvas& ctx, int img, int x, int y, int w) {
  const uint8_t* p = BAKE_RLE + BAKE_OFS[img];
  const uint8_t* e = BAKE_RLE + BAKE_OFS[img + 1];
  int cx = 0, cy = 0;
  while (p < e) {
    int n = p[0] + 1; uint16_t c = p[1] | (p[2] << 8); p += 3;
    uint32_t r = (c >> 11) & 31, g = (c >> 5) & 63, b = c & 31;
    ctx.setFill(((r << 3 | r >> 2) << 16) | ((g << 2 | g >> 4) << 8) | (b << 3 | b >> 2));
    ctx.fillRect(x + cx, y + cy, n, 1);
    cx += n; if (cx >= w) { cx = 0; cy++; }
  }
}
static int colorIndex(const char* color) {
  static const char* N[6] = {"orange", "lime", "pink", "yellow", "sky", "purple"};
  for (int i = 0; i < 6; i++) if (color && !strcmp(color, N[i])) return i;
  return 0;
}

void drawCard(Canvas& ctx, int causeId, bool isNew, int no, int total, const char* color) {
  const Cause* cs = causeId >= 0 ? &CAUSES[causeId] : nullptr;
  real cx = 80, x = 10, y = 40, w = 140, h = 146; bool ending = cs && cs->kind == ENDING;
  Paint band = P_(ending ? 0x226e64 : 0xb63d30), bandEdge = ending ? pc(O) : pc(FK_);
  cr(ctx, x + 2, y + 3, w, h, RGBA(16, 40, 40, 0.4));
  cr(ctx, x, y, w, h, pc(O));
  cr(ctx, x + 2, y + 2, w - 4, h - 4, pc(CREAM));

  real headerY = y + 4;
  cr(ctx, x + 5, headerY, w - 10, 17, bandEdge);
  cr(ctx, x + 7, headerY + 2, w - 14, 13, band);
  ctx.textBaseline = TB_MIDDLE; ctx.font(9);
  ctx.textAlign = TA_LEFT; ctx.setFill(paintOf(CREAM));
  ctx.fillText(ending ? "けつまつ" : "しいん", x + 12, headerY + 9);
  if (no) {
    ctx.textAlign = TA_RIGHT;
    std::string s = std::string("No.") + (no < 10 ? "0" : "") + std::to_string(no) + (total ? " / " + std::to_string(total) : "");
    ctx.fillText(s.c_str(), x + w - (isNew ? 26 : 12), headerY + 9);
  }

  real bw = 126, bh = 83, bx = cx - bw / 2, by = headerY + 21;
  cr(ctx, bx - 2, by - 2, bw + 4, bh + 4, pc(O));
  if (causeId >= 0 && causeId < CARD_NCAUSE) drawBaked(ctx, CARD_IMG[causeId][colorIndex(color)], CARD_WX, CARD_WY, CARD_WW);
  else rectc(ctx, bx, by, bw, bh, WATER);

  real ry = by + bh + 3, rh = 17, rx = x + 10, rw = w - 20;
  cr(ctx, rx - 4, ry + 4, rw + 8, rh - 4, bandEdge);
  cr(ctx, rx - 2, ry + 6, rw + 4, rh - 8, band);
  cr(ctx, rx, ry, rw, rh, bandEdge);
  cr(ctx, rx + 2, ry + 2, rw - 4, rh - 4, band);
  const char* name = cs ? cs->name : "？？？"; int size = 12; ctx.font(12, F_MARU);
  while (size > 8 && ctx.measureText(name) > rw - 10) { size--; ctx.font(size, F_MARU); }
  ctx.textAlign = TA_CENTER; ctx.setFill(paintOf(CREAM)); ctx.fillText(name, cx, ry + 9);

  if (cs) {
    FloatType fl = cs->fl; real fy = y + h - 16;
    const char* lab = fl == SINK ? "沈んだ" : fl == GONE ? "消えた" : fl == STAY ? "とどまった" : "浮いた";
    Col col = fl == SINK ? C(0x725426) : (fl == GONE || fl == STAY) ? C(0x66518e) : C(0x23679b);
    ctx.font(9);
    real tw = ceil((ctx.measureText(lab) + 22) / 2) * 2;
    cr(ctx, cx - tw / 2, fy, tw, 13, pc(O));
    cr(ctx, cx - tw / 2 + 2, fy + 2, tw - 4, 9, P_(0xfff4dc));
    real ax = cx - tw / 2 + 8, ay = fy + 6;
    if (fl == SINK || fl == FLOAT_UP) {
      int d = fl == SINK ? 1 : -1;
      rectc(ctx, ax, ay - 2, 1, 5, col);
      rectc(ctx, ax - 2, ay, 5, 1, col);
      rectc(ctx, ax - 1, ay + d, 3, 1, col);
    } else {
      rectc(ctx, ax - 2, ay - 1, 2, 2, col);
      rectc(ctx, ax + 1, ay - 2, 1, 1, col);
      rectc(ctx, ax + 2, ay + 1, 1, 1, col);
    }
    ctx.setFill(paintOf(col)); ctx.textAlign = TA_LEFT; ctx.fillText(lab, ax + 6, fy + 7);
  }
  if (isNew) {   // NEW!（ギザギザの星）
    real nx = x + w - 12, ny = y + 2;
    for (int i = 0; i < 16; i++) { real an = i / 16.0 * JS_PI * 2, rr = (i & 1) ? 9 : 13; rectc(ctx, R(nx + cos(an) * rr) - 1, R(ny + sin(an) * rr) - 1, 3, 3, O); }
    ellipse(ctx, nx, ny, 11, 11, O); ellipse(ctx, nx, ny, 10, 10, C(0xffd83a));
    for (int j = 0; j < 16; j += 2) { real an2 = j / 16.0 * JS_PI * 2; rectc(ctx, R(nx + cos(an2) * 11), R(ny + sin(an2) * 11), 2, 2, C(0xffd83a)); }
    ctx.setFill(0xd83a2a); ctx.font(7); ctx.textAlign = TA_CENTER; ctx.fillText("NEW", nx, ny + 0.5);
  }
  ctx.textAlign = TA_LEFT; ctx.textBaseline = TB_ALPHABETIC;
}

void drawZukan(Canvas& ctx, uint64_t found, int cursor) {
  ctx.setFill(RGBA(29, 77, 74, 0.7)); ctx.fillRect(0, 0, 160, 240);
  rectc(ctx, 5, 6, 150, 228, O); rectc(ctx, 4, 7, 152, 226, O);
  rectc(ctx, 5, 7, 150, 226, CREAM);
  int n = 0; for (int i = 0; i < C_COUNT; i++) if ((found >> i) & 1) n++;
  rectc(ctx, 5, 7, 150, 16, C(0x3a9a8a)); rectc(ctx, 5, 23, 150, 1, O);
  ctx.textBaseline = TB_MIDDLE; ctx.textAlign = TA_CENTER;
  ctx.setFill(0xfff8e8); ctx.font(10);
  std::string title = "ずかん  " + std::to_string(n) + " / " + std::to_string(C_COUNT);
  ctx.fillText(title.c_str(), 80, 15.5);
  const int COLS = ZK_COLS, cw = ZK_CW, ch = ZK_CH, gap = ZK_GAP;
  const bool compact = ZK_COMPACT;
  int nTot = C_COUNT > 24 ? C_COUNT : 24;
  for (int k = 0; k < nTot; k++) {
    int col = k % COLS, row = k / COLS;
    int x = ZK_GX + col * cw, y = ZK_GY + row * (ch + gap);
    bool has = k < C_COUNT && ((found >> k) & 1);
    bool sel = k == cursor, ending = k < C_COUNT && CAUSES[k].kind == ENDING;
    Col edge = sel ? C(0xd88a10) : O;
    rectc(ctx, x + 1, y, cw - 3, ch, edge); rectc(ctx, x, y + 1, cw - 1, ch - 2, edge);
    rectc(ctx, x + 1, y + 1, cw - 3, ch - 2, has ? (ending ? C(0xc8eee2) : C(0xbfeee2)) : C(0xe0d6c0));
    if (has) rectc(ctx, x + 1, y + ch - 2, cw - 3, 1, ending ? C(0x3a9a8a) : C(0xd85a4a));
    if (sel) {
      Col yl = C(0xffd83a);
      rectc(ctx, x + 1, y + 1, cw - 3, 1, yl); rectc(ctx, x + 1, y + ch - 2, cw - 3, 1, yl);
      rectc(ctx, x + 1, y + 1, 1, ch - 2, yl); rectc(ctx, x + cw - 3, y + 1, 1, ch - 2, yl);
    }
    real iy = y + (compact ? R((ch - 7) / 2.0) : 12);
    if (has) drawBaked(ctx, CELL_IMG[k], ZK_CELL[k][0], ZK_CELL[k][1], ZK_CELL[k][2]);   // 番号より先に（番号を上に重ねる）
    ctx.setFill(has ? 0x3a7a74 : 0xa89c84); ctx.font(7);
    ctx.fillText(std::to_string(k + 1).c_str(), x + cw / 2.0 - 1, y + ch - (compact ? 4 : 5));
    if (!has) { ctx.setFill(0x8a7e68); ctx.font(compact ? 10 : 11, F_MARU); ctx.fillText("？", x + cw / 2.0 - 1, iy); }
  }
  ctx.textAlign = TA_LEFT; ctx.textBaseline = TB_ALPHABETIC;
}

// 図鑑の下の枠（main.js drawZukanUI）。uiBox は game_draw.cpp と同じ形
void drawZukanUI(Canvas& ctx, uint64_t found, int cur) {
  static const uint32_t UI_O = 0x2a1408;
  auto uiBox = [&](real x, real y, real w, real h, uint32_t fill) {
    ctx.setFill(UI_O); ctx.fillRect(x + 1, y, w - 2, h); ctx.fillRect(x, y + 1, w, h - 2);
    ctx.setFill(fill); ctx.fillRect(x + 1, y + 1, w - 2, h - 2);
  };
  ctx.textAlign = TA_CENTER;
  if (cur >= 0 && cur < C_COUNT) {
    const Cause& c = CAUSES[cur];
    bool has = (found >> cur) & 1; const real Y0 = 194;
    uiBox(9, Y0, 142, 34, 0xfff8e8);
    ctx.textAlign = TA_LEFT;
    std::string num = std::to_string(cur + 1);
    if (has) {
      drawBaked(ctx, SMALL_IMG[cur], SMALL_X, SMALL_Y, SMALL_W);
      const char* f = RECIPE_ICONS[cur].recipe;   // おしかた（アイコンと数字。数字は 2 倍）
      if (formulaWidth(f) <= 98) {
        ctx.font(7); ctx.setFill(c.kind == ENDING ? 0x3a8fd0 : 0xe0503a);
        ctx.fillText(((c.kind == ENDING ? "けつまつ" : "しいん") + std::string(" No.") + num).c_str(), 50, Y0 + 9);
        ctx.font(9); ctx.setFill(UI_O); ctx.fillText(c.name, 50, Y0 + 20);
        drawFormula(ctx, 99, Y0 + 27, f, 0xc0501a);
      } else {
        // 1 行に入りきらない式は 2 行に分ける（アイコンの前で、2 行の幅がなるべくそろう所）。そのぶん「けつまつ No.」の行を省いて名前を上に
        std::string a, b; int best = 1 << 30; std::string sf(f);
        for (size_t i = 1; i < sf.size(); i++) {
          if (sf[i] != '@' || sf[i - 1] != ' ') continue;
          std::string l = sf.substr(0, i - 1), r = sf.substr(i);
          int w = std::max(formulaWidth(l.c_str()), formulaWidth(r.c_str()));
          if (w < best) { best = w; a = l; b = r; }
        }
        ctx.font(9); ctx.setFill(UI_O); ctx.fillText(c.name, 50, Y0 + 9);
        // 「けつまつ No.」の行のかわりに、番号を写真の左上に重ねる（ドット絵の数字 2 倍。結末は青、死因は赤）
        { int nd = (int)num.size(), bw = nd * 8 + 2;
          uiBox(SMALL_X - 1, SMALL_Y - 1, bw + 2, 14, 0xfff8e8);
          for (int i = 0; i < nd; i++) drawGlyph(ctx, SMALL_X + 2 + i * 8, SMALL_Y + 1, num[i], 2, c.kind == ENDING ? 0x3a8fd0 : 0xe0503a); }
        drawFormula(ctx, 99, Y0 + 14, a.c_str(), 0xc0501a);
        drawFormula(ctx, 99, Y0 + 27, b.c_str(), 0xc0501a);
      }
    } else {
      ctx.setFill(0xe4dcc4); ctx.fillRect(12, Y0 + 3, 34, 28);
      ctx.font(16, F_MARU); ctx.setFill(0xb8ad90); ctx.textAlign = TA_CENTER; ctx.fillText("？", 29, Y0 + 23); ctx.textAlign = TA_LEFT;
      ctx.font(7); ctx.setFill(0x9a8a6a); ctx.fillText(("No." + num + "　まだ見ていない").c_str(), 50, Y0 + 9);
      ctx.font(9); ctx.setFill(0x9a8a6a); ctx.fillText("？？？", 50, Y0 + 20);
      drawFormula(ctx, 99, Y0 + 27, (std::string(RECIPE_ICONS[cur].hint) + " ?").c_str(), 0x9a6a10);   // ヒント（アイコンだけ＋？）
    }
    ctx.textAlign = TA_CENTER;
  }
  ctx.setFill(RGBA(29, 77, 74, 0.92)); ctx.fillRect(0, 240 - 12, 160, 12);
  ctx.font(7); ctx.setFill(0xfff8e0);
  ctx.fillText("餌:◀　ふれあい:▶　掃除:▼　網:もどる", 80, 240 - 3);
  ctx.textAlign = TA_LEFT;
}

const char* causeHint(int id) { return id >= 0 && id < C_COUNT ? CAUSE_HINT[id] : ""; }
const char* causeRecipe(int id, int line) { return id >= 0 && id < C_COUNT && line >= 0 && line < 3 ? CAUSE_RECIPE[id][line] : nullptr; }

}  // namespace kingyo
