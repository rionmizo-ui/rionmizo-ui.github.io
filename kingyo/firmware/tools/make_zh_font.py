#!/usr/bin/env python3
"""繁体字（台湾）の小さな字体 src/zhfont_data.h を作る。字体を丸ごと入れると重いので、ゲームで使う字だけを入れる。
使い方（kingyo/firmware で）: python3 tools/make_zh_font.py   訳を直したら必ず動かす（先に tools/make_card_prompts40.py）
要るもの：Pillow、apt の fonts-noto-cjk と xfonts-efont-unicode"""
import gzip, re, tempfile
from PIL import Image, ImageDraw, ImageFont

NOTO, EFONT = '/usr/share/fonts/opentype/noto/NotoSansCJK-Regular.ttc', '/usr/share/fonts/X11/misc/b12.pcf.gz'
src = open('src/card.cpp', encoding='utf-8').read() + open('src/game_draw.cpp', encoding='utf-8').read() + open('src/game_roll.cpp', encoding='utf-8').read()
lines = open('src/card_lines.h', encoding='utf-8').read()
ui = [m for m in re.findall(r'\btr\("[^"]*", "[^"]*", "([^"]*)"\)', src)]
tab = {n: re.findall(r'^  "(.*?)",', b, re.M) for n, b in re.findall(r'(CAUSE_\w+)\[\] = \{(.*?)\n\};', lines, re.S)}
names, says = ''.join(tab['CAUSE_NAME_ZH']), ''.join(tab['CAUSE_LINE_ZH'])
num = '0123456789/.%? No'
SETS = {   # 大きさ：入れる字（無い大きさは、近い大きさから縮めて描く）
    12: says + '死因結局NEW？' + num + ''.join(map(chr, range(0x21, 0x7f))),   # 英数字は 3 言語とも、小さい字はこれで描く（zhUse）
    16: ''.join(ui) + names + says + '日本語English中文Menu？' + num,
    20: '圖鑑？' + num,
    24: names + '選單玩法要全部清除嗎？已經？' + num,
    28: 'bye 金魚',
    32: '？'}
tmp = tempfile.NamedTemporaryFile(suffix='.pcf'); tmp.write(gzip.open(EFONT).read()); tmp.flush()
ef = ImageFont.truetype(tmp.name, 12)
out, sets, total = [], [], 0
for size, chars in SETS.items():
    cs = sorted(set(chars)); f = ImageFont.truetype(NOTO, size, index=3); assert f.getname()[0] == 'Noto Sans CJK TC'
    pad = 2 if size >= 20 else 1; H, rb = size + 2 * pad, (size + 7) // 8; bits, adv = bytearray(), []
    for ch in cs:
        han = '\u4e00' <= ch <= '\u9fff'; im = Image.new('1', (rb * 8, H), 0); d = ImageDraw.Draw(im)
        if size == 12 and han and ch.encode('shift_jis', 'ignore'): d.text((0, pad), ch, font=ef, fill=1)   # 12 ドットの漢字は、小さい字専用のドット字体の方がつぶれない（日本で使わない漢字は粗い形なので Noto）
        else: d.text((0, pad + round(size * 0.88)), ch, font=f, fill=1, anchor='ls')
        assert ch == ' ' or im.getbbox(), ch
        adv.append(min(size, round(f.getlength(ch)))); bits += im.tobytes()
    total += len(bits) + 3 * len(cs)
    row = lambda v: ', '.join(map(str, v))
    out += [f'static const uint16_t ZH{size}_CP[] = {{{row(map(ord, cs))}}};', f'static const uint8_t ZH{size}_ADV[] = {{{row(adv)}}};', f'static const uint8_t ZH{size}_BITS[] = {{{row(bits)}}};']
    sets.append(f'{{{size}, {len(cs)}, ZH{size}_CP, ZH{size}_ADV, ZH{size}_BITS}}'); print(size, len(cs), '字', len(bits), 'バイト')
head = '''// tools/make_zh_font.py が作る（手で直さない）。繁体字の字体：ゲームで使う字だけ
// 字の形：Noto Sans CJK TC（Copyright 2014-2021 Adobe、SIL Open Font License 1.1）
// 12 ドットの漢字：efont-unicode-bdf（Copyright 2000-2004 /efont/ The Electronic Font Open Laboratory ほか、BSD-3-Clause。全文は art/FONT_LICENSES.txt）
#pragma once
#include <stdint.h>
namespace kingyo {
struct ZhSet { uint8_t size; uint16_t n; const uint16_t* cp; const uint8_t* adv; const uint8_t* bits; };
'''
open('src/zhfont_data.h', 'w', encoding='utf-8').write(head + '\n'.join(out) + '\nstatic const ZhSet ZH_SETS[] = {' + ', '.join(sets) + '};\n}  // namespace kingyo\n')
print('合計', total, 'バイト')
