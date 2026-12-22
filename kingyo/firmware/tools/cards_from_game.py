#!/usr/bin/env python3
"""ゲームの死に方の動きから、変化したあとの 1 コマを撮って死因カードの絵にする（40 種 × 金魚の 6 色）。
使い方（kingyo/firmware で）:
  python3 tools/cards_from_game.py --out フォルダ            見本だけ作る（preview_game.png）
  python3 tools/cards_from_game.py --out art/new/card        本番。そのあと python3 tools/cards_extra2h.py
  --only cat,abducted  その種だけ撮り直す（KEEP の種も、名指しすれば撮る）
  --colors orange     色をしぼる（見本を早く作るとき）
コマをかえるとき：下の PICK の「秒・倍率・ずらす x・ずらす y」を直す。倍率 2 は金魚を大きく見せる。
"""
import os, re, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
from PIL import Image, ImageDraw

HERE = os.getcwd(); os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
arg = lambda k, d: sys.argv[sys.argv.index(k) + 1] if k in sys.argv else d
OUT = os.path.join(HERE, arg('--out', '.')); COLORS = arg('--colors', 'orange,lime,pink,yellow,sky,purple').split(',')
W, H = 126, 83
PICK = '''instant 3.4 2 0 0|poison 4.6 2 0 0|frozen 5.5 1 0 0|flower 4.6 1 0 -8|burnt 6.0 2 0 -3|shock 2.4 1 0 0|sucked 3.2 1 0 -10|overpolished 3.3 2 0 0|cat 6.6 1 16 23|dizzy 4.6 2 -9 2
bubblegone 5.5 2 0 -6|floataway 4.6 1 0 8|netted 2.0 1 0 -4|stuck 2.6 2 0 0|nowake 3.1 1 0 -8|jumpout 2.63 2 -12 0|abducted 4.0 1 0 -22|sushi 5.9 2 17 -2|possessed 5.9 1 0 0|fished 4.4 2 0 0
boiled 5.1 2 0 -4|photo 8.2 2 0 0|haircut 9.0 1 0 4|squashed 17.8 2 3 -10|loach 17.0 1 -20 -14|catfish 12.5 1 -14 0|kicked 5.9 1 -14 0|bug 9.9 2 16 0|moss 12.2 2 12 6|stone 11.8 2 0 0
split 9.6 1 0 0|skeleton 11.7 2 0 0|overeat 11.4 1 0 0|fishman 10.3 1 0 14|oldage 6.8 2 0 2|dragon 9.0 1 -6 6|golden 10.8 2 0 0|giant 9.3 1 0 -45|babies 8.3 1 0 0|frog 5.1 1 20 0'''
WIDE = {'haircut', 'squashed', 'loach', 'catfish', 'kicked', 'frog', 'abducted', 'giant', 'overeat', 'dragon', 'floataway'}   # 図鑑の小さい絵も、寄せずに場面ごと見せる
KEEP = {'fishman', 'boiled', 'haircut', 'loach', 'catfish', 'nowake'}   # ユーザーが「カードは今の（元の）絵で OK」とした種。--only で名指ししない限り撮り直さない
PICK = [p.split() for p in PICK.replace('\n', '|').split('|')]
IDS = re.findall(r"^ \(\d+,'([a-z]+)'", open('tools/make_card_prompts40.py', encoding='utf-8').read(), re.M)
assert [p[0] for p in PICK] == IDS
ONLY = arg('--only', ''); ALL = IDS; IDS = [i for i in IDS if (i in ONLY.split(',') if ONLY else i not in KEEP)]; PICK = [p for p in PICK if p[0] in IDS]
tmp = tempfile.mkdtemp(); F = '-std=gnu++20 -fcoroutines -O1 -DCANVAS_RGB888 -Isrc'.split()
src = [f'src/{f}' for f in sorted(os.listdir('src')) if f.endswith('.cpp') and f != 'main.cpp'] + ['native/cardshot.cpp']
with ThreadPoolExecutor(os.cpu_count()) as ex:
    list(ex.map(lambda f: subprocess.run(['g++', *F, '-c', f, '-o', f'{tmp}/{os.path.basename(f)}.o'], check=True), src))
subprocess.run(['g++', *[f'{tmp}/{os.path.basename(f)}.o' for f in src], '-o', f'{tmp}/shot'], check=True)


def shot(p, col):
    i, t, z, dx, dy = p[0], float(p[1]), int(p[2]), int(p[3]), int(p[4]); b = f'{tmp}/{i}_{col}'
    o = subprocess.run([f'{tmp}/shot', tmp, i, col], capture_output=True, text=True, timeout=120).stdout
    assert f'cause={i}\n' in o, (i, o)
    m = [l.split() for l in open(b + '.txt')]; f = min(range(len(m)), key=lambda k: abs(float(m[k][0]) - t))
    with open(b + '.raw', 'rb') as r: r.seek(f * 115200); im = Image.frombytes('RGB', (160, 240), r.read(115200))
    os.remove(b + '.raw')
    w, h = -(-W // z), -(-H // z); x0 = int(max(0, min(160 - w, float(m[f][1]) + dx - w // 2))); y0 = int(max(0, min(240 - h, float(m[f][2]) + dy - h // 2)))
    card = im.crop((x0, y0, x0 + w, y0 + h)).resize((w * z, h * z), 0).crop((0, 0, W, H))
    if z == 2 or i in WIDE: return card, card
    cx, cy = x0 + w // 2, y0 + h // 2; near = (max(0, cx - 34), max(0, cy - 26), max(0, cx - 34) + 68, max(0, cy - 26) + 52)
    return card, im.crop(near)   # 2 つめは図鑑の小さい絵のもと（金魚に寄せる）


def fit(im, w, h):   # 図鑑の小さい絵：まん中を残して縮める
    k = w / h; iw, ih = im.size
    if iw / ih > k: d = round((iw - ih * k) / 2); im = im.crop((d, 0, iw - d, ih))
    else: d = round((ih - iw / k) / 2); im = im.crop((0, d, iw, ih - d))
    return im.resize((w, h), Image.BOX).quantize(16, method=Image.Quantize.MAXCOVERAGE, kmeans=3, dither=Image.Dither.NONE).convert('RGB')


with ThreadPoolExecutor(os.cpu_count()) as ex: res = dict(zip([(p[0], c) for p in PICK for c in COLORS], ex.map(lambda a: shot(*a), [(p, c) for p in PICK for c in COLORS])))
for i in IDS:
    for c in COLORS: res[i, c][0].save(f'{OUT}/{i}_card_{c}.png')
    a = res[i, COLORS[0]][1]; fit(a, 18, 10).save(f'{OUT}/{i}_cell.png'); fit(a, 34, 28).save(f'{OUT}/{i}_small.png')
pv = Image.new('RGB', (8 * 260, 5 * 186), 'white'); d = ImageDraw.Draw(pv)
for n, i in enumerate(ALL):   # 見本は、置いてある 40 枚ぜんぶから作る
    x, y = n % 8 * 260, n // 8 * 186; f = f'{OUT}/{i}_card_{COLORS[n % len(COLORS)]}.png'; d.text((x + 4, y + 2), f'No.{n + 1} {i}', fill='black')
    if os.path.exists(f): pv.paste(Image.open(f).convert('RGB').resize((252, 166), 0), (x + 4, y + 15))
pv.save(f'{OUT}/preview_game.png'); print(len(res), '枚')
subprocess.run(['rm', '-r', tmp])
