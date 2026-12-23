// game_roll.cpp — エンドロール（ユーザーの希望 2026-12-24）
//   短い版（図鑑 30 種・約 16 秒）：見つけた死因から 10 種 → 「あと ○ 種」
//   全部の版（40 種・約 64 秒）：40 種 → 見送った匹数 → スタッフ → お客さんと飾り → 題名とひとこと
//   隠しコマンド：スタート画面で網（緑）を 6 回続けて押すと、図鑑がそろっていなくても全部の版が見られる（説明用。記録は変えない）
//   とばす：どれかのボタンを 2 回続けて押す。終わるとスタート画面へ
#include "game.h"
#include "game_util.h"
#include "audio.h"
#include "sprites.h"
#include "title_data.h"
#include "jsmath.h"
#include <algorithm>

namespace kingyo {

static const char* const ROLL_MAKER = "RION";   // 作った人・絵（ユーザーの決定 2026-12-24）
static const real R_FADE = 1.2, R_SPEED = 48, R_HEAD = 46, R_ROW = 32, R_VIS = 11.5, R_LAST = 12;   // 秒・1 秒に流れる（24 コマで 2 ドットずつ。はんぱな数だとガタつく）ドット・見出し・1 行の高さ・お客さん・最後の場面
static const int ROLL_SHORT_N = 10, STAFF_N = 7; static const real STAFF_H = 30, GUEST_H = 12, R_TAIL = 90;
#define RN(v) jround(v)

real Game::rollStrip() const { return R_HEAD + rollIds.size() * R_ROW + R_TAIL + (rollFull ? 34 + STAFF_N * STAFF_H + GUEST_H : 0); }   // 流れる帯の長さ
real Game::rollScrollEnd() const { return R_FADE + (Canvas::H + rollStrip()) / R_SPEED; }
real Game::rollEnd() const { return rollScrollEnd() + (rollFull ? R_VIS + R_LAST : 0); }

void Game::startRoll(bool full) {
  stopMain(); resetScene(); mode = M_ROLL; rollFull = full; rollT = T; rollSkipT = -99; rollPending = 0;
  rollIds.clear();
  for (int p = 0; p < ZUKAN_N; p++) { int k = zukanAt(p); if (full || g->inZukan((CauseId)k)) rollIds.push_back((int8_t)k); }
  while (!full && (int)rollIds.size() > ROLL_SHORT_N) rollIds.erase(rollIds.begin() + (int)(frand() * rollIds.size()));   // 並びはそのまま、10 種だけ残す
  audio.setSong("roll");
}
// 図鑑の数が 30・40 をこえた時だけ、カードを閉じたあとに流す（こえた瞬間だけなので、見たかどうかの記録はいらない）
void Game::rollCheck(int before) {
  int n = g->zukanCount();
  if (before < ZUKAN_N && n >= ZUKAN_N) rollPending = 2; else if (before < ROLL_SHORT_AT && n >= ROLL_SHORT_AT) rollPending = 1;
}
void Game::pressRoll() {
  if (T - rollSkipT < 2) { goTitle(); return; }
  rollSkipT = T; sfx("blink");
}

void Game::renderRoll() {
  Canvas& c = *ctx; const real t = T - rollT, t1 = rollScrollEnd();
  auto center = [&](const char* s, real y, int px, uint32_t col) { c.font(px); c.setFill(col); c.textAlign = TA_CENTER; c.fillText(s, 80, y); c.textAlign = TA_LEFT; };
  auto dim = [&](real a) { if (a > 0) { c.setFill(RGBA(8, 24, 34, a)); c.fillRect(0, 0, W, H); } };
  if (t < t1) {
    // 流れている間は水槽を描かず、暗い 1 色の上に流す（全画面の重ね塗りがなくなって、本体で軽い）
    if (t < R_FADE) { drawTankNow(); dim(t / R_FADE); } else { c.setFill(0x081822); c.fillRect(0, 0, W, H); }
    // 泡は左はしだけ：本体は「変わった所の左はし〜右はし」を送るので、全体に散らすと送る量がふえて重い
    for (int i = 0; i < 4; i++) { real by = H + 6 - fmod(T * (14 + i * 5) + i * 67, (real)(H + 12)); c.setFill(0x2c5a68); c.fillRect(3 + i * 2, RN(by), 1 + i % 2, 1 + i % 2); }
    const real y0 = RN(H - jmax(0.0, t - R_FADE) * R_SPEED);
    auto on = [&](real y) { return y > -R_ROW && y < H + 10; };   // 画面の外の行は描かない
    if (on(y0)) center(tr("死んでいった金魚たち", "The goldfish we lost", "離開我們的金魚們"), y0 + 18, 11, 0xffe9a8);
    for (size_t i = 0; i < rollIds.size(); i++) {
      real y = y0 + R_HEAD + i * R_ROW; if (!on(y)) continue;
      int k = rollIds[i];
      c.setFill(0xfff8e8); c.fillRect(14, y - 1, 36, 30); drawDeathSmall(c, k, 15, (int)y);
      c.font(9); c.setFill(0xffffff); c.fillText(causeName(k), 57, y + 18);
    }
    real y = y0 + R_HEAD + rollIds.size() * R_ROW + 24;
    if (y > -70 && y < H + 10) {
      center(rollFull ? tr("見送った金魚", "Goldfish seen off", "送走的金魚") : tr("まだ見ていない死に方", "Deaths still to find", "還沒看過的死法"), y, 9, 0xffe9a8);
      std::string n = std::to_string(rollFull ? g->fishNo : ZUKAN_N - g->zukanCount()); const int w = (int)n.size() * 16 - 4;
      for (size_t i = 0; i < n.size(); i++) drawGlyph(c, 80 - w / 2 + (int)i * 16, y + 12, n[i], 4, 0xffffff);
    }
    if (rollFull) {   // スタッフロール（役目は小さい黄色、名前は白）。ユーザーと決めた 2026-12-24
      const std::string cast = std::to_string(g->fishNo) + tr(" 匹の金魚", " goldfish", " 隻金魚");
      const char* const ST[STAFF_N][2] = {
        {tr("作った人", "Made by", "製作"), ROLL_MAKER},
        {tr("絵", "Art", "美術"), ROLL_MAKER},
        {tr("手伝い", "Helpers", "協助"), "Claude  Codex"},
        {tr("主演", "Starring", "主演"), cast.c_str()},
        {tr("スタント", "Stunts", "特技"), tr("同じ金魚（代役なし）", "Same goldfish, no doubles", "同一隻金魚（沒有替身）")},
        {tr("客演", "Guest stars", "客串"), tr("カエル、ドジョウ、ナマズ、", "Frog, Loach, Catfish, Snail,", "青蛙、泥鰍、鯰魚、田螺、")},
        {tr("お世話係", "Caretaker", "照顧"), tr("あなた", "You", "你")}};
      real ys = y + R_TAIL - 24; if (on(ys)) center(tr("スタッフ", "Staff", "工作人員"), ys + 14, 11, 0xffe9a8);
      for (int i = 0; i < STAFF_N; i++) { real q = ys + 34 + i * STAFF_H + (i > 5 ? GUEST_H : 0); if (!on(q)) continue; center(ST[i][0], q + 8, 8, 0xffe9a8); center(ST[i][1], q + 20, 9, 0xffffff);
        if (i == 5) center(tr("タニシ、カメ、カニ、エビ", "Turtle, Crab, Shrimp", "烏龜、螃蟹、蝦子"), q + 32, 9, 0xffffff); }   // 客演だけ 2 行
    }
  } else if (t < t1 + R_VIS) {   // もらった飾りの前を、お客さん 7 種が 1 列で横切る
    const real u = t - t1; drawTankNow(); drawAllGifts();
    for (int i = 0; i < VK_COUNT; i++) {
      const real x = RN(-24 + u * 48 - i * 56), gy = SAND_Y + 8; if (x < -30 || x > W + 30) continue;
      switch (i) {
        case VK_SNAIL: drawSnail(c, x, gy - 4, T, 0, false); break;
        case VK_CRAB: drawCrab(c, x, gy, T, false, false); break;
        case VK_SHRIMP: drawShrimp(c, x, gy - 3, T, 1, false); break;
        case VK_TURTLE: drawTurtle(c, x, gy, T, 1); break;
        case VK_LOACH: drawLoach(c, x, gy - 2, T, 1, 0, true); break;
        case VK_CATFISH: drawCatfish(c, x, gy - 50 + RN(sin(T * 2) * 3), T, 1, 0, false); break;
        default: drawFrog(c, x, gy, T, 1, false, 0, 0, 0); break;
      }
    }
    dim(jmax(0.0, 1 - u));
    if (u > 0.6 && u < R_VIS - 0.4) center(tr("遊びに来てくれたお客さん", "Friends who came to visit", "來玩的客人們"), 60, 9, 0x1d4d4a);
  } else {   // 題名と、元気な金魚が 1 匹
    const real u = t - t1 - R_VIS; drawTankNow(); drawAllGifts();
    for (auto& r : TITLE_RUN) { c.setFill(TITLE_PAL[r[3]]); c.fillRect((W - TITLE_W) / 2 + r[0], 22 + r[1], r[2], 1); }
    const real p = jmin(1.0, u / 4); Opts o; o.set(F_dir, 1).set(F_t, T).set(F_mouth, ((int)(T * 2)) % 2).set(F_eyes, "normal");
    drawFish(c, RN(-24 + 104 * (1 - (1 - p) * (1 - p))), 148 + RN(sin(T * 2) * 3), o);
    if (u > 2) {
      uiBox(8, 170, 144, 30, RGBA(255, 248, 232, 0.94));
      center(tr("またね。", "See you.", "再見囉。"), 182, 9, 0x2a1408); center(tr("つぎの金魚が待っています。", "The next goldfish is waiting.", "下一隻金魚在等你。"), 194, 9, 0x2a1408);
    }
  }
  if (T - rollSkipT < 2) { uiBox(24, 219, 112, 16, P_(0xfff8e0)); center(tr("もう一度押すと とばす", "Press again to skip", "再按一次跳過"), 230, 8, 0x2a1408); }
}

}  // namespace kingyo
