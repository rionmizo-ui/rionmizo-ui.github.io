#!/usr/bin/env python3
# make_photo_seq.py — 「写真になった」（カメラ）の死に際を、ユーザーの絵の金魚から組み立てる
#   → art/new/die/photo_seq.png・photo_end.png・preview/photo.png、die_meta.json の "photo"
# 使い方（kingyo/firmware で）：python3 tools/make_photo_seq.py　→ そのあと python3 tools/user_die2h.py
# 流れ（前の手続きの死に方と同じ）：ふつう → びっくり → （フラッシュ）→ 色がぬけて白っぽく（魂をとられる）
#   → 横にぺしゃんこ → 写真（ポラロイド）がくるっと開く。写真の中はびっくり顔の金魚（体色で塗りかえる）
import json, os, sys
import numpy as np
from scipy import ndimage
from PIL import Image
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import die_sheet2px as D

ROOT = D.ROOT
OUT = os.path.join(ROOT, 'art', 'new', 'die')
SRC = os.path.join(ROOT, 'art', 'incoming', 'user_deaths', 'frames')
W = H = 62; AX, AY = 36, 40          # ほかの死に際と同じ大きさ・中心
OL = (60, 30, 20)
CREAM = (255, 248, 232); SKY = (122, 216, 196); SAND = (240, 176, 112); EDGE = (186, 158, 132); INK = (138, 122, 106)

def seq(did):   # コマの大きさは絵ごとにちがうので、中心（anchor）をそろえて 62×62 にのせなおす
    m = json.load(open(os.path.join(OUT, 'die_meta.json'), encoding='utf-8'))[did]
    w, h = m['w'], m['h']; ax, ay = m['anchor']
    im = np.asarray(Image.open(os.path.join(OUT, did + '_seq.png')).convert('RGBA'))
    out = []
    for i in range(im.shape[1] // w):
        src = im[:, i * w:(i + 1) * w]; fr = np.zeros((H, W, 4), np.uint8)
        for y in range(h):
            for x in range(w):
                X, Y = x - ax + AX, y - ay + AY
                if 0 <= X < W and 0 <= Y < H: fr[Y, X] = src[y, x]
        out.append(fr)
    return out

def keep_body(fr):   # いちばん大きいかたまり（金魚）だけ残す（まわりの記号・ちりを消す）
    lab, n = ndimage.label(fr[..., 3] > 0, structure=np.ones((3, 3)))
    if n > 1:
        sizes = ndimage.sum(fr[..., 3] > 0, lab, range(1, n + 1)); fr = fr.copy(); fr[lab != int(np.argmax(sizes)) + 1] = 0
    return fr

def no_ice(fr):   # こおる絵の口に入った氷（水色）を、口の中の色にする
    c = fr[..., :3].astype(int); m = (fr[..., 3] > 0) & (c[..., 2] > 150) & (c[..., 2] - c[..., 0] > 50)
    fr = fr.copy(); fr[m, :3] = (150, 30, 20); return keep_body(fr)

def add_pupils(fr, r=3):   # 黒目のない白目（絵をドットにしたときに消えた）に、まん中に黒目をかきたす
    c = fr[..., :3].astype(int); white = (fr[..., 3] > 0) & (c.min(2) > 200)
    lab, n = ndimage.label(white); fr = fr.copy()
    for i in range(1, n + 1):
        ys, xs = np.where(lab == i)
        if len(ys) < 6: continue
        y0, y1, x0, x1 = ys.min(), ys.max(), xs.min(), xs.max()
        box = fr[max(0, y0 - 1):y1 + 2, max(0, x0 - 1):x1 + 2]
        hole = ndimage.binary_fill_holes(lab[max(0, y0 - 1):y1 + 2, max(0, x0 - 1):x1 + 2] == i) & ~(lab[max(0, y0 - 1):y1 + 2, max(0, x0 - 1):x1 + 2] == i)
        if hole.sum() >= 2: continue   # 白目の中にもう黒目がある
        rr = r if len(ys) >= 20 else max(1, r - 1)
        cy, cx = int(round(ys.mean())) - rr // 2, int(round(xs.mean())) - rr // 2
        fr[cy:cy + rr, cx:cx + rr, :3] = OL; fr[cy:cy + rr, cx:cx + rr, 3] = 255
    return fr

def squash(fr, k):   # 中心の縦の線を軸に、横だけ k 倍（ドットのまま）
    out = np.zeros_like(fr)
    for x in range(W):
        sx = AX + (x - AX) / k
        if 0 <= sx < W: out[:, x] = fr[:, int(round(sx)) if int(round(sx)) < W else W - 1]
    return out

def small_fish(fw):   # 写真の中の金魚：元の絵（びっくり顔）を小さいドットにしなおす（縮めるとつぶれるので）
    f = np.asarray(Image.open(os.path.join(SRC, 'frozen_07.png')).convert('RGBA'))
    src = [np.asarray(Image.open(os.path.join(SRC, 'frozen_%02d.png' % i)).convert('RGBA')) for i in (0, 7)]
    sc = fw / D.fish_width(src[0]); pal = D.build_palette(src, k=8)
    px = no_ice(D.to_pixels(f, sc, pal))
    px = add_pupils(px, 1)
    bb = Image.fromarray(px).getbbox()
    return px[bb[1]:bb[3], bb[0]:bb[2]]

def polaroid(k):   # 横の広さ k（0〜1）のポラロイド。中心は (AX, AY)
    fr = np.zeros((H, W, 4), np.uint8)
    hw = max(1, round(15 * k)); hh = 18
    def rect(x0, y0, x1, y1, c):
        x0, x1 = max(0, x0), min(W, x1); y0, y1 = max(0, y0), min(H, y1)
        if x1 > x0 and y1 > y0: fr[y0:y1, x0:x1, :3] = c; fr[y0:y1, x0:x1, 3] = 255
    rect(AX - hw - 1, AY - hh - 1, AX + hw + 2, AY + hh + 2, OL)
    rect(AX - hw, AY - hh, AX + hw + 1, AY + hh + 1, CREAM)
    iw = hw - 3
    if iw > 0:
        y0 = AY - hh + 3; ph = 25
        rect(AX - iw, y0, AX + iw + 1, y0 + ph, SKY)
        rect(AX - iw, y0 + ph - 5, AX + iw + 1, y0 + ph, SAND)
        fish = small_fish(15)
        if k < 1: fish = np.asarray(Image.fromarray(fish).resize((max(1, round(fish.shape[1] * k)), fish.shape[0]), Image.NEAREST))
        fh, fw = fish.shape[:2]; fx = AX - fw // 2; fy = y0 + 12 - fh // 2
        for y in range(fh):
            for x in range(fw):
                X, Y = fx + x, fy + y
                if fish[y, x, 3] > 128 and AX - iw <= X <= AX + iw and y0 <= Y < y0 + ph: fr[Y, X] = fish[y, x]
        rect(AX - iw, y0 + ph, AX + iw + 1, y0 + ph + 1, EDGE)
        if k > 0.6:
            rect(AX - iw + 1, y0 + 1, AX - iw + 4, y0 + 2, (255, 255, 255)); rect(AX - iw + 1, y0 + 2, AX - iw + 2, y0 + 4, (255, 255, 255))
    if k > 0.7:   # 下の白い所の手書きの字
        rect(AX - 8, AY + hh - 5, AX - 3, AY + hh - 4, INK); rect(AX - 1, AY + hh - 6, AX + 8, AY + hh - 5, INK)
    return fr

def main():
    shock, frozen, poss = seq('shock'), seq('frozen'), seq('possessed')
    normal, surprised, pale = keep_body(shock[0]), add_pupils(no_ice(frozen[7])), add_pupils(keep_body(poss[12]))
    frames = [normal, normal, surprised, surprised,     # はい、チーズ…（あくびのあと、びっくり）
              pale, pale,                               # パシャッ（フラッシュの間に色がぬける）
              squash(pale, 0.66), squash(pale, 0.4), squash(pale, 0.15),
              polaroid(0.3), polaroid(0.65), polaroid(1.0), polaroid(1.0)]
    strip = np.concatenate(frames, 1)
    Image.fromarray(strip).save(os.path.join(OUT, 'photo_seq.png'))
    Image.fromarray(frames[-1]).save(os.path.join(OUT, 'photo_end.png'))
    S = 4; top = Image.fromarray(strip).resize((strip.shape[1] * S, H * S), Image.NEAREST)
    pv = Image.new('RGB', (top.width, H * S * 2), (40, 110, 150)); pv.paste(top, (0, 0), top)
    mir = np.concatenate([f[:, ::-1] for f in frames], 1)
    bot = Image.fromarray(mir).resize((strip.shape[1] * S, H * S), Image.NEAREST); pv.paste(bot, (0, H * S), bot)
    pv.save(os.path.join(OUT, 'preview', 'photo.png'))
    mp = os.path.join(OUT, 'die_meta.json'); meta = json.load(open(mp, encoding='utf-8'))
    meta['photo'] = {'anchor': [AX, AY], 'frames': len(frames), 'w': W, 'h': H, 'end': '写真（ポラロイド）が残ってしずむ',
                     'flip': '左右反転して右向きにも使える',
                     'notes': ['元の絵はない。shock 0・frozen 7・possessed 12 のコマと、frozen の絵を小さくしなおした金魚から組み立てた（tools/make_photo_seq.py）']}
    json.dump(meta, open(mp, 'w', encoding='utf-8'), ensure_ascii=False, indent=1)
    print('photo', len(frames), 'frames')

if __name__ == '__main__':
    main()
