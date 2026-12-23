// logic_test.cpp — 本体のルール（src/logic.cpp）の「いつも守られるはずの決まり」を確かめるテスト
// JS 版（src/logic.js）は 2026-12-07 で止まっていて、その25・その28 のルールは C++ にしかないので、こちらで確かめる。
// 使い方（kingyo/firmware で）:
//   g++ -std=c++20 -O1 -Isrc native/logic_test.cpp src/logic.cpp -o /tmp/logic_test && /tmp/logic_test
//   本体と同じ小数の扱いでも：上に -DKINGYO_FLOAT -fsingle-precision-constant を足す
// 全部通れば最後に "ALL OK" と出て 0 で終わる。だめなら NG の行が出て 1 で終わる。
#include "logic.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <vector>
using namespace kingyo;

static int fails = 0, checks = 0;
#define CHECK(cond, ...) do { checks++; if (!(cond)) { fails++; if (fails <= 30) { printf("NG %s:%d  ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } } while (0)

struct Rng { uint32_t s; };
static double rnd(void* c) { Rng* r = (Rng*)c; r->s ^= r->s << 13; r->s ^= r->s >> 17; r->s ^= r->s << 5; return (r->s >> 8) / 16777216.0; }

static bool isGoalEnding(int id) { for (int i = 0; i < GOAL_N; i++) if (GOAL_ENDINGS[i] == id) return true; return false; }

// 状態の範囲が正しいか
static void checkRanges(const Logic& g, const char* where) {
  const Fish& s = g.s;
  CHECK(s.gauge >= 0 && s.gauge <= GAUGE_MAX, "%s gauge=%g", where, (double)s.gauge);
  CHECK(s.satiety >= 0 && s.satiety <= SATIETY_MAX, "%s satiety=%g", where, (double)s.satiety);
  CHECK(s.stress >= 0 && s.stress <= STRESS_MAX, "%s stress=%g", where, (double)s.stress);
  CHECK(s.dirt >= 0 && s.dirt <= DIRT_MAX, "%s dirt=%g", where, (double)s.dirt);
  CHECK(isfinite(s.gauge) && isfinite(s.satiety) && isfinite(s.stress) && isfinite(s.dirt) && isfinite(s.swimTime), "%s NaN/inf", where);
  CHECK(s.questN == 1 || s.questN == 3, "%s questN=%d", where, s.questN);
  if (s.phase == DEAD || s.phase == DONE) CHECK(s.cause >= 0 && s.cause < C_COUNT, "%s cause=%d", where, s.cause);
}

// 1. 図鑑のビットが足りる
static void testZukanBits() {
  CHECK(C_COUNT <= 64, "C_COUNT=%d は uint64 の図鑑に入らない", (int)C_COUNT);
  for (int i = 0; i < GOAL_N; i++) CHECK(GOAL_ENDINGS[i] >= 0 && GOAL_ENDINGS[i] < C_COUNT, "GOAL_ENDINGS[%d]=%d", i, GOAL_ENDINGS[i]);
}

// 2. 新しい金魚の目標（その28）：まだ見ていない結末から 1 つ。全部見たら回数の目標（その25）
static void testNewFishGoal() {
  Rng a{12345}, b{777};
  for (int k = 0; k < 2000; k++) {
    Logic g(rnd, &a, rnd, &b);
    uint32_t mask = (uint32_t)(rnd(&a) * (1 << GOAL_N));
    if (k % 10 == 0) mask = (1u << GOAL_N) - 1;   // ときどき全部見た状態
    for (int i = 0; i < GOAL_N; i++) if (mask >> i & 1) g.record(GOAL_ENDINGS[i]);
    g.newFish();
    if (mask == (1u << GOAL_N) - 1) {
      CHECK(g.s.questN == 3, "全部見たのに questN=%d", g.s.questN);
      for (int i = 0; i < 3 && g.s.questN == 3; i++) CHECK(g.s.quests[i] >= 1 && g.s.quests[i] <= QUEST_MAX[i], "quests[%d]=%d", i, g.s.quests[i]);
    } else {
      CHECK(g.s.questN == 1, "まだ見ていない結末があるのに questN=%d", g.s.questN);
      CHECK(isGoalEnding(g.s.quests[0]), "目標 %d が GOAL_ENDINGS にない", g.s.quests[0]);
      CHECK(!g.inZukan((CauseId)g.s.quests[0]), "目標 %d はもう図鑑にある", g.s.quests[0]);
      CHECK(g.goal() == g.s.quests[0], "goal()=%d", g.goal());
    }
  }
}

// 3. 図鑑に載せる
static void testRecord() {
  Rng a{1}, b{2}; Logic g(rnd, &a, rnd, &b);
  CHECK(g.record(C_MOSS) == true, "1回目は新しい");
  CHECK(g.record(C_MOSS) == false, "2回目は新しくない");
  CHECK(g.inZukan(C_MOSS) && g.zukanCount() == 1, "zukanCount=%d", g.zukanCount());
  CHECK(g.record(C_NONE) == false && g.zukanCount() == 1, "C_NONE は載らない");
}

// 4. セーブと読み込み
static void testSaveLoad() {
  Rng a{99}, b{98}; Logic g(rnd, &a, rnd, &b);
  g.record(C_MOSS); g.record(C_SPLIT); g.newFish(); g.newFish(); g.stars = 5;
  std::vector<uint8_t> buf(g.saveSize());
  CHECK(g.save(buf.data(), buf.size()) == buf.size(), "save の大きさ");
  CHECK(g.save(buf.data(), buf.size() - 1) == 0, "入らないときは 0");
  Logic h(rnd, &a, rnd, &b);
  CHECK(h.load(buf.data(), buf.size()), "読み込めない");
  CHECK(h.zukan == g.zukan && h.fishNo == g.fishNo && h.stars == g.stars && h.lastEnding == g.lastEnding, "中身がちがう");
  CHECK(h.s.questN == g.s.questN && h.s.quests[0] == g.s.quests[0], "目標がちがう");
  std::vector<uint8_t> bad = buf; bad[0] = 'X';
  CHECK(!h.load(bad.data(), bad.size()), "しるしがちがっても読めてしまう");
  bad = buf; bad[2] ^= 1;
  CHECK(!h.load(bad.data(), bad.size()), "版がちがっても読めてしまう");
  CHECK(!h.load(buf.data(), buf.size() - 1), "短くても読めてしまう");
  // 図鑑の余分なビットは消える
  bad = buf; uint64_t z = ~0ULL; memcpy(bad.data() + 4, &z, 8);
  CHECK(h.load(bad.data(), bad.size()) && h.zukan == (C_COUNT >= 64 ? ~0ULL : (1ULL << C_COUNT) - 1), "余分なビットが残る zukan=%llx", (unsigned long long)h.zukan);

  // 2026-12-21: 49 種の並びの古いセーブ（版 3）は、今の 47 種の並びに読みかえる
  static const char* const OLD49[LEGACY_COUNT] = {"instant", "poison", "frozen", "flower", "burnt", "shock", "sucked", "overpolished", "cat", "bird",
    "dizzy", "bubblegone", "floataway", "netted", "stuck", "hiccupfly", "knotted", "flat", "nowake", "jumpout",
    "abducted", "sushi", "meteor", "possessed", "fished", "boiled", "photo", "pigeon", "star", "haircut",
    "squashed", "loach", "catfish", "kicked", "bug", "duck", "moss", "stone", "split",
    "skeleton", "overeat", "fishman", "oldage", "dragon", "golden", "hermit", "giant", "babies", "frog"};
  CHECK(C_COUNT == LEGACY_COUNT - 2, "C_COUNT=%d", (int)C_COUNT);
  for (int i = 0; i < C_COUNT; i++) {
    CHECK(!strcmp(CAUSES[i].id, OLD49[legacyIndex(i)]), "legacyIndex(%d)=%d %s", i, legacyIndex(i), CAUSES[i].id);
    CHECK(fromLegacy(legacyIndex(i)) == i, "fromLegacy(legacyIndex(%d))", i);
  }
  CHECK(fromLegacy(15) < 0 && fromLegacy(28) < 0 && fromLegacy(49) < 0 && fromLegacy(-1) < 0, "消した番号が残る");
  CHECK(causeById("hiccupfly") == C_NONE && causeById("star") == C_NONE, "消した死因が見つかる");
  bad = buf; uint16_t v3 = 3; memcpy(bad.data() + 2, &v3, 2);
  uint64_t zo = (1ULL << 15) | (1ULL << 16) | (1ULL << 28) | (1ULL << 29) | (1ULL << 48) | (1ULL << 0);
  memcpy(bad.data() + 4, &zo, 8); bad[12] = 48;   // 最後の結末 = 古い 48 番（カエル）
  CHECK(h.load(bad.data(), bad.size()), "版 3 が読めない");
  CHECK(h.zukan == ((1ULL << C_KNOTTED) | (1ULL << C_HAIRCUT) | (1ULL << C_FROG) | 1ULL), "版 3 の図鑑の読みかえ zukan=%llx", (unsigned long long)h.zukan);
  CHECK(h.lastEnding == C_FROG, "版 3 の最後の結末 %d", h.lastEnding);
  CHECK(h.s.questN != 1 || (h.s.quests[0] >= 0 && h.s.quests[0] < C_COUNT), "版 3 の目標");
}

// 4b. 2026-12-22 に消した 7 種：起きない・数えない・番号とセーブは残る
static void testRetired() {
  Rng a{5}, b{6}; Logic g(rnd, &a, rnd, &b);
  CHECK(ZUKAN_N == 40, "ZUKAN_N=%d", ZUKAN_N);
  int pos = 0;
  for (int i = 0; i < C_COUNT; i++) {
    if (causeRetired(i)) { g.record((CauseId)i); continue; }
    CHECK(zukanPos(i) == pos && zukanAt(pos) == i && zukanNo(i) == pos + 1, "マス %d 番号 %d", pos, i); pos++;
  }
  CHECK(pos == ZUKAN_N && zukanAt(ZUKAN_N) == C_NONE, "マスの数 %d", pos);
  CHECK(g.zukanCount() == 0, "消した死に方を数えている %d", g.zukanCount());
  for (int i = 0; i < GOAL_N; i++) CHECK(!causeRetired(GOAL_ENDINGS[i]), "消した結末が目標にある");
  // 消した結末を目標にしていたセーブ：図鑑のビットはそのまま、目標だけなくなる
  g.newFish(); g.record(C_FROG); uint64_t z = g.zukan; g.s.questN = 1; g.s.quests[0] = C_DUCK;
  std::vector<uint8_t> buf(g.saveSize()); g.save(buf.data(), buf.size());
  Logic h(rnd, &a, rnd, &b);
  CHECK(h.load(buf.data(), buf.size()) && h.zukan == z && h.inZukan(C_DUCK) && h.inZukan(C_FROG) && h.zukanCount() == 1, "図鑑がずれた");
  CHECK(h.s.questN == 0 && h.goal() == C_NONE, "消した結末の目標が残る");
  // 起きないこと：ふれあい・しぐさ・結末をたくさん引く
  for (int k = 0; k < 200000; k++) {
    g.newFish(); if (g.s.phase != ALIVE) continue;
    TouchResult t = g.startTouch(); CHECK(!causeRetired(t.accident), "ふれあいで %d", t.accident);
    if (g.s.phase == ALIVE) for (int q = 0; q < G_OTHER; q++) { CauseId c = g.gestureAccident((Gesture)q); CHECK(!causeRetired(c), "しぐさで %d", c); }
    g.s.polishes = (int)(rnd(&a) * 5); g.s.touches = (int)(rnd(&a) * 7); g.s.feeds = (int)(rnd(&a) * 8); g.s.netCount = (int)(rnd(&a) * 4); g.s.stress = rnd(&a) * 60;
    g.s.idles = (int)(rnd(&a) * 12); CHECK(!causeRetired(g.endingOf(g.s)), "今の結末 %d", g.endingOf(g.s));
    CauseId e = g.decideEnding(); CHECK(!causeRetired(e), "結末で %d", e);
  }
}

// 5. でたらめに遊んでも、値が範囲から出ない・満タンで結末が決まる・回数の合計がゲージと同じ・目標の条件を満たせば必ずその結末になる
static void testRandomPlay() {
  Rng a{2024}, b{4202};
  int goalTries = 0, goalHits = 0, endings = 0, deaths = 0;
  for (int run = 0; run < 400; run++) {
    Logic g(rnd, &a, rnd, &b);
    for (int fish = 0; fish < 6; fish++) {
      g.newFish(); checkRanges(g, "newFish");
      for (int step = 0; step < 3000 && g.s.phase == ALIVE; step++) {
        double r = rnd(&a);
        if (r < 0.70) g.tick(0.25, rnd(&a) < 0.9);
        else if (r < 0.80) {
          FeedResult f = g.startFeed(0);
          if (g.s.phase == ALIVE && f.willEat) { for (int p = 0; p < f.pellets && g.s.phase == ALIVE; p++) g.eatPellet(); if (g.s.phase == ALIVE) g.finishFeed(true, false); }
        } else if (r < 0.87) { CleanResult c = g.startClean(); (void)c; if (g.s.phase == ALIVE) g.finishClean(); }
        else if (r < 0.95) { TouchResult t = g.startTouch(); if (g.s.phase == ALIVE && !t.refused && !t.hungry) g.finishTouch(); }
        else if (r < 0.97) g.net();
        else if (r < 0.98) g.questEvent(rnd(&a) < 0.5);
        else g.addStress(rnd(&a) * 30 - 10);
        checkRanges(g, "play");
        { const Fish& q = g.s; CHECK((int)q.gauge == q.feeds + q.touches + q.polishes + q.idles, "ゲージ %g と回数 %d+%d+%d+%d", (double)q.gauge, q.feeds, q.touches, q.polishes, q.idles); }
        if (g.s.phase == ALIVE && g.isFull()) {
          bool met = g.goalMet(g.s); CauseId want = g.goal();
          CauseId id = g.decideEnding(); endings++;
          CHECK(id >= 0 && id < C_COUNT, "decideEnding=%d", id);
          if (met) { goalTries++; if (id == want) goalHits++; }
          g.record(id);
        }
      }
      if (g.s.phase == DEAD) { deaths++; g.record(g.s.cause); }
      // tick に変な dt を渡しても壊れない
      Fish before = g.s; g.tick(NAN, true); g.tick(-1, true);
      CHECK(memcmp(&before, &g.s, sizeof(Fish)) == 0, "NaN や負の dt で状態が変わった");
    }
  }
  printf("  でたらめ遊び：結末 %d 回、死亡 %d 回、目標の条件を満たして満タン %d 回のうち目標の結末 %d 回（%.0f%%）\n",
         endings, deaths, goalTries, goalHits, goalTries ? 100.0 * goalHits / goalTries : 0.0);
  CHECK(endings > 0 && deaths > 0, "結末か死亡が1回も出ない");
  CHECK(goalHits == goalTries, "目標の条件を満たしたのに別の結末 %d/%d", goalHits, goalTries);
}

// 6. 回数表（2026-12-24）：15 回の全部の組み合わせ（816 通り）× よごれ 5 段で、2 つに当てはまらない。おしかた（recipe_icons.h）のとおりにすれば、その結末になる
static void testCountTable() {
  Rng a{3}, b{4}; Logic g(rnd, &a, rnd, &b); g.newFish(); Fish s = g.s; int hit[C_COUNT] = {0}, all = 0;
  for (int f = 0; f <= 15; f++) for (int t = 0; t + f <= 15; t++) for (int c = 0; c + t + f <= 15; c++) for (int d = 0; d <= DIRT_MAX; d++) {
    s.feeds = f; s.touches = t; s.polishes = c; s.idles = 15 - f - t - c; s.dirt = d; all++;
    CHECK(g.endingHits(s) <= 1, "2 つに当てはまる %d-%d-%d-%d よごれ %d", f, t, c, s.idles, d); CauseId id = g.endingOf(s); hit[id]++;
    // おしかたの札に書いた条件
    int i = s.idles;
    if (f >= 9) CHECK(id == C_OVEREAT, "食べすぎの札"); if (t >= 9) CHECK(id == C_FISHMAN, "魚人の札"); if (c >= 9) CHECK(id == C_OVERPOLISHED, "磨きすぎの札");
    if (i >= 8 && f <= 1) CHECK(id == C_SKELETON, "スケルトンの札"); if (i >= 8 && f >= 2 && c == 0 && d) CHECK(id == C_MOSS, "コケの札"); if (i >= 8 && f >= 2 && c >= 1) CHECK(id == C_SPLIT, "分裂の札");
    if (f == 3 && c == 6 && i == 6) CHECK(id == C_STONE, "石化の札"); if (f == 7 && t == 7 && c == 1) CHECK(id == C_GIANT, "巨大化の札"); if (f == 6 && t == 6 && c == 3) CHECK(id == C_BABIES, "子だくさんの札");
    if (f == 5 && t == 5 && c == 5) CHECK((id == C_DRAGON) == (d == 0), "竜の札");
  }
  for (int i = 0; i < GOAL_N; i++) CHECK(hit[GOAL_ENDINGS[i]] > 0, "%s が出ない", CAUSES[GOAL_ENDINGS[i]].name);
  CHECK(hit[C_OLDAGE] > 0, "大往生が出ない"); printf("  回数表：%d 通り。大往生 %.0f%%\n", all, 100.0 * hit[C_OLDAGE] / all);
  // 特別な 2 つは回数より先。金の粒は、ほしい物に GOLD_WANTS 回こたえた時だけ、1 匹に 1 粒
  s.feeds = 15; s.touches = s.polishes = s.idles = 0; s.bugPoints = BUG_MIN; CHECK(g.endingOf(s) == C_BUG, "バグ"); s.goldEaten = 1; CHECK(g.endingOf(s) == C_GOLDEN, "純金");
  int gold = 0; g.s.phase = ALIVE; for (int k = 0; k < 3000; k++) { g.s.satiety = 5; gold += g.startFeed(0).gold; } CHECK(gold == 0, "運で金の粒が出る %d", gold);
  g.s.wantsMet = GOLD_WANTS; for (int k = 0; k < 50; k++) { g.s.satiety = 5; gold += g.startFeed(0).gold; } CHECK(gold == 1, "金の粒 %d", gold);
  // 放置：IDLE_SEC ごとに 1 マス。waiting でない間（お客さん）は数えない
  do g.newFish(); while (g.s.phase != ALIVE); for (int k = 0; k < 400; k++) g.tick(0.05, true, false); CHECK(g.s.idles == 0, "待ち中に数えた");
  for (int k = 0; k < 484; k++) g.tick(0.05, true); CHECK(g.s.idles == 3 && g.s.gauge == 3, "放置 %d", g.s.idles);
}

int main() {
  testZukanBits(); testNewFishGoal(); testRecord(); testSaveLoad(); testRetired(); testRandomPlay(); testCountTable();
  printf("%d checks, %d NG\n", checks, fails);
  if (fails) { printf("FAILED\n"); return 1; }
  printf("ALL OK\n"); return 0;
}
