#!/usr/bin/env python3
# user_props2h.py — ユーザーの死に方の絵から、ゲームが自分で動かす小物（猫の手・UFO）を切り出して src/art_props_data.h にする
# ナマズのお客さん（art/incoming/user_visitors の絵）もここで cf0〜cf6 にする：0,1＝泳ぐ　2〜5＝口をあける　6＝おなかいっぱい
#   どのコマも「口（くちびるの色のまん中）」が中心から 前へ 32・上へ 2 になるようにそろえる（game_event.cpp の mx()/my() と同じ）
# 使い方（kingyo/firmware で）：python3 tools/user_props2h.py   （numpy・scipy・Pillow が要る）
# 小物：(名前, 絵, コマ, 切り方, 中心)
#   above_fish … 金魚より上だけ（猫の手が下りてきた所）　drop_water … 水しぶき・水面を消す　all … そのまま
#   中心 bottom＝下のまん中（肉球の先）　center＝まん中
import os, sys, glob
import numpy as np
from PIL import Image
from scipy import ndimage
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import die_sheet2px as D

ROOT = D.ROOT
OUT = os.path.join(ROOT, 'src', 'art_props_data.h')
PREV = os.path.join(ROOT, 'art', 'new', 'die', 'preview', '_props.png')
PROPS = [
    ('catpaw', 'cat', 12, 'above_fish', 'bottom'),     # ひらいた手（肉球が見える）
    ('catgrab', 'cat', 16, 'drop_water', 'center'),    # 金魚をつかんだ手（中の金魚は体色で塗りかえ）
    ('ufo', 'abducted', 19, 'ufo', 'center'),          # UFO
    ('ufofish', 'abducted', 20, 'ufo', 'center'),      # 金魚をのせた UFO
]

VSRC = os.path.join(ROOT, 'art', 'incoming', 'user_visitors', 'frames')
CATFISH = [('idle', 0), ('idle', 1), ('idle', 3), ('idle', 4), ('idle', 6), ('idle', 7), ('eat_fish', 10)]
CF_W = 68            # ナマズの横はば（ドット）
LIP = (247, 138, 111)
# 手描きのかげ（おなかの灰色・体のむら）を 1 色にまとめる
CF_MERGE = {(205, 213, 215): (255, 205, 160), (89, 98, 122): (77, 81, 108), (128, 138, 166): (115, 124, 154),
            (177, 161, 147): (255, 205, 160), (150, 30, 20): (60, 30, 20), (128, 100, 85): (60, 30, 20), (221, 116, 95): LIP}

def catfish_items():
    fr = [np.asarray(Image.open(os.path.join(VSRC, 'catfish_%s_%02d.png' % k)).convert('RGBA')) for k in CATFISH]
    xs = np.where((fr[0][..., 3] > 0).any(0))[0]
    # 色表は「げっぷ」のコマ（eat_fish 11）もまぜて作る（この組み合わせで CF_MERGE の色が出る）
    extra = np.asarray(Image.open(os.path.join(VSRC, 'catfish_eat_fish_11.png')).convert('RGBA'))
    sc = CF_W / (xs.max() - xs.min() + 1); pal = D.build_palette(fr[:6] + [fr[6], extra], k=10)
    items = []; ref = None
    for i, f in enumerate(fr):
        px = D.to_pixels(f, sc, pal)
        for a, b in CF_MERGE.items():
            m = (px[..., 3] > 0) & np.all(px[..., :3] == a, -1); px[m, :3] = b
        bb = Image.fromarray(px).getbbox(); px = px[bb[1]:bb[3], bb[0]:bb[2]]
        h, w = px.shape[:2]
        if ref is None:   # 1 コマめ：口のまん中から中心を決め、しっぽの先・下はしからの距離を覚える
            ly, lx = np.where(np.all(px[..., :3] == LIP, -1) & (px[..., 3] > 0))
            mx, my = int(lx.mean()), int(ly.mean())
            ox, oy = mx + 32, my + 2
            ref = (w - ox, h - oy)
        else:             # ほかのコマ：しっぽの先と下はしでそろえる
            ox, oy = w - ref[0], h - ref[1]
        items.append(('cf%d' % i, px, ox, oy))
    return items

def load(did):
    files = sorted(glob.glob(os.path.join(D.SRC, did + '_*.png')))
    return [np.asarray(Image.open(p).convert('RGBA')) for p in files]

def cyanish(a):
    c = a[..., :3].astype(int)
    return (a[..., 3] > 0) & (c[..., 2] > 150) & (c[..., 1] > 150) & (c[..., 2] - c[..., 0] > 60)

def main():
    cache = {}; items = []
    for name, did, fi, cut, anc in PROPS:
        if did not in cache:
            fr = load(did); sc = D.FISH_W / D.fish_width(fr[0]); pal = D.build_palette(fr, k=14)
            cache[did] = (fr, sc, pal)
        fr, sc, pal = cache[did]
        px = D.to_pixels(fr[fi], sc, pal, keep_dark=True)
        if cut == 'above_fish':
            ys = np.where(D.orange_mask(px))[0]
            px[ys.min() - 1:] = 0
        elif cut == 'drop_water':
            lab, n = ndimage.label(px[..., 3] > 0)
            if n:
                sizes = ndimage.sum(px[..., 3] > 0, lab, range(1, n + 1)); big = int(np.argmax(sizes)) + 1
                px[lab != big] = 0
            px[cyanish(px)] = 0
        elif cut == 'ufo':   # いちばん大きいかたまり（UFO）と、その下のライトだけ。上のはしに入った水面は消す
            lab, n = ndimage.label(px[..., 3] > 0, structure=np.ones((3, 3)))
            sizes = ndimage.sum(px[..., 3] > 0, lab, range(1, n + 1)); big = int(np.argmax(sizes)) + 1
            top = ndimage.find_objects(lab)[big - 1][0].start
            for i, sl in enumerate(ndimage.find_objects(lab)):
                if i + 1 != big and sl[0].stop <= top + 2: px[lab == i + 1] = 0
        bb = Image.fromarray(px).getbbox()
        px = px[bb[1]:bb[3], bb[0]:bb[2]]
        h, w = px.shape[:2]
        ox, oy = (w // 2, h - 1) if anc == 'bottom' else (w // 2, h // 2)
        items.append((name, px, ox, oy))
    items += catfish_items()
    pal = [None]
    def index(c):
        if c not in pal: pal.append(c)
        return pal.index(c)
    data = []; rows = []
    for name, px, ox, oy in items:
        idx = [0 if p[3] < 128 else index(tuple(int(v) for v in p[:3])) for p in px.reshape(-1, 4)]
        off = len(data); i = 0
        while i < len(idx):
            n = 1
            while i + n < len(idx) and n < 256 and idx[i + n] == idx[i]: n += 1
            data += [n - 1, idx[i]]; i += n
        rows.append((name, px.shape[1], px.shape[0], ox, oy, off))
    body = pal.index(tuple(D.FISH_PAL[1])) if tuple(D.FISH_PAL[1]) in pal else 0
    belly = pal.index(tuple(D.FISH_PAL[2])) if tuple(D.FISH_PAL[2]) in pal else 0
    L = ['// art_props_data.h — tools/user_props2h.py がユーザーの死に方の絵から切り出した小物（猫の手・UFO・ナマズ）（手で書きかえない）',
         '#pragma once', '#include <stdint.h>', 'namespace kingyo {',
         'static const uint32_t UPR_PAL[%d] = {%s};' % (len(pal), ', '.join('0' if c is None else '0x%02x%02x%02x' % c for c in pal)),
         'static const int UPR_NPAL = %d, UPR_BODY = %d, UPR_BELLY = %d;' % (len(pal), body, belly),
         'static const uint8_t UPR_RLE[%d] = {' % len(data)]
    for i in range(0, len(data), 48): L.append('  ' + ','.join(map(str, data[i:i + 48])) + ',')
    L += ['};', 'struct UprItem { const char* k; uint8_t w, h, ox, oy; uint32_t ofs; };',
          'static const int UPR_N = %d;' % len(rows), 'static const UprItem UPR[%d] = {' % len(rows)]
    for r in rows: L.append('  {"%s", %d, %d, %d, %d, %d},' % r)
    L += ['};', '}  // namespace kingyo']
    open(OUT, 'w', encoding='utf-8', newline='\n').write('\n'.join(L) + '\n')
    S = 4; W = sum(p.shape[1] * S + 8 for _, p, _, _ in items); H = max(p.shape[0] for _, p, _, _ in items) * S
    pv = Image.new('RGB', (W, H), (40, 110, 150)); x = 0
    for _, p, _, _ in items:
        im = Image.fromarray(p).resize((p.shape[1] * S, p.shape[0] * S), Image.NEAREST); pv.paste(im, (x, 0), im); x += p.shape[1] * S + 8
    pv.save(PREV)
    print(os.path.relpath(OUT, ROOT), [(r[0], r[1], r[2]) for r in rows], 'colors', len(pal))

if __name__ == '__main__':
    main()
