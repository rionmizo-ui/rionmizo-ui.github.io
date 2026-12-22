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
    ('ufo', 'abducted', 19, 'ufo', 'center'),          # UFO
    ('ufofish', 'abducted', 20, 'ufo', 'center'),      # 金魚をのせた UFO
]
# 猫の手は、うでと手がつながった 1 枚の絵をここで描く（cat_items。ユーザーの希望 2026-12-22：前は四角いうで＋手の絵で、別の部品に見えた）

VSRC = os.path.join(ROOT, 'art', 'incoming', 'user_visitors', 'frames')
V2 = os.path.join(ROOT, 'art', 'incoming', 'user_visitors', 'v2')
CF_W = 76            # ナマズの横はば（ドット）。口に金魚が入って見えるよう、前（68）より少し大きく
CATFISH = [0, 1, 3, 5, 6, 7]   # v2/catfish_open.png（4×3）：0,1＝泳ぐ　3,5,6,7＝口をあける（7 がいちばん大きい）
LIP = (247, 138, 111)
INK = (60, 30, 20)
# 手描きのかげ（おなかの灰色・体のむら）を 1 色にまとめる
CF_MERGE = {(205, 213, 215): (255, 205, 160), (89, 98, 122): (77, 81, 108), (128, 138, 166): (115, 124, 154),
            (177, 161, 147): (255, 205, 160), (150, 30, 20): INK, (128, 100, 85): INK, (221, 116, 95): LIP}
MOUTHS = []          # 口に入る所（C++ の UPR_MOUTH）：(小物, 口のまん中の x, y, 口の奥のはしの x, 口の中の高さの半分)。小物の中心から、左向きのまま

def cell(im, cols, rows, i):   # 絵のシートの i 番のコマ
    h, w = im.shape[:2]; cw, ch = w / cols, h / rows; c, r = i % cols, i // cols
    return im[round(r * ch):round((r + 1) * ch), round(c * cw):round((c + 1) * cw)].copy()

def biggest(a):      # いちばん大きいかたまりだけ残す（マーク・泡・ちりを消す）
    lab, n = ndimage.label(a[..., 3] > 0)
    if n > 1: a[lab != int(np.argmax(ndimage.sum(a[..., 3] > 0, lab, range(1, n + 1)))) + 1] = 0
    return a

def eye(px, cx, cy, r=2, pupil=(0, 0)):   # 目をドットで描き直す：白（はば 2r+1、角を落とす）＋縁＋黒目 2×2
    cx, cy = int(round(cx)), int(round(cy)); h, w = px.shape[:2]
    def put(x, y, c):
        if 0 <= x < w and 0 <= y < h: px[y, x] = (*c, 255)
    R = r + 1
    for y in range(-R, R + 1):
        for x in range(-R, R + 1):
            if abs(x) + abs(y) > R + r - (r > 2): continue
            put(cx + x, cy + y, INK if max(abs(x), abs(y)) == R or abs(x) + abs(y) > 2 * r - 1 + (r < 3) - (r > 2) else (255, 255, 255))
    for y in (0, 1):
        for x in (0, 1): put(cx + x + pupil[0], cy + y + pupil[1] - (r > 2), INK)

def big_eye(px, x, y, k, sc):   # 大きい目：白をぬりつぶして、黒目だけ 2×2 で描く
    r = max(3, (k / np.pi) ** 0.5 * sc); yy, xx = np.mgrid[:px.shape[0], :px.shape[1]]; d = ((xx + 0.5 - x) ** 2 + (yy + 0.5 - y) ** 2) ** 0.5
    px[(d <= r + 1.2)] = (*INK, 255); px[d <= r] = (255, 255, 255, 255)
    cx, cy = int(x - 0.6), int(y); px[cy - 1:cy + 1, cx - 1:cx + 1] = (*INK, 255)

def peel(px):        # 縁（こげ茶）の外についた白・赤のちりを取る
    for _ in range(3):
        op = px[..., 3] > 0; ink = np.all(px[..., :3] == INK, -1); out = ndimage.binary_dilation(np.pad(~op, 1, constant_values=True))[1:-1, 1:-1]
        px[op & ~ink & out] = 0

def eyes_of(a, lo, hi):   # 元の絵の白目のまん中（黒目の穴もうめてから）。大きさ lo〜hi 画素のものを左から
    c = a[..., :3].astype(int); m = ndimage.binary_fill_holes((a[..., 3] > 0) & (c.min(-1) > 235))
    lab, n = ndimage.label(m); out = []
    for i, sl in enumerate(ndimage.find_objects(lab)):
        k = (lab[sl] == i + 1).sum()
        if lo <= k <= hi: ys, xs = np.where(lab == i + 1); out.append((xs.mean(), ys.mean(), k))
    return sorted(out)

def front_part(name, px, ox, oy, lip):   # 金魚より手前にかさねる絵：口の中をくりぬいた、奥側（右半分）
    c = px[..., :3].astype(int); m = (px[..., 3] > 0) & lip(c)
    lab, n = ndimage.label(m, structure=np.ones((3, 3))); m = lab == int(np.argmax(ndimage.sum(m, lab, range(1, n + 1)))) + 1
    from scipy.spatial import Delaunay
    ly, lx = np.where(m); gy, gx = np.mgrid[:m.shape[0], :m.shape[1]]
    hull = Delaunay(np.c_[lx, ly]).find_simplex(np.c_[gx.ravel(), gy.ravel()]).reshape(m.shape) >= 0
    dark = (px[..., 3] > 0) & (c.sum(-1) < 240)
    hole = hull & ndimage.binary_opening(dark & hull, np.ones((2, 2)))   # くちびるに囲まれた暗い所
    lab, n = ndimage.label(hole); hole = lab == int(np.argmax(ndimage.sum(hole, lab, range(1, n + 1)))) + 1
    ys, xs = np.where(hole); px[hole] = (104, 22, 26, 255)   # 口の中は暗い赤
    mx = (xs.min() + xs.max()) / 2; f = px.copy(); f[hole] = 0; f[:, :int(mx)] = 0
    MOUTHS.append((name, round(mx) - ox, round(ys.mean()) - oy, int(xs.max()) + 1 - ox, int(ys.max() - ys.min() + 1) // 2))
    return (name + 'f', f, ox, oy)

def crop_item(name, px, ox, oy):
    bb = Image.fromarray(px).getbbox(); return (name, px[bb[1]:bb[3], bb[0]:bb[2]].copy(), int(round(ox - bb[0])), int(round(oy - bb[1])))

def catfish_items():
    sh = np.asarray(Image.open(os.path.join(V2, 'catfish_open.png')).convert('RGBA')).copy()
    sh[sh[..., 3] < 160] = 0; sh[sh[..., 3] > 0, 3] = 255
    fr = [biggest(cell(sh, 4, 3, i)) for i in CATFISH]
    xs = np.where((fr[0][..., 3] > 0).any(0))[0]; ys = np.where((fr[0][..., 3] > 0).any(1))[0]
    sc = CF_W / (xs.max() - xs.min() + 1); pal = D.build_palette(fr, k=10); items = []
    ax, ay = (xs.min() + xs.max()) / 2 * sc, (ys.min() + ys.max()) / 2 * sc   # 中心は 1 コマめのまん中（コマの中の位置はどのコマも同じ）
    pxs = [D.to_pixels(f, sc, pal) for f in fr]
    for px in pxs:
        for a, b in CF_MERGE.items(): px[(px[..., 3] > 0) & np.all(px[..., :3] == a, -1), :3] = b
    tidy(pxs)
    for i, (f, px) in enumerate(zip(fr, pxs)):
        for ex, ey, k in eyes_of(f, 500, 4000)[:2]: big_eye(px, ex * sc, ey * sc, k, sc)
        it = crop_item('cf%d' % i, px, ax, ay); items.append(it)
        if i >= 3: items.append(front_part(*it, lambda c: (c[..., 0] > 200) & (c[..., 1] < 170) & (c[..., 1] > 100) & (c[..., 2] < 150)))
    return items

# カエル（v2/frog_swallow_fish.png、6×4、白い背景）：0 すわる 1 泳ぐ・跳ぶ 2 大口 3 おなかいっぱい 4 口を半分とじる 5 とじる 6 おなかがへる
FROG = [(21, 'sit'), (23, 'swim'), (6, 'side'), (18, 'side'), (15, 'side'), (16, 'side'), (20, 'side')]
FROG_SC = 0.36; FROG_SWIM_W = 66
def frog_items():
    im = np.asarray(Image.open(os.path.join(V2, 'frog_swallow_fish.png')).convert('RGB')).astype(int)
    white = im.min(-1) > 225; lab, n = ndimage.label(white)
    edge = np.unique(np.concatenate([lab[0], lab[-1], lab[:, 0], lab[:, -1]])); bgm = np.isin(lab, edge[edge > 0])
    sh = np.dstack([im.astype(np.uint8), np.where(bgm, 0, 255).astype(np.uint8)])
    fr = [biggest(cell(sh, 6, 4, i)) for i, _ in FROG]
    fr[1] = fr[1][:, ::-1].copy()   # 泳ぐコマは右向きなので反転
    pal = free_palette(fr, k=10); items = []; pxs = []; scs = []
    for f, (_, how) in zip(fr, FROG):
        xs = np.where((f[..., 3] > 0).any(0))[0]; sc = FROG_SWIM_W / (xs.max() - xs.min() + 1) if how == 'swim' else FROG_SC
        scs.append(sc); pxs.append(D.to_pixels(f, sc, pal))
    tidy(pxs, near=60)
    for i, (px, f, sc, (_, how)) in enumerate(zip(pxs, fr, scs, FROG)):
        peel(px); biggest(px)
        for ex, ey, k in sorted(eyes_of(f, 350, 2500), key=lambda e: e[1])[:2]: big_eye(px, ex * sc, ey * sc, k, sc)
        thin(px); ys, xs = np.where(px[..., 3] > 0)
        ox = (xs.min() + xs.max()) / 2 if how != 'side' else xs.max() - 24
        oy = (ys.min() + ys.max()) / 2 if how == 'swim' else ys.max() - 10   # すわる足もとは中心から 10 下
        it = crop_item('frog%d' % i, px, ox, oy); items.append(it)
        if i in (2, 4): items.append(front_part(*it, lambda c: (c[..., 0] > 190) & (c[..., 1] < 130) & (c[..., 2] < 130)))
    return items

# ほかのお客さん：(名前, [(絵, コマ)...], 横はば, そろえ方)。そろえ方は 1 コマめの中心と、どのコマでも同じ所に来る「目印」
#   crab：目印＝下はしのまん中、中心＝下から 9 上（足の先が砂の上）　turtle：目印＝こうら（緑）のまん中と下はし
#   loach：目印＝頭の先。中心＝1 コマめのまん中
VISITORS = [
    ('crab', [('crab_idle', 0), ('crab_idle', 4), ('crab_idle', 8)], 46, 'crab'),          # 0,1＝ふだん（はさみを動かす）2＝はさみを上げる
    ('turtle', [('turtle_walk', i) for i in (0, 3, 6, 9)], 54, 'turtle'),
    ('loach', [('loach_swim', i) for i in (0, 3, 6, 9)], 66, 'loach'),
]

def free_palette(frames, k=9):   # 金魚の色にひっぱらない色表（縁のこげ茶と白だけ固定）
    px = np.concatenate([f[f[..., 3] > 0][:, :3] for f in frames]).astype(float)
    base = np.array([(60, 30, 20), (255, 255, 255)], float)
    d = ((px[:, None] - base[None]) ** 2).sum(-1).min(1); rest = px[d > 45 ** 2]
    rest = rest[np.random.default_rng(0).choice(len(rest), min(len(rest), 40000), replace=False)]
    cent, lab = D.kmeans2(rest, k, minit='++', seed=1)
    cnt = np.bincount(lab, minlength=k)
    return np.array([tuple(c) for c in base] + [tuple(int(v) for v in c) for c, n in zip(cent, cnt) if n > len(rest) * 0.01], float)

def tidy(pxs, min_share=0.02, near=30):   # 少ししか使っていない色・そっくりな色を、多い方の色にまとめる（手描きのむら消し）
    from collections import Counter
    cnt = Counter()
    for p in pxs:
        for c in p[p[..., 3] > 0][:, :3]: cnt[tuple(int(v) for v in c)] += 1
    tot = sum(cnt.values()); cols = [c for c, _ in cnt.most_common()]
    keep = []; remap = {}
    for c in cols:
        best = min(keep, key=lambda k: sum((a - b) ** 2 for a, b in zip(c, k))) if keep else None
        dist = sum((a - b) ** 2 for a, b in zip(c, best)) ** 0.5 if best else 1e9
        if best and (cnt[c] < tot * min_share or dist < near) and c != (60, 30, 20) and c != (255, 255, 255): remap[c] = best
        else: keep.append(c)
    for p in pxs:
        for a, b in remap.items():
            m = (p[..., 3] > 0) & np.all(p[..., :3] == a, -1); p[m, :3] = b

def browner(p):   # ドジョウ：金魚と見分けやすいよう、オレンジがかった色を少し茶色に（色あいを赤へ、あざやかさと明るさを下げる）
    import colorsys
    out = p.copy(); al = p[..., 3] > 0
    for c in set(map(tuple, p[al][:, :3])):
        h, l, sat = colorsys.rgb_to_hls(*[v / 255 for v in c])
        if 0.04 <= h <= 0.14 and sat > 0.25 and l < 0.85:
            r, g, b = colorsys.hls_to_rgb(h - 0.015, l * 0.88, sat * 0.62)
            m = al & np.all(p[..., :3] == c, -1); out[m, :3] = (round(r * 255), round(g * 255), round(b * 255))
    return out

def mark(px, how):   # そろえる目印
    al = px[..., 3] > 0; ys, xs = np.where(al)
    if how == 'crab': return (xs.min() + xs.max()) / 2, ys.max()
    if how == 'turtle':
        c = px[..., :3].astype(int); g = al & (c[..., 1] > c[..., 0]) & (c[..., 1] > c[..., 2] + 40) & (c[..., 0] < 180)   # こうらの緑（頭の黄緑は入れない）
        gy, gx = np.where(g); return gx.mean(), ys.max()
    if how == 'loach':
        x0 = xs.min(); hy = ys[xs < x0 + 8]; return x0, hy.mean()

LO_HEAD, LO_TAIL, LO_Z = 0.33, 0.17, 8   # ドジョウ：頭の倍率・しっぽの倍率（顔を大きく）・下書きの細かさ
def big_head(a):     # ドジョウの頭のほうを大きく、しっぽのほうを今の大きさのままに引きのばす（下書きは LO_Z 倍）
    h, w = a.shape[:2]; al = a[..., 3] > 0; xs = np.arange(w); on = al.any(0)
    mid = np.array([np.where(al[:, x])[0].mean() if on[x] else np.nan for x in xs])
    mid = np.interp(xs, xs[on], mid[on]); mid = ndimage.gaussian_filter1d(mid, 18, mode='nearest')
    t = np.clip((xs - 95) / 90, 0, 1); k = LO_HEAD + (LO_TAIL - LO_HEAD) * t * t * (3 - 2 * t)
    pos = np.concatenate([[0], np.cumsum(k)]) * LO_Z; W = int(pos[-1]); H = int(h * LO_HEAD * LO_Z * 1.5)
    sx = np.clip(np.interp(np.arange(W) + 0.5, pos, np.arange(w + 1)), 0, w - 1); sxi = sx.astype(int); ks = k[sxi] * LO_Z
    my = np.interp(sx, xs, mid) * 0.22 * LO_Z + H * 0.3
    yy = (np.arange(H)[:, None] - my[None]) / ks[None] + np.interp(sx, xs, mid)[None]; yi = np.round(yy).astype(int); ok = (yi >= 0) & (yi < h)
    out = np.zeros((H, W, 4), np.uint8); X = np.broadcast_to(sxi, (H, W)); out[ok] = a[yi[ok], X[ok]]
    return out

FUR, FUR_L, PAD = (44, 36, 40), (92, 80, 88), (245, 140, 160)
def cat_items():   # 猫：catarm＝上からのびるうで＋ひらいた手　cathold＝つかんだ手（まん中のあなから金魚の顔が見える）　catface＝水槽の向こうの大きな顔
    out = []; H = 236
    for name in ('catarm', 'cathold'):
        hold = name == 'cathold'; W = 72; q = np.zeros((H, W, 4), np.uint8); yy, xx = np.mgrid[:H, :W]; u = H - 3 - yy   # u＝手の先からの高さ
        cx = W / 2 + np.sin(u / 34.0) * 2.5 * np.clip((u - 40) / 60, 0, 1)
        ry, rx, cu = (24, 27, 23) if hold else (19, 23, 19)
        paw = rx * np.sqrt(np.clip(1 - ((u - cu) / ry) ** 2, 0, 1)); arm = 13 + 5 * np.clip((u - 40) / 190, 0, 1); arm = np.where(u > cu, arm, 0)
        k = 9; hh = np.clip(0.5 + 0.5 * (paw - arm) / k, 0, 1); half = np.where(u > cu, arm * (1 - hh) + paw * hh + k * hh * (1 - hh), paw)   # なめらかにつなぐ（手首のくびれも自然に）
        tuft = np.where(u > cu + 6, np.maximum(0, 1.7 - ((u + u // 29 * 5) % 17) * 0.35), 0); dx = xx + 0.5 - cx
        m = np.abs(dx) <= half + tuft
        toes = (-20, -7, 7, 20) if hold else (-16, -5.5, 5.5, 16)
        for t in toes: m |= ((dx - t) / 7.5) ** 2 + ((u - (9 if abs(t) > 10 else 6)) / 8.0) ** 2 <= 1
        if hold: win = (dx / 14.5) ** 2 + ((u - 17) / 15.5) ** 2 <= 1; m &= ~win; m &= ~((np.abs(dx) < 11) & (u < 14))
        m &= u >= 0; ink = m & ~ndimage.binary_erosion(np.pad(m, ((0, 1), (1, 1)), mode='constant'), structure=np.ones((3, 3)), border_value=1)[:-1, 1:-1]
        q[m] = (*FUR, 255); q[ink] = (18, 12, 14, 255)
        inner = ndimage.binary_erosion(m, iterations=3, border_value=1); lite = inner & ~ndimage.binary_erosion(m, iterations=4, border_value=1) & (dx < 0) & (u > cu) & (u % 13 > 4); q[lite] = (*FUR_L, 255)   # 毛のつや
        for t in toes[1:]:   # 指のすじ
            g = (toes[toes.index(t) - 1] + t) / 2; ln = (np.abs(dx - g) < 0.8) & (u > 5) & (u < 15) & m; q[ln & ~(hold & (np.abs(dx) < 15))] = (18, 12, 14, 255)
        if not hold:
            for t in toes: q[((dx - t) / 3.6) ** 2 + ((u - (9 if abs(t) > 10 else 6)) / 3.6) ** 2 <= 1] = (*PAD, 255)
            q[(dx / 8.5) ** 2 + ((u - 21) / 5.0) ** 2 <= 1] = (*PAD, 255)
        out.append((name, q, W // 2, H - 3))
    W, H = 148, 132; q = np.zeros((H, W, 4), np.uint8); yy, xx = np.mgrid[:H, :W]; X = xx + 0.5 - W / 2; Y = yy + 0.5 - 78
    m = (X / 70) ** 2 + (Y / 52) ** 2 <= 1
    ear = lambda s, e: (Y < -18) & (Y > -76 + e * 2.2) & (np.abs(X * s - 48 - (Y + 45) * -0.12) < (Y + 78 - e * 2.6) * 0.37)   # 三角の耳
    m |= ear(1, 0) | ear(-1, 0); q[m] = (*FUR, 255); q[(ear(1, 6) | ear(-1, 6)) & (Y < -34)] = (150, 88, 100, 255)
    muz = ((np.abs(X) - 13) / 17) ** 2 + ((Y - 24) / 14) ** 2 <= 1; blaze = (np.abs(X) < 2 + (Y + 30) * 0.16) & (Y > -30) & (Y < 24); chin = (X / 17) ** 2 + ((Y - 38) / 11) ** 2 <= 1
    q[(muz | blaze | chin) & m] = (232, 226, 222, 255)
    for s in (-1, 1):
        e = ((X - s * 31) / 17) ** 2 + ((Y + 7) / 15) ** 2; q[e <= 1.16] = (18, 12, 14, 255); q[e <= 1] = (244, 214, 74, 255); q[((X - s * 29) / 6.5) ** 2 + ((Y + 5) / 12.5) ** 2 <= 1] = (18, 12, 14, 255); q[((X - s * 26) / 2.6) ** 2 + ((Y + 11) / 3.2) ** 2 <= 1] = (255, 255, 255, 255)
    q[(np.abs(X) < 7 - (Y - 12) * 0.9) & (Y > 11) & (Y < 19)] = (*PAD, 255); q[(np.abs(X) < 1) & (Y >= 18) & (Y < 27)] = (18, 12, 14, 255)
    for s in (-1, 1): q[(np.abs(np.hypot(X - s * 9, Y - 25) - 9) < 0.9) & (Y > 26)] = (18, 12, 14, 255)
    for s in (-1, 1):
        for d in (-0.16, 0.02, 0.2): q[(X * s > 34) & (X * s < 66) & (np.abs(Y - 22 - (X * s - 34) * d) < 0.8)] = (232, 226, 222, 255)   # ひげ
    out.append(('catface', q, W // 2, 66)); return out

def nozzle_item():   # そうじ機の口（吸い込まれた）：user_endings.py のコマと同じ大きさ。中心＝管のまん中・口の下
    import user_endings as U
    fr = U.raw('sucked'); px = U.specks(D.to_pixels(fr[17], U.W0 / D.fish_width(fr[0]), D.build_palette(fr, k=12)), 30); lab, n = ndimage.label(px[..., 3] > 0, structure=np.ones((3, 3)))
    px[lab != int(np.argmax(ndimage.sum(px[..., 3] > 0, lab, range(1, n + 1)))) + 1] = 0; ys, xs = np.where(px[..., 3] > 0)
    return crop_item('nozzle', px, (xs.min() + xs.max() + 1) / 2, ys.max() + 1)

def thin(px):   # カエル：外の縁を 1 ドットに（ユーザーの希望 2026-12-22）。内側に色がとなりあっていない縁を、外からけずる
    ink = (px[..., 3] > 0) & np.all(px[..., :3] == INK, -1); op = px[..., 3] > 0; col = op & ~ink
    out = ~op; edge = ndimage.binary_propagation(ndimage.binary_dilation(out) & ink, mask=ink)
    px[edge & ~ndimage.binary_dilation(col, structure=np.ones((3, 3))) & ndimage.binary_dilation(out, iterations=4)] = 0
    return px

def visitor_items():
    items = []
    for name, picks, tw, how in VISITORS:
        fr = [np.asarray(Image.open(os.path.join(VSRC, '%s_%02d.png' % k)).convert('RGBA')) for k in picks]
        if name == 'loach': fr = [big_head(f) for f in fr]
        xs = np.where((fr[0][..., 3] > 0).any(0))[0]; sc = tw / (xs.max() - xs.min() + 1)
        pal = free_palette(fr)
        pxs = []; boxes = []
        for f in fr:
            px = D.to_pixels(f, sc, pal)
            lab, n = ndimage.label(px[..., 3] > 0, structure=np.ones((3, 3)))   # いちばん大きいかたまりだけ（あわ・ちりを消す）
            if n > 1: px[lab != int(np.argmax(ndimage.sum(px[..., 3] > 0, lab, range(1, n + 1)))) + 1] = 0
            bb = Image.fromarray(px).getbbox(); boxes.append(bb); pxs.append(px[bb[1]:bb[3], bb[0]:bb[2]].copy())
        tidy(pxs)
        if name == 'loach': pxs = [browner(p) for p in pxs]
        eyes = []
        for px, f, bx in zip(pxs, fr, boxes):   # 目がつぶれるので、元の絵の目の位置に描き直す
            es = {'turtle': eyes_of(f, 200, 1500), 'loach': eyes_of(f, 400, 4000)}.get(name, [])[:2]; eyes.append([(x * sc - bx[0], y * sc - bx[1]) for x, y, _ in es])
            for x, y in eyes[-1]: eye(px, x, y, 2 if name == 'turtle' else 3, (0, 0) if name == 'turtle' else (-1, 0))
        off = None
        for i, px in enumerate(pxs):
            mx, my = mark(px, how); h, w = px.shape[:2]
            if off is None:
                if how == 'crab': a = (mx, my - 9)
                elif how == 'turtle': a = (w / 2, h * 0.52)
                else: a = (w / 2, h / 2)
                off = (a[0] - mx, a[1] - my)
            items.append(('%s%d' % (name, i), px, int(round(mx + off[0])), int(round(my + off[1]))))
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
        if name == 'ufofish':   # 小さくて目が消えるので描きなおす（ユーザーの希望 2026-12-22）。左が宇宙人、右が金魚
            yy, xx = np.mgrid[:px.shape[0], :px.shape[1]]; org = tuple(int(v) for v in D.FISH_PAL[1])
            px[12:17, 25:33] = (*org, 255)
            for x, y in ((14, 13), (19, 13), (26, 13), (31, 13)):
                d = (xx - x) ** 2 + (yy - y) ** 2; px[d <= 8] = (*INK, 255); px[d <= 4] = (255, 255, 255, 255); px[y:y + 2, x:x + 2] = (*INK, 255)
            px[16, 28:30] = (226, 60, 36, 255)
        h, w = px.shape[:2]
        ox, oy = (w // 2, h - 1) if anc == 'bottom' else (w // 2, h // 2)
        items.append((name, px, ox, oy))
    items += cat_items() + [nozzle_item()]
    items += catfish_items()
    items += frog_items()
    items += visitor_items()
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
    L = ['// art_props_data.h — tools/user_props2h.py がユーザーの死に方の絵から切り出した小物（猫の手・UFO）とお客さん（ナマズ・カニ・カメ・カエル・ドジョウ）（手で書きかえない）',
         '#pragma once', '#include <stdint.h>', 'namespace kingyo {',
         'static const uint32_t UPR_PAL[%d] = {%s};' % (len(pal), ', '.join('0' if c is None else '0x%02x%02x%02x' % c for c in pal)),
         'static const int UPR_NPAL = %d, UPR_BODY = %d, UPR_BELLY = %d;' % (len(pal), body, belly),
         'static const uint8_t UPR_RLE[%d] = {' % len(data)]
    for i in range(0, len(data), 48): L.append('  ' + ','.join(map(str, data[i:i + 48])) + ',')
    L += ['};', 'struct UprItem { const char* k; uint8_t w, h, ox, oy; uint32_t ofs; };',
          'static const int UPR_N = %d;' % len(rows), 'static const UprItem UPR[%d] = {' % len(rows)]
    for r in rows: L.append('  {"%s", %d, %d, %d, %d, %d},' % r)
    L += ['};', '// 口に入る所：(小物の中心から) 口のまん中 mx,my・口の奥のはし fx・口の中の高さの半分 hh。左向き',
          'struct UprMouth { const char* k; int8_t mx, my, fx, hh; };', 'static const int UPR_MOUTH_N = %d;' % len(MOUTHS), 'static const UprMouth UPR_MOUTH[%d] = {' % len(MOUTHS)]
    for r in MOUTHS: L.append('  {"%s", %d, %d, %d, %d},' % r)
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
