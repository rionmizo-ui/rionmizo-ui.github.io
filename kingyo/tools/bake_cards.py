# bake_cards.py — bake_cards.js の出力（JSON）から firmware/src/cards_data.h を作る
# python3 tools/bake_cards.py cards.json firmware/src/cards_data.h
# 形式：絵ごとに RGB565 の横の連（[長さ-1][下位][上位] の3バイト、行をまたがない）
import json, base64, sys

d = json.load(open(sys.argv[1]))
ids, colors = d['ids'], d['colors']

def to565(b):
    return [((b[i] >> 3) << 11) | ((b[i + 1] >> 2) << 5) | (b[i + 2] >> 3) for i in range(0, len(b), 3)]

def rle(px, w):
    out = bytearray()
    for y in range(0, len(px) // w):
        row = px[y * w:(y + 1) * w]; i = 0
        while i < w:
            j = i
            while j < w and row[j] == row[i] and j - i < 256: j += 1
            out += bytes([j - i - 1, row[i] & 255, row[i] >> 8]); i = j
    return out

blobs, index = [], {}
def add(b, w):
    data = bytes(rle(to565(b), w))
    if data not in index: index[data] = len(blobs); blobs.append(data)
    return index[data]

card = d['card']
card_ix = [[add(base64.b64decode(d['cardPix'][i][c]), card['w']) for c in colors] for i in ids]
cells = d['cells']
cell_ix = [add(base64.b64decode(d['cellPix'][i]), cells[k]['w']) for k, i in enumerate(ids)]
small = d['small']
small_ix = [add(base64.b64decode(d['smallPix'][i]), small['w']) for i in ids]
def cstr(s): return '"' + s.replace('\\', '\\\\').replace('"', '\\"') + '"'

ofs, pos = [], 0
for bl in blobs: ofs.append(pos); pos += len(bl)
ofs.append(pos)

L = []
L.append('// cards_data.h — tools/bake_cards.js / bake_cards.py で作った絵（手で書きかえない）')
L.append('// 死亡カードの絵の窓と図鑑のアイコン。ブラウザ版 game.full.html で描いたもの')
L.append('#pragma once')
L.append('#include <stdint.h>')
L.append('namespace kingyo {')
L.append('static const int CARD_WX = %d, CARD_WY = %d, CARD_WW = %d, CARD_WH = %d;' % (card['x'], card['y'], card['w'], card['h']))
L.append('static const int CARD_NCAUSE = %d, CARD_NCOLOR = %d;' % (len(ids), len(colors)))
L.append('// 図鑑のマスの並び（drawZukan）')
lay = d['layout']
L.append('static const int ZK_COLS = %d, ZK_GAP = %d, ZK_GY = %d, ZK_CW = %d, ZK_GX = %d, ZK_CH = %d, ZK_COMPACT = %d;' % (lay['COLS'], lay['gap'], lay['gy'], lay['cw'], lay['gx'], lay['ch'], 1 if lay['compact'] else 0))
L.append('static const uint8_t ZK_CELL[%d][4] = {%s};' % (len(cells), ', '.join('{%d,%d,%d,%d}' % (c['x'], c['y'], c['w'], c['h']) for c in cells)))
L.append('// 色の順：%s' % ' '.join(colors))
L.append('static const uint16_t CARD_IMG[%d][%d] = {%s};' % (len(ids), len(colors), ', '.join('{' + ','.join(map(str, r)) + '}' for r in card_ix)))
L.append('static const uint16_t CELL_IMG[%d] = {%s};' % (len(ids), ','.join(map(str, cell_ix))))
L.append('static const int SMALL_X = %d, SMALL_Y = %d, SMALL_W = %d, SMALL_H = %d;' % (small['x'], small['y'], small['w'], small['h']))
L.append('static const uint16_t SMALL_IMG[%d] = {%s};' % (len(ids), ','.join(map(str, small_ix))))
L.append('// 図鑑のヒント（main.js HINTS）と、カードの「おしかた」（logic.js recipe）')
L.append('static const char* const CAUSE_HINT[%d] = {%s};' % (len(ids), ', '.join(cstr(d['hints'].get(i, '')) for i in ids)))
L.append('static const char* const CAUSE_RECIPE[%d][3] = {%s};' % (len(ids), ', '.join('{' + ', '.join([cstr(t) for t in d['recipe'][i][:3]] + ['nullptr'] * (3 - len(d['recipe'][i][:3]))) + '}' for i in ids)))
L.append('static const uint32_t BAKE_OFS[%d] = {%s};' % (len(ofs), ','.join(map(str, ofs))))
allb = b''.join(blobs)
L.append('static const uint8_t BAKE_RLE[%d] = {' % len(allb))
for i in range(0, len(allb), 40): L.append(','.join(str(v) for v in allb[i:i + 40]) + ',')
L.append('};')
L.append('}  // namespace kingyo')
open(sys.argv[2], 'w').write('\n'.join(L) + '\n')
print('images', len(blobs), 'bytes', len(allb))
