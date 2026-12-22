# asset2h.py — kingyo/assets/*.png を firmware/src/assets_data.h（ARGB の配列）にする
# python3 firmware/tools/asset2h.py
import glob, os
from PIL import Image
root = os.path.join(os.path.dirname(__file__), '..', '..')
out = ['// assets_data.h — tools/asset2h.py が assets/*.png から作る。手で直さない', '#pragma once', '#include "real.h"', '#include <stdint.h>', 'namespace kingyo {']
names = []
SKIP = {'pigeon', 'gull',   # 2026-12-22 に消した死に方（ハトにされた・鳥のおやつ）の絵。PNG は残し、本体には入れない
        'giant', 'overeat', 'fishman', 'split', 'dragon', 'skeleton', 'loach_fish', 'cat', 'catpaw', 'overpolished', 'sushi'}   # 2026-12-22: ユーザーの絵（die_art_data.h）に替わって、もう出ない絵
for f in sorted(glob.glob(os.path.join(root, 'assets', '*.png'))):
    n = os.path.splitext(os.path.basename(f))[0]
    if n in SKIP: continue
    im = Image.open(f).convert('RGBA'); w, h = im.size
    px = list(im.getdata())
    vals = ['0x%08x' % ((p[3] << 24 | p[0] << 16 | p[1] << 8 | p[2]) if p[3] else 0) for p in px]
    out.append('static const uint32_t A_%s[%d] = {' % (n, w * h))
    for i in range(0, len(vals), 12): out.append('  ' + ', '.join(vals[i:i + 12]) + ',')
    out.append('};')
    names.append((n, w, h))
out.append('struct AssetRaw { const char* name; int w, h; const uint32_t* px; };')
out.append('static const AssetRaw ASSET_RAW[] = {')
for n, w, h in names: out.append('  {"%s", %d, %d, A_%s},' % (n, w, h, n))
out.append('};')
out.append('static const int ASSET_RAW_N = %d;' % len(names))
out.append('}  // namespace kingyo')
open(os.path.join(root, 'firmware', 'src', 'assets_data.h'), 'w').write('\n'.join(out) + '\n')
print(len(names), 'assets')
