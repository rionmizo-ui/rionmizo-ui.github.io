#!/usr/bin/env python3
# card_recolor.py — オレンジの金魚で描いたカード（<id>_card_orange.png）から、ほかの 5 色のカードを作る
#   python3 tools/card_recolor.py            （kingyo/firmware で実行）
#   python3 tools/card_recolor.py --force    （もうある色のカードも作り直す）
# 色の対応は art/new/card/ref10/fish_colors.json（tools/fishref2png.py が作る）。
# 金魚の体の 4 色（体・濃い所・明るい所・おなか）だけを置きかえる。ほかの色（背景・小物）はそのまま。
# だから金魚の体は fish_colors.json の "オレンジ側" の色ちょうどで塗ること（まぜた中間の色は置きかわらない）。
import os, sys, glob, json
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
CARD = os.path.join(ROOT, 'art', 'new', 'card')
CM = json.load(open(os.path.join(CARD, 'ref10', 'fish_colors.json')))
force = '--force' in sys.argv
hx = lambda s: tuple(int(s[i:i + 2], 16) for i in (1, 3, 5))
made = 0
for fo in sorted(glob.glob(os.path.join(CARD, '*_card_orange.png'))):
    if os.path.basename(fo).startswith('ref'): continue
    src = Image.open(fo).convert('RGBA')
    for col, m in CM.items():
        fn = fo.replace('_card_orange.png', f'_card_{col}.png')
        if os.path.exists(fn) and not force: continue
        mp = {hx(k): hx(v) for k, v in m.items()}
        im = src.copy(); px = im.load()
        for y in range(im.height):
            for x in range(im.width):
                p = px[x, y]
                if p[:3] in mp: px[x, y] = mp[p[:3]] + (p[3],)
        im.save(fn); made += 1
print('made', made, 'cards')
