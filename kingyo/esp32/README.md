# bye bye 金魚 — ESP32-S3 版（作業中）

ESP32-S3 と 4 インチ画面で、パソコンなしで遊べるようにするための移植。

## いまできているもの

| 部品 | ファイル | 状態 |
|---|---|---|
| ゲームのルール（確率・ゲージ・結末・図鑑・保存） | `src/logic.h` `src/logic.cpp` | 完成。JS 版と完全一致を確認済み |
| ブラウザと同じべき乗計算 | `src/fdpow.h` | 完成（V8 の Math.pow と 30万件で一致） |
| 一致チェック | `test/difftest.cpp` と `../tools/logic_difftest.js` | `node tools/logic_difftest.js 300 500` |
| 絵（スプライト）の書き出し | `../tools/sprite_export.js` → `assets/` | 書き出し済み（大きさは assets/report.json） |
| 画面・ボタン・音 | — | 基板と画面の型番が決まってから |

## 一致チェックの結果（2026-12-05・v24）

- 300 回 × 500 手 ＝ 268,824 手、30 種類の操作（v24 のお題を含む）（餌・掃除・ふれあい・網・連打・しぐさ・お客さん・結末・図鑑・保存→読み込みなど）
- 1 手ごとに、結果と魚の状態（44 項目）を JS 版と比べ、**ずれ 0**
- 途中で分かったこと：ESP32 や Linux の標準 `pow` は、ブラウザの `Math.pow` と最後の 1 桁が約 10% の確率で違う。
  そのため気分の点数がずれていた。V8 と同じ計算（`fdpow.h`）に置きかえて解決

## 大きさのめやす

| もの | 大きさ |
|---|---|
| ルール部分のプログラム（-Os でビルド） | 約 15KB |
| 保存データ 1 件 | 約 270 バイト（NVS / Preferences にそのまま書く） |

## 使い方（Arduino の場合の例）

```cpp
#include "logic.h"
static double rnd(void*) { return (double)esp_random() / 4294967296.0; }
kingyo::Logic game(rnd, nullptr, rnd, nullptr);
// game.newFish(); game.tick(dt, true); game.startFeed(0); ...
```

保存データは同じ機種の中だけで使う（パソコンで作った保存データは ESP32 では読めない）。
