// game.h — main.js（GoldfishGame）の C++ 版。状態・入力・更新・描画
#pragma once
#include <string>
#include <climits>
#include <cmath>
#include <vector>
#include <memory>
#include <functional>
#include "canvas.h"
#include "opts.h"
#include "logic.h"
#include "co.h"

namespace kingyo {

enum Mode : uint8_t { M_TITLE, M_BOOT, M_PLAY, M_DEAD, M_ENDING, M_CARD, M_ZUKAN };

// fx の種類
enum FxK : uint8_t { FX_TEXT, FX_DROP, FX_STAR, FX_POP, FX_OMEN, FX_RAINBOW, FX_SCRUB, FX_SAND, FX_RING, FX_SPORE, FX_SKULL,
  FX_FROST, FX_PETAL, FX_STEAM, FX_NOTE, FX_HEART, FX_BADGE, FX_FLASH, FX_FIRE };
struct Fx {
  FxK k; std::string s; double x = 0, y = 0, t = 0, d = 1, vx = 0, vy = 0, r = 0; uint32_t c = 0xffffff; bool big = false;
  int dir = 1; double y0 = NAN;
};
struct Batch { FeedResult r; int eaten = 0; };
struct Pellet {
  double x, y, vy, ph; const char* type; bool bad, gold; double rot; bool mine; std::shared_ptr<Batch> batch; double t0 = 0; bool left = false; double ph0 = 0;
};
struct Poop { double x, y, vy; };
struct Bubble { double x, y, r, vy; bool amb = false, air = false, pinned = false; double until = 0; };
struct Thought { const char* icon; double until; bool urgent; };
struct Wipe { double x, y, r; };
struct Treasure { const char* kind; double x, y; };
struct Finger { double x, y; };
struct Brush { double x, y, a; };
struct NetObj { double x, y, tilt = 0, sag = 0, scale = 1; bool wet = false, drip = false; };

struct FishSt {
  double x = 80, y = -30; int dir = 1; const char* eyes = "normal"; const char* mouthS = nullptr; int mouth = 0;
  bool vis = false; Opts opts; double rot = 0, speed = 25, tx = 80, ty = 120, ox = 0, oy = 0; bool free = true, glitch = false;
  double split = 0, smugUntil = 0, vx = 0, vy = 0, turn = 3, legLen = 0;
  const char* color = "orange"; bool cruise = false; const char* look = nullptr; std::vector<std::pair<double, double>> wps;
  double shakeUntil = 0, splitHead = 0; int face = 1; double turnP = 0, sq = 0, sx = 1, sy = 1, chewUntil = 0, blinkAt = 2, blinkUntil = 0;
  Opts ex; double exSx = 1, exSy = 1; double swimPh = 0, eatT = -9, surpT = -9; int rollF = INT_MIN;
  int dieK = -1, dieF = 0; const char* asset = nullptr; double assetFrame = NAN, assetScale = 1; bool hermit = false, inNet = false;
};

class Game {
 public:
  Game();
  void press(Button b);           // ボタン（押した瞬間）
  void update(double dt);         // dt 秒進める
  void frame(double dt);          // update を細かく分けて呼ぶ。描き直しが要るなら true
  bool needRender();
  void render(Canvas& c);
  void debugCard(CauseId id) { causeId = id; showCard(id); }   // パソコンのシミュレータ用
  void debugDeath(CauseId id) { busy = true; queued = -1; startTask(suddenDeath(id)); }   // パソコンのシミュレータ用
  Logic* g;
  void (*onSave)(const Logic& g) = nullptr;   // 図鑑・匹数が変わったら呼ぶ（本体は NVS に書く）
  double T = 0;
  Mode mode = M_TITLE;

 private:
  Canvas* ctx = nullptr;
  FishSt fish;
  std::vector<Pellet> pellets; std::vector<Poop> poops; std::vector<Bubble> bubbles; std::vector<Fx> fx;
  bool hasThought = false; Thought thought{};
  bool busy = false; int queued = -1;
  // タスク
  struct Task { Co it; double wait = 0; std::function<bool()>* cond = nullptr; bool live = false; int gen = 0; };
  Task task, gest;
  void startTask(Co&& c);
  void stepTask(Task& tk, double dt, bool isMain);
  bool netReady = false, netQueued = false;
  CauseId causeId = C_NONE; double cardT = 0; bool cardNew = false; double cardHintT = -1; std::string cardHintS;
  std::vector<Wipe> wipes; bool hasWipes = false; int wipeDirt = 0; bool sparkle = false;
  std::vector<Treasure> treasures; const char* carry = nullptr;
  bool hasFinger = false; Finger finger{}; bool hasBrush = false; Brush brush{}; bool hasNet = false; NetObj net{};
  double songCheckAt = 0; int lastWant = -2;
  double wanderAt = 0, leftAt = 0, hintAt = 4, puText = 0, bootT = -1; bool feeding = false; double gestAt = 12; int lastGest = -1;
  double restUntil = 0, restStart = 0, questT0 = -99, questFlash = -99, lampFlash = 0; bool celebrate = false;
  double evAt = 55, dark = 0, shakeAmp = 0, omenAt = 30, mgAt = 80; bool ev = false;
  int zukanFrom = -1, zukanCur = 0; bool zukanDetail = false;
  int pendingBtn = -1; double pendingT = 0; int pendingId = 0;
  int decorNews = 0; double lastRenderFno = -1;
  // 死に際の小物（ガラスのひび・抜けていく魂）
  bool hasCrack = false; double crackX = 0, crackY = 0, crackSize = 1; bool hasSoul = false; double soulX = 0, soulY = 0;
  // 波
  static const int WN = 161; float waveH[WN], waveV[WN];
  double lastY[4]; bool hasLastY[4] = {false, false, false, false};
  // 時間タイマー
  struct Timer { double t; std::function<void()> f; };
  std::vector<Timer> timers;
  void setTimeoutT(std::function<void()> f, double sec) { timers.push_back({T + sec, std::move(f)}); }
  // 起動の泡
  struct BootBubble { double x, r, v, d, w, ph; };
  std::vector<BootBubble> bootBubbles;

  // 進行
  void pressNow(Button b);
  void boot();
  void bubbleWipe();
  void resetScene();
  void nextFish();
  void resumeFish();
  void runAction(Button b);
  void startRest();
  void afterAction();
  void dropBatch();
  void openZukan(int from);
  void collect();
  void showCard(CauseId id);
  void startEnding();
  void reward(const GaugeResult& r);
  void moodFace();
  void startGesture();
  void endGesture();
  // 演出
  Co tween(double dur, std::function<void(double)> f);
  Co swimTo(double x, double y, double sp = 40);
  Co shake(double dur);
  Co fingerTo(double x, double y, double dur);
  Co fingerOut(double dur = 0.45);
  Co actFeed();
  Co actClean();
  Co actTouch();
  Co actNet();
  Co actionTask(Button b);
  Co suddenDeath(CauseId id, bool already = false);
  Co dieTo(CauseId id, double slow = 1);          // 死に際のコマを 0 から最後まで送る
  void dieAt(CauseId id, double p);               // 進み p(0〜1) のコマを出す
  Co gestureDeath(CauseId id, int side);          // しぐさ中の突然死（つまり・しゃっくり・結び目・ぺたん・うたた寝）
  Co deathSettle(CauseId id, bool stay = false);
  Co collectTask();
  Co nextFishTask(bool instant);
  Co bootTask();
  Co bubbleWipeTask();
  Co endingTask(CauseId id);
  Co gShowOff();
  Co gLeftover();
  Co gesture(int k);
  // 効果
  void splashAt(double x, double power);
  void stepWaves(double dt);
  void watchSurface();
  void splash(double x, double y);
  void sandPuff(double x, double y, int n);
  void pushText(const std::string& s, double x, double y, double d, uint32_t c, bool big = false, double t = NAN);
  // 描画
  void renderTitle();
  void drawWaves();
  void drawFishEnt();
  void drawFx(Fx& f);
  void drawStatus();
  void drawLamps();
  void drawQuests();
  void drawTreasure(const char* kind, int x, int y);
  void drawAirStone();
  void drawSparkles();
  void drawFinger(int x, int y);
  void uiBox(double x, double y, double w, double h, Paint fill, bool hasFill = true);
  void textOutline(const char* s, double x, double y, uint32_t col, int n = 4);
  // 補助
  double mouthX() const { return fish.x + fish.dir * 18; }
  double mouthY() const { return fish.y + 4; }
  int stageNow() const;
  std::vector<Pellet*> leftovers();
};

double frand();   // 0..1（Math.random）
void seedRandom(uint32_t s);
inline double rnd(double a, double b) { return a + frand() * (b - a); }

}  // namespace kingyo
