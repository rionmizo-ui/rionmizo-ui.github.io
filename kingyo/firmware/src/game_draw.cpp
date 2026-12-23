// game_draw.cpp — main.js の描画（render / drawFishEnt / drawFx / ゲージ・ランプ・お題 / タイトル）
#ifdef ARDUINO
#include <Arduino.h>
#endif
#include "game.h"
#include "game_util.h"
#include "audio.h"
#include "sprites.h"
#include "title_data.h"
#include "recipe_icons.h"
#include "logic.h"
static_assert(sizeof(kingyo::RECIPE_ICONS) / sizeof(kingyo::RECIPE_ICONS[0]) == kingyo::C_COUNT, "RECIPE_ICONS の数");
#include "jsmath.h"
#include <algorithm>

namespace kingyo {

const Pal* palOf(const Opts& o);
static const char* const QUEST_ICON[3] = {"food", "clean", "touch"};


static const uint32_t UI_O = 0x2a1408;
#define RN(v) jround(v)

void Game::uiBox(real x, real y, real w, real h, Paint fill, bool hasFill) {
  if (hasFill && fill.a >= 1 && ctx->globalAlpha >= 1 && w >= 2 && h >= 2) {   // 中が不透明：縁だけ描いてから中を塗る（同じ所を3回塗らない。答えは同じ）
    ctx->setFill(UI_O);
    ctx->fillRect(x + 1, y, w - 2, 1); ctx->fillRect(x + 1, y + h - 1, w - 2, 1);
    ctx->fillRect(x, y + 1, 1, h - 2); ctx->fillRect(x + w - 1, y + 1, 1, h - 2);
    ctx->setFill(fill); ctx->fillRect(x + 1, y + 1, w - 2, h - 2);
    return;
  }
  ctx->setFill(UI_O); ctx->fillRect(x + 1, y, w - 2, h); ctx->fillRect(x, y + 1, w, h - 2);
  if (hasFill) { ctx->setFill(fill); ctx->fillRect(x + 1, y + 1, w - 2, h - 2); }
}
// こげ茶の縁どり文字（n=4：上下左右、8：斜めも、9：さらに下2）

// 水槽の背景は時刻と汚れだけで決まるので、1/12 秒ごとに描いて使い回す（ESP32 で一番重い所）
#ifdef KINGYO_FLOAT
static const real TANK_FPS = 8;    // 本体：水草・水面の動きは 1/8 秒ごと（描き直しを 2/3 に減らす）
#else
static const real TANK_FPS = 12;
#endif
// 背景を描き直すコマだけ 3 倍以上重くなり、間隔がガタつくので、次の 1 枚を前もって 1 コマに 1/3 ずつ描いておく
struct TankCache { real tq = -1; int dirt = -1, lv = 0; pix_t* px = nullptr; int part = 0; uint32_t used = 0; };   // part＝描き終えた数（TANK_PARTS で完成）
static TankCache tankCache[4]; static uint32_t tankUse = 0;   // 今の 1 枚＋次の 1 枚。みがいている間は汚れ 2 通りで 4 枚
static TankCache* tankFind(real tq, int dirt) {
  for (auto& e : tankCache) if (e.px && e.tq == tq && e.dirt == dirt && e.lv == decorLv()) { e.used = ++tankUse; return &e; }
  TankCache* e = &tankCache[0];
  for (auto& k : tankCache) if (k.used < e->used) e = &k;   // いちばん長く使っていない 1 枚を使い回す
  if (!e->px) {
#ifdef ARDUINO
    e->px = (pix_t*)ps_malloc(sizeof(pix_t) * Canvas::W * Canvas::H);
#else
    e->px = (pix_t*)malloc(sizeof(pix_t) * Canvas::W * Canvas::H);
#endif
    if (!e->px) return nullptr;
  }
  e->tq = tq; e->dirt = dirt; e->lv = decorLv(); e->part = 0; e->used = ++tankUse;
  return e;
}
static void tankStep(TankCache* e, int upTo) {
  if (e->part >= upTo) return;
  Canvas tmp; tmp.attach(e->px);
  while (e->part < upTo) drawTankPart(tmp, e->tq, e->dirt, e->part++);
}
static void drawTankCached(Canvas& c, real T, int dirt, real fps = TANK_FPS) {
  real k = floor(T * fps), tq = k / fps;
  int tx = 0, ty = 0;
  if (!c.intOffset(tx, ty) || ((tx || ty) && c.hasClip())) { drawTank(c, tq, dirt); return; }   // 画面がゆれている時も、描いてある 1 枚をずらして写す（前は毎コマ描き直していた）
  TankCache* e = tankFind(tq, dirt);
  if (!e) { drawTank(c, tq, dirt); return; }
  bool ready = e->part >= TANK_PARTS;
  tankStep(e, TANK_PARTS);
  c.copyFrom(e->px, tx, ty);
  if (!ready) return;   // このコマはもう描き直しをした。次の分は次のコマから
  if (TankCache* n = tankFind((k + 1) / fps, dirt)) tankStep(n, n->part < TANK_PARTS ? n->part + 1 : TANK_PARTS);
}

// エンドロール用。水草・水面の動きは 1/8 秒ごと。ready＞0：その時刻から使う 2 枚を、1 コマに 1/3 ずつ前もって描く（画面には出さない）
static const real ROLL_TANK_FPS = 8;
void Game::drawTankNow(real ready) {
  if (ready < 0) { drawTankCached(*ctx, T, 0); return; }   // はじまり：スタート画面・カードで使っていた絵をそのまま
  if (ready == 0) { drawTankCached(*ctx, T, 0, ROLL_TANK_FPS); return; }
  const real k = floor(ready * ROLL_TANK_FPS);
  for (int i = 0; i < 2; i++) if (TankCache* e = tankFind((k + i) / ROLL_TANK_FPS, 0)) if (e->part < TANK_PARTS) { tankStep(e, e->part + 1); return; }
}
void Game::render(Canvas& c) {
  ctx = &c;
  spritesFrameStart();
  c.resetTransform(); c.globalAlpha = 1; setDecor(mode == M_ROLL && rollFull && T - rollT > rollScrollEnd() - 2 ? DECOR_MAX : g->zukanCount() / DECOR_STEP);
  if (mode == M_TITLE || mode == M_BOOT) { c.clearRect(0, 0, W, H); renderTitle(); return; }
  if (mode == M_ROLL) { renderRoll(); return; }
  // 水槽の背景は不透明で画面全体をおおうので、ゆれていないときは先に消さなくてよい（全画面を2回書くのを1回に）
  if (shakeAmp > 0) c.clearRect(0, 0, W, H);
  int dirt = (int)g->s.dirt;
  if (shakeAmp > 0) c.setTransform(1, 0, 0, 1, RN(rnd(-shakeAmp, shakeAmp)), RN(rnd(-shakeAmp, shakeAmp)));
  drawTankCached(c, T, dirt);
  auto netDraw = [&](void (*fn)(Canvas&, real, real, const NetOpt&)) {   // net.scale=2 で大きな網
    NetOpt o; o.t = T; o.tilt = net.tilt; o.sag = net.sag; o.wet = net.wet; o.drip = net.drip; o.rx = net.rx; o.deep = net.deep;
    if (net.scale == 1) { fn(c, RN(net.x), RN(net.y), o); return; }
    c.save(); c.translate(RN(net.x), RN(net.y)); c.scale(net.scale, net.scale); fn(c, 0, 0, o); c.restore();
  };
  auto clipWipes = [&] {
    c.beginPath();
    for (auto& w : wipes) c.arc(w.x, w.y, jmax(0.1, w.r));
    c.clip();
  };
  if (hasWipes && !wipes.empty()) { c.save(); clipWipes(); drawTankCached(c, T, wipeDirt); c.restore(); }
  if (hasCat) drawCatBehind(c, catX, catY, catK, catHaze, hasPaw ? pawX : fish.x, hasPaw ? pawY - 16 : fish.y, dirt);   // 水槽の外：水草・砂・飾りより奥
  drawWaves();
  if (drainY > WATER) {   // 割れた水槽から水がぬけていく（結末：巨大化）
    int dy = (int)RN(drainY);
    c.setFill(0xc4ece3); c.fillRect(0, 0, W, dy);
    for (int i = 0; i < W; i += 2) { int w = (int)RN(sin(i * 0.3 + T * 6)); c.setFill(0xf4f0d8); c.fillRect(i, dy + w, 2, 1); c.setFill(0x3fb8ac); c.fillRect(i, dy + w + 1, 2, 1); }
  }
  if (sparkle) drawSparkles();
  for (auto& tr : treasures) drawTreasure(tr.kind, RN(tr.x), RN(tr.y));
  drawAirStone();
  drawGifts();   // お客さんのおみやげ。お客さん・金魚・死体より奥（上にかぶさらないように）
  for (auto& q : poops) drawPoop(c, RN(q.x), RN(q.y));
  for (auto& p : pellets) {
    if (p.atMouth) continue;
    if (p.rot > 0 && ((int)(p.rot * 4)) % 2 == 1 && p.rot > 3) continue;
    c.globalAlpha = 1 - jmin(1.0, p.rot / 5) * 0.6;
    drawPellet(c, RN(p.x), RN(p.y), p.type, 0);
    c.globalAlpha = 1;
  }
  for (auto& b : bubbles) drawBubble(c, RN(b.x), RN(b.y), b.r);
  drawVisitorBack();
  drawEventBack();
  if (hasNet) netDraw(drawNetBack);
  for (auto& q : decoy) drawPellet(c, RN(q.x), RN(q.y), decoyGold ? "gold" : "normal", T);
  for (auto& k : ices) drawIce(c, RN(k.x), RN(k.y), RN(k.s));
  for (auto& b : babies) drawBaby(c, RN(b.x), RN(b.y), T, b.color, b.dir, 0);
  if (hasHoop) drawHoop(false);
  if (!ufoLift()) drawFishEnt();   // UFO に吸い上げられている間は drawEventLayer で描く
  drawXo();
  for (auto& p : pellets) if (p.atMouth) drawPellet(c, RN(p.x), RN(p.y), p.type, 0);
  for (auto& k : cracks) drawCrack(c, k.x, k.y, k.size);
  if (hasCrack) drawCrack(c, crackX, crackY, crackSize);
  if (hasSoul && soulArt) drawProp(c, "nwsoul", RN(soulX), RN(soulY), nullptr, fish.dir > 0, 0, soulK);
  else if (hasSoul) drawSoul(c, RN(soulX), RN(soulY), T, 1);
  if (hasHole) drawHole();
  if (hasNozzle) drawVacuum();
  drawVisitorFront();
  drawSandFront(c, T, dirt);
  if (dirt >= 3 && hasWipes && !wipes.empty()) { c.save(); clipWipes(); drawSandFront(c, T, wipeDirt); c.restore(); }
  if (hasHoop) drawHoop(true);
  if (hasBall) drawBall();
  if (hasFinger) drawFinger(RN(finger.x), RN(finger.y));
  if (hasBrush) { c.save(); c.translate(RN(brush.a), 0); drawBrush(c, RN(brush.x), RN(brush.y), T); c.restore(); }
  if (hasNet) netDraw(drawNetFront);
  drawEventLayer();
  for (auto& f : fx) if (!sceneOnly || (f.k != FX_SYM && f.k != FX_FLASH)) drawFx(f);
  if (puText > T && fish.vis) { real px = RN(fish.x + rnd(14, 22)), py = RN(fish.y - 16); c.setFill(0xfff8e0); c.fillRect(px, py, 3, 3); c.fillRect(px + 4, py - 3, 2, 2); }
  if (sceneOnly) { c.resetTransform(); return; }
  if (hasThought && thought.until > T && fish.vis && mode == M_PLAY && !ev) {
    int side = fish.face ? fish.face : 1;
    if (fish.x + side * 26 > 138 || fish.x + side * 26 < 22) side = -side;
    bool room = fish.y - 40 >= 34;
    real tx = clampd(fish.x + side * (room ? 24 : 38), 22, 138), ty = room ? fish.y - 40 : clampd(fish.y - 12, 34, 200);
    drawThought(c, RN(tx + (thought.urgent ? sin(T * 30) : 0)), RN(ty), thought.icon, side < 0);
  }
  drawVisCue();   // 合図は、札や吹き出しより手前（隠れて押せなくならないように）
  c.resetTransform();
  drawGauge(c, g->s.gauge, GAUGE_MAX);
  drawStatus(); drawLamps(); drawQuests();
  if (g->fishNo) {
    std::string s = "@baby " + std::to_string(g->fishNo);
    int n = (int)s.size() - 6; real x = 64, y = 5;   // アイコン＋数字（2 倍・ふちどり）
    drawFormula(c, x + 6, 10, "@baby", UI_O);
    static const int D[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    for (int k = 0; k < 5; k++) for (int i = 0; i < n; i++) drawGlyph(c, x + 15 + i * 8 + (k < 4 ? D[k][0] : 0), y + (k < 4 ? D[k][1] : 0), s[6 + i], 2, k < 4 ? 0xfff8e0 : UI_O);
  }
  const char* icon = nullptr;
  static const char* BTN_ICON[4] = {"food", "clean", "touch", nullptr};
  if (mode == M_PLAY && queued >= 0) icon = BTN_ICON[queued];
  if (mode == M_DEAD && (netReady || netQueued) && ((int)(T * 2)) % 2 == 0) icon = "net";
  if (mode == M_DEAD && netQueued) icon = "net";
  drawIconSlot(c, icon, !icon ? 0 : mode == M_DEAD ? BTN_COL[B_NET] : BTN_COL[queued]);

  auto backSoon = [&] {   // もうすぐ自動でタイトルへ：画面のいちばん下の帯（ユーザーの希望 2026-12-24）。どれか押せば、また数え直し
    if (!deadWaiting() || T - deadT <= DEAD_WAIT - 10) return;
    const std::string n = std::to_string((int)jmax(1, ceil(DEAD_WAIT - (T - deadT))));
    c.setFill(0xc0301a); c.fillRect(0, 226, W, 14); c.font(9); c.setFill(0xffffff); c.textAlign = TA_CENTER;
    c.fillText((tr("あと ", "Title in ", "再過 ") + n + tr(" 秒でタイトルへ", " sec", " 秒回標題")).c_str(), 80, 236); c.textAlign = TA_LEFT;
  };
  if (mode == M_DEAD) backSoon();
  if (mode == M_MENU) { c.setFill(RGBA(16, 40, 40, 0.45)); c.fillRect(0, 0, W, H); if (titlePage == 2) drawHelp(); else drawTitleMenu(); return; }
  if (mode == M_CARD || mode == M_ZUKAN) {
    c.setFill(RGBA(16, 40, 40, 0.45)); c.fillRect(0, 0, W, H);
    if (mode == M_CARD) {
      drawCard(c, causeId, cardNew, zukanNo(causeId), ZUKAN_N, fish.color);
      { std::string sub = "@baby " + std::to_string(g->fishNo) + " " + personaIcon(g->s.persona); int w = formulaWidth(sub.c_str()) + 10;
        uiBox(80 - w / 2, 22, w, 16, P_(0xfff8e0)); drawFormula(c, 80, 30, sub.c_str(), 0xc0501a); }   // 何匹目か・性格
      if (causeId != C_INSTANT) {   // この金魚の内わけ：ごはん・ふれあい・そうじ・放置（あと何回だったかが、次の手がかりになる）
        const Fish& q = g->s; auto n = [](int v) { return std::to_string(v); };
        std::string sub = "@food " + n(q.feeds) + " @touch " + n(q.touches) + " @clean " + n(q.polishes) + " @clock " + n(q.idles); int sc = formulaScale(sub.c_str(), 140), w = formulaWidth(sub.c_str(), sc) + 10;
        uiBox(80 - w / 2, 4, w, 16, P_(0xfff8e0)); drawFormula(c, 80, 12, sub.c_str(), UI_O, sc);
      }
      if (cardHintT != cardT) {   // まだ見ていない結末への手がかりを1つ
        int rest[C_COUNT], nr = 0;
        for (int i = 0; i < C_COUNT; i++) if (CAUSES[i].kind == ENDING && i != C_BUG && !causeRetired(i) && !g->inZukan((CauseId)i)) rest[nr++] = i;
        cardHintT = cardT;
        cardHintS = nr ? std::string(RECIPE_ICONS[rest[(int)(rnd(0, 1) * nr)]].hint) + " ?" : std::string();   // ヒントはアイコンだけ＋？
      }
      if (T - cardT >= 0.8 && g->s.questN == 1 && g->s.quests[0] >= 0) {   // 目標の結末：その式。なれたら ✓、なれなかったらうすく
        const char* f = RECIPE_ICONS[g->s.quests[0]].recipe; bool d = causeId == g->s.quests[0];
        int sc = formulaScale(f, 130), w = formulaWidth(f, sc) + 18;
        uiBox(80 - w / 2, 183, w, 14, P_(d ? 0xfff0a8 : 0xfff8e0));
        c.globalAlpha = d ? 1 : 0.4; drawFormula(c, 80 - 4, 190, f, 0xc0501a, sc); c.globalAlpha = 1;
        if (d) drawGlyph(c, 80 + w / 2 - 9, 188, 'v', 1, 0xe08a10);
      }
      if (T - cardT >= 0.8 && g->s.questN == 3) {   // お題の結果：アイコン 3 つ。できたものは ✓、できなかったものはうすく
        uiBox(45, 183, 70, 14, P_(0xfff8e0));   // カードの札（浮いた・沈んだ）を隠さない高さ
        for (int i = 0; i < 3; i++) {
          real x = 58 + i * 22, y = 190; bool d = (g->s.qDone >> i) & 1;
          c.globalAlpha = d ? 1 : 0.4; drawIcon(c, x, y, QUEST_ICON[i]); c.globalAlpha = 1;
          if (d) drawGlyph(c, x + 7, y - 2, 'v', 1, 0xe08a10);
        }
      }
      if (T - cardT >= 1.0 && causeId >= 0 && causeId < C_COUNT) {   // ひとこと（起こし方は出さない。ユーザーの決定 2026-12-22）
        uiBox(12, 198, 136, 15, P_(0xfff8e0)); c.font(8); c.textAlign = TA_CENTER; c.setFill(UI_O);
        c.fillText(causeLine(causeId), 80, 209); c.textAlign = TA_LEFT;
      }
      if (T - cardT >= 1.5 && !cardHintS.empty()) {   // まだ見ていない結末のヒント：アイコンだけ＋？（黄色い枠）
        int w = formulaWidth(cardHintS.c_str()) + 10;
        uiBox(80 - w / 2, 214, w, 15, P_(0xfff0a8)); drawFormula(c, 80, 221, cardHintS.c_str(), 0x9a6a10);
      }
      if (T - cardT >= 4 && ((int)(T * 1.5)) % 2 == 0) {
        c.setFill(0x1d4d4a); c.fillRect(0, 227, W, 13);
        drawFormula(c, 44, 234, "@b3 > @zukan", 0xfff8e0); drawFormula(c, 112, 234, "@b0 @b1 @b2 > @baby", 0xfff8e0);   // 網＝図鑑、ほか＝つぎの金魚
      }
      backSoon();
    } else {
      drawZukan(c, g->zukan, zukanCur);
      drawZukanUI(c, g->zukan, zukanCur);
    }
  }
}

void Game::drawWaves() {
  static const uint32_t skyCol = 0xa6e6d6, waterCol = 0x5fcfb8;
  for (int x = 0; x < W; x++) {
    int hh = (int)RN(waveH[x]);
    if (hh == 0) continue;
    if (hh > 0) { ctx->setFill(skyCol); ctx->fillRect(x, WATER - 1, 1, hh + 1); }
    else { ctx->setFill(waterCol); ctx->fillRect(x, WATER + hh, 1, -hh + 1); }
    ctx->setFill(0xeafff9); ctx->fillRect(x, WATER + hh, 1, 1);
    if (abs(hh) >= 3) { ctx->setFill(RGBA(234, 255, 249, 0.6)); ctx->fillRect(x, WATER + hh + 2, 1, 1); }
  }
}

// 真っ二つ：頭側としっぽ側を別々に描く。切り口は体の縁の内側におさめて、体の色 → 身の色 → 骨 と少しずつ変える
void Game::drawFishCut(real x, real y, const Opts& o) {
  if (fish.cut < 0) { drawFish(*ctx, x, y, o); return; }
  Canvas& c = *ctx; int f = o.nor(F_dir, 1) >= 0 ? 1 : -1, g = (int)RN(fish.cut), up = (int)RN(fish.cutA);
  static const int TOP[4] = {-11, -11, -13, -16}, BOT[4] = {9, 9, 12, 15}; int st = stageNow(); if (st < 0 || st > 3) st = 3;
  real k0 = o.nor(F_scale, 1), cy = (TOP[st] + BOT[st]) / 2.0 * k0, ry = (BOT[st] - TOP[st]) / 2.0 * k0;
  Opts q; q.set(F_color, o.b(F_color) ? o.str(F_color) : fish.color); const Pal* p = palOf(q);
  for (int k = -1; k <= 1; k += 2) {   // k=1 頭側、-1 しっぽ側
    int dx = f * k * g, dy = -k * up, cx = (int)x + dx, s = f * k;   // s：切り口から見て体のある向き
    c.save(); c.beginPath(); c.rect(s > 0 ? cx : cx - 80, 0, 80, H); c.clip();
    drawFish(c, x + dx, y + dy, o); c.restore();
    if (g <= 0) { if (k < 0) { c.setFill(0x3c1e14); c.fillRect(cx, RN(y + cy - ry), 1, RN(ry * 2) + 1); } continue; }   // 切れたばかり：細い線だけ
    const real wide = jmin(1.0, g / 6.0);   // 離れるほど、切り口が見えてくる
    for (int yy = (int)RN(-ry); yy <= (int)RN(ry); yy++) {   // 切り口：外は少しふくらみ、内は体へなじむ
      real v = yy / ry, w = sqrt(jmax(0.0, 1 - v * v)); int out = (int)RN(w * 2 * wide), in = (int)RN(w * 4 * wide), Y = (int)RN(y + dy + cy + yy);
      auto px = [&](int i, Col col) { c.setFill(col & 0xffffff); c.fillRect(s > 0 ? cx + i : cx - 1 - i, Y, 1, 1); };   // i：体の中へ＋
      px(-out - 1, C(0x3c1e14));
      bool rim = fabs(v) > 0.86;
      for (int i = -out; i <= in; i++) px(i, rim || i == in ? p->D : i == in - 1 || fabs(v) > 0.7 ? C(0xf59a78) : fabs(v) < 0.16 && i > -out && i < in - 1 ? C(0xfff4e0) : C(0xffb8a0));
    }
  }
}
void Game::drawHole() {   // ガラスのあな：ぎざぎざの割れ口（金魚の体の手前）
  Canvas& c = *ctx; static const int J[9] = {0, 3, 1, 4, 2, 0, 3, 1, 2};
  for (int yy = -17; yy <= 17; yy++) {
    int j = J[((yy + 18) / 2) % 9], x = (int)holeX + holeD * (j - 2), y = (int)holeY + yy;
    c.setFill(0x1d4d4a); c.fillRect(x, y, 1, 1); c.setFill(0xffffff); c.fillRect(x - holeD, y, 1, 1);
    c.setFill(0xc8f0f4); c.fillRect(holeD > 0 ? x - 2 - (yy & 1) : x + 2, y, 1 + (yy & 1), 1);
  }
}
void Game::drawVacuum() {   // そうじ機の口と管。吸われた金魚は、管をふくらませながら上っていく
  Canvas& c = *ctx; real k = artScaleOf(artIndex("sucked"), stageNow());
  drawNozzle(c, RN(nozX), RN(nozY), k);
  if (nozFish < 0) return;
  int x = (int)RN(nozX), y = (int)RN(nozFish);
  ellipse(c, x, y, 13, 11, C(0x3c1e14)); ellipse(c, x, y, 12, 10, C(0x8cd2ff));
  Opts o; o.set(F_color, fish.color); const Pal* p = palOf(o);
  ellipse(c, x, y, 9, 7, C(0x3c1e14)); ellipse(c, x, y, 8, 6, p->B);
  for (int s : {-1, 1}) { ellipse(c, x + s * 3, y - 2, 3, 3, C(0x3c1e14)); ellipse(c, x + s * 3, y - 2, 2, 2, C(0xffffff)); c.setFill(0x3c1e14); c.fillRect(x + s * 3, y - 2, 1, 1); }
  c.setFill(0xffffff); c.fillRect(x - 10, y - 5, 1, 4);
}
void Game::drawFishEnt() {
  if (!fish.vis) return;
  if (fish.clipD) {
    int d = fish.clipD; real q = fish.clipX; ctx->save(); ctx->beginPath();
    if (d == 2) ctx->rect(-20, q, W + 40, H + 40); else if (d == 3) ctx->rect(-20, -40, W + 40, q + 40); else if (d > 0) ctx->rect(q, -20, W + 40, H + 40); else ctx->rect(q - 400, -20, 400, H + 40);
    ctx->clip(); fish.clipD = 0; drawFishEnt(); fish.clipD = d; ctx->restore(); return;
  }
  real gg = g->s.gauge / GAUGE_MAX; int stage = gg < 0.36 ? 1 : gg < 0.72 ? 2 : 3;
  if (fish.inNet && mode == M_DEAD) {   // 死んだあと：死体の絵をそのまま（顔・向き・大きさ）網に入れる（ユーザーの希望 2026-12-22）
    real r = fish.rot; fish.inNet = false; fish.rot = r + net.tilt;
    drawFishEnt(); fish.inNet = true; fish.rot = r; return;
  }
  if (fish.inNet) {
    Opts o2; o2.set(F_dir, fish.face).set(F_t, T).set(F_eyes, fish.eyes).set(F_mouth, "o").set(F_stage, stage).set(F_color, fish.color);
    o2.over(fish.opts);
    o2.set(F_scale, causeId == C_GIANT && artIndex("giant") >= 0 ? 0.4 : 0.8).set(F_rot, fish.face * 0.3 + net.tilt + sin(T * 9) * 0.06);
    drawFishCut(RN(fish.x), RN(fish.y), o2);
    return;
  }
  real TQ = floor(T * RENDER_HZ) / RENDER_HZ;
  if (balloon) {   // 風船のひも：ゆれる向きに遅れてなびく
    ctx->setFill(0x3c1e14); real by = fish.y + fish.oy + 16;
    for (int i = 0; i < 26; i++) ctx->fillRect(RN(fish.x + fish.ox - fish.rot * i * 0.9 + sin(T * 5 - i * 0.32) * (i * 0.13)), RN(by + i), 1, 1);
  }
  if (fish.artK >= 0) {   // ユーザーの絵の死に際のコマ（die_art.cpp）
    Opts od; od.set(F_color, fish.color).set(F_stage, stage).set(F_dir, fish.face).set(F_rot, fish.rot);
    if (fish.opts.b(F_scale)) od.copyField(fish.opts, F_scale);
    if (fish.artK == artIndex("sucked")) drawArtPipe(*ctx, RN(fish.x + fish.ox), RN(fish.y + fish.oy), fish.artK, fish.artF, od);
    drawArt(*ctx, RN(fish.x + fish.ox), RN(fish.y + fish.oy), fish.artK, fish.artF, od);
    return;
  }
  if (fish.dieK >= 0) {   // 死に際のコマ（目・口・飾りはコマ側が決める）
    Opts od; od.dieK = fish.dieK; od.dieF = fish.dieF; od.v[F_die].t = V_NUM;
    od.set(F_color, fish.color).set(F_stage, stage).set(F_dir, fish.face).set(F_t, TQ);
    if (fish.opts.b(F_scale)) od.copyField(fish.opts, F_scale);
    drawFish(*ctx, RN(fish.x + fish.ox), RN(fish.y + fish.oy), od);
    return;
  }
  Opts o; o.set(F_dir, fish.face).set(F_t, TQ).set(F_eyes, fish.eyes).set(F_stage, stage).set(F_color, fish.color);
  if (fish.mouthS) o.set(F_mouth, fish.mouthS); else o.set(F_mouth, fish.mouth);
  o.over(fish.opts);
  int swimF8 = fish.opts.isNull(F_swimF) ? ((int)floor(fish.swimPh * 2)) % 8 : (int)fish.opts.num(F_swimF) * 2;
  o.set(F_swimF8, swimF8); o.set(F_swimF, swimF8 >> 1);
  bool hasEat = false, hasSurp = false;
  if (fish.turnP > 0) { int tf = (int)jmin(4.0, RN(fish.turnP * 4)); o.set(F_turnF, tf); o.set(F_turn, tf / 4.0); }
  if (T - fish.eatT < 0.25) { o.set(F_eatF, jmin(2.0, floor((T - fish.eatT) / 0.25 * 3))); hasEat = true; }
  if (T - fish.surpT < 0.3) { o.set(F_surpF, jmin(2.0, floor((T - fish.surpT) / 0.3 * 3))); hasSurp = true; }
  if (fish.rollF != INT_MIN) o.set(F_rollF, fish.rollF);
  if (!fish.opts.b(F_scale) && !fish.rot && !hasEat && !hasSurp) { o.set(F_sx, RN(fish.sx * 20) / 20); o.set(F_sy, RN(fish.sy * 20) / 20); }
  if (!fish.opts.b(F_variant) && mode != M_DEAD) {
    const Opts& ex = fish.ex;
    static const F keys[9] = {F_eyes, F_mouth, F_brows, F_mark, F_front, F_wag, F_cheeks, F_blush, F_sweat};
    for (F k : keys) if (ex.has(k)) o.copyField(ex, k);
    if (T < fish.chewUntil) { o.setb(F_cheeks, true); int cf = ((int)floor(T * 8)) % 4; o.set(F_chewF, cf); o.set(F_chew, cf / 4.0); o.set(F_mouth, 0); }
    if (o.is(F_eyes, "normal") && T < fish.blinkUntil) { real bp = 1 - (fish.blinkUntil - T) / 0.2; static const int BF[4] = {1, 2, 2, 1}; int bi = (int)jmin(3.0, floor(bp * 4)); if (bi >= 0) o.set(F_blinkF, BF[bi]); }
  }
  if (fish.rot) o.set(F_rot, RN(fish.rot / (JS_PI / 16)) * (JS_PI / 16));
  if (fish.look) o.set(F_look, fish.look);
  real x = RN(fish.x + fish.ox + (T < fish.shakeUntil ? sin(T * 30) * 2 : 0)), y = RN(fish.y + fish.oy);
  if (fish.asset) {
    real bob = !std::isnan(fish.assetFrame) ? 0 : RN(sin(T * 3) * 1), sc = fish.assetScale ? fish.assetScale : 1;
    AssetOpt base; base.color = fish.color; base.dir = (int)o.num(F_dir); base.scale = sc;
    real ay = y + (o.is(F_eyes, "x") ? 0 : bob);
    real bw, bh, bax, bay; int bn;
    if (assetBox(fish.asset, &bw, &bh, &bax, &bay, &bn)) ay = jmin(ay, SAND_Y + 3 - RN((bh * (1 - bay)) * sc));
    if (fish.opts.b(F_flip)) base.rot = JS_PI;
    if (!std::isnan(fish.assetFrame)) {
      int f0 = (int)floor(fish.assetFrame); real a = fish.assetFrame - f0;
      AssetOpt o1 = base; o1.frame = f0; drawAsset(*ctx, fish.asset, x, ay, o1);
      if (a > 0.01) { AssetOpt o2 = base; o2.frame = f0 + 1; o2.alpha = a; drawAsset(*ctx, fish.asset, x, ay, o2); }
      return;
    }
    drawAsset(*ctx, fish.asset, x, ay, base);
    return;
  }
  if (fish.glitch) {
    int j = ((int)(T * 8)) % 3; static const int JX[3] = {0, 3, -2};
    x += JX[j];
    ctx->save(); ctx->beginPath(); ctx->rect(0, y - 4, W, 5); ctx->clip(); drawFish(*ctx, x + 6, y, o); ctx->restore();
    ctx->save(); ctx->beginPath(); ctx->rect(0, 0, W, y - 4); ctx->rect(0, y + 1, W, H); ctx->clip(); drawFish(*ctx, x, y, o); ctx->restore();
    return;
  }
  drawFishCut(x, y, o);
  if (fish.splat) {   // ガラスにはりついた顔：正面の絵には目の種類がないので、× の目を重ねる
    real k = o.nor(F_scale, 1) / 2.5, r = o.nor(F_rot, 0), cs = cos(r), sn = sin(r);
    for (int s : {-1, 1}) {
      real ex = s * 16.5 * o.nor(F_sx, 1) / 1.15 * k, ey = -10 * k; int cx = RN(x + ex * cs - ey * sn), cy = RN(y + ex * sn + ey * cs), q = (int)jmax(2.0, RN(5 * k));
      ellipse(*ctx, cx, cy, RN(8.5 * k), RN(8.5 * k), C(0xffffff)); ctx->setFill(0x3c1e14);
      for (int t = -q; t <= q; t++) { ctx->fillRect(cx + t - 1, cy + t - 1, 3, 2); ctx->fillRect(cx + t - 1, cy - t - 1, 3, 2); }
    }
  }
}

void Game::drawFx(Fx& f) {
  Canvas& c = *ctx;
  if (f.k == FX_POP) { real q = jmin(1.0, (T - f.t) / f.d); drawPop(c, RN(f.x), RN(f.y), 3, q); return; }
  real a = (T - f.t) / f.d; if (a < 0) return;
  switch (f.k) {
    case FX_DROP: { real tt = T - f.t; c.setFill(0xe8fff8); c.fillRect(RN(f.x + f.vx * tt), RN(f.y + f.vy * tt + 60 * tt * tt), 1, 1); break; }
    case FX_STAR: { c.setFill(0xffe14a); real r = 3 + a * 6; for (int i = 0; i < 5; i++) { real an = i * 1.26 + a * 3; c.fillRect(RN(f.x + cos(an) * r), RN(f.y + sin(an) * r), 2, 2); } break; }
    case FX_SYM: {   // クリーム色の札に、アイコンと数字
      const char* s = f.s.c_str(); int sc = f.big ? 3 : 2; real w = formulaWidth(s, sc) + 8, h = strchr(s, '@') ? 17 : sc * 5 + 6;
      real tx = clampd(f.x, w / 2 + 1, W - w / 2 - 1), ty = jmax(30.0, f.y - jmin(T - f.t, 0.6) * 12 - 3);   // 画面からはみ出さない・上のアイコンに重ならない
      c.globalAlpha = a < 0.7 ? 1 : jmax(0.0, 1 - (a - 0.7) / 0.3);
      uiBox(RN(tx - w / 2), RN(ty - h / 2), w, h, P_(0xfff8e0)); drawFormula(c, RN(tx), RN(ty), s, 0xc0501a, sc);
      c.globalAlpha = 1; break; }
    case FX_RAINBOW: {
      static const uint32_t cols[6] = {0xff5a5a, 0xffa23c, 0xffe14a, 0x5bd36a, 0x4ab8ff, 0x9a6bff};
      c.globalAlpha = 0.28 * (1 - a);
      for (int i = 0; i < 6; i++) { c.setFill(cols[i]); c.fillRect(0, 24 + i * 32 + RN(sin(T * 6 + i) * 4), W, 32); }
      c.globalAlpha = 1; break; }
    case FX_SAND: { real tt = T - f.t; c.globalAlpha = 1 - a; c.setFill(a < 0.5 ? 0xe9b37a : 0xc98a50); c.fillRect(RN(f.x + f.vx * tt), RN(f.y + f.vy * tt + 50 * tt * tt), 2, 2); c.globalAlpha = 1; break; }
    case FX_RING: {
      real rr = 3 + a * f.r, ry = jmax(1.0, rr * 0.22);
      c.globalAlpha = 0.85 * (1 - a); c.setFill(0xf4fffb);
      for (int k = 0; k < 40; k++) { real an = k / 40.0 * JS_PI * 2; c.fillRect(RN(f.x + cos(an) * rr), RN(WATER + 2 + sin(an) * ry), 2, 1); }
      c.globalAlpha = 1; break; }
    case FX_SKULL: { real tt = T - f.t; if (tt >= 0) { c.globalAlpha = 1 - a; real x = RN(f.x + sin(tt * 5) * 3), y = RN(f.y - tt * 14); c.setFill(0xb06bd8); c.fillRect(x - 2, y - 2, 5, 4); c.setFill(0x1d4d4a); c.fillRect(x - 1, y - 1, 1, 1); c.fillRect(x + 1, y - 1, 1, 1); c.fillRect(x - 1, y + 2, 3, 1); c.globalAlpha = 1; } break; }
    case FX_FROST: { c.globalAlpha = 1 - a; c.setFill(0xe8fbff); real x = RN(f.x), y = RN(f.y); c.fillRect(x, y - 1, 1, 3); c.fillRect(x - 1, y, 3, 1); c.globalAlpha = 1; break; }
    case FX_HEART: {
      real tt = T - f.t; c.globalAlpha = 1 - a; c.setFill(0xff5a86);
      real x = RN(f.x + f.vx * tt), y = RN(f.y - tt * 18);
      c.fillRect(x - 2, y, 2, 2); c.fillRect(x + 1, y, 2, 2); c.fillRect(x - 2, y + 1, 5, 2); c.fillRect(x - 1, y + 3, 3, 1); c.fillRect(x, y + 4, 1, 1);
      c.globalAlpha = 1; break; }
    case FX_NOTE: {
      real tt = T - f.t; c.globalAlpha = 1 - a; real x = RN(f.x + f.vx * tt + sin(tt * 6) * 2), y = RN(f.y - tt * 20);
      c.setFill(UI_O); c.fillRect(x, y - 5, 1, 6); c.fillRect(x - 2, y, 3, 2); c.fillRect(x + 1, y - 5, 2, 1);
      c.globalAlpha = 1; break; }
    case FX_FLASH: c.setFill(RGBA(255, 255, 180, 0.7)); c.fillRect(0, 0, W, H); break;
    case FX_CLOUD: {   // 竜がよぶ金の雲
      real tt = T - f.t; if (tt < 0) break;
      real x = RN(f.x + f.vx * tt), y = RN(f.y), r = f.r * jmin(1.0, tt * 3) * jmin(1.0, (1 - a) * 5); if (r < 2) break;
      for (int q = 0; q < 2; q++) { real g = q ? 0 : 1; uint32_t col = q ? 0xffd84a : 0xb9781e;
        ellipseP(c, x - RN(r * 0.8), y + 1, r * 0.7 + g, r * 0.4 + g, P_(col)); ellipseP(c, x + RN(r * 0.8), y + 1, r * 0.7 + g, r * 0.4 + g, P_(col)); ellipseP(c, x, y - RN(r * 0.2), r * 0.8 + g, r * 0.6 + g, P_(col)); }
      c.setFill(0xfff2a0); c.fillRect(x - RN(r * 0.4), y - RN(r * 0.5), RN(r * 0.6), 1);
      break; }
    case FX_FIRE: drawFlame(c, RN(f.x), RN(f.y), f.dir, T); break;
    case FX_STEAM: { real tt = T - f.t; if (tt >= 0) { c.globalAlpha = 0.8 * (1 - a); c.setFill(0xffffff); real r = 1 + tt * 4; c.fillRect(RN(f.x + sin(tt * 6) * 2 - r / 2), RN(f.y - tt * 18), RN(r), RN(r)); c.globalAlpha = 1; } break; }
    case FX_PETAL: { real tt = T - f.t; if (tt >= 0) { c.globalAlpha = 1 - a; c.setFill(0xff9fc4); c.fillRect(RN(f.x + f.vx * tt + sin(tt * 4) * 4), RN(f.y + tt * 10 - 8 * sin(tt * 3)), 2, 2); c.globalAlpha = 1; } break; }
    case FX_SPORE: { real tt = T - f.t; if (tt >= 0) { c.globalAlpha = 1 - a; c.setFill(0x7cc24a); c.fillRect(RN(f.x + sin(tt * 5) * 2), RN(f.y - tt * 6), 2, 2); c.globalAlpha = 1; } break; }
    default: break;
  }
}

void Game::drawSparkles() {
  ctx->setFill(0xfffbe8);
  for (int i = 0; i < 6; i++) {
    int x = (i * 53 + 20) % 140 + 10, y = (i * 37 + 40) % 180 + 30; bool on = ((int)(T * 3 + i)) % 3 == 0;
    if (!on) continue;
    ctx->fillRect(x, y - 2, 1, 5); ctx->fillRect(x - 2, y, 5, 1);
  }
}

static void px(Canvas& c, real x, real y, uint32_t col, real w = 1, real h = 1) { c.setFill(col); c.fillRect(x, y, w, h); }
void Game::drawTreasure(const char* kind, int x, int y) {
  Canvas& c = *ctx;
  const uint32_t line = 0x1d4d4a, gold = 0xffd23a, goldD = 0xc9961a, pink = 0xff9fb8, pinkD = 0xd86a88, gray = 0x9aa3a0, orange = 0xff8a3c, white = 0xffffff;
  if (!strcmp(kind, "pebble")) { px(c, x - 3, y - 3, line, 7, 4); px(c, x - 2, y - 2, gray, 5, 2); px(c, x - 1, y - 2, 0xc4ccc9, 2, 1); }
  else if (!strcmp(kind, "coin")) { px(c, x - 3, y - 3, line, 6, 6); px(c, x - 2, y - 2, gold, 4, 4); px(c, x - 1, y - 2, white, 1, 2); px(c, x + 1, y, goldD); if (((int)(T * 2)) % 3 == 0) px(c, x + 2, y - 4, white); }
  else if (!strcmp(kind, "shell")) { px(c, x - 4, y - 4, line, 9, 5); px(c, x - 3, y - 3, pink, 7, 3); px(c, x - 2, y - 3, pinkD, 1, 3); px(c, x, y - 3, pinkD, 1, 3); px(c, x + 2, y - 3, pinkD, 1, 3); px(c, x - 1, y + 1, line, 3, 1); }
  else if (!strcmp(kind, "crown")) { px(c, x - 4, y - 5, line, 9, 6); px(c, x - 3, y - 2, gold, 7, 2); px(c, x - 3, y - 4, gold, 1, 2); px(c, x, y - 4, gold, 1, 2); px(c, x + 3, y - 4, gold, 1, 2); px(c, x, y - 2, 0xff5a6a); if (((int)(T * 2)) % 3 == 0) px(c, x - 3, y - 6, white); }
  else if (!strcmp(kind, "star")) { px(c, x - 1, y - 4, orange, 3, 7); px(c, x - 4, y - 1, orange, 9, 2); px(c, x - 2, y + 1, orange, 1, 2); px(c, x + 2, y + 1, orange, 1, 2); px(c, x, y - 1, 0xffd0a0); }
}
void Game::drawAirStone() {
  Canvas& c = *ctx; real x = AIR_X, y = SAND_Y + 1;
  px(c, x - 5, y - 3, 0x1d4d4a, 11, 5); px(c, x - 4, y - 2, 0x5a6e78, 9, 3); px(c, x - 3, y - 2, 0x8fa2ab, 3, 1);
  px(c, x + 5, y, 0x1d4d4a, 14, 1);
}

static uint32_t mixc(uint32_t a, uint32_t b, real t) {
  auto ch = [&](int sh) { return (uint32_t)jround(((a >> sh) & 255) * (1 - t) + ((b >> sh) & 255) * t); };
  return ch(16) << 16 | ch(8) << 8 | ch(0);
}
void Game::drawFinger(int x, int tip) {
  struct FC { uint32_t skin, shade, nail, nailEdge, crease, line; };
  static const FC F0 = {0xf7c6a3, 0xe0a07a, 0xffe8de, 0xe9b7a4, 0xc98466, 0x1d4d4a};
  static const FC FW = {mixc(0xf7c6a3, 0x5fcfb8, 0.2), mixc(0xe0a07a, 0x5fcfb8, 0.2), mixc(0xffe8de, 0x5fcfb8, 0.2), mixc(0xe9b7a4, 0x5fcfb8, 0.2), mixc(0xc98466, 0x5fcfb8, 0.2), 0x1d4d4a};
  Canvas& c = *ctx;
  for (int y = 0; y <= tip + 1; y++) {   // 深く入れても、根元は必ず水面の上までつながる
    const FC& f = y > WATER ? FW : F0;
    int d = tip - y;
    if (d < 0) { px(c, x - 3, y, f.line, 7, 1); continue; }
    int w = d <= 0 ? 4 : d <= 1 ? 5 : d <= 3 ? 6 : 7;
    px(c, x - w - 1, y, f.line, 2 * w + 3, 1);
    px(c, x - w, y, f.skin, 2 * w + 1, 1);
    px(c, x + w - 2, y, f.shade, 3, 1);
    if (d >= 3 && d <= 12) { px(c, x - 4, y, d == 12 ? f.nailEdge : f.nail, 8, 1); px(c, x - 5, y, f.nailEdge); px(c, x + 4, y, f.nailEdge); }
    if (d == 22 || d == 40) px(c, x - 4, y, f.crease, 8, 1);
    if (d == 23 || d == 41) px(c, x - 3, y, f.crease, 6, 1);
  }
  if (tip > WATER) { px(c, x - 10, WATER, 0xe8fff8, 3, 1); px(c, x + 8, WATER, 0xe8fff8, 3, 1); }
}

void Game::drawStatus() {
  Canvas& c = *ctx; Fish& s = g->s; real y = 230;
  int mk = s.want == FEED ? 32 : s.want == TOUCH ? 85 : s.want == CLEAN ? 139 : -1;
  if (mk >= 0 && mode == M_PLAY) {
    real yy = y - 11 + RN(sin(T * 6));
    c.setFill(UI_O); c.fillRect(mk - 4, yy - 1, 9, 1); c.fillRect(mk - 4, yy, 1, 1); c.fillRect(mk + 4, yy, 1, 1);
    c.setFill(sin(T * 6) > 0 ? BTN_COL[s.want == FEED ? B_FEED : s.want == CLEAN ? B_CLEAN : B_TOUCH] : 0xfff8e0);
    c.fillRect(mk - 3, yy, 7, 1); c.fillRect(mk - 2, yy + 1, 5, 1); c.fillRect(mk - 1, yy + 2, 3, 1); c.fillRect(mk, yy + 3, 1, 1);
  }
  uiBox(1, y - 4, 158, 13, RGBA(255, 248, 232, 0.82));
  bool blinkOn = ((int)(T * 3)) % 2 == 0;
  auto bar = [&](real x, real w, real v, uint32_t col, bool warn) {
    uiBox(x - 1, y, w + 2, 6, P_(0xe6dcc4));
    c.setFill(warn && blinkOn ? 0xe0453a : col); c.fillRect(x, y + 1, RN(w * clampd(v, 0, 1)), 4);
  };
  c.setFill(UI_O); c.fillRect(5, y, 6, 6); c.setFill(0xc98a3a); c.fillRect(6, y + 1, 4, 4); c.setFill(0xf2c27a); c.fillRect(6, y + 1, 2, 1);
  real full = s.satiety / SATIETY_MAX;
  bar(14, 36, full, full > 0.5 ? 0xf0a030 : full > 0.2 ? 0xf08a30 : 0xe0453a, full <= 0.17);
  real sx = 56, st = s.stress / 100; int lvS = st < 0.4 ? 0 : st < 0.75 ? 1 : 2;
  static const uint32_t FACE[3] = {0x5bbf5a, 0xe8b730, 0xe0453a};
  uiBox(sx, y - 1, 8, 8, P_(FACE[lvS]));
  c.setFill(UI_O);
  if (lvS == 0) { c.fillRect(sx + 2, y + 2, 1, 1); c.fillRect(sx + 5, y + 2, 1, 1); c.fillRect(sx + 2, y + 4, 1, 1); c.fillRect(sx + 5, y + 4, 1, 1); c.fillRect(sx + 3, y + 5, 2, 1); }
  else if (lvS == 1) { c.fillRect(sx + 2, y + 2, 1, 1); c.fillRect(sx + 5, y + 2, 1, 1); c.fillRect(sx + 2, y + 4, 4, 1); }
  else {
    c.fillRect(sx + 2, y + 1, 1, 1); c.fillRect(sx + 3, y + 2, 1, 1); c.fillRect(sx + 5, y + 1, 1, 1); c.fillRect(sx + 4, y + 2, 1, 1); c.fillRect(sx + 2, y + 5, 4, 1); c.fillRect(sx + 2, y + 4, 1, 1); c.fillRect(sx + 5, y + 4, 1, 1);
    if (blinkOn) { c.setFill(0xe0453a); c.fillRect(sx + 7, y - 3, 1, 2); c.fillRect(sx + 6, y - 2, 3, 1); }
  }
  bar(sx + 11, 34, st, FACE[lvS], s.stress >= 85);
  real dx = 112;
  c.setFill(UI_O); c.fillRect(dx, y, 6, 6); c.setFill(0x7a9a3a); c.fillRect(dx + 1, y + 1, 4, 4); c.setFill(0x4f6e22); c.fillRect(dx + 3, y + 3, 2, 2);
  for (int i = 0; i < 4; i++) {
    uiBox(dx + 9 + i * 9, y, 8, 6, P_(0), false);
    c.setFill(i < s.dirt ? (s.dirt >= 3 && blinkOn ? 0xe0453a : 0x7a8a3a) : 0xd9cfb6); c.fillRect(dx + 10 + i * 9, y + 1, 6, 4);
  }
}

void Game::drawLamps() {
  Canvas& c = *ctx; Fish& s = g->s;
  static const char* icons[3] = {"food", "clean", "touch"};
  for (int i = 0; i < 3; i++) {
    real x = 16 + i * 15, y = 3;
    bool lit = T < lampFlash; for (int j = 0; j < s.comboN; j++) if (s.combo[j] == i) lit = true;
    bool want = s.want == i;
    uiBox(x - 1, y - 1, 15, 15, P_(lit ? (T < lampFlash && ((int)(T * 8)) % 2 ? 0xffd6ea : 0xfff8e8) : 0xb7dcd2));
    if (lit) { c.setFill(BTN_COL[i]); c.fillRect(x, y + 11, 13, 2); }
    c.globalAlpha = lit ? 1 : 0.45;
    drawIcon(c, x + 6, y + 6, icons[i]);
    c.globalAlpha = 1;
    if (want && mode == M_PLAY) {
      c.setFill(sin(T * 6) > 0 ? BTN_COL[i] : 0xfff8e0);
      c.fillRect(x - 2, y - 2, 17, 2); c.fillRect(x - 2, y + 13, 17, 2); c.fillRect(x - 2, y, 2, 13); c.fillRect(x + 13, y, 2, 13);
    }
  }
}

void Game::drawQuests() {
  Canvas& c = *ctx; Fish& s = g->s;
  if (s.questN == 1 && s.quests[0] >= 0 && s.quests[0] < C_COUNT) {   // その28: 目標の結末のおしかた
    const char* f = RECIPE_ICONS[s.quests[0]].recipe;
    // 目標は来たときの枠だけ（いつも画面に出しておく必要はない。ユーザーの指示）
    // 新しい金魚が来たとき：真ん中に大きく（数字 2 倍）5 秒
    real k = T - questT0;
    if (mode == M_PLAY && k > 0 && k < 5 && !ev) {
      real a = k < 0.3 ? k / 0.3 : k > 4.5 ? (5 - k) / 0.5 : 1;
      int sc = formulaScale(f, 140), bw = formulaWidth(f, sc) + 14;
      c.save(); c.globalAlpha = a;
      uiBox(80 - bw / 2, 150, bw, 22, P_(0xfff8e0));   // 名前の札（上）と重ならないよう下に
      drawFormula(c, 80, 161, f, 0xc0501a, sc);
      c.restore();
    }
    return;
  }
  if (s.questN != 3) return;
  // 上のおせわアイコンの右下に、残りの回数（終わったら ✓）
  for (int i = 0; i < 3; i++) {
    real x = 16 + i * 15 + 9, y = 3 + 8;
    bool done = (s.qDone >> i) & 1;
    bool flash = done && (questGot >> i) & 1 && T - questFlash < 1.2 && ((int)(T * 8)) % 2;
    uiBox(x - 1, y - 1, 7, 9, P_(flash ? 0xffffff : done ? 0xffd23a : 0xfff8e8));
    drawGlyph(c, x + 1, y + 1, done ? 'v' : (char)('0' + g->questLeft(i)), 1, done ? UI_O : 0xc0501a);
  }
  // 新しい金魚が来たとき：アイコンと「×回数」を縦に 3 つ並べた枠（文字なし）
  real k = T - questT0;
  if (mode == M_PLAY && k > 0 && k < 5 && !ev) {
    real a = k < 0.3 ? k / 0.3 : k > 4.5 ? (5 - k) / 0.5 : 1;
    c.save(); c.globalAlpha = a;
    uiBox(46, 120, 68, 64, P_(0xfff8e0));   // 名前の札（上）と重ならないよう下に
    for (int i = 0; i < 3; i++) {
      real cy = 132 + i * 20;
      drawIcon(c, 64, cy, QUEST_ICON[i]);
      if ((s.qDone >> i) & 1) drawGlyph(c, 82, cy - 5, 'v', 2, 0xe0a020);
      else { drawGlyph(c, 78, cy - 4, 'x', 2, UI_O); drawGlyph(c, 88, cy - 5, (char)('0' + s.quests[i]), 2, 0xc0501a); }
    }
    c.restore();
  }
  // 全部できたとき：上のアイコン 3 つを金色の枠で 2 秒光らせる
  if (T - questAllT < 2 && ((int)(T * 6)) % 2) {
    c.setFill(0xffd23a);
    c.fillRect(13, 0, 47, 1); c.fillRect(13, 17, 47, 1); c.fillRect(13, 0, 1, 18); c.fillRect(59, 0, 1, 18);
  }
}

void Game::drawTitleMenu() {
  Canvas& c = *ctx; c.textAlign = TA_LEFT;
  auto row = [&](int y, const char* b, const char* s, uint32_t col = UI_O) { uiBox(20, y, 120, 20, P_(0xfffaf0)); drawFormula(c, 33, y + 10, b, UI_O); c.font(9); c.setFill(col); c.fillText(s, 48, y + 14); };
  auto head = [&](const char* s) { c.font(12, F_MARU); c.setFill(UI_O); c.textAlign = TA_CENTER; c.fillText(s, 80, 74); c.textAlign = TA_LEFT; };
  uiBox(12, 56, 136, 128, RGBA(255, 248, 232, 0.96));
  if (titlePage == 1) {
    head(tr("メニュー", "Menu", "選單"));
    row(82, "@b0", ""); c.font(9);   // 言語：選んでいる方だけ濃い札
    static const struct { const char* s; uint8_t x, w; } LG[LANG_N] = {{"日本語", 44, 33}, {"English", 79, 35}, {"中文", 116, 23}};
    for (int i = 0; i < LANG_N; i++) { bool on = i == gLang; if (on) { c.setFill(0x226e64); c.fillRect(LG[i].x, 85, LG[i].w, 14); } c.setFill(on ? 0xffffff : 0x9a8a6a); c.fillText(LG[i].s, LG[i].x + 3, 96); }
    row(106, "@b1", tr("あそびかた", "How to play", "玩法")); if (mode != M_MENU) row(130, "@b2", tr("最初からやり直す", "Erase save", "清除紀錄重來"), 0xc0301a);
    else row(130, "@b2", tr("タイトルにもどる", "Back to title", "回到標題"), canTitle() ? 0x3a2418 : 0xb8a890);   // 死に際は選べない（うすい字）
    row(154, "@b3", tr("もどる", "Back", "返回"));
  } else if (titlePage == 3) {
    head(tr("ぜんぶ消しますか？", "Erase it all?", "要全部清除嗎？"));
    c.font(9); c.setFill(UI_O); c.textAlign = TA_CENTER;
    std::string n = std::to_string(g->zukanCount()) + " / " + std::to_string(ZUKAN_N);
    c.fillText((std::string(tr("図鑑 ", "Cards ", "圖鑑 ")) + n).c_str(), 80, 92);
    c.fillText((tr("金魚 ", "Goldfish ", "金魚 ") + std::to_string(g->fishNo) + tr(" 匹", "", " 隻")).c_str(), 80, 105);
    c.setFill(0xc0301a); c.fillText(tr("元には戻せません", "This cannot be undone", "清除後無法復原"), 80, 120); c.textAlign = TA_LEFT;
    row(130, "@b1", tr("消す", "Erase", "清除"), 0xc0301a); row(154, "@b3", tr("やめる", "Keep", "取消"));
  } else {
    head(tr("消しました", "Erased", "已經清除")); c.font(9); c.setFill(UI_O); c.textAlign = TA_CENTER;
    c.fillText(tr("はじめから遊べます", "Ready for a new start", "可以從頭開始玩了"), 80, 110); c.textAlign = TA_LEFT; drawFormula(c, 80, 140, "@b0", UI_O);
  }
}
void Game::drawHelp() {   // あそびかた（2 枚：ボタンと画面の見方／お客さんの合図。スタートの前と、メニューから）
  Canvas& c = *ctx; c.textAlign = TA_LEFT;
  uiBox(6, 8, 148, 224, RGBA(255, 248, 232, 0.97));
  c.font(12, F_MARU); c.setFill(UI_O); c.textAlign = TA_CENTER; c.fillText(tr("あそびかた", "How to play", "玩法"), 80, 26);
  auto foot = [&](const char* s, bool blink) {
    c.setFill(0x226e64); c.fillRect(30, 207, 100, 17); c.setFill(0xffffff); c.font(9); c.textAlign = TA_CENTER;
    if (((int)(T * 2)) % 3 || !blink || mode == M_MENU) c.fillText(s, 80, 219);
    c.textAlign = TA_LEFT;
  };
  if (helpPage) {   // 2 枚目：お客さん。ゲームと同じ吹き出しの絵で
    c.font(9); c.setFill(0xc0301a); c.fillText(tr("生き物の合図は 2 つだけ", "Visitors show only 2 signs", "訪客的信號只有 2 種"), 80, 44); c.textAlign = TA_LEFT;
    const char* A[2] = {tr("ハート：ふれあいを押す", "Heart: press Play", "愛心：按互動"), tr("怒り：押さない", "Angry: do not press!", "生氣：不要按")};
    const char* B2[2] = {tr("仲よしになれる", "You become friends", "可以變成好朋友"), tr("押すと死ぬ。ハートを待つ", "It kills! Wait for heart", "按了會死，等愛心")};
    for (int i = 0; i < 2; i++) {
      int y = 56 + i * 42; uiBox(12, y, 136, 34, P_(0xfffdf6)); drawTouchCue(c, 28, y + 27, i == 0, T);
      c.font(9); c.setFill(UI_O); c.fillText(A[i], 43, y + 14); c.font(8); c.setFill(0x7a6248); c.fillText(B2[i], 43, y + 26);
    }
    c.setFill(0xd8c8a0); c.fillRect(14, 142, 132, 1);
    drawFormula(c, 26, 156, "@b2", UI_O); c.font(8); c.setFill(UI_O);
    c.fillText(tr("ふれあいは黄色のボタン", "Play is the yellow button", "互動是黃色按鈕"), 40, 159);
    c.setFill(0xc0301a); c.fillText(tr("ハートを見送ると、おそわれる", "Ignore the heart and it may", "錯過愛心的話，"), 16, 179); c.fillText(tr("こともあります", "attack your goldfish", "金魚可能會被攻擊"), 16, 191);
    foot(helpStart ? tr("どれか押してスタート", "Press to start", "按任意按鈕開始") : tr("もどる", "Back", "返回"), helpStart); return;
  }
  c.font(8); c.setFill(0xc0301a); c.fillText(tr("金魚の死に方 40 種を集めよう", "Collect all 40 goldfish deaths", "收集 40 種金魚死法吧"), 80, 40); c.textAlign = TA_LEFT;
  static const char* const BI[4] = {"@b0 @food", "@b1 @clean", "@b2 @touch", "@b3 @net"};
  const char* BT[4] = {tr("餌をやる", "Feed", "餵食"), tr("掃除する", "Clean", "清潔"), tr("ふれあう", "Play", "互動"), tr("死んだらすくう", "Scoop when dead", "死了就撈起來")};
  for (int i = 0; i < 4; i++) { int y = 45 + i * 16; uiBox(12, y, 136, 15, P_(0xfffdf6)); drawFormula(c, 34, y + 7, BI[i], UI_O); c.font(9); c.setFill(UI_O); c.fillText(BT[i], 60, y + 11); }
  c.setFill(0xd8c8a0); c.fillRect(14, 111, 132, 1);
  // 画面の見方：本物と同じ絵のとなりに、ひとこと
  auto say = [&](int y, const char* s) { c.font(8); c.setFill(UI_O); c.fillText(s, 46, y); };
  uiBox(24, 114, 6, 22, P_(0xe6dcc4)); c.setFill(0xf2c830); c.fillRect(25, 121, 4, 14); say(123, tr("お世話 15 回で", "After 15 cares,", "照顧滿 15 次，")); say(133, tr("一生が終わる", "its life ends", "一生就結束"));
  int y = 139; c.setFill(UI_O); c.fillRect(13, y, 6, 6); c.setFill(0xc98a3a); c.fillRect(14, y + 1, 4, 4);
  uiBox(22, y - 1, 8, 8, P_(0x5bbf5a)); c.setFill(UI_O); c.fillRect(24, y + 2, 1, 1); c.fillRect(27, y + 2, 1, 1); c.fillRect(24, y + 4, 4, 1);
  c.fillRect(33, y, 6, 6); c.setFill(0x7a9a3a); c.fillRect(34, y + 1, 4, 4); say(146, tr("おなか・ストレス・よごれ", "Hunger, stress, dirt", "肚子、壓力、髒污"));
  int ty = 152 + (int)RN(sin(T * 6)); c.setFill(UI_O); c.fillRect(22, ty, 9, 1); c.setFill(BTN_COL[B_FEED]); c.fillRect(23, ty + 1, 7, 1); c.fillRect(24, ty + 2, 5, 1); c.fillRect(25, ty + 3, 3, 1); c.fillRect(26, ty + 4, 1, 1);
  say(158, tr("今してほしいこと", "What it wants now", "牠現在想要的事"));
  // 同時押し：丸＋丸 と、開くものの名前だけ（ユーザーの希望 2026-12-24）
  static const char* const PR[3] = {"@b0 + @b3", "@b1 + @b3", "@b2 + @b3"};
  const char* PT[3] = {tr("図鑑", "Card book", "圖鑑"), tr("メニュー", "Menu", "選單"), tr("音量", "Volume", "音量")};
  for (int i = 0; i < 3; i++) { drawFormula(c, 34, 170 + i * 13, PR[i], UI_O); c.font(9); c.setFill(UI_O); c.fillText(PT[i], 60, 174 + i * 13); }
  foot(tr("つぎへ  1 / 2", "Next  1 / 2", "下一頁  1 / 2"), true);
}

void Game::renderTitle() {
  Canvas& c = *ctx;
  drawTankCached(c, T, 0);
  if (mode == M_BOOT) {
    real t = T - bootT, D = BOOT_T;
    real fill = t < D * 0.45 ? t / (D * 0.45) : jmax(0.0, 1 - (t - D * 0.55) / (D * 0.45));
    c.setFill(RGBA(236, 255, 250, floor(0.85 * jmin(1.0, fill * 1.2) * 1000 + 0.5) / 1000));
    real top = RN(H - H * jmin(1.0, (t / (D * 0.45)) * 1.1));
    c.fillRect(0, jmax(0.0, top), W, H);
    for (auto& b : bootBubbles) {
      real tt = t - b.d; if (tt < 0) continue;
      real y = H + 12 - tt * b.v; if (y < -12) continue;
      real x = b.x + sin(tt * b.w + b.ph) * 3;
      drawBubble(c, RN(x), RN(y), b.r);
    }
    if (t > D * 0.6) for (int i = 0; i < 12; i++) { real a = fmod(t * 3 + i * 0.37, 1); if (a < 0.2) { c.setFill(0xffffff); c.fillRect((i * 53) % 150 + 5, (i * 97) % 220 + 10, 2, 2); } }
    return;
  }
  if (titlePage == 2) { drawHelp(); return; }
  if (titlePage) { drawTitleMenu(); return; }
  // 並びはユーザーのスケッチどおり：題名 → 金魚 → スタートの 3 つのボタン → メニュー。どれも画面と長方形のまん中にそろえる
  for (auto& r : TITLE_RUN) { c.setFill(TITLE_PAL[r[3]]); c.fillRect((W - TITLE_W) / 2 + r[0], 34 + r[1], r[2], 1); }   // 題名：ユーザーの絵（3 言語とも同じ）
  Opts o; o.set(F_dir, cos(T) > 0 ? 1 : -1).set(F_t, T).set(F_mouth, ((int)(T * 2)) % 2).set(F_eyes, "normal");
  drawFish(c, 80 + RN(sin(T) * 30), 160, o);
  // 網のほかはスタート：小さい丸 3 つを左に寄せて「スタート」と書く（ユーザーの決定 2026-12-24）
  auto dot = [&](int x, int y, uint32_t col) { c.setFill(UI_O); c.fillRect(x - 2, y - 4, 5, 9); c.fillRect(x - 4, y - 2, 9, 5); c.fillRect(x - 3, y - 3, 7, 7); c.setFill(col); c.fillRect(x - 2, y - 3, 5, 7); c.fillRect(x - 3, y - 2, 7, 5); c.setFill(0xffffff); c.fillRect(x - 1, y - 2, 2, 1); c.fillRect(x - 2, y - 1, 1, 1); };
  uiBox(32, 186, 96, 17, RGBA(255, 248, 232, 0.94));
  { const char* st = tr("スタート", "Start", "開始"); c.font(9); c.setFill(UI_O); c.textAlign = TA_LEFT; const real sx = RN(80 - (31 + 6 + c.measureText(st)) / 2);
    for (int i = 0; i < 3; i++) dot((int)sx + 4 + i * 11, 194, BTN_COL[i]); c.setFill(UI_O); c.fillText(st, sx + 37, 198); }
  uiBox(32, 208, 96, 17, RGBA(255, 248, 232, 0.94));   // 網のボタン：メニュー（言語・あそびかた・初期化）。ボタンと文字を合わせてまん中に
  const char* m = tr("メニュー Menu", "メニュー Menu", "選單 Menu"); c.font(8); const real mx = RN(80 - (11 + 5 + c.measureText(m)) / 2);
  drawFormula(c, mx + 6, 216, "@b3", UI_O); c.setFill(UI_O); c.textAlign = TA_LEFT; c.fillText(m, mx + 16, 220);
}

}  // namespace kingyo
