# HARDWARE.md — きんぎょのさいご 実機（ESP32-S3）配線・移植メモ

このファイルは、ブラウザ試作（`prototype/`、仕様は `HANDOFF.md`）を ESP32-S3 の実機に載せるための配線と前提のまとめです。
ピン番号は `firmware/include/pins.h` と一致させること。配線を変えたら、このファイルと pins.h を同時に直す。

> 注（v23.3 時点）：このリポジトリでは、ブラウザ版は `kingyo/` 直下（`src/logic.js`・`src/sprites.js`・`src/main.js`・`assets/`）にある。`prototype/` と `test_logic.js` はまだ無い。くわしくは末尾「10. 今のブラウザ版とのずれ」。

---

## 0. Claude Code への指示（そのまま貼れる文）

> `HANDOFF.md` がゲーム仕様、`HARDWARE.md` が実機の配線と移植の前提です。
> 実機版は `firmware/`（PlatformIO、Arduino フレームワーク、LovyanGFX）に作ってください。
> まず「6. 立ち上げ手順」の順に、画面→ボタン→音の確認用スケッチを動かします。
> ゲーム本体は、HANDOFF.md「10. 作り直しの進め方」のルール層（logic.js 相当）を C++ に移植し、`test_logic.js` と同じ結果になることを確認してから、描画・演出・音に進んでください。
> ピン番号は必ず `pins.h` の定数を使い、ソースに直接数字を書かないでください。

---

## 1. 部品

| 部品 | 型番・仕様 | 備考 |
|---|---|---|
| マイコン | ESP32-S3 開発ボード N16R8（フラッシュ16MB・PSRAM 8MB）、DevKitC-1 と同じピン並び | 互換ボードは並びが違うことがある。印刷のピン名で必ず確認 |
| 画面 | 4.0インチ SPI TFT 480×320「4.0 TFT SPI 480X320 V1.1」 | ドライバは ST7796S の見込み（確信度：中）。映らなければ ILI9488 を試す |
| アンプ | MAX98357A（I2S、D級モノラル） | |
| スピーカー | 2W 8Ω | |
| ボタン | 3本ピンのボタン部品 ×4（VCC・OUT・GND。餌・掃除・ふれあい・網） | 2026-12-23 に写真で確認。前は4本足のタクトスイッチの予定だった |
| 電源（試作） | USB 5V 2A 充電器（推奨）／PC の USB | |

---

## 2. 配線表（正）

すべて **ESP32-S3 の左の列（J1）だけ** でつながる。右の列は使わない。

### 2.1 TFT（画面の 9 本）

| TFT ピン | ESP32-S3 | 用途 |
|---|---|---|
| VCC | 3V3 | 電源（3.3V。**5V につながない**） |
| GND | GND | 共通 GND |
| CS | GPIO 10 | チップ選択 |
| RESET | GPIO 9 | リセット |
| DC/RS | GPIO 13（2026-12-28 に 8 から変更） | 命令／データの切り替え |
| SDI(MOSI) | GPIO 11 | データ（ESP32→画面） |
| SCK | GPIO 12 | クロック |
| LED | 3V3 | バックライト常時点灯（明るさ調整するなら空き GPIO 7 に） |
| SDO(MISO) | つながない | 画面からは読まない（13 は DC が使う） |

つながない：T_CLK / T_CS / T_DIN / T_DO / T_IRQ（タッチ）、SD_SCK / SD_MOSI / SD_MISO / SD_CS（SDカード）。

### 2.2 アンプ MAX98357A

**5V が来ていない可能性**：使っている互換ボード（S3-N16R8、2 つの USB-C、`5Vin` と「IN-OUT」の印）は、「IN-OUT」のはんだパッドが開いていると USB の 5V が `5Vin` ピンに出ない。写真では開いて見える（電圧は未測定）。アンプの VIN は **3V3** につなげば、はんだなしで動く（音は 5V より小さい）。5V を使うなら、パッドをはんだでつなぐ。

**音の速さ**：資料では 8・16・32・44.1・48・88.2・96kHz だけに対応し、**22.05kHz は対応外**。本体は 44.1kHz で出す（2026-12-23 まで 22.05kHz で送っていて、無音の原因の候補）。BCLK・LRC・DIN に抵抗は要らない。SD は基板の上の抵抗で「入」になるのがふつう（VIN と SD の間を測って約 1MΩ なら外の抵抗は不要。この基板での値は未確認）

| アンプ ピン | つなぎ先 | 用途 |
|---|---|---|
| VIN | **3V3** | 電源（2026-12-23 から。5V のほうが音は大きいが使わない） |
| GND | GND | 共通 GND |
| BCLK | GPIO 4 | I2S ビットクロック |
| LRC | GPIO 5 | I2S 左右切り替え（WS） |
| DIN | GPIO 6 | I2S 音データ |
| GAIN | つながない | 9dB。うるさければ VIN へ（6dB） |
| SD | VIN が 3V3 の時は **3V3** へ（5V・GND にはつながない） | 3V3 で使うと、基板の抵抗（約 1MΩ の見込み）だけでは「入」の電圧がぎりぎり（計算で約 0.3V。メーカーの評価基板は 634kΩ）で、プツプツの原因の候補（2026-12-23、SD を 3V3 につなぎ、音の頭をなめらかにした版で**消えた**。どちらが効いたかは分けて試していない）。3V3 につなげば必ず「入」（左の音だけになるが、左右に同じ音を送っている）。前の説明：左右を混ぜたモノラル。起動時の「ブツッ」対策をするなら空き GPIO へ |
| 出力 ＋ / − | スピーカーの 2 本 | **どちらも GND につながない**（BTL 出力） |

### 2.3 ボタン（3本ピンの部品）

| ボタン | OUT | VCC | GND |
|---|---|---|---|
| 餌 | GPIO 18 | 3V3 | GND |
| 掃除 | GPIO 17 | 3V3 | GND |
| ふれあい | GPIO 16 | 3V3 | GND |
| 網 | GPIO 15 | 3V3 | GND |

- 色と役目：赤＝餌・水色＝掃除・黄＝ふれあい・緑＝網。GPIO の番号は 2026-12-24 にユーザーの希望で並べかえた（前は 餌15・掃除16・ふれあい17・網18。c836868 までの版は前の番号）
- **VCC を 5V につながない**（OUT から 5V が出て、ESP32 を壊すおそれ）。
- ピンの並びは部品ごとに違う。印刷の文字を見てつなぐ。
- 押して HIGH の部品でも LOW の部品でも動く（起動した時の電圧を「押していない」と覚える）。**ボタンに触らずに電源を入れる。**

### 2.4 予備・使用禁止

| 区分 | GPIO | 理由 |
|---|---|---|
| 空き | 7、14 | 7＝バックライト調光の候補、14＝将来の SD_CS |
| 使用禁止 | 26〜37 | N16R8 のフラッシュ・PSRAM が使用。つなぐと起動しない |
| 避ける | 0・3・45・46 | 起動モードに関わる |
| 避ける | 19・20 | USB |
| 避ける | 43・44 | シリアル（UART0） |
| 避ける | 48 | ボード上の LED |

---

## 3. 配線図

### 3.1 全体図

```
                    ┌──────────────────────────┐
                    │   ESP32-S3 (左の列 J1)    │
                    │                          │
   TFT VCC ─────────┤ 3V3                      │
   TFT LED ─────────┤ 3V3                      │
                    │ RST        (使わない)     │
   AMP BCLK ────────┤ GPIO 4                   │
   AMP LRC  ────────┤ GPIO 5                   │
   AMP DIN  ────────┤ GPIO 6                   │
                    │ GPIO 7     (空き)         │
   BTN 餌 ──────────┤ GPIO 18                  │
   BTN 掃除 ────────┤ GPIO 17                  │
   BTN ふれあい ────┤ GPIO 16                  │
   BTN 網 ──────────┤ GPIO 15                  │
   TFT DC/RS ───────┤ GPIO 13                  │
                    │ GPIO 3     (使わない)     │
                    │ GPIO 46    (使わない)     │
   TFT RESET ───────┤ GPIO 9                   │
   TFT CS ──────────┤ GPIO 10                  │
   TFT MOSI ────────┤ GPIO 11                  │
   TFT SCK ─────────┤ GPIO 12                  │
                    │ GPIO 14    (空き/将来SD)  │
   AMP VIN・SD ─────┤ 3V3                      │
   共通GND ─────────┤ GND                      │
                    └──────────────────────────┘
```

（左の列の上からの並びは DevKitC-1 準拠。確信度：中。実物の印刷と1本ずつ照合すること）

### 3.2 ブレッドボードの電源レール

```
 ＋レールA (3V3) ── ESP32 3V3 ── TFT VCC, TFT LED, AMP VIN, AMP SD, ボタン4個の VCC
 5V は電池の入口（ESP32 の 5Vin）だけ。部品には配らない
 −レール  (GND)  ── ESP32 GND ── TFT GND, AMP GND, ボタン4個の GND
```

- **3V3 と 5V のレールを混ぜない**（TFT を壊すおそれ）。
- **GND は全部共通**。共通でないとまず動かない。
- アンプの VIN・GND は短い線で。

### 3.3 ボタン 1 個ぶん（3本ピンの部品）

```
 3V3 ────── VCC ┐
 GPIO ※ ── OUT ├─ ボタンの部品（※ 餌 18・掃除 17・ふれあい 16・網 15）
 GND ────── GND ┘
```

### 3.4 スピーカー

```
 MAX98357A  OUT+ ───── スピーカー +
            OUT− ───── スピーカー −      ※ OUT− を GND につながない
```

---

## 4. 電源

電流の見積もり（データシートと一般値から。確信度：中）：

| 場面 | 5V 側の電流 |
|---|---|
| 普段（小さめの音） | 約 0.2A |
| 大きな音を鳴らし続ける | 約 0.65A |
| 瞬間最大 | 約 0.9A |

**見直し（2026-12-23、計算。実測はまだ）**：上の「大きな音 0.65A・最大 0.9A」は、アンプを最大まで使った場合の値。ゲームの音は最大音量でも上限の 2 割弱（5,865／32,767）で、アンプの分は平均数 mA。合計は **約 0.15〜0.25A** の見込み（マイコン 40〜110mA、画面 約 100mA、アンプほか 約 10mA。確信度：中）。5V 1A の充電器で足りる。

**音量を上げた（2026-12-24、[C#72]。計算。実測はまだ）**：「大」は上限の約 85〜94% まで使う。スピーカーには瞬間で約 1.2〜1.4W（2W 品）、アンプの電流は瞬間で約 0.3A ふえる。曲と効果音の平均はずっと小さい（平均の強さは上限の約 5%）。PC の USB（0.5A）では、大きな音の瞬間に足りなくなるかもしれない。リセットする時は音量を「中」にするか、電池・1A の充電器で使う。

**「大」を下げた（2026-12-27、ユーザーの希望）**：「大」にすると音が消え、画面が少しちかちかし、起動し直すことがあったので、160000 → **80000**（波の大きさは半分）。計算では、全部の場面で一番大きい所が上限の約 43%（前は約 86%）。「中」38000 は約 20%。

**「大」をなくした（2026-12-27、ユーザーの希望）**：80000 でも 19 秒以内に音が消え、画面に影響が出た（「中」38000 は 50 分合格）。音量は消音・小（18000）・中（50000）の 3 段。中 50000 は 11 秒と 37 秒でだめだった（低い音で画面がぐらつき、音が消える）。

**低い音を弱めた（2026-12-27、ユーザーの希望）**：曲の電気の半分以上が 200Hz より下だったので、`audio.cpp` で弱めた。画面のぐらつきは消えたが、音圧がなくなり、中 50000 は音割れした。今は低い音を 8 割残し、小 28000・中 38000（一番強い所の電気は、計算で前の中 38000 の約 65%）。実機での効き目は未確認。

| 電源 | 判断 |
|---|---|
| PC の USB 2.0（0.5A） | 小音量なら可。大音量でリセットの恐れ |
| PC の USB 3.0（0.9A） | ほぼ可 |
| USB 充電器 5V 2A | 推奨 |

- 動作中にリセットする → まずソフトで音量を下げる → だめなら 2A 電源へ。
- 将来のバッテリー化（3.7V 2100mAh リポ）：電池 → 保護回路つき TP4056（USB-C）→ スイッチ → 5V 2A 以上の昇圧 → ESP32 の 5V。または充電＋昇圧の一体モジュール（IP5306 等）。試作中は USB 給電のほうが安全。目安の持ち時間は普段約6時間（確信度：中）。

### 4.1 電池内蔵（2026-12-23 ユーザーが決定・手持ちの部品で作る。電池で動いた）

使う部品（写真で確認）：リポ電池 604565（3.7V 2100mAh）、Type-C の充電基板（4056・保護つき）、昇圧基板 MT3608（出力 5〜28V を青いネジで調整）、3 本足のロッカースイッチ（2026-12-23 に決定。小さいスライド型は流せる電流の余裕が小さいのでやめた）。

```
 電池 赤 → B+ [充電基板] OUT+ → スイッチ → VIN+ [MT3608] VOUT+ → ESP32 5Vin
 電池 黒 → B− [充電基板] OUT− ───────────→ VIN− [MT3608] VOUT− → ESP32 GND
 充電は充電基板の USB-C から（電源スイッチは切る）
```

| 項目 | 内容 | 確信度 |
|---|---|---|
| MT3608 | **5.0V に合わせてから** ESP32 をつなぐ。買ったままだと 5V より高いことがあり、ESP32 を壊すおそれ。回す向きは資料で食い違うので、必ずテスターを見て決める | 高 |
| 充電しながら遊ぶ | **しない**。電気の分け道がないので、充電の終わりを見つけられないことがある | 中〜高 |
| 充電の電流 | ふつう 1A（容量の約 0.48 倍）。この基板の設定は未確認 | 中 |
| GND | 必ず **OUT−** から取る。B− と OUT− をつなぐと保護が働かない | 高 |
| 動く時間（計算） | 約 4.8〜7.9 時間（5V 側 0.15〜0.25A、昇圧の効率 85%、容量の 9 割を使う仮定） | 中 |
| 保護で切れる電圧 | 約 2.4V と低い。電池のために、画面が乱れたり止まったりしたらすぐ切って充電する。残量の表示はない | 中 |
| スイッチの位置 | 充電基板と MT3608 の間（電池側）。切ると MT3608 も止まり、電池がほとんど減らない。定格の印刷は 6A 250V／10A 125V | 中 |
| スイッチの足 | テスターの導通で、「｜」で鳴り「○」で鳴らない 2 本を使う。残りの 1 本は使わず絶縁 | 高 |
| `5Vin` から入れる | 手元のボードで動いた（5Vin 5.0V → 3V3 3.3V）。「IN-OUT」は**開けたまま**（つなぐと USB とぶつかる） | 高（実測） |

**進み具合（2026-12-23、ユーザーの報告）**：**電池でゲームが動いた**。導通の検査は全部合格、電池 3.7V、充電基板の OUT も 3.7V、MT3608 の出力 5.0V、ESP32 の 5Vin 5.0V・3V3 3.3V。スイッチは「｜」が入・「○」が切。はんだの写真は見ていない。残り：30 分続けて遊ぶ、充電（スイッチは切）、電流の実測、青いネジを止める、ブレッドボードから基板へのはんだづけ。

順番（★は値が合うまで先へ進まない）：
1. スイッチの足を導通で決める。
2. 充電基板 OUT+ → スイッチ → MT3608 VIN+、OUT− → VIN− をはんだづけする。VOUT 側には**まだ何もつながない**。スイッチは切。★OUT+ と OUT−、VIN+ と VIN−、B+ と B− が導通で鳴り続けないか確かめる。
3. ★電池の赤が＋か、3.0〜4.2V かを測る。**黒 → B−、赤 → B+ の順に 1 本ずつ**はんだづけする（もう 1 本の先はテープで絶縁。2 本を同時に切ったり触れさせたりしない）。
4. OUT+ と OUT− の間を測る。0V なら、充電基板に USB-C を短くつなぐと出ることがある。
5. ★スイッチを入れ、VOUT+ と VOUT− の間を測りながら青いネジを回して **5.0V（4.9〜5.1V）** にする。切って入れ直し、もう一度測る。
6. スイッチを切り、VOUT+ → 5Vin、VOUT− → GND。ほかの部品は外しておく。★入れて 3V3 ピンが 3.2〜3.4V か測る。
7. 切ってから、画面 → ボタン → アンプの順に足し、そのたびに動きを見る。
8. 動いたら青いネジを接着剤などで止める。

- 書き込みで PC の USB をつなぐ時は、電源スイッチを切る。
- 電池は押さえつけない・ネジの先を当てない・電池に直接はんだごてを当てない・ふくらんだら使わない。熱くなったらすぐ外す。初めての充電はそばで見る。

---

## 5. 移植の前提（ソフト側）

### 5.1 画面の対応

| 項目 | 値 |
|---|---|
| ゲームの内部解像度 | 160×240（縦） |
| パネル | 320×480（ST7796 の縦向き） |
| 拡大率 | **ちょうど 2 倍**（160×2=320、240×2=480）。余白なし |
| 向き | 本体は縦持ち（rotation 0。上下逆なら 2） |

- 描画は 160×240・16bit のスプライト（76,800 バイト、内部 RAM に収まる）に描き、2 倍で転送する。
- 全画面転送の時間（計算値）：SPI 40MHz で約 61.4ms、80MHz で約 30.7ms。12 コマ/秒の 1 コマは約 83.3ms なので 40MHz でも間に合う計算。ただし拡大処理の CPU 時間は含んでいない（確信度：中）。遅ければ「変化した行だけ送る」「80MHz を試す（配線が長いと化ける）」。

### 5.2 入力

- `HANDOFF.md` 2章の操作をそのまま実装する：餌＝GPIO18、掃除＝GPIO17、ふれあい＝GPIO16、網＝GPIO15。
- チャタリング除去：約 20ms。
- **餌＋網の同時押し（0.12 秒以内）で図鑑**。図鑑の中は 餌＝←、ふれあい＝→、掃除＝↓、網＝もどる。

### 5.3 音

- 試作の WebAudio 合成を、I2S（GPIO 4/5/6）へ流すソフト合成に置き換える。音声ファイルは使わない。
- サンプリング 22,050Hz・16bit・モノラルから始める。

### 5.4 保存

- `localStorage goldfish_v1` の代わりに `Preferences`（NVS）。図鑑・前の結末・何匹目・進行中の魚。

### 5.5 SD カード

- 使わない（素材が 16MB に収まる限り）。素材を減色した合計サイズを測ってから決める。
- 使う場合：SD_SCK→12、SD_MOSI→11、SD_MISO→13 は 2026-12-28 から DC が使うので別の足（7 など）、SD_CS→14。表の上辺 J4 にピンヘッダのはんだ付けが必要。

---

## 6. 立ち上げ手順（一度に全部つながない）

1. **画面だけ** 配線 → `firmware/test/test_display` で色が出るか確認。映らなければ `Panel_ST7796` を `Panel_ILI9488` に替える。
2. **ボタン 4 個** を追加 → シリアルモニタに押したボタン名が出るか確認。
3. **アンプとスピーカー** を追加 → ピッと鳴るか確認（最初は音量小さめ）。
4. 3つとも動いたら、ゲーム本体の移植へ。

---

## 7. ソース（全文）

### 7.1 `firmware/platformio.ini`

```ini
[env:esp32s3]
platform = espressif32
board = esp32-s3-devkitc-1
framework = arduino
board_build.arduino.memory_type = qio_opi
board_build.flash_size = 16MB
board_build.partitions = default_16MB.csv
board_upload.flash_size = 16MB
build_flags =
    -DBOARD_HAS_PSRAM
    -DARDUINO_USB_CDC_ON_BOOT=1
monitor_speed = 115200
lib_deps =
    lovyan03/LovyanGFX@^1.1.16
```

※ `ESP_I2S.h` は Arduino-ESP32 コア 3.x の API。PlatformIO 標準の espressif32 がコア 2.x の場合は、コア 3.x 対応の platform（例：pioarduino）に替えるか、I2S 部分を `driver/i2s_std.h` で書く（確信度：中）。

### 7.2 `firmware/include/pins.h`

```cpp
#pragma once

// ===== TFT (ST7796S, SPI) =====
#define PIN_TFT_CS    10
#define PIN_TFT_RST    9
#define PIN_TFT_DC    13
#define PIN_TFT_MOSI  11
#define PIN_TFT_SCLK  12
#define PIN_TFT_MISO  -1   // 使わない
#define PIN_TFT_BL    -1   // LED is tied to 3V3. Use 7 for PWM dimming.

// ===== I2S amp (MAX98357A) =====
#define PIN_I2S_BCLK   4
#define PIN_I2S_LRC    5
#define PIN_I2S_DIN    6

// ===== Buttons (INPUT_PULLUP, pressed = LOW) =====
#define PIN_BTN_FEED  18   // 餌
#define PIN_BTN_CLEAN 17   // 掃除
#define PIN_BTN_TOUCH 16   // ふれあい
#define PIN_BTN_NET   15   // 網

// ===== Reserved =====
#define PIN_SPARE_7    7   // backlight PWM candidate
#define PIN_SD_CS     14   // future SD card CS (shares MOSI/SCLK/MISO with TFT)

// ===== Screen =====
#define GAME_W 160
#define GAME_H 240
#define PANEL_W 320
#define PANEL_H 480
#define GAME_SCALE 2
```

### 7.3 `firmware/include/lgfx_config.h`

```cpp
#pragma once
#define LGFX_USE_V1
#include <LovyanGFX.hpp>
#include "pins.h"

class LGFX : public lgfx::LGFX_Device {
  lgfx::Panel_ST7796 _panel;   // 映らなければ lgfx::Panel_ILI9488 に替える
  lgfx::Bus_SPI _bus;

public:
  LGFX() {
    {
      auto cfg = _bus.config();
      cfg.spi_host = SPI2_HOST;
      cfg.spi_mode = 0;
      cfg.freq_write = 40000000;
      cfg.freq_read = 16000000;
      cfg.spi_3wire = false;
      cfg.use_lock = true;
      cfg.dma_channel = SPI_DMA_CH_AUTO;
      cfg.pin_sclk = PIN_TFT_SCLK;
      cfg.pin_mosi = PIN_TFT_MOSI;
      cfg.pin_miso = PIN_TFT_MISO;
      cfg.pin_dc = PIN_TFT_DC;
      _bus.config(cfg);
      _panel.setBus(&_bus);
    }
    {
      auto cfg = _panel.config();
      cfg.pin_cs = PIN_TFT_CS;
      cfg.pin_rst = PIN_TFT_RST;
      cfg.pin_busy = -1;
      cfg.panel_width = PANEL_W;
      cfg.panel_height = PANEL_H;
      cfg.offset_x = 0;
      cfg.offset_y = 0;
      cfg.offset_rotation = 0;
      cfg.dummy_read_pixel = 8;
      cfg.dummy_read_bits = 1;
      cfg.readable = true;
      cfg.invert = false;      // 色が反転していたら true
      cfg.rgb_order = false;   // 赤と青が逆なら true
      cfg.dlen_16bit = false;
      cfg.bus_shared = true;
      _panel.config(cfg);
    }
    setPanel(&_panel);
  }
};
```

### 7.4 `firmware/test/bringup/main.cpp`（画面・ボタン・音の確認を1本で）

ボタンを押すと、画面にそのボタン名と色が出て、ボタンごとに違う高さの音が鳴る。手順1〜3のどこまで配線していても動く。

```cpp
#include <Arduino.h>
#include <ESP_I2S.h>
#include "lgfx_config.h"
#include "pins.h"

static LGFX lcd;
static LGFX_Sprite canvas(&lcd);
static I2SClass i2s;

static const int SAMPLE_RATE = 44100;   // アンプ（MAX98357A）は 22050 に対応していない
static const int VOLUME = 2000;   // 最大 32767。最初は小さく

struct Btn {
  int pin;
  const char* name;
  uint16_t color;
  int freq;
  bool last;
  uint32_t changedAt;
};

static Btn btns[4] = {
  {PIN_BTN_FEED,  "FEED",  TFT_ORANGE, 523, true, 0},
  {PIN_BTN_CLEAN, "CLEAN", TFT_CYAN,   659, true, 0},
  {PIN_BTN_TOUCH, "TOUCH", TFT_PINK,   784, true, 0},
  {PIN_BTN_NET,   "NET",   TFT_GREEN,  988, true, 0},
};

static void beep(int freq, int ms) {
  const int n = SAMPLE_RATE * ms / 1000;
  static int16_t buf[512];   // 左右同じ音
  int i = 0;
  const int half = SAMPLE_RATE / (2 * freq);
  while (i < n) {
    int chunk = min(256, n - i);
    for (int k = 0; k < chunk; k++) {
      buf[k * 2] = buf[k * 2 + 1] = (((i + k) / half) % 2) ? VOLUME : -VOLUME;
    }
    i2s.write((uint8_t*)buf, chunk * 2 * sizeof(int16_t));
    i += chunk;
  }
}

static void drawScreen(const char* label, uint16_t color) {
  canvas.fillScreen(0x5E77);                     // 水色っぽい背景
  canvas.fillRect(0, 212, GAME_W, 28, 0xF58E);   // 砂
  canvas.fillCircle(80, 120, 20, color);
  canvas.setTextColor(TFT_BLACK);
  canvas.setTextDatum(middle_center);
  canvas.drawString(label, 80, 60);
  canvas.drawRect(0, 0, GAME_W, GAME_H, TFT_WHITE);  // 160x240 の枠
  canvas.pushRotateZoom(&lcd, PANEL_W / 2, PANEL_H / 2, 0, GAME_SCALE, GAME_SCALE);
}

void setup() {
  Serial.begin(115200);
  delay(300);
  Serial.println("bringup start");

  lcd.init();
  lcd.setRotation(0);
  lcd.fillScreen(TFT_BLACK);

  canvas.setColorDepth(16);
  canvas.createSprite(GAME_W, GAME_H);
  canvas.setTextSize(2);
  drawScreen("READY", TFT_WHITE);

  for (auto& b : btns) pinMode(b.pin, INPUT_PULLUP);

  i2s.setPins(PIN_I2S_BCLK, PIN_I2S_LRC, PIN_I2S_DIN);
  if (!i2s.begin(I2S_MODE_STD, SAMPLE_RATE, I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_STEREO)) {
    Serial.println("I2S init failed");
  } else {
    beep(880, 120);
  }
}

void loop() {
  const uint32_t now = millis();
  for (auto& b : btns) {
    bool v = digitalRead(b.pin);
    if (v != b.last && now - b.changedAt > 20) {   // 20ms のチャタリング除去
      b.last = v;
      b.changedAt = now;
      if (v == LOW) {
        Serial.printf("pressed: %s (GPIO %d)\n", b.name, b.pin);
        drawScreen(b.name, b.color);
        beep(b.freq, 100);
      }
    }
  }
}
```

PlatformIO でこのテストを動かすときは、`firmware/src/` に置くか、`platformio.ini` に `build_src_filter` で切り替える env を足す。

---

## 8. うまくいかないとき

| 症状 | まず疑うところ |
|---|---|
| 画面が真っ白／真っ黒 | ドライバ違い（ST7796→ILI9488）、CS/DC/RST の差し間違い、VCC が 3V3 か |
| 色が反転・赤青が逆 | `cfg.invert` / `cfg.rgb_order` |
| 画面が横倒し・上下逆 | `lcd.setRotation(0〜3)` |
| 起動しない・ブートループ | GPIO 26〜37 や 0/45/46 に何かつないでいないか |
| ボタンが反応しない | VCC が 3V3 か、OUT が 15〜18 か、GND がつながっているか。押したまま電源を入れていないか |
| 音が出ない | VIN と SD が 3V3 か、BCLK/LRC/DIN の順、OUT− を GND につないでいないか |
| 音が鳴るとリセット | 電源不足。音量を下げる → 2A 電源 |

---

## 9. 未確定（要確認）

| 項目 | 状態 | 確信度 |
|---|---|---|
| ボードのピン並びが DevKitC-1 と同じか | 実物で未照合 | 中 |
| TFT のドライバ IC | ST7796S の見込み | 中 |
| 素材（fish_sprites/・死に方コマ）を減色した合計サイズ | 未計測。16MB を超えるなら SD を使う | — |
| 開発環境 | PlatformIO 前提で記述。Arduino IDE なら platformio.ini 以外はそのまま使える | — |

---

## 10. 今のブラウザ版（v23.3）とのずれ（Claude の点検メモ・2026-12-07）

| 項目 | このメモの前提 | 今のブラウザ版 | どうするか |
|---|---|---|---|
| コマ数 | 12 コマ/秒（1コマ 83.3ms） | **24 コマ/秒**（`src/main.js` の `FPS = 24`、1コマ 41.7ms） | 40MHz の全画面転送（61.4ms）は 24 コマに間に合わない。80MHz（30.7ms）＋DMA、変化した行だけ送る、または実機は 12 コマで動かす、のどれかを選ぶ |
| ファイルの場所 | `prototype/`、`test_logic.js`、HANDOFF.md「10. 作り直しの進め方」 | `kingyo/src/logic.js`・`src/sprites.js`・`src/main.js`。`test_logic.js` と HANDOFF.md の10章は無い | 移植を始める前に、logic.js の結果を書き出すテスト（`test_logic.js` 相当）を作る |
| 素材 | `fish_sprites/`・死に方コマ | ユーザーの絵は `assets/*.png`（合計 約39KB）。それ以外の絵の大半は `src/sprites.js` が計算で描いている（縮小後 約200KB のコード） | 絵の容量は問題ない。重いのは「計算で描く部分」を C++ に移すこと（下の選択肢） |
| 電源 | 試作は USB、電池は将来 | 展示用フォームでは「充電式バッテリー内蔵」と回答済み | 電池内蔵に決定（2026-12-23）。4.1 |
| ビルド確認 | — | このファイルの 7 章のソースは、ネットワーク制限（PlatformIO の配布サーバーに接続できない）でコンパイル未確認 | 手元の PC で `pio run` を1回通す |

### 描画の移植の進め方（決める必要あり）
- **A. 全部 C++ に書き直す**：sprites.js（約6,000行）と main.js（約3,800行）の演出を移植する。いちばん忠実だが、作業量が非常に大きい。
- **B. 絵を前もって書き出して再生する**：ブラウザ版から、金魚・お客さん・死に方のコマを画像として書き出し、実機はそれを並べて動かす。作業は軽くなるが、細かい動き（回転・拡大の途中など）は少し粗くなる。
- 推奨：まずルール層（logic.js、約490行）だけ C++ に移してテストで一致を確認し、その間に A/B を決める。
