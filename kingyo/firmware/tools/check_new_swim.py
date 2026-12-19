#!/usr/bin/env python3
"""Codex の泳ぐコマ・ターンの斜めの絵を、組み込む前に確かめる。

使い方（kingyo/firmware で）:
    python3 tools/check_new_swim.py            # 3つの大きさ全部
    python3 tools/check_new_swim.py child32    # 1つだけ

確かめること:
  1. 大きさが見本（art/new/ref/<名前>_idle.png）と同じか
  2. 12色パレットの色だけか（半透明がないか）
  3. 泳ぐ 4 コマ：尾びれの列（fish_sprites.py の NEW_SWIM）より左が見本と 1 ドットも違わないか
  4. 尾びれの列より右で、見本と違う画素の数（0 のコマは動いていない）
  5. ターンの斜め：大きさとパレットだけ
問題がなければ最後に OK、あれば NG と理由を出す（終了コード 1）。
"""
import os
import sys

import numpy as np
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from fish_sprites import NEW_SWIM, PAL, ROOT  # noqa: E402

PALSET = {tuple(c) for c in PAL[1:]}
# 大人は「1ドットも変えない」の決まりより前に描いたもの（K#3）。左側は組み込みで使わないので注意だけにする
LEGACY = {'adult44'}


def load(path):
    im = np.array(Image.open(os.path.join(ROOT, path)).convert('RGBA'))
    bad = []
    g = np.zeros(im.shape[:2], np.int16)
    for y in range(im.shape[0]):
        for x in range(im.shape[1]):
            r, gg, b, a = (int(v) for v in im[y, x])
            if a == 0:
                continue
            if a != 255:
                bad.append((x, y, 'alpha=%d' % a))
                continue
            if (r, gg, b) not in PALSET:
                bad.append((x, y, '#%02x%02x%02x' % (r, gg, b)))
                continue
            g[y, x] = PAL.index((r, gg, b))
    return g, bad


def check(nm, cut):
    errs = []
    ref_path = 'art/new/ref/%s_idle.png' % nm
    swim = ['art/new/swim/%s_swim%d.png' % (nm, i) for i in range(4)]
    turn = 'art/new/turn/%s_turn1.png' % nm
    if not os.path.exists(os.path.join(ROOT, swim[0])):
        print('%s: 絵がまだない（%s）' % (nm, swim[0]))
        return None
    ref, _ = load(ref_path)
    H, W = ref.shape
    print('%s: 見本 %dx%d、尾びれの列 x>=%d' % (nm, W, H, cut))
    for p in swim + [turn]:
        if not os.path.exists(os.path.join(ROOT, p)):
            errs.append('%s がない' % p)
            continue
        g, bad = load(p)
        name = os.path.basename(p)
        if g.shape != ref.shape:
            errs.append('%s の大きさ %dx%d（見本は %dx%d）' % (name, g.shape[1], g.shape[0], W, H))
            continue
        if bad:
            errs.append('%s にパレット外の画素 %d 個（例 %s）' % (name, len(bad), bad[:3]))
        if p == turn:
            print('  %s: 大きさ・色 OK' % name)
            continue
        diff = g != ref
        left = int(diff[:, :cut].sum())
        right = int(diff[:, cut:].sum())
        cols = np.where(diff.any(axis=0))[0]
        first = int(cols.min()) if len(cols) else None
        print('  %s: 尾びれより左の違い %d、右の違い %d、違いが始まる列 %s' % (name, left, right, first))
        if left and nm in LEGACY:
            print('    （注意）%s は決まりより前の絵なので左側の違いは見のがす。組み込みでは尾びれの列から右だけ使う' % nm)
        elif left:
            ys, xs = np.where(diff[:, :cut])
            errs.append('%s が尾びれより左で見本と %d ドット違う（例 %s）'
                        % (name, left, list(zip(xs.tolist(), ys.tolist()))[:5]))
    return errs


def main():
    want = sys.argv[1:]
    allerr = []
    for st, (nm, cut) in sorted(NEW_SWIM.items()):
        if want and nm not in want:
            continue
        e = check(nm, cut)
        if e:
            allerr += ['%s: %s' % (nm, x) for x in e]
    if allerr:
        print('NG')
        for x in allerr:
            print('  - ' + x)
        sys.exit(1)
    print('OK')


if __name__ == '__main__':
    main()
