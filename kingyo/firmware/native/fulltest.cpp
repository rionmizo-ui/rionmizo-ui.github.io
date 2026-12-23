// fulltest.cpp — 遊び方をいろいろ変えて何百回も遊ばせ、位置・消え方・片づけ忘れ・止まり・文字を毎コマ調べる（パソコン用）
//   前からある monkey.cpp は止まりと文字、rescue_test.cpp は助けた場面だけ。これは死に際・網・結末・失敗した場面も、全部のモードで見る
// 使い方: ./fulltest 出力フォルダ 開始の種 回数 [1 回の秒数] [種類]   種類 0＝ふつうに遊ぶ  1＝決めた場面（死因 40・イベント 9×成功と失敗・お客さん 7×3 通り）を順番に
//   出力フォルダ/ft_<開始の種>.txt に「種類・回数・最大・最初の種と時刻」、おかしい所の前と後の絵を .ppm に
#define private public
#include "../src/game.h"
#undef private
#include "../src/audio.h"
#include "../src/jsmath.h"
#include "../src/sprites.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <map>
#include <string>
#include <vector>
#include <algorithm>
using namespace kingyo; static double clampd(double v, double a, double b) { return v < a ? a : v > b ? b : v; }
static pix_t fb[160 * 240], old[160 * 240];
static const char* EN[9] = {"猫", "停電", "なぞの粒", "UFO", "板前", "おばけ", "釣り針", "猛暑", "カメラ"};
static const char* VN[7] = {"巻貝", "カニ", "エビ", "カメ", "ドジョウ", "ナマズ", "カエル"};
static const Button NEED[9] = {B_CLEAN, B_TOUCH, B_NET, B_NET, B_CLEAN, B_FEED, B_FEED, B_CLEAN, B_TOUCH};
struct Bad { long n = 0; double mx = 0; uint32_t seed = 0; double t = 0; std::string more; };
static std::map<std::string, Bad> bad; static std::string outDir; static uint32_t curSeed; static double curT; static std::map<std::string, long> cover;
static bool badText = false; static double overText = 0; static std::string overS;
struct RecText : TextEngine {
  real measure(const char* s, int px, FontFace, bool) override { real w = 0; for (const unsigned char* p = (const unsigned char*)s; *p;) { if (*p < 0x80) { w += px * 0.5; p++; } else { int k = (*p >> 5) == 6 ? 2 : (*p >> 4) == 14 ? 3 : (*p >> 3) == 30 ? 4 : 0; if (!k) { badText = true; return w; } w += px; p += k; } } return w; }
  void draw(Canvas& c, const char* s, real x, real y, int px, FontFace f, bool b) override {
    if (!*s || c.fill.a * c.globalAlpha < 0.05) return;
    real sc = fabs(c.m[0]) > 0.01 ? fabs(c.m[0]) : 1, w = measure(s, px, f, b) * sc, x0 = c.m[0] * x + c.m[2] * y + c.m[4], o = std::max(-x0, x0 + w - 160);
    if (o > overText) { overText = o; overS = s; } }
};
static void ppm(const std::string& fn) {
  FILE* f = fopen(fn.c_str(), "wb"); if (!f) return; fprintf(f, "P6\n322 240\n255\n");
  for (int y = 0; y < 240; y++) for (int x = 0; x < 322; x++) { uint32_t p = x < 160 ? old[y * 160 + x] : x < 162 ? 0 : fb[y * 160 + x - 162]; fputc(p >> 16, f); fputc(p >> 8, f); fputc(p, f); } fclose(f);
}
struct Obj { const char* n; bool on; double x, y, rx, ry; };
struct Rect { double x0, y0, x1, y1; };
static double cross(const Rect& a, const Rect& b) { double w = std::min(a.x1, b.x1) - std::max(a.x0, b.x0), h = std::min(a.y1, b.y1) - std::max(a.y0, b.y0); return w > 0 && h > 0 ? w * h : 0; }
struct Watch {
  bool has = false, vis = false, hv = false; double x = 0, y = 0, tw = 0, vx = 0, vy = 0, ga = 0; Obj o[12]; int fno = -1, vseq = 0, fishVis = 0; Mode mode = M_TITLE; int gen = 0; double modeAt = 0, idleAt = 0, evAt = 0, busyAt = 0, hidAt = -1, cueCover = 0; bool ho = false;
  std::vector<std::string> now;   // このコマで見つけた物（絵は描いたあとに保存）
  void add(const std::string& k, double v, const std::string& more = "") { Bad& b = bad[k]; if (!b.n) { b.seed = curSeed; b.t = curT; b.more = more; now.push_back(k); } b.n++; if (v > b.mx) b.mx = v; }
  std::string where(Game* g) {
    std::string s = g->mode == M_PLAY ? "遊び" : g->mode == M_DEAD ? (g->hasNet ? "網" : "死に際") : g->mode == M_ENDING ? "結末" : g->mode == M_CARD ? "カード" : "ほか";
    if (g->causeId >= 0 && g->mode != M_PLAY) return s + " " + CAUSES[g->causeId].id;
    return s + " " + (g->ev && g->evKind >= 0 ? EN[g->evKind] : g->hasVis ? VN[g->vis.kind] : g->busy ? "お世話・芸" : g->gest.live ? "しぐさ" : "泳ぎ");
  }
  void see(Game* g) {
    now.clear(); const std::string w = where(g); FishSt& f = g->fish; const double T = g->T; cover[w]++;
    if (g->mode != mode) { mode = g->mode; modeAt = curT; }
    if (g->mode == M_TITLE || g->mode == M_BOOT || g->mode == M_MENU || g->mode == M_ZUKAN) { has = ho = hv = false; busyAt = evAt = curT; /* 時間が止まっている間は数えない */ if (g->mode == M_BOOT && curT - modeAt > 60) add("止まり：はじめの場面", curT - modeAt); return; }
    if (g->g->fishNo != fno) { fno = g->g->fishNo; has = ho = hv = false; vseq = g->visSeq; idleAt = curT; }
    double nx = f.x + f.ox, ny = f.y + f.oy;
    for (double q : {nx, ny, (double)f.rot, (double)g->vis.x, (double)g->vis.y, (double)g->net.x, (double)g->net.y, (double)g->shakeAmp, (double)g->ufoX, (double)g->catY, (double)g->hookY, (double)g->ghostY, (double)g->sunY, (double)g->brush.x, (double)g->finger.y}) if (std::isnan(q) || fabs(q) > 5000) add(w + "：位置がこわれた数字", 1);
    // 金魚：とび・画面の外・急に消える
    if (has && vis && f.vis) { double d = hypot(nx - x, ny - y); if (d > jmax(16.0, (g->mode == M_DEAD ? 1300 /* 目だけがすとんと落ちるなど */ : 700) * (T - tw))) { char b[90]; snprintf(b, 90, "(%.0f,%.0f)→(%.0f,%.0f)", x, y, nx, ny); add(w + "：金魚が飛んだ", d, b); } }
    if (g->mode == M_PLAY && f.vis && !g->busy && (nx < 10 || nx > 150 || ny < 22 || ny > 224)) add(w + "：泳いでいる金魚が画面の外", jmax(jmax(10 - nx, nx - 150), jmax(22 - ny, ny - 224)));
    bool shown = f.vis && nx > -14 && nx < 174 && ny > -14 && ny < 250;
    if (g->mode == M_DEAD && g->netReady && f.vis && !shown) add(w + "：死体が画面の外", 1);
    if (g->mode == M_PLAY && !g->busy && !shown) { if (hidAt < 0) hidAt = curT; else if (curT - hidAt > 1) add(w + "：金魚が見えないまま", curT - hidAt); } else hidAt = -1;
    // 道具・敵：画面の途中でふっと消える、急に現れる
    Obj q[12] = {{"網", g->hasNet, g->net.x, g->net.y, 16, 14}, {"ブラシ", g->hasBrush, g->brush.x, g->brush.y, 10, 22}, {"指", g->hasFinger, g->finger.x, g->finger.y, 6, 4}, {"UFO", g->hasUfo, g->ufoX, g->ufoY, 18, 8}, {"板前の手", g->hasChef, g->chefX, g->chefY, 14, 10}, {"おばけ", g->hasGhost, g->ghostX, g->ghostY, 10, 10},
      {"猫", g->hasCat, g->catX, g->catY, 16, -6}, {"釣り針", g->hasHook, g->hookX, g->hookY, 3, 3}, {"カメラ", g->hasCamera, g->camX, g->camY, 16, 14}, {"太陽", g->hasSun, g->sunX, g->sunY, 10, 10}, {"猫の手", g->hasPaw, g->pawX, g->pawY, 8, 8}, {"お客さん", g->hasVis, g->vis.x, g->vis.y, 8, 6}};
    auto in = [](const Obj& a) { return a.x + a.rx > 0 && a.x - a.rx < 160 && a.y + a.ry > 0 && a.y - a.ry < 240; };
    if (ho && g->mode != M_CARD) for (int i = 0; i < 12; i++) {
      char b[60]; snprintf(b, 60, "(%.0f,%.0f)", o[i].x, o[i].y);
      if (o[i].on && !q[i].on && in(o[i]) && T - tw < 0.05 && !(i == 5 && (ga < 0.15 || g->ghostAngry /* ぴかっと光って体に入る */))) add(w + "：" + o[i].n + "が画面の途中で消えた", 1, b);
      if (o[i].on && q[i].on && in(o[i]) && in(q[i])) { double d = hypot(q[i].x - o[i].x, q[i].y - o[i].y); if (d > jmax(24.0, (i == 2 ? 1800 /* 指はさっと引く */ : 900) * (T - tw))) add(w + "：" + o[i].n + "が飛んだ", d, b); }
      snprintf(b, 60, "(%.0f,%.0f)", q[i].x, q[i].y);
      if (!o[i].on && q[i].on && in(q[i]) && T - tw < 0.05 && !(i == 5 && g->ghostA < 0.3) && i != 10) add(w + "：" + q[i].n + "が画面の途中に急に出た", 1, b);
    }
    for (int i = 0; i < 12; i++) o[i] = q[i];
    ga = g->ghostA; ho = true;
    // 何もしていない時に残っている物（片づけ忘れ）
    bool idle = g->mode == M_PLAY && !g->busy && !g->ev && !g->gest.live && g->g->s.phase == ALIVE;
    if (!idle) idleAt = curT; else if (curT - idleAt > 0.7) {
      for (int i = 0; i < 11; i++) if (q[i].on) add(std::string("片づけ忘れ：") + q[i].n, 1);
      const std::pair<const char*, bool> L[] = {{"変身の絵", f.artK >= 0 || f.dieK >= 0}, {"切り抜き", f.clipD != 0}, {"網に入ったまま", f.inNet}, {"つぶれたまま", f.splat}, {"切れたまま", f.cut >= 0}, {"かたむいたまま", fabs(f.rot) > 0.05}, {"ずれたまま", fabs(f.ox) > 1 || fabs(f.oy) > 3}, {"暗いまま", g->dark > 0.02}, {"ゆれたまま", g->shakeAmp > 0}, {"風船のひも", g->balloon}, {"輪・ボール", g->hasHoop || g->hasBall}, {"光ったまま", g->glow}, {"うたた寝の印", g->napping}, {"泳げないまま", !f.free}, {"大きさ", f.opts.nor(F_scale, 1) != 1}};
      for (auto& l : L) if (l.second) add(std::string("片づけ忘れ：") + l.first, 1);
    }
    // 止まり
    if (!g->busy || g->mode != M_PLAY || g->task.gen != gen) { busyAt = curT; gen = g->task.gen; } else if (curT - busyAt > 60) add(w + "：お世話が終わらない", curT - busyAt);
    if (!g->ev) evAt = curT; else if (curT - evAt > 60) add(w + "：イベントが終わらない", curT - evAt);
    if (g->mode == M_PLAY && g->hasVis && T - g->vis.t0 > 80) add(w + "：お客さんが帰らない", T - g->vis.t0);
    if (g->mode == M_ENDING && curT - modeAt > 60) add(w + "：結末が終わらない", curT - modeAt);
    if (g->mode == M_DEAD && !g->netReady && !g->hasNet && curT - modeAt > 45) add(w + "：網が使えないまま", curT - modeAt);
    if (g->fx.size() > 300 || g->bubbles.size() > 300 || g->pellets.size() > 150) add(w + "：粒がたまりすぎ", g->fx.size() + g->bubbles.size());
    if (g->visSeq - vseq > 1) add("お客さんが 1 匹の間に 2 回来た", g->visSeq - vseq);
    // お客さんと合図の場所
    if (g->mode == M_PLAY && g->hasVis && g->vis.kind != VK(6) && !(g->vis.kind == 0 && T - g->vis.t0 < 4) && !g->vis.going && (g->vis.y < 20 || g->vis.y > 232)) add(w + "：お客さんの高さがおかしい", g->vis.y);
    if (g->visTouchable()) {
      static const double UP[7] = {16, 28, 15, 18, 16, 24, 46}; double cx = clampd(g->vis.x, 14, 146), cy = clampd(g->vis.y - UP[g->vis.kind], 46, 212); Rect c = {cx - 9, cy - 20, cx + 9, cy};
      Rect fr = {nx - 12, ny - 9, nx + 12, ny + 9}; if (cross(c, fr) > 120) cueCover += std::min((real)0.1, (real)(T - tw)); else cueCover = 0; if (cueCover > 2) add(w + "：合図が金魚と重なったまま", cueCover);
    } else cueCover = 0;
    if (has && vis && !f.vis && shownWas && g->mode == M_PLAY && !g->busy) add(w + "：金魚が急に消えた", 1);
    shownWas = shown; x = nx; y = ny; tw = T; vis = f.vis; has = true;
  }
  bool shownWas = false; static int VK(int k) { return k; }
};
int main(int argc, char** argv) {
  if (argc < 4) { puts("fulltest 出力フォルダ 種 回数 [秒] [種類]"); return 1; }
  outDir = argv[1]; uint32_t s0 = atoi(argv[2]); int runs = atoi(argv[3]); double sec = argc > 4 ? atof(argv[4]) : 300; int kind = argc > 5 ? atoi(argv[5]) : 0;
  RecText rt; Canvas c; c.attach(fb); c.text = &rt; long fishes = 0; std::vector<long> causes(C_COUNT, 0); double total = 0; static int16_t ab[1200];
  std::vector<int> live; for (int k = 0; k < C_COUNT; k++) if (!causeRetired(k) && k != C_NETTED) live.push_back(k);
  for (int r = 0; r < runs; r++) {
    curSeed = s0 + r; curT = 0; seedRandom(curSeed * 2654435761u + 11); uint32_t ms = curSeed * 40503u + 777; auto mr = [&] { ms ^= ms << 13; ms ^= ms >> 17; ms ^= ms << 5; return (ms >> 8) / 16777216.0; };
    gLang = curSeed % 3; int man = curSeed % 5; const int DTK = curSeed / 5 % 4;   // man 0 ていねい 1 ふつう 2 はじめて 3 連打 4 ほとんど放置
    Game* g = new Game(); g->g->fishNo = mr() < 0.3 ? 0 : 10; Watch w; Mode was = M_TITLE; double next = 0.5, evR = 0; bool ev = false, hv = false, okEv = true, okV = true; double deadAt = -1; bool forced = false, pr = false; int sc = 0;
    double lim = kind ? 75 : sec;
    while (curT < lim) {
      double dt = DTK == 0 ? 1 / 30.0 : DTK == 1 ? 1 / 24.0 : DTK == 2 ? 1 / 48.0 : (mr() < 0.02 ? 0.12 : 1 / 30.0);   // 3：ときどき、つっかえる
      Mode m = g->mode; if (m == M_DEAD && was != M_DEAD) deadAt = curT + (man == 3 ? 0.5 : 2 + mr() * 6); was = m;
      if (g->ev && !ev) { evR = 0; okEv = mr() < (man == 0 ? .95 : man == 1 ? .75 : man == 2 ? .45 : .2); } ev = g->ev; if (g->hasVis && !hv) okV = mr() < (man == 0 ? .95 : man == 1 ? .7 : .4); hv = g->hasVis;
      if (kind && !forced && g->mode == M_PLAY && !g->busy) {   // 決めた場面を始める
        forced = true; int n = (int)live.size(), k = curSeed % (n + 18 + 21); g->g->s.gauge = (curSeed / 7 % 9) * GAUGE_MAX / 10.0; g->g->s.dirt = curSeed / 3 % 4; for (int i = 0; i < (int)(mr() * 60); i++) g->update(1 / 30.0); w = Watch(); w.evAt = w.busyAt = w.modeAt = w.idleAt = curT;
        if (g->busy || g->mode != M_PLAY) forced = g->mode != M_PLAY; else if (k < n) { sc = 1; if (CAUSES[live[k]].kind == ENDING) g->debugEnding((CauseId)live[k]); else g->debugDeath((CauseId)live[k]); }
        else if (k < n + 18) { sc = 2; g->startEvent((k - n) / 2); okEv = (k - n) % 2; ev = true; evR = 0; } else { sc = 3 + (k - n - 18) % 3; g->forceVisitor = (k - n - 18) / 3; g->visitAt = g->T; g->evAt = 1e9; }
      }
      if (kind && forced) {
        if (g->mode == M_DEAD && g->netReady && curT > deadAt) g->pressNow(B_NET); else if (g->mode == M_CARD && curT > next) { next = curT + 1; g->pressNow(B_FEED); }
        else if (sc == 2 && !pr && g->ev && g->evT0 > 0 && g->T - g->evT0 > 0.7 + (curSeed % 4) * 0.4) { pr = true; g->pressNow(okEv ? NEED[g->evKind] : (Button)((NEED[g->evKind] + 1) % 4)); }
        else if (sc >= 3 && !pr && g->visTouchable() && (sc == 3 ? g->visReady() : sc == 4 && !g->visReady(0.3))) { pr = true; g->pressNow(B_TOUCH); }   // 5＝何もしない
      } else if (curT > next) {
        next = curT + (man == 3 ? 0.08 + mr() * 0.5 : man == 4 ? 6 + mr() * 30 : 0.5 + mr() * (man == 0 ? 2.5 : 3.5)); int b = (int)(mr() * 4);
        if (m == M_DEAD) { if (curT > deadAt) g->press(B_NET); } else if (m != M_PLAY) g->press((Button)b);
        else if (man == 3) { g->press((Button)b); if (mr() < 0.06) { g->press(B_CLEAN); g->press(B_NET); } }
        else if (g->ev && g->evT0 > 0) { if (evR == 0) evR = 1; else if (!g->evResult) g->press(okEv ? g->evNeed : (Button)b); }
        else if (g->hasVis) { if (okV ? g->visReady() : g->visTouchable() && mr() < 0.5) g->press(B_TOUCH); else next = curT + 0.2; }
        else if (mr() < 0.01) { g->press(B_CLEAN); g->press(B_NET); }   // 途中メニュー
        else { Fish& s = g->g->s; g->press(mr() < (man == 0 ? 0.8 : 0.4) ? (s.satiety < 6 ? B_FEED : s.dirt >= 1 ? B_CLEAN : B_TOUCH) : (Button)(mr() < 0.04 ? 3 : b % 3)); }
      }
      int c0 = g->causeId, f0 = g->g->fishNo; g->frame(dt); curT += dt; if (((int)(curT * 30)) % 2 == 0) audio.render(ab, 735, 22050);
      if (g->causeId != c0 && g->causeId >= 0) { causes[g->causeId]++; } if (g->g->fishNo != f0) fishes++;
      w.see(g); badText = false; overText = 0; memcpy(old, fb, sizeof fb); g->render(c); std::string at = w.where(g);
      if (badText) w.add(at + "：文字がこわれている", 1); if (overText > 2.5 /* 幅は見積もり。本物の字では textshot.cpp で見る */) w.add("文字がはみ出した「" + overS + "」", overText);
      for (auto& k : w.now) { std::string fn = k; for (char& ch : fn) if (ch == ' ' || ch == '/') ch = '_'; ppm(outDir + "/" + fn.substr(0, 180) + "_" + std::to_string(curSeed) + ".ppm"); }
    }
    total += curT; delete g->g; delete g;
  }
  FILE* f = fopen((outDir + "/ft_" + std::to_string(kind) + "_" + std::to_string(s0) + ".txt").c_str(), "w");
  fprintf(f, "RUN\t%d\t%.0f\t%ld\n", runs, total, fishes); for (int i = 0; i < C_COUNT; i++) if (causes[i]) fprintf(f, "CAUSE\t%s\t%ld\n", CAUSES[i].id, causes[i]);
  for (auto& k : cover) fprintf(f, "SEEN\t%s\t%ld\n", k.first.c_str(), k.second);
  for (auto& b : bad) fprintf(f, "BAD\t%s\t%ld\t%.1f\t%u\t%.2f\t%s\n", b.first.c_str(), b.second.n, b.second.mx, b.second.seed, b.second.t, b.second.more.c_str());
  fclose(f); return bad.empty() ? 0 : 1;
}
