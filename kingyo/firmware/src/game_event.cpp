// game_event.cpp — main.js の特殊イベント（今は 9 種）と、お客さん（巻貝・カニ・エビ・カメ・ドジョウ・ナマズ）、
// お客さんとの事故（GDEATH：kicked・haircut・squashed・loach・catfish）
#include "game.h"
#include "game_util.h"
#include "audio.h"
#include "sprites.h"
#include "jsmath.h"
#include <algorithm>

namespace kingyo {

static inline int sgn(real v) { return v > 0 ? 1 : v < 0 ? -1 : 0; }
static Fx mkDrop(real x, real y, real vx, real vy, real t, real d) { Fx f = mkFx(FX_DROP, x, y, t, d); f.vx = vx; f.vy = vy; return f; }

enum EvKind { E_CAT, E_BLACKOUT, E_MYSTERY,   // 2026-12-21: 地震（E_QUAKE）はなくした
  E_UFO, E_CHEF, E_GHOST, E_HOOK, E_HEAT, E_CAMERA, E_N };   // 2026-12-22: 隕石・手品師もなくした（起こす死に方ごと消した）
static const char* const EV_ICON[4] = {"food", "clean", "touch", "net"};

// ---------------- イベントの始まりと終わり ----------------
void Game::updateEvent() {
  if (hasVis) { evAt = jmax(evAt, T + 4); return; }   // お客さんがいる間と、帰った直後は始めない
  if (mode != M_PLAY || busy || ev || gest.live || T < evAt || g->s.gauge < 1) return;
  startEvent((int)(frand() * (int)E_N));
}
void Game::startEvent(int kind) {
  if (gest.live) endGesture();
  queued = -1; busy = true; fish.cruise = false; fish.wps.clear();
  ev = true; evKind = kind; evT0 = 0; evLimit = 3; evNeed = B_CLEAN; evResult = 0; evMiss = false; evQOk = false;
  startTask(eventTask(kind));
}
Co Game::eventTask(int kind) {
  Co sub;
  switch (kind) {
    case E_CAT: sub = evCat(); break;           case E_BLACKOUT: sub = evBlackout(); break;
    case E_MYSTERY: sub = evMystery(); break;
    case E_UFO: sub = evUfo(); break;           case E_CHEF: sub = evChef(); break;
    case E_GHOST: sub = evGhost(); break;       case E_HOOK: sub = evHook(); break;
    case E_HEAT: sub = evHeat(); break;         default: sub = evCamera(); break;
  }
  int r = co_yield std::move(sub);
  ev = false; evKind = -1; dark = 0; shakeAmp = 0; hasCat = false; hasMpel = false; glow = false;
  evAt = T + rnd(34, 50);
  if (r == 1) co_return 0;   // 死んだ
  fish.ex = Opts(); fish.free = true; busy = false;
  if (onSave) onSave(*g);
  afterAction();
  co_return 0;
}
Co Game::waitResp() {
  evT0 = T;
  co_yield Until([this] { return evResult != 0 || T - evT0 > evLimit; });
  if (!evResult) evResult = 3;
  co_return evResult;
}
void Game::evWin(const char* icon) {   // 成功：押したボタンのアイコンと ✓（ゲージは増えない）
  pushSym(std::string("@") + (icon ? icon : EV_ICON[evNeed]) + " v", 80, 70, 1.6); sfx("fanfare"); }
void Game::evOk() { if (!evQOk) { evQOk = true; g->questEvent(true); } }

// ---------------- 9 つのイベント ----------------
void Game::catStep(real p) {   // 水槽の外の猫：p=0 遠く → 1 ガラスのすぐ後ろ。大きさは 6 段（とこ、とこ。ちらつかないように）
  real q = floor(p * 5 + 0.5) / 5; catK = 0.4 + 0.6 * q; catHaze = 0.7 - 0.45 * q; catX = 104 - 22 * q; catY = 196 - 44 * q - (fmod(p * 5, 1.0) < 0.5 ? 2 : 0);
}
Co Game::catHide() {   // 奥まで下がった猫が、ひょこっとしゃがんで隠れる（画面の途中で消えないように）
  real y0 = catY; co_yield tween(0.35, [this, y0](real p) { catY = y0 + 70 * p * p; }); hasCat = false; co_return 0;
}
Co Game::evCat() {   // ねこ：掃除のブラシで追いはらう
  evNeed = B_CLEAN; evLimit = 4.0;
  hasCat = true; catX = 104; catY = 244; catK = 0.4; catHaze = 0.7;   // 水槽の外のうしろ。遠くに小さく見えて、だんだん近づいてくる（ユーザーの希望 2026-12-22）
  sfx("meow"); audio.duck(4);
  fish.free = true; fish.speed = 85; fish.turn = 6; fish.tx = fish.x < 80 ? 116 : 44; fish.ty = 108;
  fish.ex = EX("eyes=side mouth=o mark=?");
  co_yield tween(0.5, [this](real p) { catY = 244 - 48 * ease(p); }); co_yield 0.3;   // 奥で、ひょこっと顔を出す
  co_yield tween(0.9, [this](real p) { catStep(p); });   // とこ、とこ、と近づく
  fish.ex = EX("eyes=teary brows=worried mouth=wavy sweat=true");
  int r = co_yield waitResp();
  if (r == 1) {
    evOk();
    hasBrush = true; brush = {198, 20, 0};
    co_yield tween(0.3, [this](real p) { brush.x = 198 + (catX + 14 - 198) * p; brush.y = 20 + (catY - 10 - 20) * p; });
    for (int k = 0; k < 3; k++) { sfx("brush"); co_yield tween(0.12, [this](real p) { brush.a = sin(p * JS_PI * 2) * 8; }); }
    sfx("meow");
    { real bx = brush.x, by = brush.y; co_yield tween(0.6, [this, bx, by](real p) { catStep(1 - p); brush.x = bx + (204 - bx) * ease(p); brush.y = by - 50 * p; }); }
    hasBrush = false; co_yield catHide(); 
    fish.ex = EX("eyes=sparkle mouth=grin mark=heart"); evWin(); co_yield 1.0;
    co_return 0;
  }
  sfx("meow"); fish.free = false;
  fish.ex = EX("eyes=surprised mouth=o mark=!");
  hasPaw = true; pawFish = false; pawX = fish.x; pawY = -40;
  real fy = fish.y, fx0 = fish.x, fx1 = clampd(fish.x, 34, 126);
  // そーっとのびてくる → 頭の上でゆらゆら → ばしっとつかむ → じたばた → 引き上げる
  splashAt(fx1, 25);
  co_yield tween(0.8, [this, fy, fx0, fx1](real p) { fish.x = fx0 + (fx1 - fx0) * ease(p); pawX = fish.x + sin(p * 6) * 5; pawY = -10 + (fy - 34 + 10) * ease(p); });
  for (int k = 0; k < 2; k++) co_yield tween(0.3, [this, fy, fx1](real p) { pawX = fx1 + sin(p * JS_PI * 2) * 5; pawY = fy - 34 + sin(p * JS_PI) * 3; });
  sfx("jump");
  co_yield tween(0.14, [this, fy](real p) { pawY = fy - 34 + 49 * p * p; });
  fish.vis = false; pawFish = true; fish.ex = Opts(); sfx("gulp"); shakeAmp = 1;
  co_yield tween(0.12, [this, fy](real p) { pawY = fy + 15 + sin(p * JS_PI) * 3; }); shakeAmp = 0;
  co_yield tween(0.7, [this, fx1](real p) { pawX = fx1 + jround(sin(p * 34) * 2 * (1 - p)); });
  pawX = fx1; bool wet = false;
  co_yield tween(1.0, [this, fy, &wet](real p) { pawY = fy + 15 - p * p * (fy + 75); catStep(1 - p); if (!wet && pawY < WATER + 14) { wet = true; splashAt(pawX, 40); sfx("splash"); } });
  hasPaw = false; co_yield catHide();
  int d = co_yield deathSettle(C_CAT); co_return d;
}
Co Game::evBlackout() {   // 停電：ふれあいで落ちつかせる
  evNeed = B_TOUCH; evLimit = 4.8;
  sfx("zap"); audio.duck(4);
  co_yield tween(0.35, [this](real p) { dark = 0.86 * p; });
  fish.free = true; fish.ex = EX("eyes=surprised mouth=o sweat=true");
  evT0 = T;
  co_yield Until([this] {
    if (hypot(fish.tx - fish.x, fish.ty - fish.y) < 8) { fish.speed = 95; fish.tx = rnd(26, 134); fish.ty = rnd(40, 200); }
    return evResult != 0 || T - evT0 > evLimit;
  });
  if (!evResult) evResult = 3;
  if (evResult == 1) {
    evOk();
    fish.free = false;
    co_yield fingerTo(clampd(fish.x, 30, 130), clampd(fish.y - 14, 26, 200), 0.6);
    glow = true;
    fish.ex = EX("eyes=closed mouth=smile blush=true mark=heart"); sfx("pet");
    for (int k = 0; k < 2; k++) co_yield tween(0.4, [this](real p) { finger.x += sin(p * JS_PI * 2) * 1.2; });
    g->addStress(-25);
    co_yield tween(0.6, [this](real p) { dark = 0.86 * (1 - p); });
    glow = false; co_yield fingerOut(0.4);
    evWin(); co_yield 0.8;
    co_return 0;
  }
  for (int k = 0; k < 2; k++) {   // パニックでガラスにごつんごつん
    int side = k % 2 ? -1 : 1; fish.free = true; fish.speed = 100; fish.tx = side < 0 ? 24 : 136; fish.ty = rnd(60, 180);
    co_yield Until([this] { return fabs(fish.x - fish.tx) < 4; });
    sfx("bonk"); fish.sq = 1.2; fx.push_back(mkFx(FX_STAR, fish.x + side * 22, fish.y - 4, T, 0.6));
  }
  g->addStress(40);
  pushSym("@angry +40", 80, 70, 1.4);
  fish.ex = EX("eyes=teary brows=worried mouth=wavy");
  co_yield tween(0.6, [this](real p) { dark = 0.86 * (1 - p); });
  co_yield 0.6;
  co_return 0;
}
Co Game::evMystery() {   // なぞの粒：網で取る？ 食べさせる？（当たりならゲージ+3、はずれは毒）
  evNeed = B_NET; evLimit = 4.8;
  hasMpel = true; mpelNet = false; mpelX = rnd(40, 120); mpelY = WATER - 8;
  sfx("drop"); sfx("blink");
  fish.free = true; fish.look = "up"; fish.ex = EX("eyes=sparkle mouth=o");
  evT0 = T;
  real y0 = mpelY;
  co_yield Until([this, y0] {
    real p = jmin(1.0, (T - evT0) / evLimit);
    mpelY = y0 + (110 - y0) * p; mpelX += sin(T * 3) * 0.2;
    fish.speed = 25; fish.tx = clampd(mpelX - fish.face * 24, 24, 136); fish.ty = clampd(mpelY + 4, 40, 200);
    return evResult != 0 || p >= 1;
  });
  fish.look = nullptr;
  if (!evResult) evResult = 3;
  if (evResult == 1) {
    evOk();
    // 網ですくう（main.js scoop の粒版）
    real tx = clampd(mpelX, 30, 130), ty = clampd(mpelY, 30, FLOOR);
    hasNet = true; net = NetObj(); net.x = tx + 34; net.y = -34; net.tilt = -0.35; net.sag = 0.3;
    sfx("net");
    co_yield tween(0.7, [this, tx, ty](real p) { real e = ease(p); net.x = tx + 34 * (1 - e); net.y = -34 + (ty + 16 + 34) * e; net.tilt = -0.35 * (1 - e); });
    net.wet = true;
    co_yield tween(0.35, [this, ty](real p) {
      net.y = ty + 16 - 12 * ease(p);
      if (!mpelNet && p > 0.45) { mpelNet = true; sfx("splash"); }
      if (mpelNet) { mpelX = net.x + 2 + sin(T * 18) * 1.2; mpelY = net.y + 10; net.sag = 1; }
    });
    co_yield 0.25;
    real ny = net.y;
    co_yield tween(1.0, [this, ny](real p) { real e = p * p; net.y = ny + (-60 - ny) * e; net.tilt = 0.25 * e; if (net.y < WATER) net.drip = true; mpelX = net.x + 2 + sin(T * 10); mpelY = net.y + 10; });
    hasNet = false; hasMpel = false;
    fish.ex = EX("eyes=side mouth=pout mark=?");
    sfx("fanfare"); co_yield 0.9;   // 札は出さない（金魚の「？」と 2 つならんで、おかしく見えた。2026-12-24）
    co_return 0;
  }
  co_yield swimTo(clampd(mpelX - fish.face * 20, 24, 136), mpelY, 70);
  fish.mouthS = "o"; sfx("eat"); hasMpel = false; fish.chewUntil = T + 0.6; co_yield 0.7; fish.mouthS = nullptr;
  if (frand() < 0.5) {
    Fx f; f.k = FX_RAINBOW; f.t = T; f.d = 1.0; fx.push_back(f);
    fish.ex = EX("eyes=sparkle mouth=grin mark=heart"); evWin("food"); co_yield 1.0;
    co_return 0;
  }
  int d = co_yield suddenDeath(C_POISON); co_return d;
}
Co Game::evUfo() {   // UFO：網で押さえる
  evNeed = B_NET; evLimit = 4.0;
  hasUfo = true; ufoX = -30; ufoY = 22; ufoBeam = 0;   // 2026-12-22: 前は 6 で、UFO の上が画面の外に切れていた
  sfx("grow"); audio.duck(4);
  fish.free = false; fish.ex = EX("eyes=surprised mouth=o mark=?");
  real fx0 = clampd(fish.x, 34, 126), fxs = fish.x, fys = fish.y, fyt = jmax(fys, 128.0);   // 水面の近くにいたら、おどろいて下へ逃げる（吸い上げられる所が見えるように）
  co_yield tween(0.9, [this, fx0, fxs, fys, fyt](real p) { fish.x = fxs + (fx0 - fxs) * p; fish.y = fys + (fyt - fys) * ease(p); ufoX = -30 + (fx0 + 30) * ease(p); ufoY = 22 + sin(p * 8) * 2; });
  audio.tone(300, 3, W_SINE, 0.06, 0, 2);
  real y0 = fish.y; evT0 = T;
  co_yield Until([this, y0, fx0] {
    real p = jmin(1.0, (T - evT0) / evLimit);
    ufoBeam = jmax(10.0, fish.y - ufoY + 22); fish.y = y0 - (y0 - jmin(y0, 92.0)) * p * p; fish.ox = jround(sin(T * 30)); ufoX = fx0 + sin(T * 2) * 3;
    return evResult != 0 || p >= 1;
  });
  if (!evResult) evResult = 3;
  fish.ox = 0;
  if (evResult == 1) {
    evOk();
    hasNet = true; net = NetObj(); net.x = fish.x + 2; net.y = -30; net.sag = 0.4; net.wet = true; sfx("net");
    co_yield tween(0.3, [this](real p) { net.y = -30 + (fish.y - 8 + 30) * p; });
    fish.inNet = true; net.sag = 1;
    for (int k = 0; k < 4; k++) { sfx("zap"); co_yield tween(0.2, [this, k](real p) { ufoY = 22 + sin(p * JS_PI * 2) * 3; ufoBeam = (k % 2) ? 0 : jmax(10.0, fish.y - ufoY + 22); }); }
    ufoBeam = 0; sfx("nope"); pushSym("@angry", ufoX, ufoY + 14, 1);
    { real ux = ufoX, uy = ufoY; co_yield tween(0.6, [this, ux, uy](real p) { ufoX = ux + (W + 60 - ux) * p * p; ufoY = uy - 24 * p; }); }
    hasUfo = false;
    // 網に入れたまま下ろす。2026-12-23：前は毎コマ足し合わせていて、金魚が画面の下へ飛び、変な所から出てきていた
    { real y1 = fish.y, dn = jmax(0.0, jmin(50.0, 170 - y1)); co_yield tween(0.8, [this, y1, dn](real p) { fish.y = y1 + dn * ease(p); net.y = fish.y - 8; }); }
    fish.inNet = false; net.sag = 0.3;
    { real ny = net.y; co_yield tween(0.6, [this, ny](real p) { net.y = ny - (ny + 70) * p * p; }); } hasNet = false;
    fish.ex = EX("eyes=sparkle mouth=grin mark=heart"); evWin(); co_yield 0.8;
    co_return 0;
  }
  real fy = fish.y;
  co_yield tween(1.2, [this](real p) { dieAt(C_ABDUCTED, p * 0.6); });
  // 2026-12-22: 光線の中をゆらゆら上り、UFO の底から中へ入っていくのが見えるように（UFO の胴より上は隠す）
  co_yield tween(1.9, [this, fy](real p) {
    fish.y = fy - (fy - (ufoY + 4)) * ease(p); fish.x = ufoX + (fish.x - ufoX) * 0.9; fish.ox = jround(sin(T * 9) * 2 * (1 - p));
    fish.clipD = 2; fish.clipX = ufoY + 14; ufoBeam = jmax(10.0, fish.y - ufoY + 26);
    dieAt(C_ABDUCTED, 0.6 + p * 0.4);
  });
  fish.clipD = 0; fish.ox = 0;
  fish.dieK = -1; fish.vis = false; fish.rot = 0; fish.opts = Opts(); ufoBeam = 0; sfx("pop"); audio.tone(900, 0.5, W_SQUARE, 0.1, 0, 3);
  ufoFish = true;   // ユーザーの絵：金魚をのせた UFO が去っていく
  { Fx f = mkFx(FX_RING, ufoX, ufoY + 4, T, 0.4); fx.push_back(f); }
  { real uy = ufoY; co_yield tween(1.3, [this, uy](real p) { ufoY = uy + sin(p * JS_PI * 4) * 3 * (1 - p); }); }   // 窓の中に金魚がいるのを見せてから
  sfx("grow");
  { real ux = ufoX, uy = ufoY; co_yield tween(1.1, [this, ux, uy](real p) { ufoX = ux - 10 * sin(p * JS_PI) + 150 * p * p; ufoY = uy - 40 * p * p; }); }
  hasUfo = false; ufoFish = false;
  int d = co_yield deathSettle(C_ABDUCTED); co_return d;
}
Co Game::evChef() {   // 板前の手：掃除のブラシで払う
  evNeed = B_CLEAN; evLimit = 3.8;
  hasChef = true; chefX = clampd(fish.x + 20, 40, 130); chefY = -50; sfx("blink"); audio.duck(4);
  fish.free = false; fish.ex = EX("eyes=teary mouth=wavy sweat=true");
  co_yield tween(0.8, [this](real p) { chefY = -50 + (fish.y - 26 + 50) * ease(p); chefX = fish.x + 20; });
  evT0 = T;
  co_yield Until([this] { chefX = fish.x + 20 + sin(T * 4) * 3; return evResult != 0 || T - evT0 > evLimit; });
  if (!evResult) evResult = 3;
  if (evResult == 1) {
    evOk();
    hasBrush = true; brush = {198, 30, 0};
    co_yield tween(0.25, [this](real p) { brush.x = 198 + (chefX + 6 - 198) * p; brush.y = 30 + (chefY - 30) * p; });
    sfx("bonk"); fx.push_back(mkFx(FX_STAR, chefX, chefY, T, 0.6)); pushSym("@angry", chefX, chefY - 10, 1);
    { real cy = chefY, bx = brush.x, by = brush.y; co_yield tween(0.6, [this, cy, bx, by](real p) { chefY = cy - (cy + 80) * p * p; brush.x = bx + (204 - bx) * ease(p); brush.y = by - 50 * p; }); }
    hasChef = false; hasBrush = false;
    fish.ex = EX("eyes=sparkle mouth=grin mark=heart"); evWin(); co_yield 0.8;
    co_return 0;
  }
  fish.ex = Opts(); sfx("meow");
  real fy = fish.y;
  co_yield tween(0.25, [this, fy](real p) { chefY = fy - 26 + 10 * p; });
  { real cy = chefY; co_yield tween(0.55, [this, cy](real p) { chefY = cy - (cy + 80) * p * p; }); }   // いったん手を引いてから、絵の手が出てくる
  hasChef = false; fish.dir = fish.face = 1; fish.turnP = 0; fish.opts = Opts(); fish.rot = 0;
  for (int k = 0; k < 3; k++) setTimeoutT([this] { audio.tone(200, 0.08, W_SQUARE, 0.2); fx.push_back(mkFx(FX_STAR, fish.x, fish.y + 10, T, 0.3)); }, 0.8 + k * 0.45);
  {   // ユーザーの絵：板前の手がなでて、にぎって、シャリにのせる
    // 2026-12-22：寿司は大きく見せる（にぎられながら 1.4 倍まで。大きさごとのコマは tools/user_endings.py）
    int s = artIndex("sushi"), n = artCount(s);
    fish.ex = Opts(); fish.rollF = INT_MIN; fish.ox = fish.oy = 0; fish.rot = 0; fish.turnP = 0; fish.dieK = -1;
    for (int m = 0; m < n; m++) {
      fish.artK = s; fish.artF = m;
      co_yield (m < 2 ? 0.18 : 0.11) * 1.1;
    }
    fish.artK = -1;
    fish.opts = Opts(); fish.opts.parse("variant=sushi");
  }
  fish.eyes = "x";
  sfx("fanfare");
  co_yield 1.2;
  real fy2 = fish.y;
  co_yield tween(0.8, [this, fy2](real p) { fish.y = fy2 - (fy2 + 60) * ease(p); });
  fish.vis = false;
  int d = co_yield deathSettle(C_SUSHI); co_return d;
}
Co Game::evGhost() {   // おばけ：餌で気をそらす
  evNeed = B_FEED; evLimit = 4.2;
  int from = fish.x < 80 ? 1 : -1;
  hasGhost = true; ghostAngry = false; ghostX = from > 0 ? W + 20 : -20; ghostY = clampd(fish.y - 10, 50, 160); ghostA = 0; sfx("yawn"); audio.duck(4);
  fish.free = false; fish.ex = EX("eyes=teary brows=worried mouth=wavy sweat=true");
  real gx0 = ghostX; evT0 = T;
  co_yield Until([this, gx0, from] { real p = jmin(1.0, (T - evT0) / evLimit); ghostA = jmin(0.9, p * 3); ghostX = gx0 + (fish.x + from * 26 - gx0) * p; return evResult != 0 || p >= 1; });
  if (!evResult) evResult = 3;
  if (evResult == 1) {
    evOk();
    sfx("drop");
    for (int i = 0; i < 3; i++) ghostPellets.push_back({ghostX + rnd(-10, 10), WATER - i * 6});
    co_yield tween(1.0, [this, lp = (real)0](real p) mutable { real d = p - lp, k = 1 - exp(-1.8 * d); lp = p; for (auto& q : ghostPellets) q.y += 40 * d; ghostX += (ghostPellets[0].x - ghostX) * k; ghostY += (ghostPellets[0].y - ghostY) * k; });   // コマ数にたよらない
    ghostPellets.clear(); sfx("eat"); pushSym("@heart", ghostX, ghostY - 16, 1.2);
    { real gy = ghostY; co_yield tween(0.8, [this, gy](real p) { ghostA = 0.9 * (1 - p); ghostY = gy - 14 * p; }); }
    hasGhost = false;
    fish.ex = EX("eyes=sparkle mouth=grin mark=heart"); evWin(); co_yield 0.8;
    co_return 0;
  }
  ghostAngry = true; sfx("meow");
  real gx = ghostX, gy = ghostY;
  real fyg = fish.y, fyt = jmax(fyg, 84.0);
  co_yield tween(0.4, [this, gx, gy, fyg, fyt](real p) { fish.y = fyg + (fyt - fyg) * ease(p); ghostX = gx + (fish.x - gx) * p; ghostY = gy + (fish.y - gy) * p; });
  hasGhost = false; fx.push_back(mkFx(FX_FLASH, 0, 0, T, 0.15)); sfx("zap");
  fish.dir = fish.face = -1; fish.turnP = 0; fish.ex = Opts(); fish.opts = Opts();
  // ユーザーの絵：魂が体に入って、おばけの金魚になり、ひとだまと消えていく
  // 2026-12-22: 変わっていく途中だけ絵から（魂が背中から入る → 上から順に白くすける）。ぶるっと震えながら、行ったり来たりして染まる
  int s = artIndex("possessed"); static const int8_t F[] = {0, 1, 2, 3, 2, 3, 4, 3, 4, 5, 4, 5};
  for (int i = 0; i < 12; i++) {
    fish.artK = s; fish.artF = F[i]; if (i > 2) sfx(i % 2 ? "blink" : "pu");
    if (i > 3) fx.push_back(mkFx(FX_STEAM, fish.x + rnd(-14, 14), fish.y - 8, T, 0.7));
    co_yield tween(i < 3 ? 0.24 : 0.17, [this, i](real) { fish.ox = i > 2 ? jround(sin(T * 45)) : 0; });
  }
  fish.artK = -1; fish.ox = 0;
  // そこから元の版：おばけの金魚になって、しっぽがひとだまに
  fish.asset = "possessed_ghost"; fish.assetFrame = 3; sfx("grow");
  real as0 = artStageScale(stageNow()) / artStageScale(3); fish.assetScale = as0;
  co_yield tween(1.6, [this, as0](real p) { fish.assetScale = as0 + (1 - as0) * jmin(1.0, p * 3);   // 子どもの大きさから、ふわっとふくらむ
    fish.assetFrame = 3 + 2 * jclamp(p * 1.2, 0, 1); fish.oy = jround(sin(p * 9) * 2); });
  fish.assetFrame = NAN; fish.oy = 0; fx.push_back(mkFx(FX_FLASH, 0, 0, T, 0.1));
  co_yield 0.7;
  real gy1 = fish.y, gx1 = fish.x;
  co_yield tween(3.0, [this, gy1, gx1](real p) {
    fish.y = gy1 - (gy1 + 40) * p * p; fish.x = gx1 + sin(p * 9) * 12;
    if (frand() < 0.15) fx.push_back(mkFx(FX_STEAM, fish.x + 12, fish.y + 8, T, 0.7));
  });
  fish.vis = false; fish.asset = nullptr;
  int d = co_yield deathSettle(C_POSSESSED); co_return d;
}
// 死に際のコマ（fished）のくちびるの位置。r と dy は sprites.js の fished のコマと同じ
static const real FISHED_R[13] = {0, 0, 0, 0, 0, -0.3, -0.6, -0.9, -0.6, -1.0, -1.3, -1.45, -1.5708};
static const real FISHED_DY[13] = {0, 0, 0, 0, 0, -2, -3, -4, -4, -5, -6, -6, -6};
void Game::lipAt(int f, real* x, real* y) const {
  static const real NOSE[3] = {17, 20.5, 23};
  real nose = NOSE[stageNow() - 1] - 2; int d = fish.face; real rot = d * FISHED_R[f];
  real u = d * nose, v = 4;
  *x = fish.x + cos(rot) * u - sin(rot) * v; *y = fish.y + FISHED_DY[f] + sin(rot) * u + cos(rot) * v;
}
void Game::setDie(const char* k, real f) {   // dfr
  int idx = dieSeqIndex(k); if (idx < 0) return;
  fish.dieK = idx; fish.dieF = (int)std::max((double)0, std::min((double)dieHold(idx), (double)jround(f * dieSub(idx))));
}
Co Game::evHook() {   // 釣り針：餌で気をそらす
  evNeed = B_FEED; evLimit = 4.4;
  real hx = clampd(fish.x < 80 ? fish.x + 44 : fish.x - 44, 44, 116), hy = clampd(fish.y + 12, 104, 170);
  hookMir = hx > fish.x;   // 右向きにかみつくときは、針を左右反転
  hasHook = true; hookX = hx; hookY = -24; hookWorm = true; sfx("chapon"); audio.duck(4);
  auto wet = std::make_shared<bool>(false);
  co_yield tween(0.9, [this, hy, hx, wet](real p) { hookY = -24 + (hy + 24) * ease(p); if (!*wet && hookY > WATER) { *wet = true; splashAt(hx, 25); } });
  fish.free = true; fish.ex = EX("eyes=sparkle mouth=o mark=heart");
  evT0 = T;
  co_yield Until([this, hy] {
    fish.speed = 13; fish.turn = 5; fish.dir = hookX > fish.x ? 1 : -1;
    fish.tx = clampd(hookX - fish.dir * 22, 24, 136); fish.ty = clampd(hookY - 10, 36, 200);
    hookY = hy + sin(T * 3) * 2;
    return evResult != 0 || T - evT0 > evLimit;
  });
  if (!evResult) evResult = 3;
  if (evResult == 1) {
    evOk();
    real px = clampd(fish.x - fish.face * 46, 30, 130);
    decoy.clear(); for (int i = 0; i < 3; i++) decoy.push_back({px + (i - 1) * 7, WATER - 2 - i * 5}); sfx("drop");
    fish.dir = -fish.face; fish.ex = EX("eyes=sparkle mouth=o mark=!");
    co_yield tween(0.8, [this, px](real) { for (auto& q : decoy) q.y = jmin(q.y + 1.6, fish.y + 4); fish.tx = clampd(px - fish.dir * 20, 24, 136); fish.ty = clampd(fish.y, 40, 200); fish.speed = 60; });
    for (int i = 0; i < 3 && !decoy.empty(); i++) {
      XY q = decoy[0];
      co_yield swimTo(clampd(q.x - fish.dir * 18, 24, 136), clampd(q.y - 4, 36, 200), 70);
      fish.mouthS = "o"; fish.eatT = T; sfx("eat"); if (!decoy.empty()) decoy.erase(decoy.begin()); co_yield 0.12; fish.mouthS = nullptr; fish.chewUntil = T + 0.4;
    }
    decoy.clear();
    real hy0 = hookY;
    co_yield tween(0.6, [this, hy0](real p) { hookY = hy0 - (hy0 + 60) * p * p; });
    pushSym("@angry", hx, 14, 1.2);
    hasHook = false; fish.ex = EX("eyes=happy mouth=grin mark=note"); evWin(); co_yield 0.9;
    co_return 0;
  }
  // パクッ → チクッ → つりあげられる
  fish.free = false; fish.vx = fish.vy = 0;
  real fx0 = fish.x, fy0 = fish.y;
  { real mx, my; lipAt(0, &mx, &my); real ddx = hookX - mx, ddy = hookY - 6 - my;
    co_yield tween(0.25, [this, fx0, fy0, ddx, ddy](real p) { fish.x = fx0 + ddx * p; fish.y = fy0 + ddy * p; }); }
  hookMir = fish.face > 0;
  auto hookOn = [this](int f) { real mx, my; lipAt(f, &mx, &my); hookX = mx; hookY = my + 3; };
  fish.ex = Opts(); fish.rollF = INT_MIN;
  setDie("fished", 0); co_yield 0.15;
  setDie("fished", 1); sfx("eat"); fish.eatT = T; hookWorm = false; hookOn(1); co_yield 0.15;
  for (int f : {2, 3}) { sfx("mogu"); hookOn(f); for (int j = 0; j < 3; j++) { setDie("fished", f + j / 3.0); co_yield 0.22 / 3; } }
  setDie("fished", 4); sfx("bonk"); hookOn(4);
  co_yield 0.25;
  setDie("fished", 5); hookOn(5); co_yield 0.25;
  auto out = std::make_shared<bool>(false);
  for (int j = 0; j < 5; j++) {
    real fy = fish.y, step = j < 2 ? 12 : 22;
    co_yield tween(0.26, [this, j, fy, step, out, hookOn](real p) {
      int f = j < 4 ? 6 + ((int)floor(p * 4 + j)) % 4 : 10 + (int)jmin(1.0, floor(p * 2)); setDie("fished", f);
      fish.y = fy - step * ease(p); fish.ox = j < 4 ? jround(sin(T * 40) * 2) : 0; hookOn(f);
      if (!*out && fish.y < WATER + 6) { *out = true; splash(fish.x, WATER); splashAt(fish.x, 60); sfx("splash"); }
    });
    sfx("pu");
    if (j < 4) co_yield 0.12;
  }
  fish.ox = 0;
  setDie("fished", 12); hookOn(12);
  real fy1 = fish.y;
  co_yield tween(0.6, [this, fy1, out, hookOn](real p) { fish.y = fy1 - (fy1 + 50) * p * p; hookOn(12); if (!*out && fish.y < WATER + 6) { *out = true; splash(fish.x, WATER); sfx("splash"); } });
  fish.vis = false; fish.dieK = -1; hasHook = false;
  sfx("fanfare");
  int d = co_yield deathSettle(C_FISHED); co_return d;
}
Co Game::evHeat() {   // 猛暑：そうじ（水かえ・氷）で冷やす
  evNeed = B_CLEAN; evLimit = 4.4;
  hasSun = true; sunX = 110; sunY = -16; heat = 0; thermo = 0.3; sfx("grow"); audio.duck(4);
  co_yield tween(0.6, [this](real p) { sunY = -16 + 28 * ease(p); });
  pushSym("@ev_heat", fish.x, fish.y - 28, 1.4);
  fish.free = true; fish.speed = 16; fish.ex = EX("eyes=teary mouth=tongue sweat=true");
  evT0 = T;
  co_yield Until([this] {
    real p = jmin(1.0, (T - evT0) / evLimit);
    heat = 0.2 * p; thermo = 0.3 + 0.65 * p;
    if (frand() < 0.2) fx.push_back(mkFx(FX_STEAM, rnd(30, 130), WATER + 4, T, 0.8));
    if (frand() < 0.12) { bubbles.push_back({rnd(30, 130), FLOOR - 2, 1, -22}); if (frand() < 0.4) sfx("bubble"); }
    if (hypot(fish.tx - fish.x, fish.ty - fish.y) < 6) { fish.tx = rnd(30, 130); fish.ty = rnd(60, 190); }
    return evResult != 0 || p >= 1;
  });
  if (!evResult) evResult = 3;
  if (evResult == 1) {
    evOk();
    ices.clear(); for (int i = 0; i < 3; i++) ices.push_back({(real)(44 + i * 36 + rnd(-6, 6)), (real)(-10 - i * 8), 5, false});
    real h0 = heat, th0 = thermo, sy0 = sunY;
    co_yield tween(1.4, [this, h0, th0, sy0, lp = (real)0](real p) mutable {
      real d = (p - lp) * 1.4; lp = p;
      for (auto& c : ices) { if (c.y < WATER + 8) c.y += 80 * d; else c.y = WATER + 8 + sin(T * 4 + c.x) * 1.5; if (!c.wet && c.y > WATER) { c.wet = true; splash(c.x, WATER); sfx("chapon"); } }
      heat = h0 * (1 - p); thermo = th0 + (0.3 - th0) * p; sunY = sy0 - 30 * p * p;
    });
    hasSun = false; heat = 0;
    fish.ex = EX("eyes=closed mouth=smile blush=true mark=heart");
    evWin();
    co_yield tween(1.0, [this](real p) { for (auto& c : ices) c.s = jmax(1.0, 5 - p * 4); });
    ices.clear(); thermo = NAN;
    co_return 0;
  }
  fish.free = false;
  for (int i = 0; i < 8; i++) fx.push_back(mkFx(FX_STEAM, fish.x + rnd(-14, 14), fish.y - 10, T + i * 0.15, 0.9));
  {   // だんだんのぼせていく：いい湯 → ほてる → 真っ赤 → 目がまわる → ぐったり（ユーザーの希望 2026-12-22：急ぎすぎない）
    static const uint8_t FR[22] = {0, 1, 2, 3, 4, 5, 4, 5, 6, 7, 6, 7, 8, 9, 10, 9, 10, 11, 12, 13, 14, 15};
    static const float DU[22] = {.45, .45, .35, .55, .5, .5, .5, .5, .6, .6, .6, .6, .9, .3, .3, .3, .3, .22, .3, .35, 1.1, .3};
    int s = artIndex("boiled"); real h0 = heat; fish.ex = Opts(); fish.rollF = INT_MIN; fish.ox = fish.oy = 0; fish.rot = 0; fish.turnP = 0; fish.dieK = -1;
    for (int k = 0; k < 22; k++) {
      fish.artK = s; fish.artF = FR[k]; real q = k / 21.0; heat = h0 + 0.18 * q; thermo = 0.8 + 0.2 * q;
      if (k == 4) pushSym("@note", fish.x, fish.y - 34, 1.6);
      if (k == 12) { sfx("pu"); pushSym("!", fish.x, fish.y - 34, 0.9, true); }
      if (k == 17) sfx("pop");
      if (k == 20) sfx("death");
      for (int i = 0; i < 1 + (int)(q * 3); i++) fx.push_back(mkFx(FX_STEAM, fish.x + rnd(-14, 14), fish.y - 12, T + rnd(0, 0.4), 0.9));   // 湯気も、だんだんふえる
      real amp = k < 4 || k >= 20 ? 0 : k < 13 ? 1 : 2; co_yield tween(DU[k], [this, amp](real) { fish.oy = jround(sin(T * (amp > 1 ? 7 : 3)) * amp); });
    }
    fish.artK = -1; fish.oy = 0;
  }
  fish.opts = Opts(); fish.opts.parse("variant=boiled boiled=true eyes=x mouth=smile blush=true");   // 2026-12-21: のぼせたら目は ×
  pushSym("@note", fish.x, fish.y - 30, 1.8); sfx("yawn");
  co_yield 0.8;
  { real sy = sunY, h0 = heat; co_yield tween(0.7, [this, sy, h0](real p) { sunY = sy - 45 * p * p; heat = h0 * (1 - p); }); }   // 太陽は上へ帰る
  hasSun = false; heat = 0; thermo = NAN;
  int d = co_yield deathSettle(C_BOILED); co_return d;
}
static void shutter() { audio.tone(2400, 0.03, W_SQUARE, 0.15); audio.noiseBurst(0.08, 4000, 0.2); audio.tone(1600, 0.04, W_SQUARE, 0.1, 0.08); }
Co Game::evCamera() {   // カメラ：ふれあいでポーズ（間に合わないと、写真に魂をとられる）
  evNeed = B_TOUCH; evLimit = 4.2;
  hasCamera = true; camX = 80; camY = 270; camFlash = false; sfx("blink"); audio.duck(4);
  co_yield tween(0.6, [this](real p) { camY = 270 - 78 * ease(p); });
  pushSym("@ev_camera", 80, 150, 1.4);
  fish.free = true; fish.speed = 20; fish.ex = EX("eyes=side mouth=o mark=?");
  evT0 = T;
  auto said = std::make_shared<int>(0);
  co_yield Until([this, said] {
    int n = (int)floor((T - evT0) / (evLimit / 3));
    if (n > *said && n < 3) { *said = n; pushSym(std::to_string(3 - n), 80, 160, 0.6, true); sfx("blink"); }
    if (hypot(fish.tx - fish.x, fish.ty - fish.y) < 6) { fish.tx = rnd(30, 130); fish.ty = rnd(70, 160); }
    return evResult != 0 || T - evT0 > evLimit;
  });
  if (!evResult) evResult = 3;
  if (evResult == 1) {
    evOk();
    co_yield swimTo(80, 120, 70); fish.free = false;
    fish.ex = EX("front=true eyes=sparkle mouth=grin blush=true");
    co_yield fingerTo(104, 104, 0.4);
    pushSym("@heart", 104, 78, 1.0); co_yield 0.3;
    camFlash = true; fx.push_back(mkFx(FX_FLASH, 0, 0, T, 0.12)); shutter();
    co_yield 0.15; camFlash = false;
    co_yield fingerOut(0.3);
    hasPhoto = true; photoX = 80; photoY = 190;
    co_yield tween(0.6, [this](real p) { photoY = 190 - 40 * ease(p); });
    evWin(); fish.ex = EX("eyes=happy mouth=grin mark=heart");
    co_yield 1.0;
    real cy = camY, py = photoY;
    co_yield tween(0.5, [this, cy, py](real p) { camY = cy + 90 * p; photoY = py + 110 * p; });
    hasCamera = false; hasPhoto = false;
    co_return 0;
  }
  fish.free = false; fish.vx = fish.vy = 0;
  fish.ex = EX("eyes=closed mouth=yawn"); sfx("yawn"); co_yield 0.5;
  setTimeoutT([this] { camFlash = true; fx.push_back(mkFx(FX_FLASH, 0, 0, T, 0.15)); shutter(); }, 0.6);
  setTimeoutT([this] { camFlash = false; }, 0.8);
  co_yield dieTo(C_PHOTO);
  fish.opts = Opts(); fish.opts.parse("variant=photo photo=true");
  real cy = camY;
  co_yield tween(0.6, [this, cy](real p) { camY = cy + 90 * p; });
  hasCamera = false;
  int d = co_yield deathSettle(C_PHOTO); co_return d;
}
// ---------------- お客さん ----------------
static const int NVK = 7;   // お客さんの種類（Game::VK_COUNT と同じ。updateVisitor で確かめる）
// もらった飾りの置き場。手前と奥の丘に散らして、まばらに置く（ユーザー「もう少しまばらに」2026-12-23）。図鑑の飾りはさらに上（decor.cpp の HILL）なので重ならない
static const real GIFT_X[NVK] = {52, 76, 101, 64, 122, 89, 112}, GIFT_UP[NVK] = {0, 1, 0, 8, 1, 7, 8};
static real giftY(int k) { return sandY(GIFT_X[k]) + 1 - (decorLv() > 0 ? GIFT_UP[k] : 0); }   // 丘は図鑑の飾りが 1 段目になると出る。それまでは砂の上
// 合図：ハート 1.5 秒 ⇔ 怒りマーク 1.3 秒 の繰り返し（ユーザーの決定 2026-12-23：「ハートと怒るを交互に繰り返す」「怒るの時に触ると死ぬ」）
static const real CUE_ON = 1.5, CUE_BAD = 1.3, CUE_CYCLE = CUE_ON + CUE_BAD, WILD = 0.12, CUE_LATE = 0.25;   // CUE_LATE＝ハートが消えた直後も成功にする長さ（本体はふれあいの受け取りが 0.15 秒おくれるため）
void Game::updateVisitor(real dt, bool idle) {
  static_assert(NVK == VK_COUNT, "NVK");
  if (giftDrop.on) {   // もらった飾りが、ゆらゆら置き場まで落ちる
    GiftDrop& d = giftDrop; real tx = GIFT_X[d.kind], ty = giftY(d.kind);
    d.vy = jmin(d.vy + 80 * dt, (real)50); d.y += d.vy * dt; d.x += (tx - d.x) * jmin((real)1, dt * 2.5);
    if (d.y >= ty) { d.on = false; sandPuff(tx, ty, 5); sfx("koton"); setTimeoutT([] { sfx("twinkle"); }, 0.3); }
  }
  if (mode != M_PLAY) {   // 結末が始まったら、お客さんは急ぎ足で画面の外へ帰る（ぱっと消えないように）。事故の死に際は visitDeath が動かす
    if (hasVis && (mode == M_ENDING || (mode == M_DEAD && !visKill))) { vis.going = true; vis.ride = vis.falling = vis.pinch = false; vis.dig = 0; }
    if (hasVis && vis.going) {
      if (vis.kind == VK_FROG) { vis.swim = vis.jump = true; vis.kick = fmod(vis.kick + dt / 0.8, (real)1); vis.tgx = 0;   // 脚をちぢめて、けるたびにスーッと上へ
        vis.tgy = vis.kick < 0.24 ? -30 : -150 * exp(-(vis.kick - 0.24) * 1.6); const real y0 = vis.y; vis.y += vis.tgy * dt;
        if (y0 >= WATER - 4 && vis.y < WATER - 4) { sfx("splash"); for (int k = 0; k < 6; k++) fx.push_back(mkDrop(vis.x + rnd(-6, 6), WATER, rnd(-30, 30), rnd(-60, -20), T, 0.5)); } }
      else if (vis.kind == VK_SHRIMP) {   // ぴょん、ぴょんと、はねて逃げる
        vis.hop += dt; real ph = fmod(vis.hop, 0.6) / 0.6; vis.jump = ph < 0.45; vis.x += (vis.vx < 0 ? -75 : 75) * dt * (vis.jump ? 1.9 : 0.35); }
      else { vis.vx = (vis.vx < 0 ? -1 : 1) * jmax((real)16, fabs(vis.vx)); vis.vy = 0; vis.x += (vis.vx < 0 ? -75 : 75) * dt; }
      if (vis.x < -44 || vis.x > W + 44 || vis.y < -44) hasVis = false;
    }
    return;
  }
  if (!hasVis) {
    if (idle && !ev && !gest.live && T > visitAt) {
      int kind = (int)(frand() * (int)VK_COUNT);
      if (forceVisitor >= 0) kind = forceVisitor;
      int from = frand() < 0.5 ? -1 : 1;
      vis = Vis(); vis.kind = kind; vis.id = ++visSeq; vis.t0 = T;
      switch (kind) {
        case VK_SNAIL: vis.x = rnd(46, 114); vis.y = -14; vis.vx = rnd(-3, 3); vis.vy = 7; break;   // ガラスの上のはしから入ってくる
        case VK_CRAB: vis.x = from < 0 ? -12 : W + 12; vis.y = SAND_Y - 5; vis.vx = -from * 16; break;
        case VK_TURTLE: vis.x = from < 0 ? -30 : W + 30; vis.y = 66; vis.vx = -from * 12; break;
        case VK_LOACH: vis.x = from < 0 ? -18 : W + 18; vis.y = SAND_Y - 7; vis.vx = -from * 22; break;
        case VK_CATFISH: vis.x = from < 0 ? -40 : W + 40; vis.y = FLOOR - 16; vis.vx = -from * 11; break;
        case VK_FROG:   // 水面から飛びこんでくる
          vis.x = rnd(40, 120); vis.y = -34; vis.vx = -from * 16; vis.jump = vis.swim = true; vis.kick = 0.23; vis.sx = clampd(vis.x - from * 44, 40, W - 40); vis.sy = SAND_Y - 5;
          break;
        default: vis.x = from < 0 ? -12 : W + 12; vis.y = rnd(70, 170); vis.vx = -from * 26; break;
      }
      vis.wild = forceVisitor < 0 && kind != VK_SNAIL && frand() < WILD && kind != VK_FROG;   // たまに、自然に事故が起きる（ユーザーの希望 2026-12-22）。カエルは自分からはおそわない（2026-12-23「何もしないと襲ってくる」）
      hasVis = true; visitAt = INFINITY;   // お客さんは一生に 1 回まで（ユーザーの決定 2026-12-23）。次の金魚になると resetScene でまた予約する
      sfx(kind == VK_CRAB ? "hic" : "bubble");
      if (!busy) {
        gestAt = jmax(gestAt, T + 8); fish.cruise = false; fish.wps.clear();
        gest.it = gVisitorLook(vis.id); gest.wait = 0; gest.cond = nullptr; gest.live = true; gest.gen++;
      }
    }
    return;
  }
  Vis& v = vis;
  if (v.wild && visReady()) v.seen += dt;   // ハートが画面に見えていた秒数
  if (v.wild && v.seen > CUE_ON * 0.8 && visTouchable() && !visReady(CUE_LATE)) { touchVisitor(true); return; }   // ハートを 1 回見送ったら
  auto leave = [&] { hasVis = false; };
  if (!v.touched && v.cueT0 == 0 && v.kind != VK_SNAIL && v.kind != VK_FROG) v.x += v.vx * dt * 1.4;   // 画面に入るまでは急ぎ足
  if (visTouchable()) v.shown += dt; else if (!v.touched) v.cueT0 = 0;   // かくれている間は止める。また見えたらハートから
  if (visTouchable() && fish.free && !napping) {   // 合図が金魚の顔にかぶらないように、金魚が横へよける
    static const real UP[VK_COUNT] = {16, 28, 15, 18, 16, 24, 46}; real cx = clampd(v.x, 14, W - 14), cy = clampd(v.y - UP[v.kind], 46, FLOOR) - 10;
    if (fabs(fish.x - cx) < 24 && fabs(fish.y - cy) < 20) { real to = cx + (fish.x < cx ? -44 : 44); if (to < 24 || to > 136) to = cx + (fish.x < cx ? 44 : -44); fish.cruise = false; fish.wps.clear(); fish.tx = clampd(to, 24, 136); fish.ty = fish.y; fish.speed = jmax(fish.speed, (real)34); }
  }
  if (v.cueT0 == 0 && v.x > 36 && v.x < W - 36) v.cueT0 = T;   // 画面に入ったら合図を始める
  const bool hold = !v.touched && v.shown < CUE_CYCLE && T - v.t0 < 60;   // 合図をひとまわり見せるまでは、帰らずに待つ
  if (hold && v.kind != VK_FROG && (v.vx > 0 ? v.x > W - 48 : v.x < 48)) v.pauseUntil = jmax(v.pauseUntil, T + 0.1);
  switch (v.kind) {
    case VK_SNAIL:
      if (v.going) { v.x += v.vx * dt; if (v.x < -20 || v.x > W + 20) leave(); break; }   // 横へ這って、ガラスの外へ帰る
      if (!(v.hideUntil > T)) { v.x += v.vx * dt; v.y += v.vy * (v.y < WATER + 4 ? 3 : 1) * dt; }
      if (v.y > FLOOR - 4) v.y = FLOOR - 4;
      if ((v.y >= FLOOR - 4 || T - v.t0 > 24) && !hold && !(v.touched && gest.live)) { v.going = true; v.vx = v.x < W / 2 ? -20 : 20; v.vy = 0; }
      break;
    case VK_CRAB:
      if (!(v.pauseUntil > T)) v.x += v.vx * dt;
      if (frand() < dt * 0.4) { if (!(v.pauseUntil > T) && !v.look) { sfx("blink"); setTimeoutT([] { sfx("blink"); }, 0.12); } v.pauseUntil = jmax(v.pauseUntil, T + rnd(0.4, 1.0)); }   // 止まる時に、かちかち
      if (v.x < -20 || v.x > W + 20) leave();
      break;
    case VK_TURTLE:
      if (!v.falling) v.y = 66 + sin((T - v.t0) * 2) * 8;
      if (!(v.pauseUntil > T)) { v.x += v.vx * dt * (sin(T * 5) > -0.3 ? 1 : 0.2); v.neck = jmax(0.0, v.neck - dt * 2); }
      else v.neck = jmin(1.0, v.neck + dt * 2);
      if (!v.ride && frand() < dt * 0.25) v.pauseUntil = jmax(v.pauseUntil, T + rnd(1, 2));
      if (v.x < -36 || v.x > W + 36) leave();
      break;
    case VK_LOACH:
      if (v.digUntil > T) v.dig = jmin(1.0, v.dig + dt * 3);
      else { v.dig = jmax(0.0, v.dig - dt * 4); if (v.dig < 0.05 && !(v.pauseUntil > T)) v.x += v.vx * dt * (0.6 + 0.4 * sin(T * 9)); }
      if (!(v.pauseUntil > T) && fabs(v.vx) < 1) v.vx = (v.vx < 0 ? -1 : 1) * 22;
      if (!(v.digUntil > T) && frand() < dt * 0.25) { v.digUntil = T + rnd(1.2, 2.2); sandPuff(v.x, SAND_Y, 5); sfx("brush"); }
      if (v.x < -24 || v.x > W + 24) leave();
      break;
    case VK_CATFISH:
      if (!(v.pauseUntil > T)) { v.x += v.vx * dt; v.y = FLOOR - 16 + sin(T * 1.2) * 2; }
      if (!v.eat) v.open = v.yawnUntil > T ? jmin(1.0, v.open + dt * 2) : jmax(0.0, v.open - dt * 3);
      if (!v.eat && frand() < dt * 0.12) { if (!(v.yawnUntil > T)) sfx("yawn"); v.yawnUntil = T + 1.2; }
      if (v.x < -48 || v.x > W + 48) leave();
      break;
    case VK_FROG: {
      const real floorY = SAND_Y - 7;
      auto plop = [&] { sfx("splash"); for (int k = 0; k < 6; k++) fx.push_back(mkDrop(v.x + rnd(-6, 6), WATER, rnd(-30, 30), rnd(-60, -20), T, 0.5)); };
      if (v.y < WATER + 6 && T - v.t0 < 1.5) { bool out = v.y < WATER - 4; v.y += 130 * dt; if (out && v.y >= WATER - 4) plop(); break; }   // 画面の上から、水面へ飛びこむ
      v.puff = jmax(0.0, v.puff - dt * 1.4);
      if (v.eat) break;   // 舌の場面の間は動かない
      // 泳ぎ：脚をちぢめて、ける瞬間だけ加速し、のびたままスーッと進む（ユーザーの希望 2026-12-22：泳ぎを作り直す）
      auto swimTo = [&](real x, real y) { if (!v.swim) v.kick = 0; v.swim = true; v.jump = true; v.sx = clampd(x, 36, W - 36); v.sy = y; };
      const bool stay = v.pauseUntil > T, home = T - v.t0 > 11 && !stay && !hold;   // 前は 24 秒。ほかのお客さんの倍以上いて、怒りマークの間に押してしまう機会が多かった
      if (home && v.sy > 0) swimTo(v.x + sgn(v.vx) * 24, -30);   // 帰る：上へ泳いで、水面から出ていく
      if (v.swim) {
        if (stay && v.sy < floorY) { v.sx = v.x; v.sy = floorY; }   // 仲よしの間は、近くの砂におりる
        const real KT = 1.15; real k0 = v.kick; v.kick += dt / KT; if (v.kick >= 1) v.kick -= 1;
        real dx = v.sx - v.x, dy = v.sy - v.y, d = jmax((real)1, hypot(dx, dy));
        if (k0 < 0.24 && v.kick >= 0.24) {   // ける
          real sp = clampd(d * 2.4, 34, 78); v.tgx = dx / d * sp; v.tgy = dy / d * sp;
          if (fabs(dx) > 3) v.vx = (dx > 0 ? 1 : -1) * jmax((real)16, fabs(v.vx));
          bubbles.push_back({v.x - sgn(v.vx) * 18, v.y - 6, (real)(1 + (frand() < 0.4)), rnd(-20, -12)});
        }
        real dec = exp(-dt * 1.9); v.tgx *= dec; v.tgy *= dec;   // 水のていこうで、だんだんおそく
        v.x += v.tgx * dt; v.y += (v.tgy + (v.kick < 0.24 ? 5 : 0)) * dt;
        if (home && v.y < WATER - 6) { if (!v.going) { v.going = true; plop(); } v.y -= 70 * dt; if (v.y < -34) leave(); break; }   // 水面から出て、画面の上まで行ってから消える
        if (v.y >= floorY && v.sy >= floorY) { v.y = floorY; v.swim = v.jump = false; v.vy = v.tgx = v.tgy = 0; v.hop = 0; sandPuff(v.x, SAND_Y, 4); }
        else if (!home && v.sy < floorY && d < 12) swimTo(v.x + sgn(v.vx) * rnd(16, 40), floorY + 2);   // 上まで来たら、ななめに砂へ
      } else if (v.y < floorY || v.vy < 0) {   // 仲よしの、その場のジャンプ
        v.jump = true; v.vy = jmin(v.vy + 90 * dt, (real)62); v.y += v.vy * dt;
        if (v.y >= floorY && v.vy > 0) { v.y = floorY; v.vy = 0; v.jump = false; sandPuff(v.x, SAND_Y, 4); }
      } else if (!stay) {   // 砂の上：ひと休みして、また泳ぎだす
        v.hop += dt;
        if (v.hop > 2.6) { v.hop = rnd(0, 1.0); real to = v.x < 60 ? 1 : v.x > W - 60 ? -1 : sgn(v.vx); v.vx = to * fabs(v.vx); swimTo(v.x + to * rnd(34, 60), rnd(118, 150)); }
        else if (frand() < dt * 0.2) { v.puff = 1; sfx("ribbit"); }
      }
      break; }
    default: {
      v.hop += dt; real ph = fmod(v.hop, 0.9) / 0.9;
      if (!(v.pauseUntil > T)) v.x += v.vx * dt * (ph < 0.35 ? 2.2 : 0.3);
      v.y += sin(T * 2) * 4 * dt;
      { bool j = ph < 0.35; if (j && !v.jump && ++v.full % 3 == 0) sfx("pop"); v.jump = j; }   // 3 回に 1 回だけ、ぴょん
      if (v.x < -20 || v.x > W + 20) leave();
      break; }
  }
}
void Game::friendV() {   // お客さんと仲よくできたら なかよし +1、まだもらっていなければ飾りをくれる
  if (vis.friendDone || mode != M_PLAY) return;
  vis.friendDone = true; sfx("card");
  pushSym("@heart v", clampd(fish.x, 40, 120), fish.y - 24, 1.3);
  fx.push_back(mkFx(FX_HEART, fish.x, fish.y - 14, T, 1.0));
  if (!((g->gifts >> vis.kind) & 1)) giveGift(vis.kind);
}
// ---- ふれあいの合図：お客さんが画面にいる間、上に吹き出し。ハートの時に押せば仲よし、赤い怒りマークの時に押すと事故 ----
bool Game::visTouchable() const {
  return mode == M_PLAY && hasVis && !vis.touched && vis.cueT0 > 0 && !busy && !ev && fish.vis && g->s.phase == ALIVE
      && !vis.going && vis.y > WATER + 4 && vis.x > 34 && vis.x < W - 34;   // 画面の内側にいる間だけ（gVisitor が近づける所）
}
bool Game::visReady(real late) const { return visTouchable() && fmod(T - vis.cueT0, CUE_CYCLE) < CUE_ON + late; }
void Game::touchVisitor(bool wild) {
  static const Visitor VV[VK_COUNT] = {V_OTHER, V_CRAB, V_SHRIMP, V_TURTLE, V_LOACH, V_CATFISH, V_FROG};   // VisKind → Visitor
  bool ok = !wild && visReady(CUE_LATE);
  vis.touched = true;
  CauseId acc = g->visitorResult(VV[vis.kind], ok);
  endGesture();
  if (acc >= 0) {   // 失敗：その場で事故の演出へ
    sfx("nope");
    fish.ex = Opts(); fish.rot = 0; fish.oy = 0; fish.ox = 0;
    busy = true; queued = -1; fish.cruise = false; fish.free = false;
    startTask(visitDeath(acc));
    return;
  }
  vis.pauseUntil = jmax(vis.pauseUntil, T + 2.0);
  if (ok) { sfx("pet"); static const real UP[VK_COUNT] = {16, 28, 15, 18, 16, 24, 46}; pushSym("@heart", clampd(vis.x, 20, W - 20), clampd(vis.y - UP[vis.kind] - 12, 40, FLOOR), 1.4); }   // 通じたことを、すぐ見せる
  gestAt = jmax(gestAt, T + 8); fish.cruise = false; fish.wps.clear();
  if (ok) gest.it = gVisitor(vis.id);
  else {   // タニシで失敗：からにこもって、おしまい（死なない）
    vis.hideUntil = T + 2.5; sfx("pop");
    fish.ex = EX("eyes=teary brows=worried mouth=wavy"); fish.surpT = T;
    gest.it = gVisitorLook(-1);
  }
  gest.wait = 0; gest.cond = nullptr; gest.live = true; gest.gen++;
}
void Game::giveGift(int kind) {
  g->gifts |= (uint8_t)(1u << kind);
  giftDrop.on = true; giftDrop.kind = kind;
  giftDrop.x = clampd(vis.x, 20, W - 20); giftDrop.y = clampd(vis.y - 10, WATER + 10, FLOOR - 30); giftDrop.vy = 0;
  sfx("fanfare");
  if (onSave) onSave(*g);
}
Co Game::gVisitorLook(int vid) {   // お客さんが来た：見るだけ（ふれあいはボタンで）
  if (vid >= 0) { fish.ex = EX("eyes=sparkle mouth=o mark=!"); fish.dir = vis.x > fish.x ? 1 : -1; }
  co_yield 1.4;
  if (vid >= 0 && visAlive(vid)) fish.dir = vis.x > fish.x ? 1 : -1;
  co_yield 0.4;
  co_return 0;
}
Co Game::gVisitor(int vid) {
  auto go = [this](real x, real y, real sp) {
    fish.free = true; fish.cruise = false; fish.speed = sp; fish.turn = 5; fish.tx = clampd(x, 24, 136); fish.ty = clampd(y, 36, FLOOR - 4);
    return Until([this] { return hypot(fish.x - fish.tx, fish.y - fish.ty) < 3; });
  };
  // ふれあいに成功したときの仲よしの動き（失敗は touchVisitor でその場で事故になる）
  co_yield 0.3;
  if (!visAlive(vid)) co_return 0;
  Vis& v = vis;
  if (v.kind != VK_SNAIL) {   // 画面の中まで来てから近づく
    fish.ex = EX("eyes=sparkle mouth=o mark=!");
    co_yield Until([this, vid] {
      if (!visAlive(vid)) return true;
      fish.free = true; fish.speed = 30; fish.tx = clampd(vis.x + (vis.vx >= 0 ? 34 : -34), 30, 130); fish.ty = clampd(vis.y - 28, 44, FLOOR - 20); fish.dir = vis.x > fish.x ? 1 : -1;
      return vis.x > 34 && vis.x < 126;
    });
    if (!visAlive(vid)) co_return 0;
  }
  if (v.kind == VK_TURTLE) {   // 首をのばしてあいさつ → 背中に乗って、のそのそ一緒に
    fish.ex = EX("eyes=sparkle mouth=o mark=!");
    co_yield Until([this, vid] {
      if (!visAlive(vid)) return true;
      fish.free = true; fish.speed = 45; fish.tx = clampd(vis.x + sgn(vis.vx) * 22, 24, 136); fish.ty = vis.y + 8; fish.dir = vis.x > fish.x ? 1 : -1;
      return hypot(fish.x - fish.tx, fish.y - fish.ty) < 5;
    });
    if (!visAlive(vid)) co_return 0;
    v.pauseUntil = T + 1.6; v.neck = 0; fish.dir = -sgn(v.vx) ? -sgn(v.vx) : 1; sfx("pet"); co_yield 1.0;
    if (!visAlive(vid)) co_return 0;
    v.happy = true; v.ride = true; fish.ex = EX("eyes=happy mouth=grin blush=true mark=note");
    for (int k = 0; k < 16 && visAlive(vid); k++) { fish.tx = clampd(v.x - sgn(v.vx) * 2, 24, 136); fish.ty = clampd(v.y - 24, 30, FLOOR - 4); fish.dir = v.vx > 0 ? 1 : -1; co_yield 0.25; }
    if (visAlive(vid)) v.ride = false;
    fish.ex = EX("eyes=sparkle mouth=smile"); if (visAlive(vid)) friendV(); co_yield go(fish.x, fish.y - 30, 40); co_yield 0.4;
    co_return 0;
  }
  if (v.kind == VK_LOACH) {   // のぞきこむ → 砂にもぐる → ばっと出てきて、びっくり
    fish.ex = EX("eyes=sparkle mouth=o mark=?");
    int side = fish.x < v.x ? -1 : 1;
    co_yield Until([this, vid, side] {
      if (!visAlive(vid)) return true;
      fish.free = true; fish.speed = 50; fish.tx = clampd(vis.x + side * 28, 24, 136); fish.ty = FLOOR - 12; fish.dir = -side;
      return hypot(fish.x - fish.tx, fish.y - fish.ty) < 5;
    });
    if (!visAlive(vid)) co_return 0;
    v.vx = (v.vx < 0 ? -1 : 1) * 0.01; v.pauseUntil = T + 4;
    v.digUntil = T + 1.6; sandPuff(v.x, SAND_Y, 8); fish.ex = EX("eyes=side mouth=o mark=?"); co_yield 1.6;
    if (!visAlive(vid)) co_return 0;
    v.digUntil = 0; sandPuff(v.x, SAND_Y, 10); sfx("pop"); fish.surpT = T; fish.sq = 1.2; fish.ex = EX("eyes=surprised mouth=o mark=!");
    co_yield go(fish.x - fish.face * 28, fish.y - 30, 80); fish.ex = EX("eyes=teary mouth=smile");
    if (visAlive(vid)) { v.happy = true; friendV(); }
    co_yield 0.8; co_return 0;
  }
  if (v.kind == VK_CATFISH) {   // ごあいさつ → 大あくび → あわてて逃げる
    fish.ex = EX("eyes=sparkle mouth=grin mark=!");
    co_yield Until([this, vid] {
      if (!visAlive(vid)) return true;
      fish.free = true; fish.speed = 45; fish.tx = clampd(vis.x + sgn(vis.vx) * 44, 24, 136); fish.ty = clampd(vis.y - 4, 36, FLOOR - 4); fish.dir = vis.x > fish.x ? 1 : -1;
      return hypot(fish.x - fish.tx, fish.y - fish.ty) < 5;
    });
    if (!visAlive(vid)) co_return 0;
    v.pauseUntil = T + 2.5; sfx("pet"); co_yield 0.6;
    if (!visAlive(vid)) co_return 0;
    v.yawnUntil = T + 1.2; sfx("yawn"); fish.ex = EX("eyes=surprised mouth=o sweat=true"); fish.surpT = T; co_yield 0.5;
    co_yield go(fish.x + sgn(v.vx) * 40, fish.y - 40, 95); fish.ex = EX("eyes=teary brows=worried mouth=wavy");
    if (visAlive(vid)) friendV();
    co_yield 0.8; co_return 0;
  }
  if (v.kind == VK_FROG) {   // のどをふくらませて「ケロッ」→ 一緒にぴょんぴょん
    v.pauseUntil = T + 7; fish.ex = EX("eyes=sparkle mouth=o mark=!");
    co_yield Until([this, vid] { return !visAlive(vid) || !vis.jump; });   // 砂におりるまで待つ
    if (!visAlive(vid)) co_return 0;
    { int s = fish.x < v.x ? -1 : 1; co_yield go(v.x + s * 26, v.y - 8, 45); }
    if (!visAlive(vid)) co_return 0;
    fish.dir = v.x > fish.x ? 1 : -1; v.vx = (fish.x > v.x ? 1 : -1) * fabs(v.vx);
    for (int k = 0; k < 2 && visAlive(vid); k++) { v.puff = 1; sfx("ribbit"); co_yield 0.6; }
    if (!visAlive(vid)) co_return 0;
    fish.ex = EX("eyes=happy mouth=grin blush=true mark=note");
    for (int k = 0; k < 3 && visAlive(vid); k++) {   // 一緒にジャンプ
      v.vy = -48; v.y -= 0.2; v.jump = true; sfx("boing");
      real y0 = fish.y;
      co_yield tween(0.5, [this, y0](real p) { fish.y = y0 - sin(p * JS_PI) * 14; });
      co_yield 0.25;
    }
    if (visAlive(vid)) friendV();
    fish.ex = EX("eyes=sparkle mouth=smile"); co_yield go(fish.x, fish.y - 24, 40); co_yield 0.6;
    co_return 0;
  }
  if (v.kind == VK_SNAIL) {
    fish.ex = EX("eyes=surprised mark=?");
    for (int k = 0; k < 3 && visAlive(vid); k++) { co_yield go(v.x - fish.face * 24, v.y + 4, 40); fish.dir = v.x > fish.x ? 1 : -1; fish.ex = EX("eyes=sparkle mouth=o"); co_yield 0.6; }
    if (!visAlive(vid)) co_return 0;
    v.hideUntil = T + 1.4; sfx("pop"); fish.ex = EX("eyes=surprised mouth=o mark=!"); fish.sq = 1; co_yield 1.6;
    if (visAlive(vid)) {   // 顔を出したタニシの背中に乗って、ガラスをゆっくり下りる
      fish.ex = EX("eyes=happy mouth=grin blush=true mark=note"); sfx("pet");
      for (int k = 0; k < 16 && visAlive(vid); k++) { fish.free = true; fish.speed = 40; fish.tx = clampd(v.x + 2, 24, 136); fish.ty = clampd(v.y - 15, 30, FLOOR - 12); fish.dir = v.vx >= 0 ? 1 : -1; co_yield 0.25; }
    }
    fish.ex = EX("eyes=sparkle mouth=smile"); if (visAlive(vid)) friendV(); co_yield 0.8;
    co_return 0;
  }
  if (v.kind == VK_CRAB) {
    v.pauseUntil = T + 6;   // 待っていてくれる
    fish.ex = EX("eyes=sparkle mark=!");
    co_yield go(v.x - fish.face * 34, FLOOR - 18, 45);
    co_yield Until([this, vid] {
      if (!visAlive(vid)) return true;
      fish.tx = clampd(vis.x - fish.face * 32, 24, 136); fish.ty = FLOOR - 18; fish.dir = vis.x > fish.x ? 1 : -1;
      return fabs(fish.x - fish.tx) < 4 || vis.x < -10 || vis.x > W + 10;
    });
    if (!visAlive(vid)) co_return 0;
    v.pauseUntil = T + 2.4; fish.ex = EX("eyes=happy mouth=grin blush=true mark=note");   // はさみをカチカチ鳴らして、ごあいさつ
    for (int k = 0; k < 6 && visAlive(vid); k++) { v.pinch = !v.pinch; sfx(k % 2 ? "pet" : "blink"); fish.oy = k % 2 ? 0 : -2; co_yield 0.25; }
    fish.oy = 0; if (visAlive(vid)) { v.pinch = false; friendV(); }
    fish.ex = EX("eyes=sparkle mouth=smile"); co_yield go(fish.x - fish.face * 20, FLOOR - 40, 45); co_yield 0.6;
    co_return 0;
  }
  // エビ：追いかけっこ
  fish.ex = EX("eyes=sparkle mouth=grin mark=!");
  for (int k = 0; k < 6 && visAlive(vid); k++) {
    fish.ex = EX(k % 2 ? "eyes=sparkle mouth=o" : "eyes=sparkle mouth=grin"); co_yield go(v.x - sgn(v.vx) * 26, v.y, 75);
  }
  fish.ex = EX("eyes=side mouth=pout mark=?"); if (visAlive(vid)) friendV(); co_yield 0.9;
  co_return 0;
}
// ---- 丸のみ（ナマズ・カエル）----
const char* Game::visMouthKey() const {
  const Vis& v = vis;
  if (!hasVis) return nullptr;
  return v.kind == VK_CATFISH ? catfishKey(T, v.open, v.belly) : v.kind == VK_FROG ? frogKey(v.jump, v.puff, v.open, v.full) : nullptr;
}
bool Game::visMouth(real* mx, real* my, real* far) const {
  static const char* WIDE[VK_COUNT] = {nullptr, nullptr, nullptr, nullptr, nullptr, "cf5", "frog2"};   // いちばん大きくあけたコマ
  real a, b, f, h; const char* k = visMouthKey(); int d = vis.vx >= 0 ? 1 : -1;
  if (!k || !(propMouth(k, &a, &b, &f, &h) || (WIDE[vis.kind] && propMouth(WIDE[vis.kind], &a, &b, &f, &h)))) { a = -24; b = -2; f = -10; }
  *mx = jround(vis.x) - d * a; *my = jround(vis.y) + b; *far = jround(vis.x) - d * f; return true;
}
// 口のほうへ引きこむ。金魚は小さくせず、少しだけ縦にすぼめる。口の奥のはしより先は見せない
Co Game::swallowFish(int d, real dur) {
  real x0 = fish.x, y0 = fish.y; fish.free = false;
  co_yield tween(dur, [this, x0, y0, d](real p) {
    real mx, my, far; visMouth(&mx, &my, &far); real q = p * p * (1.5 - 0.5 * p), hold = far - d * 24;   // 引っかかりながら、最後はするっと
    fish.x = x0 + (hold - x0) * q; fish.y = y0 + (my - y0) * jmin((real)1, p * 2) + sin(p * 40) * (1 - p) * 1.5;
    fish.clipD = d; fish.clipX = far;
    fish.opts.set(F_scale, 1).set(F_sx, 1 + 0.06 * jround(p * 3) / 3).set(F_sy, 1 - 0.24 * jround(jmin((real)1, p * 1.6) * 4) / 4);
    if (frand() < 0.35) fx.push_back(mkDrop(mx + d * rnd(4, 18), my + rnd(-9, 9), -d * 40, 0, T, 0.3));
  });
  fish.vis = false; fish.clipD = 0; fish.opts = Opts();
  co_return 0;
}
// お客さんとの事故（GDEATH）
Co Game::visitDeath(CauseId id) {
  visKill = true;   // お客さんとの事故：お客さんはこの演出が動かす（ほかの死因なら、急ぎ足で帰る）
  Vis& v = vis;
  switch (id) {
    case C_KICKED: {   // エビの後ろげりで、画面のガラスにべちゃっ → ずり落ちる
      v.pauseUntil = T + 8; int d = v.vx >= 0 ? 1 : -1;
      fish.dir = fish.face = d; fish.turnP = 0; fish.ex = EX("eyes=sparkle mouth=grin");
      real ax = clampd(v.x - d * 22, 24, 136), ay = clampd(v.y, 40, FLOOR - 20), bx = fish.x, by = fish.y;
      co_yield tween(0.4, [this, ax, ay, bx, by](real p) { fish.x = bx + (ax - bx) * ease(p); fish.y = by + (ay - by) * ease(p); });
      v.jump = true; sfx("bonk");
      fish.ex = EX("eyes=surprised mouth=o mark=!"); fish.surpT = T;
      real x0 = fish.x, y0 = fish.y;
      co_yield tween(0.5, [this, x0, y0](real p) { fish.opts = Opts(); fish.opts.set(F_scale, jround((1 + 1.5 * p) * 20) / 20); fish.x = x0 + (80 - x0) * p; fish.y = y0 + (100 - y0) * p; fish.rot = p * JS_PI * 2; });
      v.jump = false; fish.rot = 0; sfx("koton"); fx.push_back(mkFx(FX_FLASH, 0, 0, T, 0.1));
      // ガラスにべちゃっ：つぶれて × の目 → ずるずる → ぺりっとはがれて、ひっくり返りながら小さくなって落ちる（ユーザー 2026-12-22：「ガラスに突撃したあとが変」）
      fish.ex = EX("front=true mouth=o"); fish.opts = Opts(); fish.splat = true; shakeAmp = 2; sfx("bonk");
      co_yield tween(0.24, [this](real p) { real b = 1 - p; fish.opts.set(F_scale, 2.5).set(F_sx, jround((1.15 + 0.2 * b) * 20) / 20).set(F_sy, jround((0.9 - 0.15 * b) * 20) / 20); }); shakeAmp = 0; co_yield 0.8;
      for (int k = 0; k < 3; k++) { real ya = fish.y; sfx("pet"); co_yield tween(0.45, [this, ya](real p) { fish.y = ya + 12 * ease(p); }); co_yield 0.12; }
      sfx("pop"); { real ya = fish.y; co_yield tween(0.45, [this, ya](real p) { fish.opts.set(F_scale, jround((2.5 - 0.6 * p) * 20) / 20).set(F_sx, 1).set(F_sy, 1); fish.rot = JS_PI * ease(p); fish.y = ya - 8 * sin(p * JS_PI); }); }
      fish.splat = false; fish.rot = 0; fish.ex = Opts(); fish.eyes = "x"; fish.mouthS = nullptr;
      co_yield tween(0.4, [this](real p) { fish.opts = Opts(); fish.opts.parse("flip=true eyes=x"); real sc = jround((1.9 - 0.9 * p) * 20) / 20; if (sc > 1.01) fish.opts.set(F_scale, sc); });
      fish.opts = Opts(); fish.opts.parse("flip=true");
      v.going = true; v.hop = 0;   // 金魚が死んだら、エビは画面の外へ逃げる（ユーザーの希望 2026-12-23。updateVisitor が動かす）
      int r = co_yield deathSettle(id); co_return r; }
    case C_HAIRCUT: {   // カニのはさみで真っ二つ（頭側としっぽ側）。ユーザーの決定 2026-12-22：前の「散髪」はやめた
      // 金魚がカニのすぐ上まで来る → いつもの大きさの右のはさみで、おなかをチョキン → 線だけ → 離れる。はさみは大きくしない（ユーザーの希望 2026-12-22）
      int s = v.x <= 80 ? 1 : -1; v.pauseUntil = T + 20; fish.turnP = 0;   // s：カニから見て、使うはさみの側
      { real x0 = fish.x, y0 = fish.y, vx0 = v.x, vx1 = s > 0 ? clampd(v.x, 34, 66) : clampd(v.x, 94, 126), x1 = vx1 + s * 20, y1 = v.y - 45;   // おなかのまん中が、はさみの真上
        fish.dir = fish.face = x1 >= x0 ? 1 : -1; fish.ex = EX("eyes=sparkle mouth=grin");
        co_yield tween(0.9, [this, x0, y0, vx0, vx1, x1, y1](real p) { real e = ease(p); vis.x = vx0 + (vx1 - vx0) * e; fish.x = x0 + (x1 - x0) * e; fish.y = y0 + (y1 - y0) * e; }); }
      fish.dir = fish.face = -s; fish.ex = EX("eyes=side mouth=o mark=?");
      v.pinch = false; v.snipD = s; v.snipY = 0; v.snip = 0; co_yield 0.3;
      for (int k = 0; k < 2; k++) { v.snip = 1; co_yield 0.16; v.snip = 0; sfx("brush"); co_yield 0.16; }   // ちょき、ちょき
      v.snip = 1; co_yield 0.25; fish.ex = EX("eyes=surprised mouth=o mark=!"); fish.surpT = T; sfx("pu");
      co_yield tween(0.22, [this](real p) { vis.snipY = -5 * ease(p); }); co_yield 0.25;   // うでをのばして、おなかをはさむ
      v.snip = 0; v.snipY = -8; sfx("bonk"); sfx("brush"); shakeAmp = 2;   // チョキン
      fx.push_back(mkFx(FX_FLASH, 0, 0, T, 0.1)); for (int k = -1; k <= 1; k++) fx.push_back(mkFx(FX_STAR, fish.x + 10 * k, fish.y + 18, T, 0.6));
      fish.cut = 0; fish.cutA = 0; fish.ex = EX("eyes=wide mouth=o"); co_yield 0.12; shakeAmp = 0; co_yield 0.5;
      co_yield tween(0.25, [this](real p) { vis.snipY = -8 * (1 - ease(p)); }); co_yield 0.2;
      v.snip = -1;   // 切れたことに、まだ気づいていない（体には細い線だけ）
      fish.ex = EX("eyes=side mouth=o mark=?"); co_yield 0.5;
      fish.ex = Opts(); fish.opts = Opts(); fish.opts.parse("eyes=x mouth=tongue wag=0"); fish.eyes = "x"; sfx("death");
      for (int k = 0; k < 4; k++) fx.push_back(mkDrop(fish.x + rnd(-3, 3), fish.y + rnd(-8, 8), rnd(-30, 30), rnd(-30, 0), T, 0.5));
      co_yield tween(0.7, [this](real p) { fish.cut = 1 + 8 * ease(p); fish.cutA = 5 * ease(p); });            // 頭側としっぽ側が、すーっと離れる
      co_yield 0.4; v.pauseUntil = T + 1;
      int r = co_yield deathSettle(id); co_return r; }
    case C_SQUASHED: {   // カメの背中に乗ろうとして、ぺたん
      v.pauseUntil = T + 12; v.falling = true;
      // 2026-12-21: しっぽ側が画面の外に出ないように（前は x=40 でしっぽ側が切れていた）。高すぎる所でも始めない
      int d = sgn(v.vx) ? sgn(v.vx) : 1; real x = d > 0 ? clampd(v.x, 62, 118) : clampd(v.x, 42, 98), y = clampd(v.y, 70, 150);
      real tailX = x - d * 34, x0 = fish.x, y0 = fish.y;
      { real vx0 = v.x, vy0 = v.y; co_yield tween(0.5, [this, vx0, vy0, x, y](real p) { vis.x = vx0 + (x - vx0) * ease(p); vis.y = vy0 + (y - vy0) * ease(p); }); }
      fish.dir = fish.face = d; fish.turnP = 0;
      fish.ex = EX("eyes=side mouth=o");
      co_yield tween(0.95, [this, x0, y0, tailX, y](real p) { fish.x = x0 + (tailX - x0) * ease(p); fish.y = y0 + (y + 6 - y0) * ease(p); });
      for (int k = 0; k < 2; k++) {
        sfx("pet");
        co_yield tween(0.32, [this, k, d, tailX, x](real p) { fish.x = tailX + d * sin(p * JS_PI) * (k ? -4 : 5); vis.x = x - d * sin(p * JS_PI) * (k ? 3 : 0); });
      }
      v.x = x;
      fish.ex = EX("eyes=surprised mouth=o mark=!");
      sfx("pu");
      co_yield tween(0.48, [this, y, tailX, x](real p) { vis.y = y - 19 * sin(p * JS_PI); fish.x = tailX + (x - tailX) * ease(p); fish.y = y + 15; });
      // 2026-12-21: いきなり平たい絵に変えず、2 段階でつぶれてから。つぶれた魚は甲羅の真下（ユーザーの希望 2026-12-22）
      { real fx0 = fish.x, fy0 = fish.y, fx1 = x - d * 8;   // 顔が、こうらの下から少しだけのぞく
        co_yield tween(0.28, [this, y, fx0, fy0, fx1](real p) { vis.y = y + 11 * p * p; fish.x = fx0 + (fx1 - fx0) * p; fish.y = fy0 + (y + 18 - fy0) * p; }); }
      fish.dir = fish.face = -d; fish.ex = EX("eyes=tight mouth=wavy");
      sfx("pu");
      { static const real SY[2] = {0.7, 0.45};
        for (int k = 0; k < 2; k++) { fish.ex.set(F_sx, 1 + (1 - SY[k]) * 0.4).set(F_sy, SY[k]); fish.y = y + 18 + (1 - SY[k]) * 6; vis.y = y + 11 + (1 - SY[k]) * 4; co_yield 0.12; } }
      fish.ex = Opts(); fish.x = x - d * 8;
      fish.opts = Opts(); fish.opts.parse("variant=squashed eyes=tight mouth=wavy scale=1 swimF=0"); fish.y = y + 20; vis.y = y + 11;
      sfx("koton");
      co_yield 0.7;
      { real vy0 = v.y, fy = SAND_Y - 4, dy = fy - fish.y, vy1 = fy - 12;
        co_yield tween(1.2, [this, vy0, fy, dy, vy1](real p) { real e = p * p * (1.6 - 0.6 * p); fish.y = fy - dy * (1 - e); vis.y = vy0 + (vy1 - vy0) * e; }); }
      sfx("koton"); sandPuff(fish.x, SAND_Y, 10); fish.opts.set(F_eyes, "x");
      co_yield 1.0;
      v.look = true; sfx("blink"); co_yield 0.7;
      pushSym("...", x + d * 17, v.y - 34, 1.6);
      co_yield 1.2; v.blink = true; co_yield 0.15; v.blink = false; co_yield 0.9;
      v.look = false; { real wx = v.x, wy = v.y, len = d > 0 ? W + 44 - wx : wx + 44;   // カメは何もなかったように、砂の上をのそのそ歩いて、画面の外へ消える（ユーザーの希望 2026-12-22）
        int st = 0; co_yield tween(len / 26, [this, wx, wy, len, d, &st](real p) { real q = p * len; if ((int)(q / 18) > st) { st++; sfx("mogu"); }   // のし、のし
          vis.x = wx + d * q; vis.y = wy + 6 * jmin(1.0, jmax(0.0, (q - 26) / 14)) - fabs(sin(q * 0.35)) * 1.2; }); }
      hasVis = false;
      int r = co_yield deathSettle(id, true); co_return r; }
    case C_LOACH: {   // ドジョウのまね：ドジョウがもぐるのを見て、自分も砂へ。出られなくなる（ユーザーの決定 2026-12-22。前の丸のみはやめた）
      int d = v.x < 80 ? 1 : -1;   // 金魚はドジョウの、広い側のとなり
      real vx0 = v.x, vx1 = clampd(v.x, 40, 120), y0 = v.y, x0 = fish.x, fy0 = fish.y, x1 = vx1 + d * 46, y1 = SAND_Y - 34;
      v.pauseUntil = T + 99; v.digUntil = 0; v.dig = 0; fish.ex = EX("eyes=sparkle mouth=o");
      fish.dir = fish.face = x1 >= x0 ? 1 : -1; fish.turnP = 0;
      co_yield tween(1.3, [this, x0, fy0, x1, y1, vx0, vx1](real p) { real e = ease(p); vis.x = vx0 + (vx1 - vx0) * e; fish.x = x0 + (x1 - x0) * e; fish.y = fy0 + (y1 - fy0) * e; });
      fish.dir = fish.face = -d; co_yield 0.3;
      for (int k = 0; k < 2; k++) {   // ドジョウ：するっともぐって、するっと出る
        v.digUntil = T + 0.9; sandPuff(v.x, SAND_Y, 8); sfx("brush"); fish.ex = EX(k ? "eyes=sparkle mouth=grin" : "eyes=side mouth=o mark=?"); co_yield 0.9;
        v.digUntil = 0; v.happy = true; sandPuff(v.x, SAND_Y, 6); sfx("pop"); co_yield 0.6;
      }
      fish.ex = EX("eyes=sparkle mouth=grin blush=true mark=!"); pushSym("!", fish.x, fish.y - 26, 0.9, true); sfx("pet"); co_yield 0.8;
      fish.dir = fish.face = d; fish.ex = EX("eyes=closed mouth=smile"); fish.clipD = 3; fish.clipX = sandY(fish.x) + 1;   // 頭を下にして、えいっ
      { real yb = fish.y; co_yield tween(0.45, [this, yb, d](real p) { fish.y = yb - 12 * sin(p * JS_PI / 2); fish.rot = d * JS_PI / 2 * ease(p); });
        real yc = fish.y, ye = SAND_Y - 6; sfx("jump"); co_yield tween(0.22, [this, yc, ye](real p) { fish.y = yc + (ye - yc) * p * p; });
        sandPuff(fish.x, SAND_Y, 16); sfx("koton"); }
      for (int k = 0; k < 4; k++) {   // ぐいぐい、もぐっていく
        real ya = fish.y; sfx("brush"); sandPuff(fish.x, SAND_Y, 5);
        co_yield tween(0.24, [this, ya, d](real p) { fish.y = ya + 2.5 * ease(p); fish.rot = d * JS_PI / 2 + sin(p * JS_PI * 2) * 0.25; });
      }
      fish.rot = d * JS_PI / 2; pushSym("@note", fish.x, fish.y - 30, 0.9); co_yield 0.9;
      { real yd = fish.y;   // 出ようとする。出られない
        for (int k = 0; k < 3; k++) {
          sfx("pu"); if (k == 0) pushSym("?", fish.x, fish.y - 30, 0.9, true); if (k == 1) pushSym("!", fish.x, fish.y - 30, 0.9, true);
          co_yield tween(0.5 - k * 0.08, [this, yd, d, k](real p) { fish.y = yd - sin(p * JS_PI) * (4 - k); fish.rot = d * JS_PI / 2 + sin(p * JS_PI * 4) * (0.35 - k * 0.05); if (frand() < 0.3) bubbles.push_back({fish.x + rnd(-6, 6), SAND_Y - 4, 1, -20}); });
          sandPuff(fish.x, SAND_Y, 4); co_yield 0.25;
        }
      }
      sfx("death"); fish.ex = Opts(); fish.opts = Opts(); fish.opts.parse("eyes=x wag=0"); fish.eyes = "x"; bubbles.push_back({fish.x, SAND_Y - 6, 3, -10}); sfx("bubble");
      co_yield tween(0.6, [this, d](real p) { fish.rot = d * (JS_PI / 2 + 0.2 * ease(p)); }); co_yield 0.5;   // あばれ終わったら、くたっとして、もう動かない（ユーザーの希望 2026-12-22）
      v.happy = false; v.vx = d * 0.01; sfx("pu"); pushSym("?", v.x, v.y - 22, 1.5, true); co_yield 1.6;   // ドジョウから「？」
      v.pauseUntil = 0; v.vx = -d * 14; (void)y0;
      int r = co_yield deathSettle(id, true); co_return r; }
    case C_CATFISH: {   // 魚がナマズの口のそばへ寄っていって、ひとのみにされる
      v.pauseUntil = T + 99; v.eat = true;
      int d = v.x <= 80 ? 1 : -1;   // 広いほうを向く。前へ進むだけで、後ろには下がらない（ユーザーの希望 2026-12-22）
      fish.free = false; fish.ex = EX("eyes=sparkle mouth=o mark=?");
      if (sgn(v.vx) != d) { co_yield 0.3; }
      v.vx = d * 0.01;
      { real vx0 = v.x, vx1 = d > 0 ? jmax(v.x, 40.0) : jmin(v.x, 120.0), vy0 = v.y, vy1 = FLOOR - 16, x0 = fish.x, y0 = fish.y;
        real x1 = vx1 + d * 58, y1 = vy1 - 2, xm = clampd(vx1 + d * 74, 24, 136);   // ナマズの前の、少し上を通って下りてくる
        if (d > 0 ? x1 > 134 : x1 < 26) x1 = d > 0 ? 134 : 26;
        pushSym("?", x0, y0 - 18, 1.2, true); fish.dir = fish.face = xm >= x0 ? 1 : -1; fish.turnP = 0;
        real dur = clampd(hypot(xm - x0, y1 - y0) / 42, 1.6, 4.0);   // 遠いほど時間をかける（急に下りない）
        co_yield tween(dur, [this, vx0, vx1, vy0, vy1, x0, y0, x1, y1, xm, d](real p) {
          real q = jmin(1.0, p * 1.5), e = ease(p); vis.x = vx0 + (vx1 - vx0) * q; vis.y = vy0 + (vy1 - vy0) * q + sin(T * 1.2);
          real a = 1 - e; fish.x = a * a * x0 + 2 * a * e * xm + e * e * x1; fish.y = y0 + (y1 - y0) * e + sin(p * JS_PI * 4) * 2;
          if (p > 0.7) { fish.dir = fish.face = -d; }
        });
        fish.dir = fish.face = -d; fish.turnP = 0; co_yield 0.4; }
      real mx, my, far; visMouth(&mx, &my, &far);
      fish.ex = EX("eyes=surprised mouth=o mark=!"); fish.surpT = T; sfx("pu");
      co_yield tween(0.45, [this](real p) { vis.open = p; }); v.open = 1;
      sfx("suck"); co_yield 0.3;
      co_yield swallowFish(d, 1.0);
      sfx("gulp"); co_yield tween(0.35, [this](real p) { vis.open = 1 - p; });
      v.open = 0; v.belly = true; v.eat = false;
      { real y0 = v.y; co_yield tween(0.8, [this, y0](real p) { vis.y = y0 + sin(p * JS_PI * 2) * 3; }); }
      // げっぷをひとつして、そのまま泳ぎ去る（ユーザーの希望 2026-12-22）
      co_yield 0.3; audio.tone(130, 0.45, W_SAW, 0.16, 0, 0.55); v.belly = false; co_yield tween(0.18, [this](real p) { vis.open = 0.55 * p; });
      for (int k = 0; k < 6; k++) bubbles.push_back({mx + d * rnd(0, 10), my + rnd(-5, 3), (real)(2 + k % 4), rnd(-34, -14)});
      co_yield 0.55; co_yield tween(0.2, [this](real p) { vis.open = 0.55 * (1 - p); }); v.open = 0; v.belly = true; co_yield 0.5;
      sfx("puff"); { real x0 = v.x, y0 = v.y, dist = d > 0 ? 160 + 46 - x0 : x0 + 46;
        co_yield tween(2.4, [this, x0, y0, dist, d](real p) { real e = p * p * (1.6 - 0.6 * p); vis.x = x0 + d * dist * e; vis.y = y0 - 14 * ease(p) + sin(p * 14) * 2; }); }
      hasVis = false;
      int r = co_yield deathSettle(id); co_return r; }
    case C_FROG: {   // 少し離れた所から、カエルの長い舌でつかまえて丸のみ（ユーザーの v2 の絵の流れ）
      v.pauseUntil = T + 99; v.eat = true; v.vy = 0; v.open = 0; v.swim = false;
      int d = fish.x >= v.x ? 1 : -1; if ((d > 0 && v.x > 90) || (d < 0 && v.x < 70)) d = -d;
      v.vx = d * 0.01;   // 魚のほうを向く
      { real vx0 = v.x, vy0 = v.y, vx1 = d > 0 ? clampd(v.x, 30, 46) : clampd(v.x, 114, 130), vy1 = SAND_Y - 7, x0 = fish.x, y0 = fish.y, x1 = vx1 + d * 82, y1 = vy1 - 24;
        fish.dir = fish.face = x1 >= x0 ? 1 : -1; fish.turnP = 0; fish.ex = EX("eyes=normal mouth=smile"); v.jump = true;   // 金魚は気づかずに泳いでいる
        co_yield tween(0.9, [this, vx0, vy0, vx1, vy1, x0, y0, x1, y1](real p) { real e = ease(p); vis.x = vx0 + (vx1 - vx0) * e; vis.y = vy0 + (vy1 - vy0) * e - sin(p * JS_PI) * 16; fish.x = x0 + (x1 - x0) * e; fish.y = y0 + (y1 - y0) * e; }); }
      v.jump = false; sandPuff(v.x, SAND_Y, 6); fish.dir = fish.face = d;   // 後ろを向いている
      v.puff = 1; sfx("ribbit"); co_yield 0.6; v.puff = 0; co_yield 0.25;
      v.open = 1; sfx("pu"); co_yield 0.3;
      v.tgx = fish.x - d * 14; v.tgy = fish.y + 2; sfx("pop");
      co_yield tween(0.18, [this](real p) { vis.tg = p; }); v.tg = 1;
      fish.ex = EX("eyes=surprised mouth=o mark=!"); fish.surpT = T; fish.sq = 1;
      { real x0 = fish.x; co_yield tween(0.6, [this, x0, d](real p) { fish.x = x0 + d * sin(p * JS_PI) * 3 + sin(p * 50); vis.tgx = fish.x - d * 14; }); }   // ふんばるけれど…
      setTimeoutT([] { sfx("suck"); }, 0.1);
      { real x0 = fish.x, y0 = fish.y, mx, my, far; visMouth(&mx, &my, &far); real x1 = mx + d * 20;
        co_yield tween(0.35, [this, x0, y0, x1, my, d](real p) { real q = p * p; fish.x = x0 + (x1 - x0) * q; fish.y = y0 + (my - y0) * q; vis.tgx = fish.x - d * 14; vis.tgy = fish.y + 2; }); }
      v.tg = 0; fish.ex = EX("eyes=wide mouth=wavy sweat=true"); sfx("bonk");
      co_yield swallowFish(d, 1.1);
      v.open = 0.3; co_yield 0.16; v.open = 0; v.full = 1; sfx("gulp"); co_yield 0.25;
      v.full = 2; v.eat = false; v.pauseUntil = T + 99; sandPuff(v.x, SAND_Y, 8); co_yield 1.2;
      v.full = 3; co_yield 0.6; sfx("ribbit"); co_yield 0.6;
      v.full = 0; co_yield 0.3; v.vx = d * 10; v.kick = 0; v.going = true;   // 上へ泳いで帰っていく（死んだあとは updateVisitor が動かす）
      int r = co_yield deathSettle(id); co_return r; }
    default: { int r = co_yield suddenDeath(id); co_return r; }
  }
}

// ---------------- 描画 ----------------
void Game::drawGifts() {   // もらった飾り（魚より奥）
  Canvas& c = *ctx;
  for (int k = 0; k < VK_COUNT; k++) if (((g->gifts >> k) & 1) && !(giftDrop.on && giftDrop.kind == k)) drawGift(c, k, GIFT_X[k], giftY(k));
  if (giftDrop.on) drawGift(c, giftDrop.kind, giftDrop.x + sin(T * 5) * 1.5, giftDrop.y);
}
void Game::drawAllGifts() { for (int k = 0; k < VK_COUNT; k++) drawGift(*ctx, k, GIFT_X[k], giftY(k)); }   // エンドロール用：7 つとも
void Game::drawVisCue() {   // ふれあいの合図（お客さんの上）
  if (!visTouchable()) return;
  static const real UP[VK_COUNT] = {16, 28, 15, 18, 16, 24, 46};   // VisKind ごとの頭の高さ（カニは目の柄の上）
  real x = clampd(vis.x, 14, W - 14), y = clampd(vis.y - UP[vis.kind], 46, FLOOR);
  drawTouchCue(*ctx, x, y, visReady(), T);
}
void Game::drawVisitorBack() {   // 砂の上・水中のもの（魚より奥）
  if (!hasVis) return;
  Canvas& c = *ctx; Vis& v = vis; real x = jround(v.x), y = jround(v.y);
  int dir = v.vx >= 0 ? 1 : -1;
  switch (v.kind) {
    case VK_CRAB: if (v.snip < 0) drawCrab(c, x, y, T, v.pinch, v.angry); break;
    case VK_SHRIMP: drawShrimp(c, x, y, T, v.vx > 0 ? 1 : -1, v.jump); break;
    case VK_TURTLE: if (!v.falling) { if (v.look) drawTurtleLook(c, x, y, sgn(v.vx), v.blink); else drawTurtle(c, x, y, T, sgn(v.vx)); } break;
    case VK_LOACH: drawLoach(c, x, y, T, dir, v.dig, v.happy); break;
    case VK_CATFISH: drawCatfish(c, x, y, T, dir, v.open, v.belly); break;
    case VK_FROG:
      { real sp = hypot(v.tgx, v.tgy), tl = v.swim && sp > 4 ? clampd(-v.tgy / jmax((real)20, fabs(v.tgx)) * 0.3, -0.3, 0.3) : 0;   // 進むほうへ、少し頭を向ける
        drawFrog(c, x, y, T, dir, v.jump, v.puff, v.open, v.full, v.swim ? v.kick : -1, floor(tl / 0.15 + 0.5) * 0.15); }
      break;
    default: break;
  }
}
void Game::drawVisitorFront() {   // ガラスに張りつくもの（魚より手前）
  if (!hasVis) return;
  Canvas& c = *ctx; Vis& v = vis; real x = jround(v.x), y = jround(v.y);
  if (v.kind == VK_CRAB && v.snip >= 0) {   // 右うで＋はさみ（肩から）。金魚は、はさみの輪の奥に見える。体をあとから重ねて、肩をつなぐ
    static const char* const CL[2] = {"claw0", "claw1"}; int s = v.snipD;
    int ax = x + s * 15, top = y - 7 + jround(v.snipY);   // うで：肩からはさみのつけ根まで、のびた分もすき間なくつなぐ（ユーザー 2026-12-22：「腕が浮くからちゃんとつなげて」）
    c.setFill(0x3c1e14); c.fillRect(ax - 4, top, 8, y + 2 - top); c.setFill(0xfa4309); c.fillRect(ax - 3, top, 6, y + 2 - top); c.setFill(0xbf280d); c.fillRect(ax + (s > 0 ? 1 : -3), top, 2, y + 2 - top);
    drawProp(c, CL[v.snip > 0], x + s * 15, y - 7 + jround(v.snipY), nullptr, s < 0);
    drawProp(c, "crabn", x, y, nullptr, s < 0);
  }
  if (v.kind == VK_TURTLE && v.falling) { if (v.look) drawTurtleLook(c, x, y, sgn(v.vx), v.blink); else drawTurtle(c, x, y, T, sgn(v.vx)); }
  if (v.eat && v.open > 0.05) {   // 丸のみ：舌 → 口の手前側（奥半分）を金魚にかさねる
    real mx, my, far;
    if (v.tg > 0 && visMouth(&mx, &my, &far)) drawFrogTongue(c, mx, my + 4, v.tgx, v.tgy, v.tg);
    if (const char* k = visMouthKey()) drawMouthFront(c, k, x, y, v.vx >= 0 ? 1 : -1);
  }
  if (v.kind == VK_SNAIL) drawSnail(c, x, y, T, atan2(v.vy, v.vx), v.hideUntil > T);
}
void Game::drawEventBack() {   // 魚より奥のイベントの小物
  Canvas& c = *ctx;
  for (auto& q : ghostPellets) drawPellet(c, jround(q.x), jround(q.y), "normal", T);
  if (hasMpel) drawMysteryPellet(c, jround(mpelX), jround(mpelY), T);
}
void Game::drawXo() {   // v16 の小物（魚より手前）
  Canvas& c = *ctx;
  if (heat > 0) { c.setFill(RGBA(255, 128, 96, heat)); c.fillRect(0, WATER, W, FLOOR + 12 - WATER); }
  if (hasSun) drawSun(c, jround(sunX), jround(sunY), T);
  if (!std::isnan(thermo)) drawThermo(c, 146, 118, thermo);
  if (hasHook) drawHook(c, jround(hookX), jround(hookY), T, hookWorm, hookMir);
  if (hasPhoto) {
    Opts o; o.set(F_color, fish.color).set(F_stage, stageNow()).set(F_photoEyes, "sparkle").set(F_photoMouth, "grin");
    drawPolaroid(c, jround(photoX), jround(photoY), o);
  }
  if (hasCamera) drawCamera(c, jround(camX), jround(camY), T, camFlash, true);
}
void Game::drawEventLayer() {
  Canvas& c = *ctx;
  if (hasPaw) drawCatPaw(c, jround(pawX), jround(pawY), pawFish, fish.color);
  if (hasUfo) { if (ufoBeam > 0) drawBeam(c, jround(ufoX), jround(ufoY + 8), ufoBeam, T); if (ufoLift()) drawFishEnt(); drawUFO(c, jround(ufoX), jround(ufoY), T, ufoFish, fish.color); }
  if (hasChef) drawChefHand(c, jround(chefX), jround(chefY), T, true);
  if (hasGhost) { c.globalAlpha = clampd(ghostA, 0, 1); drawGhost(c, jround(ghostX), jround(ghostY + sin(T * 3) * 2), T, ghostAngry, fish.x > ghostX ? 1 : -1); c.globalAlpha = 1; }
  if (dark > 0) {
    c.setFill(RGBA(8, 14, 28, dark)); c.fillRect(0, WATER - 22, W, 240);
    if (fish.vis && dark > 0.3) {   // 暗闇で光る目
      real ex2 = jround(fish.x + fish.face * 10), ey = jround(fish.y - 4);
      c.setFill(0xfff6a0); c.fillRect(ex2 - 3, ey, 2, 2); c.fillRect(ex2 + 1, ey, 2, 2);
    }
    if (glow && hasFinger) {   // 指のまわりの光（ぼかしの代わりに、うすい円を重ねる）
      real r = 18 + sin(T * 6) * 2;
      for (int i = 4; i >= 1; i--) ellipseP(c, jround(finger.x), jround(finger.y + 2), r * 2 * i / 4, r * 2 * i / 4, RGBA(255, 240, 170, 0.14));
    }
  }
  if (ev && !evResult && evT0 > 0) {   // 押すボタンのアイコンを大きく＋残り時間。記号のままにする：パニックを起こさせやすいから（ユーザーの決定 2026-12-24）
    real left = jmax(0.0, 1 - (T - evT0) / evLimit);
    c.save(); c.translate(80, 58); c.scale(2, 2); drawAlert(c, 0, 0, T, EV_ICON[evNeed], BTN_COL[evNeed]); c.restore();
    uiBox(39, 100, 82, 5, P_(0xfff8e8));
    c.setFill(left < 0.35 ? 0xff5a5a : 0xffd23a); c.fillRect(40, 101, jround(80 * left), 3);
  }
}

}  // namespace kingyo
