#!/usr/bin/env python3
"""台（60×60×100cm）の側面に貼る A2 のポスターを作る（kingyo/poster で python3 make_posters.py）
出力：front_A2.pdf（正面・タイトルの絵）、side_A2.pdf（横・説明と QR）。どちらも 42.6×60cm ＝ A2 ＋ まわり 3mm の塗り足し。preview_*.png は切った後の見え方
要るもの：clang++、Pillow、node の playwright、poppler、pip の pypdf。字体は firmware/web/make_ui_font.py か tools/make_zh_font.py を先に 1 回動かすと ~/.cache/kingyo-fonts に入る"""
import base64, glob, io, os, subprocess, tempfile
from concurrent.futures import ThreadPoolExecutor
from PIL import Image
os.chdir(os.path.dirname(os.path.abspath(__file__)))
with tempfile.TemporaryDirectory() as d:
    src = ['front_dump.cpp'] + [f for f in glob.glob('../firmware/src/*.cpp') if not f.endswith('main.cpp')]
    objs = [f'{d}/{i}.o' for i in range(len(src))]
    cc = lambda a: subprocess.run(['clang++', '-std=c++20', '-O1', '-DCANVAS_RGB888', '-c', a[0], '-o', a[1]], check=True)
    with ThreadPoolExecutor(max(1, (os.cpu_count() or 2) - 1)) as ex: list(ex.map(cc, zip(src, objs)))
    subprocess.run(['clang++', '-o', d + '/f', *objs], check=True)
    get = lambda *a: Image.frombytes('RGB', (160, 240), subprocess.run([d + '/f', *a], check=True, capture_output=True).stdout)
    title, tank, icon = get(), get('tank'), get('icon')
def uri(im, k):   # ドットのまま大きくしておく（印刷でぼやけない）
    b = io.BytesIO(); im.resize((im.width * k, im.height * k), 0).save(b, 'PNG', optimize=True); return 'data:image/png;base64,' + base64.b64encode(b.getvalue()).decode()
def sheet(im):   # 上の空を 8 行、下の砂を 4 行けずり、まわりに 2 ドット足す（塗り足し）
    im = im.crop((0, 8, 160, 236)); o = Image.new('RGB', (164, 230)); o.paste(im, (2, 0))
    for x, s in ((0, 2), (1, 2), (162, 161), (163, 161)): o.paste(o.crop((s, 0, s + 1, 230)), (x, 0))
    for y in (228, 229): o.paste(o.crop((0, y - 8, 164, y - 7)), (0, y))
    return o
DOT = 420 / 160
bg = lambda im: f'<img class="bg" src="{uri(sheet(im), 16)}">'
logo = '../firmware/art/new/title/title_user.png'
font = base64.b64encode(open(os.path.expanduser('~/.cache/kingyo-fonts/Huninn-Regular.ttf'), 'rb').read()).decode()
CSS = f'''<!doctype html><html lang="zh-Hant-TW"><meta charset="utf-8"><style>
@font-face {{ font-family: H; src: url(data:font/ttf;base64,{font}); }}
@page {{ size: 426mm 600mm; margin: 0; }} * {{ box-sizing: border-box; margin: 0; }}
html {{ background: #e9a566; }} body {{ width: 427mm; height: 601mm; position: relative; overflow: hidden; font-family: H; color: #2a1408; text-shadow: .035em 0 0 #2a1408; print-color-adjust: exact; }}
img {{ display: block; image-rendering: pixelated; }}
.bg {{ position: absolute; left: {3 - 2 * DOT}mm; top: {3 - 2 * DOT}mm; width: {164 * DOT}mm; }}
.a {{ position: absolute; }} .box {{ background: #fff8e8; border: 2.6mm solid #2a1408; }}
h2 {{ font-size: 15mm; font-weight: 400; line-height: 1; }}
</style><body>'''
from side_scene import scene
side = CSS + f'''<img style="position:absolute;left:-1.2mm;top:-1mm;width:428.4mm" src="{uri(scene(tank, Image.open(logo).convert('RGBA')), 12)}">
<div class="a box" style="left:309mm;top:22mm;width:97mm;padding:3mm 3mm 4mm;text-align:center"><img src="data:image/png;base64,{base64.b64encode(open('qr.png', 'rb').read()).decode()}" style="width:100%"><div style="font-size:13mm;line-height:1.15">用手機玩</div></div>
'''
for n, h in (('front', CSS + bg(title)), ('side', side)): open(f'/tmp/kingyo_{n}.html', 'w', encoding='utf-8').write(h)
js = '''const {chromium}=require('playwright');(async()=>{const b=await chromium.launch();await Promise.all(['front','side'].map(async n=>{const p=await b.newPage({viewport:{width:1610,height:2268}});await p.goto('file:///tmp/kingyo_'+n+'.html');await p.evaluate(()=>document.fonts.ready);
const o=await p.evaluate(()=>[...document.querySelectorAll('.box')].filter(e=>e.scrollWidth>e.clientWidth+1||e.scrollHeight>e.clientHeight+1).length);console.log(n,'はみ出し',o);
await p.pdf({path:n+'_A2.pdf',width:'426mm',height:'600mm',printBackground:true,pageRanges:'1'})}));await b.close()})()'''
subprocess.run(['node', '-e', js], check=True)
from pypdf import PdfReader, PdfWriter
from pypdf.generic import RectangleObject
MM = 72 / 25.4
for n in ('front', 'side'):   # 仕上がり（切る位置）A2 と、塗り足し 3mm を PDF に書く
    w = PdfWriter(clone_from=PdfReader(f'{n}_A2.pdf')); p = w.pages[0]; H = float(p.mediabox.height)
    p.bleedbox = RectangleObject((0, H - 600 * MM, 426 * MM, H)); p.trimbox = RectangleObject((3 * MM, H - 597 * MM, 423 * MM, H - 3 * MM))
    w.add_metadata({'/Title': f'Bye Bye Goldfish poster A2 ({n})'}); w.write(f'{n}_A2.pdf')
for n in ('front', 'side'):
    subprocess.run(['pdftoppm', '-r', '72', '-png', '-singlefile', f'{n}_A2.pdf', f'/tmp/kingyo_{n}'], check=True)
    im = Image.open(f'/tmp/kingyo_{n}.png'); k = im.width / 426; im.crop([round(v * k) for v in (3, 3, 423, 597)]).save(f'preview_{n}.png')
S = 8; M = Image.new('RGB', (1180, 960), '#e9e6e1')
for i, n in enumerate(('front', 'side')):
    x = 70 + i * 560; M.paste('white', (x, 130, x + 480, 930)); M.paste(Image.open(f'preview_{n}.png').convert('RGB').resize((336, 475)), (x + 72, 210))
M.save('preview_mock.png')
