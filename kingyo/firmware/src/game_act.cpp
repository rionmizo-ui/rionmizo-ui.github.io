// game_act.cpp — main.js の演出（世話・しぐさ・死・札）。まだ移していない演出は、ふつうの形で代わりに流す
#include "game.h"
#include "audio.h"
#include "sprites.h"
#include "jsmath.h"
#include <algorithm>

namespace kingyo {

const Opts& EX(const char* spec);
static const real W = 160, WATER = 22, FLOOR = 212, EAT_Y = 30, CHASE_Y = 145, SAND_Y = 220;
static const real NAP_LEN = 6;   // うたた寝の長さ（この間にボタンで起こせる）
static inline real clampd(real v, real a, real b) { return v < a ? a : v > b ? b : v; }
static inline real ease(real p) { return p * p * (3 - 2 * p); }
static void sfx(const char* n) { audio.play(n); }

Co Game::tween(real dur, std::function<void(real)> f) {
  real t0 = T;
  co_yield Until([this, t0, dur, f] { real p = jmin(1.0, (T - t0) / dur); f(p); return p >= 1; });
  co_return 0;
}
Co Game::swimTo(real x, real y, real sp) {
  x = clampd(x, 22, 138); y = clampd(y, 32, FLOOR + 2);
  fish.free = true; fish.tx = x; fish.ty = y; fish.speed = sp; fish.turn = 6;
  co_yield Until([this, x, y] { return hypot(fish.x - x, fish.y - y) < 2.5; });
  fish.turn = 3;
  co_return 0;
}
Co Game::shake(real dur) {
  real t0 = T;
  co_yield Until([this, t0, dur] { fish.ox = jround(sin((T - t0) * 30) * 2); if (T - t0 >= dur) { fish.ox = 0; return true; } return false; });
  co_return 0;
}
Co Game::fingerTo(real x, real y, real dur) {
  if (!hasFinger) { hasFinger = true; finger = {x, -34}; }
  real x0 = finger.x, y0 = finger.y;
  co_yield tween(dur, [this, x0, y0, x, y](real p) { real e = ease(p); finger.x = x0 + (x - x0) * e; finger.y = y0 + (y - y0) * e; });
  co_return 0;
}
Co Game::fingerOut(real dur) {
  if (!hasFinger) co_return 0;
  co_yield fingerTo(finger.x, -40, dur);
  hasFinger = false;
  co_return 0;
}

// ---------------- 餌 ----------------
static const char* accPellet(CauseId a) {
  return a == C_POISON ? "poison" : a == C_FROZEN ? "ice" : a == C_FLOWER ? "seed" : a == C_BURNT ? "fire" : a == C_SHOCK ? "spark" : "normal";
}
void Game::dropBatch() {
  int pend = 0; for (auto& p : pellets) if (p.mine) pend++;
  FeedResult r = g->startFeed(pend);
  sfx("drop");
  int bad = r.accident >= 0 ? (int)(frand() * 3) : -1;
  real baseX = rnd(35, 125);
  auto batch = std::make_shared<Batch>(); batch->r = r;
  for (int i = 0; i < 3; i++) {
    bool gold = r.gold && i == 1;
    Pellet p{clampd(baseX + rnd(-16, 16), 28, 132), WATER - 6 - i * 8, rnd(13, 16), rnd(0, 6),
      i == bad ? accPellet(r.accident) : gold ? "gold" : "normal", i == bad, gold, 0, r.willEat, batch};
    p.ph0 = p.ph;
    pellets.push_back(p);
  }
  if (!r.willEat) {
    bool any = false; for (auto& p : pellets) if (p.mine) any = true;
    g->finishFeed(false, any);
    fish.shakeUntil = T + 1.4; hasThought = true; thought = {"angry", T + 1.4, false};
  }
}
// 粒は vector の中で動くので、番号ではなく「印」で探す
static Pellet* findPellet(std::vector<Pellet>& v, const Batch* b, real ph) {
  for (auto& p : v) if (p.batch.get() == b && p.ph0 == ph) return &p;
  return nullptr;
}

Co Game::actFeed() {
  if (!g->canFeed((int)pellets.size())) { sfx("nope"); co_yield shake(0.5); co_return 0; }
  feeding = true;
  dropBatch();
  for (;;) {
    std::vector<Pellet*> rem; for (auto& p : pellets) if (p.mine) rem.push_back(&p);
    if (rem.empty()) break;
    std::vector<Pellet*> ready; for (auto* p : rem) if (p->y >= EAT_Y) ready.push_back(p);
    auto dist = [&](Pellet* p) { return hypot(p->x - fish.x, p->y - fish.y); };
    Pellet* p0;
    if (!ready.empty()) { std::stable_sort(ready.begin(), ready.end(), [&](Pellet* a, Pellet* b) { return dist(a) < dist(b); }); p0 = ready[0]; }
    else { std::stable_sort(rem.begin(), rem.end(), [](Pellet* a, Pellet* b) { return b->y < a->y; }); p0 = rem[0]; }
    const Batch* key = p0->batch.get(); real kph = p0->ph0;
    fish.free = true; fish.speed = 42; fish.turn = 6;
    co_yield Until([this, key, kph] {
      Pellet* p = findPellet(pellets, key, kph);
      if (!p) return true;
      int d = p->x > fish.x ? 1 : -1;
      if (fabs(p->x - fish.x) > 6) fish.dir = d;
      if (p->y < EAT_Y) {
        for (auto& q : pellets) if (q.mine && &q != p && q.y >= EAT_Y) return true;
        fish.eyes = "normal"; fish.look = "up"; fish.speed = 34;
        fish.tx = clampd(p->x - d * 20, 25, 135); fish.ty = EAT_Y + 6;
        fish.mouth = (sin(T * 8) > 0) ? 1 : 0; fish.mouthS = nullptr;
        return false;
      }
      bool hurry = p->y < CHASE_Y;
      fish.eyes = hurry ? "wide" : "normal"; fish.look = nullptr; fish.speed = hurry ? 85 : 50; fish.turn = hurry ? 11 : 8;
      if (!p->t0) p->t0 = T;
      int side = p->x - 20 < 26 ? -1 : p->x + 20 > 134 ? 1 : d;
      if (fabs(fish.x - (p->x - side * 20)) < 10) fish.dir = side;
      real lead = p->y < FLOOR + 4 ? p->vy * (hurry ? 0.5 : 0.35) : 0;
      fish.tx = clampd(p->x - side * mouthDX(), 25, 135); fish.ty = clampd(p->y + lead - mouthDY(), 35, FLOOR + 2);
      real tol = T - p->t0 > 4 ? 12 : 7;
      if (T < fish.chewUntil) return false;
      if (T - p->t0 > 6) { p->x += (mouthX() - p->x) * 0.3; p->y += (mouthY() - p->y) * 0.3; }
      return fabs(mouthX() - p->x) < tol && fabs(mouthY() - p->y) < tol;
    });
    Pellet* pp = findPellet(pellets, key, kph);
    if (!pp || pp->y < EAT_Y) continue;
    if (useSpriteFish) {   // 当たった粒を唇の前に寄せて、口を開けた絵を一瞬見せてから食べる
      pp->x = mouthX(); pp->y = mouthY(); pp->vy = 0; pp->atMouth = true; fish.mouthS = "o";
      co_yield 0.07;
      pp = findPellet(pellets, key, kph);
      if (!pp) { fish.mouthS = nullptr; continue; }
    }
    Pellet p = *pp; pellets.erase(pellets.begin() + (pp - pellets.data()));
    fish.turn = 3; fish.look = nullptr;
    fish.mouthS = "o"; sfx("eat"); fish.sq = 1; fish.eatT = T;
    EatResult e = g->eatPellet();
    if (!p.left) p.batch->eaten++;
    co_yield 0.08; fish.mouthS = nullptr; fish.mouth = 0;
    fish.chewUntil = T + 0.5; setTimeoutT([] { sfx("mogu"); }, 0.05); setTimeoutT([this] { sfx("gulp"); fish.sq = 0.7; }, 0.5);
    if (p.bad) { feeding = false; co_yield 0.4; int r = co_yield suddenDeath(p.batch->r.accident); co_return r; }
    if (p.gold) {
      g->ateGold(); sfx("fanfare"); fish.sq = 1.2;
      pushText("きんのつぶ！ +2", fish.x, fish.y - 20, 1.6, 0xffd23a, true);
      for (int i = 0; i < 10; i++) { Fx f; f.k = FX_STAR; f.x = fish.x + rnd(-18, 18); f.y = fish.y + rnd(-10, 10); f.t = T + i * 0.05; f.d = 0.6; fx.push_back(f); }
    }
    if (p.batch->eaten == 3) {
      bool any = false; for (auto& q : pellets) if (q.mine) any = true;
      GaugeResult f = g->finishFeed(true, any); reward(f);
      if (f.okawari) { hasThought = true; thought = {"food", T + 10, false}; }
      fish.ex = EX("eyes=closed blush=true mark=heart"); sfx("pet");
      setTimeoutT([this] { if (fish.ex.is(F_mark, "heart")) fish.ex = Opts(); }, 0.9);
    }
    if (e.poop) {
      sfx("munch");
      co_yield tween(0.8, [this](real q) { fish.mouth = ((int)(q * 8)) % 2; fish.mouthS = nullptr; });
      fish.mouth = 0;
      poops.push_back({fish.x - fish.dir * 24, fish.y + 4, 8});
    }
    co_yield 0.05;
  }
  feeding = false;
  if (g->s.satiety >= SATIETY_MAX - 2) {
    fish.ex = EX("eyes=closed mouth=smile cheeks=true blush=true mark=heart sx=1.12 sy=1.05");
    co_yield 0.9;
  }
  fish.ex = Opts();
  co_return 0;
}

Co Game::suckedDeath() {   // 掃除機（掃除の事故）
  sfx("suck"); audio.duck(3);
  fish.free = false;
  if (artIndex("sucked") >= 0) {   // ユーザーの絵：上から管が来る → 前の版のように逃げようとする → 管の口に吸われて、そのまま消える
    fish.dir = fish.face;
    int s = artIndex("sucked"), n = artCount(s); real x0 = fish.x, y0 = fish.y, away = fish.x < 80 ? 1 : -1;
    fish.ex = Opts(); fish.rollF = INT_MIN; fish.ox = fish.oy = 0; fish.rot = 0; fish.turnP = 0; fish.dieK = -1;
    for (int m = 0; m < n; m++) {
      fish.artK = s; fish.artF = m;
      if (m >= 2 && m <= 5) {   // にげる：横へじたばた、でも引きもどされる
        real a = fish.x, b = x0 + away * (m - 1) * 5;
        co_yield tween(0.16, [this, a, b](real p) { fish.x = a + (b - a) * ease(p); fish.ox = jround(sin(T * 50) * 1.5); });
      } else if (m == 6) {
        real a = fish.x; sfx("suck");
        co_yield tween(0.2, [this, a, x0](real p) { fish.x = a + (x0 - a) * p * p; fish.ox = 0; });
      } else co_yield m < 2 ? 0.18 : 0.11;
      if (m >= 12 && m <= 16) fish.y = y0 - (m - 11) * 2;   // 管の口へ上がっていく
    }
    fish.ox = 0; fish.artK = -1; sfx("pop");
    for (int i = 0; i < 5; i++) bubbles.push_back({fish.x + rnd(-8, 8), fish.y + rnd(-6, 6), 1.0, rnd(-30, -14)});
  }
  else co_yield tween(1.2, [this](real p) { fish.y -= p * 2; fish.sx = 1 + p * 0.4; });
  fish.vis = false; hasWipes = true; wipes = {{80, 120, 200}}; wipeDirt = 0;
  int rr = co_yield deathSettle(C_SUCKED); co_return rr;
}
// ---------------- 掃除 ----------------
Co Game::actClean() {
  CleanResult r = g->startClean();
  int dirt0 = (int)g->s.dirt;
  if (r.accident == C_SUCKED) { int rr = co_yield suckedDeath(); co_return rr; }
  real spots[3][2] = {{rnd(35, 70), rnd(50, 90)}, {rnd(90, 130), rnd(90, 140)}, {rnd(40, 80), rnd(150, 190)}};
  hasBrush = true; brush = {175, 30, 0};
  wipeDirt = jmax(0, dirt0 - 1); hasWipes = r.effective; wipes.clear();
  sparkle = !r.effective && dirt0 == 0;
  for (int i = 0; i < 3; i++) {
    real sx = spots[i][0], sy = spots[i][1];
    real bx0 = brush.x, by0 = brush.y;
    fish.free = true; fish.speed = 35;
    fish.tx = clampd(sx < 80 ? sx + 60 : sx - 60, 25, 135); fish.ty = clampd(sy + rnd(-30, 30), 40, 200);
    co_yield tween(0.35, [this, bx0, by0, sx, sy](real p) { brush.x = bx0 + (sx - bx0) * ease(p); brush.y = by0 + (sy - by0) * ease(p); });
    if (r.accident == C_OVERPOLISHED && i == 2) {
      fish.free = false; real fx0 = fish.x, fy0 = fish.y;
      co_yield tween(0.4, [this, sx, sy, fx0, fy0](real p) { brush.x = sx + (fx0 - sx) * p; brush.y = sy + (fy0 - sy) * p; });
      co_yield tween(0.4, [this, fx0, fy0](real p) { brush.x = fx0 + p * 100; brush.y = fy0 - p * 100; });
      hasBrush = false; hasWipes = false;
      fish.dir = fish.face = -1; fish.turnP = 0; fish.opts = Opts(); fish.ex = Opts();
      for (int k = 0; k < 4; k++) setTimeoutT([] { sfx("brush"); }, 0.3 + k * 0.5);
      if (artIndex("overpolished") >= 0) co_yield artTo("overpolished", 1.3);   // ユーザーの絵：スポンジでこすられて真っ白に
      else {
        fish.asset = "overpolished";
        co_yield tween(3.0, [this](real p) { fish.assetFrame = jmin(5.0, p * 6); });
        fish.assetFrame = NAN;
      }
      sfx("death");
      int rr = co_yield suddenDeath(C_OVERPOLISHED, true); co_return rr;
    }
    size_t wi = wipes.size(); if (hasWipes) wipes.push_back({sx, sy, 0});
    for (int k = 0; k < 3; k++) {
      sfx("brush");
      co_yield tween(0.2, [this, k, wi](real p) { brush.a = sin(p * JS_PI * 2) * 7; if (hasWipes && wi < wipes.size()) wipes[wi].r = jmax(wipes[wi].r, (k * 0.2 + p * 0.2) / 0.6 * 30); });
    }
    brush.a = 0;
  }
  real bx0 = brush.x, by0 = brush.y;
  co_yield tween(0.4, [this, bx0, by0](real p) { brush.x = bx0 + (180 - bx0) * p; brush.y = by0 + (20 - by0) * p; });
  hasBrush = false;
  reward(g->finishClean());
  hasWipes = false; wipes.clear(); sparkle = false;
  if (r.effective) {
    if (poops.size() > 2) poops.resize(poops.size() - 2); else poops.clear();
    sparkle = true; sfx("fanfare");
    fish.ex = dirt0 >= 3 ? EX("eyes=sparkle mouth=grin blush=true mark=note") : EX("eyes=sparkle mouth=grin blush=false mark=note");
    real sx0 = fish.x < 80 ? 125 : 35;
    co_yield swimTo(sx0, clampd(fish.y + rnd(-30, 30), 50, 190), 85);
    co_yield swimTo(80, clampd(fish.y, 60, 180), 70);
    sparkle = false; fish.ex = Opts();
  } else {
    fish.ex = EX("eyes=side brows=down mouth=wavy mark=?"); co_yield 0.8; fish.ex = Opts();
  }
  co_return 0;
}

// ---------------- ふれあい ----------------
Co Game::actTouch() {
  TouchResult r = g->startTouch();
  if (r.refused) {
    fish.free = true; fish.tx = fish.x; fish.ty = fish.y;
    co_yield fingerTo(clampd(fish.x + fish.dir * 26, 28, 132), clampd(fish.y - 6, 30, 200), 0.6);
    sfx("nope"); fish.sq = 0.9; fish.dir = -fish.dir;
    fish.ex = EX("eyes=annoyed brows=angry mouth=pout mark=anger");
    co_yield swimTo(clampd(fish.x + fish.dir * 34, 30, 130), fish.y, 55);
    co_yield tween(0.5, [this](real p) { finger.x += sin(p * 20) * 0.6; });
    co_yield fingerOut(0.6);
    co_yield 0.3; fish.ex = Opts();
    g->finishTouch(); co_return 0;
  }
  if (r.hungry || r.reaction < 0) {
    co_yield fingerTo(clampd(fish.x, 30, 130), clampd(fish.y - 14, 26, 200), 0.6);
    hasThought = true; thought = {"food", T + 2.5, false}; fish.ex = EX("eyes=teary brows=worried mouth=pout");
    co_yield shake(0.8); co_yield fingerOut(); fish.ex = Opts(); co_return 0;
  }
  // TODO: 反応ごとの演出（いまは どれも「なでなで」）
  co_yield swimTo(80, 80, 45); fish.dir = fish.face;
  if (r.accident >= 0) {
    fish.free = false;
    int rr = co_yield suddenDeath(r.accident); co_return rr;
  }
  fish.free = false;
  co_yield fingerTo(80, 66, 0.6);
  fish.ex = EX("eyes=closed mouth=smile blush=true mark=heart");
  for (int k = 0; k < 3; k++) {
    sfx("pet"); fish.sq = 0.4;
    co_yield tween(0.5, [this](real p) { finger.x = 80 + sin(p * JS_PI * 2) * 9; finger.y = 66 + fabs(sin(p * JS_PI * 2)) * 1; fish.oy = jround(sin(p * JS_PI * 2) * 1); });
  }
  fish.oy = 0;
  co_yield fingerOut();
  fish.free = true;
  reward(g->finishTouch());
  fish.ex = Opts();
  co_return 0;
}

// ---------------- 網 ----------------
Co Game::actNet() {
  NetResult r = g->net();
  real tx = clampd(fish.x, 30, 130), ty = clampd(fish.y, 30, FLOOR);
  hasNet = true; net = NetObj{tx + 34, -34, -0.35, 0.3, 1, false, false};
  sfx("net");
  co_yield tween(0.7, [this, tx, ty](real p) { real e = ease(p); net.x = tx + 34 * (1 - e); net.y = -34 + (ty + 16 + 34) * e; net.tilt = -0.35 * (1 - e); });
  net.wet = true;
  if (r.caught) {
    fish.free = false; fish.eyes = "dizzy";
    bool caught = false;   // 2026-12-21: すくわれたら、あわててじたばた（前は目を回してじっとしていた）
    co_yield tween(0.35, [this, ty, &caught](real p) {
      net.y = ty + 16 - 12 * ease(p);
      if (!caught && p > 0.45) { caught = true; fish.inNet = true; sfx("splash"); }
      if (caught) { fish.x = net.x + 2 + sin(T * 18) * 1.2; fish.y = net.y + 14; net.sag = 1; }
    });
    fish.eyes = "normal"; fish.ex = EX("eyes=surprised mouth=o sweat=true mark=!"); fish.surpT = T;
    pushText("じたばた", net.x, net.y - 4, 1.4, 0xffffff);
    for (int k = 0; k < 6; k++) {
      fish.dir = fish.face = k % 2 ? 1 : -1; fish.turnP = 0;
      if (k % 2 == 0) { sfx("splash"); for (int i = 0; i < 3; i++) { Fx f; f.k = FX_DROP; f.x = net.x + rnd(-10, 10); f.y = net.y + 8; f.vx = rnd(-30, 30); f.vy = rnd(-50, -25); f.t = T; f.d = 0.4; fx.push_back(f); } }
      co_yield tween(0.16, [this, k](real p) { fish.x = net.x + 2 + sin(p * JS_PI * 2) * 3; fish.y = net.y + 14 - sin(p * JS_PI) * (k % 2 ? 3 : 5); fish.rot = sin(p * JS_PI * 2) * 0.3; net.tilt = sin(p * JS_PI * 2) * 0.1; });
    }
    fish.rot = 0; fish.ex = EX("eyes=teary mouth=wavy sweat=true");
    co_yield 0.15;
    real y0 = net.y;
    co_yield tween(1.0, [this, y0](real p) {
      real e = p * p; net.y = y0 + (-60 - y0) * e; net.tilt = 0.25 * e;
      if (net.y < WATER) net.drip = true;
      if (fish.inNet) { fish.x = net.x + 2 + sin(T * 22) * 2; fish.y = net.y + 14 - fabs(sin(T * 14)) * 2; int dd = sin(T * 9) > 0 ? 1 : -1; fish.dir = fish.face = dd; }
    });
    fish.ex = Opts();
    fish.inNet = false; hasNet = false;
    fish.vis = false;
    g->die(C_NETTED); causeId = C_NETTED; mode = M_DEAD;
    sfx("death"); co_yield 0.6;
    showCard(C_NETTED); co_return 1;
  }
  fish.free = true; fish.speed = 95; fish.turn = 8; fish.tx = clampd(fish.x + rnd(-45, 45), 25, 135); fish.ty = 200; fish.sq = 1;
  fish.ex = EX("eyes=surprised mouth=o"); co_yield 0.15;
  co_yield tween(0.35, [this, ty](real p) { net.y = ty + 16 - 12 * ease(p); });
  sfx("nope");
  co_yield 0.25;
  real y0 = net.y;
  co_yield tween(1.0, [this, y0](real p) { real e = p * p; net.y = y0 + (-60 - y0) * e; net.tilt = 0.25 * e; if (net.y < WATER) net.drip = true; });
  hasNet = false;
  fish.ex = Opts(); fish.speed = 25;
  if (r.smug) { fish.smugUntil = T + 2.2; sfx("smug"); co_yield 1; }
  co_return 0;
}

// ---------------- 途中死（main.js 2294〜2378行：dieTo・DEATH_ANIM、1900行 gestDeath・GDEATH） ----------------
// 死に際のコマを0から最後のポーズまで送る（溜めの3コマはゆっくり）
Co Game::dieTo(CauseId id, real slow) {
  if (artIndex(CAUSES[id].id) >= 0) { int r = co_yield artTo(CAUSES[id].id, slow); co_return r; }   // ユーザーの絵があればそちら
  int k = dieSeqIndex(CAUSES[id].id);
  if (k < 0 || !fish.vis) co_return 0;
  fish.ex = Opts(); fish.rollF = INT_MIN; fish.ox = fish.oy = 0; fish.rot = 0; fish.turnP = 0;
  int sub = dieSub(k), hold = dieHold(k);
  for (int f = 0; f <= hold; f++) {
    fish.dieK = k; fish.dieF = f;
    co_yield ((f / sub) < 3 ? 0.2 : 0.125) / sub * slow;
  }
  fish.dieK = -1;
  co_return 0;
}
// ユーザーの絵のコマ：はじめの 2 コマ（まだふつうの金魚）は少し長め、あとは 1 コマ 0.11 秒
Co Game::artTo(const char* key, real slow) {
  int s = artIndex(key);
  if (s < 0 || !fish.vis) co_return 0;
  fish.ex = Opts(); fish.rollF = INT_MIN; fish.ox = fish.oy = 0; fish.rot = 0; fish.turnP = 0; fish.dieK = -1;
  int n = artCount(s);
  for (int m = 0; m < n; m++) {
    fish.artK = s; fish.artF = m;
    co_yield (m < 2 ? 0.18 : 0.11) * slow;
  }
  fish.artK = -1;
  co_return 0;
}
void Game::artAt(const char* key, real p) {
  int s = artIndex(key); if (s < 0) return;
  int n = artCount(s);
  fish.ex = Opts(); fish.rollF = INT_MIN; fish.dieK = -1; fish.artK = s; fish.artF = std::max(0, std::min(n - 1, (int)floor(p * n)));
}
void Game::dieAt(CauseId id, real p) {
  int k = dieSeqIndex(CAUSES[id].id); if (k < 0) return;
  int hold = dieHold(k);
  fish.ex = Opts(); fish.rollF = INT_MIN; fish.dieK = k; fish.dieF = std::max(0, std::min(hold, (int)floor(p * (hold + 1))));
}
static Fx mkFx(FxK k, real x, real y, real t, real d) { Fx f; f.k = k; f.x = x; f.y = y; f.t = t; f.d = d; return f; }
// 死んだあとの見た目（DEATH_LOOK）
static void deathLook(FishSt& fish, CauseId id) {
  fish.opts = Opts(); fish.opts.set(F_variant, CAUSES[id].id);
  switch (id) {
    case C_POISON: fish.opts.parse("flip=true palette=poison"); break;
    case C_FROZEN: fish.opts.parse("frozen=true"); break;
    case C_FLOWER: fish.opts.parse("flower=true"); break;
    case C_BURNT: fish.opts.parse("burnt=true"); break;
    case C_SHOCK: fish.opts.parse("flip=true spark=true"); break;
    case C_OVERPOLISHED: fish.opts.parse("white=true flip=true"); break;
    default: fish.opts.setb(F_flip, true); break;
  }
}
Co Game::suddenDeath(CauseId id, bool already) {
  mode = M_DEAD; audio.setSong(nullptr); queued = -1;
  fish.free = false; fish.vx = fish.vy = 0;
  switch (id) {
    case C_INSTANT:   // ぽちゃん→きょとん→裏返る→ぷくっと泡
      fish.ex = EX("eyes=normal mouth=smile"); co_yield 0.35;
      fish.blinkUntil = T + 0.15; co_yield 0.3;
      setTimeoutT([] { sfx("death"); }, 0.85);
      co_yield dieTo(id);
      fish.opts = Opts(); fish.opts.parse("variant=instant flip=true"); fish.eyes = "x";
      bubbles.push_back({mouthX(), fish.y, 3, -12}); sfx("bubble");
      break;
    case C_POISON:    // ごっくん→色がじわじわ変わる→ぶるぶる→ドクロ→裏返る
      sfx("gulp");
      setTimeoutT([this] { for (int i = 0; i < 6; i++) fx.push_back(mkFx(FX_SKULL, fish.x + rnd(-10, 10), fish.y - 10, T + i * 0.12, 1.2)); sfx("death"); }, 1.475);
      co_yield dieTo(id);
      fish.opts = Opts(); fish.opts.parse("variant=poison flip=true palette=poison fumes=true"); fish.eyes = "x";
      break;
    case C_FROZEN:    // ぶるぶる震え、霜がまとわりついて、ピキーン
      sfx("blink");
      for (int i = 0; i < 10; i++) fx.push_back(mkFx(FX_FROST, fish.x + rnd(-20, 20), fish.y + rnd(-10, 10), T + i * 0.08, 0.6));
      setTimeoutT([this] { fx.push_back(mkFx(FX_FLASH, 0, 0, T, 0.12)); sfx("pop"); audio.tone(2400, 0.4, W_SINE, 0.2, 0, 0.5); }, 1.475);
      co_yield dieTo(id);
      fish.opts = Opts(); fish.opts.parse("variant=frozen frozen=true"); fish.eyes = "wide"; fish.sq = 1.2;
      co_yield 0.4;
      break;
    case C_FLOWER:    // ほっぺの中で芽が出て、頭から花が咲く
      // 2026-12-22：花が生える前に、もぐもぐ（食べた種が口の中で芽を出す）
      sfx("munch"); fish.ex = EX("cheeks=true");
      co_yield tween(0.9, [this](real q) { fish.mouth = ((int)(q * 9)) % 2; fish.mouthS = nullptr; fish.sy = 1 + (((int)(q * 9)) % 2) * 0.05; });
      fish.mouth = 0; fish.sy = 1; fish.ex = Opts();
      sfx("gulp");
      for (int k = 0; k < 4; k++) setTimeoutT([] { sfx("blink"); }, 0.6 + k * 0.25);
      setTimeoutT([this] { for (int i = 0; i < 8; i++) { Fx f = mkFx(FX_PETAL, fish.x + rnd(-6, 6), fish.y - 16, T + i * 0.08, 1.6); f.vx = rnd(-14, 14); fx.push_back(f); } sfx("pet"); }, 1.475);
      co_yield dieTo(id);
      fish.eyes = "x"; fish.opts = Opts(); fish.opts.parse("variant=flower flower=true");
      break;
    case C_BURNT: {   // ほっぺが真っ赤→湯気→火を吹いて反動で後ろへ→黒焦げ
      sfx("gulp");
      for (int i = 0; i < 6; i++) fx.push_back(mkFx(FX_STEAM, fish.x - fish.face * 6, fish.y - 14, T + 0.3 + i * 0.1, 0.8));
      if (artIndex("burnt") >= 0) {   // 2026-12-22：前の版の「ふつう→赤くなって湯気」→ 絵の「火をふく→茶色のこげ→黒い炭」
        int k = dieSeqIndex("burnt"), sub = k >= 0 ? dieSub(k) : 1;
        fish.ex = Opts(); fish.rollF = INT_MIN; fish.ox = fish.oy = 0; fish.rot = 0; fish.turnP = 0;
        for (int f = 0; k >= 0 && f <= 17; f++) { fish.dieK = k; fish.dieF = f; co_yield ((f / sub) < 3 ? 0.2 : 0.125) / sub; }
        fish.dieK = -1; sfx("zap");
        co_yield artTo("burnt");
      } else {
        setTimeoutT([this] { sfx("zap"); Fx f = mkFx(FX_FIRE, mouthX(), mouthY(), T, 1.0); f.dir = fish.face; fx.push_back(f); }, 0.975);
        co_yield dieTo(id);
      }
      fish.opts = Opts(); fish.opts.parse("variant=burnt burnt=true smoke=true"); fish.eyes = "x"; sfx("death");
      real x0 = fish.x; co_yield tween(0.4, [this, x0](real p) { fish.x = x0 - fish.face * 12 * ease(p); });
      break; }
    case C_SHOCK:     // ビリビリ：骨が透けて点滅、画面もピカピカ
      sfx("zap");
      for (real tt : {0.725, 0.8, 0.975, 1.05}) setTimeoutT([this] { fx.push_back(mkFx(FX_FLASH, 0, 0, T, 0.04)); sfx("zap"); }, tt);
      co_yield dieTo(id);
      fish.opts = Opts(); fish.opts.parse("variant=shock flip=true spark=true smoke=true"); fish.eyes = "x"; sfx("death");
      break;
    case C_OVERPOLISHED:   // 真っ白になったら、ピカーッ
      for (int i = 0; i < 10; i++) fx.push_back(mkFx(FX_STAR, fish.x + rnd(-20, 20), fish.y + rnd(-12, 12), T + i * 0.06, 0.5));
      pushText("ピカーッ", 80, jmax(40.0, fish.y - 30), 1.4, 0xfff27a, true); fx.push_back(mkFx(FX_FLASH, 0, 0, T, 0.1)); audio.tone(2200, 0.5, W_SINE, 0.15, 0, 1.2);
      if (!already) deathLook(fish, id);
      co_yield 1.0; fish.eyes = "x";
      break;
    case C_DIZZY:
      co_yield dieTo(id); fish.eyes = "x"; fish.opts = Opts(); fish.opts.parse("variant=dizzy flip=true");
      for (int i = 0; i < 6; i++) fx.push_back(mkFx(FX_STAR, fish.x + cos(i * 1.05) * 18, fish.y - 4 + sin(i * 1.05) * 10, T + i * 0.12, 0.9));   // 目が回った星（絵の星は小さいと黒い点になるので、こちらで出す）
      break;
    case C_BUBBLEGONE: {   // 2026-12-21: 体がぷくぷく泡になってほどけ、消える
      if (artIndex("bubblegone") >= 0) {   // ユーザーの絵：泡に包まれ→はじけて目だけ→目が砂に落ちる。落ちるコマで砂まで下りる
        int s = artIndex("bubblegone"), n = artCount(s); real y0 = fish.y, y1 = SAND_Y + 1 - artBot(s) * artStageScale(stageNow());
        fish.ex = Opts(); fish.rot = 0; fish.turnP = 0;
        for (int m = 0; m < n; m++) {
          fish.artK = s; fish.artF = m;
          // 2026-12-22: 前の版と組み合わせる。泡の玉の中で、体がぷくぷく泡になってほどけていく（泡がだんだんふえる）→ はじけて目だけ
          if (m >= 8 && m <= 15) {
            if (m == 8) pushText("ぷくぷく…", fish.x, jmax(40.0, y0 - 30), 1.6, 0xffffff);
            if (m % 2) sfx("bubble");
            co_yield tween(0.26, [this, m, y0](real) {
              real q = (m - 7) / 8.0; if (frand() < 0.25 + q * 0.6) bubbles.push_back({fish.x + rnd(-14, 14), fish.y + rnd(-10, 6), (real)(1 + (int)(frand() * 3)), rnd(-40, -16)});
              fish.oy = jround(sin(T * 7) * 1.5); fish.ox = jround(sin(T * (10 + 20 * q)) * (0.6 + q));
            });
            fish.ox = fish.oy = 0;
            continue;
          }
          if (m == 16) { sfx("pop"); for (int i = 0; i < 22; i++) bubbles.push_back({fish.x + rnd(-16, 16), fish.y + rnd(-13, 13), (real)(1 + (int)(frand() * 3)), rnd(-44, -14)}); co_yield 0.1; }
          if (m == 17) co_yield 0.25;
          if (m >= 17 && m <= 20) { real a = fish.y, b = y0 + (y1 - y0) * (m - 16) / 4.0; co_yield tween(0.14, [this, a, b](real p) { fish.y = a + (b - a) * p * p; }); }
          else co_yield m < 2 ? 0.18 : 0.11;
          if (m == 20) { sfx("koton"); sandPuff(fish.x, SAND_Y, 6); }
        }
        fish.artK = -1; fish.opts = Opts(); fish.opts.parse("variant=bubblegone");
        int r = co_yield deathSettle(id, true); co_return r;
      }
      co_yield dieTo(id);
      fish.opts = Opts(); fish.opts.parse("variant=bubblegone bubbly=true"); fish.eyes = "x"; sfx("bubble");
      real x0 = fish.x, y0 = fish.y;
      co_yield tween(2.2, [this, x0, y0](real p) {
        real s = 1 - 0.92 * p;   // 体は泡に変わったぶんだけ小さくなる
        fish.opts.set(F_scale, s);
        fish.y = y0 - 10 * p; fish.x = x0 + sin(p * 12) * 1.5;
        int n = frand() < 0.7 ? 1 : 2;
        for (int i = 0; i < n; i++) bubbles.push_back({fish.x + rnd(-15, 15) * s, fish.y + rnd(-9, 9) * s, (real)(1 + (int)(frand() * 3)), rnd(-40, -16)});
        if (frand() < 0.08) sfx("bubble");
      });
      fish.vis = false;
      for (int i = 0; i < 8; i++) bubbles.push_back({fish.x + rnd(-4, 4), fish.y + rnd(-4, 4), (real)(1 + (int)(frand() * 2)), rnd(-30, -14)});
      pushText("ぷくぷく…", x0, jmax(40.0, y0 - 30), 1.4, 0xffffff);
      break; }
    case C_FLOATAWAY:   // ユーザーの絵：ぷくーっとまん丸→ひもが出る→ふわふわ上へ、水面をぬけて空へ
      if (artIndex("floataway") >= 0) {
        // 2026-12-22: 動きを足す。ふーっ・ふーっと 4 回に分けてふくらむ（ふくらむたびに、ぽよん）→ 水面でぽよんぽよん → すぽっとぬけて空へ
        int s = artIndex("floataway"), n = artCount(s); real bs = fish.y, bt = jmax(bs, 96.0);   // 水面の近くなら、息をすいながら少しさがる
        fish.ex = Opts(); fish.rollF = INT_MIN; fish.ox = fish.oy = 0; fish.rot = 0; fish.turnP = 0; fish.dieK = -1;
        for (int m = 0; m < n; m++) {
          fish.artK = s; fish.artF = m; real by = bs + (bt - bs) * ease(jmin(1.0, m / 7.0));
          bool puff = m >= 2 && m <= 18 && m % 4 == 2;
          if (puff) { sfx("grow"); if (m < 16) pushText(m < 8 ? "ぷくっ" : "ぷくーっ", fish.x + (m % 8 == 2 ? -18 : 18), fish.y - 28, 0.7, 0xffffff); }
          real lift = jmax(0.0, m - 8.0) * 1.2, k = m % 4;
          co_yield tween(m < 2 ? 0.18 : 0.12, [this, m, by, lift, k](real p) {
            fish.oy = m >= 2 ? jround(sin((k - 2 + p) * JS_PI) * 2.5) : 0; fish.y = by - lift - 1.2 * p * (m > 8);
            fish.rot = m > 10 ? sin(T * 5) * 0.06 : 0;
          });
        }
        fish.artK = -1; fish.oy = 0;
        fish.opts = Opts(); fish.opts.parse("variant=floataway");
        real x0 = fish.x, y0 = fish.y, ys = WATER + 14; sfx("blink"); balloon = true;
        co_yield tween(2.2, [this, x0, y0, ys](real p) { fish.y = y0 + (ys - y0) * ease(p); fish.x = x0 + sin(p * 8) * 9; fish.rot = sin(p * 8 + 0.9) * 0.16; if (frand() < 0.08) bubbles.push_back({fish.x + rnd(-8, 8), fish.y + 14, 1, -14}); });
        { real xb = fish.x;
          for (int k = 0; k < 2; k++) {   // 水面につかえて、ぽよん
            sfx("pet"); splashAt(fish.x, 10); pushText("ぽよん", xb + (k ? 26 : -26), WATER + 6, 0.6, 0xffffff);
            co_yield tween(0.55, [this, ys, k](real p) { fish.y = ys + sin(p * JS_PI) * (9 - k * 3); fish.rot = sin(p * JS_PI * 2) * (k ? -0.14 : 0.14); });
          }
          sfx("splash"); splashAt(fish.x, 40); splash(fish.x, WATER);
          co_yield tween(2.0, [this, xb, ys](real p) { fish.y = ys + (-74 - ys) * (0.35 * p + 0.65 * p * p); fish.x = xb + sin(p * 8) * 10 * p; fish.rot = sin(p * 8 + 0.9) * 0.16 * p; });
        }
        balloon = false;
        fish.rot = 0; fish.vis = false; sfx("pop");
        pushText("ふわ〜…", x0, 40, 1.4, 0xffffff);
        int r = co_yield deathSettle(id); co_return r;
      }
      if (!already) { co_yield dieTo(id); sfx("death"); }
      fish.eyes = "x"; deathLook(fish, id);
      break;
    case C_SUCKED: { int r = co_yield suckedDeath(); co_return r; }
    case C_STUCK: case C_KNOTTED: case C_FLAT: case C_NOWAKE: {
      int r = co_yield gestureDeath(id, 0); co_return r; }
    case C_JUMPOUT: {   // 2026-12-21: 芸「ロケット」ではしゃぎすぎ。ぴょん、ぴょんと水面で跳ねて、3 回目で水槽の外へ（前は地震イベント）
      int side = fish.x < 80 ? -1 : 1;
      fish.dir = fish.face = side; fish.turnP = 0;
      fish.ex = EX("eyes=sparkle mouth=grin blush=true"); sfx("boing");
      real y0 = fish.y, ys = WATER + 10;
      co_yield tween(0.5, [this, y0, ys](real p) { fish.y = y0 + (ys - y0) * ease(p); });
      for (int k = 0; k < 2; k++) {   // ぴょん、ぴょん（2 回目のほうが高い）
        real hgt = 18 + k * 8, xa = fish.x, d = 0.55 + k * 0.1;
        splash(fish.x, WATER); sfx("jump");
        pushText("ぴょん", clampd(fish.x + side * 10, 20, 140), WATER - 18 - k * 8, 0.8, 0xffffff);
        co_yield tween(d, [this, ys, hgt, xa, side](real p) { fish.y = ys - hgt * sin(p * JS_PI); fish.x = xa + side * 8 * p; fish.rot = side * (p - 0.5) * 0.6; });
        fish.rot = 0; splash(fish.x, WATER); sfx("splash"); fish.sq = 1.3;
        co_yield 0.2;
      }
      fish.ex = EX("eyes=surprised mouth=o sweat=true");   // 3 回目：勢いあまって縁を越える（もとの地震と同じ飛び方）
      real x1 = fish.x, y1 = fish.y;
      splash(fish.x, WATER); sfx("jump");
      co_yield tween(1.4, [this, x1, y1, side](real p) {
        real q = jmax(0.0, p - 0.62);
        fish.x = x1 + side * 100 * p; fish.y = y1 + (-10 - y1) * sin(jmin(1.0, p * 1.6) * JS_PI / 2) + 120 * q * q;
        fish.rot = side * p * JS_PI * 2;
      });
      fish.rot = 0; fish.vis = false; co_yield 0.3; sfx("koton");   // 外の床に落ちた音（死に際のコマは画面の外なので送らない）
      pushText("ぽちゃん…", side < 0 ? 24 : 136, 40, 1.4, 0xffffff);
      int r = co_yield deathSettle(id); co_return r; }
    default:
      if (!already) { co_yield dieTo(id); sfx("death"); }
      fish.eyes = "x"; deathLook(fish, id);
      break;
  }
  int r = co_yield deathSettle(id); co_return r;
}
// しぐさ中の突然死（GDEATH）
Co Game::gestureDeath(CauseId id, int side) {
  fish.ex = Opts(); fish.rot = 0; fish.oy = 0; fish.ox = 0;
  busy = true; queued = -1; fish.cruise = false; fish.free = false;
  mode = M_DEAD; audio.setSong(nullptr);
  switch (id) {
    case C_STUCK: {   // 勢いあまってガラスに刺さる
      if (!side) side = fish.x < 80 ? -1 : 1;
      sfx("bonk"); sfx("zap"); fish.dir = fish.face = side; fish.turnP = 0;
      hasCrack = true; crackX = side < 0 ? 17 : 143; crackY = jround(fish.y); crackSize = 16;
      fish.x = side < 0 ? 30 : 130;
      co_yield dieTo(id);
      fish.opts = Opts(); fish.opts.parse("variant=stuck stuck=true"); fish.eyes = "x";
      fx.push_back(mkFx(FX_STAR, crackX, crackY, T, 0.8));
      co_yield 0.8;
      int r = co_yield deathSettle(id, true); co_return r; }
    case C_KNOTTED: {   // しっぽを追いすぎて結んじゃう
      sfx("spin"); fish.free = false;
      co_yield tween(0.6, [this](real p) { fish.rot = fish.face * p * JS_PI * 4; });
      fish.rot = 0; sfx("koton"); fish.sq = 1.2;
      co_yield dieTo(id);
      fish.opts = Opts(); fish.opts.parse("variant=knotted knot=true"); fish.eyes = "x";
      co_yield 0.8;
      int r = co_yield deathSettle(id); co_return r; }
    case C_FLAT: {   // くしゃみの反動でガラスにぺたん
      int sd = -fish.face; real wx = sd < 0 ? 26 : 134, x0 = fish.x;
      co_yield tween(0.22, [this, x0, wx](real p) { fish.x = x0 + (wx - x0) * p * p; });
      sfx("bonk"); sfx("splash"); fish.sq = 0;
      // 2026-12-21: つぶれる途中が分かるように、ガラスに押しつけられて 3 段で薄くなる（横に縮んで縦にのびる）
      fish.eyes = "x"; fish.mouthS = "o";
      static const real SX[3] = {0.75, 0.55, 0.35};
      for (int k = 0; k < 3; k++) {
        fish.ex.set(F_sx, SX[k]).set(F_sy, 1 + (1 - SX[k]) * 0.35);
        fish.x = wx - sd * 14 * (1 - SX[k]);   // 体のはしはガラスについたまま
        sfx(k < 2 ? "bonk" : "pu"); fish.shakeUntil = T + 0.12;
        co_yield 0.35;
      }
      co_yield 0.3;
      fish.opts = Opts(); fish.opts.parse("variant=flat flat=true"); fish.eyes = "x";   // ぺらぺらの姿：薄いまま「ぺらっ」と広がる
      pushText("ぺらっ", fish.x - sd * 16, fish.y - 22, 1.0, 0xffffff); sfx("blink");
      co_yield tween(0.45, [this](real p) { real s = 0.35 + 0.65 * ease(p); fish.ex.set(F_sx, s).set(F_sy, 1.2 - 0.2 * p); });
      fish.ex = Opts();
      co_yield 0.4;
      // ガラスからはがれて、紙のようにひらひら揺れながら落ちる
      fish.mouthS = nullptr;
      real y0 = fish.y, x1 = fish.x - sd * 4;
      sfx("blink");
      co_yield tween(3.2, [this, y0, x1, sd](real p) {
        fish.y = y0 + 60 * p; fish.x = x1 - sd * (10 * p) + sin(p * JS_PI * 4) * 8;
        fish.rot = sin(p * JS_PI * 4) * 0.35;
      });
      fish.rot = 0;
      int r = co_yield deathSettle(id, true); co_return r; }
    case C_NOWAKE: {   // うたた寝のまま、魂が抜ける
      co_yield dieTo(id, 1.2);
      fish.eyes = "closed"; fish.opts = Opts(); fish.opts.parse("variant=nowake soul=false");
      co_yield 0.6; sfx("yawn");
      if (artIndex("nowake") >= 0) { int r = co_yield deathSettle(id, true); co_return r; }   // ユーザーの絵は魂が抜ける所までコマにある
      hasSoul = true; soulX = fish.x; soulY = fish.y - 6;
      real x0 = soulX, y0 = soulY;
      co_yield tween(3.5, [this, x0, y0](real p) { soulY = y0 + (-30 - y0) * p; soulX = x0 + sin(p * 8) * 6; });
      hasSoul = false;
      int r = co_yield deathSettle(id, true); co_return r; }
    default: { int r = co_yield suddenDeath(id); co_return r; }
  }
}
Co Game::deathSettle(CauseId id, bool stay) {
  feeding = false; mode = M_DEAD; audio.setSong(nullptr); queued = -1; causeId = id;
  if (id != C_NETTED) g->die(id);
  const Cause& c = CAUSES[id];
  if (fish.vis && stay) {
    co_yield 0.8;
  } else if (fish.vis) {
    if (id != C_DIZZY && id != C_OVERPOLISHED && !fish.opts.b(F_frozen) && !fish.opts.b(F_burnt) && !fish.opts.b(F_zen)) fish.eyes = "x";
    bubbles.push_back({fish.x, fish.y - 6, 2, -10});
    bool sink = c.fl == SINK; real ty = sink ? SAND_Y - (id == C_METEOR ? 5 : 10) : WATER + 10;
    { int as = fish.opts.b(F_variant) ? artIndex(fish.opts.str(F_variant)) : -1;   // ユーザーの絵：姿の上が水面に、下が砂につく高さ
      if (as >= 0) { real k = artStageScale(stageNow()); ty = sink ? SAND_Y + 1 - artBot(as) * k : WATER + 1 - artTop(as) * k; } }
    real y0 = fish.y, x0 = fish.x, r0 = fish.rot;
    co_yield tween(sink ? 2.0 : 2.6, [this, y0, x0, r0, ty, sink](real p) { fish.y = y0 + (ty - y0) * (sink ? p * p : ease(p)); fish.x = x0 + sin(p * 5) * 4 * (1 - p * 0.5); fish.rot = r0 + sin(p * 4) * 0.12; });
    fish.rot = 0;
    if (sink) { sfx("koton"); fish.sq = 1.2; sandPuff(fish.x, SAND_Y, 10); co_yield tween(0.4, [this](real p) { fish.oy = -jround(sin(p * JS_PI) * 4); }); fish.oy = 0; }
    else { splashAt(fish.x, 12); for (int k = 0; k < 2; k++) co_yield tween(0.5, [this](real p) { fish.oy = jround(sin(p * JS_PI * 2) * 1.5); }); fish.oy = 0; }
  } else {
    co_yield 1.0;
  }
  netReady = true;
  if (netQueued) { netQueued = false; collect(); }
  co_return 1;
}
void Game::collect() { netReady = false; startTask(collectTask()); }
Co Game::collectTask() {
  if (fish.vis) {
    if (fish.y < WATER + 4) fish.y = WATER + 6;
    real tx = clampd(fish.x, 30, 130), ty = clampd(fish.y, 30, FLOOR);
    hasNet = true; net = NetObj{tx + 34, -34, -0.35, 0.3, 1, false, false};
    sfx("net");
    co_yield tween(0.7, [this, tx, ty](real p) { real e = ease(p); net.x = tx + 34 * (1 - e); net.y = -34 + (ty + 16 + 34) * e; net.tilt = -0.35 * (1 - e); });
    net.wet = true;
    bool caught = false;
    co_yield tween(0.35, [this, ty, &caught](real p) {
      net.y = ty + 16 - 12 * ease(p);
      if (!caught && p > 0.45) { caught = true; fish.inNet = true; sfx("splash"); }
      if (caught) { fish.x = net.x + 2 + sin(T * 18) * 1.2; fish.y = net.y + 14; net.sag = 1; }
    });
    co_yield 0.25;
    real y0 = net.y;
    co_yield tween(1.0, [this, y0](real p) {
      real e = p * p; net.y = y0 + (-60 - y0) * e; net.tilt = 0.25 * e;
      if (net.y < WATER) net.drip = true;
      if (fish.inNet) { fish.x = net.x + 2 + sin(T * 10) * 1; fish.y = net.y + 14; }
    });
    fish.inNet = false;
  }
  fish.vis = false; hasNet = false;
  co_yield 0.3;
  showCard(causeId);
  co_return 0;
}
void Game::showCard(CauseId id) {
  mode = M_CARD; cardT = T;
  cardNew = !g->inZukan(id);
  int lv0 = g->zukanCount() / 3;
  g->record(id);
  if (onSave) onSave(*g);
  if (g->zukanCount() / 3 > lv0) decorNews = g->zukanCount() / 3;
  sfx("card"); audio.setSong("card");
}

// ---------------- 結末（main.js 2443〜2650行：playEnding・playSeq・applyLook・ENDINGS） ----------------
void Game::startEnding() {
  mode = M_ENDING; busy = true; queued = -1; hasThought = false;
  CauseId id = g->decideEnding();
  startTask(endingTask(id));
}
Co Game::settleY(real ty, real dur) {
  real y0 = fish.y;
  co_yield tween(dur, [this, y0, ty](real p) { fish.y = y0 + (ty - y0) * ease(p); });
  co_return 0;
}
static Fx dropFx(real x, real y, real vx, real vy, real t, real d) { Fx f; f.k = FX_DROP; f.x = x; f.y = y; f.vx = vx; f.vy = vy; f.t = t; f.d = d; return f; }
// コマ表を順に再生（コマが変わるたびに小さく弾む。となりのコマへ重ねてつなぐ）
Co Game::playSeq(const char* name, real d, real sc, real yTo, bool smooth) {
  real bw, bh, bax, bay; int n;
  if (!assetBox(name, &bw, &bh, &bax, &bay, &n)) co_return 0;
  fish.asset = name; fish.assetScale = sc; fish.assetFrame = 0;
  real y0 = fish.y, y1 = std::isnan(yTo) ? y0 : yTo;
  auto last = std::make_shared<int>(0); sfx("grow");
  // smooth：コマとコマのあいだを最初から最後まで重ねて（クロスフェード）、ぴょこぴょこ跳ねさせない（2026-12-21 ハト）
  co_yield tween(d, [this, n, y0, y1, last, smooth](real p) {
    real u = p * (n - 1); int i = (int)floor(u); real fr = u - i;
    fish.assetFrame = jmin((real)(n - 1), i + (smooth ? fr * fr * (3 - 2 * fr) : jmax(0.0, jmin(1.0, (fr - 0.55) / 0.45))));
    if (i != *last) { *last = i; if (!smooth) fish.sq = 0.7; sfx(i % 2 ? "pet" : "blink"); }
    fish.y = y0 + (y1 - y0) * ease(p);
  });
  fish.assetFrame = NAN;
  { Fx f; f.k = FX_FLASH; f.t = T; f.d = 0.12; fx.push_back(f); } sfx("fanfare");
  for (int i = 0; i < 10; i++) fx.push_back(dropFx(fish.x, fish.y, cos(i * 0.63) * 40, sin(i * 0.63) * 40 - 20, T, 0.7));
  co_yield 0.8;
  co_return 0;
}
// 変身後の完成形（END_LOOK）を出す／戻す
void Game::applyLook(CauseId id, bool on) {
  fish.opts = Opts();
  if (on) {
    fish.opts.set(F_variant, CAUSES[id].id);
    if (id == C_MOSS) fish.opts.parse("moss=true");
    else if (id == C_SKELETON) fish.opts.parse("skeleton=true");
    else if (id == C_BABIES) fish.opts.parse("mom=true");
    else if (id == C_GOLDEN) fish.opts.parse("palette=gold shine=true");
  }
  fish.asset = on && id == C_SKELETON && hasAsset("skeleton") ? "skeleton" : nullptr;
  fish.hermit = on && id == C_HERMIT;
  fish.glitch = on && id == C_BUG;
  fish.legLen = on && id == C_FISHMAN ? jround(FLOOR + 4 - fish.y - 12) : 0;
  fish.eyes = "normal";
}
// ---------------- 結末（ユーザーの絵と前の版の組み合わせ。tools/user_endings.py のコマ）2026-12-22 ----------------
// コマは「画面に出る大きさ」のドットなので縮めずに描く。形だけ絵から取り、泡・砂けむり・文字・しずむ動きはここで作る
bool Game::hasEndingArt(CauseId id) const { return artIndex(id == C_BABIES ? "babymom" : CAUSES[id].id) >= 0 && (id == C_BUG || id == C_MOSS || id == C_SPLIT || id == C_SKELETON || id == C_OVEREAT || id == C_FISHMAN || id == C_DRAGON || id == C_GOLDEN || id == C_GIANT || id == C_BABIES); }
// s 番の a〜b コマ目（b<a なら逆向き）を 1 コマ dt 秒で。shake：横にふるえる幅
Co Game::artRun(int s, int a, int b, real dt, real shake) {
  fish.ex = Opts(); fish.rollF = INT_MIN; fish.rot = 0; fish.turnP = 0; fish.dieK = -1; fish.asset = nullptr;
  for (int m = a;; m += b >= a ? 1 : -1) {
    fish.artK = s; fish.artF = m;
    co_yield tween(dt, [this, shake](real) { fish.ox = shake ? jround(sin(T * 42) * shake) : 0; });
    if (m == b) break;
  }
  fish.ox = 0;
  co_return 0;
}
// いまのコマの足もとが砂につく高さまで、どすんと落ちる
Co Game::artFall(real dur, int puff) {
  real y0 = fish.y, y1 = SAND_Y + 2 - artFrameBot(fish.artK, fish.artF) * artScaleOf(fish.artK, stageNow());
  co_yield tween(dur, [this, y0, y1](real p) { fish.y = y0 + (y1 - y0) * p * p; fish.ox = jround(sin(p * 9) * 2 * (1 - p)); if (frand() < 0.12) bubbles.push_back({fish.x + rnd(-12, 12), fish.y - 10, 1, -20}); });
  fish.ox = 0; sfx("koton"); sandPuff(fish.x, SAND_Y, puff);
  co_yield tween(0.3, [this](real p) { fish.oy = -jround(sin(p * JS_PI) * 3); }); fish.oy = 0;
  co_return 0;
}
Co Game::endingArt(CauseId id) {
  int s = artIndex(id == C_BABIES ? "babymom" : CAUSES[id].id);
  auto star = [this](int n, real rx, real ry) { for (int i = 0; i < n; i++) fx.push_back(mkFx(FX_STAR, fish.x + rnd(-rx, rx), fish.y + rnd(-ry, ry), T + i * 0.06, 0.5)); };
  auto flash = [this](real d) { fx.push_back(mkFx(FX_FLASH, 0, 0, T, d)); };
  auto bub = [this](int n, real r) { for (int i = 0; i < n; i++) bubbles.push_back({fish.x + rnd(-r, r), fish.y + rnd(-r, r) * 0.6, (real)(1 + (int)(frand() * 2)), rnd(-34, -16)}); };
  fish.opts = Opts(); fish.eyes = "normal"; fish.dir = fish.face = 1; fish.turnP = 0;
  switch (id) {
    case C_BUG: {   // 元の版（横にずれるノイズ）がちらちら → だんだん早く → 絵の色ずれ・ノイズまみれへ
      static const real B[12] = {0.55, 0.3, 0.45, 0.28, 0.34, 0.24, 0.24, 0.18, 0.15, 0.12, 0.09, 0.07};
      for (int k = 0; k < 12; k++) { fish.glitch = k % 2; if (k % 2) { sfx("zap"); puText = T + 0.3; } else sfx("blink"); co_yield B[k]; }
      fish.glitch = false; flash(0.05);
      co_yield artRun(s, 0, 7, 0.09, 1);
      for (int r = 0; r < 3; r++) { sfx("pu"); puText = T + 0.4; co_yield artRun(s, 8, 14, 0.06, 2); }
      flash(0.1);
      for (int r = 0; r < 24; r++) {   // ぷ・ぷ・ぷ…が止まらない
        if (r % 4 == 0) { sfx("pu"); puText = T + 0.4; }
        fish.artF = 8 + (int)(frand() * 7); fish.ox = frand() < 0.25 ? jround(rnd(-5, 5)) : 0; co_yield 0.11;
      }
      fish.ox = 0;   // 網が来るまで続く（update 側）
      break; }
    case C_MOSS: {   // ぽつぽつ → もわもわ と段をつけて生える → 重くなって砂まで落ち、コケ玉から芽
      static const int8_t A[5] = {1, 4, 7, 10, 13}, Z[5] = {3, 6, 9, 12, 15}; static const char* const WORD[5] = {"ぽつ", "ぽつぽつ", "もわっ", "もわもわ", "もわわ〜"};
      fish.artK = s; fish.artF = 0; co_yield 0.5;
      for (int k = 0; k < 5; k++) {
        pushText(WORD[k], fish.x + (k % 2 ? 16 : -16), fish.y - 24 - k * 2, 0.9, 0xb8f070); sfx(k < 2 ? "pu" : "grow");
        for (int i = 0; i < 4 + k * 2; i++) fx.push_back(mkFx(FX_SPORE, fish.x + rnd(-22, 22), fish.y + rnd(-12, 12), T + i * 0.07, 1.0));
        co_yield artRun(s, A[k], Z[k], 0.17, 0.8);
        co_yield tween(0.4, [this](real p) { fish.oy = jround(sin(p * JS_PI) * 2); }); fish.oy = 0;
      }
      pushText("おもい…", fish.x, fish.y - 30, 1.2, 0xffffff); sfx("yawn");
      fish.artF = 17; co_yield artFall(1.9, 12);
      co_yield artRun(s, 17, 20, 0.2, 0.6); co_yield 0.5;
      sfx("pop"); fish.artF = 21; for (int i = 0; i < 10; i++) fx.push_back(mkFx(FX_SPORE, fish.x + rnd(-18, 18), fish.y - rnd(0, 18), T + i * 0.06, 1.2));
      for (int k = 0; k < 3; k++) { co_yield 0.45; fish.oy = 1; co_yield 0.3; fish.oy = 0; }
      sfx("death"); co_yield 0.4;
      break; }
    case C_SPLIT: {   // ぷくっ → にょきっ と頭がふえる → 取り合いになって暴れる → 元の版の 3 つ頭
      co_yield artRun(s, 0, 3, 0.2, 0.7); pushText("ぷくっ", fish.x, fish.y - 30, 0.8, 0xffffff); sfx("grow");
      co_yield artRun(s, 4, 6, 0.16, 0); sfx("pop"); pushText("にょきっ", fish.x + 22, fish.y - 30, 0.9, 0xffd23a); star(4, 16, 14);
      co_yield artRun(s, 7, 9, 0.22, 0); co_yield 0.4;
      sfx("grow"); co_yield artRun(s, 10, 12, 0.16, 1); sfx("pop"); pushText("にょきっ", fish.x - 24, fish.y + 6, 0.9, 0xffd23a); star(4, 16, 14);
      co_yield artRun(s, 13, 15, 0.2, 0); co_yield 0.4;
      for (int r = 0; r < 5; r++) { sfx(r % 2 ? "bonk" : "puff"); co_yield artRun(s, 16, 18, 0.13 - r * 0.018, 1 + r * 0.4); bub(3, 16); }
      flash(0.12); sfx("puff"); fish.artF = 19; for (int i = 0; i < 10; i++) fx.push_back(mkFx(FX_STEAM, fish.x + cos(i * 0.63) * 18, fish.y + sin(i * 0.63) * 14, T, 0.6));
      co_yield tween(0.5, [this](real p) { fish.ox = jround(sin(p * 40) * 2 * (1 - p)); }); fish.ox = 0;
      pushText("わけわけ、しっぱい…", 80, fish.y - 40, 1.6, 0xffffff); co_yield 1.2; sfx("death");
      { real y0 = fish.y, y1 = WATER + 2 - artTop(s) * artScaleOf(s, stageNow()), x0 = fish.x; co_yield tween(2.2, [this, y0, y1, x0](real p) { fish.y = y0 + (y1 - y0) * ease(p); fish.x = x0 + sin(p * 6) * 4; }); splashAt(fish.x, 12); }
      break; }
    case C_SKELETON: {   // おなかがすく → やせる → しっぽから骨 → 骨だけで砂へ、からん
      fish.artK = s; fish.artF = 0; co_yield 0.4;
      for (int k = 0; k < 2; k++) { pushText(k ? "ぐぅ〜〜…" : "ぐぅ…", fish.x, fish.y - 28, 1.2, 0xffffff); audio.tone(70, 0.7, W_SAW, 0.12, 0, 0.7); co_yield artRun(s, 1 + k * 2, 2 + k * 2, 0.4, 0.8); }
      co_yield artRun(s, 5, 10, 0.24, 0.6);   // やせていく
      co_yield 0.3;
      for (int m = 11; m <= 16; m++) { sfx(m % 2 ? "bonk" : "blink"); fx.push_back(mkFx(FX_STEAM, fish.x - (16 - (m - 11) * 6) * fish.face, fish.y, T, 0.5)); co_yield artRun(s, m, m, 0.26, 1); }
      flash(0.06); sfx("pop"); fish.artF = 17; co_yield 0.6;
      co_yield artFall(1.3, 10);
      for (int k = 0; k < 2; k++) { sfx("bonk"); fish.artF = 18; co_yield 0.09; fish.artF = 17; co_yield 0.12; }   // からん、からん
      co_yield 0.4; bubbles.push_back({fish.x + 16, fish.y - 6, 3, -14}); sfx("bubble"); pushText("はらへった…", fish.x, fish.y - 26, 1.6, 0xffffff); co_yield 1.2;
      break; }
    case C_OVEREAT: {   // 本物の餌がどんどん降ってきて、食べるたびにひとまわりずつ丸く → げぷっ → 重くてどすん
      static const char* const W2[4] = {"ぱくっ", "もぐもぐ", "ぱくぱく", "まだ食べる…"};
      static const int8_t FR[9] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
      fish.artK = s; fish.artF = 0;
      for (int k = 0; k < 9; k++) {
        real wide = k < 2 ? 17 : 14, my = k < 2 ? 3 : -8 - k; decoy.clear();
        int n = k < 3 ? 1 : k < 6 ? 2 : 3; for (int i = 0; i < n; i++) decoy.push_back({fish.x + fish.face * (wide + rnd(-3, 3)), fish.y - 52 - i * 9});
        if (k % 2 == 0) pushText(W2[(k / 2) % 4], fish.x - fish.face * 34, fish.y - 24 - k, 0.8, 0xffffff);
        co_yield tween(jmax(0.24, 0.5 - k * 0.035), [this, wide, my](real p) { for (auto& q : decoy) { q.y += (fish.y + my - q.y) * p * p * 0.5; q.x += (fish.x + fish.face * (wide - 5) - q.x) * p * 0.3; } });
        decoy.clear(); sfx("eat"); fish.artF = FR[k]; if (k > 1) sfx("grow");
        co_yield tween(0.24, [this](real p) { fish.oy = -jround(sin(p * JS_PI) * 3); fish.ox = jround(sin(p * 30)); }); fish.ox = fish.oy = 0;
      }
      pushText("も、もう…むり…", 80, fish.y - 52, 1.4, 0xffffff);
      for (int k = 0; k < 4; k++) { fish.artF = k % 2 ? 9 : 8; sfx("pu"); co_yield 0.28; }
      pushText("げぷっ", fish.x + fish.face * 26, fish.y - 34, 1.0, 0xffffff); sfx("bubble"); for (int i = 0; i < 5; i++) bubbles.push_back({fish.x + fish.face * 14, fish.y - 18, (real)(2 + i % 3), rnd(-30, -14)}); co_yield 0.8;
      fish.artF = 9; co_yield artFall(1.0, 26); shakeAmp = 3; sfx("bonk"); pushText("どすん！", 80, fish.y - 56, 1.0, 0xffd23a); co_yield 0.35; shakeAmp = 0; sfx("death");
      for (int k = 0; k < 2; k++) { fish.artF = 8; co_yield 0.3; fish.artF = 9; co_yield 0.4; }
      break; }
    case C_FISHMAN: {   // 足がはえる → 手もはえる → 元の版のすらっとした姿で砂に立つ → でも水の中なのでおぼれる
      co_yield artRun(s, 0, 1, 0.35, 0.8); sfx("pop"); pushText("にょきっ", fish.x, fish.y + 30, 0.8, 0xffffff);
      co_yield artRun(s, 2, 5, 0.22, 0); sfx("pop"); pushText("にょきっ", fish.x + 26, fish.y, 0.8, 0xffffff);
      co_yield artRun(s, 6, 9, 0.22, 0); co_yield 0.3;
      sfx("grow"); flash(0.08); fish.artF = 10; pushText("すらっ", fish.x + 34, fish.y, 0.9, 0xffd23a); star(6, 20, 30);
      co_yield artFall(0.8, 8);
      for (int k = 0; k < 3; k++) { if (k == 0) pushText("立てた！", fish.x, fish.y - 28, 1.2, 0xffffff); sfx("pet"); co_yield tween(0.4, [this](real p) { fish.oy = -jround(sin(p * JS_PI) * 4); }); }
      fish.oy = 0; co_yield 0.4; pushText("…あれ？ 水の中", 80, fish.y - 30, 1.3, 0xffffff); sfx("nope"); co_yield 0.9;
      for (int r = 0; r < 5; r++) for (int m : {11, 13, 12, 14, 15}) {   // もがく（泡がごぼごぼ）
        fish.artF = m; fish.y = SAND_Y + 2 - artFrameBot(s, m) * artScaleOf(s, stageNow());
        if (m == 13) { sfx("bubble"); bub(3, 14); } if (r == 1 && m == 11) pushText("ごぼごぼ", fish.x + 28, fish.y - 26, 1.0, 0xe8f8ff);
        co_yield tween(0.13 + (r > 2 ? 0.05 * (r - 2) : 0), [this](real) { fish.ox = jround(sin(T * 24) * 1.6); });
      }
      fish.ox = 0; sfx("death");
      for (int m = 16; m <= 18; m++) { fish.artF = m; fish.y = SAND_Y + 2 - artFrameBot(s, m) * artScaleOf(s, stageNow()); if (m == 17) sandPuff(fish.x, SAND_Y, 8); co_yield 0.45; }
      bub(3, 6); co_yield 1.0;
      break; }
    case C_DRAGON: {   // 光って角がはえる → 体がのびる → 元の版の竜 → 金の雲をよんで、うねりながら遠くの空へ小さく
      fish.dir = fish.face = -1;
      for (int m = 0; m < 4; m++) { sfx(m ? "grow" : "blink"); star(6, 26, 20); if (m) flash(0.05); co_yield artRun(s, m, m, 0.45, m * 0.5); }
      pushText("ゴゴゴ…", 80, 60, 1.2, 0xffd23a, true); co_yield artRun(s, 3, 3, 0.5, 1.5);
      for (int m = 4; m <= 6; m++) { sfx("puff"); star(5, 22, 14); co_yield artRun(s, m, m, 0.32, 0.6); }
      flash(0.14); sfx("fanfare"); co_yield artRun(s, 9, 7, 0.16, 0); star(12, 44, 20); co_yield 0.5;
      real x0 = fish.x, y0 = fish.y; auto prev = std::make_shared<std::pair<real, real>>(x0, y0);
      auto follow = [this, prev] {
        real vx = fish.x - prev->first, vy = fish.y - prev->second;
        if (fabs(vx) + fabs(vy) > 0.3) { if (fabs(vx) > 0.15) fish.face = fish.dir = vx >= 0 ? 1 : -1; fish.rot = jclamp(atan2(vy, fabs(vx)) * fish.face, -0.9, 0.9); }
        prev->first = fish.x; prev->second = fish.y;
      };
      co_yield tween(2.6, [this, x0, y0, follow](real p) { real a = p * JS_PI * 2; fish.x = x0 - sin(a) * 34; fish.y = y0 + (1 - cos(a)) * 26; follow(); if (frand() < 0.3) bubbles.push_back({fish.x, fish.y, 1, -16}); });
      for (int i = 0; i < 6; i++) { Fx f = mkFx(FX_CLOUD, 26 + i * 22 + rnd(-6, 6), 96 + (i % 3) * 34, T + i * 0.12, 4.2); f.vx = i % 2 ? 5 : -5; f.r = 9 + i % 3 * 3; fx.push_back(f); }
      sfx("grow"); fish.rot = 0; co_yield 0.7;
      real x1 = fish.x, y1 = fish.y;
      co_yield tween(4.0, [this, x1, y1, follow, s](real p) {
        fish.y = y1 + (42 - y1) * p; fish.x = x1 + (80 - x1) * p + sin(p * JS_PI * 5) * 40 * (1 - p); follow();
        fish.artF = 7 + (int)jmin(5.0, floor(p * p * 6.2)); if (frand() < 0.35) fx.push_back(mkFx(FX_STAR, fish.x + rnd(-8, 8), fish.y + 8, T, 0.5));
      });
      fish.rot = 0; fish.vis = false; fish.artK = -1; sfx("fanfare");
      for (int i = 0; i < 8; i++) fx.push_back(mkFx(FX_STAR, 80 + cos(i * 0.79) * 12, 42 + sin(i * 0.79) * 9, T + i * 0.05, 0.8));
      co_yield 1.2;
      break; }
    case C_GOLDEN: {   // 金色の餌が落ちてくる → 見つけて、ぱくっ → おなかから金色が広がる → 重くてずしん
      decoyGold = true; decoy.clear(); decoy.push_back({fish.x + 30, WATER - 4}); sfx("chapon"); splashAt(fish.x + 30, 14);
      co_yield tween(1.3, [this](real p) { if (!decoy.empty()) { decoy[0].y = WATER - 4 + (fish.y + 2 - WATER + 4) * p; decoy[0].x = fish.x + 30 + sin(p * 9) * 3; if (frand() < 0.2) fx.push_back(mkFx(FX_STAR, decoy[0].x, decoy[0].y, T, 0.35)); } if (p > 0.4) fish.eyes = "sparkle"; });
      pushText("キラッ", fish.x + 32, fish.y - 14, 0.8, 0xfff27a); sfx("blink"); co_yield 0.4;
      { real fx0 = fish.x; fish.mouthS = "o"; co_yield tween(0.45, [this, fx0](real p) { fish.x = fx0 + 10 * ease(p); }); }
      decoy.clear(); decoyGold = false; fish.eatT = T; sfx("eat"); fish.mouthS = nullptr; fish.chewUntil = T + 0.7; pushText("ごくん", fish.x, fish.y - 26, 0.9, 0xffffff); co_yield 0.8; sfx("gulp");
      fish.eyes = "normal"; co_yield artRun(s, 0, 1, 0.3, 0);
      for (int m = 2; m <= 7; m++) { sfx(m % 2 ? "pet" : "blink"); star(3, 16, 12); co_yield artRun(s, m, m, 0.3, 0.6); }
      flash(0.12); sfx("fanfare"); pushText("ピカーッ", 80, fish.y - 40, 1.4, 0xfff27a, true); star(14, 26, 18);
      co_yield artRun(s, 8, 12, 0.14, 0); co_yield 0.9;
      co_yield artFall(0.6, 22); shakeAmp = 2; pushText("ずしん！", 80, fish.y - 34, 1.0, 0xffd23a); co_yield 0.3; shakeAmp = 0; star(6, 20, 14); co_yield 1.0;
      break; }
    case C_GIANT: {   // ぐっ・ぐっ・ぐぐーっ と段をつけて画面いっぱいに → ガラスが割れる（元の版）
      fish.dir = fish.face = -1; fish.artK = s; fish.artF = 0; co_yield 0.4;
      real x0 = fish.x, y0 = fish.y;
      for (int m = 1; m < 8; m++) {
        sfx("grow"); pushText(m < 3 ? "むくっ" : m < 6 ? "ぐっ" : "ぐぐーっ", m % 2 ? 40 : 120, 40, 0.6, 0xffffff);
        for (int k = 0; k < (m == 3 ? 3 : 2); k++) { fish.artF = m - 1; co_yield 0.06; fish.artF = m; co_yield 0.08; }   // 行ったり来たりして、ふくらむ
        real e = m / 7.0; fish.x = x0 + (82 - x0) * e; fish.y = y0 + (128 - y0) * e; if (m == 3) flash(0.06);
        shakeAmp = m > 4 ? 1 : 0; co_yield 0.18; shakeAmp = 0; co_yield 0.16;
      }
      co_yield endingAnim(id);
      break; }
    case C_BABIES: {   // おなかがもぞもぞ → ぽこっ・ぽこっ と 1 匹ずつ → ママのまわりをぐるぐる → ママはしぼんで、くたっ
      static const char* const COLS[6] = {"orange", "lime", "pink", "yellow", "sky", "purple"};
      co_yield artRun(s, 0, 3, 0.3, 0); pushText("もぞもぞ", fish.x, fish.y - 28, 1.0, 0xffffff);
      for (int r = 0; r < 2; r++) { sfx("pu"); co_yield artRun(s, 4, 9, 0.13, 0.8); }
      babyRing = true;
      for (int i = 0; i < 14; i++) {
        if (i % 4 == 0) pushText("ぽこっ", fish.x - 20 + rnd(-6, 6), fish.y + 16, 0.6, 0xffd23a);
        fish.artF = 5 + i % 4; sfx("pop"); star(1, 6, 6);
        babies.push_back({fish.x - 10, fish.y + 10, 0, 0, COLS[i % 6], 1});
        fish.opts.set(F_scale, 1 - 0.3 * floor((i + 1) / 5.0) / 3);   // 生むたびに少しずつしぼむ
        co_yield tween(jmax(0.16, 0.42 - i * 0.025), [this](real p) { fish.oy = jround(sin(p * JS_PI) * 3); }); fish.oy = 0;
      }
      pushText("こんなに…！", fish.x, fish.y - 34, 1.6, 0xffffff); sfx("fanfare"); co_yield 2.4;
      fish.artK = -1; fish.opts = Opts(); fish.opts.parse("variant=babies mom=true"); fish.opts.set(F_scale, 0.9); fish.eyes = "dizzy"; co_yield 1.0; fish.eyes = "x"; sfx("death"); babyRing = false;
      for (auto& b : babies) { b.vx = rnd(-40, 40); b.vy = rnd(-25, 25); }
      co_yield settleY(WATER + 10, 2.5);
      break; }
    default: break;
  }
  if (id != C_BABIES) fish.opts.set(F_variant, CAUSES[id].id);   // 網の中・カードでも最後の姿
  co_return 0;
}
Co Game::endingTask(CauseId id) {
  if (!fish.vis) { resetScene(); fish.vis = true; fish.x = 80; fish.y = 110; mode = M_ENDING; busy = true; }
  causeId = id; audio.setSong(nullptr);
  sfx("fanfare");
  co_yield swimTo(80, 115, 45); fish.free = false; fish.dir = 1;
  co_yield 0.6;
  // 変身前 ⇄ 変身後をだんだん速く交互に見せ、変身後で止める
  struct SeqEnd { CauseId id; const char* name; real d, sc; bool sand; };
  static const SeqEnd SEQ[] = {{C_STONE, "stone", 3.2, 1, false}, {C_OLDAGE, "oldage", 3.4, 1, false}, {C_OVEREAT, "overeat", 3.2, 1, false},
    {C_SPLIT, "split", 3.4, 1, false}, {C_DRAGON, "dragon", 3.4, 1, false}, {C_FISHMAN, "fishman", 3.6, 1, true}, {C_GIANT, "giant", 3.6, 1.8, false}};
  const SeqEnd* se = nullptr; for (auto& q : SEQ) if (q.id == id) se = &q;
  if (hasEndingArt(id)) {
    co_yield endingArt(id);
  } else if (se) {
    // 2026-12-21: 37 石化・38 分裂・40 食べすぎ・41 魚人は、水槽の中だけ向きを反対（右向き）に。カードの絵はそのまま
    int dir = id == C_STONE || id == C_SPLIT || id == C_OVEREAT || id == C_FISHMAN ? 1 : -1;
    fish.dir = fish.face = dir; fish.turnP = 0; fish.opts = Opts(); fish.eyes = "normal";
    if (id == C_STONE && artIndex("stonefear") >= 0) {   // 2026-12-22：緊張していく所はユーザーの絵。どきどきが早くなって、カチーン
      int k = artIndex("stonefear");
      for (int m = 0; m < 6; m++) { sfx("pu"); if (m == 1) pushText("どき…", fish.x - 22, fish.y - 24, 0.8, 0xffffff); if (m == 3) pushText("どきどき", fish.x + 22, fish.y - 26, 0.9, 0xffffff); co_yield artRun(k, m, m, 0.42, m * 0.3); }
      for (int r = 0; r < 5; r++) { sfx("pu"); co_yield artRun(k, 4 + r % 2, 4 + r % 2, 0.2 - r * 0.02, 1.8); }
      pushText("カチーン…", 80, fish.y - 36, 1.2, 0xffffff); sfx("bonk"); fish.artK = -1;
    }
    if (id == C_OLDAGE) {   // 2026-12-22：年月が流れる（花びらが散りつづけ、数字がすぎる）
      static const char* const Y[4] = {"春", "夏", "秋", "冬"};
      for (int i = 0; i < 26; i++) { Fx f = mkFx(FX_PETAL, rnd(10, 150), rnd(34, 90), T + i * 0.16, 3.0); f.vx = rnd(-16, 4); fx.push_back(f); }
      for (int i = 0; i < 8; i++) setTimeoutT([this, i] { pushText(Y[i % 4], 80 + (i % 2 ? 26 : -26), fish.y - 34, 0.42, 0xffffff); sfx("blink"); }, 0.1 + i * 0.42);
    }
    co_yield playSeq(se->name, se->d, se->sc, se->sand ? SAND_Y - 36 : NAN);
  } else if (id == C_MOSS) {
    // 2026-12-21: コケは、ぽつぽつ → もわもわと、からだに少しずつ生えてくる
    fish.opts = Opts(); fish.eyes = "normal";
    static const real STEP[5] = {0.12, 0.3, 0.5, 0.72, 0.9};
    static const char* const WORD[5] = {"ぽつ", "ぽつぽつ", "もわっ", "もわもわ", "もわわ〜"};
    for (int k = 0; k < 5; k++) {
      real a0 = k ? STEP[k - 1] : 0, a1 = STEP[k];
      pushText(WORD[k], fish.x + (k % 2 ? 14 : -14), fish.y - 22 - k * 2, 0.9, 0xb8f070);
      sfx(k < 2 ? "pu" : "grow");
      for (int i = 0; i < 3 + k; i++) fx.push_back(mkFx(FX_SPORE, fish.x + rnd(-22, 22), fish.y + rnd(-12, 12), T + i * 0.08, 1.0));
      co_yield tween(0.55, [this, a0, a1](real p) { fish.opts.set(F_moss, a0 + (a1 - a0) * ease(p)); fish.ox = jround(sin(p * 30) * 0.6); });
      fish.ox = 0;
      if (k == 2) fish.eyes = "sleepy";
      co_yield 0.35;
    }
    co_yield tween(0.5, [this](real p) { fish.opts.set(F_moss, 0.9 + 0.1 * p); });
    applyLook(id, true);
    fish.eyes = "sleepy";
    { Fx f; f.k = FX_FLASH; f.t = T; f.d = 0.12; fx.push_back(f); } sfx("fanfare");
    co_yield 0.8;
  } else if (id != C_DUCK) {
    static const real beats[8] = {0.55, 0.5, 0.42, 0.36, 0.3, 0.24, 0.19, 0.15};
    for (int k = 0; k < 8; k++) {
      bool after = k % 2 == 1;
      applyLook(id, after);
      { Fx f; f.k = FX_FLASH; f.t = T; f.d = 0.05; fx.push_back(f); }
      sfx(after ? "pet" : "blink");
      co_yield beats[k];
    }
    // そのあと、手描きのコマで本当に変身していく
    applyLook(id, false);
    sfx("grow");
    if (id == C_HERMIT) {   // 砂山が出るまでに、そのふもとへ泳ぎ下りる（dieTo の hermit 分）
      int k = dieSeqIndex(CAUSES[id].id); real y0 = fish.y;
      if (k >= 0) {
        fish.ex = Opts(); fish.rollF = INT_MIN; fish.ox = fish.oy = 0; fish.rot = 0; fish.turnP = 0;
        int sub = dieSub(k), hold = dieHold(k);
        // 2026-12-21: 潜っていく所をこまかく（前の約 2 倍の時間。下りる途中もゆっくり、砂に入るときは砂けむりとぶるぶる）
        for (int f = 0; f <= hold; f++) {
          real u = (real)f / sub;
          fish.y = y0 + (SAND_Y - 6 - y0) * ease(jclamp((u - 1.5) / 5, 0, 1));
          fish.ox = u >= 5 && f % 2 ? (f % 4 < 2 ? 1 : -1) : 0;
          if (u >= 5 && f % sub == 0) { sandPuff(fish.x + rnd(-8, 8), SAND_Y, 4); if (f % (sub * 2) == 0) sfx("pu"); }
          fish.dieK = k; fish.dieF = f;
          co_yield ((f / sub) < 3 ? 0.2 : 0.125) / sub * 2.0;
        }
        fish.ox = 0;
        fish.dieK = -1;
      }
    } else co_yield dieTo(id, 1.1);
    applyLook(id, true);
    { Fx f; f.k = FX_FLASH; f.t = T; f.d = 0.12; fx.push_back(f); } sfx("fanfare");
    for (int i = 0; i < 10; i++) fx.push_back(dropFx(fish.x, fish.y, cos(i * 0.63) * 40, sin(i * 0.63) * 40 - 20, T, 0.7));
    co_yield 0.8;
  }
  if (!hasEndingArt(id)) co_yield endingAnim(id);
  // 網待ち
  feeding = false; mode = M_DEAD; queued = -1; causeId = id;
  g->die(id);
  netReady = true;
  if (netQueued) { netQueued = false; collect(); }
  co_return 1;
}
// 結末ごとの締め（ENDINGS）
Co Game::endingAnim(CauseId id) {
  switch (id) {
    case C_BUG:
      for (int k = 0; k < 8; k++) { sfx("pu"); puText = T + 0.5; co_yield 0.5; }
      break;   // 網が来るまで「ぷ」が続く（update 側）
    case C_DUCK: {   // ブラシでみがくと、金魚がアヒルのおもちゃに入れかわる
      // 2026-12-21: 入れかわりを分かりやすく。みがくたびに白っぽく → けむりで「ぽんっ」→ 同じ所にアヒル → 水面へぷかぷか
      hasBrush = true; brush = Brush{175, 30, 0}; sparkle = true;
      fish.free = false; fish.dir = fish.face = -1;
      real fx0 = fish.x, fy0 = fish.y;
      for (int r = 0; r < 3; r++) {
        real bx0 = brush.x, by0 = brush.y, sx = fx0 + (r - 1) * 8, sy = fy0 - 6;
        co_yield tween(0.3, [this, bx0, by0, sx, sy](real p) { brush.x = bx0 + (sx - bx0) * p; brush.y = by0 + (sy - by0) * p; });
        for (int k = 0; k < 3; k++) {
          sfx("brush");
          co_yield tween(0.18, [this](real p) { brush.a = sin(p * JS_PI * 2) * 8; fish.ox = jround(sin(p * JS_PI * 4)); });
        }
        fish.ox = 0;
        for (int i = 0; i < 3; i++) { Fx f = mkFx(FX_STAR, fx0 + rnd(-14, 14), fy0 + rnd(-10, 8), T + i * 0.06, 0.4); fx.push_back(f); }
        if (r == 0) { fish.eyes = "wide"; pushText("ごしごし", fx0, fy0 - 24, 0.8, 0xffffff); }
        if (r == 1) { fish.opts.parse("white=true shine=true"); pushText("ぴかぴか", fx0, fy0 - 24, 0.8, 0xffffff); }
        if (r == 2) fish.opts.parse("white=true shine=true round=true");
      }
      // けむりで「ぽんっ」
      { real bx0 = brush.x, by0 = brush.y; co_yield tween(0.25, [this, bx0, by0](real p) { brush.x = bx0 + 30 * p; brush.y = by0 - 20 * p; }); }
      for (int i = 0; i < 12; i++) { Fx f = mkFx(FX_STEAM, fx0 + cos(i * 0.52) * 10, fy0 + sin(i * 0.52) * 7, T, 0.7); fx.push_back(f); }
      { Fx f; f.k = FX_FLASH; f.t = T; f.d = 0.08; fx.push_back(f); }
      sfx("puff"); pushText("ぽんっ", fx0, fy0 - 26, 1.0, 0xffffff);
      fish.vis = false; fish.opts = Opts();
      hasDuck = true; duckX = fx0; duckY = fy0;
      co_yield 0.6;
      sfx("quack"); pushText("ガー", fx0 + 12, fy0 - 18, 0.9, 0xffe14a);
      co_yield 0.4;
      // ブラシは帰り、アヒルは水面へ
      { real bx0 = brush.x, by0 = brush.y; co_yield tween(0.4, [this, bx0, by0](real p) { brush.x = bx0 + (190 - bx0) * p; brush.y = by0 - p * 40; }); }
      hasBrush = false;
      co_yield tween(1.3, [this, fy0](real p) { duckY = fy0 + (WATER - 4 - fy0) * ease(p); duckX = 80 + sin(p * JS_PI * 2) * 4; });
      sfx("bubble"); sfx("quack"); pushText("ガー", duckX + 12, duckY - 14, 0.9, 0xffe14a);
      co_yield 1.6;
      break;
    }
    case C_MOSS:
      for (int i = 0; i < 18; i++) { Fx f = mkFx(FX_SPORE, fish.x + rnd(-24, 24), fish.y + rnd(-14, 14), T + i * 0.05, 1.2); fx.push_back(f); }
      for (int k = 0; k < 4; k++) { fish.eyes = "sleepy"; sfx("blink"); co_yield 0.3; fish.eyes = "normal"; co_yield 0.6; }
      fish.eyes = "x"; sfx("death"); co_yield settleY(FLOOR - 6, 2);
      break;
    case C_STONE:
      fish.eyes = "normal";
      co_yield tween(0.7, [this](real p) { fish.y = 115 + (FLOOR - 4 - 115) * p * p; });
      sfx("koton"); co_yield 0.5;
      for (int k = 0; k < 5; k++) { fish.dir = -fish.dir; co_yield 0.6; }
      break;
    case C_SPLIT:   // 頭がふえすぎて…もがく
      for (int k = 0; k < 3; k++) { sfx("puff"); co_yield tween(0.45, [this](real p) { fish.ox = jround(sin(p * 40)); }); co_yield 0.25; }
      fish.ox = 0; co_yield 0.7;
      fish.eyes = "x"; sfx("death"); co_yield 0.6;
      co_yield settleY(WATER + 12, 2);
      break;
    case C_SKELETON:
      pushText("ぐぅ〜…", fish.x, fish.y - 26, 1.6, 0xffffff); audio.tone(70, 0.8, W_SAW, 0.12, 0, 0.7);
      co_yield 1.2; fish.eyes = "x"; sfx("death"); co_yield settleY(WATER + 10, 2.5);
      break;
    case C_OVEREAT:
      for (int k = 0; k < 4; k++) { fish.ox = (k % 2) * 2; co_yield 0.4; }
      pushText("げぷっ", mouthX(), fish.y - 16, 1.2, 0xffffff); bubbles.push_back({mouthX(), fish.y, 5, -14}); sfx("bubble"); co_yield 0.6;
      fish.ox = 0; fish.eyes = "x"; sfx("death"); co_yield settleY(FLOOR - 10, 2.5);
      break;
    case C_FISHMAN:   // 脚がぐんぐん伸びて底に立つ → 水の中で溺れる
      fish.eyes = "wide";
      for (int k = 0; k < 6; k++) { fish.oy = (k % 2) * -2; sfx("splash"); bubbles.push_back({fish.x + fish.dir * 20, fish.y - 4, 2, -14}); co_yield 0.35; }
      fish.oy = 0; fish.eyes = "x"; sfx("death"); co_yield 1.5;
      break;
    case C_BABIES: {   // ぽこぽこ子どもが生まれて、水槽じゅうを泳ぎまわる
      static const char* const COLS[6] = {"orange", "lime", "pink", "yellow", "sky", "purple"};
      // 2026-12-21: 生まれる前に、おなかが「ぼこっ」と段々に不自然なほどふくらむ
      fish.eyes = "wide"; fish.opts.setb(F_belly, true);
      static const real SW[4] = {1.15, 1.32, 1.55, 1.8};
      for (int k = 0; k < 4; k++) {
        real s0 = k ? SW[k - 1] : 1, s1 = SW[k];
        sfx("puff"); pushText("ぼこっ", fish.x + (k % 2 ? 22 : -22), fish.y - 18 - k * 4, 0.6, 0xffffff);
        co_yield tween(0.28, [this, s0, s1](real p) {
          real s = s0 + (s1 - s0) * ease(p) + sin(p * JS_PI) * 0.08;   // 行きすぎて戻る
          fish.ex.set(F_sx, 1 + (s - 1) * 0.8).set(F_sy, s);
        });
        fish.shakeUntil = T + 0.15; co_yield k < 3 ? 0.35 : 0.6;
      }
      fish.eyes = "surprised"; sfx("pop");
      for (int i = 0; i < 14; i++) {
        babies.push_back({fish.x + rnd(-6, 6), fish.y + rnd(-4, 4), rnd(-40, 40), rnd(-30, 30), COLS[(int)(frand() * 6)], 1});
        real s = 1.8 - 0.8 * (i + 1) / 14.0;   // 生むたびにしぼむ
        fish.ex.set(F_sx, 1 + (s - 1) * 0.8).set(F_sy, s);
        if (i % 3 == 0) sfx("pop"); fish.sq = 0.6; co_yield 0.12;
      }
      fish.ex = Opts(); fish.opts.setb(F_belly, false);
      pushText("こんなに…！", fish.x, fish.y - 30, 1.6, 0xffffff);
      fish.eyes = "dizzy"; co_yield 1.8; fish.eyes = "x"; sfx("death");
      co_yield settleY(WATER + 10, 2.5);
      break;
    }
    case C_DRAGON: {   // 竜になって天へ
      sfx("grow");
      co_yield tween(1.6, [this](real p) { fish.oy = jround(sin(p * JS_PI * 4) * 3); });
      fish.oy = 0; sfx("fanfare");
      real x0 = fish.x, y0 = fish.y;
      for (int i = 0; i < 12; i++) fx.push_back(dropFx(fish.x, fish.y, cos(i) * 50, sin(i) * 50 - 20, T, 0.9));
      auto prev = std::make_shared<std::pair<real, real>>(fish.x, fish.y);
      auto follow = [this, prev] {
        real vx = fish.x - prev->first, vy = fish.y - prev->second;
        if (fabs(vx) + fabs(vy) > 0.3) { fish.face = fish.dir = vx >= 0 ? 1 : -1; fish.rot = jclamp(atan2(vy, fabs(vx)) * fish.face, -0.9, 0.9); }
        prev->first = fish.x; prev->second = fish.y;
      };
      co_yield tween(2.4, [this, x0, y0, follow](real p) { real a = p * JS_PI * 2; fish.x = x0 + sin(a) * 42; fish.y = y0 + (1 - cos(a)) * 30; follow(); if (frand() < 0.3) bubbles.push_back({fish.x, fish.y, 1, -16}); });
      sfx("grow"); pushText("ゴゴゴ…", 80, 60, 1.0, 0xffd23a, true);
      real x1 = fish.x, y1 = fish.y;
      co_yield tween(2.6, [this, x1, y1, follow](real p) { fish.y = y1 + (-90 - y1) * ease(p); fish.x = x1 + sin(p * 9) * 26 * (1 - p * 0.5); follow(); if (frand() < 0.4) fx.push_back(mkFx(FX_STAR, fish.x + rnd(-10, 10), fish.y + 12, T, 0.5)); });
      fish.rot = 0; fish.vis = false; co_yield 0.8;
      break;
    }
    case C_GOLDEN:   // 純金になって、ずしん
      fish.eyes = "closed"; sfx("fanfare");
      for (int i = 0; i < 14; i++) fx.push_back(mkFx(FX_STAR, fish.x + rnd(-24, 24), fish.y + rnd(-14, 14), T + i * 0.08, 0.6));
      co_yield 1.4; fish.eyes = "x";
      co_yield settleY(FLOOR - 8, 0.7); sfx("koton"); fish.sq = 1; co_yield 1.0;
      break;
    case C_HERMIT:   // 人間不信で砂の中へ
      sfx("splash"); fish.x = 80;
      co_yield 3.5;
      break;
    case C_GIANT: {   // ガラスを内側から押す → ミシッ … パリーン！ 水がふき出して抜けていく
      static const real pts[4][2] = {{30, 66}, {128, 150}, {44, 182}, {122, 58}};
      // 2026-12-21: 変身した絵のまま、3 回に分けて画面いっぱいまで大きくなる（ぐっ・ぐっ・ぐぐーっ）
      if (fish.asset) {
        static const real SC[3] = {2.2, 2.7, 3.2};
        real x0 = fish.x, y0 = fish.y;
        for (int k = 0; k < 3; k++) {
          real s0 = fish.assetScale ? fish.assetScale : 1, s1 = SC[k];
          sfx("grow"); pushText(k < 2 ? "ぐっ" : "ぐぐーっ", 80, 36, 0.8, 0xffffff);
          co_yield tween(k < 2 ? 0.45 : 0.9, [this, s0, s1, x0, y0](real p) {
            real e = ease(p); fish.assetScale = s0 + (s1 - s0) * e;
            fish.x = x0 + (88 - x0) * e; fish.y = y0 + (128 - y0) * e;   // 絵の中心は右寄り（ax 0.59）なので少し右へ
          });
          shakeAmp = 1; fish.sq = 0.8; co_yield 0.25; shakeAmp = 0; co_yield 0.2;
        }
      }
      for (int k = 0; k < 4; k++) {
        fish.ox = k % 2 ? 2 : -2; sfx("bonk"); shakeAmp = 1;
        cracks.push_back({pts[k][0], pts[k][1], 0.55});
        pushText("ミシッ", pts[k][0], pts[k][1] - 14, 0.8, 0xffffff);
        co_yield 0.5; shakeAmp = 0; fish.ox = 0; co_yield 0.1;
      }
      sfx("zap"); sfx("splash"); shakeAmp = 2; { Fx f; f.k = FX_FLASH; f.t = T; f.d = 0.12; fx.push_back(f); }
      pushText("パリーン！", 80, 40, 1.6, 0xffd23a);
      for (auto& c : cracks) c.size = 1.25;
      drainY = WATER;
      co_yield tween(2.6, [this](real p) {
        drainY = WATER + (150 - WATER) * ease(p);
        if (p > 0.15) shakeAmp = 0;
        for (auto& c : cracks) if (c.y > drainY - 4 && frand() < 0.9) { real sd = c.x < 80 ? -1 : 1; fx.push_back(dropFx(c.x, c.y + rnd(-3, 3), sd * rnd(30, 70), rnd(-30, 5), T, 0.5)); }
      });
      shakeAmp = 0; pushText("すかすか…", 80, 168, 1.4, 0xffffff);
      co_yield 1.2;
      break;
    }
    default: {   // oldage（ほかの結末もこれ）
      fish.eyes = "sleepy";
      for (int k = 0; k < 2; k++) { sfx("yawn"); if (!k) pushText("ふぉっふぉっ…", fish.x, fish.y - 30, 1.0, 0xffffff); co_yield tween(0.8, [this](real p) { fish.oy = jround(sin(p * JS_PI * 4) * 1.4); }); }
      fish.oy = 0; pushText("ありがとう…", fish.x, fish.y - 28, 2.2, 0xffffff);
      for (int i = 0; i < 12; i++) fx.push_back(mkFx(FX_STAR, fish.x + rnd(-30, 30), fish.y + rnd(-26, 14), T + i * 0.14, 0.6));   // やわらかい光につつまれる
      co_yield 1.8;
      hasSoul = true; soulX = fish.x; soulY = fish.y - 6;
      real sx0 = soulX, sy0 = soulY, y0 = fish.y, ty = WATER + 10;
      fish.eyes = "x"; sfx("death");
      fish.opts.setb(F_flip, true);
      co_yield tween(3.0, [this, sx0, sy0, y0, ty](real p) {
        fish.y = y0 + (ty - y0) * ease(p);
        real q = jmin(1.0, p * 3.0 / 2.6);
        soulY = sy0 - q * 90; soulX = sx0 + sin(q * 8) * 5;
        if (q >= 1) hasSoul = false;
      });
      hasSoul = false;
      break;
    }
  }
  co_return 0;
}

// 成長の演出（ブラウザ版にはない。本体版だけ）：大きさの段階が上がったら光って「おおきくなった！」
void Game::growFx(int stage) {
  stageAt = T;
  sfx("grow");
  { Fx f; f.k = FX_FLASH; f.t = T; f.d = 0.1; fx.push_back(f); }
  for (int i = 0; i < 10; i++) fx.push_back(mkFx(FX_STAR, fish.x + rnd(-22, 22), fish.y + rnd(-14, 14), T + i * 0.06, 0.6));
  pushText(stage >= 3 ? "りっぱになった！" : "おおきくなった！", fish.x, fish.y - 24, 1.6, 0xffd23a);
  fish.sq = 1.2;
}

// ---------------- しぐさ ----------------
enum GestK { GK_LOOK, GK_YAWN, GK_HICCUP, GK_BUBBLES, GK_SHOWOFF, GK_DANCE, GK_NIBBLE, GK_SNEEZE, GK_BONK, GK_NAP };
void Game::startGesture() {
  Fish& s = g->s;
  std::vector<int> pool;
  auto add = [&](int k, int w) { for (int i = 0; i < w; i++) pool.push_back(k); };
  add(GK_LOOK, 3); add(GK_YAWN, 2); add(GK_HICCUP, 2); add(GK_BUBBLES, 3); add(GK_BONK, 2); add(GK_NIBBLE, 2);
  if (!(T < restUntil)) add(GK_NAP, 2);   // 2026-12-22：うたた寝（ひとやすみ中はしない）
  add(GK_DANCE, s.stress <= 30 ? 3 : 1); add(GK_SHOWOFF, 2); add(GK_SNEEZE, 2); if (s.dirt >= 1) add(GK_SNEEZE, 4);
  Persona pe = s.persona;
  if (pe == SHOWOFF) { add(GK_SHOWOFF, 3); add(GK_DANCE, 3); add(GK_LOOK, 2); }
  if (pe == CLINGY) add(GK_LOOK, 3);
  if (pe == NEAT && s.dirt >= 1) add(GK_SNEEZE, 3);
  int k = pool[(int)(frand() * pool.size())];
  for (int i = 0; i < 5 && k == lastGest; i++) k = pool[(int)(frand() * pool.size())];
  lastGest = k;
  fish.cruise = false; fish.wps.clear();
  gest.it = gesture(k); gest.wait = 0; gest.cond = nullptr; gest.live = true; gest.gen++;
}
Co Game::gesture(int k) {
  auto hold = [this] { fish.tx = fish.x; fish.ty = fish.y; };
  auto go = [this](real x, real y, real sp) {
    fish.free = true; fish.cruise = false; fish.speed = sp; fish.turn = 5; fish.tx = clampd(x, 24, 136); fish.ty = clampd(y, 36, FLOOR - 4);
    return Until([this] { return hypot(fish.x - fish.tx, fish.y - fish.ty) < 3; });
  };
  switch (k) {
    case GK_LOOK:
      hold(); fish.ex = EX("front=true"); co_yield 0.5;
      fish.ex = EX("front=true eyes=sparkle mouth=grin blush=true mark=heart"); fish.sq = 0.8; sfx("pet"); co_yield 1.2;
      fish.ex = EX("front=true eyes=closed mouth=smile blush=true"); co_yield 0.6;
      break;
    case GK_YAWN:
      hold(); fish.ex = EX("eyes=closed mouth=o"); co_yield 0.3;
      sfx("yawn"); fish.ex = EX("eyes=closed mouth=yawn sy=1.15 sx=0.92"); co_yield 0.9;
      fish.ex = EX("eyes=teary mouth=smile"); co_yield 0.5;
      break;
    case GK_HICCUP: {
      hold(); CauseId acc = T < restUntil ? C_NONE : g->gestureAccident(G_HICCUP);
      for (int i = 0; i < 3; i++) {
        co_yield rnd(0.4, 0.8);
        if (acc >= 0 && i == 2) { busy = true; startTask(suddenDeath(acc)); co_return 0; }
        sfx("hic"); fish.sq = 1; fish.ex = EX("eyes=surprised mouth=o mark=!");
        bubbles.push_back({fish.x + fish.face * 20, fish.y, 2, -16});
        co_yield tween(0.25, [this](real p) { fish.oy = -jround(sin(p * JS_PI) * 5); });
        fish.ex = EX("mouth=wavy brows=worried");
      }
      co_yield 0.4;
      break; }
    case GK_SNEEZE: {
      hold(); fish.ex = EX("eyes=closed mouth=o sx=0.9 sy=1.1"); co_yield 0.4;
      fish.ex = EX("eyes=closed mouth=o sx=0.85 sy=1.15"); co_yield 0.35;
      sfx("sneeze"); fish.sq = 1.2; fish.ex = EX("eyes=closed mouth=yawn sx=1.2 sy=0.85");
      for (int i = 0; i < 6; i++) bubbles.push_back({fish.x + fish.face * 22, fish.y + rnd(-3, 3), 1.0 + (i % 2), rnd(-20, -10)});
      { CauseId acc = T < restUntil ? C_NONE : g->gestureAccident(G_SNEEZE); if (acc >= 0) { busy = true; startTask(suddenDeath(acc)); co_return 0; } }
      real x0 = fish.x; co_yield tween(0.3, [this, x0](real p) { fish.x = x0 - fish.face * 10 * ease(p); });
      fish.ex = EX("eyes=side brows=down mouth=wavy"); co_yield 0.8;
      break; }
    case GK_BUBBLES:
      hold();
      for (int i = 0; i < 3; i++) {
        fish.ex = EX("mouth=o cheeks=true"); co_yield 0.35;
        sfx("bubble"); fish.ex = EX("mouth=o");
        bubbles.push_back({fish.x + fish.face * 21, fish.y - 2, 2.0 + i, -10}); co_yield 0.3;
      }
      fish.ex = EX("eyes=closed mouth=smile mark=note"); co_yield 0.7;
      break;
    case GK_NAP: {   // うたた寝：ボタン（ふれあい）で起こせば必ず起きる。起こさないと、ある確率で「起きなかった」
      hold(); fish.ex = EX("eyes=closed mouth=o"); co_yield 0.3;
      sfx("yawn"); fish.ex = EX("eyes=closed mouth=yawn sy=1.15 sx=0.92"); co_yield 0.9;
      fish.ex = EX("eyes=closed mouth=smile");
      napping = true; napWoke = false;
      real y0 = fish.y, t0 = T; real ty = jmin(FLOOR - 20.0, y0 + 26);
      int zi = 0;
      co_yield Until([&] {
        real p = jmin(1.0, (T - t0) / NAP_LEN);
        fish.y = y0 + (ty - y0) * ease(p); fish.tx = fish.x; fish.ty = fish.y;
        fish.sy = 1 + sin(T * 2.2) * 0.04;   // すう、はく
        if (T - t0 > zi * 1.1) { zi++; pushText(zi % 2 ? "z" : "Z", fish.x + fish.face * 10 + zi % 3 * 2, fish.y - 16, 1.0, 0xffffff); }
        return napWoke || T - t0 > NAP_LEN;
      });
      napping = false; fish.sy = 1;
      if (napWoke) {   // 起こしてもらった
        sfx("pet"); fish.sq = 1; fish.ex = EX("eyes=surprised mouth=o mark=!"); pushText("おきた！", fish.x, fish.y - 24, 0.9, 0xffffff);
        co_yield 0.5; fish.ex = EX("eyes=happy mouth=grin blush=true"); co_yield 0.7;
        break;
      }
      { CauseId acc = g->napAccident(); if (acc >= 0) { busy = true; startTask(suddenDeath(acc)); co_return 0; } }
      fish.ex = EX("eyes=teary mouth=yawn"); sfx("yawn"); co_yield 0.8;   // 自分で起きた
      break; }
    case GK_BONK: {
      int side = fish.x < 80 ? -1 : 1;
      fish.ex = EX("eyes=closed mouth=grin");
      co_yield go(side < 0 ? 24 : 136, fish.y, 95);
      { CauseId acc = T < restUntil ? C_NONE : g->gestureAccident(G_BONK); if (acc >= 0) { busy = true; startTask(suddenDeath(acc)); co_return 0; } }
      sfx("bonk"); fish.ex = EX("eyes=x mouth=o sx=0.75 sy=1.15 mark=anger");
      { Fx f; f.k = FX_STAR; f.x = fish.x + side * 22; f.y = fish.y - 4; f.t = T; f.d = 0.6; fx.push_back(f); }
      co_yield 0.35;
      fish.ex = EX("eyes=teary brows=worried mouth=wavy");
      real x0 = fish.x; co_yield tween(0.4, [this, x0, side](real p) { fish.x = x0 - side * 14 * ease(p); });
      hold(); co_yield 0.9;
      break; }
    case GK_NIBBLE: {
      bool right = frand() < 0.5;
      co_yield go(right ? 112 : 48, rnd(170, 190), 45);
      fish.dir = right ? 1 : -1; co_yield 0.3;
      for (int i = 0; i < 3; i++) { fish.ex = EX("mouth=o"); co_yield 0.2; fish.ex = EX("cheeks=true"); fish.chewUntil = T + 0.5; sfx("mogu"); co_yield 0.55; }
      fish.ex = EX("eyes=closed mouth=tongue mark=note"); co_yield 0.8;
      break; }
    case GK_DANCE:
      hold(); fish.free = false; sfx("dance");
      fish.ex = EX("eyes=closed mouth=grin mark=note blush=true");
      co_yield tween(1.6, [this](real p) { fish.oy = -jround(fabs(sin(p * JS_PI * 4)) * 6); fish.rot = sin(p * JS_PI * 4) * 0.25; if ((int)(p * 8) % 2) fish.sq = 0.6; });
      fish.rot = 0; fish.oy = 0;
      fish.dir = -fish.dir; co_yield 0.3; fish.dir = -fish.dir; co_yield 0.3;
      fish.free = true; hold(); fish.ex = EX("eyes=sparkle mouth=grin"); co_yield 0.5;
      break;
    default:
      co_yield gShowOff();
      break;
  }
  co_return 0;
}
real Game::mouthDX() const {
  static const real DX[4] = {18, 14, 16, 19};   // 0 は使わない。口を開けた絵の唇の先
  return useSpriteFish ? DX[stageNow()] : 18;
}
real Game::mouthDY() const {
  static const real DY[4] = {4, 2, 3, 4};   // 唇の真ん中
  return useSpriteFish ? DY[stageNow()] : 4;
}
// 向きを変えている途中のコマ（game_draw.cpp の turnF）：0・4 横、1・3 斜め（横を縮める）、2 正面
static int turnFrame(const FishSt& f) { return f.turnP > 0 ? (int)jmin(4.0, jround(f.turnP * 4)) : 0; }
real Game::mouthX() const {
  if (!useSpriteFish) return fish.x + fish.dir * 18;
  int tf = turnFrame(fish);
  if (tf == 2) return fish.x;
  int f = tf > 2 ? fish.dir : fish.face;
  return fish.x + f * mouthDX() * (tf ? 0.71 : 1);
}
real Game::mouthY() const {
  if (!useSpriteFish) return fish.y + 4;
  static const real FY[4] = {4, 1, 2, 2};   // 正面の絵の唇の真ん中
  return fish.y + (turnFrame(fish) == 2 ? FY[stageNow()] : mouthDY());
}
Co Game::gShowOff() {
  fish.tx = fish.x; fish.ty = fish.y; fish.free = false; fish.ex = EX("eyes=smug brows=up mouth=smile"); co_yield 0.3;
  sfx("jump"); real y0 = fish.y, x0 = fish.x;
  co_yield tween(0.9, [this, x0, y0](real p) { real a = p * JS_PI * 2; fish.rot = -fish.face * a; fish.x = x0 + fish.face * sin(a) * 10; fish.y = y0 - (1 - cos(a)) * 10; });
  fish.rot = 0; fish.x = x0; fish.y = y0; fish.sq = 1; fish.ex = EX("eyes=smug brows=up mouth=grin mark=heart");
  fish.free = true; fish.tx = fish.x; fish.ty = fish.y; co_yield 0.9;
  co_return 0;
}
Co Game::gLeftover() {
  for (int k = 0; k < 9; k++) {
    auto left = leftovers();
    if (left.empty() || g->s.satiety + 1 > SATIETY_MAX) break;
    std::stable_sort(left.begin(), left.end(), [&](Pellet* a, Pellet* b) { return hypot(a->x - fish.x, a->y - fish.y) < hypot(b->x - fish.x, b->y - fish.y); });
    Pellet* p0 = left[0]; p0->mine = true; p0->left = true; real t0 = T;
    const Batch* key = p0->batch.get(); real kph = p0->ph0;
    fish.free = true; fish.cruise = false; fish.speed = 55; fish.turn = 8; fish.eyes = "wide";
    co_yield Until([this, key, kph, t0] {
      Pellet* p = findPellet(pellets, key, kph);
      if (!p) return true;
      int side = p->x - 20 < 26 ? -1 : p->x + 20 > 134 ? 1 : (p->x > fish.x ? 1 : -1);
      if (fabs(fish.x - (p->x - side * 20)) < 10) fish.dir = side;
      fish.tx = clampd(p->x - side * mouthDX(), 25, 135); fish.ty = clampd(p->y - mouthDY(), 35, FLOOR + 2);
      if (T - t0 > 4) { p->x += (mouthX() - p->x) * 0.3; p->y += (mouthY() - p->y) * 0.3; }
      return fabs(mouthX() - p->x) < 8 && fabs(mouthY() - p->y) < 8;
    });
    Pellet* pp = findPellet(pellets, key, kph);
    if (!pp) continue;
    if (useSpriteFish) {   // 上と同じ：粒を唇の前に寄せてから食べる
      pp->x = mouthX(); pp->y = mouthY(); pp->vy = 0; pp->atMouth = true; fish.mouthS = "o";
      co_yield 0.07;
      pp = findPellet(pellets, key, kph);
      if (!pp) { fish.mouthS = nullptr; continue; }
    }
    pellets.erase(pellets.begin() + (pp - pellets.data()));
    fish.mouthS = "o"; sfx("eat"); fish.sq = 1; fish.eatT = T; fish.eyes = "normal";
    EatResult e = g->eatPellet();
    co_yield 0.08; fish.mouthS = nullptr; fish.mouth = 0; fish.chewUntil = T + 0.5; setTimeoutT([] { sfx("mogu"); }, 0.05);
    if (e.poop) poops.push_back({fish.x - fish.dir * 24, fish.y + 4, 8});
    co_yield 0.55;
  }
  fish.eyes = "normal";
  co_return 0;
}

}  // namespace kingyo
