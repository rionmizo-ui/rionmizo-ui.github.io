#!/usr/bin/env python3
# die_sheet2px.py — ユーザーが描いた死に方の絵（art/incoming/user_deaths/frames/<id>_NN.png、256×256）を
# ゲーム用のドット絵（金魚の体はば 44 ドット、1 ドット＝1 画素、ぼかしなし）にする
#   python3 tools/die_sheet2px.py [id ...]   （kingyo/firmware で実行。numpy・scipy・Pillow が要る）
# 出力：art/new/die/<id>_seq.png（左向き、コマを横 1 列）・<id>_end.png（最後の 1 枚）
#       art/new/die/preview/<id>.png（4 倍。上の段が左向き、下の段が右向き＝左右反転）
import os, sys, glob, colorsys
import numpy as np
from PIL import Image
from scipy import ndimage
from scipy.cluster.vq import kmeans2

HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(HERE)
SRC = os.path.join(ROOT, 'art/incoming/user_deaths/frames')
OUT = os.path.join(ROOT, 'art/new/die')
FISH_W = 44          # 大人の金魚の横はば（ART_SPEC.md）
OUTLINE = (60, 30, 20)
# ゲームの金魚の色（tools/fish_sprites.py と同じ）
# 体のかげ・光（220,100,25／255,175,90）は入れない：手描きのむらがまだらになるので、体は 1 色＋おなかにする
FISH_PAL = [(60, 30, 20), (245, 130, 30), (255, 205, 160), (255, 255, 255),
            (230, 60, 40), (150, 30, 20), (20, 15, 15)]

def is_orange(rgb):
    r, g, b = [c / 255 for c in rgb[..., 0]], None, None
    return None

def orange_mask(a):
    f = a[..., :3].astype(float) / 255
    mx = f.max(-1); mn = f.min(-1); d = mx - mn
    h = np.zeros_like(mx)
    m = d > 1e-6
    r, g, b = f[..., 0], f[..., 1], f[..., 2]
    rm = m & (mx == r); h[rm] = ((g - b)[rm] / d[rm]) % 6
    gm = m & (mx == g) & ~rm; h[gm] = (b - r)[gm] / d[gm] + 2
    bm = m & ~rm & ~gm; h[bm] = (r - g)[bm] / d[bm] + 4
    h *= 60; s = np.where(mx > 0, d / np.maximum(mx, 1e-6), 0)
    return (a[..., 3] > 0) & (h >= 14) & (h <= 48) & (s >= 0.45) & (mx >= 0.4)

def fish_width(frame0):
    m = orange_mask(frame0)
    lab, n = ndimage.label(m)
    if n == 0: return None
    sizes = ndimage.sum(m, lab, range(1, n + 1))
    i = int(np.argmax(sizes)) + 1
    ys, xs = np.where(ndimage.binary_closing(lab == i, iterations=6))
    return xs.max() - xs.min() + 1

def build_palette(frames, k=12):
    px = np.concatenate([f[f[..., 3] > 0][:, :3] for f in frames]).astype(float)
    base = np.array(FISH_PAL, float)
    d = ((px[:, None] - base[None]) ** 2).sum(-1).min(1)
    rest = px[d > 55 ** 2]
    extra = []
    if len(rest) > 200:
        rest = rest[np.random.default_rng(0).choice(len(rest), min(len(rest), 40000), replace=False)]
        cent, lab = kmeans2(rest, k, minit='++', seed=1)
        cnt = np.bincount(lab, minlength=k)
        extra = [tuple(int(v) for v in c) for c, n in zip(cent, cnt) if n > len(rest) * 0.01]
        # オレンジに近い色（体のむら）は足さない。体は 1 色にする
        def orangeish(c):
            h, l, sat = colorsys.rgb_to_hls(*[v / 255 for v in c])
            return 14 <= h * 360 <= 48 and sat >= 0.3 and l < 0.8
        extra = [c for c in extra if not orangeish(c)]
    return np.array(FISH_PAL + extra, float)

def to_pixels(f, sc, pal, keep_dark=False, dk_min=0.25, med=7):   # dk_min：縁を優先する割合（大きくすると線が細くなる）
    h, w = f.shape[:2]
    tw, th = round(w * sc), round(h * sc)
    # 手描きのざらざら（クレヨンのむら）を消してから色を選ぶ
    rgb = np.stack([ndimage.median_filter(f[..., c], size=med) for c in range(3)], -1).astype(float)
    al = f[..., 3] > 0
    # 1) 元の絵の 1 画素ずつを色表の番号にする
    k = np.zeros(al.shape, int)
    flat = rgb[al]
    best = np.full(len(flat), 1e18); idx = np.zeros(len(flat), int)
    for i, c in enumerate(pal):
        dd = ((flat - c) ** 2).sum(-1); b = dd < best; best[b] = dd[b]; idx[b] = i
    k[al] = idx + 1                      # 0＝透明
    # 2) ドット 1 個ぶんのマスの中で、いちばん多い色にする（縁は 25% あれば縁を優先）
    out = np.zeros((th, tw), int)
    ys = np.linspace(0, h, th + 1).astype(int); xs = np.linspace(0, w, tw + 1).astype(int)
    dark = set(i + 1 for i, c in enumerate(pal) if sum(c) < 160)
    for y in range(th):
        for x in range(tw):
            blk = k[ys[y]:ys[y + 1], xs[x]:xs[x + 1]].ravel()
            if (blk > 0).mean() < 0.45: continue
            v = blk[blk > 0]
            cnt = np.bincount(v, minlength=len(pal) + 1)
            dk = sum(cnt[i] for i in dark)
            if keep_dark:
                out[y, x] = int(cnt.argmax())
            elif dk >= len(blk) * dk_min:
                out[y, x] = 1                # 縁（こげ茶）
            else:
                cnt[list(dark)] = 0 if dk < len(blk) * dk_min else cnt[list(dark)]
                out[y, x] = int(cnt.argmax()) if cnt.max() > 0 else 1
    # 3) まわりの 8 ドットのうち 6 つ以上が同じ色なら、その色にそろえる（ぽつぽつ消し、縁はさわらない）
    for _ in range(2):
        new = out.copy()
        for y in range(1, th - 1):
            for x in range(1, tw - 1):
                v = out[y, x]
                if v <= 1: continue
                nb = np.delete(out[y - 1:y + 2, x - 1:x + 2].ravel(), 4)
                c = np.bincount(nb, minlength=len(pal) + 1)
                c[0] = 0; c[1] = 0
                if c.max() >= 6 and c.argmax() != v: new[y, x] = c.argmax()
        out = new
    # 4) まわりがすき間のない 1 ドットの点（ちり）を消す
    solid = out > 0
    nb = ndimage.convolve(solid.astype(int), np.ones((3, 3), int), mode='constant') - solid
    out[solid & (nb == 0)] = 0
    img = np.zeros((th, tw, 4), np.uint8)
    for i, c in enumerate(pal):
        m = out == i + 1; img[m, :3] = c; img[m, 3] = 255
    return img

def convert(did):
    files = sorted(glob.glob(os.path.join(SRC, did + '_*.png')))
    frames = [np.asarray(Image.open(p).convert('RGBA')) for p in files]
    fw = fish_width(frames[0])
    sc = FISH_W / fw
    pal = build_palette(frames)
    px = [to_pixels(f, sc, pal) for f in frames]
    px, info = finish(did, px)
    h, w = px[0].shape[:2]
    strip = np.concatenate(px, axis=1)
    os.makedirs(os.path.join(OUT, 'preview'), exist_ok=True)
    Image.fromarray(strip).save(os.path.join(OUT, did + '_seq.png'))
    Image.fromarray(px[-1]).save(os.path.join(OUT, did + '_end.png'))
    # 見本：左向き・右向き（反転）を 4 倍で、水の色の上に
    rows = [np.concatenate(px, 1), np.concatenate([p[:, ::-1] for p in px], 1)]
    big = np.concatenate(rows, 0)
    bg = np.zeros(big.shape[:2] + (3,), np.uint8); bg[:] = (40, 110, 150)
    al = big[..., 3:4] / 255.0
    comp = (big[..., :3] * al + bg * (1 - al)).astype(np.uint8)
    Image.fromarray(comp).resize((comp.shape[1] * 4, comp.shape[0] * 4), Image.NEAREST).save(os.path.join(OUT, 'preview', did + '.png'))
    info.update(frames=len(px), w=w, h=h, colors=len(pal))
    META[did] = info
    return did, len(px), w, h, len(pal), round(sc, 3)

# ---- 足りない所を足す ----------------------------------------------------
import json
META = {}
OL = np.array([60, 30, 20, 255], np.uint8)

def fish_anchor(fr):
    m = orange_mask(fr)
    if m.sum() < 20: m = fr[..., 3] > 0
    ys, xs = np.where(m)
    return int(round((xs.min() + xs.max()) / 2)), int(round((ys.min() + ys.max()) / 2))

def strip_waves(fr):
    """ 絵に描かれた水面の線（水色の横の帯）を消す。ゲームは本物の水面を自分で描くので。
        帯が体に重なっていた所は、近くの体の色でうめる """
    c = fr[..., :3].astype(int); op = fr[..., 3] > 0
    r, g, b = c[..., 0], c[..., 1], c[..., 2]
    cy = op & (b > 140) & (g > 140) & (b - r > 60)
    teal = op & (g - r > 25) & (b - r > 25) & (c.sum(-1) < 420)
    w = fr.shape[1]
    band = cy.sum(1) >= w * 0.25
    if not band.any(): return fr
    band = ndimage.binary_dilation(band, iterations=2)
    rm = (cy | teal) & band[:, None]
    gray = op & (c.max(-1) - c.min(-1) < 70) & (c.sum(-1) > 150) & (np.abs(c - OL[:3].astype(int)).sum(-1) > 40)
    white = op & ((c.min(-1) > 215) | gray)
    for _ in range(3):   # 波の白い光も、水色にくっついている所だけ消す（目の白は残す）
        rm |= white & band[:, None] & ndimage.binary_dilation(rm, iterations=1)
    out = fr.copy(); out[rm] = 0
    keep = (out[..., 3] > 0) & ~(np.abs(out[..., :3].astype(int) - OL[:3]).sum(-1) < 30)
    if keep.any():
        _, (iy, ix) = ndimage.distance_transform_edt(~keep, return_indices=True)
        # 上と下の 5 ドット以内に体がある所だけうめる（体の外の帯はそのまま消す）
        opq = out[..., 3] > 0
        up = np.zeros_like(opq); dn = np.zeros_like(opq)
        for k in range(1, 6):
            up |= np.roll(opq, k, 0); dn |= np.roll(opq, -k, 0)
        fill = rm & up & dn
        out[fill] = out[iy[fill], ix[fill]]
    return out

def pad(frames, top=0, bottom=0):
    return [np.pad(f, ((top, bottom), (0, 0), (0, 0))) for f in frames]

def shift(fr, dy):
    out = np.zeros_like(fr)
    if dy < 0: out[:dy or None] = fr[-dy:]
    else: out[dy:] = fr[:fr.shape[0] - dy]
    return out

def draw_string(fr, x, y0, L):
    """ 風船のひも：おなかの下から 1 ドットの線を少しくねらせて """
    out = fr.copy()
    for i in range(L):
        xx = x + (0 if (i // 3) % 2 == 0 else 1)
        if 0 <= y0 + i < out.shape[0]: out[y0 + i, xx] = OL
    return out

WAVES = {'poison', 'shock', 'overpolished', 'flower', 'boiled', 'dizzy', 'jump_splash', 'floataway'}
VANISH = {'abducted', 'sucked', 'fished', 'cat', 'jumpout', 'possessed', 'bubblegone', 'netted', 'floataway'}
WALL = {'stuck': '魚が向いている側の水槽のガラス', 'jumpout': '魚が向いている側の水槽のふち'}

def finish(did, px):
    notes = []
    if did in WAVES:
        px = [strip_waves(f) for f in px]
        notes.append('絵の中の水面の線を消した（ゲームが本物の水面に浮かべる）')
    if did == 'netted':
        last = px[-1]; h = last.shape[0]
        px = px + [shift(last, -int(h * k / 5)) for k in range(1, 6)]
        notes.append('最後に、網ごと上へ持ち上げて画面の外へ出る 5 コマを足した')
    if did == 'floataway':
        px = pad(px, top=0, bottom=18)
        last = px[-1]; ys, xs = np.where(orange_mask(last))
        bx, by = int(round((xs.min() + xs.max()) / 2)), int(ys.max()) + 1
        tied = [draw_string(last, bx, by, L) for L in (4, 9, 14)]
        h = last.shape[0]
        rise = [shift(draw_string(last, bx, by, 14), -int(h * k / 6)) for k in range(1, 7)]
        px = px + tied + rise
        notes.append('ひもが出る 3 コマと、ぷかぷか上へ飛んでいく 6 コマを足した（ART_SPEC の「風船＋ひも」）')
    ax, ay = fish_anchor(px[0])
    info = dict(anchor=[ax, ay], end='消える（網ですくう物がない）' if did in VANISH else '体が残る（最後のコマのまま）',
                flip='左右反転して右向きにも使える', notes=notes)
    if did in WALL: info['place'] = WALL[did] + 'に合わせて置く（右向きは反転して右のガラス・ふちに）'
    return px, info

if __name__ == '__main__':
    ids = sys.argv[1:] or sorted(set(os.path.basename(p).rsplit('_', 1)[0] for p in glob.glob(os.path.join(SRC, '*_00.png'))))
    mp = os.path.join(OUT, 'die_meta.json')
    if os.path.exists(mp): META.update(json.load(open(mp)))
    for d in ids:
        print(*convert(d))
    json.dump(META, open(mp, 'w'), ensure_ascii=False, indent=1, sort_keys=True)
