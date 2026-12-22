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

def white_eye(px, x, y):   # 小さい目：4×4 の白（角を落とす）＋黒目 2×2。まわりを縁で囲む
    px[y - 1:y + 5, x:x + 4] = (*INK, 255); px[y:y + 4, x - 1:x + 5] = (*INK, 255); px[y:y + 4, x:x + 4] = (255, 255, 255, 255); px[y + 1:y + 3, x + 1:x + 3] = (*INK, 255)

def draw_alien(px, cx, y, h=6):   # 宇宙人の頭：黄緑の顔・触角・大きい目 2 つ
    G = (168, 236, 3)
    for s in (-1, 1): px[y - 4:y, cx + s * 4] = (*INK, 255); px[y - 6:y - 4, cx + s * 5 - (s < 0):cx + s * 5 + 1 + (s > 0)] = (*G, 255); 
    px[y - 1, cx - 4:cx + 5] = (*INK, 255); px[y:y + h, cx - 6] = (*INK, 255); px[y:y + h, cx + 6] = (*INK, 255); px[y:y + h, cx - 5:cx + 6] = (*G, 255)
    px[y, cx - 5] = px[y, cx + 5] = (*INK, 255)
    for x in (cx - 4, cx + 1): px[y + 1:y + 5, x:x + 4] = (255, 255, 255, 255); px[y + 2:y + 4, x + 1:x + 3] = (*INK, 255)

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
        scs.append(sc); pxs.append(D.to_pixels(f, sc, pal, dk_min=0.5 if len(pxs) in (0, 3, 5, 6) else 0.25))   # すわる・へるコマ：中の線も 1 ドットに（ユーザーの希望 2026-12-22）
    tidy(pxs, near=60)
    for i, (px, f, sc, (_, how)) in enumerate(zip(pxs, fr, scs, FROG)):
        peel(px); biggest(px)
        for ex, ey, k in sorted(eyes_of(f, 350, 2500), key=lambda e: e[1])[:2]: big_eye(px, ex * sc, ey * sc, k, sc)
        thin(px)
        if i in (0, 3, 5, 6): thin_in(px)
        mid_line(px, i in (0, 3, 5, 6))
        ys, xs = np.where(px[..., 3] > 0)
        ox = (xs.min() + xs.max()) / 2 if how != 'side' else xs.max() - 24
        oy = (ys.min() + ys.max()) / 2 if how == 'swim' else ys.max() - 10   # すわる足もとは中心から 10 下
        it = crop_item('frog%d' % i, px, ox, oy); items.append(it)
        if i in (2, 4): items.append(front_part(*it, lambda c: (c[..., 0] > 190) & (c[..., 1] < 130) & (c[..., 2] < 130)))
    return items

# カエルの泳ぎ（v3/frog_swim.png、6×4＝24 コマ、白い背景。ユーザーの見本 2026-12-22）：frogs0〜15＝ちぢめる・ける・のびて進む・もどす、frogs16＝のびたまま、まばたき
FROGS = [1, 2, 3, 5, 6, 7, 8, 9, 10, 11, 12, 13, 15, 16, 17, 18, 13]
FROGS_SC, FROGS_OX, FROGS_FOOT = 0.29, 104, 206   # 目がすわる絵とそろう大きさ・体のまん中・足もと（絵の 1 コマ 256 の中の場所）
def frog_swim_items(sit):   # sit＝すわるコマ（frog0）。色を合わせて、すわる⇔泳ぐで別のカエルに見えないように
    im = np.asarray(Image.open(os.path.join(ROOT, 'art', 'incoming', 'user_visitors', 'v3', 'frog_swim.png')).convert('RGB')).astype(int)
    lab, n = ndimage.label(im.min(-1) > 225); edge = np.unique(np.concatenate([lab[0], lab[-1], lab[:, 0], lab[:, -1]]))
    sh = np.dstack([im.astype(np.uint8), np.where(np.isin(lab, edge[edge > 0]), 0, 255).astype(np.uint8)])
    fr = [biggest(cell(sh, 6, 4, i)) for i in FROGS]
    for f in fr:   # 脚の間に閉じこめられた背景の白を抜く（目とおなかは左がわ）
        lab, n = ndimage.label((f[..., 3] > 0) & (f[..., :3].min(-1) > 225))
        for q, (_, x) in enumerate(ndimage.center_of_mass(lab > 0, lab, range(1, n + 1)) if n else []):
            if x > 140: f[ndimage.binary_dilation(lab == q + 1), 3] = 0
    for f in fr:   # 口は小さいので、先に赤でぬりつぶす（とじた口の線は thin_in がかく）
        lips = ndimage.binary_dilation(ndimage.binary_fill_holes(ndimage.binary_closing((f[..., 0] > 190) & (f[..., 1] < 110) & (f[..., 2] < 110), iterations=2)), iterations=1); f[lips, :3] = (238, 64, 42)
    cs = sit[sit[..., 3] > 0][:, :3].astype(int); most = lambda m: tuple(int(v) for v in np.unique(cs[m], axis=0, return_counts=True)[0][np.unique(cs[m], axis=0, return_counts=True)[1].argmax()])
    lime = most((cs[:, 1] > 180) & (cs[:, 2] < 120)); lip = most((cs[:, 0] > 180) & (cs[:, 1] < 130))
    sc = FROGS_SC; ox, oy = FROGS_OX * sc, FROGS_FOOT * sc - 10
    pal = np.array([INK, (255, 255, 255), (208, 236, 36), (146, 176, 16), (250, 230, 140), (238, 64, 42)], float)   # 口の赤は少なくて、自動の色分けでは落ちる
    pxs = [D.to_pixels(f, sc, pal, dk_min=0.5) for f in fr]; tidy(pxs, near=60); items = []
    for i, (px, f) in enumerate(zip(pxs, fr)):
        peel(px); biggest(px)
        for ex, ey, k in sorted(eyes_of(f, 350, 2600), key=lambda e: e[1])[:2]: big_eye(px, ex * sc, ey * sc, k, sc)
        if i == 16:   # まばたき：黒目を消して、横線 1 本
            for ex, ey, k in eyes_of(f, 350, 2600)[:2]:
                cx, cy = int(ex * sc), int(ey * sc); px[cy - 2:cy + 2, cx - 2:cx + 3] = (255, 255, 255, 255)
        thin(px); thin_in(px); mid_line(px, True)
        c = px[..., :3].astype(int); on = px[..., 3] > 0; r, g, b = c[..., 0], c[..., 1], c[..., 2]
        green = on & (g > r + 15) & (g > b + 40); leg = green & (g < 180); mx = np.arange(px.shape[1])[None] > ox
        for m, col in ((green & ~(leg & mx), lime), (leg & mx, tuple(int(v * 0.72) for v in lime)), (on & (r > 200) & (g > 180) & (b < 220) & (r > g), (255, 255, 255)), (on & (r > 180) & (g < 130), lip)): px[m, :3] = col
        if i == 16:
            for ex, ey, k in eyes_of(f, 350, 2600)[:2]: cx, cy, w = int(ex * sc), int(ey * sc), int((k / np.pi) ** 0.5 * sc); px[cy, cx - w:cx + w + 1] = (*INK, 255)
        items.append(crop_item('frogs%d' % i, px, ox, oy))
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

REF = os.path.join(ROOT, 'art', 'ref_gpt')
FUR, FUR_L, WHT, PAD = (62, 54, 60), (92, 84, 90), (248, 240, 238), (252, 134, 132)
CAT_PAL = [INK, FUR, FUR_L, WHT, PAD, (232, 96, 72)]
def cat_src(name, box):
    a = np.asarray(Image.open(os.path.join(REF, name)).convert('RGBA').crop(box)).copy(); a[a[..., 3] < 128] = 0; a[a[..., 3] > 0, 3] = 255; return a[::2, ::2].copy()
def cat_items():   # 猫：もとからある元絵（ref_gpt の 13_house_cat・22_cat_paw）から（ユーザーの希望 2026-12-22）
    # catarm＝上からのびるうで＋肉球の手　cathold＝つかんだ指（金魚の手前にかさねる）　catface＝水槽の奥からのぞきこむ大きな顔（黒目はゲームが描く）
    out = []; f = cat_src('22_cat_paw.png', (500, 0, 930, 930)); px = D.to_pixels(f, 0.26, CAT_PAL); bb = Image.fromarray(px).getbbox(); px = px[bb[1]:bb[3], bb[0]:bb[2]]
    h, w = px.shape[:2]; H = 236; q = np.zeros((H, w, 4), np.uint8); q[H - h:] = px; top = px[6].copy(); q[:H - h + 6] = top   # うでは、上のはしまで同じ太さでのばす
    out.append(('catarm', q, w // 2, H - 3))
    g = np.zeros((26, w, 4), np.uint8); yy, xx = np.mgrid[:26, :w]; m = np.zeros((26, w), bool)
    for i, (x, y) in enumerate(((0.13, 11), (0.87, 11), (0.38, 15), (0.62, 15))):   # 指：外の 2 本 → まん中の 2 本
        d = ((xx + 0.5 - x * w) / 7.2) ** 2 + ((yy + 0.5 - y) / 9.0) ** 2; g[d <= 1.36] = (*INK, 255); g[d <= 1] = (*WHT, 255); g[(d <= 1) & (d > 0.62) & (yy > y + 2)] = (226, 210, 210, 255)
    out.append(('cathold', g, w // 2, 21))
    f = cat_src('13_house_cat.png', (380, 130, 930, 660)); al = f[..., 3] > 0; hole = ndimage.binary_fill_holes(al) & ~al; f[hole] = (255, 255, 255, 255); H0 = f.shape[0]
    c = f[..., :3].astype(int); dk = (c.sum(-1) < 150) & al; lab, n = ndimage.label(dk)   # 黒目（白目の中の小さい黒い丸）を白くぬる
    white = ndimage.binary_dilation(hole, iterations=3)
    for i in range(1, n + 1):
        k = lab == i
        if k.sum() < 900 and white[k].mean() > 0.2: f[ndimage.binary_dilation(k, iterations=3)] = (255, 255, 255, 255)
    # あごの下の体は消す：顔のいちばん下の線（y=553-30/2 のあたり）より下
    yb = (645 - 130 + 12) // 2; f[yb:] = 0
    px = D.to_pixels(f, 0.44, CAT_PAL + [(255, 255, 255)]); biggest(px); bb = Image.fromarray(px).getbbox(); px = px[bb[1]:bb[3], bb[0]:bb[2]].copy(); px[-7:, :27] = 0; px[-7:, 92:] = 0; px[-3:] = 0   # 首の切れはしを消す
    out.append(('catface', px, px.shape[1] // 2, px.shape[0] // 2)); return out

RED, RED_D, RED_L = (250, 67, 9), (191, 40, 13), (247, 190, 140)
# カニの右うで＋はさみ：ユーザーの元絵 crab_snip_fish から、うでごと切り出す（ユーザーの希望 2026-12-22：「ちゃんと腕のはさみ使って」）。金魚のいた所は穴のまま（ゲームの金魚が奥に見える）
# (元絵のコマ, 大きさ, [赤いかたまりの左上...])。最後のかたまりがうで。中心＝うでのつけ根
CLAW = [(2, 0.20, [(167, 121), (176, 198)]), (3, 0.16, [(128, 87), (163, 204)])]   # 0 とじる 1 ひらく。左のはさみと同じ大きさのまま（ユーザー 2026-12-22：「わざわざ大きくしなくていいよ」）
def snip_items():
    out = []
    for i, (fi, sc, seeds) in enumerate(CLAW):
        a = np.asarray(Image.open(os.path.join('art/incoming/user_visitors/frames', 'crab_snip_fish_%02d.png' % fi)).convert('RGBA')).copy(); c = a[..., :3].astype(int); r, g, b = c[..., 0], c[..., 1], c[..., 2]; op = a[..., 3] > 128
        lab, n = ndimage.label(op & (r > 150) & ((g < r * 0.44) | ((b > g * 0.55) & (g < r * 0.7)))); part = {(sl[1].start, sl[0].start): q + 1 for q, sl in enumerate(ndimage.find_objects(lab))}
        m = np.isin(lab, [part[s] for s in seeds]); arm = lab == part[seeds[-1]]
        m = ndimage.binary_closing(m, iterations=3); hl, hn = ndimage.label(ndimage.binary_fill_holes(m) & ~m)
        for q in range(1, hn + 1):
            if (hl == q).sum() < 400: m[hl == q] = True   # 明るい所の小さい穴だけうめる（金魚の穴は残す）
        keep = m | (ndimage.binary_dilation(m, iterations=7) & op & (c.sum(-1) < 230)); a[~keep] = 0; a[keep, 3] = 255
        ys, xs = np.where(arm); y1 = ys.max(); ax, ay = xs[ys > y1 - 10].mean(), y1 - 4
        out.append(crop_item('claw%d' % i, biggest(D.to_pixels(a, sc, [INK, RED, RED_D, RED_L], dk_min=0.4)), ax * sc, ay * sc))
    return out

SOUL, SOUL_D = (244, 255, 252), (176, 222, 226)
def soul_item():   # 起きなかった：抜けた魂。形はユーザーの絵 nowake の 21 コマめ。水の色と見分けにくかったので、白い体・こげ茶の縁・はっきりした顔に（ユーザーの希望 2026-12-22）
    import user_endings as U
    fr = U.raw('nowake'); f = fr[20]; sc = U.W0 / D.fish_width(fr[0]) * 1.2; c = f[..., :3].astype(int); mint = (f[..., 3] > 0) & (c[..., 1] > c[..., 0] + 25) & (c[..., 1] > 190)
    lab, n = ndimage.label(mint); k = lab == int(np.argmax(ndimage.sum(mint, lab, range(1, n + 1)))) + 1; y1 = np.where(k.any(1))[0].max(); wisp = k
    k = ndimage.binary_dilation(k, iterations=26) & (f[..., 3] > 0) & ~((c[..., 0] > 220) & (c[..., 1] > 180) & (c[..., 2] < 120)); k[y1 - 22:] = False
    k = ndimage.binary_erosion(ndimage.binary_fill_holes(ndimage.binary_closing(np.pad(k, 20), iterations=3)), iterations=4) | np.pad(wisp, 20); k = ndimage.binary_opening(k, iterations=2)
    h, w = k.shape; m = np.asarray(Image.fromarray((k * 255).astype(np.uint8)).resize((round(w * sc), round(h * sc)), Image.BOX)) > 127
    q = np.zeros((*m.shape, 4), np.uint8); q[ndimage.binary_dilation(m, structure=np.ones((3, 3)))] = (*INK, 255); q[m] = (*SOUL, 255); q[m & ~np.roll(m, -2, 0)] = (*SOUL_D, 255)
    ln = np.pad((f[..., 3] > 0) & (c.sum(-1) < 330), 20); ln[:, :20 + 60] = False; ln &= ndimage.binary_erosion(k, iterations=9); ln[20 + 28:, :20 + 168] = False   # ひれ・しっぽの線は元絵から（ないと雲に見える）
    ln = np.asarray(Image.fromarray((ln * 255).astype(np.uint8)).resize((m.shape[1], m.shape[0]), Image.BOX)) > 70; q[ln & m] = (*INK, 255)
    P = lambda x, y: (int(round((x + 20) * sc)), int(round((y + 20) * sc)))
    for ex in (100, 143):   # つむった目（∩）とほっぺ
        x, y = P(ex, 50)
        for dx, dy in ((-3, 1), (-2, 0), (-1, -1), (0, -1), (1, -1), (2, 0), (3, 1)): q[y + dy, x + dx] = (*INK, 255); q[y + dy + 1, x + dx] = (*INK, 255)
        q[y + 4:y + 6, x - 1:x + 2] = (255, 170, 160, 255)
    x, y = P(117, 78); q[y - 1:y + 2, x - 2:x + 3] = (*INK, 255); q[y, x - 1:x + 2] = (230, 70, 50, 255)
    return crop_item('nwsoul', q, q.shape[1] / 2, np.where((q[..., 3] > 0).any(1))[0].mean())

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

def mid_line(px, inside):   # カエル：1 ドットの線は「細すぎる」（ユーザー 2026-12-22）、前の線は太すぎたので、その間に。角のとぎれをうめ、体の中の線は 2 ドットに
    h, w = px.shape[:2]; op = px[..., 3] > 0; ink = op & np.all(px[..., :3] == INK, -1); lab, n = ndimage.label(ink, structure=np.ones((3, 3))); sz = ndimage.sum(ink, lab, range(1, n + 1)); big = np.isin(lab, [i + 1 for i in range(n) if sz[i] >= 12])
    rim = big & ndimage.binary_dilation(~np.pad(op, 1), structure=np.ones((3, 3)))[1:-1, 1:-1]; add = np.zeros_like(ink)
    for y in range(h - 1):
        for x in range(w - 1):   # ななめにつながる所：内がわの角をうめる
            for (ya, xa), (yb, xb) in (((y, x), (y + 1, x + 1)), ((y, x + 1), (y + 1, x))):
                if rim[ya, xa] and rim[yb, xb]:
                    for q in ((ya, xb), (yb, xa)):
                        if op[q] and not ink[q]: add[q] = True
    inner = big & ~rim & inside; r = np.zeros_like(ink); r[:, 1:] = inner[:, :-1]; add |= r & op & ~ink & ~ndimage.binary_dilation(ink & ~big, iterations=2)
    px[add] = (*INK, 255)

def thin_in(px):   # カエルのすわる・へるコマ：体の中の線も 1 ドットに（細線化。けずった所は、となりの色でうめる）
    h, w = px.shape[:2]; ink = (px[..., 3] > 0) & np.all(px[..., :3] == INK, -1); lab, n = ndimage.label(ink, structure=np.ones((3, 3)))
    sz = ndimage.sum(ink, lab, range(1, n + 1)); keep = np.isin(lab, [i + 1 for i in range(n) if sz[i] < 12]); keep |= ndimage.binary_dilation(px[..., 3] == 0) | (px[..., 3] == 0)   # 黒目と外の縁はそのまま
    N = [(-1, 0), (-1, 1), (0, 1), (1, 1), (1, 0), (1, -1), (0, -1), (-1, -1)]; go = True
    while go:
        go = False
        for step in (0, 1):
            cut = []
            for y in range(1, h - 1):
                for x in range(1, w - 1):
                    if not ink[y, x] or keep[y, x]: continue
                    p = [bool(ink[y + a, x + b]) for a, b in N]; t = sum(not p[k] and p[(k + 1) % 8] for k in range(8))
                    if not (2 <= sum(p) <= 6 and t == 1): continue
                    a, b, c, d = p[0], p[2], p[4], p[6]
                    if (step == 0 and not (a and b and c) and not (b and c and d)) or (step == 1 and not (a and b and d) and not (a and c and d)): cut.append((y, x))
            for y, x in cut: ink[y, x] = False; go = True
    old = (px[..., 3] > 0) & np.all(px[..., :3] == INK, -1); hole = old & ~ink; src = (px[..., 3] > 0) & ~old
    iy, ix = ndimage.distance_transform_edt(~src, return_distances=False, return_indices=True); px[hole] = px[iy[hole], ix[hole]]
    red = (px[..., 3] > 0) & (px[..., 0] > 200) & (px[..., 1] < 120) & (px[..., 2] < 120); lab, n = ndimage.label(red); iy, ix = ndimage.distance_transform_edt(red | ~src | hole, return_distances=False, return_indices=True)
    for q in range(1, n + 1):   # 赤いちりは、となりの色に
        if (lab == q).sum() < 12: k = lab == q; px[k] = px[iy[k], ix[k]]
    # くちびる：1 ドットの縁と、とじた口の線を描き直す
    lip = ndimage.binary_fill_holes(lab == int(np.argmax(ndimage.sum(red, lab, range(1, n + 1)))) + 1); lipc = tuple(int(v) for v in np.median(px[red][:, :3], axis=0))
    ys, xs = np.where(lip); cx, cy = (xs.min() + xs.max()) // 2, (ys.min() + ys.max()) // 2; rx, ry = (xs.max() - xs.min()) / 2 + .5, (ys.max() - ys.min()) / 2 + .5
    yy, xx = np.mgrid[:h, :w]; lip = ((xx - (xs.min() + xs.max()) / 2) / rx) ** 2 + ((yy - (ys.min() + ys.max()) / 2) / ry) ** 2 <= 1.1
    px[lip] = (*lipc, 255); px[ndimage.binary_dilation(lip) & ~lip & (px[..., 3] > 0) & (~np.all(px[..., :3] > 240, -1) | (yy > cy - 2))] = (*INK, 255); px[cy, cx - 4:cx + 5] = (*INK, 255); return px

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
    c = [it for it in items if it[0] == 'crab0'][0]; q = c[1].copy(); yy, xx = np.mgrid[:q.shape[0], :q.shape[1]]; q[(xx >= 33) & (yy < 22)] = 0; q[(xx >= 26) & (yy < 14)] = 0
    items.append(('crabn', q, c[2], c[3]))   # 右のはさみがない姿（大きいはさみを別に描くとき）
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
        if name == 'ufo':   # 宇宙人の目と触角（ユーザーの希望 2026-12-22：吸い込んでいる時とカードにも目を）
            px[4:10, 14:28] = np.where((px[4:10, 14:28, :3].astype(int).sum(-1) < 120)[..., None], (91, 249, 249, 255), px[4:10, 14:28]).astype(np.uint8); draw_alien(px, 21, 9)
        if name == 'ufofish':   # 小さくて目が消えるので描きなおす（ユーザーの希望 2026-12-22）。左が宇宙人、右が金魚
            org = tuple(int(v) for v in D.FISH_PAL[1]); px[12:17, 25:33] = (*org, 255); px[6:12, 10:22] = np.where((px[6:12, 10:22, :3].astype(int).sum(-1) < 160)[..., None], (16, 245, 248, 255), px[6:12, 10:22]).astype(np.uint8); draw_alien(px, 16, 10, 7)
            for x in (25, 30): white_eye(px, x, 11)
            px[16, 28:30] = (226, 60, 36, 255)
        h, w = px.shape[:2]
        ox, oy = (w // 2, h - 1) if anc == 'bottom' else (w // 2, h // 2)
        items.append((name, px, ox, oy))
    items += cat_items() + snip_items() + [nozzle_item(), soul_item()]
    items += catfish_items()
    items += frog_items()
    items += frog_swim_items(next(p for n, p, _, _ in items if n == 'frog0'))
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
