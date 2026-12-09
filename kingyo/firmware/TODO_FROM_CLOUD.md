# TODO_FROM_CLOUD — クラウドからshellの方への指示

新しい指示を一番上に書く。終わったら LOCAL_LOG.md に結果を書いて push する。

## 2026-12-09 その7：網・死亡カード・図鑑を本番の絵に（その6とまとめて1回でよい）

その6をまだやっていなければ、最新を pull して1回だけ書き込めばよい（その6の手順・fps の記録はそのまま）。

変えたこと：
- 網：ブラウザ版と同じ絵（柄・輪・網目・袋の水・しずく）
- 死亡カードと図鑑：枠と文字は本体で描き、死因の絵はブラウザ版で描いたものを焼き込んだ（Flash 2.4MB → 3.3MB）
- クラウドのビルドは arduino-esp32 4.0.0 になった（pioarduino の stable が上がったため）。手元が 3.x のままでも動くはず。ビルドが通らなければエラーを貼る

追加で書いてほしいこと：
1. 網のボタンを押している間の fps 行（網を出している5秒の fps / draw）
2. ユーザーに聞いてほしいこと：
   - 網の見た目はおかしくないか
   - 金魚が死んだあと網で回収 → カードの文字（しいん・名前・No.・浮いた/沈んだ）が読めるか、はみ出していないか
   - カードで網 → 図鑑。餌◀・ふれあい▶・掃除▼で動くか、下の枠の文字が読めるか
   - 餌と網の同時押し（0.12秒以内）で図鑑が開くか。押しにくければそう書く

## 2026-12-09 その6：起動ノイズの修正と高速化 → もう一度書き込んで fps を測る

変えたこと：
- 電源を入れた直後の「サーッ」（水の環境音が最初から鳴っていた）を、ボタンを押してから1.5秒かけて小さく入れるように。I2S の最初に無音を流してプツッも防ぐ
- 画面へ送る速さを 40MHz → 80MHz（include/lgfx_config.h の LCD_SPI_HZ）
- 水槽の背景を 1/12 秒ごとに描いて使い回す。金魚の絵を作る計算を速く（PC で描画 0.48ms → 0.23ms、絵は JS と同じまま）
- シリアルの fps 行に sent=（画面のうち送った割合 %）を足した

手順：
1. git pull → `python -m platformio run -e esp32s3` → ★書き込み開始 → upload → ★書き込み完了（PLATFORMIO_SRC_DIR は付けない）
2. シリアルを 40 秒読み、`kingyo start` `ready` と 5 秒ごとの `fps=... upd= draw= push= sent= heap= psram=` を全部 LOCAL_LOG.md に書いて push
3. Guru Meditation / 再起動のくり返しが出たら前後 40 行を貼る
4. ユーザーに聞いてほしいこと：画面が乱れていないか（ノイズ・色ずれ・ちらつき）。乱れていたら include/lgfx_config.h の `#define LCD_SPI_HZ 80000000` を 40000000 に戻して書き直し、その結果も書く

## 2026-12-09 その5：ゲーム本体版（src/main.cpp）を書き込む

ゲーム本体（タイトル→金魚が泳ぐ→ボタン4つで 餌・掃除・ふれあい・網）を C++ に移した。クラウドで `pio run -e esp32s3` が通ることは確認済み（Flash 2.4MB / RAM 23%）。

手順（止まらずに進める。ビルドエラーは3回まで自分で直す）：
1. git pull（ぶつかったら GitHub 側を優先）
2. **PLATFORMIO_SRC_DIR は付けない**（bringup ではなく src/ をビルドする）。環境変数が残っていたら消す
3. `python -m platformio run -e esp32s3` → 「★書き込み開始」→ upload →「★書き込み完了」（watchdog-reset で起動）
4. シリアルを 40 秒読む。その間に、ユーザーに頼まず自分では押せないので、そのまま読むだけでよい
   - 出てほしい行：`kingyo start psram=...`、`ready free=... psram_free=...`、5秒ごとの `fps=.. upd=..ms draw=..ms push=..ms heap=.. psram=..`
   - Guru Meditation / abort / stack overflow / 再起動のくり返しが出たら、その前後 40 行をそのまま貼る
5. LOCAL_LOG.md に上の行を全部書いて push
6. ユーザーに伝えてほしいこと：「タイトル画面が出たら、どれかボタンでスタート。餌・掃除・ふれあい・網を押してみて、映り方・音・動きのおかしい所を教えてください」

わかっている未完成の所（バグ報告は不要）：
- 網の絵・死亡カード・図鑑は仮の絵
- 死に方の専用アニメ、エンディング、イベント、ミニゲームはまだ
- セーブ（電源を切ると最初から）はまだ

## 2026-12-08 その4：ボタン部品（VCC/OUT/GND）・色・音の確認

変えたこと（test/bringup/main.cpp）：
- ボタンは起動時に「押していない時の電圧」を測り、それと違ったら押したとみなす（押すとHIGHの部品でもLOWの部品でも動く）。シリアルに `button FEED GPIO 15 idle=HIGH` のように出る
- 画面に 赤・緑・青 の四角（R G B）を出す。赤と青が逆ならユーザーが写真で教えてくれるので、lgfx_config.h の rgb_order を true にする
- 起動時、ドミソのあとに「ラー」を1秒鳴らす（音の確認用）。シリアルに `sound test done`

手順：
1. git pull（ぶつかったら GitHub 側を優先）→ ビルド → 書き込み（★書き込み開始／★書き込み完了）。書き込み後は watchdog-reset で起動
2. シリアルを15秒読んで、button の idle 4行・I2S ok・sound test done を LOCAL_LOG.md に書いて push
3. ボタンを押していないのに pressed が出たら、その行も書く

## 2026-12-08 その3：書き込みまで止まらずに進める（ユーザーの希望）

- 下の「その2」の「止まる」と書いた所では止まらない。自分で直して先へ進み、何をしたかを LOCAL_LOG.md に書く
- フラッシュや PSRAM が設定と違ったら、platformio.ini を実物に合わせて直す（例：8MB なら flash_size 8MB・default_8MB.csv、PSRAM が無い/クアッドなら memory_type と BOARD_HAS_PSRAM を外す）
- ビルドエラーは自分で直す。3回直しても通らない時だけ、そこで止めて記録を push する
- 書き込めない時は、BOOT を押したまま RST の手順をユーザーに頼む（これだけは人の手が要る）

## 2026-12-08 その2：i2s_port_t のぶつかりを直した

原因：ESP_I2S.h が `#define i2s_port_t int` をするので、その後に LovyanGFX の `typedef int i2s_port_t;` が読まれると壊れる。
直し方：test/bringup/main.cpp で `lgfx_config.h`（LovyanGFX）を ESP_I2S.h より先に include するように入れかえた。

手順：
1. git pull（ぶつかったら GitHub 側を優先）
2. `PLATFORMIO_SRC_DIR=test/bringup` で再ビルド
   - まだ同じ i2s_port_t のエラーなら、エラー全文を LOCAL_LOG.md に書いて push して止まる（勝手に別の直し方をしない）
3. 書き込む前に、ボードの中身を確かめて LOCAL_LOG.md に書く：
   `python -m platformio pkg exec -p tool-esptoolpy -- esptool.py --port COMx flash_id`
   - 知りたいこと：Detected flash size（8MB か 16MB か）、PSRAM の有無（Embedded PSRAM 2MB/8MB など）
   - フラッシュが 16MB でない、または PSRAM が 8MB（オクタル）でないなら、書き込まずに LOCAL_LOG.md に書いて push して止まる（platformio.ini を合わせる必要があるため）
4. 「★書き込み開始」→ upload →「★書き込み完了」
5. シリアルモニタで `bringup start` と `I2S ok: start melody` が出るか、起動時にドミソが鳴るか、画面に READY と水色・砂色が出るか、ボタン4つで名前と音が変わるかを確かめて LOCAL_LOG.md に書いて push
