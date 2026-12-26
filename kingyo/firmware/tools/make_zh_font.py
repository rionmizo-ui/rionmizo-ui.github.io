#!/usr/bin/env python3
"""ゲームの丸い字体（3 言語とも）を作る。字体を丸ごと入れると重いので、ゲームで使う字だけを入れる。
  src/zhfont_data.h … 本体用（1 ドット 1 ビット。12〜32 の 6 つの大きさ）   web/font_ja.woff2・web/font_tc.woff2 … Web 版用
使い方（kingyo/firmware で）: python3 tools/make_zh_font.py   画面の言葉を 1 字でも変えたら必ず動かす
小さい漢字は、丸い字体を縮めるとつぶれる（「量」が黒いかたまりになる）ので、ドット専用の字（efont）を太くして、角の 1 ドットを落とす
要るもの：apt の xfonts-efont-unicode、pip の Pillow・fonttools・brotli。字体は初めの 1 回だけ Google Fonts から取ってくる（~/.cache/kingyo-fonts）"""
import glob, gzip, os, re, tempfile, urllib.request
from fontTools import subset
from fontTools.ttLib import TTFont
from PIL import Image, ImageDraw, ImageFont

URL, CACHE = 'https://raw.githubusercontent.com/google/fonts/main/ofl/', os.path.expanduser('~/.cache/kingyo-fonts')
def font_file(path):
    p = os.path.join(CACHE, os.path.basename(path))
    if not os.path.exists(p):
        os.makedirs(CACHE, exist_ok=True); data = urllib.request.urlopen(URL + path, timeout=60).read(); open(p, 'wb').write(data)
    return p
JA, TC = font_file('mplusrounded1c/MPLUSRounded1c-Bold.ttf'), font_file('huninn/Huninn-Regular.ttf')   # 日本語・英語／繁体字

def pcf(n): t = tempfile.NamedTemporaryFile(suffix='.pcf', delete=False); t.write(gzip.open(f'/usr/share/fonts/X11/misc/b{n}.pcf.gz').read()); t.close(); f = ImageFont.truetype(t.name, n); os.unlink(t.name); return f
DOT = {12: pcf(12), 16: pcf(16)}

# 点の表（p[行][列]、1＝塗る）の太らせ方・丸め方
def right(p):   # 右へ 1 ドット。すき間が 1 ドットの所は足さない
    for r in p:
        for i in range(len(r) - 1, 0, -1):
            if not r[i] and r[i - 1] and not (i + 1 < len(r) and r[i + 1]): r[i] = 1
def down(p):
    for j in range(len(p) - 1, 0, -1):
        for i in range(len(p[0])):
            if not p[j][i] and p[j - 1][i] and not (j + 1 < len(p) and p[j + 1][i]): p[j][i] = 1
def cut(p):   # 線がどちらへも 3 ドット以上のびている外の角だけ、1 ドット落とす
    h, w = len(p), len(p[0]); g = lambda i, j: 0 <= i < w and 0 <= j < h and p[j][i]
    c = [(i, j) for j in range(h) for i in range(w) for a in (1, -1) for b in (1, -1) if g(i, j) and not any((g(i - a, j), g(i, j - b), g(i - a, j - b), g(i + a, j - b), g(i - a, j + b))) and all(g(i + k * a, j) and g(i, j + k * b) for k in (1, 2, 3))]
    for i, j in c: p[j][i] = 0

# 使う字：繁体字の文と、そのほかの文に分ける（説明文の // は見ない）
strip = lambda s: re.sub(r'//[^\n]*', '', s)
src = ''.join(strip(open(p, encoding='utf-8').read()) for p in sorted(glob.glob('src/*.cpp') + glob.glob('src/*.h')) if 'zhfont' not in p)
lit = r'"((?:[^"\\]|\\.)*)"'; TR = re.compile(rf'\btr\({lit}, {lit}, {lit}\)')
zh = ''.join(m[2] for m in TR.findall(src)); ja = TR.sub(lambda m: f'"{m[1]}{m[2]}"', src); both = TR.sub('', src)
for name, body in re.findall(r'(CAUSE_\w+)\[\] = \{(.*?)\n\};', src, re.S):
    if name.endswith('_ZH'): zh += body; ja = ja.replace(body, '')
    both = both.replace(body, '')
text = lambda s: ''.join(re.findall(lit, s))
ASCII = ''.join(map(chr, range(0x20, 0x7f)))
use = lambda s: ''.join(sorted({c for c in s if 0x80 <= ord(c) < 0xffff} | set(ASCII)))
SETS = {'JA': (JA, TC, use(text(ja))), 'ZH': (TC, JA, use(zh + text(both)))}   # 使う字体、字が無い時の字体、使う字

out, total = [], 0
for name, (main, sub, chars) in SETS.items():
    cmap = [TTFont(p).getBestCmap() for p in (main, sub)]; pick = [0 if ord(c) in cmap[0] else 1 for c in chars]; sets = []
    lost = [c for c, k in zip(chars, pick) if ord(c) not in cmap[k]]; assert not lost, lost
    out += [f'static const uint16_t {name}_CP[] = {{{", ".join(str(ord(c)) for c in chars)}}};']
    for size in (12, 16, 20, 24, 28, 32):
        fs = [ImageFont.truetype(p, size) for p in (main, sub)]; pad = 2 if size >= 20 else 1; H, rb = size + 2 * pad, size // 8 + 1;   # 幅の 1 ドットの余りは、太くするぶん
        bits, adv = bytearray(), []
        for c, k in zip(chars, pick):
            im = Image.new('L', (rb * 8, H), 0); ImageDraw.Draw(im).text((0, pad + round(size * 0.88)), c, font=fs[k], fill=255, anchor='ls')
            assert c == ' ' or im.getbbox(), c
            wide = 0
            p = [[int(im.getpixel((i, j)) >= 115) for i in range(size + 1)] for j in range(H)]   # 115：これより濃いドットを塗る
            if '\u4e00' <= c <= '\u9fff' and size <= (16 if name == 'JA' else 12) and c.encode('shift_jis', 'ignore'):   # 小さい漢字（日本で使わない漢字は、ドットの字が粗いので丸い字体）
                im = Image.new('1', (rb * 8, H), 0); ImageDraw.Draw(im).text((0, pad), c, font=DOT[size], fill=1); p = [[int(im.getpixel((i, j)) > 0) for i in range(size + 1)] for j in range(H)]
                right(p)
                if size == 16: down(p); wide = 1   # 16 の漢字は、次の字とくっつかないように 1 ドット空ける
                cut(p)
            elif name == 'ZH': right(p)   # Huninn は細い
            bits += b''.join(sum(v << (rb * 8 - 1 - i) for i, v in enumerate(r)).to_bytes(rb, 'big') for r in p); adv.append(min(size, round(fs[k].getlength(c))) + wide)   # 115：これより濃いドットを塗る
        total += len(bits) + len(adv)
        out += [f'static const uint8_t {name}{size}_ADV[] = {{{",".join(map(str, adv))}}};', f'static const uint8_t {name}{size}_BITS[] = {{{",".join(map(str, bits))}}};']
        sets.append(f'{{{size}, {len(chars)}, {name}_CP, {name}{size}_ADV, {name}{size}_BITS}}')
    out += [f'static const ZhSet {name}_SETS[] = {{{", ".join(sets)}}};']
    o = subset.Options(); o.flavor = 'woff2'; o.layout_features = []; o.hinting = False
    f = subset.load_font(main, o); s = subset.Subsetter(o); s.populate(text=chars); s.subset(f); web = f'web/font_{"ja" if name == "JA" else "tc"}.woff2'; subset.save_font(f, web, o)
    print(name, len(chars), '字  もう一方の字体で描く字', ''.join(c for c, k in zip(chars, pick) if k) or 'なし', ' ', web, os.path.getsize(web), 'バイト')
head = '''// tools/make_zh_font.py が作る（手で直さない）。3 言語の丸い字体：ゲームで使う字だけ
// 日本語・英語：Rounded M+ 1c Bold（Copyright 2016 The Rounded M+ Project Authors）  繁体字：Huninn（Copyright 2025 The Huninn Project Authors）
// どちらも SIL Open Font License 1.1。小さい漢字は efont-unicode-bdf（/efont/ The Electronic Font Open Laboratory、BSD-3-Clause）。全文は art/FONT_LICENSES.txt
#pragma once
#include <stdint.h>
namespace kingyo {
struct ZhSet { uint8_t size; uint16_t n; const uint16_t* cp; const uint8_t* adv; const uint8_t* bits; };
'''
open('src/zhfont_data.h', 'w', encoding='utf-8').write(head + '\n'.join(out) + '\n}  // namespace kingyo\n')
print('合計', total, 'バイト')
