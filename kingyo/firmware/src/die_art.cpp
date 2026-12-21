// die_art.cpp — ユーザーの絵から作った死に際のドット絵（die_art_data.h。tools/die_sheet2px.py → tools/user_die2h.py）
// 死に際は fish.artK / fish.artF（game.h）でコマを出す。死んだあと（浮く・沈む・網の中）は variant の「死んだあとの姿」のコマ
#include "spr.h"
#include "sprites.h"
#include "die_art_data.h"
#include <map>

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
  static std::map<int, Grid*> memo;
  int key = (s * 64 + m) * CO_COUNT + col;
  auto it = memo.find(key);
  if (it != memo.end()) return it->second;
  const UdaSeq& D = UDA[s];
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
static real artScale(const Opts& o) {   // 絵の金魚は大人（はば 44）。子ども・若魚は小さく
  static const int STAGE_W[4] = {32, 32, 38, 44};
  int st = stageOf(o); if (st < 0 || st > 3) st = 3;
  return (o.isTrue(F_scale) ? 2 : o.nor(F_scale, 1)) * STAGE_W[st] / 44.0;
}
// s 番の m コマ目を (x,y)（金魚の体の中心）に。絵は左向き：dir が右（+1）なら左右反転
void drawArt(Canvas& ctx, real x, real y, int s, int m, const Opts& o) {
  if (s < 0 || s >= UDA_N) return;
  const UdaSeq& D = UDA[s];
  m = m < 0 ? 0 : m >= D.n ? D.n - 1 : m;
  BlitOpt bo; bo.scale = artScale(o); bo.mirror = o.nor(F_dir, 1) >= 0; bo.rot = o.nor(F_rot, 0);
  blit(ctx, artFrame(s, m, colorOf(o)), x, y, bo);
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
