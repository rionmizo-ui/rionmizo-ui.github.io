// real.h — 絵とゲームの計算に使う小数の型
// ESP32-S3 は float（単精度）しか速く計算できない（double はソフトで 10 倍以上おそい）ので、
// 本体では KINGYO_FLOAT を立てて float にする。パソコンのテストでは double のまま（JS 版と1ドットまでそろえるため）。
// 長い時間たまっていく値（Game::T など）と、気分の計算（logic）、音（audio）は double のまま。
#pragma once
namespace kingyo {
#ifdef KINGYO_FLOAT
typedef float real;
#else
typedef double real;
#endif
}  // namespace kingyo
