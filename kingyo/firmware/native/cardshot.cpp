// cardshot.cpp — 死に方をゲームの中で本当に起こして、場面を連続で撮る（カードの絵の材料。パソコン用）
// 使い方: ./cardshot 出力フォルダ 死に方のid 色 [間隔(秒)] [full]
//   full をつけると、ゲージ・札・合図も入れて、遊んでいる時と同じ画面を撮る（確認ページの動画用）
//   さらに net をつけると、死んだあと網ですくって、カードが出る直前まで撮る
//   出力：<id>_<色>.raw（160×240×RGB のコマの続き）と <id>_<色>.txt（時刻 金魚x 金魚y mode。1 行 1 コマ）
//   乱数のたねは id で決まるので、色がちがっても同じ動きになる
#define private public
#include "../src/game.h"
#undef private
#include <stdio.h>
#include <string.h>
using namespace kingyo;
extern "C" __attribute__((weak)) void soundMark();   // 音の時刻表を作る時だけ（native/soundlog.cpp）
static pix_t fb[160 * 240];
static const double DT = 1.0 / 30;
struct Trig { const char* id; int ev, vis; };   // イベント・お客さんから起きるもの。ほかは debugDeath／debugEnding
static const Trig TRIG[] = {{"haircut", -1, 1}, {"kicked", -1, 2}, {"squashed", -1, 3}, {"loach", -1, 4}, {"catfish", -1, 5}, {"frog", -1, 6},
  {"cat", 0, -1}, {"abducted", 3, -1}, {"sushi", 4, -1}, {"possessed", 5, -1}, {"fished", 6, -1}, {"boiled", 7, -1}, {"photo", 8, -1}};
static const Button NEED[9] = {B_CLEAN, B_TOUCH, B_NET, B_NET, B_CLEAN, B_FEED, B_FEED, B_CLEAN, B_TOUCH};
int main(int argc, char** argv) {
  const char *out = argv[1], *id = argv[2], *col = argv[3]; double every = argc > 4 ? atof(argv[4]) : 0.1;
  int k = -1; for (int i = 0; i < C_COUNT; i++) if (!strcmp(CAUSES[i].id, id)) k = i;
  if (k < 0) return 1;
  int ev = -1, vis = -1; for (auto& t : TRIG) if (!strcmp(t.id, id)) { ev = t.ev; vis = t.vis; }
  Canvas c; c.attach(fb); seedRandom(500 + k);
  Game* g = new Game(); g->press(B_FEED); g->press(B_FEED);
  for (int i = 0; i < 360 && !(g->mode == M_PLAY && !g->busy); i++) g->update(DT);
  for (int r = 1; r < 40 && !strcmp(g->fish.eyes, "x"); r++) {   // 生まれてすぐ死んだ金魚（即死）に当たったら、別の金魚で撮る
    seedRandom(500 + k + r * 1000); delete g; g = new Game(); g->press(B_FEED); g->press(B_FEED);
    for (int i = 0; i < 360 && !(g->mode == M_PLAY && !g->busy); i++) g->update(DT);
  }
  g->evAt = g->visitAt = g->gestAt = g->T + 999; g->fish.color = col; g->g->s.gauge = GAUGE_MAX * 0.8;
  for (int i = 0; i < 60; i++) g->update(DT);
  g->sceneOnly = argc <= 5; g->fish.color = col; g->fish.x = 80; g->fish.y = 115;   // まん中から始める
  bool netd = !strcmp(id, "netted");   // すくえちゃった：本物の網で、すくえるまでくり返す
  if (netd) {} else if (ev >= 0) { g->g->s.gauge = 1; g->startEvent(ev); }
  else if (vis >= 0) { g->forceVisitor = vis; g->visitAt = g->T; }
  else if (CAUSES[k].kind == ENDING) g->debugEnding((CauseId)k); else g->debugDeath((CauseId)k);
  std::string b = std::string(out) + "/" + id + "_" + col; FILE *r = fopen((b + ".raw").c_str(), "wb"), *t = fopen((b + ".txt").c_str(), "w");
  if (soundMark) soundMark();
  double el = 0, next = 0; bool pressed = false, wasIn = false; int after = 0;
  bool scoop = argc > 6 && !strcmp(argv[6], "net"); int nw = 0;
  while (el < (scoop ? 50 : 25) && g->mode != M_CARD && after < (scoop ? 600 : 270)) {
    if (argc > 7 && g->netReady) {   // box：死体だけを描いて、1 段ごとの左右のはしを出す（tools/net_fit.py 用）
      const pix_t KEY = 0x123456; g->fish.clipD = 0; double ox = g->fish.x, oy = g->fish.y; g->fish.x = 80; g->fish.y = 120; for (auto& q : fb) q = KEY;
      c.resetTransform(); g->ctx = &c; g->drawFishEnt(); printf("face %d at %.0f %.0f\n", (int)g->fish.face, ox, oy);
      for (int y = 0; y < 240; y++) { int l = -1, h = -1; for (int x = 0; x < 160; x++) if (fb[y * 160 + x] != KEY) { if (l < 0) l = x; h = x; } if (l >= 0) printf("row %d %d %d\n", y - 120, l - 80, h - 80); }
      return 0; }
    if (scoop && g->netReady && ++nw == 36) g->pressNow(B_NET);
    if (!pressed && ev == 0 && g->evT0 > 0) pressed = true;   // 猫は何も押さないとつかまる
    if (!pressed && ev >= 0 && g->evT0 > 0 && g->T - g->evT0 > 0.6) { pressed = true; g->pressNow((Button)((NEED[ev] + 1) % 4)); }
    if (!pressed && vis >= 0 && el > 1 && g->visTouchable() && !g->visReady(0.3)) { pressed = true; g->pressNow(B_TOUCH); }
    if (g->mode == M_DEAD && !netd) after++;
    if (netd && !g->busy && g->mode == M_PLAY) { while (true) { Logic q = *g->g; uint32_t sd = 1 + (uint32_t)(rnd(0, 1) * 1e6); seedRandom(sd); if (q.net().caught) { seedRandom(sd); break; } }   // すくえる乱数のたねを選ぶ
      g->g->s.gauge = GAUGE_MAX * 0.8; g->pressNow(B_NET); el = 0; next = 0; }
    g->update(DT); el += DT;
    if (g->fish.inNet) wasIn = true;
    if (netd && !g->fish.inNet && (g->sceneOnly || wasIn)) { if (++after > 30 * 600) break; if (ftell(r)) break; continue; }
    if (el < next || ((vis >= 0 || (ev >= 0 && g->sceneOnly)) && !pressed)) continue;   // 動画（full）は、イベントの始まりから入れる
    next = el + every - 1e-6; g->render(c);
    uint8_t px[160 * 240 * 3]; for (int i = 0; i < 160 * 240; i++) { px[i * 3] = fb[i] >> 16; px[i * 3 + 1] = fb[i] >> 8; px[i * 3 + 2] = fb[i]; }
    fwrite(px, 1, sizeof px, r); fprintf(t, "%.2f %.0f %.0f %d %d\n", el, (double)g->fish.x, (double)g->fish.y, (int)g->mode, (int)g->fish.vis);
  }
  fclose(r); fclose(t); printf("%s mode=%d cause=%s\n", id, (int)g->mode, g->causeId >= 0 ? CAUSES[g->causeId].id : "-"); return 0;
}
