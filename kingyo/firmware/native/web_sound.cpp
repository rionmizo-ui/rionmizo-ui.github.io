// web_sound.cpp — 音の確認ページ（web/soundcheck.html）用の入口。web.cpp に、場面を選んで起こす道具と「鳴った音の記録」を足したもの
// ビルド：tools/build_soundcheck.sh（音の関数を --wrap で横取りするので、ゲーム側は変えない）
#define private public
#include "../src/game.h"
#undef private
#include "web.cpp"
#include <new>

extern "C" {
IMPORT(js_sound) void js_sound(const char* s, int len);                                                      // 名前のある音・曲（曲は "bgm:main"。止まった時は "bgm:"）
IMPORT(js_tone) void js_tone(double f, double d, int w, double v, double when, double slide);               // その場だけの音
void __real__ZN6kingyo5Audio4playEPKc(Audio*, const char*);
void __wrap__ZN6kingyo5Audio4playEPKc(Audio* a, const char* n);
void __real__ZN6kingyo5Audio7setSongEPKc(Audio*, const char*);
void __wrap__ZN6kingyo5Audio7setSongEPKc(Audio* a, const char* n);
void __real__ZN6kingyo5Audio4toneEddNS_4WaveEdddNS_3BusE(Audio*, double, double, Wave, double, double, double, Bus);
void __wrap__ZN6kingyo5Audio4toneEddNS_4WaveEdddNS_3BusE(Audio* a, double f, double d, Wave w, double v, double wh, double sl, Bus b);
}
static bool logOn = true;
void __wrap__ZN6kingyo5Audio4playEPKc(Audio* a, const char* n) {
  bool l = logOn; if (l) js_sound(n, (int)strlen(n));
  logOn = false; __real__ZN6kingyo5Audio4playEPKc(a, n); logOn = l;   // 名前のある音の中身（tone）は記録しない
}
void __wrap__ZN6kingyo5Audio7setSongEPKc(Audio* a, const char* n) {
  const char* was = a->song(); __real__ZN6kingyo5Audio7setSongEPKc(a, n);
  if (logOn && a->song() != was) { char b[24] = "bgm:"; if (a->song()) strncat(b, a->song(), 16); js_sound(b, (int)strlen(b)); }
}
void __wrap__ZN6kingyo5Audio4toneEddNS_4WaveEdddNS_3BusE(Audio* a, double f, double d, Wave w, double v, double wh, double sl, Bus b) {
  if (logOn && b == BUS_SFX) js_tone(f, d, (int)w, v, wh, sl);
  __real__ZN6kingyo5Audio4toneEddNS_4WaveEdddNS_3BusE(a, f, d, w, v, wh, sl, b);
}

enum SceneKind { SC_FREE, SC_CARE, SC_GEST, SC_VIS, SC_EVENT, SC_DEATH };
enum { CA_START, CA_NEXT, CA_DECOR, CA_FEED, CA_GOLD, CA_FULL, CA_GROW, CA_CLEAN, CA_SHINY, CA_TOUCH, CA_REFUSE, CA_COMBO, CA_NET, CA_SMUG, CA_BOOK, CA_HAPPY, CA_TENSE, CA_PUFF, CA_TRICK, CA_N = CA_TRICK + 12 };   // CA_TRICK から 12 個：ふれあいの芸（TRICKS の順）
static const Reaction TRICKS[12] = {R_JUMP, R_SPIN, R_BUBBLE, R_HOOP, R_DEADPLAY, R_BALL, R_LIMBO, R_HEARTSWIM, R_SING, R_SUMO, R_ROCKET, R_MOONWALK};
static const Button EV_NEED[9] = {B_CLEAN, B_TOUCH, B_NET, B_NET, B_CLEAN, B_FEED, B_FEED, B_CLEAN, B_TOUCH};
static const int CAUSE_EV[9] = {C_CAT, -1, -1, C_ABDUCTED, C_SUSHI, C_POSSESSED, C_FISHED, C_BOILED, C_PHOTO};
static Game* freeGame = nullptr;
static int scKind = SC_FREE, scId = 0, scStep = 0; static bool scDone = false; static double el = 0, mark = -1, netT = -1;

static bool ready(Game* g) { return g->mode == M_PLAY && !g->busy && !g->ev && !g->feeding; }
static void quiet(Game* g) { g->evAt = g->visitAt = g->gestAt = g->T + 999; }
static void freshAudio() { audio.~Audio(); new (&audio) Audio(); audio.init(); }
static Game* playing(uint32_t seed) {   // ふつうに泳いでいる 1 匹（早送りの間の音は記録も再生もしない）
  Game* g = nullptr;
  for (int r = 0; r < 40; r++) {
    seedRandom(seed + r * 1000); delete g; g = new Game(); g->g->fishNo = 10; g->press(B_FEED);
    for (int i = 0; i < 400 && !ready(g); i++) g->frame(1 / 30.0);
    if (ready(g)) break;   // 生まれてすぐ死んだら、別の金魚で
  }
  quiet(g); g->g->s.gauge = 11; for (int i = 0; i < 30; i++) g->frame(1 / 30.0);
  g->fish.x = 80; g->fish.y = 115; return g;
}
// このあと押すボタンの結果が ok になる乱数のたねを探して、そのたねにする（小さいたねは最初の値が 0 の近くに片寄るので、かけ算でばらす）
template <class F> static void luck(F ok) { for (uint32_t i = 1; i < 4000; i++) { uint32_t s = i * 2654435761u; Logic q = *game->g; seedRandom(s); if (ok(q)) { seedRandom(s); return; } } }
static void luckyFeed(bool gold) { luck([=](Logic& q) { FeedResult r = q.startFeed(0); return r.willEat && r.accident < 0 && r.gold == gold; }); }
static void luckyClean() { luck([](Logic& q) { return q.startClean().accident < 0; }); }
static void luckyTouch(bool refused) { luck([=](Logic& q) { TouchResult r = q.startTouch(); return r.refused == refused && (refused || (r.reaction >= 0 && r.accident < 0)); }); }
static void luckyTrick(Reaction k) { luck([k](Logic& q) { TouchResult r = q.startTouch(); return r.reaction == k && r.accident < 0; }); }
static void luckyNet() { luck([](Logic& q) { return !q.net().caught; }); }

static void careStep() {
  Game* g = game; Fish& s = g->g->s; bool r = ready(g);
  auto end = [&](double wait) { if (mark < 0) mark = el; if (el - mark > wait) scDone = true; };
  if (scStep == 0) {
    if (el < 0.5) return;
    scStep = 1;
    switch (scId) {
      case CA_START: g->press(B_FEED); break;
      case CA_NEXT: g->nextFish(); break;
      case CA_DECOR: g->decorNews = 1; g->nextFish(); break;
      case CA_FEED: luckyFeed(false); g->pressNow(B_FEED); break;
      case CA_GOLD: luckyFeed(true); g->pressNow(B_FEED); break;
      case CA_FULL: luckyFeed(false); g->pressNow(B_FEED); break;
      case CA_GROW: g->lastStage = 2; s.gauge = GAUGE_MAX * 0.73; break;
      case CA_CLEAN: s.dirt = 3; luckyClean(); g->pressNow(B_CLEAN); break;
      case CA_SHINY: s.dirt = 0; luckyClean(); g->pressNow(B_CLEAN); break;
      case CA_TOUCH: luckyTrick(R_PET); g->pressNow(B_TOUCH); break;
      case CA_PUFF: luckyTrick(R_PUFF); g->pressNow(B_TOUCH); break;
      default: if (scId >= CA_TRICK && scId < CA_N) { luckyTrick(TRICKS[scId - CA_TRICK]); g->pressNow(B_TOUCH); } break;
      case CA_REFUSE: s.touchStreak = 4; luckyTouch(true); g->pressNow(B_TOUCH); break;
      case CA_COMBO: s.dirt = 2; luckyFeed(false); g->pressNow(B_FEED); break;
      case CA_SMUG: s.netEscapes = 2; luckyNet(); g->pressNow(B_NET); break;
      case CA_NET: luckyNet(); g->pressNow(B_NET); break;
      case CA_BOOK: g->openZukan(M_PLAY); break;
      case CA_HAPPY: s.stress = 0; s.satiety = 12; s.dirt = 0; g->songCheckAt = 0; break;
      case CA_TENSE: s.satiety = 1; s.stress = 50; g->songCheckAt = 0; break;
    }
    return;
  }
  switch (scId) {
    case CA_FULL: if (scStep < 9 && el > 0.8 + scStep * 0.25) { scStep++; if (g->feeding) { luckyFeed(false); g->pressNow(B_FEED); } } else if (scStep >= 9) end(6); return;   // 粒が多すぎると「入れられない」音
    case CA_COMBO: if (r && scStep == 1) { scStep = 2; luckyClean(); g->pressNow(B_CLEAN); } else if (r && scStep == 2) { scStep = 3; luckyTouch(false); g->pressNow(B_TOUCH); } else if (r && scStep == 3 && !g->celebrate) end(2); return;
    case CA_BOOK: if (el > 0.8 + scStep * 0.6) { scStep++; if (scStep < 5) g->pressNow(scStep == 3 ? B_CLEAN : B_TOUCH); else if (scStep == 5) g->pressNow(B_NET); else end(0.3); } return;
    case CA_HAPPY: s.stress = 0; s.satiety = 12; s.dirt = 0; g->songCheckAt = jmin(g->songCheckAt, g->T + 3); if (el > 14) scDone = true; return;
    case CA_TENSE: s.satiety = 1; s.stress = 50; if (el > 14) scDone = true; return;
    case CA_GROW: end(3); return;
    default: if (r) { quiet(g); end(2); } return;
  }
}
static void sceneStep(double dt) {
  if (scKind == SC_FREE || scDone) return;
  Game* g = game; el += dt;
  if (scKind != SC_DEATH && scId != CA_NEXT) g->g->s.gauge = jmin(g->g->s.gauge, 11);   // 途中で満タンになって、結末が始まらないように
  if (scKind == SC_CARE) { careStep(); if (el > 60) scDone = true; return; }
  if (g->mode == M_PLAY && !(scKind == SC_GEST) ) { g->gestAt = g->T + 999; }
  if (scKind != SC_VIS) g->visitAt = g->T + 999;
  if (scKind != SC_EVENT || scStep) g->evAt = g->T + 999;
  bool ok = scId % 2;
  if (scStep == 0 && el > 0.5) {
    scStep = 1;
    if (scKind == SC_GEST) {
      if (g->gest.live) g->endGesture();
      g->restUntil = g->T + 30;   // ひとやすみ中は、しぐさの事故が起きない
      g->fish.cruise = false; g->fish.wps.clear();
      g->gest.it = g->gesture(scId); g->gest.wait = 0; g->gest.cond = nullptr; g->gest.live = true; g->gest.gen++;
    } else if (scKind == SC_VIS) { g->forceVisitor = scId / 2; g->visitAt = g->T; }
    else if (scKind == SC_EVENT) { g->startEvent(scId / 2); }
    else {
      g->g->s.gauge = GAUGE_MAX * 0.8;
      if (scId == C_NETTED) { luck([](Logic& q) { return q.net().caught; }); g->pressNow(B_NET); }
      else if (CAUSES[scId].kind == ENDING) g->debugEnding((CauseId)scId); else g->debugDeath((CauseId)scId);
    }
    return;
  }
  if (!scStep) return;
  if (scKind == SC_GEST) {
    g->gestAt = g->T + 999;
    if (g->napping && el > 5) g->napWoke = true;   // うたた寝は、起こす
    if (!g->gest.live) { if (mark < 0) mark = el; if (el - mark > 1.2) scDone = true; }
  } else if (scKind == SC_VIS) {
    if (scStep == 1 && g->hasVis && g->visTouchable() && el > 1.5 && (ok ? g->visReady() : !g->visReady(0.3) && (!g->vis.earlyT || g->T - g->vis.earlyT > 0.8))) { g->pressNow(B_TOUCH); if (g->vis.touched) { scStep = 2; mark = el; } }   // 失敗は 2 回押す
    if (g->mode == M_PLAY && scStep == 2) { if (ok && !g->vis.friendDone && g->hasVis) mark = el; if (el - mark > (ok ? 7 : 5) && !g->busy) scDone = true; }
  } else if (scKind == SC_EVENT) {
    int k = scId / 2;
    if (scStep == 1 && g->evT0 > 0 && g->T - g->evT0 > 0.9 && (ok || k != 0)) { scStep = 2; g->pressNow(ok ? EV_NEED[k] : (Button)((EV_NEED[k] + 1) % 4)); }
    if (g->mode == M_PLAY && !g->ev) { if (mark < 0) mark = el; if (el - mark > 2) scDone = true; }
  }
  if (g->netReady) { if (netT < 0) netT = el; if (el - netT > 1.2) { netT = 1e9; g->pressNow(B_NET); } }   // 死んだら網ですくう
  if (g->mode == M_CARD && g->T - g->cardT > 4) scDone = true;
  if (el > 90) scDone = true;
}

extern "C" {
EXPORT(kg_scene) int kg_scene(int kind, int id) {   // 場面を最初から起こす。kind 0＝自由に遊ぶ（途中から）
  if (!freeGame) freeGame = game;
  logOn = false;
  const char* song = freeGame->mode == M_CARD ? "card" : freeGame->mode == M_PLAY || freeGame->mode == M_ZUKAN || freeGame->mode == M_MENU ? "main" : nullptr;
  if (game != freeGame) delete game;
  scKind = kind; scId = id; scStep = 0; scDone = false; el = 0; mark = netT = -1;
  if (kind == SC_FREE) game = freeGame;
  else if (kind == SC_CARE && id == CA_START) { seedRandom(77); game = new Game(); game->g->fishNo = 10; song = nullptr; }
  else { game = playing(500 + kind * 100 + id); song = "main"; if (kind == SC_VIS) game->g->gifts = 0; }
  if (kind != SC_FREE) game->onSave = nullptr;
  freshAudio(); logOn = true; audio.setSong(song);
  return 1;
}
EXPORT(kg_scene_frame) int kg_scene_frame(double dt) { sceneStep(dt); game->frame(dt); return scDone ? 1 : 0; }
EXPORT(kg_where) int kg_where() {   // いま何が起きているか：100*種類 + 番号（種類は SceneKind と同じ。0＝スタート、99＝図鑑、98＝泳いでいる）
  Game* g = game;
  if (g->mode == M_TITLE || g->mode == M_BOOT) return 0;
  if (g->mode == M_ZUKAN || g->mode == M_MENU) return 99;
  if (g->mode == M_DEAD || g->mode == M_ENDING || g->mode == M_CARD) return g->causeId >= 0 ? SC_DEATH * 100 + g->causeId : 97;
  if (g->ev) return SC_EVENT * 100 + g->evKind;
  if (g->busy) return 96;
  if (g->hasVis) return SC_VIS * 100 + g->vis.kind;
  if (g->gest.live) return SC_GEST * 100 + (g->lastGest < 0 ? 0 : g->lastGest);
  return 98;
}
static char nameBuf[32];
EXPORT(kg_name_buf) char* kg_name_buf() { return nameBuf; }
EXPORT(kg_play) void kg_play() { logOn = false; if (!strncmp(nameBuf, "bgm:", 4)) audio.setSong(nameBuf + 4); else audio.play(nameBuf); logOn = true; }   // nameBuf の音だけ鳴らす
EXPORT(kg_tone) void kg_tone(double f, double d, int w, double v, double when, double slide) { logOn = false; audio.tone(f, d, (Wave)w, v, when, slide); logOn = true; }
EXPORT(kg_causes) int kg_causes() { return C_COUNT; }
EXPORT(kg_cause) const char* kg_cause(int i) {   // "番号|0=途中死 1=結末|名前|id"（消した死に方は空）
  static std::string s; int en = gLang; gLang = 0;
  s = causeRetired(i) ? "" : std::to_string(zukanNo(i)) + "|" + (CAUSES[i].kind == ENDING ? "1|" : "0|") + causeName(i) + "|" + CAUSES[i].id; gLang = en; return s.c_str();
}
}
