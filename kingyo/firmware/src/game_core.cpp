// game_core.cpp — main.js の 状態・入力・進行・更新（演出の中身は game_act.cpp、描画は game_draw.cpp）
#ifdef ARDUINO
#include <Arduino.h>
#endif
#include <new>
#include "game.h"
#include "game_util.h"
#include "audio.h"
#include "sprites.h"
#include "jsmath.h"
#include <algorithm>
#include <unordered_map>

namespace kingyo {

static const real COMBO_WIN = 0.12;

// 乱数（Math.random）
static uint32_t rs = 0x9e3779b9u;
void seedRandom(uint32_t s) { rs = s ? s : 1; }
real frand() { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return (rs >> 8) / 16777216.0; }
static double logicRng(void*) { return frand(); }

// ex の書き方を短く（"eyes=closed mouth=o" → Opts）
const Opts& EX(const char* spec) {
  static std::unordered_map<const char*, Opts*> cache;
  auto it = cache.find(spec); if (it != cache.end()) return *it->second;
  Opts* o;
#ifdef ARDUINO   // 1 つ約 1.3KB が 150 種ほどたまる。内蔵 RAM に置くと空きが減り、金魚の絵のキャッシュが毎回捨てられて遅くなる → PSRAM に置く
  void* m = ps_malloc(sizeof(Opts)); o = m ? new (m) Opts() : new Opts();
#else
  o = new Opts();
#endif
  o->parse(spec); cache[spec] = o; return *o;
}

static const char* const FISH_COLORS[6] = {"orange", "lime", "pink", "yellow", "sky", "purple"};
#ifdef KINGYO_FLOAT
static const real AIR_RATE = 3.5;   // 本体：エアストーンの泡は毎秒 7 → 3.5（軽くするため）
#else
static const real AIR_RATE = 7;
#endif

Game::Game() {
  g = new Logic(logicRng, nullptr, logicRng, nullptr);
  treasures = {{"pebble", 62, FLOOR + 5}, {"pebble", 116, FLOOR + 6}};
  for (int i = 0; i < WN; i++) waveH[i] = waveV[i] = 0;
  wavesCalm = true;
#ifdef KINGYO_FLOAT
  const int NBOOT = 140;   // 本体：起動の泡は 400 → 140（画面ぜんぶが毎コマ変わるので重い）
#else
  const int NBOOT = 400;
#endif
  for (int i = 0; i < NBOOT; i++) bootBubbles.push_back({frand() * W, frand() < 0.15 ? 6 + (real)(int)(frand() * 6) : 1 + (real)(int)(frand() * 4), 140 + frand() * 220, frand() * 1.1, 3 + frand() * 4, frand() * 6});
}

int Game::stageNow() const { real gg = g->s.gauge / GAUGE_MAX; return gg < 0.36 ? 1 : gg < 0.72 ? 2 : 3; }

// 遊んでいる間は文字を使わない。f＝ui.cpp drawFormula の式（"@heart +1" など）。big＝数字と記号を大きく
void Game::pushSym(const std::string& f, real x, real y, real d, bool big, real t) {
  Fx q; q.k = FX_SYM; q.s = f; q.x = x; q.y = y; q.t = std::isnan(t) ? T : t; q.d = d; q.big = big; fx.push_back(q);
}
const char* personaIcon(int p) {   // 性格 → アイコン（はらぺこ・ふれあい・よごれ・いらいら・うたた寝・おんぷ）
  static const char* const I[PERSONA_COUNT] = {"@hungry", "@touch", "@dirty", "@angry", "@zzz", "@note"};
  return p >= 0 && p < PERSONA_COUNT ? I[p] : "";
}

// ---------------- タスク ----------------
static std::vector<Co> graveyard;
void Game::startTask(Co&& c) {
  if (task.it.valid()) graveyard.push_back(std::move(task.it));   // 動いている最中かもしれないので、消すのはフレームの頭で
  task.it = std::move(c); task.wait = 0; task.cond = nullptr; task.live = true; task.gen++;
}
void Game::stepTask(Task& tk, real dt, bool isMain) {
  if (!tk.live) return;
  if (tk.wait > 0) { tk.wait -= dt; if (tk.wait > 0) return; }
  if (tk.cond) { if (!(*tk.cond)()) return; tk.cond = nullptr; }
  int gen = tk.gen;
  for (int guard = 0; guard < (isMain ? 50 : 20); guard++) {
    Co::Step r = tk.it.next();
    if (!tk.live || tk.gen != gen) return;
    if (r.done) {
      tk.live = false;
      if (!isMain) endGesture();
      return;
    }
    if (r.kind == 1) { if (r.wait > 0) { tk.wait = r.wait; return; } }
    else if (r.kind == 2) { if (!(*r.cond)()) { tk.cond = r.cond; return; } }
  }
}

// ---------------- 入力 ----------------
void Game::press(Button btn, bool waited) { deadT = T;   // 同時押し：餌＋網＝図鑑、掃除＋網＝メニュー。この 3 つは少しだけ待ってから効く
  audio.init();
  if (mode == M_PLAY || mode == M_DEAD) {
    if (pendingBtn >= 0 && pendingBtn != btn) {
      Button was = (Button)pendingBtn; pendingBtn = -1; pendingId++;
      if (was == B_NET || btn == B_NET) {
        Button other = was == B_NET ? btn : was;
        if (other == B_FEED) { openCombo(false); return; }
        if (other == B_CLEAN) { openCombo(true); return; }
      }
      pressNow(was);   // 組にならない：前の分を先に
    }
    if (btn != B_TOUCH && !waited) {
      pendingBtn = btn; int id = ++pendingId;
      setTimeoutT([this, btn, id] { if (pendingId == id) { pendingBtn = -1; pressNow(btn); } }, COMBO_WIN);
      return;
    }
  }
  pressNow(btn);
}
void Game::openCombo(bool menu) {
  audio.init(); deadT = T; if (!comboMode()) return;
  if (menu) { menuFrom = mode; mode = M_MENU; titlePage = 1; sfx("card"); } else openZukan(mode);
}
void Game::openZukan(int from) {
  zukanFrom = from; mode = M_ZUKAN; zukanDetail = false; zukanCur = causeId >= 0 ? causeId : 0; sfx("card");
}
void Game::pressNow(Button btn) {
  if (mode == M_MENU) { pressTitle(btn); return; }
  if (mode == M_ROLL) { pressRoll(); return; }
  if (mode != M_ZUKAN) g->press(btn, T);   // 図鑑とメニューは時間が止まっているので、連打（バグった）に数えない
  if (ev && !evResult && mode == M_PLAY) {   // 特殊イベント中は、押したボタンで結果が決まる
    if (evT0 <= 0) return;                       // ボタンの絵が出る前に押したものは数えない（前は、まちがいとして死んでいた）
    if (btn == evNeed) evResult = 1; else if (evMiss) evResult = 2; else { evMiss = true; sfx("nope"); fish.surpT = T; }   // 1 回目のまちがいは注意だけ
    return;
  }
  if (mode == M_TITLE) {   // 網＝メニュー、ほか＝スタート
    if (bootT >= 0) return;
    pressTitle(btn); return;
  }
  if (mode == M_BOOT) return;
  if (mode == M_CARD) {
    if (T - cardT < 4) return;
    if (btn == B_NET) openZukan(M_CARD); else if (rollPending) startRoll(rollPending == 2); else bubbleWipe();
    return;
  }
  if (mode == M_ZUKAN) {
    int n = ZUKAN_N, at = zukanPos(zukanCur);   // 消した死に方のマスはとばす
    if (btn == B_FEED) { zukanCur = zukanAt((at + n - 1) % n); sfx("blink"); }
    else if (btn == B_TOUCH) { zukanCur = zukanAt((at + 1) % n); sfx("blink"); }
    else if (btn == B_CLEAN) { int Cc = 6; /* card.cpp drawZukan の列の数（ZK_COLS）と同じ */ zukanCur = zukanAt(at + Cc < n ? at + Cc : at % Cc); sfx("blink"); }
    else { mode = zukanFrom >= 0 ? (Mode)zukanFrom : M_CARD; zukanFrom = -1; sfx("blink"); }
    zukanDetail = false;
    return;
  }
  if (mode == M_DEAD) { if (btn == B_NET) { if (netReady) collect(); else netQueued = true; } return; }
  if (mode != M_PLAY) return;
  if (napping) { napWoke = true; return; }   // うたた寝中：どのボタンでも（ふれあいでも）必ず起きる
  if (btn == B_TOUCH && visTouchable()) { touchVisitor(); return; }   // お客さんがいる間のふれあいは、お客さんへ
  if (btn == B_NET) { if (!busy) runAction(B_NET); return; }
  if (btn == B_FEED && feeding) { int n = 0; for (auto& p : pellets) (void)p, n++; if (g->canFeed(n)) dropBatch(); else sfx("nope"); return; }
  if (busy) { queued = btn; return; }
  runAction(btn);
}

// 途中のメニュー（M_MENU）も同じ画面を使う。
// スタート画面：網でメニュー（言語・あそびかた・初期化）。10 匹育てるまでは、スタートの前にあそびかたを 2 枚
void Game::pressTitle(Button btn) {
  titleT = T; sfx("blink");
  if (mode == M_TITLE) {   // 隠しコマンド：網（緑）を 6 回続けて（1 回ごとに 1.2 秒以内）→ エンドロール。メニューが開いて閉じるだけなので、途中でやめても何も起きない
    secretN = btn == B_NET && titlePage <= 1 ? (T - secretT < 1.2 ? secretN + 1 : 1) : 0; secretT = T;
    if (secretN >= 6) { secretN = 0; startRoll(true); return; }
  }
  switch (titlePage) {
    case 0:
      if (btn == B_NET) { titlePage = 1; return; }
      if (g->fishNo < 10) { titlePage = 2; helpPage = 0; helpStart = true; return; }
      boot(); return;
    case 1:
      if (btn == B_FEED) { gLang = (gLang + 1) % LANG_N; if (onSave) onSave(*g); }
      else if (btn == B_CLEAN) { titlePage = 2; helpPage = 0; helpStart = false; }
      else if (btn == B_TOUCH) { if (mode != M_MENU) { titlePage = 3; resetAskT = T; } else if (canTitle()) toTitle(); else sfx("nope"); }   // 初期化はスタート画面だけ。途中のメニューでは「タイトルにもどる」
      else { titlePage = 0; if (mode == M_MENU) mode = menuFrom; }
      return;
    case 2: if (!helpPage) { helpPage = 1; return; } if (helpStart) { titlePage = 0; boot(); } else titlePage = 1; return;
    case 3:   // 開いたボタン（ふれあい）と、消すボタン（掃除）はちがう色。続けて押してしまっても消えない
      if (btn == B_CLEAN && T - resetAskT < 1) return;   // 同時押しやボタンの連打が少しずれただけで記録が消えないように、1 秒は受けつけない
      if (btn == B_CLEAN) { resetSave(); sfx("death"); titlePage = 4; } else if (btn == B_NET) titlePage = 1;
      return;
    default: titlePage = 0; return;
  }
}
// 途中のメニューの「タイトルにもどる」（ユーザーの希望 2026-12-24）。育てている途中の金魚はいなくなる（途中の金魚は残さない、というユーザーの決定どおり）
// 死に際・網ですくっている間は選べない（死因がまだ図鑑に入っていないので、記録がもれてしまう）
bool Game::canTitle() const { return mode == M_MENU && (menuFrom == M_PLAY || (menuFrom == M_DEAD && netReady)); }
void Game::toTitle() {
  if (menuFrom == M_DEAD && causeId >= 0) { int n0 = g->zukanCount(), lv0 = n0 / DECOR_STEP; g->record(causeId); rollCheck(n0); if (g->zukanCount() / DECOR_STEP > lv0) decorNews = g->zukanCount() / DECOR_STEP; if (onSave) onSave(*g); }   // 死んだあと、すくう前にもどった：図鑑には入れる
  if (rollPending) { startRoll(rollPending == 2); return; }   // 30・40 種目だった：エンドロールを見てからスタート画面へ
  goTitle();
}
void Game::stopMain() {   // 動いている演出・タイマー・押しかけのボタンを止める
  if (task.it.valid()) graveyard.push_back(std::move(task.it));
  task.live = false; task.gen++; timers.clear(); pendingBtn = -1; pendingId++;
}
void Game::goTitle() {
  stopMain();
  resetScene(); g->s.phase = ALIVE; g->s.cause = C_NONE; for (int i = 0; i < WN; i++) waveH[i] = waveV[i] = 0; wavesCalm = true;
  causeId = C_NONE; bootT = -1; titlePage = 0; titleT = T; mode = M_TITLE; menuFrom = M_PLAY;
}
void Game::resetSave() {   // 図鑑・匹数・おみやげを消す（言語はそのまま）。スタート画面だけから呼ぶ
  g->zukan = 0; g->fishNo = 0; g->gifts = 0; causeId = C_NONE; rollPending = 0;
  if (onSave) onSave(*g);
}

// ---------------- 進行 ----------------
void Game::boot() {
  mode = M_BOOT; bootT = T; audio.setSong(nullptr); sfx("boot");
  for (int i = 0; i < 6; i++) setTimeoutT([] { sfx("bubble"); }, 0.15 + i * 0.22);
  startTask(bootTask());
}
Co Game::bootTask() {
  co_yield BOOT_T;
  Fish& s = g->s;
  if (s.phase == ENDING_PHASE && s.cause >= 0) { co_yield endingTask(s.cause); co_return 0; }
  if (s.phase == DEAD && s.cause >= 0) g->record(s.cause);
  nextFish();
  co_return 0;
}
void Game::bubbleWipe() {
  mode = M_BOOT; bootT = T; audio.setSong(nullptr); sfx("boot");
  for (int i = 0; i < 6; i++) setTimeoutT([] { sfx("bubble"); }, 0.15 + i * 0.22);
  startTask(bubbleWipeTask());
}
Co Game::bubbleWipeTask() {
  co_yield BOOT_T * 0.5;
  resetScene(); for (int i = 0; i < WN; i++) waveH[i] = waveV[i] = 0; wavesCalm = true;
  treasures = {{"pebble", 62, FLOOR + 5}, {"pebble", 116, FLOOR + 6}};
  co_yield BOOT_T * 0.5;
  nextFish();
  co_return 0;
}
static const real VISIT_P = 0.5;   // お客さんが来る金魚の割合
void Game::resetScene() {
  pellets.clear(); poops.clear(); bubbles.clear(); fx.clear(); hasThought = false; queued = -1; busy = false; feeding = false; hasHoop = hasBall = false;
  netReady = false; netQueued = false; wipes.clear(); hasWipes = false; sparkle = false;
  hasFinger = hasBrush = hasNet = false;
  hasCrack = hasSoul = hasNozzle = hasHole = false;
  babyRing = decoyGold = false; babies.clear(); cracks.clear(); drainY = 0; lastStage = 0;
  ev = false; dark = 0; shakeAmp = 0; evAt = T + rnd(28, 46);
  evKind = -1; evResult = 0; glow = false;
  balloon = false; hasCat = hasPaw = hasMpel = hasUfo = hasChef = hasGhost = false; ghostPellets.clear();
  hasHook = false; decoy.clear(); hasSun = false; heat = 0; thermo = NAN; ices.clear();
  hasCamera = hasPhoto = false;
  hasVis = visKill = false; visitAt = frand() < VISIT_P ? T + rnd(9, 18) : INFINITY;   // 来ない金魚もいる（ユーザー「お客さんが思ったより来すぎかも」2026-12-23。前は毎回来た）
  fish = FishSt();
  fish.x = 80; fish.y = -30;
  if (gest.it.valid()) graveyard.push_back(std::move(gest.it));
  gest.live = false; gest.gen++; napping = false;
  omenAt = T + rnd(14, 22); mgAt = T + rnd(18, 30);
}
void Game::nextFish() {
  resetScene(); mode = M_PLAY; busy = true; audio.setSong(nullptr);
  bool instant = g->newFish();
  if (onSave) onSave(*g);
  questT0 = T + 1;
  fish.color = FISH_COLORS[(int)(frand() * 6)];
  g->s.color = (int8_t)(std::find_if(FISH_COLORS, FISH_COLORS + 6, [&](const char* c) { return !strcmp(c, fish.color); }) - FISH_COLORS);
  startTask(nextFishTask(instant));
}
Co Game::nextFishTask(bool instant) {
  fish.vis = true; fish.free = false; fish.x = rnd(60, 100); fish.y = -20; fish.dir = frand() < 0.5 ? 1 : -1;
  co_yield tween(0.35, [this](real p) { fish.y = -20 + p * 50; });
  sfx("plop"); splash(fish.x, WATER); splashAt(fish.x, 70);
  co_yield tween(0.6, [this](real p) { real e = p * p * (3 - 2 * p); fish.y = 30 + e * 50; });
  fish.free = true; fish.tx = fish.x; fish.ty = fish.y;
  if (instant) { co_yield 0.5; co_yield suddenDeath(C_INSTANT); co_return 0; }
  Persona pe = g->s.persona;
  if (decorNews) {
    pushSym("@shine ^ " + std::to_string(decorNews), 80, 96, 2.6, true, T + 0.1);
    Fx f; f.k = FX_RAINBOW; f.t = T; f.d = 1.2; fx.push_back(f); sfx("fanfare"); decorNews = 0; co_yield 2.2;
  }
  pushSym("@baby " + std::to_string(g->fishNo) + " " + personaIcon(pe), 80, 58, 3.0, false, T + 0.3);   // 何匹目か・性格
  co_yield 2.5;
  audio.setSong("main");
  busy = false; afterAction();
  co_return 0;
}
void Game::runAction(Button b) {
  if (gest.live) endGesture();
  busy = true; fish.cruise = false; fish.turn = 3;
  startTask(actionTask(b));
}
Co Game::actionTask(Button b) {
  int res = 0;
  if (b == B_FEED) res = co_yield actFeed();
  else if (b == B_CLEAN) res = co_yield actClean();
  else if (b == B_TOUCH) res = co_yield actTouch();
  else res = co_yield actNet();
  if (res == 1) co_return 1;   // 死んだ
  busy = false;
  afterAction();
  co_return 0;
}
void Game::afterAction() {
  if (g->isFull()) { startEnding(); return; }
  if (celebrate && mode == M_PLAY) {
    celebrate = false; busy = true;
    struct L { static Co run(Game* G) { co_yield G->gShowOff(); G->fish.ex = Opts(); G->busy = false; G->afterAction(); co_return 0; } };
    startTask(L::run(this));
    return;
  }
  if (queued >= 0) { int q = queued; queued = -1; runAction((Button)q); }
}
void Game::reward(const GaugeResult& out) {
  if (out.wantMet) {
    sfx("card"); fish.sq = 1;
    int n = g->s.wantsMet;   // ゲージは増えない。GOLD_WANTS 回で、つぎのごはんに金の粒
    if (n == GOLD_WANTS) { pushSym("@want v @p_gold", 80, 150, 2.4, true); sfx("fanfare"); }
    else if (n < GOLD_WANTS) pushSym("@want " + std::to_string(n) + "/" + std::to_string(GOLD_WANTS), clampd(fish.x, 40, 120), jmin(fish.y + 26, 200.0), 1.6);   // 上は吹き出しに隠れる
    hasThought = true; thought = {"heart", T + 1.2, false};
  }
  if (out.combo) {
    sfx("fanfare"); celebrate = true; hasThought = false;
    pushSym("@food @clean @touch v", 80, 60, 1.6, false, T + 0.2);
    Fx f; f.k = FX_RAINBOW; f.t = T; f.d = 1.0; fx.push_back(f);
    lampFlash = T + 1.2;
  }
}
void Game::moodFace() {
  Fish& s = g->s; fish.ex = Opts();
  fish.eyes = "normal";
  if (T < fish.smugUntil) { fish.eyes = "smug"; fish.ex = EX("brows=up"); return; }
  if (s.satiety <= 0.01) { fish.eyes = "teary"; fish.ex = EX("mouth=pout brows=worried"); return; }
  if (s.stress >= 75) { fish.eyes = "annoyed"; fish.ex = EX("brows=angry mouth=wavy"); return; }
  if (s.dirt >= 3) { fish.eyes = "side"; fish.ex = EX("brows=down mouth=wavy"); return; }
  if (s.stress <= 10) fish.ex = EX("blush=true");
}
void Game::endGesture() {
  if (gest.it.valid()) graveyard.push_back(std::move(gest.it));
  gest.live = false; gest.gen++; napping = false;
  fish.ex = Opts(); fish.rot = 0; fish.oy = 0; fish.ox = 0; fish.turn = 3; fish.speed = 30; fish.free = true;
  if (carry) { treasures.push_back({carry, fish.x, FLOOR + 5}); carry = nullptr; }
  if (mode == M_PLAY) { fish.opts = Opts(); }
  wanderAt = 0;
}
std::vector<Pellet*> Game::leftovers() {
  std::vector<Pellet*> r;
  for (auto& p : pellets) if (!p.mine && p.y >= EAT_Y && p.rot < 4.5) r.push_back(&p);
  return r;
}

// ---------------- 波 ----------------
void Game::splashAt(real x, real power) {
  x = jround(clampd(x, 0, W));
  int rings = power >= 30 ? 3 : power >= 15 ? 2 : 1;
  for (int i = 0; i < rings; i++) { Fx f; f.k = FX_RING; f.x = x; f.t = T + i * 0.18; f.d = 0.9 + power / 80; f.r = 8 + power * 0.5; fx.push_back(f); }
  power *= 3;
  int r = (int)jmax(2.0, jround(power / 6));
  for (int i = -r; i <= r; i++) { int k = (int)x + i; if (k >= 0 && k < WN) waveV[k] += power * (1 - abs(i) / (real)(r + 1)); }
  wavesCalm = false;
}
void Game::stepWaves(real dt) {
  if (wavesCalm) return;   // 静かな水面は計算しない（0 のままなので答えは同じ）
  int n = (int)jmax(1.0, ceil(dt / 0.008)); real h = dt / n;
  const auto damp = exp(-h * 2.2);   // 前は 161 点ごとに毎回計算していた（同じ値）
  float mx = 0;
  for (int s2 = 0; s2 < n; s2++) {
    for (int i = 0; i < WN; i++) {
      float l = waveH[i > 0 ? i - 1 : i], r = waveH[i < WN - 1 ? i + 1 : i];
      waveV[i] += (-25 * waveH[i] + 500 * (l + r - 2 * waveH[i])) * h;
      waveV[i] *= damp;
    }
    for (int i = 0; i < WN; i++) waveH[i] = clampd(waveH[i] + waveV[i] * h, -6, 6);
  }
  for (int i = 0; i < WN; i++) { float a = fabsf(waveH[i]), b = fabsf(waveV[i]); if (a > mx) mx = a; if (b > mx) mx = b; }
  if (mx < 1e-4f) { for (int i = 0; i < WN; i++) waveH[i] = waveV[i] = 0; wavesCalm = true; }   // 見えないほど小さくなったら止める
}
void Game::watchSurface() {
  struct Cr { bool on; real x, y, pw; };
  Cr cs[4] = {{hasFinger, finger.x, finger.y, 26}, {hasNet, net.x, net.y + 10, 34}, {false, 0, 0, 30}, {fish.vis && !fish.inNet, fish.x, fish.y, 40}};
  for (int k = 0; k < 4; k++) {
    Cr& o = cs[k];
    if (!o.on) { hasLastY[k] = false; continue; }
    if (hasLastY[k] && (lastY[k] < WATER) != (o.y < WATER)) {
      bool down = o.y >= WATER;
      splashAt(o.x, down ? o.pw : o.pw * 0.7);
      for (int i = 0; i < (down ? 7 : 5); i++) { Fx f; f.k = FX_DROP; f.x = o.x + rnd(-8, 8); f.y = WATER; f.vx = rnd(-30, 30); f.vy = rnd(-55, -25); f.t = T; f.d = 0.7; fx.push_back(f); }
      sfx(o.pw >= 30 ? "splash" : "chapon");
    }
    lastY[k] = o.y; hasLastY[k] = true;
  }
}
void Game::splash(real x, real y) {
  splashAt(x, 30);
  for (int i = 0; i < 6; i++) { Fx f; f.k = FX_DROP; f.x = x + rnd(-6, 6); f.y = y; f.vx = rnd(-20, 20); f.vy = rnd(-40, -20); f.t = T; f.d = 0.6; fx.push_back(f); }
}
void Game::sandPuff(real x, real y, int n) {
  for (int i = 0; i < (n ? n : 8); i++) { Fx f; f.k = FX_SAND; f.x = x + rnd(-6, 6); f.y = y; f.vx = rnd(-25, 25); f.vy = rnd(-35, -12); f.t = T; f.d = 0.8; fx.push_back(f); }
}

// ---------------- 更新 ----------------
static const char* wantIcon(int w) { return w == FEED ? "food" : w == CLEAN ? "dirty" : w == TOUCH ? "heart" : nullptr; }

void Game::frame(real dt) {
  graveyard.clear();
  dt = jmin(0.1, dt);
  int n = (int)jmax(1.0, ceil(dt / 0.05));
  for (int i = 0; i < n; i++) update(dt / n);
  if (mode == M_TITLE) audio.setSong("title");   // スタート画面（あそびかた・メニューも）の曲。はじめると止まる
  audio.schedule();
}
bool Game::needRender() {
  real fno = floor(T * RENDER_HZ);
  if (fno != lastRenderFno || mode == M_TITLE || mode == M_ZUKAN || mode == M_MENU || mode == M_CARD) { lastRenderFno = fno; return true; }
  return false;
}

void Game::update(real dt) {
  if (mode == M_MENU) return;
  if (mode == M_ZUKAN && zukanFrom >= 0 && zukanFrom != M_CARD) return;
  Tacc += dt; T = (real)Tacc;
  if (mode == M_ROLL && !rollFull && T - rollT >= rollEnd()) goTitle();   // 全部の版は「またね」のまま、ボタンを押すまで残す（ユーザーの希望 2026-12-24）
  if (!deadWaiting()) deadT = T;   // 死んだ画面はすくえるようになってから、カードは出てから数える
  else if (T - deadT >= DEAD_WAIT) { menuFrom = mode; toTitle(); }   // 図鑑に入れてからもどる（30・40 種目ならエンドロールへ）
  stepTask(task, dt, true);

  if (fish.free && fish.vis) {
    real dx = fish.tx - fish.x, dy = fish.ty - fish.y, d = hypot(dx, dy);
    real burst = fish.cruise ? 0.7 + 0.6 * jmax(0.0, sin(T * 3.4)) : 1;
    real want = d > 0.3 ? fish.speed * burst * jmin(1.0, d / (fish.cruise ? 4 : 14)) : 0;
    real dvx = d > 0.3 ? dx / d * want : 0, dvy = d > 0.3 ? dy / d * want : 0;
    real k = jmin(1.0, dt * fish.turn);
    fish.vx += (dvx - fish.vx) * k; fish.vy += (dvy - fish.vy) * k;
    if (d < 2.5 && !fish.cruise) { fish.vx *= 0.8; fish.vy *= 0.8; }
    fish.x += fish.vx * dt; fish.y += fish.vy * dt;
    fish.x = clampd(fish.x, 22, 138); fish.y = clampd(fish.y, 32, FLOOR + 2);
    if (fish.vx > 4) fish.dir = 1; else if (fish.vx < -4) fish.dir = -1;
  }
  real tdur = fish.cruise ? 0.32 : 0.24;
  if (fish.dir != fish.face) { fish.turnP += dt / tdur; if (fish.turnP >= 1) { fish.face = fish.dir; fish.turnP = 0; fish.sq = jmax(fish.sq, 0.5); } }
  else if (fish.turnP > 0) fish.turnP = jmax(0.0, fish.turnP - dt / tdur);
  real spd = hypot(fish.vx, fish.vy);
  fish.sq *= exp(-dt * 7);
  real st = jmin(0.16, spd / 550);
  real wob = sin(T * 22) * fish.sq;
  fish.sx = (1 + st - 0.16 * fish.sq + 0.04 * wob) * fish.ex.nor(F_sx, 1);
  fish.sy = (1 - st * 0.6 + 0.14 * fish.sq - 0.04 * wob) * fish.ex.nor(F_sy, 1);
  fish.swimPh += dt * (3 + hypot(fish.vx, fish.vy) / 10);
  if (T > fish.blinkAt) { fish.blinkUntil = T + 0.2; fish.blinkAt = T + rnd(1.8, 4.5) + (frand() < 0.2 ? -1.6 : 0); }
  for (int i = (int)timers.size() - 1; i >= 0; i--) if (i < (int)timers.size() && T >= timers[i].t) { auto f = std::move(timers[i].f); timers.erase(timers.begin() + i); f(); }

  bool idle = mode == M_PLAY && !busy && fish.vis;
  if (!idle && gest.live) endGesture();
  if (!idle) gestAt = jmax(gestAt, T + rnd(3, 6));
  if (hasVis) gestAt = jmax(gestAt, T + 2);   // お客さんがいる間は、しぐさ（うたた寝・ガラスにぶつかる など）を始めない
  if (idle && !gest.live && T > leftAt && g->s.satiety + 1 <= SATIETY_MAX && !leftovers().empty()) {
    leftAt = T + 3; fish.wps.clear(); if (gest.it.valid()) graveyard.push_back(std::move(gest.it)); gest.it = gLeftover(); gest.wait = 0; gest.cond = nullptr; gest.live = true; gest.gen++;
  }
  if (idle && !gest.live && T > gestAt && fish.wps.empty()) {
    gestAt = T + rnd(6, 11);
    if (frand() < 0.65) startGesture();
  }
  if (idle && gest.live) stepTask(gest, dt, false);
  if (idle && !gest.live) {
    bool near = hypot(fish.tx - fish.x, fish.ty - fish.y) < 10;
    if (near && fish.cruise && !fish.wps.empty()) { auto w = fish.wps.front(); fish.wps.erase(fish.wps.begin()); fish.tx = w.first; fish.ty = w.second; }
    else if (T > wanderAt || (near && fish.cruise)) {
      fish.cruise = true; fish.turn = 2.6; fish.wps.clear();
      auto far = [&] { return fish.x < 80 ? rnd(95, 136) : rnd(24, 65); };
      auto startWps = [&] { auto w = fish.wps.front(); fish.wps.erase(fish.wps.begin()); fish.tx = w.first; fish.ty = w.second; };
      static const real WT[11] = {4, 3, 2, 1.5, 1.5, 1.5, 1.5, 1.5, 1.5, 1, 1};   // 最後の 0.6 は下で足す
      real tot = 0.6; for (real w : WT) tot += w;
      real xr = frand() * tot; int pick = 11;
      for (int i = 0; i < 11; i++) { if ((xr -= WT[i]) < 0) { pick = i; break; } }
      switch (pick) {
        case 0: fish.speed = rnd(45, 70); fish.tx = far(); fish.ty = clampd(fish.y + rnd(-100, 100), 40, 205); wanderAt = T + 3.5; break;
        case 1: fish.speed = rnd(85, 110); fish.turn = 4.5; fish.tx = far(); fish.ty = rnd(40, 200); wanderAt = T + 2.5; break;
        case 2: { fish.speed = rnd(55, 70); fish.turn = 5;
          int dir = fish.x < 80 ? 1 : -1; real y0 = clampd(fish.y, 70, 170);
          for (int k2 = 1; k2 <= 4; k2++) fish.wps.push_back({clampd(fish.x + dir * k2 * 24, 24, 136), y0 + (k2 % 2 ? -26 : 26)});
          startWps(); wanderAt = T + 5; break; }
        case 3: { fish.speed = rnd(50, 65); fish.turn = 5;
          real cx = clampd(fish.x, 50, 110), cy = clampd(fish.y, 80, 160), rr = 28; int s0 = frand() < 0.5 ? 1 : -1;
          for (int k2 = 1; k2 <= 8; k2++) { real a = s0 * k2 * JS_PI / 4; fish.wps.push_back({cx + sin(a) * rr, cy - (1 - cos(a)) * rr * 0.8 + rr * 0.4}); }
          startWps(); wanderAt = T + 6; break; }
        case 4: { fish.speed = rnd(45, 60); fish.turn = 4.5;
          real cy = clampd(fish.y, 80, 160);
          real P8[8][2] = {{50, cy - 22}, {30, cy}, {50, cy + 22}, {80, cy}, {110, cy - 22}, {130, cy}, {110, cy + 22}, {80, cy}};
          for (auto& q : P8) fish.wps.push_back({q[0], q[1]});
          startWps(); wanderAt = T + 8; break; }
        case 5: { real x = fish.x < 80 ? 26 : 134; bool up = fish.y > 120;
          fish.speed = rnd(40, 55); fish.turn = 4;
          fish.wps.push_back({x, fish.y}); fish.wps.push_back({x, up ? 50 : 195}); fish.wps.push_back({clampd(x + (x < 80 ? 30 : -30), 24, 136), up ? 60 : 185});
          startWps(); wanderAt = T + 6; break; }
        case 6: { fish.speed = 18; fish.turn = 2; real x = fish.x;
          fish.tx = clampd(x + fish.dir * 10, 24, 136); fish.ty = clampd(fish.y + 50, 40, 190);
          setTimeoutT([this] { if (fish.cruise && !gest.live && !busy) { fish.speed = 95; fish.turn = 5; fish.wps.clear(); fish.tx = clampd(fish.x + fish.dir * 30, 24, 136); fish.ty = 50; fish.sq = 0.8; } }, 3.2);
          wanderAt = T + 5; break; }
        case 7: { fish.cruise = false; fish.speed = 12; fish.tx = fish.x; fish.ty = fish.y; wanderAt = T + 2.2;
          for (real t : {0.5, 1.2, 1.8}) setTimeoutT([this] { if (!gest.live && !busy && mode == M_PLAY) fish.dir = -fish.dir; }, t);
          break; }
        case 8: {
          Bubble* b = nullptr;
          for (auto& q : bubbles) if (q.amb && q.y > 80 && (!b || fabs(q.x - fish.x) < fabs(b->x - fish.x))) b = &q;
          if (!b) { fish.speed = rnd(45, 70); fish.tx = far(); fish.ty = rnd(50, 190); wanderAt = T + 3; break; }
          fish.speed = 55; fish.turn = 6;
          for (int k2 = 0; k2 < 4; k2++) fish.wps.push_back({clampd(b->x - fish.dir * 16, 24, 136), clampd(b->y - 20 - k2 * 18, 40, 200)});
          startWps(); wanderAt = T + 4; break; }
        case 9: fish.speed = rnd(45, 60); fish.tx = rnd(30, 130); fish.ty = rnd(34, 42); wanderAt = T + 3; break;
        case 10: fish.speed = rnd(40, 55); fish.tx = rnd(30, 130); fish.ty = rnd(192, FLOOR - 6); wanderAt = T + 3; break;
        default: fish.cruise = false; fish.speed = 14; fish.tx = clampd(fish.x + rnd(-6, 6), 25, 135); fish.ty = clampd(fish.y + rnd(-4, 4), 40, 200); wanderAt = T + rnd(0.6, 1.2); break;
      }
    }
    fish.mouth = (sin(T * 3) > 0.6) ? 1 : 0; fish.mouthS = nullptr;
    moodFace();
  }
  if (idle) {
    Fish& s = g->s;
    if (s.want != lastWant) { lastWant = s.want; hintAt = T; }
    if (T > hintAt) {
      bool urgent = s.wantScore >= 0.7;
      hintAt = T + (urgent ? rnd(2.5, 3.5) : rnd(5, 8));
      const char* icon = s.want == CARE_NONE ? (frand() < 0.4 ? "note" : nullptr) : wantIcon(s.want);
      if (icon && !(hasThought && thought.until > T)) { hasThought = true; thought = {icon, T + (urgent ? 2 : 2.5), urgent}; }
    }
  }
  { bool wait = idle && !hasVis && pendingBtn < 0; if (g->tick(dt, idle, wait).grew) { sfx("blink"); pushSym("@clock", fish.x, fish.y - 24, 1.0); } }   // 放置で 1 マス。お客さんがいる間（ハート待ち）は数えない
  // 時間で育ってゲージが満タンになったときも、ボタンを待たずに結末を始める（前はおせわの後にしか見ていなかった）
  if (mode == M_PLAY && !busy && !ev && !hasVis && g->isFull()) { if (gest.live) endGesture(); startEnding(); }
  if (mode == M_PLAY) {
    uint8_t got = g->checkQuests();
    // お題（おせわの回数）を達成したら、文字は出さずにアイコンの ✓ を光らせて音だけ鳴らす
    if (got) { questFlash = T; questGot = got; sfx("blink"); }
    if (got && g->s.questN == 3 && g->allQuests()) { questAllT = T; sfx("fanfare"); }   // 目標の結末（questN 1）は ✓ が光るだけ
  }
  if (mode == M_PLAY && audio.song() && strcmp(audio.song(), "card")) {
    if (!(T < songCheckAt)) {
      songCheckAt = T + 3;
      Fish& s2 = g->s; bool pinch = s2.satiety <= 2 || s2.dirt >= 4 || s2.stress >= 85;
      bool good = !pinch && s2.stress <= 15 && s2.satiety >= 8 && s2.dirt <= 1;
      audio.setSong(pinch ? "tense" : good ? "happy" : "main");
    }
  }
  stepWaves(dt); watchSurface();
  updateVisitor(dt, idle);
  updateEvent();

  for (int i = (int)pellets.size() - 1; i >= 0; i--) {
    Pellet& p = pellets[i];
    if (p.y < FLOOR + 4) { real py0 = p.y; p.y += p.vy * dt; if (py0 < WATER && p.y >= WATER) { splashAt(p.x, 5); if (frand() < 0.5) sfx("chapon"); } p.ph += dt * 3; p.x += sin(p.ph) * 4 * dt; if (p.y >= FLOOR + 4) p.y = FLOOR + 4; }
    else if (!p.mine) { p.rot += dt; if (p.rot >= 5) { pellets.erase(pellets.begin() + i); g->pelletRotted(); } }
  }
  for (auto& q : poops) if (q.y < FLOOR + 5) q.y = jmin(FLOOR + 5, q.y + q.vy * dt);
  for (int i = (int)bubbles.size() - 1; i >= 0; i--) {
    Bubble& b = bubbles[i]; b.y += b.vy * dt; if (!b.pinned) b.x += sin(T * 3 + i) * 3 * dt;
    if (b.y < WATER || (b.until && T > b.until)) { if (b.until && b.y >= WATER) { Fx f; f.k = FX_POP; f.x = b.x; f.y = b.y; f.t = T; f.d = 0.25; fx.push_back(f); } bubbles.erase(bubbles.begin() + i); }
  }
  if ((mode == M_PLAY || mode == M_DEAD || mode == M_ENDING) && frand() < dt * AIR_RATE) { Bubble b{AIR_X + rnd(-2, 2), SAND_Y - 1, frand() < 0.3 ? 2.0 : 1.0, rnd(-34, -24)}; b.amb = b.air = true; bubbles.push_back(b); }
  if (frand() < dt * 0.6 && mode != M_CARD && mode != M_ZUKAN) { Bubble b{rnd(20, 150), FLOOR, frand() < 0.5 ? 1.0 : 2.0, rnd(-12, -6)}; b.amb = true; bubbles.push_back(b); }
  fx.erase(std::remove_if(fx.begin(), fx.end(), [&](const Fx& f) { return !(T - f.t < f.d + 0.01 || T < f.t); }), fx.end());
  if (mode == M_DEAD && causeId == C_BUG && fish.vis && frand() < dt * 2) { sfx("pu"); puText = T + 0.4; }
  if (mode == M_DEAD && causeId == C_BUG && fish.artK >= 0) fish.artF = 8 + (int)(T * 11) % 7;   // ノイズが止まらない
  if (babyRing) for (size_t i = 0; i < babies.size(); i++) {   // 内と外の 2 列で、ママのまわりを回る
    Baby& b = babies[i]; bool in = i % 2; real a = T * (in ? 1.5 : -1.1) + i * JS_PI * 2 / jmax(6.0, (real)babies.size());
    real tx = fish.x + cos(a) * (in ? 34 : 54), ty = fish.y + sin(a) * (in ? 28 : 46), k = jmin(1.0, dt * 5), dx = (tx - b.x) * k;
    if (fabs(dx) > 0.05) b.dir = dx >= 0 ? 1 : -1; b.x += dx; b.y += (ty - b.y) * k;
  }
  else for (auto& b : babies) {   // 結末（赤ちゃん）：水槽じゅうを泳ぎまわる
    b.x += b.vx * dt; b.y += b.vy * dt;
    if (b.x < 14 || b.x > 146) b.vx *= -1;
    if (b.y < 34 || b.y > FLOOR - 4) b.vy *= -1;
    if (frand() < dt * 0.8) { b.vx = rnd(-40, 40); b.vy = rnd(-25, 25); }
    b.dir = b.vx >= 0 ? 1 : -1;
  }
  // 成長の演出（本体版だけ）：遊んでいる間に大きさの段階が上がったら
  if (mode == M_PLAY && fish.vis) {
    real gg = g->s.gauge / GAUGE_MAX; int st = gg < 0.36 ? 1 : gg < 0.72 ? 2 : 3;
    if (lastStage && st > lastStage && !busy) growFx(st);
    if (st != lastStage && (!busy || !lastStage)) lastStage = st;
  }
}

}  // namespace kingyo
