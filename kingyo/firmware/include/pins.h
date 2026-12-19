#pragma once

// ===== TFT (ST7796S, SPI) =====
#define PIN_TFT_CS    10
#define PIN_TFT_RST    9
#define PIN_TFT_DC     8
#define PIN_TFT_MOSI  11
#define PIN_TFT_SCLK  12
#define PIN_TFT_MISO  13   // optional
#define PIN_TFT_BL    -1   // LED is tied to 3V3. Use 7 for PWM dimming.

// ===== I2S amp (MAX98357A) =====
#define PIN_I2S_BCLK   4
#define PIN_I2S_LRC    5
#define PIN_I2S_DIN    6

// ===== Buttons (INPUT_PULLUP, pressed = LOW) =====
#define PIN_BTN_FEED  15   // 餌
#define PIN_BTN_CLEAN 16   // 掃除
#define PIN_BTN_TOUCH 17   // ふれあい
#define PIN_BTN_NET   18   // 網

// ===== Reserved =====
#define PIN_SPARE_7    7   // backlight PWM candidate
#define PIN_SD_CS     14   // future SD card CS (shares MOSI/SCLK/MISO with TFT)

// ===== Screen =====
#define GAME_W 160
#define GAME_H 240
#define PANEL_W 320
#define PANEL_H 480
#define GAME_SCALE 2
