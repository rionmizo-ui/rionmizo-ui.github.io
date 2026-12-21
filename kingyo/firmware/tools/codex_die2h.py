# codex_die2h.py — Codex が描いた死に際のコマ（art/incoming/codex/<key>_seq.png）と
#   死亡カードの絵の窓（<key>_card.png、126x83）を src/die_codex_data.h にする
# 使い方：python3 tools/codex_die2h.py instant poison frozen flower burnt
#   引数なし → 下の KEYS（いま試している 1〜5 番）
# 金魚の中心（コマの中での位置）は 1 コマ目の絵の右下の端から決める（44×40 の金魚の右端−22、下端+1−20）
import os
import sys
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
SRC = os.path.join(ROOT, "art", "incoming", "codex")
OUT = os.path.join(ROOT, "src", "die_codex_data.h")
KEYS = ["instant", "poison", "frozen", "flower", "burnt"]
# 金魚の新しい絵の 1 コマの幅（ART の指示書の大きさ）
WIDTH = {"instant": 50, "poison": 50, "frozen": 52, "flower": 50, "burnt": 56}
BODY, BELLY = (0xfe, 0x8b, 0x1a), (0xff, 0xd8, 0xb8)   # 体の色に合わせて塗りかえる色


def pixels(im):
    return list(im.get_flattened_data()) if hasattr(im, "get_flattened_data") else list(im.getdata())


def main():
    keys = sys.argv[1:] or KEYS
    pal = [None]   # 0 = 透明
    seqs = []
    for k in keys:
        im = Image.open(os.path.join(SRC, k + "_seq.png")).convert("RGBA")
        w = WIDTH[k]
        h = im.height
        if im.width % w:
            sys.exit("%s：幅 %d が 1 コマ %d の倍数でない" % (k, im.width, w))
        n = im.width // w
        bb = im.crop((0, 0, w, h)).getbbox()
        ox, oy = bb[2] - 22, bb[3] + 1 - 20
        frames = []
        for i in range(n):
            px = []
            for r, g, b, a in pixels(im.crop((i * w, 0, (i + 1) * w, h))):
                if a < 128:
                    px.append(0)
                    continue
                c = (r, g, b)
                if c not in pal:
                    pal.append(c)
                px.append(pal.index(c))
            frames.append(px)
        seqs.append((k, w, h, n, ox, oy, frames))
    cards = []
    for k in keys:
        im = Image.open(os.path.join(SRC, k + "_card.png")).convert("RGBA")
        if im.size != (126, 83):
            sys.exit("%s_card：%dx%d（126x83 にする）" % (k, im.size[0], im.size[1]))
        px = []
        for r, g, b, a in pixels(im):
            c = (r, g, b)
            if c not in pal:
                pal.append(c)
            px.append(pal.index(c))
        cards.append((k, px))
    if len(pal) > 256:
        sys.exit("色が 256 をこえた")
    body = pal.index(BODY) if BODY in pal else 0
    belly = pal.index(BELLY) if BELLY in pal else 0
    L = []
    L.append("// die_codex_data.h — tools/codex_die2h.py が art/incoming/codex/<key>_seq.png から作る（手で書きかえない）")
    L.append("// Codex が描いた死に際のコマ。1 画素 1 バイト（色の番号。0＝透明）")
    L.append("#pragma once")
    L.append("#include <stdint.h>")
    L.append("namespace kingyo {")
    L.append("static const uint32_t DCX_PAL[%d] = {%s};" % (len(pal), ", ".join("0" if c is None else "0x%02x%02x%02x" % c for c in pal)))
    L.append("static const int DCX_NPAL = %d, DCX_BODY = %d, DCX_BELLY = %d;   // 体・お腹の色の番号（体色に合わせて塗りかえる）" % (len(pal), body, belly))
    L.append("struct DcxSeq { const char* k; uint8_t w, h, n; int8_t ox, oy; const uint8_t* px; };   // px は n コマを順に（w*h ずつ）")
    for k, w, h, n, ox, oy, frames in seqs:
        flat = [v for f in frames for v in f]
        L.append("static const uint8_t dcx_%s[%d] = {" % (k, len(flat)))
        for i in range(0, len(flat), 40):
            L.append("  " + ",".join(map(str, flat[i:i + 40])) + ",")
        L.append("};")
    for k, px in cards:
        L.append("static const uint8_t dcx_card_%s[%d] = {" % (k, len(px)))
        for i in range(0, len(px), 42):
            L.append("  " + ",".join(map(str, px[i:i + 42])) + ",")
        L.append("};")
    L.append("static const int DCX_N = %d;" % len(seqs))
    L.append("static const DcxSeq DCX[%d] = {" % len(seqs))
    for k, w, h, n, ox, oy, frames in seqs:
        L.append('  {"%s", %d, %d, %d, %d, %d, dcx_%s},' % (k, w, h, n, ox, oy, k))
    L.append("};")
    L.append("struct DcxCard { const char* k; const uint8_t* px; };   // 126x83（cards_data.h の CARD_WW×CARD_WH）")
    L.append("static const int DCX_NCARD = %d;" % len(cards))
    L.append("static const DcxCard DCX_CARD[%d] = {" % len(cards))
    for k, _ in cards:
        L.append('  {"%s", dcx_card_%s},' % (k, k))
    L.append("};")
    L.append("}  // namespace kingyo")
    with open(OUT, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(L) + "\n")
    tot = sum(s[1] * s[2] * s[3] for s in seqs) + 126 * 83 * len(cards)
    print("%s：%d 種・色 %d・%d バイト" % (os.path.relpath(OUT, ROOT), len(seqs), len(pal), tot))
    for k, w, h, n, ox, oy, _ in seqs:
        print("  %-8s %dx%d × %d コマ　中心 (%d,%d)" % (k, w, h, n, ox, oy))


if __name__ == "__main__":
    main()
