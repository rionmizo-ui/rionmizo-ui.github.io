// buttons.h — ボタンの読み取りと、同時押し（音量・図鑑・メニュー）の決め方（main.cpp が使う。パソコンの native/buttons_test.cpp でも試せる）
// 2026-12-24 ユーザー「同時押しが明らかに反応しづらい」
//   前：画面を描いている間（1 コマ 20〜35ms）は読まず、2 つ目が 0.12〜0.15 秒より遅れると別々の世話になっていた
//   今：2ms ごとに読んで時刻をつけてためる。1 つ目を押したままなら、2 つ目が 0.7 秒以内におくれて来ても同時押しになる
#pragma once
#include <stdint.h>

namespace kingyo {

struct BtnEvent { uint32_t t; int8_t b; bool down; };

// 4 つのボタンを決まった間隔で読む。ちがう値で +1・同じ値で -1 と数え、STABLE になったら変わったとみなす。
// 音を大きくすると、ボタンの線にノイズが乗ることがある。「続けて同じ値」だと 1 回の乱れで数え直しになって反応しなくなるので、差し引きで数える
struct BtnScan {
  static constexpr int STABLE = 8;   // 2ms × 8 ＝ 16ms。読みの 20% が乱れても通る（native/buttons_test.cpp）
  static constexpr int N = 32;
  bool state[4] = {}; uint8_t cnt[4] = {};
  BtnEvent q[N]; volatile uint8_t h = 0, tl = 0;   // 読む側（loop）と書く側（タイマー）は 1 つずつ
  void sample(uint32_t now, const bool down[4]) {
    for (int i = 0; i < 4; i++) {
      if (down[i] == state[i]) { if (cnt[i]) cnt[i]--; continue; }
      if (++cnt[i] < STABLE) continue;
      uint8_t n = (uint8_t)((h + 1) % N); if (n == __atomic_load_n(&tl, __ATOMIC_ACQUIRE)) continue;   // いっぱい：次の回にもう一度
      cnt[i] = 0; state[i] = down[i]; q[h] = {now, (int8_t)i, down[i]}; __atomic_store_n(&h, n, __ATOMIC_RELEASE);
    }
  }
  bool pop(BtnEvent& e) {
    if (tl == __atomic_load_n(&h, __ATOMIC_ACQUIRE)) return false;
    e = q[tl]; __atomic_store_n(&tl, (uint8_t)((tl + 1) % N), __ATOMIC_RELEASE); return true;
  }
};

// 同時押し：網＋ふれあい＝音量（どの場面でも。ユーザーの決定 2026-12-24。前は ふれあい＋掃除）、餌＋網＝図鑑・掃除＋網＝メニュー（育てている時と、死んだあと）
// 組になるボタンは、少しだけ待ってからゲームに渡す
//   すぐ離した時：押してから TAP_MS で渡す（前と同じ早さ）。押したままの時：HOLD_MS まで待つ
//   渡したあとでも、1 つ目を押したまま LATE_MS 以内に 2 つ目が来たら同時押し（2 つ目はゲームに渡さない）
enum ComboKind : uint8_t { CB_NONE, CB_VOL, CB_ZUKAN, CB_MENU };
struct BtnCombo {
  static constexpr uint32_t TAP_MS = 150, HOLD_MS = 250, LATE_MS = 700;
  int held = -1; uint32_t heldAt = 0;
  bool down[4] = {}; uint32_t downAt[4] = {}; bool used[4] = {};   // used＝その押しは、もう音量に使った（押したまま、もう片方をくり返し押すと 1 段ずつ変わる）
  static ComboKind kind(int a, int b, bool play) {   // 0餌 1掃除 2ふれあい 3網
    const int m = 1 << a | 1 << b;
    return m == 0b1100 ? CB_VOL : !play ? CB_NONE : m == 0b1001 ? CB_ZUKAN : m == 0b1010 ? CB_MENU : CB_NONE;
  }
  // play：図鑑・メニューの同時押しが使える場面か。give(b, waited)：ゲームに渡す（もう待たなくてよい）。combo(k)：同時押し
  template <class G, class K> void event(const BtnEvent& e, bool play, G give, K combo) {
    const int b = e.b; down[b] = e.down; if (!e.down) return;
    downAt[b] = e.t; used[b] = false;
    int o = held >= 0 && held != b && kind(b, held, play) ? held : -1;
    for (int i = 0; o < 0 && i < 4; i++) if (i != b && down[i]) { const ComboKind k = kind(b, i, play); if (k && ((used[i] && k == CB_VOL) || e.t - downAt[i] <= LATE_MS)) o = i; }
    if (o >= 0) {
      const ComboKind k = kind(b, o, play);
      if (held >= 0 && held != o) give(held, true);
      held = -1; if (k == CB_VOL) used[o] = used[b] = true;
      combo(k); return;
    }
    if (held >= 0) { const int h = held; held = -1; give(h, true); }   // 組にならない：前の分を先に渡す
    bool can = false; for (int i = 0; i < 4; i++) if (i != b && kind(b, i, play)) can = true;
    if (can) { held = b; heldAt = e.t; } else give(b, true);
  }
  template <class G> void tick(uint32_t now, G give) {
    if (held < 0) return;
    const uint32_t d = now - heldAt; if ((int32_t)d < 0) return;
    if (d >= HOLD_MS || (d >= TAP_MS && !down[held])) { const int k = held; held = -1; give(k, true); }
  }
};

}  // namespace kingyo
