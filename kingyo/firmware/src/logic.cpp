// logic.cpp — src/logic.js を 1 行ずつ写したもの。数式・乱数を引く順番まで JS と同じにしてある。
// 変えるときは JS 側も同じに変え、node tools/logic_difftest.js で一致を確かめること。
#include "logic.h"
#include <math.h>
#include <string.h>
#include "fdpow.h"

namespace kingyo {

const Cause CAUSES[C_COUNT] = {
  {"instant", "即死", SUDDEN, FLOAT_UP}, {"poison", "毒入り", SUDDEN, FLOAT_UP}, {"frozen", "冷凍魚", SUDDEN, SINK},
  {"flower", "頭に開花", SUDDEN, FLOAT_UP}, {"burnt", "自分もこんがり", SUDDEN, SINK}, {"shock", "感電", SUDDEN, FLOAT_UP},
  {"sucked", "吸い込まれた", SUDDEN, GONE}, {"overpolished", "磨きすぎ", SUDDEN, FLOAT_UP}, {"cat", "猫の手だった", SUDDEN, GONE},
  {"bird", "鳥のおやつ", SUDDEN, GONE}, {"dizzy", "回りすぎ", SUDDEN, FLOAT_UP}, {"bubblegone", "泡と消えた", SUDDEN, GONE},
  {"floataway", "浮いたまま", SUDDEN, GONE}, {"netted", "すくえちゃった", SUDDEN, GONE},
  {"stuck", "ガラスに刺さった", SUDDEN, FLOAT_UP},
  {"knotted", "結んじゃった", SUDDEN, SINK}, {"flat", "ぺらぺら", SUDDEN, FLOAT_UP}, {"nowake", "起きなかった", SUDDEN, SINK},
  {"jumpout", "飛び出した", SUDDEN, GONE},
  {"abducted", "宇宙人にさらわれた", SUDDEN, GONE}, {"sushi", "寿司にされた", SUDDEN, GONE}, {"meteor", "隕石直撃", SUDDEN, SINK},
  {"possessed", "おばけになった", SUDDEN, GONE},
  {"fished", "釣られた", SUDDEN, GONE}, {"boiled", "のぼせた", SUDDEN, FLOAT_UP}, {"photo", "写真になった", SUDDEN, SINK},
  {"pigeon", "ハトにされた", SUDDEN, GONE},
  {"haircut", "散髪されすぎ", SUDDEN, FLOAT_UP}, {"squashed", "カメにつぶされた", SUDDEN, SINK},
  {"loach", "まねして抜けなくなった", SUDDEN, GONE}, {"catfish", "ナマズにのまれた", SUDDEN, GONE},
  {"kicked", "エビにけられた", SUDDEN, SINK},
  {"bug", "バグった", ENDING, FLOAT_UP}, {"duck", "アヒルに交代", ENDING, GONE}, {"moss", "コケまみれ", ENDING, SINK},
  {"stone", "緊張で石化", ENDING, SINK}, {"split", "分裂失敗", ENDING, FLOAT_UP}, {"skeleton", "空腹でスケルトン", ENDING, FLOAT_UP},
  {"overeat", "食べすぎ", ENDING, SINK}, {"fishman", "魚人なのに溺死", ENDING, FLOAT_UP},
  {"oldage", "大往生", ENDING, FLOAT_UP},
  {"dragon", "竜になった", ENDING, GONE}, {"golden", "純金になった", ENDING, SINK}, {"hermit", "人間不信", ENDING, SINK},
  {"giant", "巨大化", ENDING, STAY}, {"babies", "子だくさん", ENDING, FLOAT_UP},
  {"frog", "カエルにぱくっ", SUDDEN, GONE},
};

CauseId causeById(const char* id) {
  if (!id) return C_NONE;
  if (!strcmp(id, "shellhome")) return C_SQUASHED;   // 古い保存データの名前
  if (!strcmp(id, "cramped")) return C_GIANT;        // v23: 水槽がせまい → 巨大化
  for (int i = 0; i < C_COUNT; i++) if (!strcmp(CAUSES[i].id, id)) return (CauseId)i;
  return C_NONE;
}

uint64_t zukanFromLegacy(uint64_t old) {
  uint64_t z = 0;
  for (int i = 0; i < LEGACY_COUNT; i++) { int n = fromLegacy(i); if (n >= 0 && ((old >> i) & 1)) z |= 1ULL << n; }
  return z;
}

const char* const PERSONA_IDS[PERSONA_COUNT] = {"glutton", "clingy", "neat", "timid", "lazy", "showoff"};
const char* const PERSONA_NAMES[PERSONA_COUNT] = {"くいしんぼう", "あまえんぼう", "きれいずき", "ビビり", "のんびり", "おちょうしもの"};
const char* const REACTION_IDS[REACTION_COUNT] = {"pet", "jump", "spin", "bubble", "puff", "hoop", "deadplay", "ball",
  "limbo", "heartswim", "sing", "sumo", "rocket", "moonwalk"};


const Params P = {0.02, 0.004, 0.12, 0.012, 0.12, 0.06, 0.3, 0.35};

namespace {
struct TouchP { double cat, bird, dizzy, bubblegone, floataway, knotted, nowake, jumpout, rocketBird; };
const TouchP TOUCH_P = {0.035, 0.098, 0.075, 0.09, 0.105, 0.068, 0.09, 0.068, 0.075};
const CauseId FEED_ACC[5] = {C_POISON, C_FROZEN, C_FLOWER, C_BURNT, C_SHOCK};
const CauseId TOUCH_ACC[5] = {C_CAT, C_BIRD, C_DIZZY, C_BUBBLEGONE, C_FLOATAWAY};
const double PERSONA_W[PERSONA_COUNT][3] = {
  {1.6, 1, 0.9}, {1, 0.9, 1.6}, {1, 1.6, 0.9}, {1, 1, 1.3}, {0.8, 0.8, 0.8}, {1, 0.9, 1.4}};

inline double clampd(double v, double lo, double hi) { return v < lo ? lo : v > hi ? hi : v; }
inline double maxd(double a, double b) { return a > b ? a : b; }
inline double mind(double a, double b) { return a < b ? a : b; }

double touchP(CauseId id) {
  switch (id) {
    case C_CAT: return TOUCH_P.cat; case C_BIRD: return TOUCH_P.bird; case C_DIZZY: return TOUCH_P.dizzy;
    case C_BUBBLEGONE: return TOUCH_P.bubblegone; case C_FLOATAWAY: return TOUCH_P.floataway; case C_KNOTTED: return TOUCH_P.knotted;
    case C_NOWAKE: return TOUCH_P.nowake; case C_JUMPOUT: return TOUCH_P.jumpout;
    default: return P.touch;
  }
}
CauseId trickAcc(Reaction r) {
  switch (r) { case R_HOOP: return C_KNOTTED; case R_DEADPLAY: return C_NOWAKE; case R_ROCKET: return C_JUMPOUT; default: return C_NONE; }
}

// 結末の条件と重み（JS の ENDING_RULES と同じ順番）
struct Rule { CauseId id; double w; bool (*test)(const Fish&); };
const Rule ENDING_RULES[] = {
  {C_BUG, 0.109, [](const Fish&) { return true; }},
  {C_DUCK, 2000, [](const Fish& s) { return s.polishes >= 3 && s.touches <= 2; }},
  {C_DRAGON, 60.5, [](const Fish& s) { return s.feeds >= 3 && s.touches >= 3 && s.polishes >= 2 && s.wantsMet >= 3 && s.stress <= 25 && s.dirt == 0; }},
  {C_BABIES, 0.395, [](const Fish& s) { return (s.combos >= 1 || s.polishes >= 2) && s.feeds >= 2 && s.touches >= 2; }},
  {C_GOLDEN, 2.44, [](const Fish& s) { return s.goldEaten >= 1 && s.starveTime == 0; }},
  {C_MOSS, 0.533, [](const Fish& s) { return s.polishes == 0 || s.dirt >= 2 || (s.dirt >= 1 && s.polishes <= 1); }},
  {C_STONE, 64.4, [](const Fish& s) { return (s.stress >= 28 || s.maxStress >= 35) && !(s.polishes >= 3 && s.touches <= 2); }},
  {C_SPLIT, 1.3, [](const Fish& s) { return s.touches <= 1 && s.feeds <= 4; }},
  {C_HERMIT, 21.5, [](const Fish& s) { return s.netCount >= 2; }},
  {C_SKELETON, 1.03, [](const Fish& s) { return s.feeds <= 2 || (s.swimTime > 0 && s.starveTime >= s.swimTime * 0.08); }},
  {C_GIANT, 0.558, [](const Fish& s) { return s.feeds >= 4 && s.touches >= 4; }},
  {C_OVEREAT, 1.07, [](const Fish& s) { return s.feeds >= 6 && s.satiety >= 10; }},
  {C_FISHMAN, 1.58, [](const Fish& s) { return s.touches >= 6; }},
  {C_OLDAGE, 0.139, [](const Fish&) { return true; }},
};
const int RULE_N = sizeof(ENDING_RULES) / sizeof(ENDING_RULES[0]);

}  // namespace

Logic::Logic(RandFn rng, void* rngCtx, RandFn aux, void* auxCtx) : rng_(rng), rngCtx_(rngCtx), aux_(aux), auxCtx_(auxCtx) {
  freshFish();
  memset(pressN_, 0, sizeof(pressN_));
}

void Logic::freshFish() {
  Fish& f = s;
  memset(&f, 0, sizeof(f));
  f.satiety = INIT_SATIETY; f.stress = INIT_STRESS; f.maxStress = 20;
  f.want = CARE_NONE; f.wantLeft = 3;
  f.phase = ALIVE; f.cause = C_NONE; f.persona = P_NONE; f.color = -1;
}

bool Logic::addDirt(int n) { double b = s.dirt; s.dirt = clampd(s.dirt + n, 0, DIRT_MAX); return s.dirt > b; }
bool Logic::gaugeUp() { double b = s.gauge; s.gauge = clampd(s.gauge + 1, 0, GAUGE_MAX); return s.gauge > b; }

void Logic::needScores(double sc[3]) const {
  const double one[3] = {1, 1, 1};
  const double* pw = s.persona >= 0 ? PERSONA_W[s.persona] : one;
  double hunger = 1 - s.satiety / SATIETY_MAX;
  double lonely = maxd(s.stress / 100, mind(1, s.sinceTouch / 60) * 0.7);
  sc[FEED] = fdpow(hunger, 1.3) * pw[FEED];
  sc[CLEAN] = mind(1, s.dirt / 3) * pw[CLEAN];
  sc[TOUCH] = lonely * pw[TOUCH];
  for (int k = 0; k < 3; k++) if (s.wantCool[k] > 0) sc[k] *= 0.3;
}

void Logic::pickWant() {
  double sc[3]; needScores(sc);
  Care best = CARE_NONE; double bv = 0.3;
  for (int k = 0; k < 3; k++) if (sc[k] > bv) { best = (Care)k; bv = sc[k]; }
  if (s.want != CARE_NONE && best != s.want && sc[s.want] >= 0.3 && bv - sc[s.want] < 0.1) best = s.want;
  s.want = best; s.wantScore = best == CARE_NONE ? 0 : sc[best];
  s.wantLeft = 4;
}

void Logic::careDone(Care kind, GaugeResult& out) {
  if (s.want == kind) { out.wantMet = true; s.wantsMet++; gaugeUp(); s.wantCool[kind] = 8; s.want = CARE_NONE; pickWant(); }
  bool has = false;
  for (int i = 0; i < s.comboN; i++) if (s.combo[i] == kind) has = true;
  if (has) { s.combo[0] = kind; s.comboN = 1; } else s.combo[s.comboN++] = kind;
  if (s.comboN == 3) { out.combo = true; s.combos++; s.comboN = 0; gaugeUp(); }
}

bool Logic::newFish() {
  freshFish();
  fishNo++;
  pendFeed_ = pendClean_ = pendTouch_ = false;
  memset(pressN_, 0, sizeof(pressN_));
  bool instantDeath = rng() < P.instant;
  s.persona = (Persona)(int)floor(aux() * (int)PERSONA_COUNT);
  // お題：まだ見ていない「回数で決まる結末」を 1 つ目標にする。全部見ていたら餌・掃除・ふれあいの回数（aux は 3 回使う）
  double a[3]; for (int i = 0; i < 3; i++) a[i] = aux();
  CauseId rest[GOAL_N]; int nr = 0;
  for (int i = 0; i < GOAL_N; i++) if (!inZukan(GOAL_ENDINGS[i])) rest[nr++] = GOAL_ENDINGS[i];
  if (nr) { s.questN = 1; s.quests[0] = (int8_t)rest[(int)floor(a[0] * nr)]; s.qDone = goalMet(s) ? 1 : 0; }   // 「以下」の目標は最初から満たしている（そのときは光らせない）
  else for (int i = 0; i < 3; i++) s.quests[s.questN++] = (int8_t)(1 + (int)floor(a[i] * QUEST_MAX[i]));
  if (instantDeath) { s.phase = DEAD; s.cause = C_INSTANT; }
  return instantDeath;
}

TickResult Logic::tick(double dt, bool swimming) {
  TickResult out = {false, false, false};
  if (!alive() || !(dt > 0)) return out;
  if (s.okawariLeft > 0) s.okawariLeft = maxd(0, s.okawariLeft - dt);
  if (s.stress > s.maxStress) s.maxStress = s.stress;
  s.sinceTouch += dt;
  for (int k = 0; k < 3; k++) s.wantCool[k] = maxd(0, s.wantCool[k] - dt);
  s.wantLeft -= dt;
  if (s.wantLeft <= 0) { Care w0 = s.want; pickWant(); out.wantChanged = s.want != w0; }
  if (s.persona == NEAT && s.dirt >= 3) s.stress = clampd(s.stress + dt * 0.5, 0, STRESS_MAX);
  if (!swimming) return out;
  s.swimTime += dt;
  s.growAcc = s.growAcc + dt;
  while (s.growAcc >= GROW_SEC) { s.growAcc -= GROW_SEC; if (gaugeUp()) out.grew = true; }
  if (s.satiety >= SATIETY_MAX - 3) s.fullTime += dt;
  double drop = dt / HUNGER_SEC * (s.persona == GLUTTON ? 1.3 : s.persona == LAZY ? 0.7 : 1);
  if (s.satiety >= drop) s.satiety -= drop;
  else { s.starveTime += dt - s.satiety / (drop / dt); s.satiety = 0; }
  s.dirtAcc += dt;
  while (s.dirtAcc >= DIRT_SWIM) { s.dirtAcc -= DIRT_SWIM; if (addDirt(1)) out.dirtUp = true; }
  return out;
}

bool Logic::canFeed(int pelletsOnField) const { return alive() && pelletsOnField + 3 <= FIELD_MAX; }

FeedResult Logic::startFeed(int pendingEdible) {
  s.netEscapes = 0; s.touchStreak = 0;
  if (s.okawariLeft > 0 && !s.okawariUsed) { s.okawariLeft = 0; s.okawariUsed = true; s.okawariFed = 0; s.okawaris++; }
  bool okaRoom = s.okawariUsed && s.okawariFed + pendingEdible + 3 <= 9;
  bool willEat = s.satiety + pendingEdible + 1 <= SATIETY_MAX + EAT_MARGIN || okaRoom;
  CauseId accident = C_NONE;
  if (willEat) {
    double r = rng();
    if (r < P.feedEach * 5) accident = FEED_ACC[(int)floor(r / P.feedEach)];
  }
  pendFeed_ = true; pendFeedOk_ = s.okawariUsed;
  bool gold = willEat && accident == C_NONE && aux() < 0.04;
  FeedResult res = {willEat, accident, gold, 3, s.okawariUsed && willEat};
  return res;
}

EatResult Logic::eatPellet() {
  EatResult out = {false, false};
  if (s.okawariUsed) {
    if (s.okawariFed >= 9) return out;
    s.okawariFed++;
  }
  s.satiety = mind(SATIETY_MAX, s.satiety + 1);
  s.totalEaten++;
  s.pelletCount++;
  if (s.pelletCount % 9 == 0) {
    out.poop = true;
    s.poopCount++;
    if (++s.poopToDirt >= 2) { s.poopToDirt = 0; out.dirtUp = addDirt(1); }
  }
  return out;
}

bool Logic::pelletRotted() {
  if (++s.rotToDirt >= 9) { s.rotToDirt = 0; return addDirt(1); }
  return false;
}

GaugeResult Logic::finishFeed(bool ateAll3, bool morePending) {
  GaugeResult out = {false, false, false, false};
  bool wasOkawari = s.okawariUsed;
  pendFeed_ = false;
  if (!morePending) s.okawariUsed = false;
  if (!alive()) return out;
  if (ateAll3) {
    out.gaugeUp = gaugeUp();
    s.feeds++;
    careDone(FEED, out);
    if (!wasOkawari && !morePending && rng() < 0.25) { out.okawari = true; s.okawariLeft = 10; }
  }
  return out;
}

CleanResult Logic::startClean() {
  s.netEscapes = 0; s.touchStreak = 0;
  s.polishes++;
  bool effective = s.dirt >= 1;
  CauseId accident = C_NONE;
  if (effective) { if (rng() < P.cleanEach) accident = C_SUCKED; }
  else if (rng() < P.overpolish) accident = C_OVERPOLISHED;
  pendClean_ = true; pendCleanEff_ = effective;
  CleanResult res = {effective, accident};
  return res;
}

GaugeResult Logic::finishClean() {
  GaugeResult out = {false, false, false, false};
  bool eff = pendClean_ ? pendCleanEff_ : s.dirt >= 1;
  pendClean_ = false;
  if (!alive()) return out;
  if (eff) { addDirt(-1); s.cleaned++; s.stress = clampd(s.stress + (s.persona == TIMID ? 22 : 15), 0, STRESS_MAX); }
  else { s.stress = clampd(s.stress + 5, 0, STRESS_MAX); return out; }
  out.gaugeUp = gaugeUp();
  careDone(CLEAN, out);
  return out;
}

double Logic::refuseChance() const {
  int k = s.touchStreak - (s.persona == CLINGY ? 1 : 0);
  return k >= 3 ? mind(0.7, 0.3 + 0.2 * (k - 3)) : 0;
}

TouchResult Logic::startTouch() {
  s.netEscapes = 0;
  if (s.sinceTouch > 20) s.touchStreak = 0;
  s.sinceTouch = 0;
  if (s.satiety <= 0) {
    pendTouch_ = true; pendTouchHungry_ = true; pendTouchRefused_ = false;
    TouchResult r = {true, false, R_NONE, C_NONE}; return r;
  }
  if (refuseChance() > 0 && rng() < refuseChance()) {
    pendTouch_ = true; pendTouchHungry_ = false; pendTouchRefused_ = true;
    TouchResult r = {false, true, R_NONE, C_NONE}; return r;
  }
  double wPet = (s.touchStreak == 0 ? 0.5 : 1 + s.stress / 25 + s.touchStreak * 0.5) + (s.persona == LAZY ? 2 : 0);
  double wTrick = s.persona == SHOWOFF ? 2 : 1;
  double x = rng() * (wPet + (REACTION_COUNT - 1) * wTrick);
  Reaction reaction = R_PET;
  if (x >= wPet) {
    double k = floor((x - wPet) / wTrick);
    reaction = (Reaction)(1 + (int)mind(REACTION_COUNT - 2, k));
  }
  int ai = reaction;
  CauseId accId = ai < 5 ? TOUCH_ACC[ai] : trickAcc(reaction);
  if (causeHidden(accId)) accId = C_NONE;   // 2026-12-21: 隠した死に方（鳥・結んじゃった）は起きない
  double roll = accId != C_NONE ? rng() : 1;
  double firstChance = accId != C_NONE ? touchP(accId) : P.touch;
  if (accId == C_JUMPOUT && s.touchStreak >= 3) firstChance *= 2;   // 2026-12-21: はしゃぎすぎ（続けてふれあう）と飛び出しやすい
  CauseId accident = roll < firstChance ? accId : C_NONE;
  if (accident == C_NONE && reaction == R_ROCKET && !causeHidden(C_BIRD) && roll < firstChance + TOUCH_P.rocketBird) accident = C_BIRD;
  pendTouch_ = true; pendTouchHungry_ = false; pendTouchRefused_ = false;
  if (reaction != R_PET) s.tricks++;
  TouchResult r = {false, false, reaction, accident};
  return r;
}

GaugeResult Logic::finishTouch() {
  GaugeResult out = {false, false, false, false};
  bool hungry = pendTouch_ ? pendTouchHungry_ : s.satiety <= 0;
  bool refused = pendTouch_ && pendTouchRefused_;
  pendTouch_ = false;
  if (refused) { s.stress = clampd(s.stress + 5, 0, STRESS_MAX); return out; }
  if (!alive() || hungry) return out;
  s.touchStreak++;
  out.gaugeUp = gaugeUp();
  s.touches++;
  careDone(TOUCH, out);
  s.stress = clampd(s.stress - 15, 0, STRESS_MAX);
  s.satiety = maxd(0, s.satiety - 1);
  return out;
}

NetResult Logic::net() {
  NetResult r = {false, false, false};
  if (!alive()) { r.ignored = true; return r; }
  s.netCount++;
  if (rng() < P.net) { s.netEscapes = 0; r.caught = true; return r; }
  s.netEscapes++;
  if (s.netEscapes >= 3) { r.smug = true; s.smugCount++; s.netEscapes = 0; }
  return r;
}

bool Logic::press(Button b, double tSec) {
  double* log = pressLog_[b]; uint8_t& n = pressN_[b];
  if (n >= 8) { memmove(log, log + 1, sizeof(double) * 7); n = 7; }   // JS では起きない（4件で空になる）が念のため
  log[n++] = tSec;
  int drop = 0;
  while (drop < n && tSec - log[drop] > 1) drop++;
  if (drop) { memmove(log, log + drop, sizeof(double) * (n - drop)); n -= drop; }
  if (n >= 4) { s.bugPoints++; n = 0; return true; }
  return false;
}

CauseId Logic::gestureAccident(Gesture g) {
  static const CauseId GA[5] = {C_STUCK, C_NONE, C_KNOTTED, C_FLAT, C_NOWAKE};   // 2026-12-21: しゃっくりの事故（しゃっくりで昇天）はなくした
  if (g >= G_OTHER || GA[g] == C_NONE || causeHidden(GA[g]) || !alive()) return C_NONE;   // 2026-12-21: 結んじゃった・ぺらぺらは隠した
  return rng() < P.gesture ? GA[g] : C_NONE;
}

CauseId Logic::visitorResult(Visitor v, bool ok) {
  static const CauseId VA[V_OTHER] = {C_HAIRCUT, C_SQUASHED, C_LOACH, C_CATFISH, C_KICKED, C_FROG};
  if (!alive()) return C_NONE;
  if (ok) { s.friends++; return C_NONE; }
  return v < V_OTHER ? VA[v] : C_NONE;
}

int Logic::ateGold() { s.goldEaten++; return bonus(2); }
void Logic::addStress(double n) { s.stress = clampd(s.stress + n, 0, STRESS_MAX); if (s.stress > s.maxStress) s.maxStress = s.stress; }
int Logic::bonus(int n) { int up = 0; for (int i = 0; i < n; i++) if (gaugeUp()) up++; return up; }
Care Logic::favorite() const { return s.persona == GLUTTON ? FEED : s.persona == CLINGY ? TOUCH : s.persona == NEAT ? CLEAN : CARE_NONE; }

int Logic::candidates(const Fish& st, Candidate* out) const {
  int n = 0;
  for (int i = 0; i < RULE_N; i++) {
    const Rule& r = ENDING_RULES[i];
    if (causeHidden(r.id) || !r.test(st)) continue;   // 2026-12-21: アヒル・人間不信は隠した
    double w = r.w;
    if (r.id == C_BUG) w *= mind(400, fdpow(1 + st.bugPoints, 2));
    if (!inZukan(r.id)) w *= st.questN == 3 && st.qDone == 7 ? 4 : 2;
    if (r.id == lastEnding) w *= 0.5;
    out[n].id = r.id; out[n].w = w; n++;
  }
  return n;
}

CauseId Logic::leaning() const {
  double k = GAUGE_MAX / maxd(1, s.gauge);
  Fish p = s;
  p.maxStress = maxd(s.maxStress, s.stress);
  auto rnd = [](double v) { return (int)floor(v + 0.5); };
  p.feeds = rnd(s.feeds * k); p.touches = rnd(s.touches * k); p.polishes = rnd(s.polishes * k);
  p.combos = rnd(s.combos * k); p.wantsMet = rnd(s.wantsMet * k); p.netCount = rnd(s.netCount * k);
  if (goalMet(p)) return goal();   // その28: 目標を満たしそうなら、その結末の姿に寄せる
  Candidate c[RULE_N]; int n = candidates(p, c);
  CauseId best = C_NONE; double bw = 0;
  for (int i = 0; i < n; i++) {
    if (c[i].id == C_BUG || c[i].id == C_OLDAGE) continue;
    if (best == C_NONE || c[i].w > bw) { best = c[i].id; bw = c[i].w; }
  }
  return best == C_NONE ? C_OLDAGE : best;
}

CauseId Logic::decideEnding() {
  if (s.stress > s.maxStress) s.maxStress = s.stress;
  s.reachedFull = true; s.phase = ENDING_PHASE; checkQuests();
  if (goalMet(s) && rng() < GOAL_P) { s.phase = ENDING_PHASE; s.cause = goal(); return s.cause; }   // その28: 目標の結末
  Candidate c[RULE_N]; int n = candidates(s, c);
  double sum = 0; for (int i = 0; i < n; i++) sum += c[i].w;
  double x = rng() * sum; CauseId id = c[n - 1].id;
  for (int i = 0; i < n; i++) { if (x < c[i].w) { id = c[i].id; break; } x -= c[i].w; }
  s.phase = ENDING_PHASE;
  s.cause = id;
  return id;
}

void Logic::die(CauseId id) {
  s.phase = DEAD;
  s.cause = id;
  pendFeed_ = pendClean_ = pendTouch_ = false;
}

bool Logic::record(CauseId id) {
  bool isNew = id >= 0 && !inZukan(id);
  if (id >= 0) zukan |= 1ULL << id;
  lastEnding = id;
  if (s.phase == ENDING_PHASE) s.phase = DONE;
  return isNew;
}

int Logic::thought() const {
  if (!alive()) return 0;
  if (s.satiety <= 0) return 1;
  if (s.dirt >= 3) return 2;
  if (s.stress >= 80) return 3;
  if (s.stress <= 10) return 4;
  return 0;
}

void Logic::questEvent(bool isEvent) { if (!alive()) return; if (isEvent) s.evOk++; else s.friends++; }
bool Logic::goalMet(const Fish& st) const {
  if (st.questN != 1) return false;
  for (int i = 0; i < RULE_N; i++) if (ENDING_RULES[i].id == st.quests[0]) return ENDING_RULES[i].test(st);
  return false;
}

uint8_t Logic::checkQuests() {
  uint8_t got = 0;
  if (s.phase != ALIVE && s.phase != ENDING_PHASE) return got;
  if (s.questN == 1) {   // 目標の結末：今条件を満たしていれば bit0。満たしたばかりなら got に返す（「以下」の条件は外れることもある）
    bool m = goalMet(s);
    if (m && !(s.qDone & 1)) { got = 1; stars++; }
    s.qDone = m ? 1 : 0;
    return got;
  }
  for (int i = 0; i < s.questN; i++)
    if (!(s.qDone & (1 << i)) && questProgress(i) >= s.quests[i]) { s.qDone |= 1 << i; stars++; got |= 1 << i; }
  return got;
}

int Logic::zukanCount() const { int n = 0; for (int i = 0; i < C_COUNT; i++) if (!causeHidden(i)) n += (zukan >> i) & 1; return n; }   // 隠したものは数えない（ビットはセーブに残す）

// 保存の形：'K''G' 版(2) 図鑑(8) 前回(1) 何匹目(4) 魚の大きさ(2) 魚(そのまま)
size_t Logic::saveSize() const { return 2 + 2 + 8 + 1 + 4 + 4 + 2 + sizeof(Fish); }

size_t Logic::save(uint8_t* buf, size_t cap) const {
  size_t need = saveSize();
  if (cap < need) return 0;
  uint8_t* p = buf;
  *p++ = 'K'; *p++ = 'G';
  uint16_t v = SAVE_VERSION; memcpy(p, &v, 2); p += 2;
  memcpy(p, &zukan, 8); p += 8;
  *p++ = (uint8_t)lastEnding;
  int32_t no = fishNo; memcpy(p, &no, 4); p += 4;
  int32_t st = stars; memcpy(p, &st, 4); p += 4;
  uint16_t fs = sizeof(Fish); memcpy(p, &fs, 2); p += 2;
  memcpy(p, &s, sizeof(Fish));
  return need;
}

bool Logic::load(const uint8_t* buf, size_t len) {
  if (len != saveSize() || buf[0] != 'K' || buf[1] != 'G') return false;
  const uint8_t* p = buf + 2;
  uint16_t v; memcpy(&v, p, 2); p += 2;
  if (v != SAVE_VERSION && v != 3) return false;
  uint64_t z; memcpy(&z, p, 8); p += 8;
  int8_t le = (int8_t)*p++;
  bool legacy = v == 3;   // 49 種の並び：図鑑・最後の結末・死因・目標の結末を今の番号に読みかえる
  int32_t no; memcpy(&no, p, 4); p += 4;
  int32_t st; memcpy(&st, p, 4); p += 4;
  uint16_t fs; memcpy(&fs, p, 2); p += 2;
  if (fs != sizeof(Fish)) return false;
  Fish f; memcpy(&f, p, sizeof(Fish));
  if (legacy) {
    z = zukanFromLegacy(z); le = (int8_t)fromLegacy(le);
    f.cause = (CauseId)fromLegacy(f.cause);
    if (f.questN == 1) f.quests[0] = (int8_t)fromLegacy(f.quests[0]);
  }
  if (f.cause >= C_COUNT || f.persona >= PERSONA_COUNT || f.comboN > 3 || f.questN > 3) return false;
  // その25 より前のセーブは quests にお題の番号（0〜10）が入っている。図鑑を消さないよう、目標回数に読みかえる
  if (f.questN == 1) {   // 目標の結末：一覧にない番号なら目標なしにする
    bool ok = false; for (int i = 0; i < GOAL_N; i++) if (f.quests[0] == GOAL_ENDINGS[i]) ok = true;
    if (!ok) f.questN = 0;
  } else if (f.questN == 2) f.questN = 0;
  else for (int i = 0; i < f.questN; i++) if (f.quests[i] < 1 || f.quests[i] > QUEST_MAX[i]) f.quests[i] = (int8_t)(1 + (f.quests[i] & 0x7f) % QUEST_MAX[i]);
  zukan = z & ((1ULL << C_COUNT) - 1);
  lastEnding = le >= 0 && le < C_COUNT ? (CauseId)le : C_NONE;
  fishNo = no; stars = st;
  s = f;
  s.qDone = 0;   // 達成のしるしは今の回数から付け直す（前の形のお題の達成は持ちこさない）
  if (s.questN == 1) s.qDone = goalMet(s) ? 1 : 0;
  else for (int i = 0; i < s.questN; i++) if (questProgress(i) >= s.quests[i]) s.qDone |= 1 << i;
  pendFeed_ = pendClean_ = pendTouch_ = false;
  return true;
}

}  // namespace kingyo
