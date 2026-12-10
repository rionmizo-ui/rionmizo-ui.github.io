# ESP32 本体版への移植計画（2026-12-09）

## 決まっていること
- 表示はゲーム画面（160×240）だけ。320×480 の画面に 2 倍で出す。ボタンは本物 4 つ（餌15・掃除16・ふれあい17・網18、起動時の状態との違いで押下判定）
- 見た目は本番のドット絵（ブラウザ版と同じ）
- 書き込みは「shellの方」（ユーザーのパソコンの Claude Code）。クラウドとは `LOCAL_LOG.md`（shell→クラウド）と `TODO_FROM_CLOUD.md`（クラウド→shell）でやりとり
- ハードは確認済み：画面（ST7796、rgb_order=false で正しい色）、ボタン 4 つ、MAX98357A の音

## 測った結果：JS をそのまま ESP32 で動かすのは無理
- `out/screen.full.html` を Chromium で計測（ボタンを押し続けて約20秒）
  - 1 回の描画あたり fillRect 約 2,100 回（24 コマ/秒で描く）
  - JIT あり：平均 1.06 ms / rAF。**JIT なし（インタプリタ）：平均 3.4 ms / rAF ＝ 1 秒あたり約 0.2 秒**（デスクトップ 1 コア）
  - ESP32-S3（240MHz）はデスクトップ 1 コアより 15〜25 倍遅く、QuickJS は V8 のインタプリタより遅い → **5〜10 倍足りない**
- → **C++ に書き直す**

## 移植のやり方
1. **描画の土台（canvas）**：160×240 の RGB565 バッファに、JS の Canvas と同じ動きをする小さな関数群を作る
   - fillStyle（#rrggbb / rgba()）、globalAlpha（混ぜる）、fillRect、save/restore（translate・clip の四角）、fillText（LovyanGFX の日本語フォントで同じバッファへ）、drawImage（assets/*.png を変換して埋め込む）
   - パソコンでも同じ C++ を動かせるようにして（文字は除く）、ブラウザ版と同じ場面を描いて 1 ドットずつ比べる（`tools/framehash.js` の考え方）
2. **魚の絵は「作る」かわりに「焼いておく」**：sprites.js の魚は `cached(key, fn)` で key 文字列ごとに作ってキャッシュしている（`src/sprites.js` 2147 行）
   - ブラウザで全見本＋全色のボット遊びを流し、key → Grid を全部書き出す（`tools/sprite_export.js` を key 付きに拡張）
   - ESP32 側は key の計算（drawFish の前半）だけ移植し、絵はフラッシュから読む（1 枚ずつ zlib 圧縮、ESP32 の ROM の inflate で展開、PSRAM にキャッシュ）
   - 回転（xform 1/256 周）・縮小（minify 0.05 刻み）も key に含めて焼く
   - 目安：sprite_export の結果は全部で RLE 36MB / gzip 4.7MB（見本の回転込み）。パーティションを「アプリ 3MB＋絵 12MB」程度に変える
3. **静止した小物（POOP など起動時に作る Grid）と、四角で描く物（水・砂・ゲージ・波・泡）** はそのまま C++ に移す
4. **main.js（3,871 行）** はゲームの流れ。ルール部分は `esp32/src/logic.cpp`（JS と一致確認済み）を使う

## 段階
| 段階 | 中身 | ESP32でできること |
|---|---|---|
| 1 | canvas・ボタン・音・ループ・logic.cpp・水槽・砂・ゲージ・魚が泳ぐ | 水槽で金魚が泳ぐ、ボタンが効く |
| 2 | えさ・そうじ・ふれあい・網・休み・満タン | 最後まで遊べる |
| 3 | 結末 14 種・死亡カード・図鑑 | カードと図鑑 |
| 4 | 突然死 34 種・しぐさ・お客さん・イベント | 全部 |
| 5 | BGM・効果音 | 完成 |

## クラウドでのビルド（この環境）
- `pip install platformio`。証明書：`~/.platformio/penv/.../certifi/cacert.pem` などに `/root/.ccr/ca-bundle.crt` を足す
- PlatformIO のレジストリ（api/dl.registry.platformio.org）は通らない
  - tool-scons は PyPI の scons 4.11.1 を `~/.platformio/packages/tool-scons` に手で置く（scons.py・package.json・.piopm）
  - LovyanGFX は GitHub の `#1.3.1` から取る（platformio.ini 変更済み）
- `cd kingyo/firmware && PLATFORMIO_SRC_DIR=test/bringup python3 -m platformio run -e esp32s3` → SUCCESS（2026-12-09）
