// logic.h — bye bye 金魚 のルール・確率エンジン（src/logic.js を C++ に移したもの）
// ESP32-S3（Arduino / ESP-IDF）とパソコン（g++）の両方で使える。描画・タイマー・保存先は持たない。
// 乱数は Logic を作るときに渡す関数だけを使う（0以上1未満の double を返す）。
// JS 版と1手ごとに同じ結果になることを tools/logic_difftest.js で確かめている。
#pragma once
#include <stdint.h>
#include <stddef.h>

namespace kingyo {

enum Kind : uint8_t { SUDDEN, ENDING };
enum FloatType : uint8_t { FLOAT_UP, SINK, GONE, STAY };
struct Cause { const char* id; const char* name; Kind kind; FloatType fl; };
// 図鑑の順番（JS の CAUSE_TABLE と同じ並び）。番号が図鑑の No.-1
enum CauseId : int8_t {
  C_NONE = -1,
  C_INSTANT, C_POISON, C_FROZEN, C_FLOWER, C_BURNT, C_SHOCK, C_SUCKED, C_OVERPOLISHED, C_CAT, C_BIRD,
  C_DIZZY, C_BUBBLEGONE, C_FLOATAWAY, C_NETTED, C_STUCK, C_KNOTTED, C_FLAT, C_NOWAKE, C_JUMPOUT,
  C_ABDUCTED, C_SUSHI, C_METEOR, C_POSSESSED, C_FISHED, C_BOILED, C_PHOTO, C_PIGEON, C_HAIRCUT,
  C_SQUASHED, C_LOACH, C_CATFISH, C_KICKED, C_BUG, C_DUCK, C_MOSS, C_STONE, C_SPLIT,
  C_SKELETON, C_OVEREAT, C_FISHMAN, C_OLDAGE, C_DRAGON, C_GOLDEN, C_HERMIT, C_GIANT, C_BABIES,
  C_FROG,   // 図鑑の番号を変えないよう、あとから足した死に方は最後に
  C_COUNT
};
extern const Cause CAUSES[C_COUNT];
CauseId causeById(const char* id);
// 2026-12-21: 死因 15「しゃっくりで昇天」・28「星になった」を消して、図鑑の番号を詰めた（49 → 47）。
// それより前の番号（49 種）を「古い番号」と呼ぶ。焼いた絵（cards_data.h・recipe 以外）と古いセーブはこの並び
constexpr int LEGACY_COUNT = 49;
constexpr int legacyIndex(int id) { return id < 0 ? -1 : id < 15 ? id : id < 27 ? id + 1 : id + 2; }   // 今の番号 → 古い番号
constexpr int fromLegacy(int old) { return old < 0 || old >= LEGACY_COUNT || old == 15 || old == 28 ? -1 : old < 15 ? old : old < 28 ? old - 1 : old - 2; }   // 古い番号 → 今の番号（消したものは -1）
uint64_t zukanFromLegacy(uint64_t old);   // 古い並びの図鑑のビットを今の並びに読みかえる（消した 2 つは落とす）

// 2026-12-21: 死に方を 47 → 40 種に。消す 7 種は番号もセーブもそのままで「隠す」（起きない・図鑑に出ない・数えない）。
// 画面に出す番号（図鑑の No.・カードの番号）だけ 1〜SHOWN_COUNT に詰める。もどすときは causeHidden から外すだけ
constexpr bool causeHidden(int id) {
  return id == C_BIRD || id == C_KNOTTED || id == C_FLAT || id == C_METEOR || id == C_PIGEON || id == C_DUCK || id == C_HERMIT;
}
constexpr int shownNo(int id) {   // 今の番号 → 画面の番号（1 から）。隠したものと範囲の外は 0
  if (id < 0 || id >= C_COUNT || causeHidden(id)) return 0;
  int n = 0; for (int i = 0; i <= id; i++) if (!causeHidden(i)) n++;
  return n;
}
constexpr int SHOWN_COUNT = shownNo(C_COUNT - 1);
constexpr int shownToId(int k) {   // 画面の並びの k 番目（0 から） → 今の番号。範囲の外は -1
  for (int i = 0, n = 0; i < C_COUNT; i++) if (!causeHidden(i)) { if (n == k) return i; n++; }
  return -1;
}
static_assert(SHOWN_COUNT == 40, "死に方は 40 種");

enum Care : int8_t { CARE_NONE = -1, FEED = 0, CLEAN = 1, TOUCH = 2 };
enum Persona : int8_t { P_NONE = -1, GLUTTON, CLINGY, NEAT, TIMID, LAZY, SHOWOFF, PERSONA_COUNT };
extern const char* const PERSONA_IDS[PERSONA_COUNT];
extern const char* const PERSONA_NAMES[PERSONA_COUNT];
enum Phase : uint8_t { ALIVE, DEAD, ENDING_PHASE, DONE };
enum Reaction : int8_t {
  R_NONE = -1, R_PET, R_JUMP, R_SPIN, R_BUBBLE, R_PUFF, R_HOOP, R_DEADPLAY, R_BALL,
  R_LIMBO, R_HEARTSWIM, R_SING, R_SUMO, R_ROCKET, R_MOONWALK, REACTION_COUNT
};
extern const char* const REACTION_IDS[REACTION_COUNT];
enum Gesture : uint8_t { G_BONK, G_HICCUP, G_TAIL, G_SNEEZE, G_NAP, G_OTHER };
enum Visitor : uint8_t { V_CRAB, V_TURTLE, V_LOACH, V_CATFISH, V_SHRIMP, V_FROG, V_OTHER };
enum Button : uint8_t { B_FEED, B_CLEAN, B_TOUCH, B_NET, BUTTON_COUNT };

// 数字の決まり（logic.js と同じ値）
struct Params { double instant, feedEach, cleanEach, overpolish, touch, net, gesture, visit; };
extern const Params P;
constexpr double GROW_SEC = 3, HUNGER_SEC = 5, DIRT_SWIM = 38;   // v24: 寿命を約半分に
constexpr int GAUGE_MAX = 15, SATIETY_MAX = 18, FIELD_MAX = 15, EAT_MARGIN = 3, DIRT_MAX = 4;
constexpr double STRESS_MAX = 100, INIT_SATIETY = 10, INIT_STRESS = 20;

// 1匹ぶんの状態（JS の freshFish と同じ項目）
struct Fish {
  double gauge, satiety, dirt, dirtAcc; int poopToDirt, rotToDirt;
  double stress; int feeds, polishes, touches;
  double swimTime, starveTime; int netEscapes, smugCount, touchStreak; double maxStress; int netCount; double fullTime, sinceTouch;
  Care want; double wantScore, wantLeft; double wantCool[3]; int8_t combo[3]; uint8_t comboN; int wantsMet, combos;
  int totalEaten, poopCount, pelletCount;
  double okawariLeft; bool okawariUsed; int okawariFed, goldEaten;
  int bugPoints; Phase phase; CauseId cause; Persona persona; int8_t color; double growAcc; int careN;
  int8_t quests[3]; uint8_t questN, qDone; int tricks, cleaned, friends, evOk, okawaris; bool reachedFull;   // v24: お題。その25 から quests[i] は餌・掃除・ふれあいの目標回数（1〜3）
};

// その25: お題は文字をやめ、おせわ 3 つ（餌・掃除・ふれあい）の回数にした。quests[i] が目標、questProgress(i) が今の回数
constexpr int QUEST_MAX[3] = {3, 2, 3};   // 目標の最大（餌はやりすぎると死ぬので 3 まで、掃除はよごれないとできないので 2 まで）
// その28: 金魚が来たときの目標は「まだ見ていない結末 1 つのおしかた」。questN == 1 のとき quests[0] がその結末の番号
//   （おせわの回数で決まる結末だけ。全部見たら、その25 の回数の目標 questN == 3 にもどる）
constexpr CauseId GOAL_ENDINGS[] = {C_MOSS, C_STONE, C_SPLIT, C_SKELETON, C_OVEREAT, C_FISHMAN, C_DRAGON, C_GIANT, C_BABIES};   // 2026-12-21: アヒル・人間不信は隠したので外した
constexpr int GOAL_N = sizeof(GOAL_ENDINGS) / sizeof(GOAL_ENDINGS[0]);
constexpr double GOAL_P = 0.8;   // 満タンのとき目標の結末の条件を満たしていれば、この割合でその結末にする（残りはふつうのくじ。重みの倍率では、アヒル 2000 などに負けて 3〜5 割にしかならなかった）

// 結果の受け渡し
struct FeedResult { bool willEat; CauseId accident; bool gold; int pellets; bool okawari; };
struct EatResult { bool poop, dirtUp; };
struct GaugeResult { bool gaugeUp, wantMet, combo, okawari; };
struct CleanResult { bool effective; CauseId accident; };
struct TouchResult { bool hungry, refused; Reaction reaction; CauseId accident; };
struct NetResult { bool caught, smug, ignored; };
struct TickResult { bool dirtUp, grew, wantChanged; };
struct Candidate { CauseId id; double w; };

typedef double (*RandFn)(void* ctx);

class Logic {
 public:
  Fish s;
  CauseId lastEnding = C_NONE;
  uint64_t zukan = 0;      // 図鑑：ビット i が CAUSES[i]
  int fishNo = 0;
  uint8_t gifts = 0;        // お客さんからもらった飾り：ビット i が お客さん i（Game::VisKind の順）。セーブする
  int stars = 0;           // v24: お題の達成数（ずっと数える）

  Logic(RandFn rng, void* rngCtx, RandFn aux, void* auxCtx);
  bool newFish();          // 戻り値：登場即死か
  TickResult tick(double dt, bool swimming);
  bool canFeed(int pelletsOnField) const;
  FeedResult startFeed(int pendingEdible);
  EatResult eatPellet();
  bool pelletRotted();
  GaugeResult finishFeed(bool ateAll3, bool morePending);
  CleanResult startClean();
  GaugeResult finishClean();
  double refuseChance() const;
  TouchResult startTouch();
  GaugeResult finishTouch();
  NetResult net();
  bool press(Button b, double tSec);   // 戻り値：連打ポイントが入ったか
  CauseId gestureAccident(Gesture g);
  CauseId visitorResult(Visitor v, bool ok);   // お客さんとのふれあい：ok なら なかよし、だめなら事故の死因（タニシは C_NONE）
  int ateGold();
  void addStress(double n);
  int bonus(int n);
  Care favorite() const;
  bool isFull() const { return s.gauge >= GAUGE_MAX; }
  int candidates(const Fish& st, Candidate* out) const;   // out は 14 以上の長さ
  CauseId leaning() const;
  CauseId decideEnding();
  void die(CauseId id);
  bool record(CauseId id);  // 戻り値：図鑑に新しく載ったか
  int thought() const;      // 0なし 1=food 2=dirty 3=angry 4=heart
  bool inZukan(CauseId id) const { return id >= 0 && (zukan >> id) & 1ULL; }
  int zukanCount() const;
  // お題。checkQuests は新しく達成したお題の番号をビットで返す（bit i = i 番目。0=餌 1=掃除 2=ふれあい）
  int questProgress(int i) const { return i == 0 ? s.feeds : i == 1 ? s.cleaned : s.touches; }
  int questLeft(int i) const { int k = s.quests[i] - questProgress(i); return k > 0 ? k : 0; }
  void questEvent(bool isEvent);   // true=イベントをのりきった false=お客さんとなかよし
  uint8_t checkQuests();
  bool allQuests() const { return s.questN == 3 ? s.qDone == 7 : s.questN == 1 && s.qDone == 1; }
  CauseId goal() const { return s.questN == 1 ? (CauseId)s.quests[0] : C_NONE; }
  bool goalMet(const Fish& st) const;   // 目標の結末の条件を今満たしているか

  // 保存（ESP32 では Preferences / NVS に、このバイト列をそのまま書く）
  static constexpr uint16_t SAVE_VERSION = 4;   // 2026-12-21: 死因を 2 つ消して 47 種に。3（49 種の並び）も読める
  size_t saveSize() const;
  size_t save(uint8_t* buf, size_t cap) const;
  bool load(const uint8_t* buf, size_t len);

 private:
  RandFn rng_; void* rngCtx_; RandFn aux_; void* auxCtx_;
  bool pendFeed_ = false, pendFeedOk_ = false;
  bool pendClean_ = false, pendCleanEff_ = false;
  bool pendTouch_ = false, pendTouchHungry_ = false, pendTouchRefused_ = false;
  double pressLog_[BUTTON_COUNT][8]; uint8_t pressN_[BUTTON_COUNT];
  double rng() { return rng_(rngCtx_); }
  double aux() { return aux_(auxCtx_); }
  bool alive() const { return s.phase == ALIVE; }
  bool addDirt(int n);
  bool gaugeUp();
  void needScores(double sc[3]) const;
  void pickWant();
  void careDone(Care kind, GaugeResult& out);
  void freshFish();
};

}  // namespace kingyo
