#!/usr/bin/env python3
# user_endings.py — 結末 13 種とおばけの、ゲームで流すコマを作る（tools/user_die2h.py が呼ぶ）
#   ユーザーの絵（art/incoming/user_deaths/frames/<id>_NN.png）と、前の版の大きい元絵（../ref_target/final/*.png）から
#   「画面に出る大きさ」そのままのドットを作る（ゲームで縮めないので、線が欠けない・粗くならない）
# - 絵の中のマーク・泡・砂・水槽は消す。ゲームが自分で出す（ユーザーの決定：絵を貼るだけにしない）
# - 絵のシートは段ごとに高さが少しずれているので、段の境目で前のコマに重なるようにそろえる
import os, sys, glob
import numpy as np
from PIL import Image, ImageDraw
from scipy import ndimage
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import die_sheet2px as D
BIG = os.path.join(os.path.dirname(D.ROOT), 'ref_target', 'final')
W0 = 42          # 金魚の体（縁をのぞく）の横はば。大人の金魚の、画面での大きさに合わせた
INK, BODY, BELLY = (60, 30, 20), (245, 130, 30), (255, 205, 160)

def body_only(a, keep=0):   # いちばん大きいかたまり（と、keep より大きい明るい色のかたまり）だけ残す
    op = a[..., 3] > 0; lab, n = ndimage.label(op, structure=np.ones((3, 3)))
    if n > 1:
        sz = ndimage.sum(op, lab, range(1, n + 1)); big = int(np.argmax(sz)) + 1; c = a[..., :3].astype(int)
        for i in range(1, n + 1):
            if i == big: continue
            m = lab == i
            if keep and (c[m].max(1) - c[m].min(1)).mean() > 90 and sz[i - 1] >= keep: continue   # 色のついたノイズは残す（バグった）
            a[m] = 0
    return a

def desand(a, rows=9):   # 体の下の砂（はだ色の横長の帯）を消す
    op = a[..., 3] > 0; ys = np.where(op.any(1))[0]; y1 = ys.max(); c = a[..., :3]
    sand = op & (np.abs(c.astype(int) - BELLY).sum(-1) < 60); w = op.any(0).sum()
    for y in range(y1, y1 - rows, -1): a[y][sand[y]] = 0
    return body_only(a)

def unmark(a):   # 体にくっついた小さいマーク（黄色い線など）を離して消す：つながりを上下左右だけで見る
    op = a[..., 3] > 0; lab, n = ndimage.label(op); c = a[..., :3].astype(int)
    for i in range(1, n + 1):
        m = lab == i; y = m & (c[..., 0] > 220) & (c[..., 1] > 190) & (c[..., 2] < 130)
        if m.sum() < 40 and y.any(): a[m] = 0
    return a

def unglow(a, n=5):   # 縁の外の黄色い光を外側からはがす（光はゲームが出す）
    c = a[..., :3].astype(int); lt = (c[..., 0] > 200) & (c[..., 1] > 170)
    for _ in range(n):
        op = a[..., 3] > 0; edge = op & ndimage.binary_dilation(~op); a[edge & lt] = 0
    return body_only(a)

def frames_of(did, keep=0, pre=None, w0=W0, ref=0):
    fr = [np.asarray(Image.open(p).convert('RGBA')).copy() for p in (sorted(glob.glob(os.path.join(D.SRC, did + '_*.png'))) if did != 'giant0' else [os.path.join(D.SRC, 'overeat_01.png')])]
    if pre: fr = pre(fr)
    sc = w0 / D.fish_width(fr[ref]); pal = D.build_palette(fr, k=9)
    px = [body_only(unmark(D.to_pixels(f, sc, pal)), keep) for f in fr]
    m0 = D.orange_mask(px[0]); ys, xs = np.where(m0); ax, ay = (xs.min() + xs.max()) / 2, (ys.min() + ys.max()) / 2
    off = []; dx = dy = 0
    for i, p in enumerate(px):
        if i and i % 6 == 0:      # 段の境目：前のコマといちばん重なるずれを探す
            A = px[i - 1][..., 3] > 0; B = p[..., 3] > 0; best = None
            for sy in range(-9, 10):
                for sx in range(-7, 8):
                    v = (A & np.roll(np.roll(B, sy, 0), sx, 1)).sum() - 0.2 * (abs(sx) + abs(sy))
                    if best is None or v > best[0]: best = (v, sx, sy)
            dx += best[1]; dy += best[2]
        off.append((ax - dx, ay - dy))
    return px, off

def big(name, size, by='w', flip=False, k=8):   # 前の版の大きい元絵を、はば（高さ）size ドットに
    im = Image.open(os.path.join(BIG, name + '.png')).convert('RGBA'); im = im.crop(im.getchannel('A').point(lambda v: 255 if v > 128 else 0).getbbox())
    f = np.asarray(im).copy(); f[f[..., 3] < 128] = 0; f[f[..., 3] > 0, 3] = 255
    if flip: f = f[:, ::-1].copy()
    n = f.shape[1] if by == 'w' else f.shape[0]; z = max(1, int(n / size / 7))
    if z > 1: f = f[::z, ::z]; n = f.shape[1] if by == 'w' else f.shape[0]
    pal = D.build_palette([f], k=k); p = D.to_pixels(f, size / n, pal)
    return p

def center(p, fx=0.5, fy=0.5):
    ys, xs = np.where(p[..., 3] > 0); return xs.min() + (xs.max() - xs.min()) * fx, ys.min() + (ys.max() - ys.min()) * fy

def put(a, x, y, c):
    x, y = int(round(x)), int(round(y))
    if 0 <= y < a.shape[0] and 0 <= x < a.shape[1]: a[y, x] = (*c, 255)

def whites(a, lo=9, hi=400):   # 白目（黒目の穴もうめる）：(まん中x, まん中y, マスク) を左から
    c = a[..., :3].astype(int); m = ndimage.binary_fill_holes((a[..., 3] > 0) & (c.min(-1) > 215)); lab, n = ndimage.label(m); out = []
    for i in range(1, n + 1):
        k = lab == i
        if lo <= k.sum() <= hi: ys, xs = np.where(k); out.append((xs.mean(), ys.mean(), k))
    return sorted(out, key=lambda e: e[0])

def shut(a, up=False, body=None, flat=False, lo=9, fr=None):   # 目をつむらせる：目のまるを体の色でうめて、まぶたの線を 1 本
    for x, y, k in (whites(a, lo) if fr is None else fr):
        ys, xs = np.where(k); big_ = ndimage.binary_dilation(k, iterations=3) & (a[..., 3] > 0) & (a[..., :3].astype(int).sum(-1) < 260)
        ring = ndimage.binary_dilation(k, iterations=4) & ~k & ~big_ & (a[..., 3] > 0); c = body
        if c is None:
            v, n = np.unique(a[ring][:, :3], axis=0, return_counts=True); v = [(m, tuple(int(q) for q in t)) for t, m in zip(v, n) if 260 < sum(int(q) for q in t) < 700]; c = max(v)[1] if v else BODY
        edge = ndimage.binary_erosion(np.pad(a[..., 3] > 0, 1))[1:-1, 1:-1]; a[k | (big_ & edge)] = (*c, 255)   # 体の外の縁は残す
        r = max(2, (xs.max() - xs.min()) / 2)
        for t in np.linspace(-1, 1, int(r * 4) + 1):
            d = 0 if flat else (1 - t * t) * r * 0.55 * (-1 if up else 1)
            put(a, x + t * r, y + d, INK); put(a, x + t * r, y + d + 1, INK)
    return a

def pupils(a, n=3, lo=9, mid=False):   # 黒目を n×n にそろえる（向きは今の黒目の側のまま）
    for x, y, k in whites(a, lo):
        dk = k & (a[..., :3].astype(int).sum(-1) < 300); ys, xs = np.where(dk if dk.any() else k); px, py = xs.mean(), ys.mean()
        if mid: px, py = x, y
        a[k] = (255, 255, 255, 255); kx, ky = np.where(k)[1], np.where(k)[0]
        x0 = int(np.clip(round(px - (n - 1) / 2), kx.min(), max(kx.min(), kx.max() - n + 1))); y0 = int(np.clip(round(py - (n - 1) / 2), ky.min(), max(ky.min(), ky.max() - n + 1)))
        for yy in range(y0, y0 + n):
            for xx in range(x0, x0 + n):
                if 0 <= yy < k.shape[0] and 0 <= xx < k.shape[1] and k[yy, xx]: a[yy, xx] = (*INK, 255)
    return a

def raw(did): return [np.asarray(Image.open(p).convert('RGBA')).copy() for p in sorted(glob.glob(os.path.join(D.SRC, did + '_*.png')))]

def specks(a, lo=14):   # 小さいちり（線の切れはし）を消す
    lab, n = ndimage.label(a[..., 3] > 0, structure=np.ones((3, 3)))
    if n:
        sz = ndimage.sum(a[..., 3] > 0, lab, range(1, n + 1))
        for i in range(n):
            if sz[i] < lo: a[lab == i + 1] = 0
    return a

def pack(key, items, after):   # コマを同じ大きさの箱にそろえる。items=[(絵, 中心x, 中心y)]
    L = T = R = B = 0; it = []
    for p, cx, cy in items:
        cx, cy = int(round(cx)), int(round(cy)); ys, xs = np.where(p[..., 3] > 0)
        L = max(L, cx - xs.min()); T = max(T, cy - ys.min()); R = max(R, xs.max() + 1 - cx); B = max(B, ys.max() + 1 - cy); it.append((p, cx, cy, xs.min(), ys.min(), xs.max() + 1, ys.max() + 1))
    out = []
    for p, cx, cy, x0, y0, x1, y1 in it:
        q = np.zeros((T + B, L + R, 4), np.uint8); q[T - cy + y0:T - cy + y1, L - cx + x0:L - cx + x1] = p[y0:y1, x0:x1]; out.append(Image.fromarray(q))
    return dict(key=key, frames=out, ox=int(L), oy=int(T), after=after)

def pick(did, idx, **kw):
    px, off = frames_of(did, **kw); return [(px[i], *off[i]) for i in idx]

def drown_pre(fr):   # 魚人：水槽の背景ごと描いたコマから、金魚だけを切り出す
    out = fr[:12]
    for f in fr[12:]:
        a = f.copy(); c = a[..., :3].astype(int); r, g, b = c[..., 0], c[..., 1], c[..., 2]
        cy = (b > r + 25) & (g > r + 10); green = (g > r + 25) & (g > b + 15); gray = (c.max(-1) - c.min(-1) < 26) & (c.max(-1) < 205) & (c.max(-1) > 90)
        cream = (r > 225) & (g > 165) & (b > 110) & (c.min(-1) < 215); h, w = r.shape
        solid = (a[..., 3] > 0) & ~cy & ~green & ~gray
        for y in range(h):
            if y > h * 0.55 and solid[y].sum() > w * 0.8: solid[y] = False    # 砂の帯
        ink = c.sum(-1) < 200; core = solid & ~ink; o = D.orange_mask(a)
        lab, n = ndimage.label(ndimage.binary_opening(solid, iterations=2)); keep = np.zeros_like(solid)
        if n: keep = lab == int(np.argmax(ndimage.sum(o, lab, range(1, n + 1)))) + 1
        keep = ndimage.binary_dilation(keep, iterations=3) & solid
        a[~keep] = 0; out.append(a)
    return out

def _bug():
    return (pack('bug', pick('bug', [5, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23], keep=2), 13))

def _moss():
    px, off = frames_of('moss'); M = [(px[i], *off[i]) for i in range(2, 21)] + [(desand(px[i]), *off[i]) for i in (21, 22, 23)]
    for i in (16, 17, 18): M[i] = (desand(M[i][0]), M[i][1], M[i][2])
    p0, cx, cy = M[-1]; h, w = p0.shape[:2]; ys, xs = np.where(p0[..., 3] > 0); L = xs.min()   # 最後に、小さいキノコが 3 本ぽこぽこ生える（ユーザー 2026-12-22）
    def top(x): return int(np.where(p0[:, x, 3] > 0)[0].min())   # その列の、コケのいちばん上
    def shroom(a, x, k, red):   # k=0 芽 / 1 生えたて / 2 育った。x はコケの左はしから
        G = (['.KKK.', 'KccdK', 'KKKKK', '.KsK.'], ['..KKK..', '.KcwcK.', 'KcccwdK', 'KKKKKKK', '..KsK..', '..KsK..'],
             ['..KKKKK..', '.KcwccdK.', 'KccccwcdK', 'KwcccccdK', 'KKKKKKKKK', '..KsstK..', '..KsstK..'])[k]
        C = {'K': (60, 30, 20), 'w': (255, 255, 255), 's': (255, 240, 210), 't': (230, 200, 160), 'c': (232, 60, 45) if red else (240, 170, 80), 'd': (180, 35, 35) if red else (200, 120, 50)}
        X = L + x; y0 = top(X) + 2 - len(G)
        for j, r in enumerate(G):
            for i, q in enumerate(r):
                if q != '.': a[y0 + j, X - len(r) // 2 + i] = (*C[q], 255)
    pad = 6; p0 = np.pad(p0, ((pad, 0), (0, 0), (0, 0))); cy += pad
    for st in ((0,), (2,), (2, 0), (2, 1), (2, 1, 0), (2, 1, 1)):
        a = p0.copy()
        for q, k in enumerate(st): shroom(a, (44, 10, 18)[q], k, q != 1)
        M.append((a, cx, cy))
    return (pack('moss', M, len(M) - 1))

def _stonefear():
    return (pack('stonefear', pick('stone', [0, 1, 2, 3, 4, 5]), 5))

def _split():
    p = big('split', 58); return (pack('split', pick('split', list(range(2, 21))) + [(p, *center(p, 0.5, 0.5))], 19))

def _skeleton():
    return (pack('skeleton', pick('skeleton', list(range(1, 20))), 18))

def _overeat():
    O = [(p, *center(p, 0.46, 0.56)) for p in (big('overeat', s) for s in (54, 59, 64, 69, 75, 81, 88))]
    return (pack('overeat', pick('overeat', [0, 5, 11]) + O, len(O) + 2))

def bent_legs(p, bl, br):   # 立っている姿 p の足だけを、ひざでまげて描き直す（体の大きさは変えない）。bl・br＝左右のまがり具合 0〜1
    H = p.shape[0]; q = np.zeros((H, p.shape[1] + 24, 4), np.uint8); q[:, 12:-12] = p; hip = 43
    leg = np.zeros(q.shape[:2], bool); leg[hip:, :12 + 40] = True; q[leg] = 0
    m = np.zeros(q.shape[:2], bool); yy, xx = np.mgrid[:H, :q.shape[1]]; low = 0
    def seg(x0, y0, x1, y1, r):
        dx, dy = x1 - x0, y1 - y0; t = np.clip(((xx - x0) * dx + (yy - y0) * dy) / (dx * dx + dy * dy + 1e-6), 0, 1); m[(xx - x0 - t * dx) ** 2 + (yy - y0 - t * dy) ** 2 <= r * r] = True
    ends = []
    for x0, b, d in ((33, bl, -1), (45, br, 1)):   # 太もも 19・すね 19
        a = b * 1.25; kx, ky = x0 + d * np.sin(a) * 19, hip - 2 + np.cos(a) * 19; ends.append((x0, kx, ky, a, d))
    foot = max(ky + np.cos(a) * 19 for _, _, ky, a, _ in ends)
    for x0, kx, ky, a, d in ends:
        fx, fy = kx - d * np.sin(a) * 15, ky + np.cos(a) * 19; seg(x0, hip - 2, kx, ky, 1.15); seg(kx, ky, fx, fy, 1.15); seg(fx - 4, fy + 1, fx + 1, fy + 1, 1.3)
    ink = ndimage.binary_dilation(m, structure=np.ones((3, 3))) & ~m; o = q[..., 3] > 0
    q[ink & ~o] = (*INK, 255); q[m & ~(o & (yy < hip - 1))] = (*BELLY, 255); return specks(q)

def gasp(q, k):   # 魚人：苦しい顔。k=0 上を向いて大口をあける 1 目をぎゅっとつむって歯をくいしばる 2 × の目で大口
    E = whites(q, 40)[:2]; h, w = q.shape[:2]; yy, xx = np.mgrid[:h, :w]; c = q[..., :3].astype(int)
    ex = [(x, y) for x, y, _ in E]; mx, my = sum(e[0] for e in ex) / 2 + 1, max(e[1] for e in ex) + 11
    red = (q[..., 3] > 0) & (c[..., 0] > 150) & (c[..., 1] < 90) & (c[..., 2] < 80); lab, n = ndimage.label(red); m = lab == int(np.argmax(ndimage.sum(red, lab, range(1, n + 1)))) + 1
    ys, xs = np.where(m); mx, my = (xs.min() + xs.max()) / 2, (ys.min() + ys.max()) / 2 + 1
    old = (xx >= xs.min() - 3) & (xx <= xs.max() + 3) & (yy >= ys.min() - 3) & (yy <= ys.max() + 3) & (q[..., 3] > 0) & ~np.all(q[..., :3] > 215, -1); near = np.zeros((h, w), bool)
    for _, _, e in E: near |= ndimage.binary_dilation(e, iterations=2)
    q[old & ~near & (yy < 38)] = (*BODY, 255)
    if k == 1:   # 歯をくいしばる
        d = (np.abs(xx - mx) <= 7) & (np.abs(yy - my) <= 3); q[d] = (*INK, 255); d = (np.abs(xx - mx) <= 6) & (np.abs(yy - my) <= 2); q[d] = (255, 255, 255, 255)
        q[d & ((xx - int(mx)) % 3 == 0)] = (*INK, 255); q[d & (yy == int(round(my)))] = (*INK, 255)
    else:        # 大口：くちびる → 口の中 → 舌
        R = ((xx - mx) / 6.2) ** 2 + ((yy - my - 1) / 6.6) ** 2; q[R <= 1.32] = (*INK, 255); q[R <= 1] = (226, 60, 36, 255); R = ((xx - mx) / 4.3) ** 2 + ((yy - my - 1) / 4.7) ** 2; q[R <= 1] = (104, 22, 26, 255); q[(R <= 1) & (yy > my + 2.5)] = (240, 110, 100, 255)
    for i, (x, y, e) in enumerate(E):
        if k == 0:   # 黒目は上：3×3
            q[e] = (255, 255, 255, 255); ey, ex_ = np.where(e); x0 = int(round(x)) - 1; y0 = ey.min() + 1; q[y0:y0 + 3, x0:x0 + 3] = (*INK, 255)
        elif k == 1:   # ＞＜
            inn = ndimage.binary_erosion(q[..., 3] > 0, structure=np.ones((3, 3))); q[ndimage.binary_dilation(e, iterations=3) & inn] = (*BODY, 255); s = 1 if i == 0 else -1
            for t in range(-4, 5):
                for g in (0, 1): put(q, x + s * (3 - abs(t)) + g, y + t * 0.8, INK)
    if k == 2: x_eyes(q)
    for i, (x, y, e) in enumerate(E):   # まゆ：八の字
        if k != 2:
            s = 1 if i == 0 else -1; top = np.where(e)[0].min() - 3
            for t in range(-4, 5): put(q, x + t, top - s * t * 0.45, INK)
    return q

FM = 'art/incoming/user_deaths/fishman.png'   # 魚人：ユーザーが描き直した 24 コマ（2026-12-22）。前の絵は fishman_v1.png
def fm_cells():   # 白い背景を抜いて 24 コマに。うで・足でかこまれた白も抜く（目の白は残す：まわりが肌色かどうかで見分ける）
    a = np.dstack([np.asarray(Image.open(FM).convert('RGB')).copy(), np.full((1024, 1536), 255, np.uint8)]); c = a[..., :3].astype(int)
    lab, n = ndimage.label(c.min(-1) > 225); out = set(np.unique(np.concatenate([lab[0], lab[-1], lab[:, 0], lab[:, -1]]))) - {0}
    flesh = (c[..., 0] > 235) & (c[..., 1] > 185) & (c[..., 1] < 222) & (c[..., 2] > 140) & (c[..., 2] < 205)
    for q, sl in enumerate(ndimage.find_objects(lab)):
        w = np.s_[max(0, sl[0].start - 14):sl[0].stop + 14, max(0, sl[1].start - 14):sl[1].stop + 14]; k = lab[w] == q + 1
        if k.sum() >= 60 and flesh[w][ndimage.binary_dilation(k, iterations=11) & ~k].mean() > 0.12: out.add(q + 1)
    bg = np.isin(lab, list(out)); halo = ndimage.binary_dilation(bg, iterations=2) & (c.min(-1) > 170); a[bg | halo] = 0
    return [body_only(a[i // 6 * 256:i // 6 * 256 + 256, i % 6 * 256:i % 6 * 256 + 256].copy()) for i in range(24)]
# 目は縮めるとつぶれるので、元絵と同じ表情を、同じ場所にドットで描き直す。(左目の左上, 右目の左上（256 のコマの中）, 目の形)
FM_L = {i: ((66, y - 2), (106, y), k) for i, (y, k) in enumerate(((134, 'dot'), (134, 'down'), (146, 'down'), (104, 'down'), (56, 'down'), (56, 'down'), (56, 'side'), (56, 'smile'), (56, 'smile'), (56, 'smile'), (56, 'proud'), (56, 'tiny'),
        (56, 'dot'), (56, 'teary'), (56, 'tiny'), (56, 'up'), (70, 'shut'), (83, 'dot'), (108, 'roll'), (108, 'x')))}
FM_L[15] = ((70, 40), (110, 53), 'up'); FM_L[20] = ((48, 154), (80, 127), 'x')
for _i in (21, 22, 23): FM_L[_i] = ((38, 172), (76, 157), 'x')
EYE = {   # 9×9。#＝こげ茶
    'dot': ['', '', '', '...##', '...##'], 'down': ['', '', '', '', '', '....##', '....##'], 'side': ['', '', '', '.##', '.##'], 'tiny': ['', '', '', '', '....#'],
    'smile': ['', '', '...###', '..#...#', '.#.....#'], 'proud': ['', '', '', '', '.#.....#', '..#####'], 'up': ['', '....##', '....##'],
    'teary': ['', '..####', '.#..###', '.#..###', '.######', '.######', '..####'], 'shut': ['', '.##', '...##', '.....##', '...##', '.##'],
    'roll': ['....#'], 'x': ['', '.##...##', '..##.##', '...###', '..##.##', '.##...##']}
def fm_eyes(p, i, sc):
    for side, (x, y) in enumerate(FM_L[i][:2]):
        k = FM_L[i][2]; cx, cy = round((x + 13.5) * sc), round((y + 14) * sc); r = 4
        for v in range(-r, r + 1):
            for u in range(-r, r + 1):
                if u * u + v * v > 18: continue
                row = EYE[k][v + r] if v + r < len(EYE[k]) else ''; m = u + r if not (k == 'shut' and side) else r - u
                put(p, cx + u, cy + v, (60, 30, 20) if m < len(row) and row[m] == '#' else (255, 255, 255))
    return p
# うでを短く（ユーザー 2026-12-22：「腕をもうちょっと短くしたい」）。(肩, ひじ, 手) を左右の順に。手の形・ポーズは元絵のまま、長さだけ ARM_K 倍
ARM_K = 0.7
FM_ARM = {6: [((17, 28), (10, 37), (5, 21)), ((42, 28), (50, 39), (61, 27))], 7: [((16, 28), (9, 34), (5, 17)), ((42, 28), (49, 40), (58, 47))],
    8: [((17, 29), (9, 39), (7, 48)), ((42, 28), (54, 37), (60, 20))], 9: [((19, 27), (7, 24), (4, 7)), ((44, 29), (56, 27), (62, 7))],
    10: [((17, 28), (8, 36), (22, 31)), ((41, 28), (52, 37), (39, 31))], 11: [((17, 28), (14, 39), (12, 54)), ((43, 27), (47, 39), (46, 54))], 12: [((17, 28), (14, 39), (12, 54)), ((43, 27), (47, 39), (46, 54))],
    13: [((17, 28), (12, 37), (24, 27)), ((42, 28), (42, 39), (27, 26))], 14: [((17, 28), (13, 38), (22, 30)), ((42, 28), (42, 39), (28, 30))], 15: [((22, 30), (7, 21), (6, 4)), ((41, 27), (41, 39), (26, 31))],
    16: [((16, 32), (13, 42), (22, 33)), ((43, 32), (43, 42), (28, 33))], 17: [((16, 35), (12, 47), (22, 39)), ((43, 36), (43, 49), (28, 39))], 18: [((16, 41), (13, 54), (23, 45)), ((42, 41), (42, 55), (28, 45))],
    19: [((22, 47), (7, 37), (6, 20)), ((42, 41), (42, 55), (27, 46))], 20: [((12, 40), (8, 45), (4, 49)), ((36, 27), (50, 30), (64, 34))]}
def limb(p, pts, w=3, hand=None):   # 肌色の棒（こげ茶の縁）。hand＝手をつける
    im = Image.new('L', (p.shape[1], p.shape[0])); d = ImageDraw.Draw(im); d.line(pts, fill=255, width=w, joint='curve')
    for x, y in pts[:-1]: d.ellipse((x - 1, y - 1, x + 1, y + 1), fill=255)
    if hand: x, y = pts[-1]; d.ellipse((x - 2, y - 2, x + 2, y + 2), fill=255)
    m = np.asarray(im) > 0; p[ndimage.binary_dilation(m)] = (60, 30, 20, 255); p[m] = (*FM_SKIN, 255)
    if hand:   # 指の線を 2 本
        (x0, y0), (x, y) = pts[-2:]; n = max(1, ((x - x0) ** 2 + (y - y0) ** 2) ** .5); ux, uy = (x - x0) / n, (y - y0) / n
        for t in (-1.2, 1.2): put(p, x + ux * 2 - uy * t, y + uy * 2 + ux * t, (60, 30, 20))
FM_SKIN = (255, 205, 160)
FM_LEG = {16: [((24, 37), (20, 43)), ((36, 37), (39, 45))], 17: [((21, 41), (23, 48)), ((38, 41), (35, 48))], 18: [((24, 46), (21, 55)), ((37, 46), (40, 60))], 19: [((24, 46), (22, 52)), ((37, 46), (40, 60))]}   # うでを消した所の足をつなぐ
def fm_arms(p, i, stand):   # stand＝手のない立ち姿（5 コマめ）。元のうでを消して、足と体を戻し、短いうでを描く
    o, oy = 4, 4 if i < 20 else 19; q = p.copy()
    if i > 20:   # たおれたコマ：前にのばしたうでの先だけ短く
        q[47 + oy:56 + oy, :17 + o] = 0; q[46 + oy, :8 + o] = 0; limb(q, [(24 + o, 49 + oy), (13 + o, 49 + oy)], 3, True); return q
    if i not in FM_ARM: return p
    im = Image.new('L', (p.shape[1], p.shape[0])); d = ImageDraw.Draw(im); new = []
    for a in FM_ARM[i]:
        S, E, H = [(x + o, y + oy) for x, y in a]; d.line((S, E, H), fill=255, width=10 if i in (8, 9) else 8, joint='curve'); d.ellipse((H[0] - 6, H[1] - 6, H[0] + 6, H[1] + 6), fill=255); d.ellipse((E[0] - 4, E[1] - 4, E[0] + 4, E[1] + 4), fill=255)
        new.append((S, E, H))
    er = np.asarray(im) > 0; body = np.zeros_like(p); dy = round((FM_L[i][1][1] - 56) * 0.3043) if i < 20 else 0
    if i in (10, 11, 12, 13, 14): body = stand.copy()
    elif i == 15:   # ななめの体
        t = stand.copy(); t[39:] = 0; body = np.asarray(Image.fromarray(t).rotate(-15, center=(33, 22), translate=(0, 1))).copy(); m = body[..., 3] == 0; m[:36] = False; body[m] = stand[m]
    elif i < 20: body = np.roll(stand, dy, 0); body[39 + dy:] = 0
    if i in (15, 20): er &= ~((p[..., 0] > 220) & (p[..., 1] > 100) & (p[..., 1] < 150))   # ななめの体は、体のオレンジを残す
    q[er] = 0
    for a in FM_LEG.get(i, ()): limb(q, [(x + o, y + oy) for x, y in a], 4)
    m = (er | (q != p).any(-1)) & (body[..., 3] > 0); q[m] = body[m]
    for (S, E, H), side in zip(new, (0, 1)):
        e = (S[0] + (E[0] - S[0]) * ARM_K, S[1] + (E[1] - S[1]) * ARM_K); touch = i in (10, 13, 14, 16, 17, 18) or (i in (15, 19) and side)
        h = H if touch else (e[0] + (H[0] - E[0]) * ARM_K, e[1] + (H[1] - E[1]) * ARM_K)   # 口やのどをおさえる手は、同じ所のまま
        limb(q, [tuple(int(round(v)) for v in t) for t in (S, e, h)], 3, True)
    return body_only(q)
def _fishman():
    fr = fm_cells(); sc = W0 / D.fish_width(fr[0]); pal = D.build_palette(fr, k=6); it = []
    for i, f in enumerate(fr):   # 中心：1〜20 コマめは同じ所（足の裏の高さがそろう）、たおれたコマは体のまん中
        p = fm_eyes(body_only(D.to_pixels(f, sc, pal, med=3)), i, sc); ax, ay = (108, 148) if i < 20 else (108, 196); it.append((p, ax * sc, ay * sc))
    m = it[0][0]; y0, y1, x0, x1 = [round(v * sc) for v in (158, 182, 76, 116)]; mouth = m[y0:y1, x0:x1].copy()   # 口は 1 コマめの、赤いくちびるにそろえる
    for i in range(2, 11):
        d = round((FM_L[i][1][1] - 134) * sc); q = it[i][0][y0 + d:y1 + d, x0:x1]; c = mouth.astype(int); rd = (c[..., 0] > 180) & (c[..., 1] < 90)
        lip = ndimage.binary_dilation(ndimage.binary_fill_holes(rd)); q[lip] = mouth[lip]
    st = it[4][0].copy(); it = [(fm_arms(p, i, st), x, y) for i, (p, x, y) in enumerate(it)]
    return pack('fishman', it, 23)

def _dragon():
    G = [(p, *center(p, 0.58, 0.5)) for p in (big('dragon', s, flip=True) for s in (92, 74, 58, 42, 28, 16))]
    Z = [(unglow(p) if i in (1, 2, 3) else p, x, y) for i, (p, x, y) in enumerate(pick('dragon', list(range(2, 9))))]
    for p, _, _ in Z: pupils(p, 3, 20)
    G = [(pupils(p, 4 if i == 0 else 3 if i < 3 else 2, 5), x, y) if i < 4 else (p, x, y) for i, (p, x, y) in enumerate(G)]   # 黒目を大きく（ユーザーの希望 2026-12-22）
    return (pack('dragon', Z + G, 7))

def _golden():
    # 金色になった所の影（だいだい・赤）は、体の色として塗りかわらないように金色の濃淡にする（ユーザー 2026-12-23：水色や赤がまだらに残っていた）
    it = pick('golden', [5, 6, 7, 8, 9, 12, 10, 11, 13, 14, 15, 16, 17])
    for i in range(6, 13):
        q, cx, cy = it[i]; q = q.copy(); c = q[..., :3].astype(int); op = q[..., 3] > 0; r, g, b = c[..., 0], c[..., 1], c[..., 2]
        red = op & (r > 120) & (g < 90) & (b < 70); lab, n = ndimage.label(red, structure=np.ones((3, 3))); xs = np.where(op)[1]; x0 = xs.min()
        lip = np.zeros_like(red)
        for k in range(1, n + 1):
            if np.where(lab == k)[1].mean() < x0 + 17: lip |= lab == k   # くちびるは赤のまま
        done = np.ones_like(op)
        if i == 6: done[:, x0 + 28:] = False   # このコマは、しっぽだけまだ元の色
        same = lambda t: op & done & (np.abs(c - t).sum(-1) < 6)
        q[same(BODY)] = (236, 172, 20, 255); q[same(BELLY)] = (255, 246, 150, 255); q[red & ~lip & done] = (204, 134, 12, 255)
        if i == 12: q[int(round(cy)) + foot + 1:] = 0; q[int(round(cy)) + foot - 3:, int(round(cx)) + 11:] = 0   # 足より下にくっついた、絵のキラキラを切る
        foot = int(np.where(q[..., 3] > 0)[0].max()) - int(round(cy)); op = q[..., 3] > 0
        lab, n = ndimage.label(op); q[lab != int(np.argmax(np.bincount(lab[op]))) ] = 0; it[i] = (q, cx, cy)   # はなれた欠けら（絵のキラキラ）は消す。キラキラはゲームが出す
    return (pack('golden', it, 12))

def warp(f, sx, sy, deg):   # 元の大きい絵を、のばして回す（ドットにする前なので、線の太さはそろう）
    im = Image.fromarray(f); im = im.resize((max(1, round(im.width * sx)), max(1, round(im.height * sy))), Image.NEAREST).rotate(deg, Image.NEAREST, expand=True)
    return np.asarray(im).copy()

def morph(f, w, h, deg, sq):   # f（元の絵）を w×h ドットに。sq＝よこの太り具合
    ys, xs = np.where(f[..., 3] > 0); f = f[ys.min():ys.max() + 1, xs.min():xs.max() + 1]
    g = warp(f, sq, 1, deg); g[g[..., 3] < 128] = 0; ys, xs = np.where(g[..., 3] > 0); g = g[ys.min():ys.max() + 1, xs.min():xs.max() + 1]
    p = body_only(D.to_pixels(g, (h / g.shape[0]) if h else (w / g.shape[1]), D.build_palette([g], k=8))); return (p, *center(p))

def _giant():
    im = np.asarray(Image.open(os.path.join(BIG, 'giant.png')).convert('RGBA')).copy(); im = im[::4, ::4].copy() if im.shape[0] > 1200 else im; im[im[..., 3] < 128] = 0; im[im[..., 3] > 0, 3] = 255
    f0 = body_only(raw('overeat')[1])
    M = [morph(f0, 0, h, d, q) for h, d, q in ((56, -12, 1.12), (62, -26, 1.28), (70, -38, 1.45))]      # 金魚のまま、のびて立ち上がっていく
    M += [morph(im, 0, h, d, q) for h, d, q in ((66, 16, 1.7), (72, 8, 1.35))]                            # そこから、まだ太くて短い巨大魚
    B = [(p, *center(p, 0.5, 0.5)) for p in (big('giant', s, 'h') for s in (78, 100, 126, 156, 190))]
    N = []
    for w in (42, 50, 60): px, off = frames_of('giant0', w0=w); N.append((px[0], *off[0]))   # ふつうの形のまま、ひとまわりずつ
    return (pack('giant', N + M + B, 12))

def _babies():
    return (pack('babymom', pick('babies', list(range(0, 10))), 0))

def _dizzy():   # 回りすぎ：画面に出る大きさで作り、線を細く（ユーザーの希望 2026-12-22）
    it = pick('dizzy', list(range(0, 21)))
    for i in list(range(0, 13)) + [15]: pupils(it[i][0], 2, 20)
    p, cx, cy = it[16]; it[20] = (p[::-1].copy(), cx, p.shape[0] - 1 - cy)   # 最後のひっくり返った姿：元絵は胸びれ・しっぽが欠けているので、ひれのそろった 16 コマ目を上下さかさに（ユーザー 2026-12-22）
    return (pack('dizzy', it, 20))

def _sushi():   # 寿司：にぎられながら 1.4 倍まで大きく。大きさごとにドットを打ちなおすので、線は太くならない
    fr = raw('sushi'); _, off = frames_of('sushi'); base = W0 / D.fish_width(fr[0]); pal = D.build_palette(fr, k=12); out = []
    for i, f in enumerate(fr):
        k = 1 + 0.4 * min(1, i / 10); p = specks(D.to_pixels(f, base * k, pal))
        if i >= 16: x_eyes(p)
        out.append((p, off[i][0] * k, off[i][1] * k))
    return (pack('sushi', out, 23))

def x_eyes(a):
    E = [(x, y, k) for x, y, k in whites(a, 40) if np.ptp(np.where(k)[1]) < 1.5 * np.ptp(np.where(k)[0])][:2]   # 米・そでは目ではない
    for x, y, k in E:
        a[k] = (255, 255, 255, 255); ys, xs = np.where(k); r = max(1, min(xs.max() - xs.min(), ys.max() - ys.min()) // 2 - 2); cx, cy = round(x), round(y)
        for t in range(-r, r + 1):
            for q in (0, 1): put(a, cx + t + q, cy + t, INK); put(a, cx + t + q, cy - t, INK)
    return a

def _sucked():   # 吸い込まれた：画面に出る大きさで。管の上はゲームが画面の上までのばす（die_art.cpp artPipeUp）
    fr = raw('sucked'); _, off = frames_of('sucked'); sc = W0 / D.fish_width(fr[0]); pal = D.build_palette(fr, k=12); out = []
    for i in range(2, 18):
        p = specks(D.to_pixels(fr[i], sc, pal), 30); c = p[..., :3].astype(int)
        if i < 6: p[body_part(p)] = 0
        out.append((p, *off[i]))
    return (pack('sucked', out, 14))

def body_part(p):   # いちばん大きい 2 つ（金魚・そうじ機）より小さいかたまり
    lab, n = ndimage.label(p[..., 3] > 0, structure=np.ones((3, 3))); sz = ndimage.sum(p[..., 3] > 0, lab, range(1, n + 1)); keep = np.argsort(sz)[-2:] + 1
    return (lab > 0) & ~np.isin(lab, keep)

def _photo():   # 写真になった：びっくり → 色がぬける → ぺしゃんこ → 写真。写真の中の金魚は、はっきりした目で描き直す
    N = pick('shock', [0])[0]; px, off = frames_of('frozen'); f = px[7]; c = f[..., :3].astype(int)
    ice = (f[..., 3] > 0) & (c[..., 2] > 150) & (c[..., 2] - c[..., 0] > 50); f[ice, :3] = (150, 30, 20); sup = (pupils(body_only(f), 3, 20), *off[7])
    pale = pick('possessed', [12])[0]; pale = (pupils(pale[0], 3, 20), pale[1], pale[2])
    def sq(it, k):
        p, cx, cy = it; w = p.shape[1]; q = np.zeros_like(p)
        for x in range(w):
            u = int(round(cx + (x - cx) / k))
            if 0 <= u < w: q[:, x] = p[:, u]
        return (q, cx, cy)
    src = raw('overeat')[0]; fish = body_only(D.to_pixels(src, 25 / D.fish_width(src), D.build_palette([src], k=6)))
    ys, xs = np.where(fish[..., 3] > 0); fish = fish[ys.min():ys.max() + 1, xs.min():xs.max() + 1]
    yy, xx = np.mgrid[:fish.shape[0], :fish.shape[1]]
    for x, y, k in whites(fish, 5)[:2]:   # 小さくても目とわかるように、まるい白目＋2×2 の黒目
        cx, cy = round(x), round(y); d = (xx - cx) ** 2 + (yy - cy) ** 2; fish[d <= 11] = (*INK, 255); fish[d <= 5] = (255, 255, 255, 255)
        for t in (0, 1): put(fish, cx - 1, cy - 1 + t, INK); put(fish, cx, cy - 1 + t, INK)
    def pol(k):
        w, h = max(4, round(42 * k)), 48; q = np.zeros((h, w, 4), np.uint8); q[:] = (*INK, 255); q[2:-2, 2:-2] = (255, 248, 232, 255)
        if w > 11:
            q[5:36, 5:-5] = (122, 216, 196, 255); q[31:36, 5:-5] = (240, 176, 112, 255)
            g = np.asarray(Image.fromarray(fish).resize((max(1, round(fish.shape[1] * k)), fish.shape[0]), Image.NEAREST)); y0 = 20 - g.shape[0] // 2; x0 = (w - g.shape[1]) // 2
            for yy in range(g.shape[0]):
                for xx in range(g.shape[1]):
                    if g[yy, xx, 3] and 5 <= y0 + yy < 36 and 5 <= x0 + xx < w - 5: q[y0 + yy, x0 + xx] = g[yy, xx]
        return (q, w / 2, h / 2)
    return (pack('photo', [N, N, sup, sup, pale, pale, sq(pale, .66), sq(pale, .4), sq(pale, .15), pol(.3), pol(.65), pol(1), pol(1)], 12))

MAKERS = [_dizzy, _sushi, _sucked, _photo, _bug, _moss, _stonefear, _split, _skeleton, _overeat, _fishman, _dragon, _golden, _giant, _babies]
def _run(i): return MAKERS[i]()
def build():
    from multiprocessing import Pool
    with Pool(min(4, os.cpu_count() or 1)) as p: return p.map(_run, range(len(MAKERS)), 1)

if __name__ == '__main__':   # 確認用：python3 tools/user_endings.py <png>
    S = build(); rows = []
    for s in S:
        w, h = s['frames'][0].size; print(s['key'], len(s['frames']), w, h, s['ox'], s['oy'])
        r = Image.new('RGBA', (1600, 2 * h * (1 + (len(s['frames']) * w * 2 - 1) // 1600)), (90, 200, 180, 255)); n = 1600 // (w * 2) or 1
        r = Image.new('RGBA', (1600, 2 * h * ((len(s['frames']) - 1) // n + 1)), (90, 200, 180, 255))
        for i, f in enumerate(s['frames']): g = f.resize((w * 2, h * 2), 0); r.paste(g, (i % n * w * 2, i // n * h * 2), g)
        rows.append(r)
    o = Image.new('RGB', (1600, sum(r.height for r in rows))); y = 0
    for r in rows: o.paste(r, (0, y)); y += r.height
    o.save(sys.argv[1]); print(o.size)
