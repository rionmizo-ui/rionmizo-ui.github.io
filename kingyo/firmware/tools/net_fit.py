#!/usr/bin/env python3
"""死体の形を測って、ちょうど入る網の大きさの表（src/net_fit.h）を作る。死んだ姿の絵を変えたら、もう一度動かす。
使い方（kingyo/firmware で）: python3 tools/net_fit.py cardshotの実行ファイル 作業フォルダ"""
import math, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
SHOT, TMP = sys.argv[1:3]
ids = [a for a, b in re.findall(r'\{"([a-z]+)", "[^"]+", (?:SUDDEN|ENDING), (\w+)\}', open('src/logic.cpp', encoding='utf-8').read())]
def fit(i):
    o = subprocess.run([SHOT, TMP, i, 'orange', '1', 'full', 'net', 'box'], capture_output=True, text=True, timeout=100).stdout
    m = re.search(r'face (-?\d+)', o); R = [tuple(map(int, r)) for r in re.findall(r'row (-?\d+) (-?\d+) (-?\d+)', o)]
    if not m or not R: return i, None
    f = -1 if int(m[1]) < 0 else 1; l = min(r[1] for r in R); h = max(r[2] for r in R); top, bot = R[0][0], R[-1][0]; cx = (l + h) / 2
    if bot - top > 110: return i, (round(cx) * f, bot - 95, 76, 100, bot)   # 画面いっぱい：下から大網でささえる
    best = None; rim = top + 2; H = bot - rim + 1
    for D in range(max(24, math.ceil(H * 1.1)), max(32, math.ceil(H * 1.6) + 2)):
        rx = 23
        for y, a, b in R:
            v = max(0, (y - rim + 1) / D); rx = max(rx, (max(cx - a, b - cx) + 2.5) / (math.sqrt(1 - v * v) * (1 + 0.1 * math.sin(math.pi * v))))
        if best is None or rx + D * 0.45 < best[0]: best = (rx + D * 0.45, rx, D)
    return i, (round(cx) * f, rim, math.ceil(best[1]), best[2], bot)
with ThreadPoolExecutor(4) as e: T = list(e.map(fit, ids))
with open('src/net_fit.h', 'w', encoding='utf-8') as f:
    f.write('// 自動生成（tools/net_fit.py）。死体がちょうど入る網：中心のずれ（右向きの時）・輪の高さ・輪の半径・袋の深さ・死体の下はし。大人の金魚の大きさ。CauseId の順\n#pragma once\n#include <stdint.h>\nnamespace kingyo {\nstruct NetFit { int8_t dx; int16_t rim, rx, deep, bot; };\nstatic const NetFit NET_FIT[] = {\n')
    for i, t in T: f.write('  {%s},   // %s\n' % (', '.join(map(str, t or (0, -14, 23, 29, 16))), i))
    f.write('};\n}\n')
print(*[(i, t) for i, t in T if t])
