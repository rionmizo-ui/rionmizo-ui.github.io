# bye bye 金魚 — 次にやること（新しいチャットにそのまま貼る用）

## 最新の状況（2026-12-08 夕方）
- ESP32への書き込みは「shellの方」（ユーザーのパソコンのPowerShellで動くClaude Code、デスクトップ\kingyo）で行う。クラウドとは GitHub の `kingyo/firmware/LOCAL_LOG.md`（shell→クラウド）と `TODO_FROM_CLOUD.md`（クラウド→shell）でやりとりする
- 動作確認プログラム（firmware/test/bringup）は書き込み成功・起動もした（ボタン部品の読み取り、I2S ok まで確認）
  - 直したこと：pioarduino（Arduino-ESP32 3.x）、LovyanGFX を ESP_I2S.h より先に include、ボタンは起動時の状態との違いで判定、RGB色見本、起動音ドミソ＋ラー1秒
  - 書き込みのあと動かない時は RST を押す（または esptool --after watchdog-reset）
- **2026-12-09 確認完了**：刺し直し後、画面（RGB正しい向き）・ボタン4つ（3本ピン部品、VCC→3V3）・音（ドミソ523/689/788Hz、ラー441Hz、ボタン音）すべて動いた。起動時の「ブー」は確認用のラー1秒（矩形波）。音程が少しずれるのは半周期を整数にしているため（ミ659→689、シ988→1002）。本体版では直す
- **今の問題**：ボタンを3本ピンの部品（VCC/OUT/GND、VCC→3V3）に付けかえたあと、画面が映らず音も出ない。プログラムは動いているので、15〜18の隣の 4/5/6（アンプ）と 8〜13（画面）の線がずれたと見ている。網（GPIO18）だけ idle=HIGH で、OUT が外れている疑い
- **次**：ユーザーが 画面→アンプ→ボタン の順に刺し直して、そのつど確かめる。色（赤と青が逆かも）と音を確認したら、本体版（ゲーム画面だけ、本物のボタン）の移植に進む

## 基本情報
- リポジトリ：rionmizo-ui/rionmizo-ui.github.io の `kingyo/` フォルダ
- 作業ブランチ：`claude/lucid-babbage-kg3v6a`（ここにだけpushする。PRは頼まれた時だけ作る）
- 今のバージョン：v24.2（死因48種、結末14種、ゲージ最大15、休み5秒・押すと起きる）
- 詳しい経緯は `kingyo/HANDOFF.md`、`CHANGELOG.md`、`CHECKS.md` にある
- 本名・学籍番号はリポジトリに入れない

## 公開ページ（更新したら毎回上書きする）
| 名前 | URL |
|---|---|
| 遊べるページ | https://claude.ai/artifact/WWnRiryJYMEkMP6R1sUob1 |
| 見本 | https://claude.ai/artifact/Srbg7TqMBwWp4nFdornG2U |
| 死亡カード帳 | https://claude.ai/artifact/KQHUD3PsquLuWvjDjhYAKS |
| 結末の姿 | https://claude.ai/artifact/Mc1P6CQpyWZNpUNE44WkNr |
| デザイン帳 | https://claude.ai/artifact/Emi5wjEMyzXi62Qsq8nebD |

## 決まったこと
| 項目 | 内容 |
|---|---|
| ゲージ | 最大15のまま |
| 休み | B案：3回押すごとに5秒休む。休み中に押すと「おきた！」で起きる |
| 15マスの配分 | たたき台として作る。4つ目の枠は「みまもり」（3秒何もしないと1マス） |
| 結末の決め方 | 配分で決める。境目にいる時だけ抽選する |
| おまけ（気分+1・一巡+1・金の粒+2） | 一旦保留。あとで決める |
| ESP32 | ブラウザから映す版ではなく、本体だけで動く版を作る。絵は本番のドット絵まで入れる |
| 書き込み方法 | 自分のパソコンをRemote Controlでつないで、Claudeが書き込む |
| 決める時の聞き方 | 選択肢を出して、おすすめを付けて質問する |

## 終わったこと
- v24.2：結末の条件と重みを100人パネルで調整（結末ごとの割合2.5〜11.7%、14種すべて出た）
- 死亡カードに「おしかた（何回押せばいいか）」を追加
- 使っていないコード・重複を削除：game.html 395,833 → 382,196バイト。全154画面で見た目が同じことを確認済み
- 配線：ユーザーのブレッドボードは `HARDWARE.md` / `firmware/include/pins.h` と同じ
  - 画面 CS10 RST9 DC13 MOSI11 SCK12 MISO なし（2026-12-28 に DC を 8 → 13）
  - 音 BCLK4 LRC5 DIN6（アンプのVINは5V）
  - ボタン 餌18・掃除17・ふれあい16・網15（2026-12-24 から。前は 15/16/17/18）
- ESP32をUSBで挿すとLEDが点滅する（電源は来ている）

## 止まっていること
- パソコン（rionspc）でRemote Controlに共有しているフォルダの名前に表示できない文字があり、Claudeから選べない
  - 直し方：`C:\kingyo` のように英数字だけの名前のフォルダを作る → Claudeデスクトップアプリの 設定 → Claude Code → Remote Control で古いフォルダを外して新しいフォルダを追加 → 「追加した」と伝える
  - このフォルダ設定はユーザーがやる必要がある（Claudeからは変えられない）
  - 代わりの方法：Chromeから書き込めるページをClaudeが作り、ユーザーが自分で書き込む

## 次にやること（順番どおり）
1. パソコンにつなぐ：`list_computer_folders` → `request_computer_folder`
2. `firmware/test/bringup` を書き込んで、画面・色・ボタン・音を確かめる
   - 色や向きがおかしい時は、画面の種類（Panel_ST7796かILI9488か）、invert、rgb_order を直す
3. 15マス配分のたたき台を作る
   - えさ・そうじ・ふれあい・みまもりの合計が15
   - 網2回以上ならhermit、金の粒ならgolden、連打ならbugを優先する
   - 100人パネルで確かめて、表にして見せる
4. ESP32の本体版を作る
   - ドット絵を画像にして書き出す（回転の枚数は減らす）
   - 主なアニメーションをC++に移す
5. 更新するたびにやること：CHANGELOG / CHECKS / DEATHS / HANDOFF、zip（`releases/`）、公開ページ、commitしてpush

## よく使うコマンド（`kingyo/` の中で実行）
```
TERSER=<terserの場所> node tools/build2.js
node tools/reach_real.js out/sample.full.html 0 1
node tools/bot.js $PWD/out/game.html want 1500 16
node tools/logic_difftest.js 300 500
node tools/deathlist.js
node tools/cardlist.js out/sample.full.html CARDS.html
```
- 確認するときの目安
  - reach_real：49/49
  - bot：止まった回数（stuck）0
  - difftest：JSとC++の違い 0
  - game.html：400KB以下
- 100人パネル：`seq 0 99 | xargs -P 6 -I{} sh -c "node tools/panel.js $PWD/out/game.full.html panel/personas.json {} 16 > DIR/r_{}.json"`
  - そのあと `python3 tools/panel_report.py panel/personas.json DIR DIR/out.csv` で集計する（約13分）
