#!/usr/bin/env python3
# user_endings.py — 結末 13 種とおばけの、ゲームで流すコマを作る（tools/user_die2h.py が呼ぶ）
#   ユーザーの絵（art/incoming/user_deaths/frames/<id>_NN.png）と、前の版の大きい元絵（../ref_target/final/*.png）から
#   「画面に出る大きさ」そのままのドットを作る（ゲームで縮めないので、線が欠けない・粗くならない）
# - 絵の中のマーク・泡・砂・水槽は消す。ゲームが自分で出す（ユーザーの決定：絵を貼るだけにしない）
# - 絵のシートは段ごとに高さが少しずれているので、段の境目で前のコマに重なるようにそろえる
import os, sys, glob
import numpy as np
from PIL import Image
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
    return (pack('moss', M, len(M) - 2))

def _stonefear():
    return (pack('stonefear', pick('stone', [0, 1, 2, 3, 4, 5]), 5))

def _split():
    p = big('split', 58); return (pack('split', pick('split', list(range(2, 21))) + [(p, *center(p, 0.5, 0.5))], 19))

def _skeleton():
    return (pack('skeleton', pick('skeleton', list(range(1, 20))), 18))

def _overeat():
    O = [(p, *center(p, 0.46, 0.56)) for p in (big('overeat', s) for s in (54, 59, 64, 69, 75, 81, 88))]
    return (pack('overeat', pick('overeat', [0, 5, 11]) + O, len(O) + 2))

def _fishman():
    f = pick('fishman', list(range(2, 12))); d = frames_of('fishman', pre=lambda fr: drown_pre(fr)[16:24], w0=40)
    p = big('fishman', 86, 'h'); tall = (p, *center(p, 0.52, 0.22))
    return (pack('fishman', f + [tall] + [(d[0][i], *center(d[0][i])) for i in range(8)], len(f) + 8))

def _dragon():
    G = [(p, *center(p, 0.58, 0.5)) for p in (big('dragon', s, flip=True) for s in (92, 74, 58, 42, 28, 16))]
    Z = [(unglow(p) if i in (1, 2, 3) else p, x, y) for i, (p, x, y) in enumerate(pick('dragon', list(range(2, 9))))]
    return (pack('dragon', Z + G, 7))

def _golden():
    return (pack('golden', pick('golden', [5, 6, 7, 8, 9, 12, 10, 11, 13, 14, 15, 16, 17]), 12))

def _giant():
    B = [(p, *center(p, 0.5, 0.5)) for p in (big('giant', s, 'h') for s in (78, 100, 126, 156, 190))]
    N = []
    for w in (42, 50, 60): px, off = frames_of('giant0', w0=w); N.append((px[0], *off[0]))   # ふつうの形のまま、ひとまわりずつ
    return (pack('giant', N + B, 7))

def _babies():
    return (pack('babymom', pick('babies', list(range(0, 10))), 0))

MAKERS = [_bug, _moss, _stonefear, _split, _skeleton, _overeat, _fishman, _dragon, _golden, _giant, _babies]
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
