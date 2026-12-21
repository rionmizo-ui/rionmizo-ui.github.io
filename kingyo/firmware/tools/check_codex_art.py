# check_codex_art.py — Codex が描いた絵（art/incoming/codex/*.png）を、指示書の大きさ・決まりと照らして調べる
#   使い方：python3 tools/check_codex_art.py（kingyo/firmware で）。エラーがあれば終了コード 1
import json, os, sys, colorsys
from PIL import Image

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
man = {m["key"]: m for m in json.load(open(os.path.join(ROOT, "art_prompts", "codex_manifest.json"), encoding="utf-8"))}
d = os.path.join(ROOT, "art", "incoming", "codex")
files = sorted(f for f in os.listdir(d) if f.endswith(".png") and not f.endswith("_x4.png")) if os.path.isdir(d) else []
bad = 0
for f in files:
    key = f[:-4]; m = man.get(key); errs = []; notes = []
    if not m:
        print(f"?? {f}: 指示書にない名前"); bad += 1; continue
    im = Image.open(os.path.join(d, f))
    W, H = m["w"] * m["frames"], m["h"]
    if im.size != (W, H): errs.append(f"大きさが {im.size[0]}×{im.size[1]}（正しくは {W}×{H}）")
    im = im.convert("RGBA"); px = list(im.get_flattened_data() if hasattr(im, "get_flattened_data") else im.getdata())
    semi = sum(1 for p in px if 0 < p[3] < 255)
    if semi: errs.append(f"半透明の画素が {semi} 個")
    if m["opaque"]:
        if any(p[3] == 0 for p in px): errs.append("カードなのに透明な所がある")
    else:
        if sum(1 for p in px if p[3] == 255) == len(px): errs.append("背景が透明になっていない")
    cols = {p[:3] for p in px if p[3] == 255}
    if len(cols) > 40: notes.append(f"色が {len(cols)} 色（多い。なめらか処理が入っていないか）")
    orange = sum(1 for p in px if p[3] == 255 and (lambda h, l, s: 14 <= h * 360 <= 48 and s >= 0.45 and 0.22 <= l <= 0.8)(*colorsys.rgb_to_hls(*(c / 255 for c in p[:3]))))
    notes.append(f"オレンジの画素 {orange} 個（金魚の体以外に使っていないか目で確認）")
    for fr in range(m["frames"]):
        if im.crop((fr * m["w"], 0, fr * m["w"] + m["w"], H)).getbbox() is None: errs.append(f"{fr + 1} コマ目が空")
    if not os.path.exists(os.path.join(d, key + "_x4.png")): errs.append("4 倍の確認用 _x4.png がない")
    print(("NG " if errs else "OK ") + f + "：" + "／".join(errs + notes))
    bad += bool(errs)
done = len(files); total = len(man)
print(f"\n描いた数 {done} / {total}・エラー {bad}")
sys.exit(1 if bad else 0)
