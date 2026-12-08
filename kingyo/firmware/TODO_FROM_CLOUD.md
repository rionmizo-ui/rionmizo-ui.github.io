# TODO_FROM_CLOUD — クラウドからshellの方への指示

新しい指示を一番上に書く。終わったら LOCAL_LOG.md に結果を書いて push する。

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
