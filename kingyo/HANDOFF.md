# 引き継ぎメモ（2026-12-05・v24 のあと）

新しいチャットに、このファイルの中身をそのまま貼ってください。

## プロジェクト
- ゲーム「bye bye 金魚」（ドット絵の金魚が変な死に方をする育成ゲーム）。リポジトリ rionmizo-ui/rionmizo-ui.github.io の kingyo/、ブランチ claude/wizardly-heisenberg-zedzlt（PR は頼まれたときだけ）
- 毎回の届け方：変えたこと／zip／遊べるページ https://claude.ai/artifact/WWnRiryJYMEkMP6R1sUob1 と見本 https://claude.ai/artifact/Srbg7TqMBwWp4nFdornG2U を更新（どちらも公開中）／確認結果と死因リスト／GitHub に保存／決めることは質問で
- 設計書 https://claude.ai/artifact/Emi5wjEMyzXi62Qsq8nebD は Phase 8 まで v22 のまま
- 作り方：`TERSER=<terser の場所> node tools/build2.js` → out/ にでき、kingyo 直下に game.html などをコピー
- 確認：`node tools/reach_real.js`（51/51）、`node tools/bot.js <game.full.html の絶対パス> want|random|lazy 900 16`、`node tools/logic_difftest.js 300 500`（JS と C++ の一致）、100人パネル `seq 0 99 | xargs -P 6 -I{} sh -c "node tools/panel.js <絶対パス> panel/personas.json {} 16 > r_{}.json"` → `python3 tools/panel_report.py`

## v24 でやったこと（決定済み）
- 寿命を短く（成長 6→3秒、汚れ 75→38秒、イベント・お客さん・しぐさ・ミニゲームの間隔も短く）。結末の条件を少し下げ、重みを tune.js で合わせ直し
- お題3つ（11種から）。上の欄の小箱・来てすぐの紹介・カードに ★☆。3つ達成でまだ見ていない結末 ×4
- イベントとミニゲームのさそいに「○○ボタン！」の文字と、上のボタン枠の点滅
- ESP32 用のルール（kingyo/esp32/src、C++）も同じに。JS と 268,824 手でずれ0。べき乗は V8 と同じ fdpow.h を使う
- 絵の書き出し tools/sprite_export.js → esp32/assets（sprites.bin は 36MB なので git に入れていない）

## 分かったこと（100人パネル）
- 寿命 79→66秒（目標40秒に届かず）。最初のカードまで 78→60秒。15匹目の新カード率 29→53%。ミニゲーム参加 0→2回
- 竜が12%と多すぎる（tune.js の遊び方と実際の遊び方のずれ）
- 絵をそのまま書き出すと 27,646 枚・36MB（64枚ずつ圧縮で 5.0MB）。回転・大きさ違いが大半で、遊ぶたびにまだ増える

## 未解決（決めること）
1. 寿命をさらに縮めるか：ゲージ上限 15→10 にする案（重みの再調整とパネルのやり直しが要る）
2. 竜の出すぎを直すか：tune.js に100人パネルに近い遊び方を足して重みを合わせ直す案
3. ESP32 の絵の方式：①絵を作るプログラム（sprites.js）を C++ に移す（容量小・作業大）②回転を256→16段などに減らして書き出しを有限にする（作業中・容量 数MB）③①と②の組み合わせ
4. 基板の型番（N16R8 など）、画面の型番（ST7796 / ILI9488 など）とタッチかボタン4つか — まだ聞けていない
5. 以前からの保留：Phase 6 の案1〜6、ハトの札の描き直し、網ゲームの難しさ、Phase 7（軽量化：game.html 390,402 バイト、上限まで約9.6KB）、Phase 8
