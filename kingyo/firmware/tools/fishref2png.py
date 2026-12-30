#!/usr/bin/env python3
# fishref2png.py — native/fishref の書き出し（PPM）を、Codex に渡す見本の PNG と色の対応表にする
#   python3 tools/fishref2png.py <fishref の outdir> art/new/card/ref10
# 出力：
#   fish/<表情>_<色>_s<段階>.png … 新しい金魚（透明の背景・1 倍）
#   fish_new_sheet.png           … 全部を 3 倍に並べた一覧（見る用）
#   oldcard_<番号>.png           … いまのカードの絵の窓（オレンジ・126×83）
#   fish_colors.json             … オレンジの金魚の色 → ほかの 5 色の金魚の色（card_recolor.py が使う）
import sys, os, glob, json
from PIL import Image

src, dst = sys.argv[1], sys.argv[2]
os.makedirs(dst + '/fish', exist_ok=True)
COLS = ['orange', 'lime', 'pink', 'yellow', 'sky', 'purple']
MAG = (255, 0, 255)

def load(fn):
    im = Image.open(fn).convert('RGBA')
    px = im.load()
    for y in range(im.height):
        for x in range(im.width):
            if px[x, y][:3] == MAG: px[x, y] = (0, 0, 0, 0)
    return im

names = sorted(glob.glob(src + '/fish_*_orange_s*.ppm'))
cmap = {c: {} for c in COLS[1:]}
sheet = []
for fo in names:
    base = os.path.basename(fo)[5:-4]          # <表情>_orange_s<n>
    expr, _, st = base.split('_')
    ims = {c: load(fo.replace('_orange_', '_' + c + '_')) for c in COLS}
    box = ims['orange'].getbbox()
    for c in COLS:
        im = ims[c].crop(box); im.save(f'{dst}/fish/{expr}_{c}_{st}.png')
        if c == 'orange': sheet.append(im)
    a = ims['orange'].load()
    for c in COLS[1:]:
        b = ims[c].load()
        for y in range(ims['orange'].height):
            for x in range(ims['orange'].width):
                p, q = a[x, y], b[x, y]
                if p[3] and q[3] and p[:3] != q[:3]:
                    k = '#%02x%02x%02x' % p[:3]
                    cmap[c].setdefault(k, {}); v = '#%02x%02x%02x' % q[:3]
                    cmap[c][k][v] = cmap[c][k].get(v, 0) + 1
# いちばん多い対応だけ残す
out = {c: {k: max(v, key=v.get) for k, v in m.items()} for c, m in cmap.items()}
json.dump(out, open(dst + '/fish_colors.json', 'w'), indent=1, sort_keys=True)
W = sum(im.width for im in sheet) + 4 * len(sheet); H = max(im.height for im in sheet)
sh = Image.new('RGBA', (W, H), (94, 207, 180, 255)); x = 0
for im in sheet: sh.alpha_composite(im, (x, H - im.height)); x += im.width + 4
sh.resize((W * 3, H * 3), Image.NEAREST).save(dst + '/fish_new_sheet.png')
for fn in sorted(glob.glob(src + '/oldcard_*.ppm')):
    Image.open(fn).convert('RGB').save(dst + '/' + os.path.basename(fn)[:-4] + '.png')
print(len(sheet), 'fish,', {c: len(m) for c, m in out.items()}, 'colors')
