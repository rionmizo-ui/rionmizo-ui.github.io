#!/usr/bin/env python3
"""PR 動画（1920×1080・30fps）を組む。 python3 make_pv.py 素材フォルダ 出力.mp4   （素材は clip.cpp で録る。一覧は CLIPS）
曲は 96BPM なので、1 小節 = 2.5 秒 = 75 コマ。場面の切りかえは全部、拍（18.75 コマ）に合わせる"""
import glob, os, re, subprocess, sys
import numpy as np
from PIL import Image, ImageChops, ImageDraw, ImageFilter, ImageFont
SRC, OUT = sys.argv[1:3]; HERE = os.path.dirname(os.path.abspath(__file__)); W, H, FPS, SR = 1920, 1080, 30, 22050; BAR = 75
INK, CREAM, ORANGE, YELLOW, WHITE = (42, 20, 8), (255, 248, 232), (255, 125, 30), (255, 210, 58), (255, 255, 255)
CLIPS = {'title': 64, 'swim': 8, 'care': 20, 'net': 9, '38': 18, '39': 32, '7': 12, '41': 18, '44': 16, **{k: 9 for k in '2 3 4 5 6 10 20 25'.split()}, '32': 14}
base = next(f for f in glob.glob(os.path.expanduser('~/.cache/kingyo-fonts/npm/fontsource-noto-sans-tc-*/package')))
css = re.findall(r"url\(\./files/([^)]+?\.woff2)\).*?unicode-range: ([^;]+);", open(f'{base}/900.css').read(), re.S)
def face(ch, px):
    for f, ur in css:
        for r in ur.replace('U+', '').split(','):
            a, _, b = r.strip().partition('-')
            if int(a, 16) <= ord(ch) <= int(b or a, 16): return ImageFont.truetype(f'{base}/files/{f}', px)
    raise SystemExit('字がない ' + ch)
def word(s, n, k=5, col=CREAM, out=2, th=125):   # 字をドットにする。n＝1 字のマス数、k＝1 マスの画素数、out＝黒いふち（マス）
    S = 8; a = Image.new('L', (n * (len(s) + 2) * S, n * 2 * S)); d = ImageDraw.Draw(a); x = n * S // 2
    for ch in s: f = face(ch, n * S); d.text((x, int(n * 1.45) * S), ch, font=f, fill=255, anchor='ls'); x += round(f.getlength(ch) / S + n * .06) * S
    a = a.resize((a.width // S, a.height // S), Image.BOX).point(lambda v: 255 if v >= th else 0).crop((0, 0, x // S + n, n * 2)); bb = a.getbbox(); a = a.crop((bb[0] - 4, int(n * .45), bb[2] + 4, int(n * 1.75))); b = a
    for m in range(out): b = b.filter(ImageFilter.MaxFilter(3))
    o = Image.new('RGBA', a.size); o.paste(INK + (255,), (0, 0), b); o.paste(col + (255,), (0, 0), a); return o.resize((o.width * k, o.height * k), 0)
_clip = {}
def clip(n):
    if n not in _clip: _clip[n] = np.memmap(f'{SRC}/{n}.rgb', np.uint8, 'r').reshape(-1, 240, 160, 3)
    return _clip[n]
def pcm(n): return np.fromfile(f'{SRC}/{n}.pcm', np.int16).astype(float)
def fishpos(n):   # 0.5 秒ごとの金魚の位置（clip の記録）を、なめらかにつなぐ
    t = [tuple(map(int, p.split(','))) for p in open(f'{SRC}/{n}.log').readline().split()]; k = np.arange(len(t)) * 15
    return lambda f: tuple(np.interp(f, k, [q[i] for q in t]) for i in (0, 1))
def view(n, f, z=12, at=None, fy=.62):   # 横 1920/z × 縦 1080/z ドットを切り出して z 倍。at＝見る中心（なければ金魚を追う）
    w, h = W // z, H // z; x, y = at if at else fishpos(n)(f); f = min(int(f), len(clip(n)) - 1)
    X = int(np.clip(round(x - w / 2), 0, 160 - w)); Y = int(np.clip(round(y - h * (fy if not at else .5)), 0, 240 - h))
    return Image.fromarray(np.repeat(np.repeat(clip(n)[f, Y:Y + h, X:X + w], z, 0), z, 1))
def wide(f, w, h, y0, z, cut=240):   # 題の画面。題名が横いっぱいなので、両わきに水槽の絵を鏡うつしで足して、引いて見せる。足す水槽は、金魚が消えた後の 7（磨きすぎ）。cut＝ここから下も金魚のいない水槽にする
    a, b = clip('title')[f], clip('7')[268 + 89 - abs(f % 178 - 89)]; a = np.concatenate([a[:cut], b[cut:]]); e = (w - 160 + 1) // 2
    m = np.concatenate([b[:, :e][:, ::-1], a, b[:, 160 - e:][:, ::-1]], 1)[y0:y0 + h, :w]; return Image.fromarray(np.repeat(np.repeat(m, z, 0), z, 1))
scenes, sfx = [], []; cur = 0
def scene(n, draw, snd=None):   # n コマ。draw(i) が絵を返す。snd＝[(素材, 始まりのコマ, 長さ, 音量)] を順に並べる
    global cur; at = cur
    for c, f0, m, v in snd or []: sfx.append((at, c, f0, m, v)); at += m
    scenes.append((n, draw)); cur += n
def put(im, w, i, t0, y, x=None, t1=10**9):   # 字を t0 コマ目に、ぽんと出す（3 コマで少しはねる）
    if t0 <= i < t1: im.paste(w, ((W - w.width) // 2 if x is None else x, y + (-15, 10, 5)[i - t0] if i - t0 < 3 else y), w)
B = BAR / 4   # 1 拍

# 1. つかみ（曲なし、水の音だけ）
a1, a2 = word('這隻金魚，', 34), word('一定會死。', 34, col=ORANGE)
def s1(i):
    im = view('swim', i, fy=.7); put(im, a1, i, 25, 130); put(im, a2, i, 75, 340); return im
scene(150, s1, [('swim', 0, 150, 1.0)])
# 2. 題名（ここから曲）
t1 = word('照顧牠，然後說再見的電子寵物', 19, 5)
def s2(i):
    im = wide(i, 240, 135, 24, 8, 134); put(im, t1, i, 57, 900); return im
MUSIC_AT = cur; scene(150, s2)
# 3. 4 つのボタン
BT = [('餵食', (240, 72, 58), 'care', 30), ('清潔', (46, 163, 230), 'care', 150), ('互動', (255, 210, 58), 'care', 300), ('撈網', (74, 200, 90), 'net', None)]
netf = int(float(re.search(r'netReady=([\d.]+)', open(f'{SRC}/net.log').read())[1]) * 30) + 12
BT[3] = BT[3][:3] + (netf,); lab = [word(b[0], 15, 5) for b in BT]
def button(on, col, R=13, k=8):
    o = Image.new('RGBA', (R * 2 + 3, R * 2 + 8)); d = ImageDraw.Draw(o); y = 4 if on else 0
    d.ellipse([0, 4, R * 2 + 2, R * 2 + 6], fill=INK); d.ellipse([0, y, R * 2 + 2, y + R * 2 + 2], fill=INK); d.ellipse([2, y + 2, R * 2, y + R * 2], fill=col if on else tuple(int(v * .82) for v in col))
    if on: d.ellipse([6, y + 5, 11, y + 9], fill=WHITE)
    return o.resize((o.width * k, o.height * k), 0)
btn = [(button(False, b[1]), button(True, b[1])) for b in BT]; seg = [0, 38, 75, 113, 150]
def s3(i):
    j = next(q for q in range(4) if i < seg[q + 1]); im = view(BT[j][2], BT[j][3] + i - seg[j], fy=.42)
    for q in range(4):
        x = 480 + q * 320; b = btn[q][q == j]; im.paste(b, (x - b.width // 2, 690), b); im.paste(lab[q], (x - lab[q].width // 2, 940), lab[q])
    return im
scene(150, s3, [(BT[q][2], BT[q][3], seg[q + 1] - seg[q], 1.0) for q in range(4)])
# 4〜6. 世話のしすぎ。[(素材, 始まり, 長さ)] をつなぐ
def care(parts, words, z=12, fy=.66):
    n = sum(p[2] for p in parts)
    def d(i):
        m = i
        for c, f0, l in parts:
            if m < l: break
            m -= l
        im = view(c, f0 + m, z, fy=fy)
        for w, a, b in words: put(im, w, i, int(a * B), 90, t1=int(b * B))
        return im
    scene(n, d, [(c, f0, l, 1.0) for c, f0, l in parts])
w_ = lambda s, c=CREAM: word(s, 30, 5, c)
care([('38', 60, 112), ('38', 225, 113)], [(w_('餵太多，'), 1, 6), (w_('就多了那一口。', ORANGE), 7, 99)])
care([('39', 75, 150), ('39', 420, 150)], [(w_('太愛摸牠，'), 1, 4), (w_('牠就變成人，'), 4, 9), (w_('然後在水裡淹死。', ORANGE), 9, 99)])
care([('7', 45, 150)], [(w_('刷太乾淨，'), 1, 4), (w_('連魚都不見了。', ORANGE), 5, 99)])
# 7. いろいろな死に方（2 拍ずつ）
MT = [('4', 38, '連自己也烤熟'), ('2', 22, '冷凍魚'), ('5', 8, '觸電'), ('6', 78, '被吸走了'), ('3', 68, '頭頂開花'), ('20', 45, '被做成壽司'), ('25', 45, '變成照片了'), ('10', 62, '轉過頭了'), ('32', 138, '當機了'), ('44', 165, '巨大化')]
head = word('死法共40種', 22, 5, YELLOW); mw = [word(m[2], 26, 5) for m in MT]; ms = [round(q * 37.5) for q in range(11)]
def s7(i):
    j = next(q for q in range(10) if i < ms[q + 1]); c, f0, _ = MT[j]; im = view(c, f0 + i - ms[j], 12, (80, 130) if c == '44' else None, .5)
    im.paste(head, (60, 40), head); put(im, mw[j], i - ms[j], 0, 880); return im
scene(375, s7, [(m[0], m[1], ms[q + 1] - ms[q], 1.0) for q, m in enumerate(MT)])
# 8. ちょうどいい世話
care([('41', 95, 75), ('41', 270, 75)], [(w_('照顧得剛剛好，'), 0, 4), (w_('也許會變成龍？', YELLOW), 4, 99)], fy=.6)
# 9. スローガン
g1, g2 = word('怎麼死，', 38), word('看你怎麼照顧。', 38, col=ORANGE)
def s9(i):
    im = view('swim', 40 + i, fy=.8); put(im, g1, i, 0, 110); put(im, g2, i, 38, 360); return im
scene(150, s9, [('swim', 40, 150, .7)])
# 10. 題名と QR
qr = Image.open(f'{HERE}/../qr.png').convert('RGB').resize((41, 41), Image.BOX).resize((41 * 14, 41 * 14), 0); e1 = word('用手機也能玩!', 19, 5, INK, 0)
def s10(i):
    im = Image.new('RGB', (W, H)); im.paste(wide(150 + i, 180, 180, 4, 6), (0, 0)); d = ImageDraw.Draw(im); d.rectangle([1080, 0, W, H], fill=CREAM); d.rectangle([1080, 0, 1091, H], fill=INK)
    d.rectangle([1500 - 303, 157, 1500 + 302, 157 + 605], fill=INK); im.paste(qr, (1500 - 287, 173)); im.paste(e1, (1500 - e1.width // 2, 820), e1); return im
scene(225, s10); TOTAL = cur

# 音：曲（題の画面の曲。録った素材の頭から）＋場面の音
S = SR // FPS; mix = np.zeros(TOTAL * S)
for at, c, f0, m, v in sfx:
    a = pcm(c)[f0 * S:(f0 + m) * S].copy(); e = min(len(a), 330); a[:e] *= np.linspace(0, 1, e); a[-e:] *= np.linspace(1, 0, e); mix[at * S:at * S + len(a)] += a * v
bgm = pcm('title')[:(TOTAL - MUSIC_AT) * S].copy(); f = SR * 2; bgm[-f:] *= np.linspace(1, 0, f); mix[MUSIC_AT * S:MUSIC_AT * S + len(bgm)] += bgm * 1.7
mix = np.tanh(mix / 5200) * 27000   # 大きい音だけをおさえて、全体を聞きやすい大きさに
mix.astype(np.int16).tofile('/tmp/pv.pcm')
if __name__ == '__main__':
    if len(sys.argv) > 3:   # 確認用：指定したコマだけを 1 枚に並べる
        fr = [int(v) for v in sys.argv[3].split(',')]; o = Image.new('RGB', (480 * 4, 270 * ((len(fr) + 3) // 4)))
        for q, n in enumerate(fr):
            for l, d in scenes:
                if n < l: break
                n -= l
            o.paste(d(n).resize((480, 270)), (q % 4 * 480, q // 4 * 270))
        o.save(OUT); print(TOTAL, TOTAL / 30); sys.exit()
    p = subprocess.Popen(['ffmpeg', '-v', 'error', '-y', '-f', 'rawvideo', '-pix_fmt', 'rgb24', '-s', f'{W}x{H}', '-r', '30', '-i', '-', '-f', 's16le', '-ar', str(SR), '-ac', '1', '-i', '/tmp/pv.pcm', '-c:v', 'libx264', '-preset', 'veryfast', '-crf', '16', '-pix_fmt', 'yuv420p', '-c:a', 'aac', '-b:a', '192k', '-ar', '48000', '-ac', '2', '-movflags', '+faststart', OUT], stdin=subprocess.PIPE)
    for l, d in scenes:
        for i in range(l): p.stdin.write(d(i).tobytes())
    p.stdin.close(); p.wait(); print(TOTAL / 30, '秒')
