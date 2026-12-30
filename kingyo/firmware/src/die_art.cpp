// die_art.cpp — ユーザーの絵から作った死に際のドット絵（die_art_data.h。tools/die_sheet2px.py → tools/user_die2h.py）
// 死に際は fish.artK / fish.artF（game.h）でコマを出す。死んだあと（浮く・沈む・網の中）は variant の「死んだあとの姿」のコマ
#include "spr.h"
#include "sprites.h"
#include "die_art_data.h"
#include <map>
#include <string>

namespace kingyo {

bool useArtDie = true;   // false にすると前の動き（die_data.h のコマ）に戻る
extern bool useSpriteFish;   // fish_draw.cpp。PC のテスト（JS と同じ絵か比べる）では false

int artIndex(const char* k) {
  if (!k || !useArtDie || !useSpriteFish) return -1;
  for (int i = 0; i < UDA_N; i++) if (!strcmp(UDA[i].k, k)) return i;
  return -1;
}
int artCount(int s) { return s >= 0 && s < UDA_N ? UDA[s].n : 0; }
int artTop(int s) { return s >= 0 && s < UDA_N ? UDA[s].top : -12; }
int artBot(int s) { return s >= 0 && s < UDA_N ? UDA[s].bot : 12; }

static Grid* artFrame(int s, int m, int col) {   // s 番の m コマ目を体色 col で（一度作ったら取っておく）
  static std::map<int, Grid*> memo; static size_t bytes = 0;
  int key = (s * 64 + m) * CO_COUNT + col;
  auto it = memo.find(key);
  if (it != memo.end()) return it->second;
  const UdaSeq& D = UDA[s];
  // 大きい結末のコマがあるので、1.5MB をこえたら全部捨てて作り直す（ESP32 の PSRAM のため）
  if (bytes > (3u << 19)) { for (auto& q : memo) delete q.second; memo.clear(); bytes = 0; }
  bytes += (size_t)D.w * D.h * sizeof(Col);
  Grid* g = new Grid(D.w, D.h, D.ox, D.oy);
  Col map[256];
  for (int i = 0; i < UDA_NPAL; i++) map[i] = C(UDA_PAL[i]);
  if (col > CO_orange && col < CO_COUNT) { map[UDA_BODY] = FISH_PALETTES[col].B; map[UDA_BELLY] = FISH_PALETTES[col].P; }
  map[0] = 0;
  const uint8_t* p = UDA_RLE + D.ofs[m];
  for (int i = 0, N = D.w * D.h; i < N; p += 2) for (int r = p[0] + 1; r-- && i < N;) g->c[i++] = map[p[1]];
  memo[key] = g;
  return g;
}
// 絵の金魚の大きさ：泳いでいるときの金魚（drawFish）と同じ横はばにする
//   ふつうの金魚は 子ども 32・若魚 38・大人 44（縁まで）。blit の縮めかたは段がとびとびなので、
//   ためして横はばが合う倍率にした（絵 → 子ども 33・若魚 39・大人 44）
real artStageScale(int st) {
  static const real K[4] = {0.65, 0.65, 0.75, 0.85};
  if (st < 0 || st > 3) st = 3;
  return K[st];
}
real artScaleOf(int s, int st) { return artStageScale(st) / (s >= 0 && s < UDA_N && UDA[s].nat ? artStageScale(3) : 1); }   // nat：大人のとき等倍
int artFrameBot(int s, int m) {   // m コマ目のいちばん下（中心から、縮める前）
  if (s < 0 || s >= UDA_N) return 12;
  const UdaSeq& D = UDA[s]; const uint8_t* p = UDA_RLE + D.ofs[m < 0 ? 0 : m >= D.n ? D.n - 1 : m]; int last = 0;
  for (int i = 0, N = D.w * D.h; i < N; p += 2) { i += p[0] + 1; if (p[1]) last = i - 1; }
  return last / D.w + 1 - D.oy;
}
static real artScale(const Opts& o, int s) { return (o.isTrue(F_scale) ? 2 : o.nor(F_scale, 1)) * artScaleOf(s, stageOf(o)); }
// s 番の m コマ目を (x,y)（金魚の体の中心）に。絵は左向き：dir が右（+1）なら左右反転
void drawArt(Canvas& ctx, real x, real y, int s, int m, const Opts& o) {
  if (s < 0 || s >= UDA_N) return;
  const UdaSeq& D = UDA[s];
  m = m < 0 ? 0 : m >= D.n ? D.n - 1 : m;
  BlitOpt bo; bo.scale = artScale(o, s); bo.mirror = o.nor(F_dir, 1) >= 0; bo.rot = o.nor(F_rot, 0);
  blit(ctx, artFrame(s, m, colorOf(o)), x, y, bo);
}
// 絵のいちばん上の段（そうじ機の管の切り口）を、画面の上までまっすぐのばす
static void pipeUp(Canvas& ctx, const Grid* g, real x, real y, real k, bool mir) {
  int r = 0; for (; r < g->h; r++) { int n = 0; for (int i = 0; i < g->w; i++) n += (g->c[r * g->w + i] >> 24) > 0; if (n > 8) break; }
  r += 2; if (r >= g->h) return;
  int bot = (int)floor(y + (r - g->oy) * k + 1); if (bot < -20) return;
  for (int i = 0; i < g->w; i++) {
    Col c = g->c[r * g->w + i]; if (!(c >> 24)) continue;
    int a = (int)floor((i - g->ox) * k + 0.5), b = (int)floor((i + 1 - g->ox) * k + 0.5);
    ctx.setFill(c & 0xffffff); ctx.fillRect(mir ? x - b : x + a, -20, b - a, bot + 20);
  }
}
void drawArtPipe(Canvas& ctx, real x, real y, int s, int m, const Opts& o) {
  if (s < 0) return;
  pipeUp(ctx, artFrame(s, m, colorOf(o)), x, y, artScale(o, s), o.nor(F_dir, 1) >= 0);
}
// 死んだあと：variant に絵があれば「死んだあとの姿」のコマで描いて true（drawFish の頭で呼ぶ）
bool drawArtAfter(Canvas& ctx, real x, real y, const Opts& o) {
  if (o.has(F_die) || !o.b(F_variant)) return false;
  int s = artIndex(o.str(F_variant));
  if (s < 0) return false;
  drawArt(ctx, x, y, s, UDA[s].after, o);
  return true;
}

}  // namespace kingyo

// ---------- 小物（art_props_data.h：猫の手・UFO。tools/user_props2h.py） ----------
#include "art_props_data.h"
namespace kingyo {
static Grid* propGrid(const char* k, int col) {
  static std::map<std::string, Grid*> memo;
  std::string key = std::string(k) + "|" + std::to_string(col);
  auto it = memo.find(key);
  if (it != memo.end()) return it->second;
  const UprItem* D = nullptr;
  for (int i = 0; i < UPR_N; i++) if (!strcmp(UPR[i].k, k)) D = &UPR[i];
  if (!D) return memo[key] = nullptr;
  Grid* g = new Grid(D->w, D->h, D->ox, D->oy);
  Col map[256];
  for (int i = 0; i < UPR_NPAL; i++) map[i] = C(UPR_PAL[i]);
  if (col > CO_orange && col < CO_COUNT) { map[UPR_BODY] = FISH_PALETTES[col].B; map[UPR_BELLY] = FISH_PALETTES[col].P; }
  map[0] = 0;
  const uint8_t* p = UPR_RLE + D->ofs;
  for (int i = 0, N = D->w * D->h; i < N; p += 2) for (int r = p[0] + 1; r-- && i < N;) g->c[i++] = map[p[1]];
  return memo[key] = g;
}
bool hasProp(const char* k) { return useArtDie && useSpriteFish && propGrid(k, 0); }
// 小物 k を (x,y)（小物の中心。猫の手は肉球の先）に。color は金魚の体色（中に金魚がいる小物だけ使う）
bool drawProp(Canvas& ctx, const char* k, real x, real y, const char* color, bool mirror, real rot, real scale) {
  if (!useArtDie || !useSpriteFish) return false;
  Opts o; if (color) o.set(F_color, color);
  Grid* g = propGrid(k, colorOf(o));
  if (!g) return false;
  BlitOpt bo; bo.mirror = mirror; bo.rot = rot; bo.scale = scale;
  blit(ctx, g, x, y, bo);
  return true;
}
// 水槽の外から、うしろのガラスごしにのぞく猫の顔。背景のうち「水だけの所」にだけ混ぜるので、水草・砂・飾り・石は手前に残る（背景を描き直さないので軽い）
void drawCatBehind(Canvas& ctx, real x, real y, real k, real haze, real lx, real ly, int dirt) {
  Grid* g = propGrid("catface", 0); if (!g || !ctx.fb) return;
  static const int EX_[2] = {-28, 14}, EY_[2] = {11, 14}; real px[2], py[2];   // 黒目：見ている先のほうへ
  for (int e = 0; e < 2; e++) { real dx = (lx - x) / k - EX_[e], dy = (ly - y) / k - EY_[e], d = jmax(1.0, sqrt(dx * dx + dy * dy)); px[e] = EX_[e] + dx / d * 10; py[e] = EY_[e] + dy / d * 10; }
  auto split = [](pix_t v, int* o) {
#ifdef CANVAS_RGB888
    o[0] = (v >> 16) & 255; o[1] = (v >> 8) & 255; o[2] = v & 255;
#else
    o[0] = (v >> 11) << 3; o[1] = ((v >> 5) & 63) << 2; o[2] = (v & 31) << 3;
#endif
  };
  int key[2][3]; const Col WC[2] = {C(0x5fcfb8), C(0x56c4ae)}; const int DT[3] = {110, 120, 40}; int a = (int)(dirt * 15.4);   // 水の色 2 つ（よごれの色ものせる：0.06×よごれ）
  for (int i = 0; i < 2; i++) for (int j = 0; j < 3; j++) { int v = (WC[i] >> (16 - 8 * j)) & 255; key[i][j] = v + (DT[j] - v) * a / 256; }
  const int h1 = (int)(haze * 256), h0 = 256 - h1, tx = (int)jround(ctx.m[4]), ty = (int)jround(ctx.m[5]);
  const int y0 = (int)jmax(28.0, floor(y - g->oy * k)), y1 = 230, x0 = (int)jmax(0.0, floor(x - g->ox * k)), x1 = (int)jmin((real)Canvas::W, ceil(x + (g->w - g->ox) * k));
  int16_t us[Canvas::W]; for (int sx = x0; sx < x1; sx++) us[sx] = (int16_t)floor((sx + 0.5 - x) / k + g->ox);   // 横の対応は 1 回だけ計算する
  Col lastC = 0; pix_t lastP = 0, lastR = 0; bool lastW = false;   // となりと同じ色なら、前の答えを使う（猫も水も同じ色が続くので、ほとんどこれですむ）
  for (int sy = y0; sy < y1; sy++) {
    int v = (int)floor((sy + 0.5 - y) / k + g->oy), Y = sy + ty; const bool neck = v >= g->h - 4; if (v < 0 || Y < 0 || Y >= Canvas::H) continue;
    const real gy = v - g->oy + 0.5; const bool nearEye = fabs(gy - py[0]) < 6 || fabs(gy - py[1]) < 6;
    for (int sx = x0; sx < x1; sx++) {
      int u = us[sx], X = sx + tx; if (u < 0 || u >= g->w || X < 0 || X >= Canvas::W) continue;
      Col col = v < g->h ? g->c[v * g->w + u] : 0;
      if (neck && !(col >> 24)) { int n = abs(u - g->ox), w = 34 + (v - g->h) / 3; if (n > w) continue; col = n > w - 3 ? C(0x3c1e14) : n < 15 ? C(0xf8eeee) : C(0x3e363c); }   // 顔の下は、首と胸（砂のうしろまで）
      if (!(col >> 24)) continue;
      pix_t& P = ctx.fb[Y * Canvas::W + X]; real gx = u - g->ox + 0.5;
      if (nearEye) for (int e = 0; e < 2; e++) { real ax = gx - px[e], ay = gy - py[e]; if (ax * ax + ay * ay < 36) col = (ax < -1 && ax > -4 && ay < -1 && ay > -4) ? C(0xffffff) : C(0x3c1e14); }
      if (col == lastC && P == lastP) { if (lastW) P = lastR; continue; }
      lastC = col; lastP = P;
      int b[3]; split(P, b); bool water = false;
      for (int i = 0; i < 2 && !water; i++) water = abs(b[0] - key[i][0]) < 10 && abs(b[1] - key[i][1]) < 10 && abs(b[2] - key[i][2]) < 10;
      lastW = water; if (!water) continue;
      int r = (((col >> 16) & 255) * h0 + b[0] * h1) >> 8, G = (((col >> 8) & 255) * h0 + b[1] * h1) >> 8, B = ((col & 255) * h0 + b[2] * h1) >> 8;
#ifdef CANVAS_RGB888
      P = lastR = (pix_t)(r << 16 | G << 8 | B);
#else
      P = lastR = (pix_t)((r >> 3) << 11 | (G >> 2) << 5 | (B >> 3));
#endif
    }
  }
}
void drawNozzle(Canvas& ctx, real x, real y, real k) {   // そうじ機の口（x＝管のまん中、y＝口の下）。管は画面の上まで
  Grid* g = propGrid("nozzle", 0); if (!g) return;
  pipeUp(ctx, g, x, y, k, false);
  BlitOpt bo; bo.scale = k; blit(ctx, g, x, y, bo);
}
bool propMouth(const char* k, real* mx, real* my, real* far, real* hh) {
  for (int i = 0; i < UPR_MOUTH_N; i++) if (!strcmp(UPR_MOUTH[i].k, k)) { *mx = UPR_MOUTH[i].mx; *my = UPR_MOUTH[i].my; *far = UPR_MOUTH[i].fx; *hh = UPR_MOUTH[i].hh; return true; }
  return false;
}
}  // namespace kingyo
