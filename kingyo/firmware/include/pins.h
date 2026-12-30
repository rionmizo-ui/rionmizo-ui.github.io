#pragma once

// ===== TFT (ST7796S, SPI) =====
#define PIN_TFT_CS    10
#define PIN_TFT_RST    9
#define PIN_TFT_DC    13   // 2026-12-28 ユーザー：8 → 13（信号 5 本が 13〜9 でとなりどうしになる）
#define PIN_TFT_MOSI  11
#define PIN_TFT_SCLK  12
#define PIN_TFT_MISO  -1   // 使わない（画面からは読まない。13 は DC が使う）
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
#define PIN_SD_CS     14   // future SD card CS (shares MOSI/SCLK with TFT。MISO は別の足が要る)

// ===== Screen =====
#define GAME_W 160
#define GAME_H 240
#define PANEL_W 320
#define PANEL_H 480
#define GAME_SCALE 2
