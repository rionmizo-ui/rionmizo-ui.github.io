// sprites.h — sprites.js（GoldfishSprites）の C++ 版の入口
#pragma once
#include "real.h"
#include "canvas.h"
#include "grid.h"
#include "opts.h"
#include <climits>
#include <cmath>

namespace kingyo {
struct Stage;

// 毎フレームの最初に呼ぶ（捨てたキャッシュの後片付け）
void spritesFrameStart();
const Opts* variantOf(const char* id);

// 金魚
void drawFish(Canvas& ctx, real x, real y, const Opts& o);
extern bool useSpriteFish;   // 新しい金魚の絵を使う（PC のテストでは false）

// まわりの演出・小物（fx.cpp ほか）
void drawSmoke(Canvas& ctx, real x, real y, real t);
void drawFumes(Canvas& ctx, real x, real y, real t);
void drawStars(Canvas& ctx, real x, real y, real t);
void drawLightning(Canvas& ctx, real x, real y, real t);
void drawBolt(Canvas& ctx, real x, real y, real sc, int ph, bool flip);
void drawSparkles(Canvas& ctx, real x, real y, real t, real r);
void drawDrop(Canvas& ctx, real x, real y);
void drawBubble(Canvas& ctx, real x, real y, real r);
void drawHalo(Canvas& ctx, real x, real y, real s, real t);
void drawSoul(Canvas& ctx, real x, real y, real t, real s);
void drawCrack(Canvas& ctx, real x, real y, real size);
void drawDuck(Canvas& ctx, real x, real y, real t);                                   // 結末：アヒルのおもちゃ
void drawBaby(Canvas& ctx, real x, real y, real t, const char* color, int dir, real phase);   // 結末：稚魚
void drawButterfly(Canvas& ctx, real x, real y, real t);
void drawFly(Canvas& ctx, real x, real y, real t);
void drawPolaroid(Canvas& ctx, real x, real y, const Opts& o);
void drawBoiled(Canvas& ctx, real x, real y, const Opts& o);
void drawHermit(Canvas& ctx, real x, real y, real t);
void drawWings(Canvas& ctx, real x, real y, const Opts& o, real sc, const Stage& S, real t, bool front, real fx, real fy, bool mirror);
Grid* buildFlat(const Opts& o, const Stage& S);
Grid* buildKnot(const Opts& o, int frame, const Stage& S, int tframe);
Grid* buildLegs(const Opts& o, int frame, const Stage& S, real legLen);
Grid* addBump(Grid* g0, const Stage& S, bool isFront, real offx, real qx);
bool dieExists(int k);
int dieSeqIndex(const char* k);   // 死に方の名前 → 表の番号（なければ -1）
int dieHold(int k); int dieFps(int k); int dieSub(int k);

// 画像（assets.cpp）。frame=INT_MIN は「指定なし」、alpha<0 は「指定なし」、ax/ay=NAN は「絵の基準点」
struct AssetOpt {
  const char* color = nullptr; int dir = 0; real scale = 0, sx = 0, sy = 0, rot = 0; int frame = INT_MIN; real alpha = -1;
  real ax = NAN, ay = NAN; uint32_t tint = 0; real tintA = 0;
  bool wave = false; real waveT = 0, waveAmp = 2, waveLen = 0.25, waveSpeed = 8;
};
bool hasAsset(const char* name);
void warmAsset(const char* name, const char* color);
bool assetBox(const char* name, real* w, real* h, real* ax, real* ay, int* n);
bool drawAsset(Canvas& ctx, const char* name, real x, real y, const AssetOpt& o = AssetOpt());

// UI（ui.cpp）
void drawIcon(Canvas& ctx, real x, real y, const char* icon);
void drawGlyph(Canvas& c, real x, real y, char ch, int scale, uint32_t col);   // ドット絵の数字・記号（3x5 × scale）
int formulaWidth(const char* f, int sc = 2);                                     // recipe_icons.h の式の幅（sc は数字の倍率）
void drawFormula(Canvas& c, real cx, real cy, const char* f, uint32_t col, int sc = 2);   // 式を中心 (cx,cy) に描く
inline int formulaScale(const char* f, int maxW) { return formulaWidth(f, 2) <= maxW ? 2 : 1; }   // 入りきらなければ 1 倍
void drawThought(Canvas& ctx, real x, real y, const char* icon, bool mirror);
void drawIconSlot(Canvas& ctx, const char* icon, uint32_t col = 0);
extern const uint32_t BTN_COL[4];   // ボタンの色（餌・掃除・ふれあい・網）。本物のボタンの色が決まったら、ここだけ直す
void drawBadge(Canvas& ctx, real x, real y, const char* label);
void drawBrush(Canvas& ctx, real x, real y, real t);

// 金魚すくいの網（net.cpp）。(x,y)＝輪の中心。Back → 中身 → Front の順に描く
struct NetOpt { real t = 0, sag = 0.45, tilt = 0; bool wet = false, drip = false; real handle = 0; real rx = 0, deep = 0; };   // rx・deep：輪の半径と袋の深さ（0 はいつもの大きさ）
void drawNetBack(Canvas& ctx, real x, real y, const NetOpt& o);
void drawNetFront(Canvas& ctx, real x, real y, const NetOpt& o);

// 死亡カード・図鑑（card.cpp）。死因の絵は cards_data.h に焼いたもの
void drawBaked(Canvas& ctx, int img, int x, int y, int w);
void drawCard(Canvas& ctx, int causeId, bool isNew, int no, int total, const char* color);
void drawZukan(Canvas& ctx, uint64_t found, int cursor);
void drawZukanUI(Canvas& ctx, uint64_t found, int cur);
extern uint8_t gLang;                 // 言語：0 日本語、1 英語（スタート画面で網のボタン）
inline const char* tr(const char* ja, const char* en) { return gLang ? en : ja; }
const char* causeName(int id);        // 死因の名前（今の言語で）
const char* causeLine(int id);   // カードと図鑑の「ひとこと」
const char* causeHint(int id);
const char* causeRecipe(int id, int line);   // 「おしかた」の行（なければ nullptr）

// 水槽・小物（tank.cpp）
struct Crater { real x, y; };
void drawTank(Canvas& ctx, real t, int dirt);
static const int TANK_PARTS = 3;
static const int DECOR_MAX = 10, DECOR_STEP = 4;   // 図鑑 4 種ごとに飾りが 1 段ふえる（40 種で 10 段。decor.cpp）
void setDecor(int lv); int decorLv(); void drawDecor(Canvas& ctx, real t, int layer); real tankSurfaceY(real x, real t);
void drawTankPart(Canvas& ctx, real t, int dirt, int part);
void drawSandFront(Canvas& ctx, real t, int dirt, const Crater* crater);
real tankSurfaceY(real x, real t);
real sandY(real x);
void ellipse(Canvas& ctx, real cx, real cy, real rx, real ry, Col col);
void ellipseP(Canvas& ctx, real cx, real cy, real rx, real ry, Paint p);
void drawSuctionLines(Canvas& ctx, real x, real y, real t);
void drawSplash(Canvas& ctx, real x, real y, real t);
void drawFlame(Canvas& ctx, real x, real y, int dir, real t);
void drawPop(Canvas& ctx, real x, real y, real r, real t);
void drawPellet(Canvas& ctx, real x, real y, const char* type, real t);
void drawGoldPellet(Canvas& ctx, real x, real y, real t);
void drawPoop(Canvas& ctx, real x, real y);
void drawGauge(Canvas& ctx, real value, real max);
void drawMeteor(Canvas& ctx, real x, real y, real t, real size);
void drawCrater(Canvas& ctx, real x, real y, real t);
void drawDie(Canvas& ctx, real x, real y, const Opts& o);
// ユーザーの絵から作った死に際のドット絵（die_art.cpp）。artIndex は絵がなければ -1
int artIndex(const char* k); int artCount(int s); int artTop(int s); int artBot(int s); real artStageScale(int st); real artScaleOf(int s, int st); int artFrameBot(int s, int m);
void drawArt(Canvas& ctx, real x, real y, int s, int m, const Opts& o);
bool drawArtAfter(Canvas& ctx, real x, real y, const Opts& o);
bool propMouth(const char* k, real* mx, real* my, real* far, real* hh);   // 口に入る所（左向きのまま、小物の中心から）
bool hasProp(const char* k); bool drawProp(Canvas& ctx, const char* k, real x, real y, const char* color = nullptr, bool mirror = false, real rot = 0, real scale = 1);
void drawArtPipe(Canvas& ctx, real x, real y, int s, int m, const Opts& o); void drawNozzle(Canvas& ctx, real x, real y, real k);   // そうじ機：管を画面の上までのばす

// お客さん・イベントの小物（visit.cpp）
void drawCatPaw(Canvas& ctx, real x, real y, bool withFish, const char* color = nullptr);
void drawCatBehind(Canvas& ctx, real x, real y, real k, real haze, real lx, real ly, int dirt);
void drawMysteryPellet(Canvas& ctx, real x, real y, real t);
void drawAlert(Canvas& ctx, real x, real y, real t, const char* icon, uint32_t col = 0);   // col＝押すボタンの色（0 なら赤）
void drawUFO(Canvas& ctx, real x, real y, real t, bool withFish = false, const char* color = nullptr);
void drawBeam(Canvas& ctx, real x, real y, real len, real t);
void drawChefHand(Canvas& ctx, real x, real y, real t, bool knife);
void drawGhost(Canvas& ctx, real x, real y, real t, bool angry, int dir);
void drawSnail(Canvas& ctx, real x, real y, real t, real rot, bool hide);
void drawGift(Canvas& ctx, int kind, real x, real yb);                 // お客さんがくれる飾り（下の真ん中が x,yb）。0 まき貝 1 サンゴ 2 ビー玉 3 宝箱 4 つぼ 5 水晶
void drawTouchCue(Canvas& ctx, real x, real y, bool ready, real t);   // ふれあいの合図の吹き出し（しっぽの先が x,y）
void drawCrab(Canvas& ctx, real x, real y, real t, bool pinch, bool angry);
void drawShrimp(Canvas& ctx, real x, real y, real t, int dir, bool jump);
void drawTurtle(Canvas& ctx, real x, real y, real t, int dir);
void drawTurtleLook(Canvas& ctx, real x, real y, int dir, bool blink);
void drawLoach(Canvas& ctx, real x, real y, real t, int dir, real dig, bool happy);
void drawFrog(Canvas& ctx, real x, real y, real t, int dir, bool jump, real puff, real open, int full);   // open：口（0〜1）full：1 口をとじた 2 おなかまん丸 3 へってきた
const char* frogKey(bool jump, real puff, real open, int full); const char* catfishKey(real t, real open, bool belly);   // いま出しているコマの名前
bool drawMouthFront(Canvas& ctx, const char* key, real x, real y, int dir);   // 口の手前側（金魚より手前にかさねる）
void drawFrogTongue(Canvas& ctx, real mx, real my, real tx, real ty, real k);
void drawCatfish(Canvas& ctx, real x, real y, real t, int dir, real open, bool belly);
void drawHook(Canvas& ctx, real x, real y, real t, bool worm, bool mir = false);   // mir：針を左右反転（右向きの金魚の口にかかるとき）
void drawSun(Canvas& ctx, real x, real y, real t);
void drawThermo(Canvas& ctx, real x, real y, real lv);
void drawIce(Canvas& ctx, real x, real y, real s);
void drawCamera(Canvas& ctx, real x, real y, real t, bool flash, bool rec);
void drawTopHat(Canvas& ctx, real x, real y, real rot);
void drawGlove(Canvas& ctx, real x, real y, real wand, bool spark);   // wand=NAN でステッキなし

}  // namespace kingyo
