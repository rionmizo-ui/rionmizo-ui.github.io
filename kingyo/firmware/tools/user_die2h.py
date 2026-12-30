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
    # 2026-12-22 ユーザーの決定：毒・磨きすぎ・頭に開花は前の手続きの版にもどす（ここに入れない）
    # 餌を食べる所はゲームが本物の餌でやるので、絵の「食べる」コマは使わない（冷凍魚は 8、感電は 7 コマ目から）
    'frozen': (19, 17, 8), 'shock': (20, 20, 7),
    # 自分もこんがり：前の版の「赤くなって湯気」のあと（game_act.cpp）、絵の火をふく所 → 茶色のこげ → 黒い炭
    'burnt': {'frames': [11, 12, 13, 14, 15, 16, ('brown', 17, 1.0), ('brown', 18, 1.0), ('brown', 17, 0.55), 17, 18, 19, 20], 'after': 12},
    'boiled': {'frames': list(range(6, 20)) + [('shut', 20), 20], 'after': 15},   # のぼせた：× の目になる前に、ぐったり目をつむるコマを 1 つ（2026-12-22）
    'nowake': (17, 15), 'bubblegone': (20, 20),   # 泡：最後は目だけ。砂にうまる所はゲームが本物の砂で見せる
    'possessed': (23, 23, 6),   # おばけ：1〜6 コマ目のおばけが来る所はイベントが自分で出す
    'floataway': {'frames': list(range(0, 19)) + [23, 24, 25, 26], 'after': 22},   # 19〜22 コマ目は絵が欠けているので使わない
    # 回りすぎ・寿司・写真・吸い込まれたは tools/user_endings.py（画面に出る大きさのドット）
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

X_EYES = {'shock': range(16, 21), 'boiled': (20,)}   # このコマの目を、はっきりした ×× に描きなおす（細い × は小さく描くと消えるので）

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

def browner(fr, t):   # 黒こげ（灰色っぽい黒）を茶色のこげ色に t だけ近づける（目・口・線はそのまま）
    a = np.array(fr); c = a[..., :3].astype(float); op = a[..., 3] >= 128
    mx, mn = c.max(2), c.min(2); lum = c.mean(2)
    m = op & (mx - mn < 40) & (lum > 45) & (lum < 150)
    brown = np.array([150, 82, 38], float) * (lum[..., None] / 90.0)
    c[m] = c[m] * (1 - t) + np.clip(brown[m], 0, 255) * t
    a[..., :3] = c.round().astype(np.uint8); return Image.fromarray(a)

def feet(fr):   # のぼせた：最後の 3 コマは元絵で胸びれと下のふち線が欠けているので、ひれを描き足して、線を閉じる（ユーザー 2026-12-22）
    a = np.array(fr); a[45:, 60:] = 0   # となりのコマの切れはし
    ink = (60, 30, 20, 255)
    c = a[..., :3].astype(int); red = (a[..., 3] >= 128) & (c[..., 0] > 200) & (c[..., 1] < 150)
    u, k = np.unique(a[red], axis=0, return_counts=True); col = u[k.argmax()]   # いちばん多い赤
    lab, n = ndimage.label(red[48:]); big = np.zeros_like(red)
    for q in range(1, n + 1):
        if (lab == q).sum() >= 12: big[48:] |= lab == q
    for x0 in (17, 33):
        for y, l, r in ((54, 0, 4), (55, 0, 4), (56, 0, 4), (57, 0, 4), (58, 0, 4), (59, 1, 3)): a[y, x0 + l:x0 + r + 1] = col; big[y, x0 + l:x0 + r + 1] = True
    edge = ndimage.binary_dilation(big) & (a[..., 3] < 128); edge[:46] = False; a[edge] = ink
    return Image.fromarray(a)

BODY_ONLY = {'bubblegone': range(1, 24), 'possessed': range(9, 12), 'floataway': range(1, 27)}   # 金魚の体だけ残す（まわりの星・線は小さく描くと黒い点になるので。星はゲームが出す）

def body_only(fr):
    a = np.array(fr); lab, n = ndimage.label(a[..., 3] >= 128, structure=np.ones((3, 3)))
    if n > 1:
        sz = ndimage.sum(a[..., 3] >= 128, lab, range(1, n + 1)); a[lab != int(np.argmax(sz)) + 1] = 0
    return Image.fromarray(a)

def lids(a):   # 「起きなかった」の、もうとじている目（オレンジのまる）：(x, y, マスク)
    c = a[..., :3].astype(int); body = (a[..., 3] >= 128) & (c.sum(2) > 260); lab, n = ndimage.label(body); out = []
    for i in range(1, n + 1):
        k = lab == i; ys, xs = np.where(k)
        if 18 <= len(ys) <= 110 and max(np.ptp(xs), np.ptp(ys)) <= 1.8 * min(np.ptp(xs), np.ptp(ys)) and c[k].mean(0)[2] < 90 and c[k].mean(0)[1] > 90 and len(ys) > 0.68 * (np.ptp(xs) + 1) * (np.ptp(ys) + 1): out.append((xs.mean(), ys.mean(), k))
    m = max([e[2].sum() for e in out], default=0); out = [e for e in out if e[2].sum() > m * 0.5]
    return out[:2] if len(out) <= 2 else sorted(out, key=lambda e: e[0])[:2]

def closed(k, i, fr):   # 目をつむったコマにする（ユーザーの希望 2026-12-22：魂の目も）
    import user_endings as U
    a = np.array(fr)
    if k == 'nowake' and i >= 14:   # 下の段の絵がはみ出したちり（体とつながっていない、下はしのかたまり）を消す
        lab, n = ndimage.label(a[..., 3] > 0, structure=np.ones((3, 3)))
        for q in range(1, n + 1):
            if np.where(lab == q)[0].min() >= 50: a[lab == q] = 0
    if k == 'nowake' and i >= 5: return Image.fromarray(U.shut(a, up=i >= 11, fr=lids(a) if i <= 13 else None))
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
        if isinstance(v, dict): frames, after_i = v['frames'], v['after']
        else:
            last, after = v[0], v[1]; first = v[2] if len(v) > 2 else 0
            frames, after_i = list(range(first, last + 1)), after - first
        m = meta[k]; w, h = m['w'], m['h']; ox, oy = m['anchor']
        im = Image.open(os.path.join(SRC, k + '_seq.png')).convert('RGBA')
        offs = []; outs = []
        for f in frames:
            sh = isinstance(f, tuple) and f[0] == 'shut'; i, t = (f[1], 0) if sh else (f[1], f[2]) if isinstance(f, tuple) else (f, 0)
            fr = im.crop((i * w, 0, (i + 1) * w, h))
            if k == 'boiled' and i >= 18: fr = feet(fr)
            if sh: import user_endings as U; fr = Image.fromarray(U.shut(np.array(fr), flat=True))
            elif k == 'nowake' and i >= 5: fr = closed(k, i, fr)
            elif k == 'bubblegone' and i >= 16: import user_endings as U; fr = Image.fromarray(U.pupils(np.array(fr), 4, 30, mid=True))   # 目だけになったあと：黒目がまん中に見えるように
            else: fr = fat_pupils(fr)
            if i in X_EYES.get(k, ()): fr = x_eyes(fr)
            if t: fr = browner(fr, t)
            if i in BODY_ONLY.get(k, ()): fr = body_only(fr)
            outs.append(fr)
            px = list(fr.get_flattened_data()) if hasattr(fr, 'get_flattened_data') else list(fr.getdata())
            offs.append(len(data))
            data += rle([0 if a < 128 else index((r, g, b)) for r, g, b, a in px])
        bb = outs[after_i].getbbox()   # 死んだあとの姿の上と下（中心から）
        seqs.append((k, w, h, len(frames), ox, oy, after_i, bb[1] - oy, bb[3] - oy, 0, offs))
        if '--preview' in sys.argv:
            pv = Image.new('RGBA', (w * len(outs) * 2, h * 2), (90, 200, 180, 255))
            for j, fr in enumerate(outs): g = fr.resize((w * 2, h * 2), Image.NEAREST); pv.paste(g, (j * w * 2, 0), g)
            pv.save(os.path.join(sys.argv[sys.argv.index('--preview') + 1], k + '.png'))
    import user_endings   # 結末：画面に出る大きさのドット（native＝1。大人の金魚のとき縮めずに描く）
    for e in user_endings.build():
        w, h = e['frames'][0].size; offs = []
        for fr in e['frames']:
            offs.append(len(data)); a = np.asarray(fr).reshape(-1, 4)
            data += rle([0 if p[3] < 128 else index((int(p[0]), int(p[1]), int(p[2]))) for p in a])
        bb = e['frames'][e['after']].getbbox()
        seqs.append((e['key'], w, h, len(e['frames']), e['ox'], e['oy'], e['after'], bb[1] - e['oy'], bb[3] - e['oy'], 1, offs))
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
          'struct UdaSeq { const char* k; uint8_t w, h, n; int8_t ox, oy; uint8_t after; int8_t top, bot; uint8_t nat; uint32_t ofs[40]; };   // after＝死んだあとの姿のコマ。top・bot＝その姿の上と下（中心から）。nat＝大人の大きさそのままのドット',
          'static const int UDA_N = %d;' % len(seqs), 'static const UdaSeq UDA[%d] = {' % len(seqs)]
    for k, w, h, n, ox, oy, after, top, bot, nat, offs in seqs:
        L.append('  {"%s", %d, %d, %d, %d, %d, %d, %d, %d, %d, {%s}},' % (k, w, h, n, ox, oy, after, top, bot, nat, ','.join(map(str, offs))))
    L += ['};', '}  // namespace kingyo']
    open(OUT, 'w', encoding='utf-8', newline='\n').write('\n'.join(L) + '\n')
    print('%s：%d 種・色 %d・%d バイト' % (os.path.relpath(OUT, ROOT), len(seqs), len(pal), len(data)))

if __name__ == '__main__':
    main()
