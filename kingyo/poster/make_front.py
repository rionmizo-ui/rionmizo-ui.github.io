#!/usr/bin/env python3
"""正面のポスターの見本を作る（kingyo/poster で python3 make_front.py）。要るもの：clang++、Pillow
出力：front_A2.png（42×59.4cm）、front_full.png（60×100cm）、front_mock.png（台に貼った見本。1cm = 8 ドット）"""
import os, subprocess, tempfile, glob
from concurrent.futures import ThreadPoolExecutor
from PIL import Image, ImageDraw
os.chdir(os.path.dirname(os.path.abspath(__file__)))
with tempfile.TemporaryDirectory() as d:
    src = [f for f in glob.glob('../firmware/src/*.cpp') if not f.endswith('main.cpp')]
    objs = [f'{d}/{i}.o' for i in range(len(src) + 1)]
    cc = lambda a: subprocess.run(['clang++', '-std=c++20', '-O1', '-DCANVAS_RGB888', '-c', a[0], '-o', a[1]], check=True)
    with ThreadPoolExecutor(max(1, (os.cpu_count() or 2) - 1)) as ex: list(ex.map(cc, zip(['front_dump.cpp', *src], objs)))
    subprocess.run(['clang++', '-o', d + '/f', *objs], check=True)
    im = Image.frombytes('RGB', (160, 240), subprocess.run([d + '/f'], check=True, capture_output=True).stdout)
a2 = im.crop((0, 14, 160, 240))                        # 上の空を 14 行けずる：160×226 ＝ A2 の縦横比
full = Image.new('RGB', (160, 267), im.getpixel((0, 0)))  # 上の空を 27 行のばす：160×267 ＝ 60×100
full.paste(im, (0, 27))
N = Image.NEAREST
a2.resize((160 * 8, 226 * 8), N).save('front_A2.png'); full.resize((160 * 8, 267 * 8), N).save('front_full.png')
S = 8; M = Image.new('RGB', (1500, 1130), '#e9e6e1'); D = ImageDraw.Draw(M)
D.rectangle((0, 1000, 1500, 1130), fill='#cbc6bd')
for x, art, (w, h), top in ((160, a2, (42, 59.4), 10), (860, full, (60, 100), 0)):
    y = 230
    D.rectangle((x, y, x + 60 * S, y + 100 * S), fill='white', outline='#777', width=2)
    p = art.resize((round(w * S), round(h * S)), N); M.paste(p, (x + round((60 - w) / 2 * S), y + top * S))
    D.rectangle((x, y, x + 60 * S, y + 100 * S), outline='#777', width=2)
    D.rounded_rectangle((x + 200, y - 17 * S, x + 280, y), 12, fill='#f0862e', outline='#2a1408', width=3)
M.save('front_mock.png')
