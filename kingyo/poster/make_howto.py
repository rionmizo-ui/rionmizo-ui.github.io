#!/usr/bin/env python3
"""（使わなくなった前の案。印刷する決定版は make_howto_ideas.py final の howto_A5.pdf）台の上に置く A5（縦）の遊び方を作る（kingyo/poster で python3 make_howto.py）。出力：ideas/howto_screen_A5.pdf（154×216mm ＝ A5 ＋ まわり 3mm の塗り足し）、ideas/howto_screen.png（切った後）
中身はゲームの中の「遊び方」2 ページそのもの（howto_dump.cpp がゲームの drawHelp を動かす）。紙に要らない所（下のボタンの札、2 ページ目の見出し）だけ外し、1 枚の札に並べ直す（置き場所は PART の表）。要るものは make_posters.py と同じ"""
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
W, H, D = 154, 216, .74   # 紙（mm）と、ゲームの 1 ドット（mm）
for x in range(160):   # 札のまわりに水草の切れはしが見えないように、草と石のない所（x 52〜103）を折り返す
    if not 52 <= x < 104: k = (x - 52) % 104; k = k if k < 52 else 103 - k; tank.paste(tank.crop((52 + k, 44, 53 + k, 240)), (x, 44))
bg = Image.new('RGB', (212, 294))
for x in range(212): k = (x - 26) % 320; k = k if k < 160 else 319 - k; c = tank.crop((k, 0, k + 1, 240)); bg.paste(c.crop((0, 0, 1, 170)), (x, 0)); bg.paste(c.crop((0, 100, 1, 170)), (x, 170)); bg.paste(c.crop((0, 186, 1, 240)), (x, 240))
PW, PH = 188, 272   # 札の大きさ（ドット）
ox, oy = (W - PW * D) / 2, (H - PH * D) / 2
INK, CREAM = page[0].getpixel((80, 8)), page[0].getpixel((10, 12))
WHITE = (0xff, 0xfd, 0xf6)
card = Image.new('RGBA', (PW, PH), INK); card.paste(CREAM, (2, 2, PW - 2, PH - 2))   # 外の枠は 2 ドット、角も欠かさない
def box(x, y, w, h, fill=True):   # 黒い枠（角までつなぐ）
    if fill: card.paste(WHITE, (x, y, x + w, y + h))
    for r in ((x, y, x + w, y + 1), (x, y + h - 1, x + w, y + h), (x, y, x + 1, y + h), (x + w - 1, y, x + w, y + h)): card.paste(INK, r)
box(113, 35, 69, 119); box(6, 101, 104, 53); box(6, 242, 176, 26)
# ゲームの画面のどこを、札のどこへ置くか：ページ, 切り出す四角（x0, y0, x1, y1）, 置く所 x, y, 幅（四角い札だけ、のばすか縮める。0＝そのまま）
PART = [(0, (8, 11, 152, 43), 22, 2, 0), (0, (12, 45, 148, 109), 6, 35, 104), (0, (15, 164, 81, 177), 115, 57, 0), (0, (15, 177, 81, 190), 115, 88, 0), (0, (15, 190, 81, 203), 115, 119, 0),
        (0, (13, 113, 114, 163), 8, 102, 0),
        (1, (8, 34, 152, 48), 22, 155, 0), (1, (12, 56, 148, 90), 6, 168, 176), (1, (12, 98, 148, 132), 6, 205, 176),
        (1, (14, 148, 110, 165), 8, 246, 0), (1, (14, 169, 84, 194), 110, 243, 0)]
body = ''
for p, (x0, y0, x1, y1), X, Y, w in PART:
    a = page[p].crop((x0, y0, x1, y1)); a.putdata([WHITE if q == CREAM and Y not in (2, 35, 155, 168, 205) else q for q in a.getdata()]); w = w or a.width; e = 3; cutw = min(w, a.width) - e
    for x in range(cutw, w - e): card.paste(a.crop((a.width - e - 1, 0, a.width - e, a.height)), (X + x, Y))
    card.paste(a.crop((0, 0, cutw, a.height)), (X, Y)); card.paste(a.crop((a.width - e, 0, a.width, a.height)), (X + w - e, Y))
    for t in text:
        pg, mid, x, y, f = int(t[0]), t[1] == '1', *map(float, t[2:5])
        if pg == p and x0 <= x < x1 and y0 - 1 <= y < y1 - 5:
            t.append(1); body += f'<div class="a x" style="left:{ox + (X + x - x0) * D:.2f}mm;top:{oy + (Y + y - y0) * D:.2f}mm;font-size:{f * D:.2f}mm;color:#{t[5]}{";transform:translateX(-50%)" if mid else ""}">{H_.escape(t[6])}</div>'
print('使わない文', [t[6] for t in text if len(t) == 7], '二重', [t[6] for t in text if len(t) > 8])
BOX = [(6, 35 + 16 * i, 104, 15) for i in range(4)] + [(6, y, 176, 34) for y in (168, 205)] + [(113, 35, 69, 119), (6, 101, 104, 53), (6, 242, 176, 26)]
for b in BOX: box(*b, False)   # 絵を置いた後で、枠をもう一度引く（ゲームの札は角が 1 ドット欠けているので、つなぐ）
body = f'<img class="a" style="left:{ox}mm;top:{oy}mm;width:{PW * D}mm" src="{uri(card, 10)}">' + body
font = base64.b64encode(open(os.path.expanduser('~/.cache/kingyo-fonts/Huninn-Regular.ttf'), 'rb').read()).decode()
open('/tmp/kingyo_howto.html', 'w', encoding='utf-8').write(f'''<!doctype html><html lang="zh-Hant-TW"><meta charset="utf-8"><style>
@font-face {{ font-family: H; src: url(data:font/ttf;base64,{font}); }}
@page {{ size: {W}mm {H}mm; margin: 0; }} * {{ box-sizing: border-box; margin: 0; }} html {{ background: #e9a566; overflow: hidden; }}
body {{ width: {W}mm; height: {H}mm; position: relative; overflow: hidden; font-family: H; print-color-adjust: exact; }}
img {{ display: block; image-rendering: pixelated; }} .a {{ position: absolute; }} .x {{ line-height: 1; white-space: nowrap; text-shadow: .03em 0 0 currentColor; }}
</style><body><img class="a" style="left:-1.4mm;top:-.6mm;width:{212 * D}mm" src="{uri(bg, 10)}">{body}''')
subprocess.run(['node', '-e', f'''const {{chromium}}=require('playwright');(async()=>{{const b=await chromium.launch();const p=await b.newPage();await p.goto('file:///tmp/kingyo_howto.html');await p.evaluate(()=>document.fonts.ready);
await p.pdf({{path:'ideas/howto_screen_A5.pdf',width:'{W}mm',height:'{H}mm',printBackground:true,pageRanges:'1'}});await b.close()}})()'''], check=True)
from pypdf import PdfReader, PdfWriter
from pypdf.generic import RectangleObject
MM = 72 / 25.4; w = PdfWriter(clone_from=PdfReader('ideas/howto_screen_A5.pdf')); p = w.pages[0]; h = float(p.mediabox.height)
p.bleedbox = RectangleObject((0, h - H * MM, W * MM, h)); p.trimbox = RectangleObject((3 * MM, h - (H - 3) * MM, (W - 3) * MM, h - 3 * MM))
w.add_metadata({'/Title': 'Bye Bye Goldfish how to play A5'}); w.write('ideas/howto_screen_A5.pdf')
subprocess.run(['pdftoppm', '-r', '200', '-png', '-singlefile', 'ideas/howto_screen_A5.pdf', '/tmp/kingyo_howto'], check=True)
im = Image.open('/tmp/kingyo_howto.png'); k = im.width / W; im.crop([round(v * k) for v in (3, 3, W - 3, H - 3)]).save('ideas/howto_screen.png')
