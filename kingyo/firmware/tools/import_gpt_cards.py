#!/usr/bin/env python3
"""ユーザーが GPT で作った死因カードの絵を、ゲームの大きさ（126x83・6 色・図鑑のマス・下の説明）にする。
使い方（kingyo/firmware で）:
  1. art/incoming/gpt_cards/ に「05_burnt.png」のように No. で始まる名前で置く（No. は CARDS_40.md と同じ 1〜40）
  2. python3 tools/import_gpt_cards.py [--in フォルダ] [--out フォルダ]   → art/new/card/ と確認用の一覧 preview_gpt.png
  3. 一覧を目で見てから python3 tools/cards_extra2h.py
体のオレンジ（#fe8b1a とその近く）だけを、ほかの 5 色に置きかえる。炎など同じオレンジの小物も変わるので、一覧で確かめる。
"""
import glob, json, os, re, sys
from PIL import Image

os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
W, H, NCOL = 126, 83, 24
hx = lambda s: tuple(int(s[i:i + 2], 16) for i in (1, 3, 5))
arg = lambda k, d: sys.argv[sys.argv.index(k) + 1] if k in sys.argv else d
SRC, OUT = arg('--in', 'art/incoming/gpt_cards'), arg('--out', 'art/new/card')
CM = json.load(open('art/new/card/ref10/fish_colors.json'))
BODY = [(hx('#fe8b1a'), '#f5821e'), (hx('#f37017'), '#dc6419')]   # GPT に頼んだ体の色 → 色ちがいの表の色
IDS = {int(n): i for n, i in re.findall(r"^ \((\d+),'([a-z]+)'", open('tools/make_card_prompts40.py', encoding='utf-8').read(), re.M)}
assert len(IDS) == 40, len(IDS)


def cover(im, w, h):   # まん中を残して、縦横の比を合わせる
    k = w / h
    if im.width / im.height > k: d = round((im.width - im.height * k) / 2); return im.crop((d, 0, im.width - d, im.height))
    d = round((im.height - im.width / k) / 2); return im.crop((0, d, im.width, im.height - d))


def near(p, q): return sum((a - b) ** 2 for a, b in zip(p, q)) < 45 ** 2


def recolor(im, col):
    if col == 'orange': return im
    out = im.copy(); px = out.load()
    for y in range(H):
        for x in range(W):
            hit = [(sum((a - b) ** 2 for a, b in zip(px[x, y], q)), key) for q, key in BODY if near(px[x, y], q)]
            if hit: px[x, y] = hx(CM[col][min(hit)[1]])
    return out


files = {}
for f in sorted(glob.glob(os.path.join(SRC, '*'))):
    m = re.match(r'0*(\d+)', os.path.basename(f))
    if not m or not f.lower().endswith(('.png', '.jpg', '.jpeg', '.webp')): continue
    n = int(m[1])
    if n not in IDS: sys.exit(f'{f}：No. は 1〜40')
    if n in files: sys.exit(f'No.{n} が 2 枚ある：{files[n]} と {f}')
    files[n] = f
if not files: sys.exit(f'{SRC} に絵がない')
rows = []
for n, f in files.items():
    big = cover(Image.open(f).convert('RGB'), W, H)
    if big.width < W * 4: print(f'注意：{f} は小さい（横 {big.width}）')
    q = lambda w, h, im=big: im.resize((w, h), Image.BOX).quantize(NCOL, method=Image.Quantize.MAXCOVERAGE, kmeans=3, dither=Image.Dither.NONE).convert('RGB')   # MAXCOVERAGE：数の少ない色（赤いくちびるなど）も残る
    card = q(W, H); ims = [recolor(card, c) for c in ['orange'] + sorted(CM)]
    hit = sum(any(near(p, b) for b, _ in BODY) for p in card.getdata()) / (W * H)
    if hit < .05: print(f'注意：No.{n} は体のオレンジがほとんど見つからない（{hit:.0%}）→ 6 色とも同じ絵になる。金色・石など、もともと色が決まった姿ならそのままでよい')
    for c, im in zip(['orange'] + sorted(CM), ims): im.save(f'{OUT}/{IDS[n]}_card_{c}.png')
    q(18, 10, cover(big, 18, 10)).save(f'{OUT}/{IDS[n]}_cell.png'); q(34, 28, cover(big, 34, 28)).save(f'{OUT}/{IDS[n]}_small.png')
    rows.append(ims)
sheet = Image.new('RGB', (6 * (W * 2 + 6), len(rows) * (H * 2 + 6)), 'white')
for y, ims in enumerate(rows):
    for x, im in enumerate(ims): sheet.paste(im.resize((W * 2, H * 2), 0), (x * (W * 2 + 6), y * (H * 2 + 6)))
sheet.save(f'{OUT}/preview_gpt.png')
print('取りこんだ:', ' '.join(f'{n}:{IDS[n]}' for n in files), '／まだ:', ' '.join(str(n) for n in IDS if n not in files) or 'なし')
