// game.h — main.js（GoldfishGame）の C++ 版。状態・入力・更新・描画
#pragma once
#include "real.h"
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
constexpr real RENDER_HZ = 24;   // 絵を描く回数の上限（コマ/秒）。本体の間隔は pace.h


enum Mode : uint8_t { M_TITLE, M_BOOT, M_PLAY, M_DEAD, M_ENDING, M_CARD, M_ZUKAN, M_MENU, M_ROLL };   // M_MENU＝遊んでいる途中のメニュー（図鑑と同じく時間が止まる）

// fx の種類
enum FxK : uint8_t { FX_SYM, FX_DROP, FX_STAR, FX_POP, FX_OMEN, FX_RAINBOW, FX_SCRUB, FX_SAND, FX_RING, FX_SPORE, FX_SKULL,
  FX_FROST, FX_PETAL, FX_STEAM, FX_NOTE, FX_HEART, FX_FLASH, FX_FIRE, FX_CLOUD };
struct Fx {
  FxK k; std::string s; real x = 0, y = 0, t = 0, d = 1, vx = 0, vy = 0, r = 0; uint32_t c = 0xffffff; bool big = false;
  int dir = 1; real y0 = NAN;
};
struct Batch { FeedResult r; int eaten = 0; };
struct Pellet {
  real x, y, vy, ph; const char* type; bool bad, gold; real rot; bool mine; std::shared_ptr<Batch> batch; real t0 = 0; bool left = false; real ph0 = 0; bool atMouth = false;   // atMouth：食べられる瞬間（金魚より手前に描く）
};
struct Poop { real x, y, vy; };
struct Bubble { real x, y, r, vy; bool amb = false, air = false, pinned = false; real until = 0; bool toy = false; };   // toy：芸で追いかける泡
struct Thought { const char* icon; real until; bool urgent; };
struct Wipe { real x, y, r; };
struct Treasure { const char* kind; real x, y; };
struct Finger { real x, y; };
struct Brush { real x, y, a; };
struct NetObj { real x, y, tilt = 0, sag = 0, scale = 1; bool wet = false, drip = false; real rx = 0, deep = 0; };

struct FishSt {
  real x = 80, y = -30; int dir = 1; const char* eyes = "normal"; const char* mouthS = nullptr; int mouth = 0;
  bool vis = false; Opts opts; real rot = 0, speed = 25, tx = 80, ty = 120, ox = 0, oy = 0; bool free = true, glitch = false, splat = false;
  real split = 0, smugUntil = 0, vx = 0, vy = 0, turn = 3;
  const char* color = "orange"; bool cruise = false; const char* look = nullptr; std::vector<std::pair<real, real>> wps;
  real shakeUntil = 0, splitHead = 0; int face = 1; real turnP = 0, sq = 0, sx = 1, sy = 1, chewUntil = 0, blinkAt = 2, blinkUntil = 0;
  Opts ex; real exSx = 1, exSy = 1; real swimPh = 0, eatT = -9, surpT = -9; int rollF = INT_MIN;
  int dieK = -1, dieF = 0; int artK = -1, artF = 0; const char* asset = nullptr; real assetFrame = NAN, assetScale = 1; bool inNet = false;
  int clipD = 0; real clipX = 0;   // 口・UFO に入るとき：clipD=1 は x>=clipX だけ、-1 は x<clipX だけ、2 は y>=clipX だけ、3 は y<clipX だけ見せる（砂にうまる）
  real cut = -1, cutA = 0;         // 真っ二つ（カニ）：0 以上で頭側としっぽ側に分け、cut ドットずつ離す。cutA＝上下のずれ
};

const char* personaIcon(int p);   // 性格のアイコン（drawFormula の印）

class Game {
 public:
  Game();
  void press(Button b, bool waited = false);   // ボタン（押した瞬間）。waited＝同時押しを待ったあと（もう待たない）
  bool comboMode() const { return mode == M_PLAY || mode == M_DEAD; }   // 図鑑・メニューの同時押しが使える場面
  void openCombo(bool menu);   // 同時押し：図鑑（餌＋網）・メニュー（掃除＋網）を開く。本体は buttons.h で組を見つけて、これを呼ぶ
  void update(real dt);         // dt 秒進める
  void frame(real dt);          // update を細かく分けて呼ぶ。描き直しが要るなら true
  bool needRender();
  void render(Canvas& c);
  void debugCard(CauseId id) { causeId = id; showCard(id); }   // パソコンのシミュレータ用
  void debugEnding(CauseId id) { busy = true; queued = -1; mode = M_ENDING; hasThought = false; startTask(endingTask(id)); }
  void debugDeath(CauseId id) { busy = true; queued = -1; startTask(suddenDeath(id)); }   // パソコンのシミュレータ用
  Logic* g;
  void (*onSave)(const Logic& g) = nullptr;   // 図鑑・匹数が変わったら呼ぶ（本体は NVS に書く）
  bool quietGest = false;   // 音の確認（native/web_sound.cpp）：しぐさの事故を起こさない
  bool sceneOnly = false;   // カードの絵を撮るとき（native/cardshot.cpp）：ゲージ・札・吹き出しを描かない
  real T = 0; double Tacc = 0;   // T は Tacc（double でためる）を写したもの。長く動かしても時間がずれないように
  Mode mode = M_TITLE;

 private:
  Canvas* ctx = nullptr;
  FishSt fish;
  std::vector<Pellet> pellets; std::vector<Poop> poops; std::vector<Bubble> bubbles; std::vector<Fx> fx;
  bool hasThought = false; Thought thought{};
  bool busy = false; int queued = -1;
  // タスク
  struct Task { Co it; real wait = 0; std::function<bool()>* cond = nullptr; bool live = false; int gen = 0; };
  Task task, gest;
  void startTask(Co&& c);
  void stepTask(Task& tk, real dt, bool isMain);
  bool netReady = false, netQueued = false; real deadT = 0; static constexpr real DEAD_WAIT = 60; bool deadWaiting() const { return (mode == M_DEAD && netReady) || mode == M_CARD; }   // 死んだ画面と死因カードで、この秒数さわらないとスタート画面へ（ユーザーの決定 2026-12-24）
  bool napping = false, napWoke = false;   // うたた寝（しぐさ GK_NAP）中・起こしてもらった
  CauseId causeId = C_NONE; real cardT = 0; bool cardNew = false; real cardHintT = -1; std::string cardHintS;
  std::vector<Wipe> wipes; bool hasWipes = false; int wipeDirt = 0; bool sparkle = false;
  std::vector<Treasure> treasures; const char* carry = nullptr;
  bool hasFinger = false; Finger finger{}; bool hasBrush = false; Brush brush{}; bool hasNet = false; NetObj net{};
  real songCheckAt = 0; int lastWant = -2;
  real wanderAt = 0, leftAt = 0, hintAt = 4, puText = 0, bootT = -1; bool feeding = false; real gestAt = 12; int lastGest = -1;
  real questT0 = -99, questFlash = -99, questAllT = -99, lampFlash = 0; bool celebrate = false;
  uint8_t questGot = 0;   // さっき達成したお題（光らせる）
  real evAt = 55, dark = 0, shakeAmp = 0, omenAt = 30, mgAt = 80; bool ev = false;
  // 特殊イベント（main.js updateEvent / EVENTS）。evResult: 0=まだ 1=ok 2=fail 3=timeout
  int evKind = -1; Button evNeed = B_CLEAN; real evT0 = 0, evLimit = 3; int evResult = 0; bool evQOk = false; bool evMiss = false;
  // イベントの小物
  struct XY { real x, y; };
  bool hasCat = false; real catX = 80, catY = 112, catK = 1, catHaze = 0.3; void catStep(real p);   // 水槽の向こうの大きな猫の顔
  bool hasNozzle = false; real nozX = 0, nozY = 0, nozFish = -1;   // そうじ機。nozFish：吸われた金魚が管の中を上る高さ（<0 はなし）
  bool hasHole = false; real holeX = 0, holeY = 0; int holeD = 1;   // ガラスに刺さったあな
  bool hasPaw = false, pawFish = false; real pawX = 0, pawY = 0;
  bool hasMpel = false, mpelNet = false; real mpelX = 0, mpelY = 0;
  bool hasUfo = false, ufoFish = false;   bool ufoLift() const { return hasUfo && fish.vis && !fish.inNet && !hasNet; }   // 金魚を光線の上・UFO の下に描く
  bool balloon = false;   // 風船（浮いたまま）のひもを出す
  real ufoX = 0, ufoY = 0, ufoBeam = 0;
  bool hasChef = false; real chefX = 0, chefY = 0;
  bool hasGhost = false, ghostAngry = false; real ghostX = 0, ghostY = 0, ghostA = 0; std::vector<XY> ghostPellets;
  bool hasHook = false, hookWorm = false, hookMir = false; real hookX = 0, hookY = 0; std::vector<XY> decoy; bool decoyGold = false;
  bool hasSun = false; real sunX = 0, sunY = 0, heat = 0, thermo = NAN;
  struct Ice { real x, y, s; bool wet; }; std::vector<Ice> ices;
  bool hasCamera = false, camFlash = false; real camX = 0, camY = 0;
  bool hasPhoto = false; real photoX = 0, photoY = 0;
  bool glow = false;
  // お客さん（main.js updateVisitor / gVisitor）
  enum VisKind { VK_SNAIL, VK_CRAB, VK_SHRIMP, VK_TURTLE, VK_LOACH, VK_CATFISH, VK_FROG, VK_COUNT };
  struct Vis {
    int kind = 0, id = 0; real x = 0, y = 0, vx = 0, vy = 0, t0 = 0;
    real hideUntil = 0, pauseUntil = 0, digUntil = 0, yawnUntil = 0, neck = 0, dig = 0, open = 0, hop = 0;
    bool jump = false, pinch = false, angry = false, happy = false, ride = false, falling = false, look = false, blink = false, eat = false, belly = false, friendDone = false;
    real cueT0 = 0, seen = 0, shown = 0; bool touched = false, wild = false, going = false;   // wild＝ハートを見送ると、自分から金魚をおそう
      // going＝画面の外へ帰る途中。shown＝吹き出しが見えていた秒数
    int snip = -1; real snipX = 0, snipY = 0; int snipD = 1;   // カニの大きいはさみ：コマ（-1 はなし）・刃先・向き
    real puff = 0, tgx = 0, tgy = 0, tg = 0; int full = 0; bool swim = false; real kick = 0, sx = 0, sy = 0;   // カエル：泳いでいるか・ひとかきの進み（0〜1）・泳ぐ先／のどのふくろ・舌の先・舌ののび・おなかの具合   // ふれあいの合図（画面に入ってから数える）・もう押したか
  };
  struct GiftDrop { bool on = false; int kind = 0; real x = 0, y = 0, vy = 0; } giftDrop;   // もらった飾りが落ちていくところ
  bool hasVis = false, visKill = false; Vis vis; int visSeq = 0; real visitAt = 40; int forceVisitor = -1;   // forceVisitor はパソコンのテスト用
  int zukanFrom = -1, zukanCur = 0; Mode menuFrom = M_PLAY; bool zukanDetail = false;
  int pendingBtn = -1, pendingId = 0;
  int decorNews = 0; real lastRenderFno = -1;
  // 死に際の小物（ガラスのひび・抜けていく魂）
  // 結末（main.js playEnding / ENDINGS）
  struct Baby { real x, y, vx, vy; const char* color; int dir; };
  std::vector<Baby> babies; bool babyRing = false;   // babyRing：ママのまわりをぐるぐる
  struct CrackP { real x, y, size; }; std::vector<CrackP> cracks; real drainY = 0;
  int lastStage = 0; real stageAt = 0;   // 成長の演出（本体版だけ）
  bool hasCrack = false; real crackX = 0, crackY = 0, crackSize = 1; bool hasSoul = false, soulArt = false; real soulX = 0, soulY = 0, soulK = 1;
  // 波
  static const int WN = 161; float waveH[WN], waveV[WN]; bool wavesCalm = true;   // wavesCalm：水面が完全に静か（計算を省く）
  real lastY[4]; bool hasLastY[4] = {false, false, false, false};
  // 時間タイマー
  struct Timer { double t; std::function<void()> f; };
  std::vector<Timer> timers;
  void setTimeoutT(std::function<void()> f, real sec) { timers.push_back({T + sec, std::move(f)}); }
  // 起動の泡
  struct BootBubble { real x, r, v, d, w, ph; };
  std::vector<BootBubble> bootBubbles;

  // 進行
  void pressNow(Button b);
  void boot();
  void bubbleWipe();
  void resetScene();
  void nextFish();
  void runAction(Button b);
  void afterAction();
  void dropBatch();
  void openZukan(int from);
  void collect();
  void showCard(CauseId id);
  void startEnding();
  Co suckedDeath(); Co polishedDeath();
  void reward(const GaugeResult& r);
  void moodFace();
  void startGesture();
  void endGesture();
  // 演出
  Co tween(real dur, std::function<void(real)> f);
  Co swimTo(real x, real y, real sp = 40);
  Co shake(real dur);
  Co fingerTo(real x, real y, real dur);
  Co fingerOut(real dur = 0.45);
  Co actFeed();
  Co actClean();
  Co actTouch();
  // ふれあいの芸（game_trick.cpp）
  Co trick(Reaction r); Co fingerPoke(real dx, real dy); void spark(real x, real y, real d); void noteFx();
  Co trPet(); Co trJump(); Co trSpin(); Co trBubble(); Co trPuff(); Co trHoop(); Co trDeadplay(); Co trBall(); Co trLimbo(); Co trHeart(); Co trSing(); Co trSumo(); Co trRocket(); Co trMoonwalk();
  bool hasHoop = false, hasBall = false; real hoopX = 0, hoopY = 0, ballX = 0, ballY = 0; void drawHoop(bool front); void drawBall();
  Co actNet();
  Co actionTask(Button b);
  Co suddenDeath(CauseId id, bool already = false);
  Co dieTo(CauseId id, real slow = 1);          // 死に際のコマを 0 から最後まで送る
  void dieAt(CauseId id, real p);               // 進み p(0〜1) のコマを出す
  Co artTo(const char* key, real slow = 1);      // ユーザーの絵の死に際のコマを最初から最後まで送る（die_art.cpp）
  Co gestureDeath(CauseId id, int side);          // しぐさ中の突然死（つまり・しゃっくり・結び目・ぺたん・うたた寝）
  Co deathSettle(CauseId id, bool stay = false);
  Co collectTask();
  Co nextFishTask(bool instant);
  Co bootTask(); bool canTitle() const; void toTitle();
  Co bubbleWipeTask();
  Co endingTask(CauseId id);
  Co endingAnim(CauseId id);
  bool hasEndingArt(CauseId id) const; Co endingArt(CauseId id); Co artRun(int s, int a, int b, real dt, real shake); Co artFall(real dur, int puff);   // ユーザーの絵の結末
  Co settleY(real ty, real dur);
  Co playSeq(const char* name, real d);
  void growFx(int stage);
  Co gShowOff();
  Co gLeftover();
  Co gesture(int k);
  // お客さん・イベント（game_event.cpp）
  void updateVisitor(real dt, bool idle);
  void updateEvent();
  void startEvent(int kind);
  Co eventTask(int kind);
  Co waitResp();
  void evWin(const char* icon = nullptr);
  void evOk();
  Co catHide(), evCat(); Co evBlackout(); Co evMystery(); Co evUfo(); Co evChef();
  Co evGhost(); Co evHook(); Co evHeat(); Co evCamera();
  Co gVisitor(int vid);
  Co gVisitorLook(int vid);
  bool visTouchable() const;   // 今ふれあいを押すと、お客さんへの合図になるか
  bool visReady(real late = 0) const;       // 合図がハートか（ちがえば怒りマーク）
  void touchVisitor(bool wild = false);   // wild＝押していないのに、お客さんのほうからおそう
  void giveGift(int kind);
  void drawGifts();
  void drawVisCue();
  Co visitDeath(CauseId id);
  void friendV();
  bool visAlive(int vid) const { return hasVis && vis.id == vid; }
  void lipAt(int f, real* x, real* y) const;
  void setDie(const char* k, real f);
  void drawVisitorBack();
  const char* visMouthKey() const;                    // お客さんがいま出しているコマの名前（口をあけるお客さんだけ）
  bool visMouth(real* mx, real* my, real* far) const;  // 口のまん中と奥のはし（画面の座標）
  Co swallowFish(int d, real dur);                      // 金魚を口の中へ（小さくせず、奥のはしで隠れていく）
  void drawFishCut(real x, real y, const Opts& o); void drawHole(); void drawVacuum();
  void drawVisitorFront();
  void drawXo();
  void drawEventBack();
  void drawEventLayer();
  // 効果
  void splashAt(real x, real power);
  void stepWaves(real dt);
  void watchSurface();
  void splash(real x, real y);
  void sandPuff(real x, real y, int n);
  void pushSym(const std::string& f, real x, real y, real d, bool big = false, real t = NAN);
  // スタート画面：0 題名 1 メニュー 2 あそびかた 3 初期化の確認 4 消した
  int titlePage = 0, helpPage = 0; bool helpStart = false; real titleT = 0, resetAskT = 0;
  // エンドロール（game_roll.cpp）
  static constexpr int ROLL_SHORT_AT = 30;   // 図鑑がこの数になったら短い版
  bool rollFull = false; int rollPending = 0, rollSkipN = 0; real rollT = 0, rollSkipT = -99; std::vector<int8_t> rollIds; int secretN = 0; real secretT = -99;   // rollPending：1 短い版 2 全部の版。secret：隠しコマンド
  void startRoll(bool full); void rollCheck(int before); void pressRoll(); void renderRoll(); real rollStrip() const, rollScrollEnd() const, rollEnd() const;
  void goTitle(); void stopMain(); void drawAllGifts(); void drawTankNow(real ready = 0);
  void pressTitle(Button b); void resetSave();
  // 描画
  void renderTitle(); void drawTitleMenu(); void drawHelp();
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
  void uiBox(real x, real y, real w, real h, Paint fill, bool hasFill = true);
  // 補助
  // 口の位置（魚の中心から）。新しい絵では大きさごとに唇の位置が違う（tools/fish_sprites.py の絵から測った値）
  real mouthDX() const;
  real mouthDY() const;
  real mouthX() const;   // 絵と同じ向き（向きを変えている途中も）での口の位置
  real mouthY() const;
  int stageNow() const;
  std::vector<Pellet*> leftovers();
};

real frand();   // 0..1（Math.random）
void seedRandom(uint32_t s);
inline real rnd(real a, real b) { return a + frand() * (b - a); }

}  // namespace kingyo
