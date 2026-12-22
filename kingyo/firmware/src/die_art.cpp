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
bool drawProp(Canvas& ctx, const char* k, real x, real y, const char* color, bool mirror, real rot) {
  if (!useArtDie || !useSpriteFish) return false;
  Opts o; if (color) o.set(F_color, color);
  Grid* g = propGrid(k, colorOf(o));
  if (!g) return false;
  BlitOpt bo; bo.mirror = mirror; bo.rot = rot;
  blit(ctx, g, x, y, bo);
  return true;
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
