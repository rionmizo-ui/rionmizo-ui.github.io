#!/usr/bin/env python3
"""死に方の絵（カード・図鑑のマス・下の説明）を art/new/card/*.png から src/cards_extra.h にする。
- カードの絵は 40 枚ともここから（cards_data.h に焼いていた古い絵は 2026-12-22 に消した）

使い方（kingyo/firmware で）:  python3 tools/cards_extra2h.py
絵の置き場所：art/new/card/
  <id>_card_<色>.png  死亡カードの絵の窓   126x83（色は orange lime pink yellow sky purple の 6 つ。金魚の色ちがい）
  <id>_cell.png       図鑑のマスの絵        18x10
  <id>_small.png      図鑑の下の説明の絵    34x28
  （<id> は logic.cpp の CAUSES の id。例 frog）
- どれもふちまで塗る（透明は使わない。透明な所は水の色 #5ecfb4 にする）
- 1 枚でも足りないと card.cpp の static_assert でビルドが止まる（絵のないカードを出さないため）
- 形は cards_data.h と同じ：RGB565 の色の、横 1 列ごとの「同じ色の続き」（数-1, 色の下位, 色の上位）
"""
import os
import re

from PIL import Image

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
SRC = os.path.join(ROOT, 'art', 'new', 'card')
OUT = os.path.join(ROOT, 'src', 'cards_extra.h')
COLORS = ['orange', 'lime', 'pink', 'yellow', 'sky', 'purple']
WATER = (0x5e, 0xcf, 0xb4)


RETIRED = {'bird', 'knotted', 'flat', 'meteor', 'pigeon', 'duck', 'hermit'}   # 2026-12-22 に消した死に方。番号は残し、絵は入れない（logic.h の causeRetired）


def cause_ids():
    s = open(os.path.join(ROOT, 'src', 'logic.cpp'), encoding='utf-8').read()
    body = s[s.index('const Cause CAUSES[C_COUNT] = {'):]
    body = body[:body.index('};')]
    return re.findall(r'\{"([a-z]+)", "', body)


def rle(path, w, h):
    im = Image.open(path).convert('RGBA')
    assert im.size == (w, h), '%s は %dx%d（%dx%d にする）' % (path, im.size[0], im.size[1], w, h)
    out = []
    for y in range(h):
        row = []
        for x in range(w):
            r, g, b, a = im.getpixel((x, y))
            if a < 128: r, g, b = WATER
            row.append((r >> 3) << 11 | (g >> 2) << 5 | (b >> 3))
        x = 0
        while x < w:
            n = 1
            while x + n < w and n < 256 and row[x + n] == row[x]: n += 1
            out += [n - 1, row[x] & 255, row[x] >> 8]
            x += n
    return out


def main():
    ids = cause_ids()
    data, ofs = [], [0]
    card, cell, small, have = [], [], [], []
    def add(path, w, h):
        if os.path.basename(path).split('_')[0] in RETIRED or not os.path.exists(path): return -1
        data.extend(rle(path, w, h)); ofs.append(len(data)); return len(ofs) - 2
    for cid in ids:
        c = [add(os.path.join(SRC, '%s_card_%s.png' % (cid, col)), 126, 83) for col in COLORS]
        if any(v >= 0 for v in c) and not all(v >= 0 for v in c):
            raise SystemExit('%s：カードの絵は 6 色そろえる（足りない色がある）' % cid)
        card.append(c)
        cell.append(add(os.path.join(SRC, '%s_cell.png' % cid), 18, 10))
        small.append(add(os.path.join(SRC, '%s_small.png' % cid), 34, 28))
        if c[0] >= 0 or cell[-1] >= 0 or small[-1] >= 0: have.append('%s(card=%s cell=%s small=%s)' % (cid, 'ok' if c[0] >= 0 else '-', 'ok' if cell[-1] >= 0 else '-', 'ok' if small[-1] >= 0 else '-'))
    n = len(ids)
    L = ['// cards_extra.h — tools/cards_extra2h.py が art/new/card/*.png から作る（手で直さない）',
         '// 死に方の番号（CauseId）ごとの絵。-1 ＝ 絵がない（ゲームから消した死に方）',
         '#pragma once', '#include <stdint.h>', 'namespace kingyo {',
         'static const int EX_N = %d;   // C_COUNT と同じ' % len(ids),
         'static constexpr int16_t EX_CARD[%d][6] = {%s};' % (n, ', '.join('{%s}' % ','.join(map(str, c)) for c in card)),
         'static constexpr int16_t EX_CELL[%d] = {%s};' % (n, ','.join(map(str, cell))),
         'static constexpr int16_t EX_SMALL[%d] = {%s};' % (n, ','.join(map(str, small))),
         'static const uint32_t EX_OFS[%d] = {%s};' % (len(ofs), ','.join(map(str, ofs))),
         'static const uint8_t EX_RLE[%d] = {%s};' % (max(1, len(data)), ','.join(map(str, data)) or '0'),
         '}  // namespace kingyo', '']
    open(OUT, 'w', encoding='utf-8').write('\n'.join(L))
    print('src/cards_extra.h:', ', '.join(have), ' bytes=%d' % len(data))


if __name__ == '__main__':
    main()
