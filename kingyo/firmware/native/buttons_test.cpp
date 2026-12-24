// buttons_test.cpp — ボタンの読み取りと音量の同時押しの試験（buttons.h）
//   g++ -std=gnu++20 -O1 -Isrc native/buttons_test.cpp -o /tmp/buttons_test && /tmp/buttons_test
#include "buttons.h"
#include "../include/pins.h"
#include <stdio.h>
#include <string>
#include <utility>
#include <vector>
using namespace kingyo;
struct Ed { int t, b; bool d; };
static int ng = 0, n = 0;
// loopMs：1 コマの長さ（この間、画面を描いていて読めない）
static std::string play(std::vector<Ed> ed, int loopMs, int noise = 0, std::vector<int>* at = nullptr, bool pl = true) {
  BtnScan sc; BtnCombo vc; bool d[4] = {}; std::string out; unsigned r = 7;
  int now = 0; auto give = [&](int b, bool) { out += b == 0 ? "F" : b == 1 ? "C" : b == 2 ? "T" : "N"; if (at) at->push_back(now); }; auto vol = [&](ComboKind k) { out += k == CB_VOL ? "V" : k == CB_ZUKAN ? "Z" : "M"; if (at) at->push_back(now); };
  for (int t = 0; t < 4000; t += 2) {
    for (auto& e : ed) if (e.t <= t && e.t > t - 2) d[e.b] = e.d;
    bool raw[4]; for (int i = 0; i < 4; i++) { r = r * 1103515245 + 12345; raw[i] = d[i] ^ ((int)((r >> 16) % 100) < noise); }
    sc.sample(t, raw);
    if (t % loopMs < 2) { now = t; for (BtnEvent e; sc.pop(e);) { vc.tick(e.t, give); vc.event(e, pl, give, vol); } vc.tick(t, give); }
  }
  return out;
}
static void ck(const char* name, std::vector<Ed> e, const char* want) { for (int L : {2, 42, 66, 125}) for (int nz : {0, 3, 10, 20}) { n++; auto o = play(e, L, nz); if (o != want) { ng++; printf("NG %s（1 コマ %dms・ノイズ%d%%）：%s（正しくは %s）\n", name, L, nz, o.c_str(), want); } } }
int main() {
  auto two = [](int a, int la, int gap, int lb) { return std::vector<Ed>{{100, a, true}, {100 + la, a, false}, {100 + gap, 5 - a, true}, {100 + gap + lb, 5 - a, false}}; };
  for (int a : {2, 3}) {
    std::string A = a == 3 ? "N" : "T", B = a == 3 ? "T" : "N"; char b[60];
    for (int gap : {0, 20, 60, 100, 140, 180, 200}) { snprintf(b, 60, "%s が先・%dms おくれ", A.c_str(), gap); ck(b, two(a, gap + 80, gap, 100), "V"); }
    ck("1 つ目がすぐ離れて 120ms", two(a, 60, 120, 60), "V");
    ck("押したまま 600ms おくれ（1 つ目はもう世話になっている）", two(a, 800, 600, 100), (A + "V").c_str());
    ck("別々に押す", two(a, 80, 400, 80), (A + B).c_str());
    ck("1 つだけ", {{100, a, true}, {190, a, false}}, A.c_str()); ck("長押し", {{100, a, true}, {1500, a, false}}, A.c_str());
    ck("同じボタンの連打", {{100, a, true}, {160, a, false}, {220, a, true}, {280, a, false}, {340, a, true}, {400, a, false}}, (A + A + A).c_str());
    ck("押したまま、もう片方を 3 回", {{100, a, true}, {150, 5 - a, true}, {230, 5 - a, false}, {330, 5 - a, true}, {410, 5 - a, false}, {510, 5 - a, true}, {590, 5 - a, false}, {900, a, false}}, "VVV");
    ck("音量のあと、また音量", {{100, a, true}, {130, 5 - a, true}, {250, a, false}, {260, 5 - a, false}, {600, 5 - a, true}, {640, a, true}, {750, a, false}, {760, 5 - a, false}, {1500, a, true}, {1580, a, false}}, ("VV" + A).c_str());
  }
  ck("餌", {{100, 0, true}, {150, 0, false}}, "F"); ck("短い餌 20ms", {{100, 0, true}, {120, 0, false}}, "F"); 
  for (auto p : {std::pair<int, int>{0, 3}, {3, 0}, {1, 3}, {3, 1}}) {   // 図鑑・メニュー
    const int a = p.first, o = p.second; const std::string K = a + o == 3 ? "Z" : "M", A = std::string(1, "FCTN"[a]), B = std::string(1, "FCTN"[o]); char b[60];
    for (int gap : {0, 40, 100, 160, 200}) { snprintf(b, 60, "%s→%s %dms おくれ", A.c_str(), B.c_str(), gap); ck(b, {{100, a, true}, {100 + gap + 80, a, false}, {100 + gap, o, true}, {200 + gap, o, false}}, K.c_str()); }
    ck((A + "→" + B + " 別々").c_str(), {{100, a, true}, {180, a, false}, {500, o, true}, {580, o, false}}, (A + B).c_str());
    n++; auto t = play({{100, a, true}, {150, o, true}, {250, a, false}, {260, o, false}}, 42, 0, nullptr, false); if (t != A + B) { ng++; printf("NG スタート画面では別々：%s\n", t.c_str()); }
  }
  ck("餌→掃除はすぐ別々", {{100, 0, true}, {150, 1, true}, {180, 0, false}, {230, 1, false}}, "FC"); ck("ふれあい→掃除は別々", {{100, 2, true}, {150, 1, true}, {180, 2, false}, {230, 1, false}}, "TC");
  { n++; auto t = play({{100, 3, true}, {150, 2, true}, {250, 3, false}, {260, 2, false}}, 42, 0, nullptr, false); if (t != "V") { ng++; printf("NG スタート画面でも音量：%s\n", t.c_str()); } }
  {   // GPIO の番号から、役目と同時押しが合うか（2026-12-24 ユーザー：餌18・掃除17・ふれあい16・網15）。main.cpp の BTN_PIN と同じ順
    const int pin[4] = {PIN_BTN_FEED, PIN_BTN_CLEAN, PIN_BTN_TOUCH, PIN_BTN_NET};
    auto idx = [&](int g) { for (int i = 0; i < 4; i++) if (pin[i] == g) return i; return 0; };
    for (auto w : {std::pair<int, const char*>{18, "F"}, {17, "C"}, {16, "T"}, {15, "N"}}) ck(("GPIO " + std::to_string(w.first)).c_str(), {{100, idx(w.first), true}, {190, idx(w.first), false}}, w.second);
    struct { int a, b; const char* k; } W[] = {{16, 15, "V"}, {18, 15, "Z"}, {17, 15, "M"}};
    for (auto& w : W) for (int s : {0, 1}) { const int a = idx(s ? w.b : w.a), b = idx(s ? w.a : w.b); ck(("GPIO " + std::to_string(w.a) + "＋" + std::to_string(w.b)).c_str(), {{100, a, true}, {150, b, true}, {250, a, false}, {260, b, false}}, w.k); }
  }
  std::vector<int> at; play({{100, 1, true}, {190, 1, false}}, 2, false, &at); printf("掃除を 1 回押してから効くまで %dms（前は 150ms）\n", at[0] - 100); if (at[0] - 100 > 175) ng++;
  printf("%s %d 通り・NG %d\n", ng ? "NG" : "ALL OK", n, ng); return ng != 0;
}
