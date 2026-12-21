# codex_die2h.py — Codex が描いた死に際のコマ（art/incoming/codex/<key>_seq.png）と
#   死亡カードの絵の窓（<key>_card.png、126x83）を src/die_codex_data.h にする
# 使い方（kingyo/firmware で）：python3 tools/codex_die2h.py
# - カード：CARD_SKIP 以外の全部
# - 死に際のコマ：SEQ_KEYS だけ（ゲームが drawDie で描く死に方のうち、ゲームの小道具と重ならないもの）
# - 1 コマの大きさは art_prompts/codex_manifest.json から
# - 金魚の中心：1 コマ目の中の「ふつうの金魚」（instant の 1 コマ目の 44×40）の場所（85% 以上そろう所）。見つからなければコマの真ん中
# - 形：色の番号（0＝透明）の「同じ色の続き」（数-1, 色）の 2 バイトずつ。コマごとに始まりの位置を持つ
import json
import os
import sys
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
SRC = os.path.join(ROOT, "art", "incoming", "codex")
OUT = os.path.join(ROOT, "src", "die_codex_data.h")
MANIFEST = os.path.join(ROOT, "art_prompts", "codex_manifest.json")
CARD_SKIP = {"frog"}   # カエルはユーザーが描きなおし中
# 死に際のコマを新しい絵にする死に方（die_data.h の DIE_SEQ にあるもの）
SEQ_KEYS = ["instant", "poison", "frozen", "flower", "burnt", "shock", "sucked", "cat", "bird", "dizzy", "bubblegone",
            "floataway", "stuck", "knotted", "flat", "nowake", "jumpout", "abducted", "meteor", "fished", "boiled", "photo",
            "haircut", "catfish", "bug", "moss", "skeleton", "golden", "hermit", "babies",
            # 2026-12-21: コマ表（アセット）で動いていた 12 種。assets の名前 → この名前（possessed_ghost→possessed など）は die.cpp の codexAssetKey
            "overpolished", "sushi", "possessed", "pigeon", "stone", "split", "overeat", "fishman", "oldage", "dragon", "giant",
            # 台本でコマを使うもの（game_event.cpp：カメ・エビ・ドジョウ）
            "squashed", "kicked", "loach"]
# 入れないもの：netted（ゲームでは網の場面に死に際のコマを使わない）・duck（ブラシでアヒルに入れかわる別の演出）
# cat・sucked は台本（game_event.cpp evCat・game_act.cpp actClean）でコマを使う。moss は 5 段階をコマに合わせる
BODY, BELLY = (0xfe, 0x8b, 0x1a), (0xff, 0xd8, 0xb8)   # 体の色に合わせて塗りかえる色


def pixels(im):
    return list(im.get_flattened_data()) if hasattr(im, "get_flattened_data") else list(im.getdata())


def order():
    with open(os.path.join(SRC, "src", "items.txt"), encoding="utf-8") as f:
        return [l.split()[0][:-4] for l in f if l.strip()]


def fish_center(frame, fish):
    """frame の中で fish（ふつうの金魚）の画素が 85% 以上そろう場所の中心（22,20）。なければ None"""
    W, H = frame.size
    fw, fh = fish.size
    fp = fish.load()
    pts = [(x, y, fp[x, y][:3]) for y in range(fh) for x in range(fw) if fp[x, y][3] >= 128]
    fr = frame.load()
    need = int(len(pts) * 0.85)
    best = (0, None)
    for oy in range(-4, H - fh + 5):
        for ox in range(-4, W - fw + 5):
            hit, miss = 0, 0
            for x, y, c in pts:
                X, Y = ox + x, oy + y
                if 0 <= X < W and 0 <= Y < H and fr[X, Y][3] >= 128 and fr[X, Y][:3] == c:
                    hit += 1
                else:
                    miss += 1
                    if miss > len(pts) - need:
                        break
            if hit > best[0]:
                best = (hit, (ox + 22, oy + 20))
    return best[1] if best[0] >= need else None


def rle(idx):
    out = []
    i = 0
    while i < len(idx):
        n = 1
        while i + n < len(idx) and n < 256 and idx[i + n] == idx[i]:
            n += 1
        out += [n - 1, idx[i]]
        i += n
    return out


def main():
    man = {x["key"]: x for x in json.load(open(MANIFEST, encoding="utf-8"))}
    keys = order()
    pal = [None]   # 0 = 透明

    def index(c):
        if c not in pal:
            pal.append(c)
        return pal.index(c)

    inst = Image.open(os.path.join(SRC, "instant_seq.png")).convert("RGBA")
    fish = inst.crop((3, 3, 47, 43))   # Codex の fish()（all47.py）と同じ切り出し
    data, seqs, cards = [], [], []
    for k in SEQ_KEYS:
        mk = man[k + "_seq"]
        w, h, n = mk["w"], mk["h"], mk["frames"]
        im = Image.open(os.path.join(SRC, k + "_seq.png")).convert("RGBA")
        if im.size != (w * n, h):
            sys.exit("%s_seq：%dx%d（%dx%d のはず）" % (k, im.size[0], im.size[1], w * n, h))
        c = fish_center(im.crop((0, 0, w, h)), fish)
        found = c is not None
        ox, oy = c if found else (w // 2, h // 2)
        offs = []
        for i in range(n):
            idx = [0 if a < 128 else index((r, g, b)) for r, g, b, a in pixels(im.crop((i * w, 0, (i + 1) * w, h)))]
            offs.append(len(data))
            data += rle(idx)
        seqs.append((k, w, h, n, ox, oy, offs, found))
    for k in keys:
        if k in CARD_SKIP:
            continue
        im = Image.open(os.path.join(SRC, k + "_card.png")).convert("RGBA")
        if im.size != (126, 83):
            sys.exit("%s_card：%dx%d（126x83 にする）" % (k, im.size[0], im.size[1]))
        cards.append((k, len(data)))
        data += rle([index((r, g, b)) for r, g, b, a in pixels(im)])
    if len(pal) > 256:
        sys.exit("色が %d（256 をこえた）" % len(pal))
    body = pal.index(BODY) if BODY in pal else 0
    belly = pal.index(BELLY) if BELLY in pal else 0
    L = []
    L.append("// die_codex_data.h — tools/codex_die2h.py が art/incoming/codex/<key>_seq.png・<key>_card.png から作る（手で書きかえない）")
    L.append("// Codex が描いた死に際のコマと死亡カードの絵の窓。DCX_RLE は（数-1, 色の番号）の 2 バイトずつ。色 0＝透明")
    L.append("#pragma once")
    L.append("#include <stdint.h>")
    L.append("namespace kingyo {")
    L.append("static const uint32_t DCX_PAL[%d] = {%s};" % (len(pal), ", ".join("0" if c is None else "0x%02x%02x%02x" % c for c in pal)))
    L.append("static const int DCX_NPAL = %d, DCX_BODY = %d, DCX_BELLY = %d;   // 体・お腹の色の番号（体色に合わせて塗りかえる）" % (len(pal), body, belly))
    L.append("static const uint8_t DCX_RLE[%d] = {" % len(data))
    for i in range(0, len(data), 48):
        L.append("  " + ",".join(map(str, data[i:i + 48])) + ",")
    L.append("};")
    L.append("static const uint32_t DCX_END = %d;" % len(data))
    L.append("struct DcxSeq { const char* k; uint8_t w, h, n; int8_t ox, oy; uint32_t ofs[12]; };   // ofs[i]＝i コマ目の始まり（DCX_RLE の中）")
    L.append("static const int DCX_N = %d;" % len(seqs))
    L.append("static const DcxSeq DCX[%d] = {" % len(seqs))
    for k, w, h, n, ox, oy, offs, found in seqs:
        if n > 12:
            sys.exit("%s：コマが 12 をこえた" % k)
        L.append('  {"%s", %d, %d, %d, %d, %d, {%s}},%s' % (k, w, h, n, ox, oy, ",".join(map(str, offs)), "" if found else "   // 金魚が見つからない：コマの真ん中"))
    L.append("};")
    L.append("struct DcxCard { const char* k; uint32_t ofs; };   // 126x83（cards_data.h の CARD_WW×CARD_WH）")
    L.append("static const int DCX_NCARD = %d;" % len(cards))
    L.append("static const DcxCard DCX_CARD[%d] = {" % len(cards))
    for k, o in cards:
        L.append('  {"%s", %d},' % (k, o))
    L.append("};")
    L.append("}  // namespace kingyo")
    with open(OUT, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(L) + "\n")
    print("%s：コマ %d 種・カード %d 枚・色 %d・%d バイト" % (os.path.relpath(OUT, ROOT), len(seqs), len(cards), len(pal), len(data)))
    for k, w, h, n, ox, oy, _, found in seqs:
        print("  %-11s %3dx%-3d × %2d コマ　中心 (%d,%d)%s" % (k, w, h, n, ox, oy, "" if found else "　※ 金魚が見つからない"))


if __name__ == "__main__":
    main()
