#!/usr/bin/env python3
# user_die2h.py — ユーザーの絵から作った死に際のドット絵（art/new/die/<key>_seq.png、tools/die_sheet2px.py が作る）を
#   src/die_art_data.h にする（手で書きかえない）
# 使い方（kingyo/firmware で）：python3 tools/user_die2h.py
# - USE の死に方だけ入れる。(最後に流すコマ, 死んだあとの姿のコマ)
#   水面に半分しずんだコマ・砂にのったコマは流さない（ゲームが本物の水面・砂に動かす）
# - 中心（ox, oy）：die_meta.json の anchor（1 コマ目の金魚の体の中心）
# - 形：色の番号（0＝透明）の「同じ色の続き」（数-1, 色）の 2 バイトずつ
import json, os, sys
import numpy as np
from scipy import ndimage
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
SRC = os.path.join(ROOT, 'art', 'new', 'die')
OUT = os.path.join(ROOT, 'src', 'die_art_data.h')
# (最後に流すコマ, 死んだあとの姿のコマ[, 最初のコマ])。のぼせた：1〜6 コマ目の太陽はイベントが自分で出すので 7 コマ目から
USE = {
    'poison': (20, 20), 'frozen': (19, 17), 'flower': (23, 23), 'burnt': (20, 20), 'shock': (20, 20),
    'dizzy': (20, 20), 'boiled': (20, 20, 6), 'overpolished': (20, 20), 'nowake': (23, 15), 'bubblegone': (23, 23),
    'possessed': (23, 23, 6), 'sushi': (23, 23),   # おばけ：1〜6 コマ目のおばけが来る所はイベントが自分で出す
    'floataway': (26, 26), 'sucked': (23, 23), 'photo': (12, 12),   # 写真：tools/make_photo_seq.py が組み立てたコマ   # 浮いたまま：ひもが出るまで（そのあと上へ飛ぶのはゲームが動かす）。吸い込まれた：最後は空の管
}
BODY, BELLY = (245, 130, 30), (255, 205, 160)   # 体色に合わせて塗りかえる色（die_sheet2px.py の FISH_PAL）

def fat_pupils(fr):   # 白目の中の小さい黒目（4 ドット以下）を 3×3 にする。ゲームで小さく描くと間引かれて消えるので（2026-12-22）
    a = np.array(fr); c = a[..., :3].astype(int); op = a[..., 3] >= 128
    dark = op & ((c * [3, 6, 1]).sum(2) < 900); light = op & (c.min(2) > 215)
    lab, n = ndimage.label(dark)
    for i in range(1, n + 1):
        ys, xs = np.where(lab == i)
        if len(ys) > 4: continue
        ring = ndimage.binary_dilation(lab == i) & ~(lab == i)
        if ring.sum() == 0 or light[ring].mean() < 0.6: continue
        col = a[ys[0], xs[0]].copy(); cy, cx = int(round(ys.mean())), int(round(xs.mean()))
        for y in range(cy - 1, cy + 2):
            for x in range(cx - 1, cx + 2):
                if 0 <= y < a.shape[0] and 0 <= x < a.shape[1] and light[y, x]: a[y, x] = col
    return Image.fromarray(a)

X_EYES = {'sushi': range(16, 24)}   # このコマの目を、はっきりした ×× に描きなおす（細い × は小さく描くと消えるので）

def x_eyes(fr):
    a = np.array(fr); c = a[..., :3].astype(int); op = a[..., 3] >= 128
    white = op & (c.min(2) > 200); dk = (60, 30, 20, 255)
    fill = ndimage.binary_fill_holes(white)
    lab, n = ndimage.label(fill)
    for i in range(1, n + 1):
        ys, xs = np.where(lab == i)
        if len(ys) < 8: continue
        y0, y1, x0, x1 = ys.min(), ys.max(), xs.min(), xs.max()
        a[lab == i] = (255, 255, 255, 255)
        L = min(y1 - y0, x1 - x0)
        for t in range(L + 1):
            for (y, x) in ((y0 + t, x0 + t), (y0 + t, x0 + L - t), (y0 + t, x0 + t + 1), (y0 + t, x0 + L - t - 1)):
                if y0 <= y <= y1 and x0 <= x <= x1 and lab[y, x] == i: a[y, x] = dk
    return Image.fromarray(a)

def rle(idx):
    out = []; i = 0
    while i < len(idx):
        n = 1
        while i + n < len(idx) and n < 256 and idx[i + n] == idx[i]: n += 1
        out += [n - 1, idx[i]]; i += n
    return out

def main():
    meta = json.load(open(os.path.join(SRC, 'die_meta.json'), encoding='utf-8'))
    pal = [None]
    def index(c):
        if c not in pal: pal.append(c)
        return pal.index(c)
    data, seqs = [], []
    for k, v in USE.items():
        last, after = v[0], v[1]; first = v[2] if len(v) > 2 else 0
        m = meta[k]; w, h = m['w'], m['h']; ox, oy = m['anchor']
        im = Image.open(os.path.join(SRC, k + '_seq.png')).convert('RGBA')
        offs = []
        for i in range(first, last + 1):
            fr = fat_pupils(im.crop((i * w, 0, (i + 1) * w, h)))
            if i in X_EYES.get(k, ()): fr = x_eyes(fr)
            px = list(fr.get_flattened_data()) if hasattr(fr, 'get_flattened_data') else list(fr.getdata())
            offs.append(len(data))
            data += rle([0 if a < 128 else index((r, g, b)) for r, g, b, a in px])
        bb = im.crop((after * w, 0, (after + 1) * w, h)).getbbox()   # 死んだあとの姿の上と下（中心から）
        seqs.append((k, w, h, last + 1 - first, ox, oy, after - first, bb[1] - oy, bb[3] - oy, offs))
    if len(pal) > 256: sys.exit('色が 256 をこえた')
    L = ['// die_art_data.h — tools/user_die2h.py が art/new/die/<key>_seq.png から作る（手で書きかえない）',
         '// ユーザーの絵から作った死に際のドット絵（左向き）。UDA_RLE は（数-1, 色の番号）の 2 バイトずつ。色 0＝透明',
         '#pragma once', '#include <stdint.h>', 'namespace kingyo {',
         'static const uint32_t UDA_PAL[%d] = {%s};' % (len(pal), ', '.join('0' if c is None else '0x%02x%02x%02x' % c for c in pal)),
         'static const int UDA_NPAL = %d, UDA_BODY = %d, UDA_BELLY = %d;   // 体・お腹の色の番号（体色に合わせて塗りかえる）' % (
             len(pal), pal.index(BODY) if BODY in pal else 0, pal.index(BELLY) if BELLY in pal else 0),
         'static const uint8_t UDA_RLE[%d] = {' % len(data)]
    for i in range(0, len(data), 48): L.append('  ' + ','.join(map(str, data[i:i + 48])) + ',')
    L += ['};',
          'struct UdaSeq { const char* k; uint8_t w, h, n; int8_t ox, oy; uint8_t after; int8_t top, bot; uint32_t ofs[40]; };   // after＝死んだあとの姿のコマ。top・bot＝その姿の上と下（中心から）',
          'static const int UDA_N = %d;' % len(seqs), 'static const UdaSeq UDA[%d] = {' % len(seqs)]
    for k, w, h, n, ox, oy, after, top, bot, offs in seqs:
        L.append('  {"%s", %d, %d, %d, %d, %d, %d, %d, %d, {%s}},' % (k, w, h, n, ox, oy, after, top, bot, ','.join(map(str, offs))))
    L += ['};', '}  // namespace kingyo']
    open(OUT, 'w', encoding='utf-8', newline='\n').write('\n'.join(L) + '\n')
    print('%s：%d 種・色 %d・%d バイト' % (os.path.relpath(OUT, ROOT), len(seqs), len(pal), len(data)))

if __name__ == '__main__':
    main()
