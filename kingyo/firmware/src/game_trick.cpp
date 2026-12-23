// game_trick.cpp — ふれあいの芸 13 種（main.js actTouch から移した。遊んでいる間は文字を出さないので、文字は記号に置きかえ）
// 事故のときはここへ来ない（actTouch が suddenDeath を呼ぶ）。どの芸も、最後は元の姿にもどって終わる
#include "game.h"
#include "audio.h"
#include "sprites.h"
#include "jsmath.h"

namespace kingyo {

const Opts& EX(const char* spec);
static const real W = 160, WATER = 22, FLOOR = 212;
static inline real clampd(real v, real a, real b) { return v < a ? a : v > b ? b : v; }
static inline real ease(real p) { return p * p * (3 - 2 * p); }
static inline real RN(real v) { return jround(v); }
static void sfx(const char* n) { audio.play(n); }

void Game::spark(real x, real y, real d) { Fx f; f.k = FX_STAR; f.x = x; f.y = y; f.t = T; f.d = d; fx.push_back(f); }
void Game::noteFx() { Fx f; f.k = FX_NOTE; f.x = fish.x + rnd(-6, 6); f.y = fish.y - 18; f.t = T; f.d = 1.1; f.vx = rnd(-12, 12); fx.push_back(f); }
Co Game::fingerPoke(real dx, real dy) {   // つんっ
  real x0 = finger.x, y0 = finger.y;
  co_yield tween(0.22, [this, x0, y0, dx, dy](real p) { real k = sin(p * JS_PI); finger.x = x0 + dx * k; finger.y = y0 + dy * k; });
  co_return 0;
}

Co Game::trick(Reaction r) {
  Co sub;
  switch (r) {
    case R_JUMP: sub = trJump(); break;           case R_SPIN: sub = trSpin(); break;
    case R_BUBBLE: sub = trBubble(); break;       case R_PUFF: sub = trPuff(); break;
    case R_HOOP: sub = trHoop(); break;           case R_DEADPLAY: sub = trDeadplay(); break;
    case R_BALL: sub = trBall(); break;           case R_LIMBO: sub = trLimbo(); break;
    case R_HEARTSWIM: sub = trHeart(); break;     case R_SING: sub = trSing(); break;
    case R_SUMO: sub = trSumo(); break;           case R_ROCKET: sub = trRocket(); break;
    case R_MOONWALK: sub = trMoonwalk(); break;   default: sub = trPet(); break;
  }
  co_yield std::move(sub);
  hasFinger = hasHoop = hasBall = false;
  fish.opts = Opts(); fish.ex = Opts(); fish.eyes = "normal"; fish.look = nullptr; fish.rot = 0; fish.ox = fish.oy = 0; fish.artK = -1;
  fish.tx = fish.x; fish.ty = fish.y; fish.vx = fish.vy = 0; fish.free = true;
  co_return 0;
}

Co Game::trPet() {   // なでなで
  co_yield swimTo(80, 80, 45); fish.dir = fish.face; fish.free = false;
  co_yield fingerTo(80, 66, 0.6);
  fish.ex = EX("eyes=closed mouth=smile blush=true mark=heart");
  for (int k = 0; k < 3; k++) {
    sfx("pet"); fish.sq = 0.4;
    co_yield tween(0.5, [this](real p) { finger.x = 80 + sin(p * JS_PI * 2) * 9; finger.y = 66 + fabs(sin(p * JS_PI * 2)); fish.oy = jround(sin(p * JS_PI * 2)); });
  }
  fish.oy = 0; co_yield fingerOut();
  co_return 0;
}

Co Game::trJump() {   // 水面から跳ねて、指先にタッチ
  real jx = clampd(fish.x, 40, 120), top = WATER + 18;
  co_yield swimTo(jx, 58, 55);
  co_yield fingerTo(jx + fish.face * 4, WATER + 6, 0.6);
  fish.look = "up"; fish.ex = EX("eyes=sparkle mouth=o"); co_yield 0.5; fish.look = nullptr;
  fish.free = false; fish.dir = fish.face; sfx("jump"); splash(fish.x, WATER);
  real y0 = fish.y; int d = fish.face;
  co_yield tween(0.4, [this, y0, top, d](real p) { fish.y = y0 + (top - y0) * sin(p * JS_PI / 2); fish.rot = -d * 0.5 * (1 - p); });
  co_yield tween(0.25, [this, top](real p) { fish.y = top - sin(p * JS_PI) * 14; });
  sfx("pet"); fish.sq = 1; fish.ex = EX("eyes=closed mouth=grin mark=heart"); spark(finger.x, finger.y + 2, 0.5);
  co_yield fingerPoke(0, -3);
  co_yield tween(0.45, [this, top, d](real p) { fish.y = top + (58 - top) * p * p; fish.rot = d * 0.4 * p; });
  fish.rot = 0; splash(fish.x, WATER); sfx("splash");
  co_yield fingerOut(0.4);
  co_return 0;
}

Co Game::trSpin() {   // 指が円を描くと、ついてくるっと 2 回転
  real cx = clampd(fish.x, 45, 115), cy = clampd(fish.y, 70, 175); static const real R = 24;
  co_yield swimTo(cx, cy, 45); fish.free = false; fish.vx = fish.vy = 0; fish.dir = fish.face; int d = fish.face;
  co_yield fingerTo(cx + R, cy - 4, 0.6);
  sfx("spin"); fish.ex = EX("eyes=sparkle mouth=o");
  real xa = fish.x, ya = fish.y;
  co_yield tween(2.2, [this, xa, ya, cx, cy, d](real p) {
    real a = ease(p) * JS_PI * 4; finger.x = cx + cos(a) * R; finger.y = cy - 4 + sin(a) * R * 0.5;
    fish.rot = d * a; fish.x = xa + sin(a) * 6 * d; fish.y = ya - (1 - cos(a)) * 6; });
  fish.rot = 0; fish.x = xa; fish.y = ya; fish.sq = 1; fish.ex = EX("eyes=closed mouth=grin mark=note"); sfx("pet");
  co_yield fingerOut(0.45); co_yield 0.3;
  co_return 0;
}

Co Game::trBubble() {   // 指先から出た泡を、追いかけてつつく
  real bx = clampd(fish.x + (fish.x < 80 ? 40 : -40), 30, 130), by = clampd(fish.y + 6, 70, 190);
  co_yield fingerTo(bx, by - 6, 0.6);
  co_yield tween(0.4, [this, bx](real p) { finger.x = bx + sin(p * 25) * 1.5; });
  { Bubble b{bx, by - 2, 4, -6}; b.pinned = b.toy = true; bubbles.push_back(b); } sfx("bubble");
  co_yield fingerOut(0.4);
  auto toy = [this]() -> Bubble* { for (auto& b : bubbles) if (b.toy) return &b; return nullptr; };
  fish.ex = EX("eyes=sparkle mouth=o"); fish.speed = 34; fish.turn = 6; fish.free = true; real t0 = T;
  co_yield Until([this, toy, t0] {
    Bubble* b = toy(); if (!b) return true;
    int d = b->x > fish.x ? 1 : -1; fish.tx = clampd(b->x - d * 18, 24, 136); fish.ty = clampd(b->y, 36, FLOOR);
    return (fabs(mouthX() - b->x) < 7 && fabs(fish.y - b->y) < 8) || T - t0 > 5;
  });
  fish.turn = 3; fish.speed = 25; fish.tx = fish.x; fish.ty = fish.y;
  if (Bubble* b = toy()) {
    for (int i = 0; i < 6; i++) { Fx f; f.k = FX_DROP; f.x = b->x; f.y = b->y; f.vx = rnd(-30, 30); f.vy = rnd(-35, 5); f.t = T; f.d = 0.45; fx.push_back(f); }
    b->pinned = true; b->until = T - 0.01;   // ぱちん（次のコマで消える）
  }
  sfx("pop"); fish.sq = 0.8; fish.ex = EX("eyes=closed mouth=grin mark=note"); co_yield 0.9;
  co_return 0;
}

// 死因「浮いたまま」と同じ絵で、同じようにふくらむ→ ぷしゅーっと飛びまわって、元の大きさに
Co Game::trPuff() {
  fish.free = false; fish.vx = fish.vy = 0;   // 先に止める（指を待つ間に泳ぐと、あとで元の所へ引き戻されて飛んで見えた。2026-12-23）
  int s = artIndex("floataway"); real bs = fish.y, bt = jmax(bs, 96.0), x0 = fish.x; int d = fish.face;
  co_yield fingerTo(x0, bs - 14, 0.6); sfx("pet"); fish.sq = 0.4; co_yield 0.3; co_yield fingerOut(0.3);
  fish.ex = Opts(); fish.rollF = INT_MIN; fish.ox = fish.oy = 0; fish.rot = 0; fish.turnP = 0; fish.dieK = -1;
  for (int m = 0; m <= 18; m++) {
    fish.artK = s; fish.artF = m; real by = bs + (bt - bs) * ease(jmin(1.0, m / 7.0)), k = m % 4;
    if (m >= 2 && m % 4 == 2) sfx("grow");
    co_yield tween(m < 2 ? 0.18 : 0.12, [this, m, by, k](real p) { fish.oy = m >= 2 ? jround(sin((k - 2 + p) * JS_PI) * 2.5) : 0; fish.y = by - jmax(0.0, m - 8.0 + p) * 1.2; });
  }
  fish.oy = 0;
  { real y0 = fish.y; co_yield tween(1.1, [this, x0, y0](real p) { fish.x = x0 + sin(p * JS_PI * 2) * 7; fish.y = y0 - 10 * ease(p); fish.rot = sin(p * JS_PI * 4) * 0.08; }); }   // ふわふわ
  sfx("puff"); { real xa = fish.x, ya = fish.y;   // ぷしゅーっ：口から空気をふいて、うしろ向きに輪をかいて飛びながらしぼむ
    co_yield tween(1.5, [this, xa, ya, d, bs](real p) {
      fish.artF = (int)jmax(0.0, floor(18 * (1 - p) + 0.5)); real a = p * JS_PI * 4, r = 34 * sin(p * JS_PI);
      fish.x = clampd(xa - d * sin(a) * r, 30, 130); fish.y = clampd(ya + (bs - ya) * p + (1 - cos(a)) * r * 0.45, 44, 190); fish.rot = -d * sin(a) * 0.5 * (1 - p);
      if (frand() < 0.5) bubbles.push_back({fish.x + d * 14, fish.y + rnd(-3, 3), (real)(1 + (int)(frand() * 2)), rnd(-34, -16)});
      if (frand() < 0.06) sfx("bubble"); });
  }
  fish.artK = -1; fish.rot = 0; fish.oy = 0; fish.sq = 1; sfx("pop");
  fish.ex = EX("eyes=surprised mouth=o"); fish.surpT = T; co_yield 0.5;
  fish.ex = EX("eyes=happy mouth=smile blush=true mark=heart"); co_yield 0.7;
  co_return 0;
}

Co Game::trHoop() {   // 指が持つ輪を、すいっとくぐる
  real hx = clampd(fish.x < 80 ? fish.x + 40 : fish.x - 40, 56, 104), hy = clampd(fish.y, 80, 165);
  hasHoop = hasFinger = true; hoopX = hx; hoopY = -40; finger = {hx, -62};
  auto put = [this](real y) { hoopY = y; finger.y = y - 24; };
  co_yield tween(0.7, [put, hy](real p) { put(-40 + (hy + 40) * ease(p)); });
  int s = fish.x < hx ? -1 : 1;
  co_yield swimTo(hx + s * 40, hy, 55);
  fish.free = false; fish.dir = fish.face = -s; fish.turnP = 0; fish.vx = fish.vy = 0; fish.ex = EX("eyes=sparkle mouth=o"); co_yield 0.35;
  sfx("jump"); real x0 = fish.x, y0 = fish.y;
  co_yield tween(0.8, [this, x0, y0, s](real p) { fish.x = clampd(x0 - s * 80 * ease(p), 22, 138); fish.y = y0 - sin(p * JS_PI) * 3; });
  sfx("fanfare"); fish.sq = 1; fish.ex = EX("eyes=closed mouth=grin mark=note");
  for (int i = 0; i < 6; i++) spark(hx + rnd(-10, 10), hy + rnd(-18, 18), 0.4 + i * 0.05);
  co_yield 0.4;
  co_yield tween(0.5, [put, hy](real p) { put(hy - (hy + 40) * ease(p)); });
  co_return 0;
}

Co Game::trDeadplay() {   // 死んだふり → じゃーん
  co_yield swimTo(clampd(fish.x, 35, 125), clampd(fish.y, 60, 180), 45);
  fish.free = false; fish.vx = fish.vy = 0;
  co_yield fingerTo(fish.x, fish.y - 18, 0.6); co_yield fingerPoke(0, 6);
  sfx("death"); fish.opts.parse("flip=true"); fish.eyes = "x"; fish.ex = Opts();
  real y0 = fish.y; co_yield tween(1.0, [this, y0](real p) { fish.y = y0 - 8 * ease(p); finger.y -= 0.15; });
  pushSym("?", finger.x + 14, finger.y - 8, 0.9, true);
  co_yield fingerPoke(0, 7); co_yield 0.35; co_yield fingerPoke(0, 7); co_yield 0.45;
  sfx("fanfare"); fish.opts = Opts(); fish.eyes = "normal"; fish.sq = 1.4; fish.ex = EX("eyes=sparkle mouth=tongue mark=!"); spark(fish.x - 14, fish.y - 12, 0.5); spark(fish.x + 14, fish.y - 12, 0.6);
  co_yield tween(0.35, [this](real p) { fish.oy = -jround(sin(p * JS_PI) * 8); });
  fish.oy = 0; co_yield fingerOut(0.4); co_yield 0.4;
  co_return 0;
}

Co Game::trBall() {   // ボールをドリブルして、最後は水槽の外へシュート
  real bx = clampd(fish.x + fish.face * 24, 45, 115), by = rnd(100, 125);
  co_yield fingerTo(bx, 6, 0.5); hasBall = true; ballX = bx; ballY = 8; co_yield fingerOut(0.3);
  co_yield tween(0.3, [this](real p) { ballY = 8 + (WATER - 8) * p * p; });
  splashAt(bx, 10); sfx("chapon");
  int d = bx < 80 ? 1 : -1;
  fish.free = true; fish.speed = 45; fish.tx = clampd(bx - d * 30, 24, 136); fish.ty = by; fish.look = "up"; fish.ex = EX("eyes=sparkle mouth=o");
  co_yield tween(1.3, [this, bx, by](real p) { ballY = WATER + (by - WATER) * ease(p); ballX = bx + sin(p * 7) * 3; });
  fish.look = nullptr;
  for (int k = 0; k < 4; k++) {
    co_yield swimTo(ballX - d * 21, ballY, 75); fish.dir = d;
    { real t0 = T; co_yield Until([this, d, t0] { return fish.face == d || T - t0 > 0.5; }); }   // ボールの方を向いてから蹴る
    sfx("boing"); fish.sq = 1; fish.ex = EX("eyes=closed mouth=o");
    real sx = ballX, sy = ballY, nx = clampd(sx + d * rnd(18, 26), 46, 114), ny = clampd(by + rnd(-14, 14), 70, 165);
    co_yield tween(0.35, [this, sx, sy, nx, ny](real p) { ballX = sx + (nx - sx) * ease(p); ballY = sy + (ny - sy) * ease(p) - sin(p * JS_PI) * 9; });
    if (nx >= 113 || nx <= 47) d = -d;
    fish.ex = EX("eyes=sparkle mouth=grin");
  }
  co_yield swimTo(ballX - d * 22, ballY, 75); fish.dir = fish.face = d; fish.turnP = 0; fish.free = false; fish.vx = fish.vy = 0; sfx("jump");
  co_yield tween(0.35, [this, d](real p) { fish.rot = d * ease(p) * JS_PI * 2; });
  fish.rot = 0; fish.sq = 1.4; sfx("fanfare"); spark(ballX, ballY, 0.6);
  real an = -JS_PI / 2 + d * rnd(0.3, 0.7), x0 = ballX, y0 = ballY; bool out = false;
  co_yield tween(1.0, [&, this](real p) {
    ballX = x0 + cos(an) * 230 * p; ballY = y0 + sin(an) * 230 * p + 40 * p * p;
    if (!out && ballY < WATER) { out = true; splashAt(ballX, 20); sfx("chapon"); }
    if (frand() < 0.4) spark(ballX, ballY, 0.3); });
  hasBall = false; fish.ex = EX("eyes=sparkle mouth=grin mark=note"); co_yield 0.7;
  co_return 0;
}

Co Game::trLimbo() {   // 指の下を、のけぞってくぐる
  real lx = clampd(fish.x < 80 ? fish.x + 36 : fish.x - 36, 58, 102), ly = clampd(fish.y, 80, 170); int s = fish.x < lx ? -1 : 1;
  co_yield swimTo(lx + s * 36, ly + 6, 55); fish.free = false; fish.vx = fish.vy = 0; fish.dir = fish.face = -s; fish.turnP = 0;
  co_yield fingerTo(lx, ly - 16, 0.6);
  fish.ex = EX("eyes=tight mouth=o sweat=true"); real x0 = fish.x, y0 = fish.y; sfx("spin");
  co_yield tween(2.0, [this, x0, y0, s](real p) { fish.x = clampd(x0 - s * 72 * p, 22, 138); fish.rot = s * 0.75 * sin(p * JS_PI); fish.y = y0 + sin(p * JS_PI) * 9; fish.ox = (int)(p * 20) & 1; });
  fish.rot = 0; fish.ox = 0; sfx("fanfare"); fish.sq = 1; fish.ex = EX("eyes=sparkle mouth=grin mark=note");
  co_yield tween(0.5, [this, lx](real p) { finger.x = lx + sin(p * JS_PI * 4) * 3; });
  co_yield fingerOut(0.4);
  co_return 0;
}

Co Game::trHeart() {   // 泳いだあとに、泡のハートが残る
  real cx = RN(clampd(fish.x, 60, 100)), cy = RN(clampd(fish.y, 95, 150));
  auto pt = [cx, cy](real p) { real a = p * JS_PI * 2, s = sin(a); return XY{cx + 25.6 * s * s * s, cy - 1.6 * (13 * cos(a) - 5 * cos(2 * a) - 2 * cos(3 * a) - cos(4 * a))}; };
  { XY q = pt(0); co_yield swimTo(q.x, q.y, 50); }
  fish.free = false; fish.vx = fish.vy = 0; fish.turnP = 0; fish.ex = EX("eyes=closed mouth=o blush=true"); sfx("bubble");
  const int N = 40; int next = 0; real until = T + 5.2;
  co_yield tween(2.8, [&, this](real p) {
    XY q = pt(p); if (fabs(q.x - fish.x) > 0.05) fish.dir = fish.face = q.x > fish.x ? 1 : -1;
    fish.x = q.x; fish.y = q.y;
    while (next < N && next / (real)N <= p) { XY b = pt(next++ / (real)N); Bubble u{b.x, b.y, 2, 0}; u.pinned = true; u.until = until; bubbles.push_back(u); }
  });
  { real xa = fish.x, ya = fish.y; int d = cx < 80 ? 1 : -1; fish.dir = fish.face = d; co_yield tween(0.5, [this, xa, ya, d](real p) { fish.x = xa + d * 44 * ease(p); fish.y = ya + 12 * ease(p); }); fish.dir = fish.face = -d; }
  sfx("fanfare"); fish.ex = EX("eyes=sparkle mouth=grin mark=heart");
  co_yield fingerTo(cx, cy - 34, 0.5);
  for (int k = 0; k < 3; k++) { sfx("pet"); co_yield tween(0.2, [this, cx](real p) { finger.x = cx + sin(p * JS_PI * 2) * 3; }); }
  co_yield fingerOut(0.4);
  co_return 0;
}

Co Game::trSing() {   // 口をぱくぱくさせて、ゆれながら歌う。指が指揮
  co_yield swimTo(clampd(fish.x, 50, 105), clampd(fish.y, 85, 150), 45);
  fish.free = false; fish.vx = fish.vy = 0; const int d = fish.x < 80 ? 1 : -1; fish.dir = d;
  real fx0 = fish.x + d * 32, fy0 = fish.y - 26; co_yield fingerTo(fx0, fy0, 0.5); audio.duck(3.4);
  static const uint8_t N[12] = {72, 76, 79, 84, 79, 76, 77, 81, 84, 79, 72, 0};
  for (int k = 0; k < 12; k++) {
    if (N[k]) audio.tone(440 * pow(2, (N[k] - 69) / 12.0), 0.22, W_TRIANGLE, 0.18);
    fish.ex = k % 2 ? EX("eyes=closed mouth=smile blush=true") : EX("eyes=sparkle mouth=o blush=true"); noteFx();
    co_yield tween(0.25, [this, k, fx0, fy0](real p) { finger.x = fx0 + sin((k + p) * JS_PI) * 6; finger.y = fy0 - fabs(sin((k + p) * JS_PI)) * 4; fish.oy = -jround(fabs(sin((k + p) * JS_PI)) * 3); fish.rot = sin((k + p) * JS_PI / 2) * 0.12; });
  }
  fish.oy = 0; fish.rot = 0; sfx("fanfare"); fish.ex = EX("eyes=sparkle mouth=grin mark=note"); co_yield 0.6;
  co_yield fingerOut(0.4);
  co_return 0;
}

Co Game::trSumo() {   // 指と押しあって、最後は指を水の外へ
  co_yield swimTo(clampd(fish.x, 55, 105), clampd(fish.y, 95, 160), 45);
  fish.free = false; fish.vx = fish.vy = 0; fish.dir = fish.face; const int d = fish.face; real sx = fish.x, sy = fish.y;
  co_yield fingerTo(sx + d * 26, sy - 2, 0.6);
  fish.ex = EX("eyes=angry mouth=pout"); co_yield 0.7;
  pushSym("!", sx + d * 12, sy - 34, 0.8, true); sfx("blink"); fish.ex = EX("eyes=angry mouth=grin sweat=true");
  static const int8_t AMP[4] = {6, -9, 8, -5}; real base = 0;
  for (int k = 0; k < 4; k++) {
    real b0 = base, amp = AMP[k]; if (amp < 0) fish.ex = EX("eyes=tight mouth=grin sweat=true"); else fish.ex = EX("eyes=angry mouth=grin sweat=true");
    co_yield tween(0.42, [&, this](real p) { base = b0 + amp * ease(p); fish.x = sx + d * base; finger.x = fish.x + d * 26; fish.swimPh += 0.45; fish.ox = (int)(p * 10) & 1; });
    fish.ox = 0; fish.sq = 0.7; sfx("pu");
  }
  fish.ex = EX("eyes=angry mouth=o"); real b1 = fish.x;
  co_yield tween(0.5, [this, b1, d, sy](real p) { fish.x = clampd(b1 + d * 20 * ease(p), 24, 136); fish.swimPh += 0.6; finger.x = fish.x + d * 26 + d * p * 6; finger.y = sy - 2 - p * p * 60; });
  sfx("bonk"); spark(finger.x, finger.y + 4, 0.6); co_yield fingerOut(0.3);
  fish.ex = EX("eyes=smug brows=up mouth=grin mark=!"); sfx("fanfare"); co_yield 0.9;
  co_return 0;
}

Co Game::trRocket() {   // 3・2・1 で水面の外まで飛び出して、くるっと回ってドボン
  real rx = clampd(fish.x, 45, 115);
  co_yield swimTo(rx, FLOOR - 14, 55); fish.free = false; fish.vx = fish.vy = 0; fish.dir = fish.face; const int d = fish.face;
  co_yield fingerTo(clampd(rx + d * 30, 28, 132), FLOOR - 56, 0.5);
  fish.look = "up"; fish.ex = EX("eyes=sparkle mouth=grin");
  for (const char* n : {"3", "2", "1"}) {
    pushSym(n, fish.x, fish.y - 34, 0.45, true); sfx("blink");
    co_yield tween(0.45, [this](real p) { finger.y = FLOOR - 56 + sin(p * JS_PI) * 3; fish.oy = jround(sin(p * JS_PI)); });
  }
  fish.look = nullptr; fish.oy = 0; co_yield fingerOut(0.25);
  real y0 = fish.y; fish.sq = 1; fish.ex = EX("eyes=closed mouth=grin"); co_yield 0.18;
  fish.ex = EX("eyes=surprised mouth=o"); sfx("jump"); audio.tone(180, 0.6, W_SAW, 0.1, 0, 4); sandPuff(fish.x, FLOOR + 6, 8);
  bool out = false, back = false;
  co_yield tween(0.6, [&, this](real p) {
    fish.rot = -d * JS_PI / 2; fish.y = y0 - (y0 + 10) * sin(p * JS_PI / 2);
    if (fish.y > WATER) { bubbles.push_back({fish.x + rnd(-3, 3), fish.y + 24, 1, -6}); }
    if (!out && fish.y < WATER) { out = true; splash(fish.x, WATER); splashAt(fish.x, 70); sfx("splash"); } });
  co_yield tween(0.5, [this, d](real p) { fish.rot = -d * (JS_PI / 2 + JS_PI * p); fish.y = -10 - sin(p * JS_PI) * 6; });
  co_yield tween(0.5, [&, this](real p) {
    fish.rot = -d * JS_PI * 1.5; fish.y = -10 + 120 * p * p;
    if (!back && fish.y > WATER) { back = true; splash(fish.x, WATER); splashAt(fish.x, 80); sfx("chapon"); } });
  fish.rot = 0; fish.sq = 1.2; fish.ex = EX("eyes=dizzy mouth=grin mark=note"); sfx("fanfare");
  { real fx0 = clampd(fish.x + 32, 28, 132); co_yield fingerTo(fx0, 74, 0.4);
    for (int k = 0; k < 3; k++) { sfx("pet"); co_yield tween(0.16, [this, fx0](real p) { finger.x = fx0 + sin(p * JS_PI * 2) * 3; }); } }
  co_yield fingerOut(0.4);
  co_return 0;
}

Co Game::trMoonwalk() {   // 前を向いたまま、砂の上をうしろへすべる
  co_yield swimTo(clampd(fish.x, 56, 104), FLOOR - 14, 50); fish.free = false; fish.vx = fish.vy = 0;
  const int d = fish.x < 80 ? 1 : -1; fish.dir = -d; co_yield 0.35; fish.face = -d; fish.turnP = 0;
  co_yield fingerTo(80, 70, 0.4); audio.duck(3); sfx("dance");
  fish.ex = EX("eyes=closed mouth=smile blush=true"); real x0 = fish.x, nt = 0;
  co_yield tween(2.4, [&, this](real p) {
    fish.x = x0 + d * 46 * p; fish.oy = ((int)(p * 18) & 1) ? -1 : 0; fish.swimPh += 0.25; finger.x = 80 + sin(p * JS_PI * 6) * 3;
    if (p - nt > 0.12) { nt = p; noteFx(); sandPuff(fish.x - d * 10, FLOOR + 6, 2); } });
  fish.oy = 0; fish.dir = fish.face = d;
  co_yield tween(0.45, [this, d](real p) { fish.rot = d * JS_PI * 2 * ease(p); });
  fish.rot = 0; fish.sq = 1.3; fish.ex = EX("front=true eyes=sparkle mouth=o mark=!"); sfx("smug"); spark(fish.x, fish.y - 20, 0.6);
  co_yield 0.7; co_yield fingerOut(0.4);
  co_return 0;
}

// ---------------- 芸の小物 ----------------
void Game::drawHoop(bool front) {   // 横から見た輪（赤と白のしま）。右半分は金魚の手前、左半分は奥
  Canvas& c = *ctx; const real x = RN(hoopX), y = RN(hoopY); static const real RX = 8, RY = 23;
  for (int pass = 0; pass < 2; pass++) for (int i = 0; i < 72; i++) {
    real a = (i + 0.5) / 72 * JS_PI * 2; if ((cos(a) > 0) != front) continue;
    real px = RN(x + cos(a) * RX), py = RN(y + sin(a) * RY);
    if (!pass) { c.setFill(0x3c1e14); c.fillRect(px - 2, py - 2, 5, 5); } else { c.setFill((i / 6) & 1 ? 0xfff4e0 : 0xf0483a); c.fillRect(px - 1, py - 1, 3, 3); }
  }
}
void Game::drawBall() {   // ビーチボール（直径 9＋縁）。転がると、しまが回る
  Canvas& c = *ctx; static const uint32_t COL[3] = {0xff4a4a, 0xffd83a, 0x3a8aff}; const int cx = (int)RN(ballX), cy = (int)RN(ballY); const real sp = floor(ballX / 3) * 0.26;
  for (int y = -6; y <= 5; y++) for (int x = -6; x <= 5; x++) {
    real px = x + 0.5, py = y + 0.5, r2 = px * px + py * py; if (r2 > 5.7 * 5.7) continue;
    uint32_t col = 0x3c1e14;
    if (r2 <= 4.6 * 4.6) { int k = (int)floor(fmod((atan2(py, px * 1.2) + sp) / (JS_PI * 2) + 9, 1) * 6); col = r2 < 1.6 || (x <= -3 && x >= -3 && y == -3) || (k & 1) ? 0xffffff : COL[(k >> 1) % 3]; }
    c.setFill(col); c.fillRect(cx + x, cy + y, 1, 1);
  }
}

}  // namespace kingyo
