# LOCAL_LOG — ローカル（ユーザーのパソコン）での作業記録

新しい記録を一番上に追記する。
## 2026-12-08 15:59 ★書き込み完了

- BOOT 操作のあと、ポートが COM5（303A:4001）から **COM7（303A:1001、ESP32-S3 の USB-Serial/JTAG）** に変わった
- flash_id（pioarduino の Python で `python -m esptool --port COM7 flash-id`）：**フラッシュ 16MB・PSRAM 8MB**。platformio.ini（qio_opi・16MB）と合っているので直していない

```
esptool v5.6.0
Serial port COM7:
Connecting...
Detecting chip type... ESP32-S3
Connected to ESP32-S3 on COM7:
Chip type:          ESP32-S3 (QFN56) (revision v0.2)
Features:           Wi-Fi, BT 5 (LE), Dual Core + LP Core, 240MHz, Embedded PSRAM 8MB (AP_3v3)
Crystal frequency:  40MHz
USB mode:           USB-Serial/JTAG
MAC:                7c:e8:b1:a4:85:a4

Uploading stub flasher...
Running stub flasher...
Stub flasher running.

Flash Memory Information:
=========================
Manufacturer: 68
Device: 4018
Detected flash size: 16MB
Flash type set in eFuse: quad (4 data lines)
Flash voltage set by eFuse: 3.3V

Hard resetting via RTS pin...
```

- 書き込み：`pio run -e esp32s3 -t upload --upload-port COM7` → **成功**

```
Uploading .pio\build\esp32s3\firmware.bin
Serial port COM7:
Connecting...
Chip type:          ESP32-S3 (QFN56) (revision v0.2)
Uploading stub flasher...
Wrote 20096 bytes (13128 compressed) at 0x00000000 in 0.2 seconds (916.9 kbit/s).
Hash of data verified.
Wrote 3072 bytes (146 compressed) at 0x00008000 in 0.0 seconds (839.8 kbit/s).
Hash of data verified.
Wrote 8192 bytes (47 compressed) at 0x0000e000 in 0.0 seconds (3870.4 kbit/s).
Hash of data verified.
Wrote 453712 bytes (262646 compressed) at 0x00010000 in 2.2 seconds (1663.3 kbit/s).
Hash of data verified.
Hard resetting via RTS pin...
========================= [SUCCESS] Took 16.33 seconds =========================
```

- 書き込みのあと、まだ書き込みモードのままだった（読み取り用スクリプトの RTS/DTR リセットでも DOWNLOAD に戻った）

```
ports: ['COM7']
ESP-ROM:esp32s3-20210327
Build:Mar 27 2021
rst:0x15 (USB_UART_CHIP_RESET),boot:0x0 (DOWNLOAD(USB/UART0))
Saved PC:0x40041a76
waiting for download
```

- `esptool --before no-reset --after watchdog-reset` でリセットしたら、プログラムが動いた。シリアル出力（`bringup start` はポートを開く前に出たので取れていない）：

```
port: ['COM7']
I2S ok: start melody
pressed: TOUCH (GPIO 17)
```

- 画面・ボタン・音：ユーザーに確かめてもらう（まだ聞いていない）
- メモ：書き込みのあとに自動で起動しない時は、RST ボタンを押すか、上の watchdog-reset を使う

## 2026-12-08 15:55 ★BOOT待ち

- ESP32 が書き込みモードに入っていないので、ユーザーに BOOT ボタンの操作を頼んで返事を待っている
- 頼んだ手順：BOOT を押したまま RST（EN）を押して離し、そのあと BOOT も離す

## 2026-12-08 15:55 ビルド3回目（成功）・ボードの中身の確認（失敗）

- やったこと：git pull で 419de0f / e6826b1（include の順番を入れかえ）を取り込み、再ビルド
- ビルド結果：**成功**

```
RAM:   [=         ]   8.3% (used 27180 bytes from 327680 bytes)
Flash: [=         ]   6.8% (used 444639 bytes from 6553600 bytes)
========================= [SUCCESS] Took 58.34 seconds =========================
```

- ポート：`pio device list` → **COM5**（USB VID:PID=303A:4001、ESP32-S3 の内蔵USB）
- flash_id（TODO 手順3）：**失敗**
  - 1回目：`pio pkg exec -p tool-esptoolpy -- esptool.py` は、普段の Python に rich_click が無くて動かない

```
Using tool-esptoolpy@5.6.0 package
Traceback (most recent call last):
  File "C:\Users\rionm\.platformio\packages\tool-esptoolpy\esptool.py", line 34, in <module>
    import esptool
  File "C:\Users\rionm\.platformio\packages\tool-esptoolpy\esptool\__init__.py", line 49, in <module>
    import rich_click as click
ModuleNotFoundError: No module named 'rich_click'
```

  - 2回目：pioarduino の Python（~/.platformio/penv）で `esptool.py --port COM5 flash-id` → つながらない

```
WARNING: DEPRECATED: 'esptool.py' is deprecated. Please use 'esptool' instead. The '.py' suffix will be removed in a future major release.
esptool v5.6.0
Serial port COM5:
Connecting......................................

ERROR: A fatal error occurred: Failed to connect to Espressif device: No serial data received.
For troubleshooting steps visit: https://docs.espressif.com/projects/esptool/en/latest/troubleshooting.html
```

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
