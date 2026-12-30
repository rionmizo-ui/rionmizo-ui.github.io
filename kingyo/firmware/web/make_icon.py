# make_icon.py — ホーム画面に追加した時のアイコン。前からある金魚の絵（art/ref_gpt/style_ref_goldfish.png）を 64×64 のドットにして置くだけ
# 決定は a（水色の地に顔の大写し）。公開用は make_site.py がここを呼んで作る
# 使い方（このフォルダで）： python3 make_icon.py 案の名前(a/b/c) 出す先のフォルダ
import os, sys
from PIL import Image, ImageDraw, ImageOps
G = 64; INK, WATER, LIGHT, YELLOW, CREAM = '#2a1408', '#5dcdb7', '#8fe3d1', '#ffd23a', '#fff8e8'
PAL = [(42, 20, 8), (245, 130, 30), (255, 205, 160), (230, 60, 40), (255, 255, 255)]; SRC = [(12, 3, 3), (255, 138, 25), (255, 197, 155), (252, 52, 25), (255, 255, 255)]

def fish(x0, w, flip):   # x0＝元の絵での左はし（50＝正面を見る、770＝見上げる）。横 w マスのドットにする
    a = Image.open(os.path.join(os.path.dirname(os.path.abspath(__file__)), '../art/ref_gpt/style_ref_goldfish.png')).convert('RGB').crop((x0, 55, x0 + 300, 335)); W, H = a.size
    k = Image.new('L', a.size); k.putdata([min(range(5), key=lambda i: sum((u - v) ** 2 for u, v in zip(p, SRC[i]))) for p in a.getdata()])
    for c in ((0, 0), (W - 1, H - 1)):
        if k.getpixel(c) != 9: ImageDraw.floodfill(k, c, 9)
    m = k.point(lambda v: 0 if v == 9 else 255); ImageDraw.floodfill(m, (150, 80), 128); m = m.point(lambda v: 255 if v == 128 else 0)
    k = Image.composite(k, Image.new('L', a.size, 9), m).crop(m.getbbox()); k = ImageOps.mirror(k) if flip else k
    h = round(w * k.height / k.width); L = {v: k.point(lambda q, v=v: 255 if q == v else 0).resize((w, h), Image.BOX).load() for v in (0, 1, 2, 3, 4, 9)}
    g = {(x, y): max(L, key=lambda n: L[n][x, y] * (1.15 if n == 0 else 1)) for x in range(w) for y in range(h)}
    while True:   # 黒いふちの外に残った色をけずる
        bad = [(x, y) for (x, y), v in g.items() if v not in (0, 9) and any(g.get((x + i, y + j), 9) == 9 for i, j in ((1, 0), (-1, 0), (0, 1), (0, -1)))]
        if not bad: break
        for c in bad: g[c] = 0 if any(g.get((c[0] + i, c[1] + j)) == 1 for i, j in ((1, 0), (-1, 0), (0, 1), (0, -1))) and g[c] != 1 else 9 if g[c] == 4 else 0
    o = Image.new('RGBA', (w, h))
    for c, v in g.items():
        if v != 9: o.putpixel(c, PAL[v] + (255,))
    return o

def icon(kind):
    im = Image.new('RGBA', (G, G), WATER if kind != 'c' else CREAM); d = ImageDraw.Draw(im)
    if kind == 'a': f = fish(50, 84, False); im.alpha_composite(f, (3, 1)) if f.height < G else im.paste(f, (3, -4), f)   # 顔の大写し
    if kind == 'b': d.rectangle([0, 0, G, G], fill=YELLOW); f = fish(50, 52, False); im.paste(f, ((G - f.width) // 2, (G - f.height) // 2), f)   # 全身
    if kind == 'c':   # QR の紙と同じ、水から顔を出して見上げる金魚
        f = fish(770, 76, True); im.paste(f, (57 - f.width, 2), f)
        for x in range(G):
            y = 51 + (0, 0, 1, 1, 1, 0, 0, 0)[x // 2 % 8]; d.line((x, y, x, G), WATER); d.point((x, y), INK); d.point((x, y + 1), '#e6fff7'); d.line((x, y + 2, x, y + 3), LIGHT)
    return im.convert('RGB')

def save(kind, out):
    im = icon(kind)
    for z in (512, 192): im.resize((z, z), 0).save(f'{out}/icon-{z}.png', optimize=True)   # Android
    im.resize((1024, 1024), 0).resize((180, 180), Image.LANCZOS).save(f'{out}/icon-180.png', optimize=True)   # iPhone・iPad

if __name__ == '__main__': save(sys.argv[1], sys.argv[2])
