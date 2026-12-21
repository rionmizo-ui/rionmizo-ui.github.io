// card.cpp — 死亡カード（sprites.js drawCard 4423行）と図鑑（drawZukan 4501行・main.js drawZukanUI 3350行）
// 死因の絵（drawCauseIcon）は動かない絵なので、ブラウザ版で描いたものを cards_data.h に焼いて使う
// （tools/bake_cards.js → tools/bake_cards.py）。枠と文字はここで描く。
#include "spr.h"
#include "sprites.h"
#include "logic.h"
#include "cards_data.h"
#include "cards_extra.h"
#include <string>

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

// cards_data.h（焼いた絵・ヒント・おしかた）は古い番号（49 種の並び。logic.h の legacyIndex）で引く
static_assert(CARD_NCAUSE == LEGACY_COUNT - 1, "cards_data.h は 49 種の並びの先頭 48 種");
// ---- 焼いた絵がない、あとから足した死に方（古い番号が CARD_NCAUSE 以上）は、その場で描く ----
static_assert(legacyIndex(C_COUNT - 1) - CARD_NCAUSE == 0, "あとから足した死に方の表（EX_HINT など）を増やす");
static_assert(EX_N == C_COUNT, "python3 tools/cards_extra2h.py を動かす");
static int bakedIdx(int id) { int k = legacyIndex(id); return k >= 0 && k < CARD_NCAUSE ? k : -1; }   // 焼いた絵の番号（なければ -1）
static const char* const EX_HINT[] = {"カエルが来たら"};
static const char* const EX_RECIPE[][3] = {{"お客さん「カエル」", "合図の外でふれあい", nullptr}};
// 2026-12-21: 「飛び出した」は地震イベントをやめて、芸「ロケット」ではしゃぎすぎたときに起きる（焼いたヒントを上書き）
static const char* const JUMPOUT_RECIPE[3] = {"ふれあいで「ロケット」", "15回に1回（続けると2倍）", nullptr};
static const char* hintOf(int id) {
  if (id == C_JUMPOUT) return "はしゃぎすぎると";
  int k = bakedIdx(id); return k >= 0 ? CAUSE_HINT[k] : EX_HINT[legacyIndex(id) - CARD_NCAUSE];
}
static const char* recipeOf(int id, int line) {
  if (id == C_JUMPOUT) return JUMPOUT_RECIPE[line];
  int k = bakedIdx(id); return k >= 0 ? CAUSE_RECIPE[k][line] : EX_RECIPE[legacyIndex(id) - CARD_NCAUSE][line];
}
// 絵の窓（x,y,w,h）に、その死に方の場面を描く。中身はカードの窓（126×83）の大きさで作り、窓に合わせて縮める
static void drawExtraArt(Canvas& ctx, int id, real x, real y, real w, real h, const char* color) {
  rectc(ctx, x, y, w, h, WATER);
  real s = std::min(w / CARD_WW, h / CARD_WH);
  ctx.save();
  ctx.beginPath(); ctx.rect(x, y, w, h); ctx.clip();
  ctx.translate(R(x + (w - CARD_WW * s) / 2), R(y + (h - CARD_WH * s) / 2)); ctx.scale(s, s);
  rectc(ctx, 0, 70, CARD_WW, 13, C(0xf0b070)); rectc(ctx, 0, 70, CARD_WW, 1, C(0x8a5228));
  for (int i = 0; i < 9; i++) rectc(ctx, 6 + i * 14, 74 + (i * 5) % 7, 2, 1, C(0xc98a50));
  if (id == C_FROG) {   // カエルの長い舌が、魚をつかまえたところ（大きく）
    const real F = 1.7, fx = 34, fy = 62, tx = 94, ty = 28;
    drawFrogTongue(ctx, fx + 15 * F, fy - 3 * F, tx - 4, ty + 3, 1);
    std::string o = std::string("color=") + (color ? color : "orange") + " eyes=x mouth=o scale=0.9";
    drawFish(ctx, tx, ty, Opts().parse(o.c_str()));
    ctx.save(); ctx.translate(fx, fy); ctx.scale(F, F);
    drawFrog(ctx, 0, 0, 0, 1, false, 0, true, false);
    ctx.restore();
    ctx.setFill(0xffffff); ctx.font(10, F_MARU); ctx.textAlign = TA_CENTER; ctx.textBaseline = TB_MIDDLE; ctx.fillText("ぱくっ", 74, 12); ctx.textAlign = TA_LEFT;
  }
  ctx.restore();
}
// 図鑑のマスの小さな絵（w×h の中心に）
static void drawExtraCell(Canvas& ctx, int id, real cx, real cy, real sc) {
  ctx.save(); ctx.translate(cx, cy); ctx.scale(sc, sc);
  if (id == C_FROG) drawFrog(ctx, -2, 2, 0, 1, false, 0, false, false);
  ctx.restore();
}

// 焼いた絵（RLE）を (x,y) に描く。w は幅
static void drawRle(Canvas& ctx, const uint8_t* p, const uint8_t* e, int x, int y, int w) {
  int cx = 0, cy = 0;
  while (p < e) {
    int n = p[0] + 1; uint16_t c = p[1] | (p[2] << 8); p += 3;
    uint32_t r = (c >> 11) & 31, g = (c >> 5) & 63, b = c & 31;
    ctx.setFill(((r << 3 | r >> 2) << 16) | ((g << 2 | g >> 4) << 8) | (b << 3 | b >> 2));
    ctx.fillRect(x + cx, y + cy, n, 1);
    cx += n; if (cx >= w) { cx = 0; cy++; }
  }
}
void drawBaked(Canvas& ctx, int img, int x, int y, int w) { drawRle(ctx, BAKE_RLE + BAKE_OFS[img], BAKE_RLE + BAKE_OFS[img + 1], x, y, w); }
// あとから足した死に方の焼いた絵（tools/cards_extra2h.py）。なければ false
static bool drawExBaked(Canvas& ctx, int img, int x, int y, int w) {
  if (img < 0) return false;
  drawRle(ctx, EX_RLE + EX_OFS[img], EX_RLE + EX_OFS[img + 1], x, y, w); return true;
}
static int colorIndex(const char* color) {
  static const char* N[6] = {"orange", "lime", "pink", "yellow", "sky", "purple"};
  for (int i = 0; i < 6; i++) if (color && !strcmp(color, N[i])) return i;
  return 0;
}

bool drawCodexCard(Canvas& ctx, const char* key, int x, int y, const char* color);   // die.cpp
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
  if (causeId >= 0 && causeId < C_COUNT && drawCodexCard(ctx, CAUSES[causeId].id, CARD_WX, CARD_WY, color)) {}   // Codex が描いた絵（die.cpp。試し中）
  else if (causeId >= 0 && causeId < C_COUNT && drawExBaked(ctx, EX_CARD[causeId][colorIndex(color)], CARD_WX, CARD_WY, CARD_WW)) {}   // 描き直した絵・あとから足した絵
  else if (causeId >= 0 && bakedIdx(causeId) >= 0) drawBaked(ctx, CARD_IMG[bakedIdx(causeId)][colorIndex(color)], CARD_WX, CARD_WY, CARD_WW);
  else if (causeId >= 0 && causeId < C_COUNT) drawExtraArt(ctx, causeId, CARD_WX, CARD_WY, CARD_WW, CARD_WH, color);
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
  // マスが 8 段より多いときは、すき間をつめて下の枠にかからないようにする
  const int COLS = ZK_COLS, cw = ZK_CW, rows = (C_COUNT + ZK_COLS - 1) / ZK_COLS, ch = rows > 8 ? ZK_CH - 1 : ZK_CH, gap = rows > 8 ? ZK_GAP - 1 : ZK_GAP;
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
    if (has && drawExBaked(ctx, EX_CELL[k], x + 2, y + 2, 18)) {}
    else if (has && bakedIdx(k) >= 0) drawBaked(ctx, CELL_IMG[bakedIdx(k)], x + (ZK_CELL[k][0] - (ZK_GX + col * ZK_CW)), y + (ZK_CELL[k][1] - (ZK_GY + row * (ZK_CH + ZK_GAP))), ZK_CELL[k][2]);   // 番号より先に（番号を上に重ねる）
    else if (has) drawExtraCell(ctx, k, x + cw / 2.0 - 1, y + 6, 0.36);
    ctx.setFill(has ? 0x3a7a74 : 0xa89c84); ctx.font(7);
    ctx.fillText(std::to_string(k + 1).c_str(), x + cw / 2.0 - 1, y + ch - (compact ? 4 : 5));
    if (!has) { ctx.setFill(0x8a7e68); ctx.font(compact ? 10 : 11, F_MARU); ctx.fillText("？", x + cw / 2.0 - 1, iy); }
  }
  ctx.textAlign = TA_LEFT; ctx.textBaseline = TB_ALPHABETIC;
}

// 文字が w を超えたら「…」で切る（main.js fitText）。UTF-8 の1文字ずつ削る
static std::string fitText(Canvas& ctx, std::string t, real w) {
  if (ctx.measureText(t.c_str()) <= w) return t;
  auto popChar = [](std::string& s) { size_t i = s.size(); while (i > 0) { i--; if ((s[i] & 0xC0) != 0x80) break; } s.resize(i); };
  while (t.size() > 1 && ctx.measureText((t + "…").c_str()) > w) popChar(t);
  return t + "…";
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
      if (drawExBaked(ctx, EX_SMALL[cur], SMALL_X, SMALL_Y, SMALL_W)) {}
      else if (bakedIdx(cur) >= 0) drawBaked(ctx, SMALL_IMG[bakedIdx(cur)], SMALL_X, SMALL_Y, SMALL_W);
      else drawExtraArt(ctx, cur, SMALL_X, SMALL_Y, SMALL_W, SMALL_H, "orange");
      ctx.font(7); ctx.setFill(c.kind == ENDING ? 0x3a8fd0 : 0xe0503a);
      ctx.fillText(((c.kind == ENDING ? "けつまつ" : "しいん") + std::string(" No.") + num).c_str(), 50, Y0 + 9);
      ctx.font(9); ctx.setFill(UI_O); ctx.fillText(c.name, 50, Y0 + 20);
      ctx.font(7); ctx.setFill(0x6a5a3a); ctx.fillText(fitText(ctx, std::string("きっかけ：") + hintOf(cur), 98).c_str(), 50, Y0 + 29);
    } else {
      ctx.setFill(0xe4dcc4); ctx.fillRect(12, Y0 + 3, 34, 28);
      ctx.font(16, F_MARU); ctx.setFill(0xb8ad90); ctx.textAlign = TA_CENTER; ctx.fillText("？", 29, Y0 + 23); ctx.textAlign = TA_LEFT;
      ctx.font(7); ctx.setFill(0x9a8a6a); ctx.fillText(("No." + num + "　まだ見ていない").c_str(), 50, Y0 + 9);
      ctx.font(9); ctx.setFill(0x9a8a6a); ctx.fillText("？？？", 50, Y0 + 20);
      ctx.font(7); ctx.setFill(0x6a5a3a); ctx.fillText(fitText(ctx, std::string("ヒント：") + hintOf(cur), 98).c_str(), 50, Y0 + 29);
    }
    ctx.textAlign = TA_CENTER;
  }
  ctx.setFill(RGBA(29, 77, 74, 0.92)); ctx.fillRect(0, 240 - 12, 160, 12);
  ctx.font(7); ctx.setFill(0xfff8e0);
  ctx.fillText("餌:←　ふれあい:→　掃除:▼　網:もどる", 80, 240 - 3);
  ctx.textAlign = TA_LEFT;
}

const char* causeHint(int id) { return id >= 0 && id < C_COUNT ? hintOf(id) : ""; }
const char* causeRecipe(int id, int line) { return id >= 0 && id < C_COUNT && line >= 0 && line < 3 ? recipeOf(id, line) : nullptr; }

}  // namespace kingyo
