// monkey.cpp — ゲームをたくさん（既定 1000 回）でたらめに遊ばせて、次を調べる（パソコン用のテスト）
//   1. 落ちない・止まらない（同じモードのまま長く動かない、操作がきかない、魚の位置が NaN）
//   2. 全部の死因（47 種。2026-12-21 から）が出るか（回ごとの死因を数える）
//   3. 絵が動かないところ（遊んでいる間・死に際に画面がずっと同じ）
//   4. 文字（描いた文字列を全部ためる。UTF-8 として正しいか、画面からはみ出さないか）
// 使い方: ./monkey outdir 開始seed 回数 [1回の秒数]
//   outdir/report_<開始seed>.txt に結果、outdir/seq_<死因>.ppm に死に際のコマ（最初の 1 回だけ）
#define private public
#include "../src/game.h"
#undef private
#include "../src/audio.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <map>
#include <set>
#include <vector>
using namespace kingyo;

static pix_t fb[160 * 240];

// ---- 文字：描いた文字列をためる。幅は本体のフォントに近い見積もり（全角＝px、半角＝px/2） ----
static int u8len(const char* s, bool* bad) {
  int n = 0; const unsigned char* p = (const unsigned char*)s;
  while (*p) {
    int k = *p < 0x80 ? 1 : (*p >> 5) == 6 ? 2 : (*p >> 4) == 14 ? 3 : (*p >> 3) == 30 ? 4 : 0;
    if (!k) { *bad = true; return n; }
    for (int i = 1; i < k; i++) if ((p[i] & 0xc0) != 0x80) { *bad = true; return n; }
    p += k; n++;
  }
  return n;
}
static real estWidth(const char* s, int px) {
  real w = 0; const unsigned char* p = (const unsigned char*)s;
  while (*p) {
    if (*p < 0x80) { w += px * 0.5; p++; }
    else { int k = (*p >> 5) == 6 ? 2 : (*p >> 4) == 14 ? 3 : 4; w += px; p += k; }
  }
  return w;
}
struct TextInfo { int count = 0; bool bad = false; real maxOver = 0; int mode = -1; };
static std::map<std::string, TextInfo> texts;
static int curMode = 0;
struct RecText : TextEngine {
  static int screenPx(int px, real sc) { int f = (int)(2 * px * sc / 4) * 4; return f < 12 ? 12 : f > 32 ? 32 : f; }   // main.cpp の LgfxText と同じ
  real measure(const char* s, int px, FontFace, bool) override { return estWidth(s, screenPx(px, 1)) * 0.5; }
  void draw(Canvas& c, const char* s, real x, real y, int px, FontFace, bool) override {
    if (!*s) return;
    if (c.fill.a * c.globalAlpha < 0.05) return;
    TextInfo& t = texts[s]; t.count++; if (t.mode < 0) t.mode = curMode;
    bool bad = false; u8len(s, &bad); if (bad) t.bad = true;
    // はみ出し：変換（平行移動・拡大）をかけた位置で見る
    // 本体（main.cpp の LgfxText）と同じ：画面の文字の大きさ f = 2*px*sc を 4 の倍数に切り捨て、12〜32 に収める。幅はゲームのドット（f/2）
    real sc = fabs(c.m[0]) > 0.01 ? fabs(c.m[0]) : 1;
    real w = estWidth(s, screenPx(px, sc)) * 0.5;
    real x0 = c.m[0] * x + c.m[2] * y + c.m[4];   // fillText がそろえ（中央・右）をすませた左端
    real over = std::max((real)0, std::max(-x0, x0 + w - 160));
    if (over > t.maxOver) t.maxOver = over;
  }
};

static void writePPM(const char* fn, const std::vector<std::vector<pix_t>>& frames, int cols) {
  int n = frames.size(); if (!n) return;
  int rows = (n + cols - 1) / cols, W = cols * 162, H = rows * 242;
  std::vector<uint8_t> img(W * H * 3, 40);
  for (int k = 0; k < n; k++) {
    int ox = (k % cols) * 162 + 1, oy = (k / cols) * 242 + 1;
    for (int y = 0; y < 240; y++) for (int x = 0; x < 160; x++) {
      uint32_t p = frames[k][y * 160 + x]; uint8_t* d = &img[((oy + y) * W + ox + x) * 3];
      d[0] = p >> 16 & 255; d[1] = p >> 8 & 255; d[2] = p & 255;
    }
  }
  FILE* f = fopen(fn, "wb"); fprintf(f, "P6\n%d %d\n255\n", W, H); fwrite(img.data(), 1, img.size(), f); fclose(f);
}
static uint64_t fbHash(int y0 = 0, int y1 = 240) {
  uint64_t h = 1469598103934665603ULL;
  for (int i = y0 * 160; i < y1 * 160; i++) { h ^= (uint32_t)fb[i]; h *= 1099511628211ULL; }
  return h;
}
static double fracChanged(const std::vector<pix_t>& a, const std::vector<pix_t>& b) {
  int n = 0; for (int i = 0; i < 160 * 240; i++) if (a[i] != b[i]) n++;
  return n / (160.0 * 240);
}
// 魚のまわり（48×48）で変わったドット数
static int boxChanged(const std::vector<pix_t>& a, const std::vector<pix_t>& b, int cx, int cy) {
  int n = 0;
  for (int y = cy - 24; y < cy + 24; y++) for (int x = cx - 24; x < cx + 24; x++) {
    if (x < 0 || y < 0 || x >= 160 || y >= 240) continue;
    if (a[y * 160 + x] != b[y * 160 + x]) n++;
  }
  return n;
}

// 1 回ぶんの遊び方（でたらめに決める）
struct Style { double gap; double w[4]; double mashP; double idleP; };

int main(int argc, char** argv) {
  if (argc < 4) { fprintf(stderr, "usage: monkey outdir seed0 runs [sec]\n"); return 1; }
  const char* out = argv[1]; uint32_t seed0 = atoi(argv[2]); int runs = atoi(argv[3]);
  double runSec = argc > 4 ? atof(argv[4]) : 900;
  std::vector<int> causeN(C_COUNT, 0), causeRuns(C_COUNT, 0);
  std::vector<std::string> issues;
  std::set<int> seqSaved;
  // 死に際の動き：死因ごとに「死んでからカードまでの、コマどうしで変わった割合の最大」の最小を見る
  std::vector<double> deathStill(C_COUNT, 0);   // 死に際（死んで網ですくう前・結末）の、画面が止まっていた最長の秒数
  int fishTotal = 0;
  static int16_t abuf[1024];
  RecText rt;
  const double DT = 1.0 / 30;
  for (int r = 0; r < runs; r++) {
    uint32_t seed = seed0 + r;
    seedRandom(seed * 2654435761u + 7);
    uint32_t ms = seed * 40503u + 12345;   // 遊び方の乱数（ゲームの乱数とは別）
    auto mr = [&]() { ms ^= ms << 13; ms ^= ms >> 17; ms ^= ms << 5; return (ms >> 8) / 16777216.0; };
    Style st; st.gap = 0.15 + mr() * mr() * 8; for (int i = 0; i < 4; i++) st.w[i] = mr() * mr();
    st.w[3] *= 0.4; st.mashP = mr() * 0.08; st.idleP = mr() * 0.05;
    Game* game = new Game(); Canvas c; c.attach(fb); c.text = &rt;
    double now = 0, nextPress = 0.5, idleUntil = 0; int frames = 0;
    std::vector<int> runCauses; std::vector<bool> seen(C_COUNT, false);
    CauseId lastCause = C_NONE; int lastFishNo = game->g->fishNo;
    // 止まっていないかの見張り
    Mode modeWas = game->mode; double modeSince = 0;
    uint64_t lastPlayHash = 0; double playSame = 0; double lastShot = 0;
    // 死に際の記録
    bool rec = false; CauseId recCause = C_NONE; std::vector<std::vector<pix_t>> seq; double recNext = 0; double motionMax = 0;
    std::vector<pix_t> prevFrame;
    bool reportedNan = false, reportedStuck = false; double deadWait = 5, netAt = -1; double still = 0, stillMax = 0;
    while (now < runSec) {
      // 押す
      // 死んで浮いていたら、そのうち網ですくう（3〜15 秒後）
      if (game->mode == M_DEAD && now - modeSince > deadWait) { game->press(B_NET); deadWait = now - modeSince + 5; if (netAt < 0) netAt = now; }
      if (game->mode != M_DEAD) { deadWait = 3 + mr() * 12; netAt = -1; }
      if (now >= nextPress && now >= idleUntil) {
        double x = mr() * (st.w[0] + st.w[1] + st.w[2] + st.w[3] + 1e-9); int b = 0;
        while (b < 3 && x > st.w[b]) { x -= st.w[b]; b++; }
        int reps = mr() < st.mashP ? 3 + (int)(mr() * 8) : 1;
        for (int k = 0; k < reps; k++) game->press((Button)b);
        nextPress = now + st.gap * (0.3 + mr() * 1.4);
        if (mr() < st.idleP) idleUntil = now + 10 + mr() * 50;   // しばらく何もしない（放置で起きることのため）
      }
      game->frame(DT); now += DT; frames++;
      audio.render(abuf, 735, 22050);
      curMode = game->mode;
      // NaN
      if (!reportedNan && (std::isnan((double)game->fish.x) || std::isnan((double)game->fish.y))) {
        char b[160]; snprintf(b, sizeof b, "NaN 魚の位置 seed=%u t=%.1f mode=%d cause=%d", seed, now, (int)game->mode, (int)game->causeId); issues.push_back(b); reportedNan = true;
      }
      // モードが長く変わらない（遊び中・図鑑以外）
      if (game->mode != modeWas) { modeWas = game->mode; modeSince = now; reportedStuck = false; }
      double lim = game->mode == M_PLAY ? 1e9 : game->mode == M_ZUKAN || game->mode == M_MENU ? 1e9 : game->mode == M_CARD ? 1e9 : game->mode == M_DEAD ? (netAt >= 0 ? netAt - modeSince + 30 : 1e9) : 120;
      if (!reportedStuck && now - modeSince > lim) {
        char b[160]; snprintf(b, sizeof b, "止まり mode=%d が %.0f 秒 seed=%u t=%.1f cause=%d", (int)game->mode, now - modeSince, seed, now, (int)game->causeId); issues.push_back(b); reportedStuck = true;
      }
      // 死因が決まった
      if (game->causeId != lastCause || game->g->fishNo != lastFishNo) {
        if (game->causeId != C_NONE && game->causeId != lastCause) {
          int id = game->causeId; causeN[id]++; if (!seen[id]) { seen[id] = true; causeRuns[id]++; } runCauses.push_back(id); fishTotal++;
          rec = true; recCause = game->causeId; seq.clear(); recNext = now; motionMax = 0; prevFrame.clear(); still = stillMax = 0;
        }
        lastCause = game->causeId; lastFishNo = game->g->fishNo;
      }
      bool doRender = frames % 3 == 0 || (rec && now >= recNext);
      if (doRender) {
        game->render(c);
        if (game->mode == M_PLAY && !game->busy) {
          uint64_t h = fbHash(0, 200);
          if (h == lastPlayHash) playSame += DT * 3; else { playSame = 0; lastPlayHash = h; }
          if (playSame > 6 && now - lastShot > 60) {
            char b[200]; snprintf(b, sizeof b, "遊び中に画面が 6 秒同じ seed=%u t=%.1f", seed, now); issues.push_back(b); lastShot = now;
            char fn[256]; snprintf(fn, sizeof fn, "%s/still_%u_%d.ppm", out, seed, (int)now);
            writePPM(fn, {std::vector<pix_t>(fb, fb + 160 * 240)}, 1);
          }
        } else playSame = 0;
        if (rec && now >= recNext) {
          std::vector<pix_t> cur(fb, fb + 160 * 240);
          if (!prevFrame.empty()) {
            double ch = fracChanged(prevFrame, cur); motionMax = std::max(motionMax, ch);
            if ((game->mode == M_DEAD || game->mode == M_ENDING) && game->fish.vis && boxChanged(prevFrame, cur, (int)game->fish.x, (int)game->fish.y) == 0) { still += 0.5; stillMax = std::max(stillMax, still); } else still = 0;
          }
          prevFrame = cur;
          if (!seqSaved.count(recCause) && seq.size() < 24) seq.push_back(cur);
          recNext = now + 0.5;
          if (game->mode == M_CARD) {
            if (!seqSaved.count(recCause)) {
              char fn[256]; snprintf(fn, sizeof fn, "%s/seq_%02d_%u.ppm", out, (int)recCause, seed0);
              writePPM(fn, seq, 6); seqSaved.insert(recCause);
            }
            deathStill[recCause] = std::max(deathStill[recCause], stillMax);
            rec = false;
          }
        }
      }
    }
    delete game->g; delete game;
    if (r % 50 == 0) { fprintf(stderr, "seed %u done (%d fish)\n", seed, (int)runCauses.size()); }
  }
  char fn[256]; snprintf(fn, sizeof fn, "%s/report_%u.txt", out, seed0);
  FILE* f = fopen(fn, "w");
  fprintf(f, "runs %d sec %.0f fish %d\n", runs, runSec, fishTotal);
  for (int i = 0; i < C_COUNT; i++) fprintf(f, "cause %d %s n=%d runs=%d still=%.1f\n", i, CAUSES[i].id, causeN[i], causeRuns[i], deathStill[i]);
  for (auto& s : issues) fprintf(f, "issue %s\n", s.c_str());
  for (auto& kv : texts) fprintf(f, "text %d bad=%d over=%.1f mode=%d |%s|\n", kv.second.count, kv.second.bad, kv.second.maxOver, kv.second.mode, kv.first.c_str());
  fclose(f);
  printf("ok\n");
}
