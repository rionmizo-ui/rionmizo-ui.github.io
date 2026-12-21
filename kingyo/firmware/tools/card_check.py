#!/usr/bin/env python3
# card_check.py — 死因カード（<id>_card_orange.png）が「K#10 を見て分かった注意」を守っているかを数える
#   python3 tools/card_check.py                 （kingyo/firmware で実行。全部のカード）
#   python3 tools/card_check.py flat sushi      （id を指定）
# 見る所：
#   dots   … 体の中の点々。上下左右の 4 つとも体の色に囲まれた縁の色 #3c1e14 の数（0 にする）
#   margin … 体（体の 4 色）の外接矩形と、カードのふちとのすき間の一番せまい所（3 以上にする）
#   ratio  … 体の高さ ÷ カードの高さ（0.55 くらいまで）
# どれかが外れたら NG と出る。最後の行は NG の数。
import glob, os, sys
from PIL import Image

BODY = {(0xdc, 0x64, 0x19), (0xf5, 0x82, 0x1e), (0xff, 0xaf, 0x5a), (0xff, 0xcd, 0xa0)}
EDGE = (0x3c, 0x1e, 0x14)
CARD = os.path.join('art', 'new', 'card')
MIN_MARGIN = 3
MAX_RATIO = 0.80  # X#17: ゲームの金魚を 2 倍で貼るので 0.80 まで
NO_MARGIN = ('46',)  # 巨大化は画面いっぱいでよい


def check(path):
    im = Image.open(path).convert('RGB')
    W, H = im.size
    px = im.load()
    dots = 0
    xs, ys = [], []
    for y in range(H):
        for x in range(W):
            c = px[x, y]
            if c in BODY:
                xs.append(x)
                ys.append(y)
            elif c == EDGE and 0 < x < W - 1 and 0 < y < H - 1 and all(
                    px[x + dx, y + dy] in BODY for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1))):
                dots += 1
    if not xs:
        return None
    x0, x1, y0, y1 = min(xs), max(xs), min(ys), max(ys)
    margin = min(x0, y0, W - 1 - x1, H - 1 - y1)
    ratio = (y1 - y0 + 1) / H
    return dots, margin, ratio, (x0, y0, x1, y1)


def main():
    if len(sys.argv) > 1:
        paths = [os.path.join(CARD, '%s_card_orange.png' % i) for i in sys.argv[1:]]
    else:
        paths = sorted(glob.glob(os.path.join(CARD, '*_card_orange.png')))
    ng = 0
    print('%-12s %5s %6s %6s  %-16s %s' % ('id', 'dots', 'margin', 'ratio', 'bbox', 'result'))
    for p in paths:
        cid = os.path.basename(p).replace('_card_orange.png', '')
        if not os.path.exists(p):
            print('%-12s (no file)' % cid)
            continue
        r = check(p)
        if r is None:
            print('%-12s (no body color)' % cid)
            ng += 1
            continue
        dots, margin, ratio, bb = r
        bad = []
        if dots > 0:
            bad.append('dots')
        if margin < MIN_MARGIN and not cid.startswith(NO_MARGIN):
            bad.append('margin')
        if ratio > MAX_RATIO:
            bad.append('ratio')
        if bad:
            ng += 1
        print('%-12s %5d %6d %6.2f  %-16s %s' % (cid, dots, margin, ratio, '%d,%d-%d,%d' % bb,
                                              'NG ' + ','.join(bad) if bad else 'OK'))
    print('NG %d / %d' % (ng, len(paths)))


if __name__ == '__main__':
    main()
