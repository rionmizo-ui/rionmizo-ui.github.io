// difftest.cpp — 標準入力の手順どおりに C++ 版ルールを動かし、1手ごとの結果と状態を出す。
// 同じ手順を JS 版でも動かし、tools/logic_difftest.js が1行ずつ比べる。
// ビルド：g++ -std=c++11 -O1 -I esp32/src esp32/src/logic.cpp esp32/test/difftest.cpp -o /tmp/difftest
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include "logic.h"
using namespace kingyo;

struct PM { uint64_t s; };
static double pm(void* c) { PM* p = (PM*)c; p->s = (p->s * 16807ULL) % 2147483647ULL; return (double)p->s / 2147483647.0; }

static const char* careName(Care c) { return c == FEED ? "feed" : c == CLEAN ? "clean" : c == TOUCH ? "touch" : "none"; }
static const char* cid(CauseId c) { return c < 0 ? "-" : CAUSES[c].id; }
static const char* PH[] = {"alive", "dead", "ending", "done"};
static const char* TH[] = {"-", "food", "dirty", "angry", "heart"};

static void state(const Logic& g) {
  const Fish& s = g.s;
  printf(" | %.17g %.17g %.17g %.17g %d %d %.17g %d %d %d %.17g %.17g %d %d %d %.17g %d %.17g %.17g %s %.17g %.17g %.17g %.17g %.17g ",
         s.gauge, s.satiety, s.dirt, s.dirtAcc, s.poopToDirt, s.rotToDirt, s.stress, s.feeds, s.polishes, s.touches, s.swimTime, s.starveTime,
         s.netEscapes, s.smugCount, s.touchStreak, s.maxStress, s.netCount, s.fullTime, s.sinceTouch, careName(s.want), s.wantScore, s.wantLeft,
         s.wantCool[0], s.wantCool[1], s.wantCool[2]);
  if (!s.comboN) printf("-");
  for (int i = 0; i < s.comboN; i++) printf("%s%s", i ? "," : "", careName((Care)s.combo[i]));
  printf(" %d %d %d %d %d %.17g %d %d %d %d %s %s %s %.17g %d %s %d %d", s.wantsMet, s.combos, s.totalEaten, s.poopCount, s.pelletCount,
         s.okawariLeft, s.okawariUsed, s.okawariFed, s.goldEaten, s.bugPoints, PH[s.phase], cid(s.cause),
         s.persona < 0 ? "-" : PERSONA_IDS[s.persona], s.growAcc, s.careN, cid(g.lastEnding), g.zukanCount(), g.fishNo);
  printf("   Q");
  for (int i = 0; i < s.questN; i++) printf(" %s", QUEST_IDS[s.quests[i]]);
  printf(" %d %d %d %d %d %d %d %d\n", s.qDone, s.tricks, s.cleaned, s.friends, s.evOk, s.okawaris, s.reachedFull, g.stars);
}

static Gesture gest(const char* n) { const char* N[] = {"bonk", "hiccup", "tail", "sneeze", "nap"}; for (int i = 0; i < 5; i++) if (!strcmp(n, N[i])) return (Gesture)i; return G_OTHER; }
static Visitor vis(const char* n) { const char* N[] = {"crab", "turtle", "loach", "catfish", "shrimp"}; for (int i = 0; i < 5; i++) if (!strcmp(n, N[i])) return (Visitor)i; return V_OTHER; }
static Button btn(const char* n) { const char* N[] = {"feed", "clean", "touch", "net"}; for (int i = 0; i < 4; i++) if (!strcmp(n, N[i])) return (Button)i; return B_FEED; }

int main() {
  char line[256];
  PM r = {1}, a = {2};
  Logic* g = nullptr;
  while (fgets(line, sizeof line, stdin)) {
    char op[16] = "", s1[32] = "", s2[32] = "";
    sscanf(line, "%15s %31s %31s", op, s1, s2);
    if (!strcmp(op, "SEED")) { delete g; r.s = strtoull(s1, 0, 10); a.s = strtoull(s2, 0, 10); g = new Logic(pm, &r, pm, &a); printf("SEED"); state(*g); continue; }
    printf("%s", op);
    if (!strcmp(op, "N")) printf(" %d", g->newFish());
    else if (!strcmp(op, "T")) { TickResult t = g->tick(atof(s1), atoi(s2)); printf(" %d %d %d", t.dirtUp, t.grew, t.wantChanged); }
    else if (!strcmp(op, "CAN")) printf(" %d", g->canFeed(atoi(s1)));
    else if (!strcmp(op, "F")) { FeedResult f = g->startFeed(atoi(s1)); printf(" %d %s %d %d %d", f.willEat, cid(f.accident), f.gold, f.pellets, f.okawari); }
    else if (!strcmp(op, "E")) { EatResult e = g->eatPellet(); printf(" %d %d", e.poop, e.dirtUp); }
    else if (!strcmp(op, "R")) printf(" %d", g->pelletRotted());
    else if (!strcmp(op, "FF")) { GaugeResult o = g->finishFeed(atoi(s1), atoi(s2)); printf(" %d %d %d %d", o.gaugeUp, o.wantMet, o.combo, o.okawari); }
    else if (!strcmp(op, "C")) { CleanResult c = g->startClean(); printf(" %d %s", c.effective, cid(c.accident)); }
    else if (!strcmp(op, "CF")) { GaugeResult o = g->finishClean(); printf(" %d %d %d %d", o.gaugeUp, o.wantMet, o.combo, o.okawari); }
    else if (!strcmp(op, "RC")) printf(" %.17g", g->refuseChance());
    else if (!strcmp(op, "H")) { TouchResult t = g->startTouch(); printf(" %d %d %s %s", t.hungry, t.refused, t.reaction < 0 ? "-" : REACTION_IDS[t.reaction], cid(t.accident)); }
    else if (!strcmp(op, "HF")) { GaugeResult o = g->finishTouch(); printf(" %d %d %d %d", o.gaugeUp, o.wantMet, o.combo, o.okawari); }
    else if (!strcmp(op, "X")) { NetResult n = g->net(); printf(" %d %d %d", n.caught, n.smug, n.ignored); }
    else if (!strcmp(op, "P")) printf(" %d", g->press(btn(s1), atof(s2)));
    else if (!strcmp(op, "G")) printf(" %s", cid(g->gestureAccident(gest(s1))));
    else if (!strcmp(op, "V")) printf(" %s", cid(g->visitorAccident(vis(s1))));
    else if (!strcmp(op, "O")) printf(" %d", g->ateGold());
    else if (!strcmp(op, "S")) g->addStress(atof(s1));
    else if (!strcmp(op, "B")) printf(" %d", g->bonus(atoi(s1)));
    else if (!strcmp(op, "W")) printf(" %s", g->favorite() == CARE_NONE ? "-" : careName(g->favorite()));
    else if (!strcmp(op, "D")) printf(" %s", cid(g->decideEnding()));
    else if (!strcmp(op, "K")) g->die(causeById(s1));
    else if (!strcmp(op, "Q")) printf(" %d", g->record(causeById(s1)));
    else if (!strcmp(op, "QC")) printf(" %d", g->checkQuests());
    else if (!strcmp(op, "QE")) g->questEvent(!strcmp(s1, "event"));
    else if (!strcmp(op, "L")) printf(" %s", cid(g->leaning()));
    else if (!strcmp(op, "Y")) printf(" %s", TH[g->thought()]);
    else if (!strcmp(op, "CAND")) {
      Candidate c[16]; int n = g->candidates(g->s, c);
      for (int i = 0; i < n; i++) printf(" %s:%.17g", cid(c[i].id), c[i].w);
    } else if (!strcmp(op, "SL")) {
      uint8_t buf[512]; size_t n = g->save(buf, sizeof buf);
      PM r2 = r, a2 = a; Logic h(pm, &r2, pm, &a2);
      bool ok = h.load(buf, n);
      printf(" %d %d", (int)n > 0, ok && !memcmp(&h.s, &g->s, sizeof(Fish)) && h.zukan == g->zukan && h.lastEnding == g->lastEnding && h.fishNo == g->fishNo && h.stars == g->stars);
      g->load(buf, n);   // JS と同じく「保存→読み込み」で途中の世話の記録が消える
    }
    state(*g);
  }
  delete g;
  return 0;
}
