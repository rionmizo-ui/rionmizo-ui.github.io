// cards_data.h — 死亡カードの絵の窓と、図鑑のマスの並び（元はブラウザ版 game.full.html と同じ）
// 2026-12-22: ここに焼いてあった古いカードの絵（約 0.9MB）・ヒントとおしかたの文は、40 枚とも新しい絵（cards_extra.h）になって使わなくなったので消した
#pragma once
namespace kingyo {
static const int CARD_WX = 17, CARD_WY = 65, CARD_WW = 126;
static const int ZK_COLS = 6, ZK_GAP = 2, ZK_GY = 27, ZK_CW = 23, ZK_GX = 11, ZK_CH = 18, ZK_COMPACT = 1;
static const int SMALL_X = 12, SMALL_Y = 197, SMALL_W = 34;
}  // namespace kingyo
