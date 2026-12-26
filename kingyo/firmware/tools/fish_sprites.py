#!/usr/bin/env python3
# fish_sprites.py — art/fish_sheet12.png・fish_sheet64.png から金魚のドット絵を切り出し、
# 段階ごとの大きさに縮めて src/fish_sprite_data.h に書き出す（本体の「新しい金魚」用）
#   python3 tools/fish_sprites.py   （kingyo/firmware で実行。numpy・scipy・Pillow が要る）
import os, sys
import numpy as np
from PIL import Image
from scipy import ndimage

HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
# 色番号：0 透明、1 縁、2 体、3 体の濃い所、4 体の明るい所、5 おなか、6 白目、7 くちびる、8 口の中、9 黒目、10 涙、11 ほっぺ
PAL = [None, (60, 30, 20), (245, 130, 30), (220, 100, 25), (255, 175, 90), (255, 205, 160), (255, 255, 255),
       (230, 60, 40), (150, 30, 20), (20, 15, 15), (138, 216, 255), (255, 122, 138)]
MATCH = [1, 2, 3, 4, 5, 6, 7, 8, 9]   # 元の絵から色を拾うときに使う番号
P = np.array([PAL[i] for i in MATCH], float)

def fishmask(a):
    nonw = a.min(axis=-1) < 225
    cyan = (a[..., 2] > 150) & (a[..., 1] > 150) & (a[..., 0] < 150)
    return nonw & ~cyan

def pieces(path, minsize=3000):
    a = np.asarray(Image.open(os.path.join(ROOT, path)).convert('RGB')).astype(float)
    m = fishmask(a)
    lab, n = ndimage.label(m)
    sizes = ndimage.sum(m, lab, range(1, n + 1))
    objs = ndimage.find_objects(lab)
    big = [(objs[i], i + 1) for i, s in enumerate(sizes) if s > minsize]
    rowh = a.shape[0] / (8 if '64' in path else 3)
    big.sort(key=lambda t: (int(t[0][0].start // rowh), t[0][1].start))
    return a, lab, big

def shrink(a, lab, piece, sc):
    (ys, xs), idx = piece
    sub = a[ys, xs].copy(); sil = ndimage.binary_fill_holes(lab[ys, xs] == idx)
    sub[~sil] = 255
    h, w = sil.shape; tw = max(4, round(w * sc)); th = max(4, round(h * sc))
    px = np.asarray(Image.fromarray(sub.astype(np.uint8)).resize((tw, th), Image.LANCZOS)).astype(float)
    ms = np.asarray(Image.fromarray((sil * 255).astype(np.uint8)).resize((tw, th), Image.BOX)) > 110
    k = ((px[:, :, None, :] - P[None, None]) ** 2).sum(3).argmin(2)
    out = np.array(MATCH)[k]
    out[~ms] = 0
    out[ms & ~ndimage.binary_erosion(ms)] = 1   # いちばん外は縁の色
    return out

def eyes(g):
    lab, n = ndimage.label(g == 6, np.ones((3, 3)))   # ななめのつながりも 1 つの白目
    if n == 0: return []
    sizes = ndimage.sum(g == 6, lab, range(1, n + 1))
    order = np.argsort(-sizes)[:2]
    res = []
    for i in order:
        if sizes[i] < 4: continue
        sl = ndimage.find_objects(lab)[i]
        res.append((sl[0].start, sl[1].start, sl[0].stop, sl[1].stop))   # y0 x0 y1 x1
    return sorted(res, key=lambda e: e[1])

def rnd(v):
    return int(np.floor(v + 0.5))   # round() は .5 を偶数へ寄せるので、2×2 の黒目がつぶれることがある

def solid(m):
    # 横にも縦にも白目にはさまれた所は、目の中とみなす（黒目がふちにくっついて穴にならない時も埋まる）
    def between(a): return np.logical_or.accumulate(a, 1) & np.logical_or.accumulate(a[:, ::-1], 1)[:, ::-1]
    return ndimage.binary_fill_holes(m | (between(m) & between(m.T).T))

def eyeAreas(g):
    # 白目とその中（黒目・縮めた時にまざった色）をぜんぶ含む形。[(範囲, 形)]
    res = []
    for (y0, x0, y1, x1) in eyes(g):
        lab, _ = ndimage.label(g[y0:y1, x0:x1] == 6, np.ones((3, 3)))
        big = np.argmax(ndimage.sum(lab > 0, lab, range(1, lab.max() + 1))) + 1
        m = np.zeros(g.shape, bool); m[y0:y1, x0:x1] = solid(lab == big)
        res.append(((y0, x0, y1, x1), m))
    return res

def pupil(g, m, cy, cx):
    # 黒目：小さい目は 2×2、大きい目は 3×3
    n = 3 if m.sum() >= 60 else 2
    y, x = rnd(cy - (n - 1) / 2), rnd(cx - (n - 1) / 2)
    for yy in range(max(0, y), min(g.shape[0], y + n)):
        for xx in range(max(0, x), min(g.shape[1], x + n)):
            if m[yy, xx]: g[yy, xx] = 9

def cleanPupils(g, redraw):
    # 元の絵を縮めた時に、黒目へ体や口の色がまざる。まん中へんの黒目は形ごと描き直し、ふちの黒目は色だけそろえる
    g = g.copy(); src = g.copy()
    for _, m in eyeAreas(src):
        ys, xs = np.where(m & (src != 6))
        if redraw and len(ys):
            g[m] = 6; pupil(g, m, ys.mean(), xs.mean()); continue
        g[m & (src != 6)] = 9
        if redraw: continue
        # ふちの黒目：白目と黒目の両方にふれている、まざった色の点
        for y in range(1, g.shape[0] - 1):
            for x in range(1, g.shape[1] - 1):
                if src[y, x] in (2, 3, 4, 5, 8) and m[y - 1:y + 2, x - 1:x + 2].any():
                    near = [src[y - 1, x], src[y + 1, x], src[y, x - 1], src[y, x + 1]]
                    if 9 in near and 6 in near: g[y, x] = 9
    return g

def eyeVariant(base, kind):
    g = base.copy()
    for (y0, x0, y1, x1), m in eyeAreas(base):
        h, w = y1 - y0, x1 - x0; cy, cx = (y0 + y1 - 1) / 2, (x0 + x1 - 1) / 2
        g[m] = 6
        def put(y, x, c):
            y, x = rnd(y), rnd(x)
            if 0 <= y < g.shape[0] and 0 <= x < g.shape[1] and m[y, x]: g[y, x] = c
        def dot(y, x): pupil(g, m, y, x)
        half = 1 if m.sum() >= 60 else 0.5   # 黒目の半分の大きさ
        if kind == 'closed':   # にっこり閉じた目（∩）
            g[m] = 2
            for x in range(x0, x1):
                t = abs(x - cx) / (w / 2); put(cy + (t * t - 0.4) * h * 0.3, x, 1)
        elif kind in ('half', 'annoyed'):   # 半分閉じ：下半分だけ白目と黒目
            yy = rnd(cy) if kind == 'half' else rnd(cy - h * 0.1)
            for y in range(y0, yy):
                for x in range(x0, x1): put(y, x, 2)
            for x in range(x0, x1): put(yy, x, 1)
            dot(yy + 1 + half, cx)
        elif kind == 'x':
            r = 4 if m.sum() >= 40 else 3; c0, c1 = rnd(cy - r / 2), rnd(cx - r / 2)
            for k in range(r + 1): put(c0 + k, c1 + k, 9); put(c0 + k, c1 + r - k, 9)
        elif kind == 'dizzy':   # うずまき（小さい目は、輪と点）
            SP = ['.KKKK.', 'K....K', 'K.KK.K', 'K..K.K', 'K.KK.K', '.K....'] if min(h, w) >= 8 else ['.KKK.', 'K...K', 'K.K.K', 'K.KK.', '.....']
            q = (len(SP) - 1) / 2
            for j, row in enumerate(SP):
                for i, ch in enumerate(row):
                    if ch == 'K': put(rnd(cy - q) + j, rnd(cx - q) + i, 9)
        elif kind == 'wide':
            dot(cy, cx)
        elif kind == 'side':   # 前（左）を見る
            dot(cy, x0 + 1 + half)
        elif kind == 'up':
            dot(y0 + 1 + half, cx)
        elif kind == 'teary':
            dot(cy, cx)
            for k in range(3):
                yy = y1 + k; xx = rnd(cx)
                if yy < g.shape[0] and g[yy, xx] not in (0,): g[yy, xx] = 10
        elif kind == 'sparkle':
            for dy, dx in ((0, 0), (-1, 0), (1, 0), (0, -1), (0, 1)): put(cy + dy, cx + dx, 9)
    return g

def mirrorBlush(g):
    # ほっぺ（くちびるの後ろ下）にピンク 2 ドット
    ys, xs = np.where(g == 7)
    if len(ys) == 0: return g
    y = int(ys.mean()) + 1; x = int(xs.max()) + 3
    for dx in (0, 1):
        if 0 <= x + dx < g.shape[1] and g[y, x + dx] in (2, 3, 4, 5): g[y, x + dx] = 11
    return g

# 大きさごとの Codex の絵の名前と、尾びれが始まる列（これより右だけ差しかえる）
NEW_SWIM = {1: ('child32', 25), 2: ('young38', 30), 3: ('adult44', 35)}
def loadIdx(path):
    # パレットの色だけで描いた PNG を色番号の配列にする（透明は 0）
    im = np.array(Image.open(os.path.join(ROOT, path)).convert('RGBA'))
    g = np.zeros(im.shape[:2], np.uint8)
    for y in range(im.shape[0]):
        for x in range(im.shape[1]):
            r, gg, b, a = im[y, x]
            if a: g[y, x] = PAL.index((int(r), int(gg), int(b)))
    return g
def main():
    a12, l12, p12 = pieces('art/fish_sheet12.png')
    a64, l64, p64 = pieces('art/fish_sheet64.png')
    assert len(p12) == 12 and len(p64) == 64, (len(p12), len(p64))
    idleW = p12[0][0][1].stop - p12[0][0][1].start
    idleH12 = p12[0][0][0].stop - p12[0][0][0].start
    idleH64 = p64[0][0][0].stop - p64[0][0][0].start
    S12 = {'idle': 0, 'notice': 1, 'up': 2, 'wag': 3, 'open': 4, 'gulp': 5, 'chew': 7, 'o': 8, 'puff': 9, 'happy': 10}
    S64 = {'front': (1, 3), 'back': (1, 6), 'spin1': (6, 2), 'spin2': (6, 3), 'spin3': (6, 4), 'dash': (7, 4)}
    names = list(S12) + list(S64) + ['closed', 'half', 'annoyed', 'x', 'dizzy', 'wide', 'side', 'lookup', 'teary', 'sparkle', 'blush', 'swim', 'tail0', 'tail1', 'tail2', 'tail3', 'turnq']
    widths = {1: 32, 2: 38, 3: 44}
    frames = {}
    hasNew = {1: False, 2: False, 3: False}
    for st, tw in widths.items():
        sc12 = tw / idleW; sc64 = sc12 * idleH12 / idleH64
        f = {}
        for n, i in S12.items(): f[n] = shrink(a12, l12, p12[i], sc12)
        for n, (r, c) in S64.items(): f[n] = shrink(a64, l64, p64[r * 8 + c], sc64)
        for n in f:
            if n not in ('happy', 'back'): f[n] = cleanPupils(f[n], n in ('idle', 'notice', 'front', 'spin1', 'spin2', 'spin3', 'dash'))
        base = f['idle']
        for k in ('closed', 'half', 'annoyed', 'x', 'dizzy', 'wide', 'side', 'teary', 'sparkle'): f[k] = eyeVariant(base, k)
        f['lookup'] = eyeVariant(base, 'up')
        # しっぽだけ動かしたコマ：体は idle、右 3 割（しっぽ）を wag から持ってくる（下・右でそろえる）
        wg = f['wag']; H, W = base.shape; h2, w2 = wg.shape
        cut = int(W * 0.72); sw = f['swim'] = base.copy()
        sw[:, cut:] = 0
        for y in range(H):
            for x in range(cut, W):
                yy, xx = y - H + h2, x - W + w2
                if 0 <= yy < h2 and 0 <= xx < w2 and wg[yy, xx]: sw[y, x] = wg[yy, xx]
        # 継ぎ目：体側の縁を残す
        for y in range(H):
            if base[y, cut - 1] and not sw[y, cut]: sw[y, cut - 1] = 1
        f['blush'] = mirrorBlush(eyeVariant(base, 'closed'))
        # 泳ぐ尾びれ 4 段階（tail0〜3）と斜めのターン（turnq）。Codex の絵（art/new/swim・turn）があればそれ、なければ今のコマで代用
        nm, cut = NEW_SWIM[st]
        if os.path.exists(os.path.join(ROOT, 'art/new/swim/%s_swim0.png' % nm)):
            for i in range(4):
                g = loadIdx('art/new/swim/%s_swim%d.png' % (nm, i))
                assert g.shape == base.shape, g.shape
                t = base.copy(); t[:, cut:] = g[:, cut:]   # 体は今の絵のまま、尾びれ（x cut〜）だけ差しかえる
                f['tail%d' % i] = t
            f['turnq'] = cleanPupils(loadIdx('art/new/turn/%s_turn1.png' % nm), True)
            hasNew[st] = True
        else:
            f['tail0'] = f['tail1'] = base; f['tail2'] = f['tail3'] = f['swim']
            f['turnq'] = base
        frames[st] = f
    idleH = {st: frames[st]['idle'].shape[0] for st in widths}
    out = ['// fish_sprite_data.h — tools/fish_sprites.py で作ったもの（手で直さない）', '#pragma once', '#include <stdint.h>', 'namespace kingyo {',
           'static const uint32_t FSP_PAL[%d] = {0, %s};' % (len(PAL), ', '.join('0x%02x%02x%02x' % c for c in PAL[1:])),
           'enum FspId { ' + ', '.join('FSP_' + n for n in names) + ', FSP_COUNT };',
           'struct FishSpr { uint8_t w, h; int8_t ox, oy; const uint8_t* px; };',
           '// 大きさごと：尾びれ 4 段階とターンの斜めの絵があるか（ないときは今までの動かし方）',
           'static const bool FSP_HAS_NEW_SWIM[4] = {false, %s};' % ', '.join('true' if hasNew[st] else 'false' for st in (1, 2, 3))]
    for st in widths:
        for n in names:
            g = frames[st][n]
            data = ','.join(str(int(v)) for v in g.flatten())
            out.append('static const uint8_t fsp_%d_%s[] = {%s};' % (st, n, data))
    out.append('static const FishSpr FSP[4][FSP_COUNT] = {')
    for st in (1, 1, 2, 3):
        items = []
        for n in names:
            g = frames[st][n]; h, w = g.shape
            items.append('{%d, %d, %d, %d, fsp_%d_%s}' % (w, h, w // 2, h - idleH[st] // 2, st, n))
        out.append('  {' + ', '.join(items) + '},')
    out.append('};')
    out.append('}  // namespace kingyo')
    open(os.path.join(ROOT, 'src/fish_sprite_data.h'), 'w').write('\n'.join(out) + '\n')
    # 確認用の一覧
    if len(sys.argv) > 1:
        S = 4; cols = len(names)
        sheet = Image.new('RGB', (cols * 50 * S, 3 * 46 * S), (90, 170, 210))
        for j, st in enumerate(widths):
            for i, n in enumerate(names):
                g = frames[st][n]
                for y in range(g.shape[0]):
                    for x in range(g.shape[1]):
                        if g[y, x]: sheet.paste(PAL[g[y, x]], ((i * 50 + x) * S, (j * 46 + y) * S, (i * 50 + x + 1) * S, (j * 46 + y + 1) * S))
        sheet.save(sys.argv[1])
        print(' '.join(names))

if __name__ == '__main__':
    main()
