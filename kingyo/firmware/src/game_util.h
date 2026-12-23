// game_util.h — game_*.cpp で共通に使う、場所の決まりと小さな道具（前は 5 つのファイルに同じものが書いてあった）
#pragma once
#include "audio.h"
#include "game.h"

namespace kingyo {

const Opts& EX(const char* spec);   // game_core.cpp：表情などの指定（文字列）→ Opts。1 回読んだら使い回す

inline constexpr real W = 160, H = 240, WATER = 22, FLOOR = 212, SAND_Y = 220, EAT_Y = 30, AIR_X = 98;   // 画面・水面・底・砂・えさを食べる高さ・エアストーン
inline constexpr real BOOT_T = 2.6;     // 起動の動きの長さ（秒）
inline constexpr real REST_LEN = 5;     // 休けいの長さ（秒）

inline real clampd(real v, real a, real b) { return v < a ? a : v > b ? b : v; }
inline real ease(real p) { return p * p * (3 - 2 * p); }
inline void sfx(const char* n) { audio.play(n); }
inline Fx mkFx(FxK k, real x, real y, real t, real d) { Fx f; f.k = k; f.x = x; f.y = y; f.t = t; f.d = d; return f; }

}  // namespace kingyo
