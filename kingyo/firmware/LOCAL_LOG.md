# LOCAL_LOG — ローカル（ユーザーのパソコン）での作業記録

新しい記録を一番上に追記する。
## 2026-12-08 15:54 ビルド2回目（pioarduino 取り込み後）

- やったこと：git pull で b08a84b（pioarduino・起動音ドミソ・音量6000）を取り込み、`PLATFORMIO_SRC_DIR=test/bringup` で `pio run -e esp32s3`
- 結果：**失敗**（1回目と同じコンパイルエラー）
  - PLATFORM: Espressif 32 (61.4.0)、framework-arduinoespressif32@4.0.0、framework-arduinoespressif32-libs@6.1.1
  - platform を替えても直らない。原因は ESP_I2S.h の `#define i2s_port_t int` が、あとから読む LovyanGFX の `typedef int i2s_port_t;` を壊すこと（main.cpp で ESP_I2S.h を lgfx_config.h より先に include している）
  - 直し方の候補：main.cpp で `#include "lgfx_config.h"` を `#include <ESP_I2S.h>` より先にする
- エラー部分：

```
In file included from .pio/libdeps/esp32s3/LovyanGFX/src/lgfx/v1/platforms/common.hpp:22,
                 from .pio/libdeps/esp32s3/LovyanGFX/src/lgfx/v1/platforms/device.hpp:20,
                 from .pio/libdeps/esp32s3/LovyanGFX/src/lgfx/v1_init.hpp:24,
                 from .pio/libdeps/esp32s3/LovyanGFX/src/LovyanGFX.hpp:25,
                 from include/lgfx_config.h:3,
                 from test/bringup/main.cpp:3:
.pio/libdeps/esp32s3/LovyanGFX/src/lgfx/v1/platforms/esp32/common.hpp:141:12: error: multiple types in one declaration
  141 |    typedef int i2s_port_t;
      |            ^~~
In file included from test/bringup/main.cpp:2:
C:/Users/rionm/.platformio/packages/framework-arduinoespressif32/libraries/ESP_I2S/src/ESP_I2S.h:21:20: error: declaration does not declare anything [-fpermissive]
   21 | #define i2s_port_t int
      |                    ^~~
.pio/libdeps/esp32s3/LovyanGFX/src/lgfx/v1/platforms/esp32/common.hpp:141:16: note: in expansion of macro 'i2s_port_t'
  141 |    typedef int i2s_port_t;
      |                ^~~~~~~~~~
*** [.pio\build\esp32s3\src\main.cpp.o] Error 1
========================= [FAILED] Took 378.32 seconds =========================
```

- 書き込み：まだしていない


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
