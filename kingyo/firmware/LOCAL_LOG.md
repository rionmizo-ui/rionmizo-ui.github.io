# LOCAL_LOG — ローカル（ユーザーのパソコン）での作業記録

新しい記録を一番上に追記する。

## 2026-12-08 16:00 ビルド1回目（pioarduino 取り込み前）

- やったこと
  - デスクトップの kingyo フォルダにブランチ claude/lucid-babbage-kg3v6a を clone（コミット 51b0727 の時点）
  - pip で PlatformIO Core 6.2.0 を入れた（pio コマンドにパスが通っていないため python -m platformio で実行）
  - `PLATFORMIO_SRC_DIR=test/bringup` で `pio run -e esp32s3` を実行
- 結果：**失敗**（コンパイルエラー）
  - platform：Espressif 32 (9.0.0)、framework-arduinoespressif32 @ 4.40000.0
  - ESP_I2S.h と LovyanGFX がどちらも `i2s_port_t` を定義していてぶつかる
  - ボード表示が "ESP32-S3-DevKitC-1-N8 (8 MB QD, No PSRAM)"（ini の上書きでフラッシュ16MBにはなる見込み。要確認）
- エラー部分：

```
Compiling .pio\build\esp32s3\FrameworkArduino\FunctionalInterrupt.cpp.o
In file included from .pio\libdeps\esp32s3\LovyanGFX\src/lgfx/v1/platforms/common.hpp:22,
                 from .pio\libdeps\esp32s3\LovyanGFX\src/lgfx/v1/platforms/device.hpp:20,
                 from .pio\libdeps\esp32s3\LovyanGFX\src/lgfx/v1_init.hpp:24,
                 from .pio\libdeps\esp32s3\LovyanGFX\src/LovyanGFX.hpp:25,
                 from include/lgfx_config.h:3,
                 from test\bringup\main.cpp:3:
.pio\libdeps\esp32s3\LovyanGFX\src/lgfx/v1/platforms/esp32/common.hpp:141:12: error: multiple types in one declaration
  141 |    typedef int i2s_port_t;
      |            ^~~
In file included from test\bringup\main.cpp:2:
C:\Users\rionm\.platformio\packages\framework-arduinoespressif32\libraries\ESP_I2S\src/ESP_I2S.h:21:20: error: declaration does not declare anything [-fpermissive]
   21 | #define i2s_port_t int
      |                    ^~~
.pio\libdeps\esp32s3\LovyanGFX\src/lgfx/v1/platforms/esp32/common.hpp:141:16: note: in expansion of macro 'i2s_port_t'
  141 |    typedef int i2s_port_t;
      |                ^~~~~~~~~~
Compiling .pio\build\esp32s3\FrameworkArduino\HEXBuilder.cpp.o
*** [.pio\build\esp32s3\src\main.cpp.o] Error 1
========================= [FAILED] Took 461.97 seconds =========================
```

- 書き込み：まだしていない
- 画面・ボタン・音：まだ確かめていない
- 次：git pull で pioarduino 版（b08a84b）を取り込んで再ビルド
