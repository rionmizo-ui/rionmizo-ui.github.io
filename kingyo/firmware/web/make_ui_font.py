#!/usr/bin/env python3
"""画面の外の文字（ボタン・ランキング）で、ゲーム用の字体に入っていない字だけを足す（kingyo/firmware で：python3 web/make_ui_font.py）
web/font_uija.woff2・web/font_uitc.woff2 を作る。ipad_template.html の言葉を変えた時と、tools/make_zh_font.py の後に動かす。要るもの：pip の fonttools・brotli"""
import os, re, urllib.request
from fontTools import subset
from fontTools.ttLib import TTFont
URL, CACHE = 'https://raw.githubusercontent.com/google/fonts/main/ofl/', os.path.expanduser('~/.cache/kingyo-fonts')
SRC = {'ja': 'mplusrounded1c/MPLUSRounded1c-Bold.ttf', 'tc': 'huninn/Huninn-Regular.ttf'}
os.makedirs(CACHE, exist_ok=True); path = {}
for k, p in SRC.items():
    path[k] = f'{CACHE}/{os.path.basename(p)}'
    if not os.path.exists(path[k]): urllib.request.urlretrieve(URL + p, path[k])
t = open('web/ipad_template.html', encoding='utf-8').read()
body = re.search(r'const WORDS = .*?\]\];', t, re.S)[0] + re.search(r'const RK = .*?\}\];', t, re.S)[0] + '讀取中…點一下開始請重新整理頁面＋'
for k in SRC:
    have = set(TTFont(f'web/font_{k}.woff2').getBestCmap()); full = set(TTFont(path[k]).getBestCmap())
    want = {ord(c) for c in body if ord(c) > 126} - have
    o = subset.Options(); o.flavor = 'woff2'; f = subset.load_font(path[k], o); s = subset.Subsetter(o); s.populate(unicodes=want & full); s.subset(f)
    subset.save_font(f, f'web/font_ui{k}.woff2', o)
    print(k, len(want & full), '字  無い字:', ''.join(map(chr, sorted(want - full))), os.path.getsize(f'web/font_ui{k}.woff2'), 'bytes')
