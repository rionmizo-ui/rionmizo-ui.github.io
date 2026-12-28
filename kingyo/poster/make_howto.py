#!/usr/bin/env python3
"""台の上に置く A5（横向き）の遊び方を作る（kingyo/poster で python3 make_howto.py）。出力：howto_A5.pdf（216×154mm ＝ A5 ＋ まわり 3mm の塗り足し）、preview_howto.png（切った後）
中身はゲームの中の「遊び方」2 ページそのもの（howto_dump.cpp がゲームの drawHelp を動かす）。紙に要らない所（下のボタンの札、2 ページ目の見出し）だけ外す。要るものは make_posters.py と同じ"""
import base64, glob, html as H_, io, os, subprocess, tempfile
from concurrent.futures import ThreadPoolExecutor
from PIL import Image
os.chdir(os.path.dirname(os.path.abspath(__file__)))
with tempfile.TemporaryDirectory() as d:
    lib = [f for f in glob.glob('../firmware/src/*.cpp') if not f.endswith('main.cpp')]; src = ['howto_dump.cpp', 'front_dump.cpp'] + lib
    objs = [f'{d}/{i}.o' for i in range(len(src))]
    cc = lambda a: subprocess.run(['clang++', '-std=c++20', '-O1', '-w', '-DCANVAS_RGB888', '-c', a[0], '-o', a[1]], check=True)
    with ThreadPoolExecutor(max(1, (os.cpu_count() or 2) - 1)) as ex: list(ex.map(cc, zip(src, objs)))
    for k, n in enumerate(('h', 'f')): subprocess.run(['clang++', '-o', f'{d}/{n}', objs[k], *objs[2:]], check=True)
    text = [l.split('\t') for l in subprocess.run([d + '/h', d], check=True, capture_output=True, text=True).stdout.splitlines()]
    page = [Image.open(f'{d}/p{i}.ppm').convert('RGB') for i in (0, 1)]
    tank = Image.frombytes('RGB', (160, 240), subprocess.run([d + '/f', 'tank'], check=True, capture_output=True).stdout)
def uri(im, k):
    b = io.BytesIO(); im.resize((im.width * k, im.height * k), 0).save(b, 'PNG', optimize=True); return 'data:image/png;base64,' + base64.b64encode(b.getvalue()).decode()
W, H, D = 216, 154, .66   # 紙（mm）と、ゲームの 1 ドット（mm）
for x in range(160):   # 札のすき間に水草の切れはしが見えないように、草と石のない所（x 52〜103）を折り返す
    if not 52 <= x < 104: k = (x - 52) % 104; k = k if k < 52 else 103 - k; tank.paste(tank.crop((52 + k, 44, 53 + k, 240)), (x, 44))
bg = Image.new('RGB', (330, 236))
for x in range(330): k = (x - 5) % 320; k = k if k < 160 else 319 - k; bg.paste(tank.crop((k, 2, k + 1, 238)), (x, 0))
PX, TOP, BOT = [3 + 4.8, 3 + 210 - 4.8 - 148 * D], [8, 33], 205   # 札の左（mm）、使う行の始まり、終わり
PB = 3 + 148 - 7.4   # 札の下の端（mm）
body = ''
def panel(p):   # 札を切り出し、ふちをつけ直す。角の 1 ドットは透明
    a = Image.new('RGBA', (148, BOT - TOP[p] + 2)); a.paste(page[p].crop((6, TOP[p], 154, BOT)), (0, 1 if p else 0))
    edge = page[p].crop((6, 8, 154, 9)); h = a.height
    a.paste(edge, (0, 0)); a.paste(edge, (0, h - 1))
    if p == 0: a.paste(a.crop((0, h - 3, 148, h - 2)), (0, h - 2))
    for x in (0, 147):
        for y in (0, h - 1): a.putpixel((x, y), (0, 0, 0, 0))
    return a
for p in (0, 1):
    a = panel(p); y0 = PB - a.height * D
    body += f'<img class="a" style="left:{PX[p]:.2f}mm;top:{y0:.2f}mm;width:{148 * D:.2f}mm" src="{uri(a, 10)}">'
    for pg, mid, x, y, f, col, t in text:
        x, y, f = float(x), float(y), float(f)
        if int(pg) != p or y > 200 or (p and y < 33): continue
        X, Y = PX[p] + (x - 6) * D, y0 + (y - TOP[p] + p) * D
        body += f'<div class="a x" style="left:{X:.2f}mm;top:{Y:.2f}mm;font-size:{f * D:.2f}mm;color:#{col}{";transform:translateX(-50%)" if mid == "1" else ""}">{H_.escape(t)}</div>'
im = lambda f, x, y, k: (lambda a: f'<img class="a" style="left:{x}mm;top:{y - a.height * k:.2f}mm;width:{a.width * k:.2f}mm" src="{uri(a, 8)}">')(Image.open(f).convert('RGBA'))
R, L = PB - (BOT - 33 + 2) * D - 1.2, PX[1]   # 右の札の上のすき間に、題名と死んだ金魚
body += im('../firmware/art/new/title/title_user.png', L + 1, R, .205) + im('deaths/frozen.png', L + 35, R, .38) + im('deaths/skeleton.png', L + 56, R, .38) + im('deaths/charred.png', L + 79, R, .38)
font = base64.b64encode(open(os.path.expanduser('~/.cache/kingyo-fonts/Huninn-Regular.ttf'), 'rb').read()).decode()
open('/tmp/kingyo_howto.html', 'w', encoding='utf-8').write(f'''<!doctype html><html lang="zh-Hant-TW"><meta charset="utf-8"><style>
@font-face {{ font-family: H; src: url(data:font/ttf;base64,{font}); }}
@page {{ size: {W}mm {H}mm; margin: 0; }} * {{ box-sizing: border-box; margin: 0; }} html {{ background: #e9a566; }}
body {{ width: {W + 1}mm; height: {H + 1}mm; position: relative; overflow: hidden; font-family: H; print-color-adjust: exact; }}
img {{ display: block; image-rendering: pixelated; }} .a {{ position: absolute; }} .x {{ line-height: 1; white-space: nowrap; text-shadow: .03em 0 0 currentColor; }}
</style><body><img class="a" style="left:-.4mm;top:-.5mm;width:{330 * D}mm" src="{uri(bg, 10)}">{body}''')
subprocess.run(['node', '-e', f'''const {{chromium}}=require('playwright');(async()=>{{const b=await chromium.launch();const p=await b.newPage();await p.goto('file:///tmp/kingyo_howto.html');await p.evaluate(()=>document.fonts.ready);
await p.pdf({{path:'howto_A5.pdf',width:'{W}mm',height:'{H}mm',printBackground:true,pageRanges:'1'}});await b.close()}})()'''], check=True)
from pypdf import PdfReader, PdfWriter
from pypdf.generic import RectangleObject
MM = 72 / 25.4; w = PdfWriter(clone_from=PdfReader('howto_A5.pdf')); p = w.pages[0]; h = float(p.mediabox.height)
p.bleedbox = RectangleObject((0, h - H * MM, W * MM, h)); p.trimbox = RectangleObject((3 * MM, h - (H - 3) * MM, (W - 3) * MM, h - 3 * MM))
w.add_metadata({'/Title': 'Bye Bye Goldfish how to play A5'}); w.write('howto_A5.pdf')
subprocess.run(['pdftoppm', '-r', '200', '-png', '-singlefile', 'howto_A5.pdf', '/tmp/kingyo_howto'], check=True)
im = Image.open('/tmp/kingyo_howto.png'); k = im.width / W; im.crop([round(v * k) for v in (3, 3, W - 3, H - 3)]).save('preview_howto.png')
