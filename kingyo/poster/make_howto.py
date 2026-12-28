#!/usr/bin/env python3
"""台の上に置く A5 の遊び方を作る（kingyo/poster で python3 make_howto.py）。出力：howto_A5.pdf（154×216mm ＝ A5 ＋ まわり 3mm の塗り足し）、preview_howto.png（切った後）
4 つの丸は、本体のボタンと同じ並びと色（左から 赤＝餌・水色＝掃除・黄＝ふれあい・緑＝網。firmware/src/ui.cpp の BTN_COL）。言葉はゲームの中と同じ。要るものは make_posters.py と同じ"""
import base64, glob, io, os, subprocess, tempfile
from collections import deque
from concurrent.futures import ThreadPoolExecutor
from PIL import Image
os.chdir(os.path.dirname(os.path.abspath(__file__)))
QR = True   # 右下の QR。いらない時は False
with tempfile.TemporaryDirectory() as d:
    lib = [f for f in glob.glob('../firmware/src/*.cpp') if not f.endswith('main.cpp')]; src = ['howto_dump.cpp', 'front_dump.cpp'] + lib
    objs = [f'{d}/{i}.o' for i in range(len(src))]
    cc = lambda a: subprocess.run(['clang++', '-std=c++20', '-O1', '-w', '-DCANVAS_RGB888', '-c', a[0], '-o', a[1]], check=True)
    with ThreadPoolExecutor(max(1, (os.cpu_count() or 2) - 1)) as ex: list(ex.map(cc, zip(src, objs)))
    for k, n in enumerate(('h', 'f')): subprocess.run(['clang++', '-o', f'{d}/{n}', objs[k], *objs[2:]], check=True)
    subprocess.run([d + '/h', d], check=True)
    shot = {n: Image.open(f'{d}/{n}.ppm').convert('RGB') for n in ('want_food', 'want_clean', 'want_touch', 'net')}
    tank = Image.frombytes('RGB', (160, 240), subprocess.run([d + '/f', 'tank'], check=True, capture_output=True).stdout)
def cut(im, box, big=False):   # 水の色を外から順に抜く。小さい泡も消す
    im = im.crop(box).convert('RGBA'); w, h = im.size; p = im.load()
    water = lambda q: abs(q[0] - 0x5d) < 20 and abs(q[1] - 0xcd) < 20 and abs(q[2] - 0xb7) < 20
    seen = set(); q = deque((x, y) for x in range(w) for y in range(h) if x in (0, w - 1) or y in (0, h - 1))
    while q:
        x, y = q.popleft()
        if (x, y) in seen or not (0 <= x < w and 0 <= y < h) or not water(p[x, y]): continue
        seen.add((x, y)); q.extend(((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)))
    for a in seen: p[a] = (0, 0, 0, 0)
    keep = None; best = 0; left = {(x, y) for x in range(w) for y in range(h) if p[x, y][3]}
    while left:
        c = [left.pop()]
        for x, y in c:
            for i in (-1, 0, 1):
                for j in (-1, 0, 1):
                    if (x + i, y + j) in left: left.remove((x + i, y + j)); c.append((x + i, y + j))
        if big and len(c) > best: keep, c, best = c, keep or [], len(c)   # big＝いちばん大きいかたまりだけ残す（網）
        if big or not any(sum(p[a][:3]) < 200 for a in c):
            for a in c: p[a] = (0, 0, 0, 0)
    return im.crop(im.getbbox())
def uri(im, k):
    b = io.BytesIO(); im.resize((im.width * k, im.height * k), 0).save(b, 'PNG', optimize=True); return 'data:image/png;base64,' + base64.b64encode(b.getvalue()).decode()
file = lambda f: 'data:image/png;base64,' + base64.b64encode(open(f, 'rb').read()).decode()
for x in range(160):   # 文字が読みやすいように、水草と石のない所（x 52〜103）を折り返して、水草を消す
    if not 52 <= x < 104: k = (x - 52) % 104; k = k if k < 52 else 103 - k; tank.paste(tank.crop((52 + k, 44, 53 + k, 240)), (x, 44))
W, H, D = 154, 216, 148 / 160
bg = Image.new('RGB', (168, 236)); bg.paste(tank.crop((0, 2, 160, 238)), (4, 0))
for x in range(4): bg.paste(bg.crop((7 - x, 0, 8 - x, 236)), (x, 0)); bg.paste(bg.crop((160 + x, 0, 161 + x, 236)), (167 - x, 0))
P = .49   # 切り抜いた絵の 1 ドット（mm）
COL = [('want_food', (42, 70, 122, 149), '#f0483a', '餵食'), ('want_clean', (42, 70, 122, 149), '#2ec4e6', '清潔'), ('want_touch', (42, 70, 122, 149), '#ffd23a', '互動'), ('net', (40, 60, 160, 200), '#4ac85a', '死了就撈')]
body = ''
for i, (n, box, col, word) in enumerate(COL):
    a = cut(shot[n], box, n == 'net'); cx = 3 + 148 * (i + .5) / 4
    half = 27 if n == 'net' else a.width / 2   # 網は、柄を紙の端（塗り足しの外）まで出す
    if n == 'net': a = a.crop((0, 0, int((W + .5 - cx) / P + half), a.height))   # それより外へ出すと、印刷で全体が縮む
    body += f'<img class="a" style="left:{cx - half * P:.2f}mm;top:{117 - a.height * P:.2f}mm;width:{a.width * P:.2f}mm" src="{uri(a, 10)}">'
    body += f'<div class="a btn" style="left:{cx - 12}mm;background:{col}"></div><div class="a w" style="left:{cx - 18}mm">{word}</div>'
dead = lambda n, x, y, k=.4: (lambda a: f'<img class="a" style="left:{x}mm;top:{y}mm;width:{a.width * k:.2f}mm" src="{uri(a, 8)}">')(Image.open(f'deaths/{n}.png').convert('RGBA'))
logo = Image.open('../firmware/art/new/title/title_user.png').convert('RGBA')
font = base64.b64encode(open(os.path.expanduser('~/.cache/kingyo-fonts/Huninn-Regular.ttf'), 'rb').read()).decode()
html = f'''<!doctype html><html lang="zh-Hant-TW"><meta charset="utf-8"><style>
@font-face {{ font-family: H; src: url(data:font/ttf;base64,{font}); }}
@page {{ size: {W}mm {H}mm; margin: 0; }} * {{ box-sizing: border-box; margin: 0; }} html {{ background: #e9a566; }}
body {{ width: {W + 1}mm; height: {H + 1}mm; position: relative; overflow: hidden; font-family: H; color: #2a1408; text-shadow: .035em 0 0 #2a1408; print-color-adjust: exact; }}
img {{ display: block; image-rendering: pixelated; }} .a {{ position: absolute; }}
.t {{ left: 3mm; width: 148mm; text-align: center; line-height: 1; white-space: nowrap; }}
.btn {{ top: 121mm; width: 24mm; height: 24mm; border-radius: 50%; border: 1.3mm solid #2a1408; }}
.w {{ top: 148mm; width: 36mm; text-align: center; font-size: 7.8mm; line-height: 1; white-space: nowrap; }}
.qr {{ left: 118mm; top: 176mm; width: 28mm; background: #fff8e8; border: .9mm solid #2a1408; padding: 1.4mm 1.4mm 1.6mm; text-align: center; font-size: 4.2mm; line-height: 1; }} .qr img {{ width: 100%; margin-bottom: 1mm; }}
</style><body><img class="a" style="left:{3 - 4 * D}mm;top:-1mm;width:{168 * D}mm" src="{uri(bg, 10)}">
<img class="a" style="left:{77 - 32}mm;top:7mm;width:64mm" src="{uri(logo, 6)}">
<div class="a t" style="top:60mm;font-size:11.8mm">牠想要什麼，就按什麼</div>
{body}
<div class="a t" style="top:163.5mm;font-size:7.4mm">照顧方式不同，死法也不同（共 40 種）</div>
{dead('moss', 9, 186)}{dead('frozen', 36, 182.5)}{dead('skeleton', 63, 189)}{dead('charred', 90, 184)}
{f'<div class="a qr"><img src="{file("qr.png")}">用手機玩</div>' if QR else dead('golden', 118, 184)}'''
open('/tmp/kingyo_howto.html', 'w', encoding='utf-8').write(html)
subprocess.run(['node', '-e', f'''const {{chromium}}=require('playwright');(async()=>{{const b=await chromium.launch();const p=await b.newPage();await p.goto('file:///tmp/kingyo_howto.html');await p.evaluate(()=>document.fonts.ready);
console.log('はみ出し',await p.evaluate(()=>[...document.querySelectorAll('.t,.w,.qr')].filter(e=>e.scrollWidth>e.clientWidth+1).length));
await p.pdf({{path:'howto_A5.pdf',width:'{W}mm',height:'{H}mm',printBackground:true,pageRanges:'1'}});await b.close()}})()'''], check=True)
from pypdf import PdfReader, PdfWriter
from pypdf.generic import RectangleObject
MM = 72 / 25.4; w = PdfWriter(clone_from=PdfReader('howto_A5.pdf')); p = w.pages[0]; h = float(p.mediabox.height)
p.bleedbox = RectangleObject((0, h - H * MM, W * MM, h)); p.trimbox = RectangleObject((3 * MM, h - 213 * MM, 151 * MM, h - 3 * MM))
w.add_metadata({'/Title': 'Bye Bye Goldfish how to play A5'}); w.write('howto_A5.pdf')
subprocess.run(['pdftoppm', '-r', '200', '-png', '-singlefile', 'howto_A5.pdf', '/tmp/kingyo_howto'], check=True)
im = Image.open('/tmp/kingyo_howto.png'); k = im.width / W; im.crop([round(v * k) for v in (3, 3, 151, 213)]).save('preview_howto.png')
