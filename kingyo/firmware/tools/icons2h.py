#!/usr/bin/env python3
"""art/new/icon/*.png（カードや図鑑の式に使う小さいアイコン）を src/icon_data.h にする。

使い方（kingyo/firmware で）:  python3 tools/icons2h.py
- ファイル名（拡張子なし）がアイコンの名前（例 clock.png → "@clock"）
- 大きさは 12x12 まで。透明（alpha 0）は描かない。半透明は不透明として描く
- まだ絵のないアイコンは、ゲームでは「？」の仮の枠で出る
"""
import glob
import os

from PIL import Image

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
SRC = os.path.join(ROOT, 'art', 'new', 'icon')
OUT = os.path.join(ROOT, 'src', 'icon_data.h')


def main():
    files = sorted(glob.glob(os.path.join(SRC, '*.png')))
    files = [f for f in files if not os.path.basename(f).startswith(('preview', 'ref'))]
    out = ['// icon_data.h — tools/icons2h.py が art/new/icon/*.png から作る（手で直さない）',
           '#pragma once', '#include <stdint.h>', 'namespace kingyo {',
           'struct PngIcon { const char* name; uint8_t w, h; const uint32_t* px; };']
    skip = {'ev_meteor', 'ev_magic'}   # 2026-12-22 になくしたイベント。PNG は残し、本体には入れない
    files = [f for f in files if os.path.splitext(os.path.basename(f))[0] not in skip]
    names = []
    for f in files:
        n = os.path.splitext(os.path.basename(f))[0]
        im = Image.open(f).convert('RGBA')
        w, h = im.size
        assert w <= 12 and h <= 12, '%s は %dx%d（12x12 まで）' % (f, w, h)
        px = ['0x%08x' % ((p[3] << 24 | p[0] << 16 | p[1] << 8 | p[2]) if p[3] else 0) for p in im.getdata()]
        cname = 'ICON_' + ''.join(ch if ch.isalnum() else '_' for ch in n)
        out.append('static const uint32_t %s[%d] = {%s};' % (cname, w * h, ', '.join(px)))
        names.append((n, w, h, cname))
    out.append('static const PngIcon PNG_ICONS[] = {')
    for n, w, h, cname in names:
        out.append('  {"%s", %d, %d, %s},' % (n, w, h, cname))
    out.append('  {nullptr, 0, 0, nullptr}};')
    out.append('}  // namespace kingyo')
    open(OUT, 'w').write('\n'.join(out) + '\n')
    print('%d icons -> %s' % (len(names), os.path.relpath(OUT, ROOT)))


if __name__ == '__main__':
    main()
