// game_event.cpp — main.js の特殊イベント（EVENTS 12種）と、お客さん（巻貝・カニ・エビ・カメ・ドジョウ・ナマズ）、
// お客さんとの事故（GDEATH：kicked・haircut・squashed・loach・catfish）
#include "game.h"
#include "audio.h"
#include "sprites.h"
#include "jsmath.h"
#include <algorithm>

namespace kingyo {

const Opts& EX(const char* spec);
static const real W = 160, WATER = 22, FLOOR = 212, SAND_Y = 220;
static inline real clampd(real v, real a, real b) { return v < a ? a : v > b ? b : v; }
static inline real ease(real p) { return p * p * (3 - 2 * p); }
static inline int sgn(real v) { return v > 0 ? 1 : v < 0 ? -1 : 0; }
static void sfx(const char* n) { audio.play(n); }
static Fx mk(FxK k, real x, real y, real t, real d) { Fx f; f.k = k; f.x = x; f.y = y; f.t = t; f.d = d; return f; }
static Fx mkDrop(real x, real y, real vx, real vy, real t, real d) { Fx f = mk(FX_DROP, x, y, t, d); f.vx = vx; f.vy = vy; return f; }

enum EvKind { E_CAT, E_BLACKOUT, E_MYSTERY,   // 2026-12-21: 地震（E_QUAKE）はなくした
  E_UFO, E_CHEF, E_METEOR, E_GHOST, E_HOOK, E_HEAT, E_CAMERA, E_MAGIC, E_N };
static const char* const EV_ICON[4] = {"food", "clean", "touch", "net"};

// ---------------- イベントの始まりと終わり ----------------
void Game::updateEvent() {
  if (mode != M_PLAY || busy || ev || gest.live || T < evAt || g->s.gauge < 1) return;
  startEvent((int)(frand() * (int)E_N));
}
void Game::startEvent(int kind) {
  if (gest.live) endGesture();
  queued = -1; busy = true; fish.cruise = false; fish.wps.clear();
  ev = true; evKind = kind; evT0 = 0; evLimit = 3; evNeed = B_CLEAN; evResult = 0; evQOk = false;
  startTask(eventTask(kind));
}
Co Game::eventTask(int kind) {
  Co sub;
  switch (kind) {
    case E_CAT: sub = evCat(); break;           case E_BLACKOUT: sub = evBlackout(); break;
    case E_MYSTERY: sub = evMystery(); break;
    case E_UFO: sub = evUfo(); break;           case E_CHEF: sub = evChef(); break;
    case E_METEOR: sub = evMeteor(); break;     case E_GHOST: sub = evGhost(); break;
    case E_HOOK: sub = evHook(); break;         case E_HEAT: sub = evHeat(); break;
    case E_CAMERA: sub = evCamera(); break;     default: sub = evMagic(); break;
  }
  int r = co_yield std::move(sub);
  ev = false; evKind = -1; dark = 0; shakeAmp = 0; hasCat = false; hasMpel = false; glow = false;
  evAt = T + rnd(26, 38);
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
void Game::evWin(const char* s, int n) { pushText(s, 80, 70, 1.6, 0xffd23a, true); if (n) g->bonus(n); sfx("fanfare"); }
void Game::evOk() { if (!evQOk) { evQOk = true; g->questEvent(true); } }

// ---------------- 12 のイベント ----------------
Co Game::evCat() {   // ねこ：掃除のブラシで追いはらう
  evNeed = B_CLEAN; evLimit = 3.2;
  hasCat = true; catAngry = catFlee = false; catX = rnd(50, 110); catY = WATER - 2; catA = 0;
  sfx("meow"); audio.duck(4);
  fish.free = true; fish.speed = 85; fish.turn = 6; fish.tx = clampd(catX + (catX < 80 ? 50 : -50), 24, 136); fish.ty = FLOOR - 10;
  fish.ex = EX("eyes=teary brows=worried mouth=wavy sweat=true");
  co_yield tween(0.6, [this](real p) { catA = p; });
  int r = co_yield waitResp();
  if (r == 1) {
    evOk();
    hasBrush = true; brush = {175, 20, 0};
    co_yield tween(0.3, [this](real p) { brush.x = 175 + (catX + 14 - 175) * p; brush.y = 20 + (catY + 6 - 20) * p; });
    for (int k = 0; k < 3; k++) { sfx("brush"); co_yield tween(0.12, [this](real p) { brush.a = sin(p * JS_PI * 2) * 8; }); }
    catFlee = true; sfx("meow");
    co_yield tween(0.5, [this](real p) { catA = 1 - p; catY = WATER - 2 - p * 20; brush.x += 3; brush.y -= 2; });
    hasCat = false; hasBrush = false;
    fish.ex = EX("eyes=sparkle mouth=grin mark=heart"); evWin("げきたい！ +1", 1); co_yield 1.0;
    co_return 0;
  }
  catAngry = true; sfx("meow"); fish.free = false;
  fish.ex = EX("eyes=surprised mouth=o mark=!");
  hasPaw = true; pawFish = false; pawX = fish.x; pawY = -40;
  real fy = fish.y;
  if (hasProp("catpaw")) {   // ユーザーの絵の手：水槽の外から腕がびょーんとのびて（行きすぎてもどる）、金魚をつかんで引っこむ
    // 2026-12-22：猫が金魚の真上へ来てから手をのばす（腕が猫から出ているように見せる）
    { real cx0 = catX, tx = clampd(fish.x, 20, 140);
      co_yield tween(0.35, [this, cx0, tx](real p) { catX = cx0 + (tx - cx0) * ease(p); }); }
    co_yield 0.15;
    sfx("jump"); splashAt(fish.x, 40);
    co_yield tween(0.32, [this, fy](real p) {
      real q = p - 1, e = 1 + 2.70158 * q * q * q + 1.70158 * q * q;   // 行きすぎてもどる
      pawY = -40 + (fy - 12 + 40) * e; pawX = fish.x; catX = fish.x;
    });
    fish.vis = false; pawFish = true; fish.ex = Opts(); sfx("gulp");
    real px0 = pawX;
    co_yield tween(0.3, [this, px0](real p) { pawX = px0 + jround(sin(p * 30) * 2 * (1 - p)); });   // つかんで、じたばた
    pawX = px0; splashAt(pawX, 40);
    co_yield tween(0.55, [this, fy](real p) { pawY = (fy - 12) - p * p * (fy + 80); catA = 1 - p; });
  } else {
  co_yield tween(0.3, [this, fy](real p) { pawY = -40 + (fy - 14 + 40) * p * p; pawX = fish.x; });
  fish.vis = false; pawFish = true; fish.ex = Opts(); splashAt(pawX, 40);
  co_yield tween(0.8, [this, fy](real p) { pawY = (fy - 14) - ease(p) * (fy + 60); catA = 1 - p; });
  }
  hasPaw = false; hasCat = false;
  int d = co_yield deathSettle(C_CAT); co_return d;
}
Co Game::evBlackout() {   // 停電：ふれあいで落ちつかせる
  evNeed = B_TOUCH; evLimit = 4;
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
    evWin("ほっ… +1", 1); co_yield 0.8;
    co_return 0;
  }
  for (int k = 0; k < 2; k++) {   // パニックでガラスにごつんごつん
    int side = k % 2 ? -1 : 1; fish.free = true; fish.speed = 100; fish.tx = side < 0 ? 24 : 136; fish.ty = rnd(60, 180);
    co_yield Until([this] { return fabs(fish.x - fish.tx) < 4; });
    sfx("bonk"); fish.sq = 1.2; fx.push_back(mk(FX_STAR, fish.x + side * 22, fish.y - 4, T, 0.6));
  }
  g->addStress(40);
  pushText("ストレス +40", 80, 70, 1.4, 0xff5a5a, true);
  fish.ex = EX("eyes=teary brows=worried mouth=wavy");
  co_yield tween(0.6, [this](real p) { dark = 0.86 * (1 - p); });
  co_yield 0.6;
  co_return 0;
}
Co Game::evMystery() {   // なぞの粒：網で取る？ 食べさせる？（当たりならゲージ+3、はずれは毒）
  evNeed = B_NET; evLimit = 4;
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
    pushText("セーフ", 80, 70, 1.2, 0xffffff, true); co_yield 0.9;
    co_return 0;
  }
  co_yield swimTo(clampd(mpelX - fish.face * 20, 24, 136), mpelY, 70);
  fish.mouthS = "o"; sfx("eat"); hasMpel = false; fish.chewUntil = T + 0.6; co_yield 0.7; fish.mouthS = nullptr;
  if (frand() < 0.5) {
    Fx f; f.k = FX_RAINBOW; f.t = T; f.d = 1.0; fx.push_back(f);
    fish.ex = EX("eyes=sparkle mouth=grin mark=heart"); evWin("あたり！ +3", 3); co_yield 1.0;
    co_return 0;
  }
  int d = co_yield suddenDeath(C_POISON); co_return d;
}
Co Game::evUfo() {   // UFO：網で押さえる
  evNeed = B_NET; evLimit = 3.2;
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
    ufoBeam = 0; sfx("nope"); pushText("ちぇっ", ufoX, ufoY + 14, 1, 0xc8ff7a);
    co_yield tween(0.5, [this](real) { ufoX += 6; ufoY -= 1; });
    hasUfo = false;
    co_yield tween(0.8, [this](real p) { net.y = fish.y - 8 + p * 50; fish.y = net.y + 14; });
    fish.inNet = false; co_yield tween(0.4, [this](real) { net.y -= 6; }); hasNet = false;
    fish.ex = EX("eyes=sparkle mouth=grin mark=heart"); evWin("まもった！ +1", 1); co_yield 0.8;
    co_return 0;
  }
  real fy = fish.y;
  co_yield tween(1.2, [this](real p) { dieAt(C_ABDUCTED, p * 0.6); });
  // 2026-12-22: 光線の中をゆらゆら上り、UFO の底から中へ入っていくのが見えるように（UFO の胴より上は隠す）
  pushText("すい〜…", 80, 150, 1.4, 0xc8ff7a);
  co_yield tween(1.9, [this, fy](real p) {
    fish.y = fy - (fy - (ufoY + 4)) * ease(p); fish.x = ufoX + (fish.x - ufoX) * 0.9; fish.ox = jround(sin(T * 9) * 2 * (1 - p));
    fish.clipD = 2; fish.clipX = ufoY + 14; ufoBeam = jmax(10.0, fish.y - ufoY + 26);
    dieAt(C_ABDUCTED, 0.6 + p * 0.4);
  });
  fish.clipD = 0; fish.ox = 0;
  fish.dieK = -1; fish.vis = false; fish.rot = 0; fish.opts = Opts(); ufoBeam = 0; sfx("pop"); audio.tone(900, 0.5, W_SQUARE, 0.1, 0, 3);
  ufoFish = true;   // ユーザーの絵：金魚をのせた UFO が去っていく
  { Fx f = mk(FX_RING, ufoX, ufoY + 4, T, 0.4); fx.push_back(f); }
  { real uy = ufoY; co_yield tween(1.3, [this, uy](real p) { ufoY = uy + sin(p * JS_PI * 4) * 3 * (1 - p); }); }   // 窓の中に金魚がいるのを見せてから
  sfx("grow");
  { real ux = ufoX, uy = ufoY; co_yield tween(1.1, [this, ux, uy](real p) { ufoX = ux - 10 * sin(p * JS_PI) + 150 * p * p; ufoY = uy - 40 * p * p; }); }
  hasUfo = false; ufoFish = false;
  int d = co_yield deathSettle(C_ABDUCTED); co_return d;
}
Co Game::evChef() {   // 板前の手：掃除のブラシで払う
  evNeed = B_CLEAN; evLimit = 3.0;
  hasChef = true; chefX = clampd(fish.x + 20, 40, 130); chefY = -50; sfx("blink"); audio.duck(4);
  warmAsset("sushi", fish.color);   // 2026-12-21: 寿司の絵の色ちがいを先に作る（変身の始まりで止まって見えないように）
  fish.free = false; fish.ex = EX("eyes=teary mouth=wavy sweat=true");
  pushText("へい、らっしゃい", 80, 40, 1.6, 0xffffff);
  co_yield tween(0.8, [this](real p) { chefY = -50 + (fish.y - 26 + 50) * ease(p); chefX = fish.x + 20; });
  evT0 = T;
  co_yield Until([this] { chefX = fish.x + 20 + sin(T * 4) * 3; return evResult != 0 || T - evT0 > evLimit; });
  if (!evResult) evResult = 3;
  if (evResult == 1) {
    evOk();
    hasBrush = true; brush = {175, 30, 0};
    co_yield tween(0.25, [this](real p) { brush.x = 175 + (chefX + 6 - 175) * p; brush.y = 30 + (chefY - 30) * p; });
    sfx("bonk"); fx.push_back(mk(FX_STAR, chefX, chefY, T, 0.6)); pushText("いてっ", chefX, chefY - 10, 1, 0xffffff);
    co_yield tween(0.5, [this](real) { chefY -= 4; brush.x += 3; brush.y -= 2; });
    hasChef = false; hasBrush = false;
    fish.ex = EX("eyes=sparkle mouth=grin mark=heart"); evWin("ふう…！ +1", 1); co_yield 0.8;
    co_return 0;
  }
  fish.ex = Opts(); sfx("meow");
  real fy = fish.y;
  co_yield tween(0.25, [this, fy](real p) { chefY = fy - 26 + 10 * p; });
  hasChef = false; fish.dir = fish.face = 1; fish.turnP = 0; fish.opts = Opts(); fish.rot = 0;
  for (int k = 0; k < 3; k++) setTimeoutT([this] { audio.tone(200, 0.08, W_SQUARE, 0.2); fx.push_back(mk(FX_STAR, fish.x, fish.y + 10, T, 0.3)); }, 0.8 + k * 0.45);
  if (artIndex("sushi") >= 0) {   // ユーザーの絵：板前の手がなでて、にぎって、シャリにのせる
    // 2026-12-22：寿司は大きく見せる（にぎられながら 1.4 倍まで）。最後のコマの目ははっきりした ××（user_die2h.py）
    int s = artIndex("sushi"), n = artCount(s);
    fish.ex = Opts(); fish.rollF = INT_MIN; fish.ox = fish.oy = 0; fish.rot = 0; fish.turnP = 0; fish.dieK = -1;
    for (int m = 0; m < n; m++) {
      char b[24]; snprintf(b, sizeof b, "scale=%.2f", 1 + 0.4 * jmin(1.0, m / 10.0));
      fish.opts = Opts(); fish.opts.parse(b);
      fish.artK = s; fish.artF = m;
      co_yield (m < 2 ? 0.18 : 0.11) * 1.1;
    }
    fish.artK = -1;
    fish.opts = Opts(); fish.opts.parse("variant=sushi scale=1.4");
  } else co_yield playSeq("sushi", 3.0, 1, NAN, true);   // 2026-12-21: コマを重ねてなめらかに（ラグく見えないように）
  fish.eyes = "x";
  pushText("へい、おまち！", 80, 60, 1.8, 0xffd23a, true); sfx("fanfare");
  co_yield 1.2;
  real fy2 = fish.y;
  co_yield tween(0.8, [this, fy2](real p) { fish.y = fy2 - (fy2 + 60) * ease(p); });
  fish.vis = false;
  int d = co_yield deathSettle(C_SUSHI); co_return d;
}
Co Game::evMeteor() {   // 隕石：指ではじく
  evNeed = B_TOUCH; evLimit = 2.8;
  { // 魚が上のほうにいると隕石がすぐぶつかって見えないので、少し下へ（隕石が画面を横切る時間を長く）
    real fx0 = fish.x, fy0 = fish.y, fx1 = clampd(fish.x, 40, 100), fy1 = jmax(fish.y, 120.0);
    fish.free = false;
    if (fy1 != fy0 || fx1 != fx0) co_yield tween(0.4, [this, fx0, fy0, fx1, fy1](real p) { fish.x = fx0 + (fx1 - fx0) * ease(p); fish.y = fy0 + (fy1 - fy0) * ease(p); });
  }
  real tx = fish.x, ty = fish.y;
  hasMeteor = true; meteorX = tx + 70; meteorY = -10; sfx("grow"); audio.duck(4);
  pushText("ひゅ〜", clampd(tx + 40, 20, 140), 40, 1.2, 0xffd23a);   // 2026-12-21: 隕石が来るのを分かりやすく（大きく・火の尾・最後にぶつかる所を見せる）
  fish.ex = EX("eyes=surprised mouth=o sweat=true"); fish.look = "up"; fish.free = false;
  evT0 = T;
  co_yield Until([this, tx, ty] {
    real p = jmin(1.0, (T - evT0) / evLimit); meteorX = tx + 70 * (1 - p); meteorY = -10 + (ty - 14 + 10) * p;
    if (frand() < 0.6) fx.push_back(mk(FX_STEAM, meteorX + 9, meteorY - 9, T, 0.5));
    if (frand() < 0.5) { Fx f = mk(FX_FIRE, meteorX + 8 + rnd(0, 8), meteorY - 8 - rnd(0, 8), T, 0.25); f.dir = -1; fx.push_back(f); }
    return evResult != 0 || p >= 1;
  });
  fish.look = nullptr;
  if (!evResult) evResult = 3;
  if (evResult == 1) {
    evOk();
    co_yield fingerTo(meteorX - 6, meteorY - 10, 0.2);
    sfx("bonk"); fx.push_back(mk(FX_STAR, meteorX, meteorY, T, 0.6));
    real mx = meteorX, my = meteorY;
    co_yield tween(0.6, [this, mx, my](real p) { meteorX = mx + 140 * p; meteorY = my - 120 * p; });
    hasMeteor = false; co_yield fingerOut(0.3);
    fish.ex = EX("eyes=sparkle mouth=grin mark=heart"); evWin("ホームラン！ +1", 1); co_yield 0.8;
    co_return 0;
  }
  { real mx0 = meteorX, my0 = meteorY;   // 最後のひと息で魚にぶつかる
    co_yield tween(0.18, [this, mx0, my0](real p) { meteorX = mx0 + (fish.x + 4 - mx0) * p; meteorY = my0 + (fish.y - 4 - my0) * p; }); }
  fx.push_back(mk(FX_FLASH, 0, 0, T, 0.2)); sfx("zap"); sfx("koton"); shakeAmp = 4;
  pushText("ドーン！", 80, 60, 1.2, 0xff8a3a, true);
  for (int i = 0; i < 10; i++) fx.push_back(mk(FX_STAR, fish.x + cos(i * 0.63) * 18, fish.y + sin(i * 0.63) * 12, T, 0.5));
  co_yield 0.3; hasMeteor = false;
  co_yield dieTo(C_METEOR);
  fish.opts = Opts(); fish.opts.parse("variant=meteor meteor=true"); fish.eyes = "x"; fish.ex = Opts();
  for (int i = 0; i < 14; i++) fx.push_back(mk(FX_STEAM, fish.x + rnd(-16, 16), fish.y + rnd(-8, 8), T + i * 0.04, 0.8));
  co_yield 0.5; shakeAmp = 0;
  hasCrater = true; craterX = jround(fish.x); craterY = SAND_Y;
  int d = co_yield deathSettle(C_METEOR); co_return d;
}
Co Game::evGhost() {   // おばけ：餌で気をそらす
  evNeed = B_FEED; evLimit = 3.4;
  int from = fish.x < 80 ? 1 : -1;
  hasGhost = true; ghostAngry = false; ghostX = from > 0 ? W + 20 : -20; ghostY = clampd(fish.y - 10, 50, 160); ghostA = 0; sfx("yawn"); audio.duck(4);
  fish.free = false; fish.ex = EX("eyes=teary brows=worried mouth=wavy sweat=true");
  pushText("うらめしや〜", 80, 40, 1.8, 0xe8f0ff);
  real gx0 = ghostX; evT0 = T;
  co_yield Until([this, gx0, from] { real p = jmin(1.0, (T - evT0) / evLimit); ghostA = jmin(0.9, p * 3); ghostX = gx0 + (fish.x + from * 26 - gx0) * p; return evResult != 0 || p >= 1; });
  if (!evResult) evResult = 3;
  if (evResult == 1) {
    evOk();
    sfx("drop");
    for (int i = 0; i < 3; i++) ghostPellets.push_back({ghostX + rnd(-10, 10), WATER - i * 6});
    co_yield tween(1.0, [this](real) { for (auto& q : ghostPellets) q.y += 1.4; ghostX += (ghostPellets[0].x - ghostX) * 0.06; ghostY += (ghostPellets[0].y - ghostY) * 0.06; });
    ghostPellets.clear(); sfx("eat"); pushText("うまい…", ghostX, ghostY - 16, 1.2, 0xe8f0ff);
    co_yield tween(0.8, [this](real p) { ghostA = 0.9 * (1 - p); ghostY -= 0.6; });
    hasGhost = false;
    fish.ex = EX("eyes=sparkle mouth=grin mark=heart"); evWin("成仏した！ +1", 1); co_yield 0.8;
    co_return 0;
  }
  ghostAngry = true; sfx("meow");
  real gx = ghostX, gy = ghostY;
  real fyg = fish.y, fyt = jmax(fyg, 84.0);
  co_yield tween(0.4, [this, gx, gy, fyg, fyt](real p) { fish.y = fyg + (fyt - fyg) * ease(p); ghostX = gx + (fish.x - gx) * p; ghostY = gy + (fish.y - gy) * p; });
  hasGhost = false; fx.push_back(mk(FX_FLASH, 0, 0, T, 0.15)); sfx("zap");
  fish.dir = fish.face = -1; fish.turnP = 0; fish.ex = Opts(); fish.opts = Opts();
  if (artIndex("possessed") >= 0) {   // ユーザーの絵：魂が体に入って、おばけの金魚になり、ひとだまと消えていく
    // 2026-12-22: 変わっていく途中だけ絵から（魂が背中から入る → 上から順に白くすける）。ぶるっと震えながら、行ったり来たりして染まる
    int s = artIndex("possessed"); static const int8_t F[] = {0, 1, 2, 3, 2, 3, 4, 3, 4, 5, 4, 5};
    pushText("ぞくっ…", fish.x, fish.y - 30, 1.2, 0xe8f0ff);
    for (int i = 0; i < 12; i++) {
      fish.artK = s; fish.artF = F[i]; if (i > 2) sfx(i % 2 ? "blink" : "pu");
      if (i > 3) fx.push_back(mk(FX_STEAM, fish.x + rnd(-14, 14), fish.y - 8, T, 0.7));
      co_yield tween(i < 3 ? 0.24 : 0.17, [this, i](real) { fish.ox = i > 2 ? jround(sin(T * 45)) : 0; });
    }
    fish.artK = -1; fish.ox = 0;
    // そこから元の版：おばけの金魚になって、しっぽがひとだまに
    fish.asset = "possessed_ghost"; fish.assetFrame = 3; sfx("grow");
    real as0 = artStageScale(stageNow()) / artStageScale(3); fish.assetScale = as0;
    co_yield tween(1.6, [this, as0](real p) { fish.assetScale = as0 + (1 - as0) * jmin(1.0, p * 3);   // 子どもの大きさから、ふわっとふくらむ
      fish.assetFrame = 3 + 2 * jclamp(p * 1.2, 0, 1); fish.oy = jround(sin(p * 9) * 2); });
    fish.assetFrame = NAN; fish.oy = 0; fx.push_back(mk(FX_FLASH, 0, 0, T, 0.1));
    pushText("ひゅ〜どろどろ", 80, 40, 1.6, 0xe8f0ff);
    co_yield 0.7;
    real gy1 = fish.y, gx1 = fish.x;
    co_yield tween(3.0, [this, gy1, gx1](real p) {
      fish.y = gy1 - (gy1 + 40) * p * p; fish.x = gx1 + sin(p * 9) * 12;
      if (frand() < 0.15) fx.push_back(mk(FX_STEAM, fish.x + 12, fish.y + 8, T, 0.7));
    });
    fish.vis = false; fish.asset = nullptr;
    int d = co_yield deathSettle(C_POSSESSED); co_return d;
  }
  co_yield playSeq("possessed_ghost", 2.8, 1, NAN);
  fish.opts = Opts(); fish.opts.parse("variant=possessed ghost=true"); fish.eyes = "closed"; fish.ex = Opts();
  co_yield 0.8;
  real fy = fish.y, fx1 = fish.x;
  co_yield tween(2.6, [this, fy, fx1](real p) { fish.y = fy - (fy + 40) * ease(p); fish.x = fx1 + sin(p * 8) * 10; });
  fish.vis = false;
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
  evNeed = B_FEED; evLimit = 3.6;
  real hx = clampd(fish.x < 80 ? fish.x + 44 : fish.x - 44, 44, 116), hy = clampd(fish.y + 12, 104, 170);
  hookMir = hx > fish.x;   // 右向きにかみつくときは、針を左右反転
  hasHook = true; hookX = hx; hookY = -24; hookWorm = true; sfx("chapon"); audio.duck(4);
  pushText("ちゃぽん…", hx, 34, 1.2, 0xffffff);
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
    co_yield tween(0.6, [this, hy0](real p) { hookY = hy0 - (hy0 + 30) * p * p; });
    pushText("ちぇっ", hx, 14, 1.2, 0xffffff);
    hasHook = false; fish.ex = EX("eyes=happy mouth=grin mark=note"); evWin("かわした！ +1", 1); co_yield 0.9;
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
  pushText("チクッ", fish.x, fish.y - 26, 0.9, 0xff5a5a, true); co_yield 0.25;
  setDie("fished", 5); hookOn(5); co_yield 0.25;
  auto out = std::make_shared<bool>(false);
  for (int j = 0; j < 5; j++) {
    real fy = fish.y, step = j < 2 ? 12 : 22;
    if (j == 1) pushText("大物だ〜！", 80, 14, 1.4, 0xffffff);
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
  pushText("つれた〜！", 80, 12, 1.6, 0xffd23a, true); sfx("fanfare");
  int d = co_yield deathSettle(C_FISHED); co_return d;
}
Co Game::evHeat() {   // 猛暑：そうじ（水かえ・氷）で冷やす
  evNeed = B_CLEAN; evLimit = 3.6;
  hasSun = true; sunX = 110; sunY = -16; heat = 0; thermo = 0.3; sfx("grow"); audio.duck(4);
  co_yield tween(0.6, [this](real p) { sunY = -16 + 28 * ease(p); });
  pushText("あ、あつい…", fish.x, fish.y - 28, 1.4, 0xffffff);
  fish.free = true; fish.speed = 16; fish.ex = EX("eyes=teary mouth=tongue sweat=true");
  evT0 = T;
  co_yield Until([this] {
    real p = jmin(1.0, (T - evT0) / evLimit);
    heat = 0.2 * p; thermo = 0.3 + 0.65 * p;
    if (frand() < 0.2) fx.push_back(mk(FX_STEAM, rnd(30, 130), WATER + 4, T, 0.8));
    if (frand() < 0.12) bubbles.push_back({rnd(30, 130), FLOOR - 2, 1, -22});
    if (hypot(fish.tx - fish.x, fish.ty - fish.y) < 6) { fish.tx = rnd(30, 130); fish.ty = rnd(60, 190); }
    return evResult != 0 || p >= 1;
  });
  if (!evResult) evResult = 3;
  if (evResult == 1) {
    evOk();
    ices.clear(); for (int i = 0; i < 3; i++) ices.push_back({(real)(44 + i * 36 + rnd(-6, 6)), (real)(-10 - i * 8), 5, false});
    real h0 = heat, th0 = thermo, sy0 = sunY;
    co_yield tween(1.4, [this, h0, th0, sy0](real p) {
      for (auto& c : ices) { if (c.y < WATER + 8) c.y += 3; else c.y = WATER + 8 + sin(T * 4 + c.x) * 1.5; if (!c.wet && c.y > WATER) { c.wet = true; splash(c.x, WATER); sfx("chapon"); } }
      heat = h0 * (1 - p); thermo = th0 + (0.3 - th0) * p; sunY = sy0 - 30 * p * p;
    });
    hasSun = false; heat = 0;
    fish.ex = EX("eyes=closed mouth=smile blush=true mark=heart");
    pushText("ひんやり〜", fish.x, fish.y - 28, 1.2, 0xbff4ff);
    evWin("すずしい！ +1", 1);
    co_yield tween(1.0, [this](real p) { for (auto& c : ices) c.s = jmax(1.0, 5 - p * 4); });
    ices.clear(); thermo = NAN;
    co_return 0;
  }
  fish.free = false;
  for (int i = 0; i < 8; i++) fx.push_back(mk(FX_STEAM, fish.x + rnd(-14, 14), fish.y - 10, T + i * 0.15, 0.9));
  co_yield dieTo(C_BOILED);
  fish.opts = Opts(); fish.opts.parse("variant=boiled boiled=true eyes=x mouth=smile blush=true");   // 2026-12-21: のぼせたら目は ×
  pushText("いい湯だな〜", fish.x, fish.y - 30, 1.8, 0xffffff, true); sfx("yawn");
  co_yield 0.8;
  hasSun = false; heat = 0; thermo = NAN;
  int d = co_yield deathSettle(C_BOILED); co_return d;
}
static void shutter() { audio.tone(2400, 0.03, W_SQUARE, 0.15); audio.noiseBurst(0.08, 4000, 0.2); audio.tone(1600, 0.04, W_SQUARE, 0.1, 0.08); }
Co Game::evCamera() {   // カメラ：ふれあいでポーズ（間に合わないと、写真に魂をとられる）
  evNeed = B_TOUCH; evLimit = 3.4;
  hasCamera = true; camX = 80; camY = 270; camFlash = false; sfx("blink"); audio.duck(4);
  co_yield tween(0.6, [this](real p) { camY = 270 - 78 * ease(p); });
  pushText("はい、チーズ…", 80, 150, 1.4, 0xffffff);
  fish.free = true; fish.speed = 20; fish.ex = EX("eyes=side mouth=o mark=?");
  evT0 = T;
  auto said = std::make_shared<int>(0);
  co_yield Until([this, said] {
    int n = (int)floor((T - evT0) / (evLimit / 3));
    if (n > *said && n < 3) { *said = n; pushText(std::to_string(3 - n), 80, 160, 0.6, 0xffd23a, true); sfx("blink"); }
    if (hypot(fish.tx - fish.x, fish.ty - fish.y) < 6) { fish.tx = rnd(30, 130); fish.ty = rnd(70, 160); }
    return evResult != 0 || T - evT0 > evLimit;
  });
  if (!evResult) evResult = 3;
  if (evResult == 1) {
    evOk();
    co_yield swimTo(80, 120, 70); fish.free = false;
    fish.ex = EX("front=true eyes=sparkle mouth=grin blush=true");
    co_yield fingerTo(104, 104, 0.4);
    pushText("ピース！", 104, 78, 1.0, 0xffffff); co_yield 0.3;
    camFlash = true; fx.push_back(mk(FX_FLASH, 0, 0, T, 0.12)); shutter();
    co_yield 0.15; camFlash = false;
    co_yield fingerOut(0.3);
    hasPhoto = true; photoX = 80; photoY = 190;
    co_yield tween(0.6, [this](real p) { photoY = 190 - 40 * ease(p); });
    evWin("いい写真！ +1", 1); fish.ex = EX("eyes=happy mouth=grin mark=heart");
    co_yield 1.0;
    real cy = camY, py = photoY;
    co_yield tween(0.5, [this, cy, py](real p) { camY = cy + 90 * p; photoY = py + 110 * p; });
    hasCamera = false; hasPhoto = false;
    co_return 0;
  }
  fish.free = false; fish.vx = fish.vy = 0;
  fish.ex = EX("eyes=closed mouth=yawn"); sfx("yawn"); co_yield 0.5;
  setTimeoutT([this] { camFlash = true; fx.push_back(mk(FX_FLASH, 0, 0, T, 0.15)); shutter(); }, 0.6);
  setTimeoutT([this] { camFlash = false; }, 0.8);
  pushText("パシャッ", 80, 150, 1.0, 0xffffff, true, T + 0.6);
  co_yield dieTo(C_PHOTO);
  fish.opts = Opts(); fish.opts.parse("variant=photo photo=true");
  pushText("魂をとられた…", 80, fish.y - 32, 1.8, 0xffffff);
  real cy = camY;
  co_yield tween(0.6, [this, cy](real p) { camY = cy + 90 * p; });
  hasCamera = false;
  int d = co_yield deathSettle(C_PHOTO); co_return d;
}
Co Game::evMagic() {   // 手品師：網で帽子を取りあげる（間に合わないと、ハトに）
  evNeed = B_NET; evLimit = 3.4;
  real hx = clampd(fish.x, 50, 110), fy0 = fish.y, fx0 = fish.x, fyT = clampd(fish.y, 120, 170), top = fyT - 18;
  fish.free = false; fish.vx = fish.vy = 0;
  hasHat = true; hatX = hx; hatY = -12; hasGlove = true; gloveX = hx; gloveY = -42;
  int ws = hx < 80 ? 1 : -1; hasWand = true; wandX = hx + ws * 40; wandY = -30; wandA = ws > 0 ? 2.5 : 0.65; wandSpark = false;
  pushText("さあ、お立ちあい！", 80, 36, 1.4, 0xffffff); sfx("blink"); audio.duck(4);
  co_yield tween(0.8, [this, top, hx, fx0, fy0, fyT](real p) { hatY = -12 + (top + 12) * ease(p); gloveY = hatY - 30; wandY = -30 + (top - 18 + 30) * ease(p); fish.x = fx0 + (hx - fx0) * ease(p); fish.y = fy0 + (fyT - fy0) * ease(p); fish.swimPh += 0.2; });
  fish.look = "up"; fish.ex = EX("eyes=wide mouth=o mark=?");
  evT0 = T;
  auto said = std::make_shared<int>(0);
  co_yield Until([this, said, hx] {
    int n = (int)floor((T - evT0) / (evLimit / 2.4));
    if (n > *said && n <= 2) { *said = n; pushText(n == 1 ? "ワン" : "ツー", wandX, wandY - 14, 0.8, 0xffd23a, true); sfx("blink"); wandSpark = true; setTimeoutT([this] { wandSpark = false; }, 0.3); }
    hatX = hx + sin(T * 3) * 2; gloveX = hatX;
    return evResult != 0 || T - evT0 > evLimit;
  });
  if (!evResult) evResult = 3;
  fish.look = nullptr;
  if (evResult == 1) {
    evOk();
    hasNet = true; net = NetObj(); net.x = hatX + 40; net.y = -30; net.tilt = -0.3; net.sag = 0.3; sfx("net");
    real n0x = net.x, tgtY = hatY + 4;
    co_yield tween(0.3, [this, n0x, tgtY](real p) { net.x = n0x + (hatX + 2 - n0x) * p; net.y = -30 + (tgtY + 30) * p; net.tilt = -0.3 * (1 - p); });
    net.sag = 1; net.wet = true; sfx("splash");
    pushText("あっ！", gloveX, jmax(14.0, gloveY - 6), 0.8, 0xffffff);
    co_yield tween(0.7, [this, tgtY](real p) { net.y = tgtY - (tgtY + 60) * p * p; hatY = net.y + 2; hatX = net.x; if (net.y < WATER) net.drip = true; gloveY -= 1.5; wandY -= 1.5; });
    hasNet = false; hasHat = false;
    pushText("タネあかし！", 80, 60, 1.2, 0xffffff);
    co_yield tween(0.5, [this](real) { gloveY -= 3; wandY -= 3; });
    hasGlove = false; hasWand = false;
    fish.ex = EX("eyes=sparkle mouth=grin mark=heart"); evWin("見やぶった！ +1", 1); co_yield 0.8;
    co_return 0;
  }
  pushText("スリー！", wandX, wandY - 14, 0.9, 0xffd23a, true); wandSpark = true;
  hasHat = false; fish.dir = fish.face = -1; fish.turnP = 0; fish.opts = Opts(); fish.ex = Opts();
  // 2026-12-21: 変身をなめらかに。コマを重ねながら 4.6 秒かけて（前は 3.2 秒でコマがぱっと切りかわった）。けむりがふわっと出る
  setTimeoutT([this, hx] { sfx("puff"); pushText("ポン！", hx, fish.y - 40, 0.8, 0xffffff, true); }, 2.3);
  for (int i = 0; i < 6; i++) setTimeoutT([this, i] { fx.push_back(mk(FX_STEAM, fish.x + cos(i * 1.05) * 14, fish.y + sin(i * 1.05) * 8, T, 0.9)); }, 0.6 + i * 0.6);
  co_yield playSeq("pigeon", 4.6, 1, NAN, true);
  wandSpark = false;
  sfx("tweet"); audio.tone(420, 0.25, W_SINE, 0.2, 0.05, 0.7); audio.tone(420, 0.3, W_SINE, 0.2, 0.35, 0.6);
  pushText("クルッポー", hx, fish.y - 30, 1.4, 0xffffff, true);
  real fyp = fish.y;
  co_yield tween(1.6, [this, fyp, hx](real p) { fish.y = fyp - (fyp + 60) * p * (0.3 + 0.7 * p); fish.x = hx - 40 * p + sin(p * 10) * 3; gloveY -= 1; wandY -= 1; });
  fish.vis = false; hasGlove = hasWand = false;
  pushText("ご喝采！", 80, 40, 1.4, 0xffd23a);
  int d = co_yield deathSettle(C_PIGEON); co_return d;
}

// ---------------- お客さん ----------------
static const int NVK = 7;   // お客さんの種類（Game::VK_COUNT と同じ。updateVisitor で確かめる）
static const real GIFT_X[NVK] = {58, 68, 78, 88, 98, 107, 117};   // 飾りの置き場（砂の真ん中。岩と水草の間）
void Game::updateVisitor(real dt, bool idle) {
  static_assert(NVK == VK_COUNT, "NVK");
  if (giftDrop.on) {   // もらった飾りが、ゆらゆら置き場まで落ちる
    GiftDrop& d = giftDrop; real tx = GIFT_X[d.kind], ty = sandY(tx) + 1;
    d.vy = jmin(d.vy + 80 * dt, (real)50); d.y += d.vy * dt; d.x += (tx - d.x) * jmin((real)1, dt * 2.5);
    if (d.y >= ty) { d.on = false; sandPuff(tx, SAND_Y, 5); sfx("koton"); }
  }
  if (mode != M_PLAY) { if (hasVis && mode != M_DEAD) hasVis = false; return; }
  if (!hasVis) {
    if (idle && !gest.live && T > visitAt) {
      int kind = (int)(frand() * (int)VK_COUNT);
      if (forceVisitor >= 0) kind = forceVisitor;
      int from = frand() < 0.5 ? -1 : 1;
      vis = Vis(); vis.kind = kind; vis.id = ++visSeq; vis.t0 = T;
      switch (kind) {
        case VK_SNAIL: vis.x = rnd(30, 130); vis.y = WATER + 4; vis.vx = rnd(-3, 3); vis.vy = 7; break;
        case VK_CRAB: vis.x = from < 0 ? -12 : W + 12; vis.y = SAND_Y - 5; vis.vx = -from * 16; break;
        case VK_TURTLE: vis.x = from < 0 ? -30 : W + 30; vis.y = 66; vis.vx = -from * 12; break;
        case VK_LOACH: vis.x = from < 0 ? -18 : W + 18; vis.y = SAND_Y - 7; vis.vx = -from * 22; break;
        case VK_CATFISH: vis.x = from < 0 ? -40 : W + 40; vis.y = FLOOR - 16; vis.vx = -from * 11; break;
        case VK_FROG:   // 水面から飛びこんでくる
          vis.x = rnd(40, 120); vis.y = WATER - 8; vis.vy = 34; vis.vx = -from * 16; vis.jump = true;
          sfx("splash");
          for (int k = 0; k < 6; k++) fx.push_back(mkDrop(vis.x + rnd(-6, 6), WATER, rnd(-30, 30), rnd(-60, -20), T, 0.5));
          break;
        default: vis.x = from < 0 ? -12 : W + 12; vis.y = rnd(70, 170); vis.vx = -from * 26; break;
      }
      hasVis = true;
      sfx(kind == VK_CRAB ? "hic" : "bubble");
      if (!busy) {
        gestAt = jmax(gestAt, T + 8); fish.cruise = false; fish.wps.clear();
        gest.it = gVisitorLook(vis.id); gest.wait = 0; gest.cond = nullptr; gest.live = true; gest.gen++;
      }
    }
    return;
  }
  Vis& v = vis;
  auto leave = [&] { hasVis = false; visitAt = T + rnd(18, 30); };
  if (v.cueT0 == 0 && v.x > 36 && v.x < W - 36) v.cueT0 = T;   // 画面に入ったら合図の時計を始める
  switch (v.kind) {
    case VK_SNAIL:
      if (!(v.hideUntil > T)) { v.x += v.vx * dt; v.y += v.vy * dt; }
      if (v.y > FLOOR - 4 || T - v.t0 > 24) leave();
      break;
    case VK_CRAB:
      if (!(v.pauseUntil > T)) v.x += v.vx * dt;
      if (frand() < dt * 0.4) v.pauseUntil = T + rnd(0.4, 1.0);
      if (v.x < -20 || v.x > W + 20) leave();
      break;
    case VK_TURTLE:
      if (!v.falling) v.y = 66 + sin((T - v.t0) * 2) * 8;
      if (!(v.pauseUntil > T)) { v.x += v.vx * dt * (sin(T * 5) > -0.3 ? 1 : 0.2); v.neck = jmax(0.0, v.neck - dt * 2); }
      else v.neck = jmin(1.0, v.neck + dt * 2);
      if (!v.ride && frand() < dt * 0.25) v.pauseUntil = T + rnd(1, 2);
      if (v.x < -36 || v.x > W + 36) leave();
      break;
    case VK_LOACH:
      if (v.digUntil > T) v.dig = jmin(1.0, v.dig + dt * 3);
      else { v.dig = jmax(0.0, v.dig - dt * 4); if (v.dig < 0.05 && !(v.pauseUntil > T)) v.x += v.vx * dt * (0.6 + 0.4 * sin(T * 9)); }
      if (!(v.pauseUntil > T) && fabs(v.vx) < 1) v.vx = (v.vx < 0 ? -1 : 1) * 22;
      if (!(v.digUntil > T) && frand() < dt * 0.25) { v.digUntil = T + rnd(1.2, 2.2); sandPuff(v.x, SAND_Y, 5); }
      if (v.x < -24 || v.x > W + 24) leave();
      break;
    case VK_CATFISH:
      if (!(v.pauseUntil > T)) { v.x += v.vx * dt; v.y = FLOOR - 16 + sin(T * 1.2) * 2; }
      if (!v.eat) v.open = v.yawnUntil > T ? jmin(1.0, v.open + dt * 2) : jmax(0.0, v.open - dt * 3);
      if (!v.eat && frand() < dt * 0.12) v.yawnUntil = T + 1.2;
      if (v.x < -48 || v.x > W + 48) leave();
      break;
    case VK_FROG: {
      const real floorY = SAND_Y - 7;
      v.puff = jmax(0.0, v.puff - dt * 1.4);
      if (v.eat) break;   // 舌の場面の間は動かない
      if (T - v.t0 > 24 && !(v.pauseUntil > T)) {   // 帰る：上へ泳いで、水面から出ていく
        v.jump = true; v.vy = jmax(v.vy - 70 * dt, (real)-36); v.y += v.vy * dt; v.x += v.vx * 0.4 * dt;
        if (v.y < WATER - 6) { sfx("splash"); for (int k = 0; k < 5; k++) fx.push_back(mkDrop(v.x + rnd(-6, 6), WATER, rnd(-30, 30), rnd(-60, -20), T, 0.5)); leave(); }
        break;
      }
      if (v.y < floorY || v.vy < 0) {   // 水の中：ゆっくり落ちる・跳ねる
        v.jump = true; v.vy = jmin(v.vy + 90 * dt, (real)62); v.y += v.vy * dt; v.x += v.vx * dt * 0.8;
        if (v.y >= floorY && v.vy > 0) { v.y = floorY; v.vy = 0; v.jump = false; sandPuff(v.x, SAND_Y, 4); }
      } else if (!(v.pauseUntil > T)) {   // 砂の上：ときどき、ぴょんと跳ぶ
        v.hop += dt;
        if (v.hop > 1.9) { v.hop = rnd(0, 0.6); v.vy = -52; v.y = floorY - 0.1; v.jump = true; }
        else if (frand() < dt * 0.2) { v.puff = 1; sfx("ribbit"); }
      }
      if ((v.x < 26 && v.vx < 0) || (v.x > W - 26 && v.vx > 0)) v.vx = -v.vx;   // 壁で向きを変える
      break; }
    default: {
      v.hop += dt; real ph = fmod(v.hop, 0.9) / 0.9;
      v.x += v.vx * dt * (ph < 0.35 ? 2.2 : 0.3); v.y += sin(T * 2) * 4 * dt;
      v.jump = ph < 0.35;
      if (v.x < -20 || v.x > W + 20) leave();
      break; }
  }
}
void Game::friendV() {   // お客さんと仲よくできたら なかよし +1、まだもらっていなければ飾りをくれる
  if (vis.friendDone || mode != M_PLAY) return;
  vis.friendDone = true; g->bonus(1); sfx("card");
  pushText("なかよし +1", clampd(fish.x, 40, 120), fish.y - 24, 1.3, 0xff9ad0);
  fx.push_back(mk(FX_HEART, fish.x, fish.y - 14, T, 1.0));
  if (!((g->gifts >> vis.kind) & 1)) giveGift(vis.kind);
}
// ---- ふれあいの合図：お客さんが画面にいる間、上に吹き出し。ハートが出ている時に押せば成功、出ていない時に押すと失敗（事故） ----
static const real CUE_WAIT = 0.8, CUE_CYCLE = 2.4, CUE_ON = 0.9;
bool Game::visTouchable() const {
  return mode == M_PLAY && hasVis && !vis.touched && vis.cueT0 > 0 && !busy && !ev && !(T < restUntil) && fish.vis && g->s.phase == ALIVE
      && vis.x > 34 && vis.x < W - 34;   // 画面の内側にいる間だけ（gVisitor が近づける所）
}
bool Game::visReady() const {
  if (!visTouchable()) return false;
  real k = T - vis.cueT0 - CUE_WAIT;
  return k >= 0 && fmod(k, CUE_CYCLE) < CUE_ON;
}
void Game::touchVisitor() {
  static const Visitor VV[VK_COUNT] = {V_OTHER, V_CRAB, V_SHRIMP, V_TURTLE, V_LOACH, V_CATFISH, V_FROG};   // VisKind → Visitor
  bool ok = visReady();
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
  if (ok) sfx("pet");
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
    for (int k = 0; k < 2 && visAlive(vid); k++) { v.puff = 1; sfx("ribbit"); pushText("ケロッ", v.x, v.y - 24, 0.7, 0xffffff); co_yield 0.6; }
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
// ---- 丸のみ（ナマズ・カエル・ドジョウ）----
const char* Game::visMouthKey() const {
  const Vis& v = vis;
  if (!hasVis) return nullptr;
  return v.kind == VK_CATFISH ? catfishKey(T, v.open, v.belly) : v.kind == VK_FROG ? frogKey(v.jump, v.puff, v.open, v.full) : v.kind == VK_LOACH ? loachKey(T, v.open, v.belly) : nullptr;
}
bool Game::visMouth(real* mx, real* my, real* far) const {
  static const char* WIDE[VK_COUNT] = {nullptr, nullptr, nullptr, nullptr, "loachm1", "cf5", "frog2"};   // いちばん大きくあけたコマ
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
  Vis& v = vis;
  switch (id) {
    case C_KICKED: {   // エビの後ろげりで、画面のガラスにべちゃっ → ずり落ちる
      v.pauseUntil = T + 8; int d = v.vx >= 0 ? 1 : -1;
      fish.dir = fish.face = d; fish.turnP = 0; fish.ex = EX("eyes=sparkle mouth=grin");
      real ax = clampd(v.x - d * 22, 24, 136), ay = clampd(v.y, 40, FLOOR - 20), bx = fish.x, by = fish.y;
      co_yield tween(0.4, [this, ax, ay, bx, by](real p) { fish.x = bx + (ax - bx) * ease(p); fish.y = by + (ay - by) * ease(p); });
      v.jump = true; sfx("bonk"); pushText("ゲシッ", v.x, v.y - 14, 0.9, 0xffffff);
      fish.ex = EX("eyes=surprised mouth=o mark=!"); fish.surpT = T;
      real x0 = fish.x, y0 = fish.y;
      co_yield tween(0.5, [this, x0, y0](real p) { fish.opts = Opts(); fish.opts.set(F_scale, jround((1 + 1.5 * p) * 20) / 20); fish.x = x0 + (80 - x0) * p; fish.y = y0 + (100 - y0) * p; fish.rot = p * JS_PI * 2; });
      v.jump = false; fish.rot = 0; sfx("koton"); fx.push_back(mk(FX_FLASH, 0, 0, T, 0.1));
      pushText("べちゃっ", 80, 50, 1.4, 0xffd23a, true);
      fish.ex = EX("front=true eyes=x mouth=o"); fish.opts = Opts(); fish.opts.parse("scale=2.5 sx=1.2 sy=0.85");
      co_yield 1.0;
      co_yield tween(1.6, [this](real p) { fish.y = 100 + 50 * p * p; });
      fish.ex = Opts(); fish.opts = Opts(); fish.opts.parse("flip=true"); fish.eyes = "x";
      int r = co_yield deathSettle(id); co_return r; }
    case C_HAIRCUT: {   // カニのはさみで真っ二つ（頭側としっぽ側）。ユーザーの決定 2026-12-22：前の「散髪」はやめた
      fish.dir = fish.face = v.x > fish.x ? 1 : -1; fish.turnP = 0; v.pauseUntil = T + 12;
      { real x0 = fish.x, y0 = fish.y, vx0 = v.x, vx1 = clampd(v.x, 50, 110), ay = v.y - 34;   // カニのはさみの上まで行ってから
        fish.ex = EX("eyes=sparkle mouth=grin");
        co_yield tween(0.7, [this, x0, y0, vx0, vx1, ay](real p) { real e = ease(p); vis.x = vx0 + (vx1 - vx0) * e; fish.x = x0 + (vx1 - x0) * e; fish.y = y0 + (ay - y0) * e; }); }
      pushText("チョキ チョキ", v.x, v.y - 58, 0.9, 0xffffff);
      for (int k = 0; k < 4; k++) { v.pinch = !v.pinch; sfx("brush"); co_yield 0.2; }
      fish.ex = EX("eyes=surprised mouth=o mark=!"); fish.surpT = T; v.angry = true;
      { real y0 = v.y; co_yield tween(0.28, [this, y0](real p) { vis.y = y0 - 12 * sin(p * JS_PI / 2); });   // はさみをのばして
        v.pinch = true; sfx("bonk"); fx.push_back(mk(FX_FLASH, 0, 0, T, 0.1)); shakeAmp = 2;
        fish.cut = 0; fish.ex = EX("eyes=wide mouth=o");
        pushText("ジョキン！", fish.x, fish.y - 28, 1.2, 0xffd23a, true);
        co_yield 0.12; shakeAmp = 0; fish.cut = 1; co_yield 0.55;                                              // 切れたことに、まだ気づいていない
        co_yield tween(0.3, [this, y0](real p) { vis.y = y0 - 12 * (1 - p); }); v.y = y0; }
      v.pinch = false; v.angry = false;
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
      // 2026-12-21: いきなり平たい絵に変えず、2 段階でつぶれてから。つぶれた魚は甲羅のしっぽ側から顔が出るように置く
      { real fx0 = fish.x, fy0 = fish.y, fx1 = x - d * 18;
        co_yield tween(0.28, [this, y, fx0, fy0, fx1](real p) { vis.y = y + 11 * p * p; fish.x = fx0 + (fx1 - fx0) * p; fish.y = fy0 + (y + 18 - fy0) * p; }); }
      fish.dir = fish.face = -d; fish.ex = EX("eyes=tight mouth=wavy");
      sfx("pu");
      { static const real SY[2] = {0.7, 0.45};
        for (int k = 0; k < 2; k++) { fish.ex.set(F_sx, 1 + (1 - SY[k]) * 0.4).set(F_sy, SY[k]); fish.y = y + 18 + (1 - SY[k]) * 6; vis.y = y + 11 + (1 - SY[k]) * 4; co_yield 0.12; } }
      fish.ex = Opts(); fish.x = x - d * 18;
      fish.opts = Opts(); fish.opts.parse("variant=squashed eyes=tight mouth=wavy scale=1 swimF=0"); fish.y = y + 20; vis.y = y + 11;
      sfx("koton");
      pushText("ぺたん！", x, y - 24, 1.2, 0xffd23a);
      co_yield 0.7;
      { real vy0 = v.y, fy = SAND_Y - 4, dy = fy - fish.y, vy1 = fy - 12;
        co_yield tween(1.2, [this, vy0, fy, dy, vy1](real p) { real e = p * p * (1.6 - 0.6 * p); fish.y = fy - dy * (1 - e); vis.y = vy0 + (vy1 - vy0) * e; }); }
      sfx("koton"); sandPuff(fish.x, SAND_Y, 10); fish.opts.set(F_eyes, "x");
      pushText("ずしーん", x, v.y - 26, 1.0, 0xffd23a);
      co_yield 1.0;
      v.look = true; sfx("blink"); co_yield 0.7;
      pushText("……", x + d * 17, v.y - 34, 1.6, 0xffffff);
      co_yield 1.2; v.blink = true; co_yield 0.15; v.blink = false; co_yield 0.9;
      int r = co_yield deathSettle(id, true); co_return r; }
    case C_LOACH: {   // 砂にもぐったドジョウをのぞきこんだら、顔がふくらんで丸のみ（ユーザーの決定 2026-12-22）
      int d = fish.x >= v.x ? 1 : -1; if ((d > 0 && v.x > 92) || (d < 0 && v.x < 68)) d = -d;
      real vx1 = d > 0 ? clampd(v.x, 40, 78) : clampd(v.x, 82, 120), vx0 = v.x, vy0 = v.y; v.vx = d * 0.01;
      v.pauseUntil = T + 99; v.digUntil = T + 1.9;
      fish.ex = EX("eyes=side mouth=o mark=?"); sandPuff(v.x, SAND_Y, 8);
      real x0 = fish.x, y0 = fish.y, x1 = vx1 + d * 56, y1 = SAND_Y - 28; fish.dir = fish.face = x1 >= x0 ? 1 : -1; fish.turnP = 0;
      co_yield tween(1.3, [this, x0, y0, x1, y1, vx0, vx1](real p) { real e = ease(p); vis.x = vx0 + (vx1 - vx0) * e; fish.x = x0 + (x1 - x0) * e; fish.y = y0 + (y1 - y0) * e; });
      fish.dir = fish.face = -d; pushText("なにかな？", fish.x, fish.y - 26, 0.9, 0xffffff); co_yield 0.8;
      v.digUntil = 0; v.dig = 0; v.eat = true; sfx("pop"); sandPuff(v.x, SAND_Y, 14);
      fish.ex = EX("eyes=surprised mouth=o mark=!"); fish.surpT = T;
      co_yield tween(0.3, [this, vy0](real p) { vis.y = vy0 - 20 * ease(p); vis.open = 0.5; });
      sfx("suck"); v.open = 1; pushText("がばっ", fish.x, fish.y - 28, 0.8, 0xffd23a, true); co_yield 0.35;
      co_yield swallowFish(d, 1.0);
      sfx("gulp"); v.open = 0.5; co_yield 0.14; v.open = 0; v.belly = true; v.eat = false; v.happy = true;
      pushText("ごっくん", v.x, v.y - 26, 1.2, 0xffffff);
      { real y2 = v.y; co_yield tween(0.8, [this, y2, vy0](real p) { vis.y = y2 + (vy0 - y2) * p * p; }); }
      sandPuff(v.x, SAND_Y, 8); sfx("koton"); co_yield 0.6;
      sfx("bubble"); bubbles.push_back({v.x + d * 24, v.y - 6, 4, -10}); pushText("げっぷ", v.x + d * 18, v.y - 26, 1.0, 0xffffff);
      co_yield 0.6; v.pauseUntil = 0; v.vx = -d * 14;
      int r = co_yield deathSettle(id); co_return r; }
    case C_CATFISH: {   // 魚がナマズの口のそばへ寄っていって、ひとのみにされる
      v.pauseUntil = T + 99; v.eat = true;
      int d = fish.x >= v.x ? 1 : -1; v.vx = d * 0.01;   // 魚のほうを向く
      { real vx0 = v.x, vy0 = v.y, vx1 = d > 0 ? clampd(v.x, 34, 72) : clampd(v.x, 88, 126), vy1 = clampd(v.y, 70, FLOOR - 16);   // 口が画面の外にならないよう、ナマズを少し内側へ
        if (vx1 != vx0 || vy1 != vy0) co_yield tween(0.6, [this, vx0, vy0, vx1, vy1](real p) { vis.x = vx0 + (vx1 - vx0) * ease(p); vis.y = vy0 + (vy1 - vy0) * ease(p); }); }
      fish.free = false;
      real mx, my, far; visMouth(&mx, &my, &far);
      { real fx0 = fish.x, fy0 = fish.y, fx1 = mx + d * 34, fy1 = my;
        fish.dir = fish.face = fx1 >= fx0 ? 1 : -1; fish.turnP = 0;
        fish.ex = EX("eyes=sparkle mouth=o mark=?");
        pushText("なにかな？", fx0, fy0 - 18, 1.2, 0xffffff);
        co_yield tween(1.5, [this, fx0, fy0, fx1, fy1](real p) { real e = ease(p); fish.x = fx0 + (fx1 - fx0) * e; fish.y = fy0 + (fy1 - fy0) * e + sin(p * JS_PI * 3) * 2; });
        fish.dir = fish.face = -d; fish.turnP = 0;
        co_yield 0.4; }
      fish.ex = EX("eyes=surprised mouth=o mark=!"); fish.surpT = T; sfx("pu");
      co_yield tween(0.45, [this](real p) { vis.open = p; }); v.open = 1;
      sfx("suck"); pushText("がばっ", mx, my - 30, 0.9, 0xffd23a, true); co_yield 0.3;
      co_yield swallowFish(d, 1.0);
      sfx("gulp"); co_yield tween(0.35, [this](real p) { vis.open = 1 - p; });
      v.open = 0; v.belly = true; v.eat = false;
      pushText("ごっくん", v.x, v.y - 30, 1.2, 0xffffff);
      { real y0 = v.y; co_yield tween(0.8, [this, y0](real p) { vis.y = y0 + sin(p * JS_PI * 2) * 3; }); }
      sfx("bubble"); bubbles.push_back({mx, my - 4, 4, -10}); pushText("げっぷ", mx, my - 26, 1.0, 0xffffff);
      co_yield 0.6; v.pauseUntil = 0; v.vx = d * 10;
      int r = co_yield deathSettle(id); co_return r; }
    case C_FROG: {   // 少し離れた所から、カエルの長い舌でつかまえて丸のみ（ユーザーの v2 の絵の流れ）
      v.pauseUntil = T + 99; v.eat = true; v.vy = 0; v.open = 0;
      int d = fish.x >= v.x ? 1 : -1; if ((d > 0 && v.x > 90) || (d < 0 && v.x < 70)) d = -d;
      v.vx = d * 0.01;   // 魚のほうを向く
      { real vx0 = v.x, vy0 = v.y, vx1 = d > 0 ? clampd(v.x, 30, 46) : clampd(v.x, 114, 130), vy1 = SAND_Y - 7, x0 = fish.x, y0 = fish.y, x1 = vx1 + d * 82, y1 = vy1 - 24;
        fish.dir = fish.face = x1 >= x0 ? 1 : -1; fish.turnP = 0; fish.ex = EX("eyes=normal mouth=smile"); v.jump = true;   // 金魚は気づかずに泳いでいる
        co_yield tween(0.9, [this, vx0, vy0, vx1, vy1, x0, y0, x1, y1](real p) { real e = ease(p); vis.x = vx0 + (vx1 - vx0) * e; vis.y = vy0 + (vy1 - vy0) * e - sin(p * JS_PI) * 16; fish.x = x0 + (x1 - x0) * e; fish.y = y0 + (y1 - y0) * e; }); }
      v.jump = false; sandPuff(v.x, SAND_Y, 6); fish.dir = fish.face = d;   // 後ろを向いている
      v.puff = 1; sfx("ribbit"); pushText("ケロ…", v.x, v.y - 56, 0.7, 0xffffff); co_yield 0.6; v.puff = 0; co_yield 0.25;
      v.open = 1; sfx("pu"); co_yield 0.3;
      v.tgx = fish.x - d * 14; v.tgy = fish.y + 2; sfx("pop");
      co_yield tween(0.18, [this](real p) { vis.tg = p; }); v.tg = 1;
      pushText("ペロッ", fish.x, fish.y - 28, 0.8, 0xffffff); fish.ex = EX("eyes=surprised mouth=o mark=!"); fish.surpT = T; fish.sq = 1;
      { real x0 = fish.x; co_yield tween(0.6, [this, x0, d](real p) { fish.x = x0 + d * sin(p * JS_PI) * 3 + sin(p * 50); vis.tgx = fish.x - d * 14; }); }   // ふんばるけれど…
      setTimeoutT([this] { sfx("suck"); }, 0.1);
      { real x0 = fish.x, y0 = fish.y, mx, my, far; visMouth(&mx, &my, &far); real x1 = mx + d * 20;
        co_yield tween(0.35, [this, x0, y0, x1, my, d](real p) { real q = p * p; fish.x = x0 + (x1 - x0) * q; fish.y = y0 + (my - y0) * q; vis.tgx = fish.x - d * 14; vis.tgy = fish.y + 2; }); }
      v.tg = 0; fish.ex = EX("eyes=wide mouth=wavy sweat=true"); pushText("ばくっ", v.x + d * 20, v.y - 56, 0.9, 0xffd23a, true); sfx("bonk");
      co_yield swallowFish(d, 1.1);
      v.open = 0.3; co_yield 0.16; v.open = 0; v.full = 1; sfx("gulp"); co_yield 0.25;
      v.full = 2; v.eat = false; v.pauseUntil = T + 99; pushText("ごっくん", v.x, v.y - 60, 1.2, 0xffffff); sandPuff(v.x, SAND_Y, 8); co_yield 1.2;
      v.full = 3; co_yield 0.6; sfx("ribbit"); pushText("ゲコッ", v.x, v.y - 58, 1.0, 0xffffff); co_yield 0.6;
      v.full = 0; co_yield 0.3; v.pauseUntil = 0; v.t0 = T - 30; v.vx = d * 10;   // 上へ泳いで帰っていく
      int r = co_yield deathSettle(id); co_return r; }
    default: { int r = co_yield suddenDeath(id); co_return r; }
  }
}

// ---------------- 描画 ----------------
void Game::drawGifts() {   // もらった飾り（魚より奥）
  Canvas& c = *ctx;
  for (int k = 0; k < VK_COUNT; k++) if (((g->gifts >> k) & 1) && !(giftDrop.on && giftDrop.kind == k)) drawGift(c, k, GIFT_X[k], sandY(GIFT_X[k]) + 1);
  if (giftDrop.on) drawGift(c, giftDrop.kind, giftDrop.x + sin(T * 5) * 1.5, giftDrop.y);
}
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
    case VK_CRAB: drawCrab(c, x, y, T, v.pinch, v.angry); break;
    case VK_SHRIMP: drawShrimp(c, x, y, T, v.vx > 0 ? 1 : -1, v.jump); break;
    case VK_TURTLE: if (!v.falling) { if (v.look) drawTurtleLook(c, x, y, sgn(v.vx), v.blink); else drawTurtle(c, x, y, T, sgn(v.vx)); } break;
    case VK_LOACH: drawLoach(c, x, y, T, dir, v.dig, v.happy, v.open, v.belly); break;
    case VK_CATFISH: drawCatfish(c, x, y, T, dir, v.open, v.belly); break;
    case VK_FROG:
      drawFrog(c, x, y, T, dir, v.jump, v.puff, v.open, v.full);
      break;
    default: break;
  }
}
void Game::drawVisitorFront() {   // ガラスに張りつくもの（魚より手前）
  if (!hasVis) return;
  Canvas& c = *ctx; Vis& v = vis; real x = jround(v.x), y = jround(v.y);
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
  if (hasHat) drawTopHat(c, jround(hatX), jround(hatY), 0);
  if (hasGlove) drawGlove(c, jround(gloveX), jround(gloveY), NAN, false);
  if (hasWand) drawGlove(c, jround(wandX), jround(wandY), wandA, wandSpark);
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
  if (hasMeteor) drawMeteor(c, jround(meteorX), jround(meteorY), T, 2);
  if (hasGhost) { c.globalAlpha = clampd(ghostA, 0, 1); drawGhost(c, jround(ghostX), jround(ghostY + sin(T * 3) * 2), T, ghostAngry, fish.x > ghostX ? 1 : -1); c.globalAlpha = 1; }
  if (hasCat) { c.globalAlpha = clampd(catA, 0, 1); drawCatShadow(c, jround(catX), jround(catY), T, catAngry, catFlee); c.globalAlpha = 1; }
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
  drawVisCue();
  if (ev && !evResult && evT0 > 0) {   // 押すボタンのアイコンを大きく＋残り時間
    real left = jmax(0.0, 1 - (T - evT0) / evLimit);
    c.save(); c.translate(80, 58); c.scale(2, 2); drawAlert(c, 0, 0, T, EV_ICON[evNeed]); c.restore();
    uiBox(39, 100, 82, 5, P_(0xfff8e8));
    c.setFill(left < 0.35 ? 0xff5a5a : 0xffd23a); c.fillRect(40, 101, jround(80 * left), 3);
  }
}

}  // namespace kingyo
