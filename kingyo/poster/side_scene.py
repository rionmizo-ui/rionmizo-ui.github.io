"""横のポスターの絵：1 つの水槽で、いろいろな金魚が死んでいる瞬間（ユーザーの希望 2026-12-28「カードじゃなくて、死んでる時を貼る感じ」）。306×430 ドット、1 ドット 1.4mm
deaths/*.png はゲームの死ぬ場面をそのまま動かして、背景を抜いたもの（描き足しなし）。場所は下の表の数字を変えれば動く"""
from PIL import Image
W, H, ADDW, ADDS = 306, 430, 162, 28   # ADDW：水を足す行、ADDS：砂を足す行
PLACE = [   # 奥から手前の順。名前, x, y（左上）
    ('abducted', 246, 128), ('sucked', 168, 0), ('netted', 212, -26), ('cat', 7, 172), ('kicked', 128, 142),
    ('burnt', 64, 122), ('sushi', 62, 180), ('floataway', 206, 116), ('poison', 118, 256), ('split', 236, 250),
    ('possessed', 176, 254), ('nowake', 128, 314), ('bug', 186, 304), ('shock', 246, 302),
    ('catfish', 180, 342), ('moss', 9, 374), ('frozen', 72, 376), ('squashed', 124, 394), ('skeleton', 249, 398)]
def scene(tank, logo):
    g = Image.new('RGB', (W, 240)); g.paste(tank, (0, 0)); g.paste(tank.transpose(Image.FLIP_LEFT_RIGHT).crop((0, 0, W - 160, 240)), (160, 0))
    o = Image.new('RGB', (W, H)); o.paste(g.crop((0, 0, W, 62)), (0, 0))
    for y in range(ADDW): o.paste(g.crop((0, 60, W, 61)), (0, 62 + y))
    o.paste(g.crop((0, 62, W, 240)), (0, 62 + ADDW))
    for y in range(240 + ADDW, H): o.paste(g.crop((0, 226 + (y * 5) % 9, W, 227 + (y * 5) % 9)), (0, y))
    sand = o.copy(); SY = 219 + ADDW   # 猫は砂の後ろ
    for n, x, y in PLACE:
        a = Image.open(f'deaths/{n}.png').convert('RGBA')
        if n in ('cat',):   # 腕は、上のはしから出ているように、同じ行をのばす
            for yy in range(y): r = a.crop((0, 2, a.width, 3)); o.paste(r, (x, yy), r)
        o.paste(a, (x, y), a)
        if n == 'cat':
            for yy in range(SY - 6, H):
                for xx in range(x, x + a.width):
                    r, gg, b = sand.getpixel((xx, yy))
                    if r > gg > b and r > 120: o.putpixel((xx, yy), (r, gg, b))
    o.paste(logo, (20, 14), logo); return o
if __name__ == '__main__':
    import sys
    t = Image.open(sys.argv[1]).convert('RGB'); im = scene(t, Image.open('../firmware/art/new/title/title_user.png').convert('RGBA'))
    im.resize((W * 4, H * 4), 0).save(sys.argv[2])
