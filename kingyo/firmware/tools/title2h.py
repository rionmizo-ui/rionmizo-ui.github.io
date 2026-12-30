#!/usr/bin/env python3
"""ユーザーの題名の絵（art/incoming/user_title/title.png）を、ゲームの大きさのドット絵にして src/title_data.h にする。

使い方（kingyo/firmware で）:  python3 tools/title2h.py [横幅。ふつうは 132]
- 色は 4 つ（黒・水色・オレンジ・白）と透明だけにそろえる。1 ドットごとに、元の絵でいちばん広い色を選ぶ
- 確認用の絵：art/new/title/title_user.png
"""
import os
import sys

import numpy as np
from PIL import Image

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
PAL = [(0x10, 0x10, 0x18), (0x72, 0xe6, 0xdc), (0xff, 0x7d, 0x1e), (0xff, 0xff, 0xff)]


def convert(width):
    a = np.array(Image.open(os.path.join(ROOT, 'art', 'incoming', 'user_title', 'title.png')).convert('RGBA')).astype(float)
    on = a[..., 3] > 128
    ys, xs = np.where(on)
    # まわりの細かいごみで枠が広がらないよう、少ししか点のない行と列は数えない
    r = np.where(on.sum(1) > 20)[0]; c = np.where(on.sum(0) > 20)[0]
    a = a[r[0]:r[-1] + 1, c[0]:c[-1] + 1]; on = on[r[0]:r[-1] + 1, c[0]:c[-1] + 1]
    near = np.argmin(np.stack([((a[..., :3] - p) ** 2).sum(-1) for p in PAL]), 0) + 1
    near[~on] = 0
    height = round(near.shape[0] * width / near.shape[1])
    share = [np.array(Image.fromarray((near == k).astype(np.float32), 'F').resize((width, height), Image.BOX)) for k in range(5)]
    q = np.argmax(np.stack(share), 0)
    # 字の中や字と字の間に残った小さい穴（9 ドットまで）は、ふちの黒で埋める
    seen = np.zeros_like(q, bool)
    for y0, x0 in zip(*np.where(q == 0)):
        if seen[y0, x0]:
            continue
        seen[y0, x0] = True; todo = [(y0, x0)]; hole = []; edge = False
        while todo:
            y, x = todo.pop(); hole.append((y, x))
            for v, u in ((y - 1, x), (y + 1, x), (y, x - 1), (y, x + 1)):
                if not (0 <= v < height and 0 <= u < width):
                    edge = True
                elif q[v, u] == 0 and not seen[v, u]:
                    seen[v, u] = True; todo.append((v, u))
        if not edge and len(hole) <= 9:
            for y, x in hole:
                q[y, x] = 1
    return q


def main():
    q = convert(int(sys.argv[1]) if len(sys.argv) > 1 else 132)
    h, w = q.shape
    rgba = np.zeros((h, w, 4), np.uint8)
    for k, p in enumerate(PAL, 1):
        rgba[q == k] = (*p, 255)
    Image.fromarray(rgba).save(os.path.join(ROOT, 'art', 'new', 'title', 'title_user.png'))
    runs = []   # 横に続く同じ色を 1 つにまとめる：x, y, 長さ, 色
    for y in range(h):
        x = 0
        while x < w:
            e = x
            while e < w and q[y, e] == q[y, x]:
                e += 1
            if q[y, x]:
                runs.append((x, y, e - x, q[y, x] - 1))
            x = e
    out = ['// title_data.h — tools/title2h.py が art/incoming/user_title/title.png から作る（手で直さない）',
           '#pragma once', '#include <stdint.h>', 'namespace kingyo {',
           'static const int TITLE_W = %d, TITLE_H = %d, TITLE_RUNS = %d;' % (w, h, len(runs)),
           'static const uint32_t TITLE_PAL[%d] = {%s};' % (len(PAL), ', '.join('0x%02x%02x%02x' % p for p in PAL)),
           'static const uint8_t TITLE_RUN[TITLE_RUNS][4] = {   // x, y, 長さ, 色']
    for i in range(0, len(runs), 12):
        out.append('  ' + ' '.join('{%d,%d,%d,%d},' % r for r in runs[i:i + 12]))
    out += ['};', '}  // namespace kingyo', '']
    open(os.path.join(ROOT, 'src', 'title_data.h'), 'w', encoding='utf-8').write('\n'.join(out))
    print(w, h, len(runs))


if __name__ == '__main__':
    main()
