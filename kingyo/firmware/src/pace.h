// pace.h — 画面を描く間隔を決める（main.cpp の loop が使う。パソコンの native/pace_test.cpp でも試せる）
// ユーザーの決定（2026-12-22）：なめらかさより、ばらつかない安定した動きを優先する。
// いつもは 24 コマ/秒（30 は仕事時間 23〜33ms の記録に対して余裕がなく、速さが行ったり来たりしやすいのでやめた）。
// 1 コマの仕事（更新＋描画＋転送）が続けて間に合わないときだけ、間に合ういちばん速い間隔まで落とす。切りかえはできるだけ少なく。
#pragma once
#include <stdint.h>

namespace kingyo {

struct Pace {
  static constexpr int N = 6;
  static constexpr int FPS[N] = {24, 20, 15, 12, 8, 6};   // 前は 24 の次が 12 で、少し重いだけで半分の速さになった
  static constexpr uint32_t us(int l) { return 1000000u / FPS[l]; }

  int level = 0;           // FPS の何番目か
  float workUs = 25000;    // 1 コマの仕事時間のならし値
  uint32_t nextUs = 0; bool started = false;
  int over = 0; uint32_t underSince = 0; bool under = false;

  int fps() const { return FPS[level]; }
  bool due(uint32_t now) const { return !started || (int32_t)(now - nextUs) >= 0; }
  // 描き始めるとき。次の時刻は「前の予定＋間隔」（少し遅れても平均がずれない）。1 コマ分より遅れたら、今から数え直す
  void begin(uint32_t now) {
    if (!started || (int32_t)(now - nextUs) >= (int32_t)us(level)) nextUs = now;
    started = true; nextUs += us(level);
  }
  // 描き終わったとき。work＝前のコマからの更新もふくめた仕事時間
  void end(uint32_t now, uint32_t work) {
    workUs = workUs * 0.85f + work * 0.15f;
    int slow = level; while (slow < N - 1 && us(slow) < workUs * 1.1f) slow++;
    int fast = level; while (fast > 0 && us(fast - 1) >= workUs * 1.18f) fast--;   // 上げるときは余裕を多めに見る（行ったり来たりしない）
    // 落とすのは重いコマが 6 つ続いてから（一度だけの引っかかりでは落とさない）
    if (slow > level) { if (work * 1.1f > us(level)) over++; if (over >= 6) { level = slow; over = 0; nextUs = now; } } else over = 0;
    // 上げるのは、余裕が 5 秒続いてから（すぐ上げると、また落ちて速さが何度も変わる）
    if (fast < level) { if (!under) { under = true; underSince = now; } else if (now - underSince > 5000000u) { level = fast; under = false; } } else under = false;
  }
};

}  // namespace kingyo
