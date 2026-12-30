"""横のポスターの絵：1 つの水槽で、いろいろな金魚が死んでいる瞬間（ユーザーの希望 2026-12-28「カードじゃなくて、死んでる時を貼る感じ」）。306×430 ドット、1 ドット 1.4mm
deaths/*.png はゲームの死ぬ場面をそのまま動かして、背景を抜いたもの（描き足しなし）。場所は下の表の数字を変えれば動く"""
from PIL import Image
W, H, ADDW, ADDS = 306, 430, 162, 28   # ADDW：水を足す行、ADDS：砂を足す行
# 並べ方：水面＝腹を上にして浮いた死体、水の中＝今まさに死ぬところ、砂の上＝沈んだ死体の山。後ろから手前の順。名前, x, y（左上）
PLACE = [
    ('poison', 98, 8), ('instant', 146, 22), ('split', 192, 16), ('flower', 250, 8),
    ('sucked', 53, 0), ('abducted', 244, 70), ('cat', 7, 172), ('netted', 226, 136),
    ('burnt', 60, 146), ('shock', 66, 204), ('kicked', 122, 170),
    ('possessed', 238, 260), ('bug', 124, 288), ('nowake', 176, 272),
    ('overeat', 208, 312), ('frog', 122, 330), ('stone', 82, 346),
    ('moss', 9, 382), ('frozen', 62, 378), ('catfish', 178, 371), ('charred', 110, 380), ('skeleton', 136, 403)]
KEEP = ('frozen', 'netted', 'abducted', 'sucked', 'cat')   # ふちの緑も絵のうち
def peel(a):   # ゲームが水の色と混ぜた、外がわの緑のふちを取る（外から順にはがす）
    p = a.load(); w, h = a.size
    teal = lambda q: q[3] and q[1] > q[0] + 14 and q[2] > q[0] + 14 and sum(q[:3]) < 300
    for _ in range(4):
        out = [(x, y) for y in range(h) for x in range(w) if teal(p[x, y]) and any(not (0 <= x + i < w and 0 <= y + j < h) or p[x + i, y + j][3] == 0 for i, j in ((1, 0), (-1, 0), (0, 1), (0, -1)))]
        if not out: break
        for q in out: p[q] = (0, 0, 0, 0)
    return a
def scene(tank, logo):
    g = Image.new('RGB', (W, 240)); g.paste(tank, (0, 0)); g.paste(tank.transpose(Image.FLIP_LEFT_RIGHT).crop((0, 0, W - 160, 240)), (160, 0))
    o = Image.new('RGB', (W, H)); o.paste(g.crop((0, 0, W, 62)), (0, 0))
    for y in range(ADDW): o.paste(g.crop((0, 60, W, 61)), (0, 62 + y))
    o.paste(g.crop((0, 62, W, 240)), (0, 62 + ADDW))
    for y in range(240 + ADDW, H): o.paste(g.crop((0, 226 + (y * 5) % 9, W, 227 + (y * 5) % 9)), (0, y))
    sand = o.copy(); SY = 219 + ADDW   # 猫は砂の後ろ
    for n, x, y in PLACE:
        a = Image.open(f'deaths/{n}.png').convert('RGBA')
        if n not in KEEP: a = peel(a)
        if n in ('cat',):   # 腕は、上のはしから出ているように、同じ行をのばす
            for yy in range(y): r = a.crop((0, 2, a.width, 3)); o.paste(r, (x, yy), r)
        o.paste(a, (x, y), a)
        if n == 'cat':
            for yy in range(SY - 6, H):
                for xx in range(x, x + a.width):
                    r, gg, b = sand.getpixel((xx, yy))
                    if r > gg > b and r > 120: o.putpixel((xx, yy), (r, gg, b))
    o.paste(logo, (100, 72), logo); return o
if __name__ == '__main__':
    import sys
    t = Image.open(sys.argv[1]).convert('RGB'); im = scene(t, Image.open('../firmware/art/new/title/title_user.png').convert('RGBA'))
    im.resize((W * 4, H * 4), 0).save(sys.argv[2])
