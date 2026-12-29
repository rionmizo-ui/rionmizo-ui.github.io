#!/usr/bin/env python3
"""A5 の遊び方の別案（kingyo/poster で python3 make_howto_ideas.py [a〜m]）。出力：ideas/howto_a〜h.png（見本）と ideas/howto_a〜h.pdf（A5 ＋ 塗り足し 3mm）
a＝金魚が説明する、b＝本物の画面の図解、c＝少ない色の刷り、d＝金魚の履歴書、e と f＝c を元のゲームの色で（クリーム色の紙・水の色の紙）、g と h＝その話をしぼった物（g＝ボタン 8 つ、h＝ボタン 4 つ）、i と j＝h をみがいた物（j＝金魚を色のますに入れる）、k と l＝i の字をドットにした物（l＝丸・波・ボタンも）。絵は全部ゲームから抜いた物（ideas/art）
決定版は m（全部ドット、スローガンは題の下、下はボタンだけ）。python3 make_howto_ideas.py final で、印刷用の howto_A5.pdf と、ウェブ版の QR の web_A6.pdf（A6。どちらも切る位置つき）と、見本を作る
字体：npm の @fontsource/iansui・noto-sans-tc・dela-gothic-one（どれも OFL）を ~/.cache/kingyo-fonts/npm に展開しておく"""
import json, base64, glob, io, math, os, random, subprocess, sys
from PIL import Image
os.chdir(os.path.dirname(os.path.abspath(__file__)))
from side_scene import peel
R = random.Random(7)
INK = '#2a1c14'
BTN = {'food': '#f0483a', 'clean': '#2ec4e6', 'touch': '#ffd23a', 'net': '#4ac85a'}
KEEP = ('frozen_60', 'abducted_46', 'sucked_34', 'screen', 'bubblegone_28', 'heart', 'angry')
def load(n):   # 名前のうしろの :bust は、上半分だけ（証明写真）
    n, _, sub = n.partition(':'); a = Image.open(f'ideas/art/{n}.png').convert('RGBA')
    if n not in KEEP and n[:2] not in ('i_', 'b_'): a = peel(a)
    if sub == 'bust': a = a.crop((0, 0, a.width, 46))
    return a
def uri(im, k=8):
    b = io.BytesIO(); im.resize((im.width * k, im.height * k), 0).save(b, 'PNG'); return 'data:image/png;base64,' + base64.b64encode(b.getvalue()).decode()
def pic(n, x, y, w=0, h=0, rot=0, flip=False, f=None):   # x, y＝左上（mm）。w か h を決める
    a = load(n) if isinstance(n, str) else n
    if f: a = f(a)
    if w and h: k = min(w / a.width, h / a.height); x += (w - a.width * k) / 2; y += h - a.height * k
    else: k = w / a.width if w else h / a.height
    return f'<img style="left:{x:.2f}mm;top:{y:.2f}mm;width:{a.width * k:.2f}mm;transform:rotate({rot}deg){" scaleX(-1)" if flip else ""}" src="{uri(a)}">'
def txt(s, x, y, size, w=0, cls='', align='left', col='', rot=0, lh=1.3):
    return f'<div class="{cls}" style="left:{x}mm;top:{y}mm;{f"width:{w}mm;" if w else "white-space:nowrap;"}font-size:{size}mm;line-height:{lh};text-align:{align};{f"color:{col};" if col else ""}{f"transform:rotate({rot}deg);" if rot else ""}">{s}</div>'
def smooth(P, close=True):
    m = lambda a, b: ((a[0] + b[0]) / 2, (a[1] + b[1]) / 2); n = len(P); s = m(P[-1], P[0]); d = f'M{s[0]:.2f} {s[1]:.2f}'
    for i in range(n): e = m(P[i], P[(i + 1) % n]); d += f'Q{P[i][0]:.2f} {P[i][1]:.2f} {e[0]:.2f} {e[1]:.2f}'
    return d + 'Z'
def rr(x, y, w, h, r, j=.22, step=3):   # 手で描いたように少しゆれる角丸
    P = []; r = min(r, w / 2, h / 2)
    def line(a, b):
        n = max(1, int(math.dist(a, b) / step)); P.extend((a[0] + (b[0] - a[0]) * i / n, a[1] + (b[1] - a[1]) * i / n) for i in range(n))
    def arc(cx, cy, t): P.extend((cx + r * math.cos(math.radians(t + i * 22.5)), cy + r * math.sin(math.radians(t + i * 22.5))) for i in range(4))
    line((x + r, y), (x + w - r, y)); arc(x + w - r, y + r, -90); line((x + w, y + r), (x + w, y + h - r)); arc(x + w - r, y + h - r, 0)
    line((x + w - r, y + h), (x + r, y + h)); arc(x + r, y + h - r, 90); line((x, y + h - r), (x, y + r)); arc(x + r, y + r, 180)
    return smooth([(a + R.uniform(-j, j), b + R.uniform(-j, j)) for a, b in P])
def shape(d, fill='none', st=INK, sw=.5, extra=''): return f'<path d="{d}" fill="{fill}" stroke="{st}" stroke-width="{sw}" stroke-linejoin="round" stroke-linecap="round" {extra}/>'
def svg(*p): return f'<svg style="left:0;top:0;width:148mm;height:210mm;overflow:visible" viewBox="0 0 148 210">{"".join(p)}</svg>'
def tail(x0, y0, x1, y1, tx, ty, fill, st=INK, sw=.5):   # ふきだしのしっぽ：根もと 2 点と先
    return f'<path d="M{x0} {y0}L{tx} {ty}L{x1} {y1}" fill="{fill}" stroke="{st}" stroke-width="{sw}" stroke-linejoin="round"/>'
def dot(c, x, y, r, st=INK, sw=.6): return f'<circle cx="{x}" cy="{y}" r="{r}" fill="{BTN[c]}" stroke="{st}" stroke-width="{sw}"/><path d="M{x - r * .55} {y - r * .15}A{r * .6} {r * .6} 0 0 1 {x - r * .1} {y - r * .58}" stroke="#fff" stroke-width="{r * .2}" fill="none" stroke-linecap="round"/>'
def ribbon(x, y, w, h, fill, rot=0, sw=.6):
    c = f'transform="rotate({rot} {x + w / 2} {y + h / 2})"'; n = h * .32
    d = f'M{x} {y}L{x + w} {y + .4}L{x + w - n} {y + h / 2}L{x + w + .3} {y + h}L{x - .2} {y + h - .3}L{x + n} {y + h / 2}Z'
    return f'<g {c}><path d="{d}" transform="translate(.9 1.1)" fill="{INK}"/>{shape(d, fill, INK, sw)}</g>'

def a():
    C = '#fff6e0'; K = '#e2c898'; o = []; p = o.append; t = []; q = t.append
    for yy, s in ((7, 1), (203.5, -1)):   # 上下の飾り：泡のひも
        o.append(f'<path d="M4 {yy}Q37 {yy + 7 * s} 74 {yy}T144 {yy}" fill="none" stroke="{INK}" stroke-width=".7" stroke-dasharray=".01 1.9" stroke-linecap="round"/>')
    p(ribbon(48, 12, 90, 20, C, -2)); q(txt('我來教你怎麼玩', 48, 14.6, 10.6, 90, 'b', 'center', rot=-2))
    p(shape(rr(50, 36.5, 90, 23, 6), C)); p(tail(50.6, 45, 50.6, 51, 42, 45.5, C))
    q(txt('大家好，我是金魚。<br>想要什麼，我會自己說。<br>你只要<u>按同一種按鈕</u>就好！', 55, 38, 5.3, 84))
    q(pic('fishman_130', 9, 11, h=51, flip=True))
    p(f'<ellipse cx="25" cy="62.5" rx="17" ry="1.5" fill="{INK}" opacity=".18"/>')
    IT = [('food', '餵食', '肚子餓了～', 'overeat_130', 25), ('clean', '清潔', '水好髒喔…', 'moss_140', 22), ('touch', '互動', '來陪我玩！', 'fish', 21), ('net', '撈網', '我死了，撈我', 'instant_60', 21)]
    for i, (c, n, say, im, w) in enumerate(IT):
        x, y = 8 + i % 2 * 67, 67 + i // 2 * 35
        p(shape(rr(x, y, 65, 32, 4), C, INK, .5)); p(dot(c, x + 9.5, y + 22, 6)); q(txt(n, x + 18, y + 17.6, 7, 0, 'b'))
        p(shape(rr(x + 3.5, y + 3, 35, 9, 4, .15), K, INK, .4)); p(tail(x + 37.9, y + 6, x + 37.9, y + 9.4, x + 42.5, y + 10, K, INK, .4)); q(txt(say, x + 3.5, y + 4.3, 5, 35, '', 'center'))
        q(pic(im, x + 39, y + 6, 24, 23))
    p(ribbon(8, 139, 80, 13.5, INK, 1)); q(txt('照顧 15 次，我就會死', 8, 140.8, 7.2, 80, 'b', 'center', C, 1))
    for i in range(15): p(f'<rect x="{92.5 + i * 3.2:.1f}" y="{143.5 - i * .05:.2f}" width="2.5" height="6" fill="{"#f2c830" if i < 11 else C}" stroke="{INK}" stroke-width=".4"/>')
    for n, x, w in (('skeleton_66', 9, 15), ('frozen_60', 26, 14)): q(pic(n, x, 155, w, 17))
    q(txt('照顧的方法不同，<br>死法也不同。', 43, 155, 5.4)); q(txt('全部 40 種！', 43, 168.2, 6.6, 0, 'b hl'))
    p(shape(rr(96, 153.6, 44, 21.5, 3), 'none', INK, .45, 'stroke-dasharray="1.4 1.2"'))
    for i, (c, n) in enumerate((('food', '圖鑑'), ('clean', '選單'), ('touch', '音量'))):
        y = 158.6 + i * 6.2; p(dot(c, 102.5, y, 2.4, INK, .4)); p(dot('net', 112, y, 2.4, INK, .4)); q(txt('＋', 105, y - 2.6, 4)); q(txt(n, 118, y - 3.4, 5.2, 0, 'b'))
    p(shape(rr(8, 178, 132, 21, 4), C)); q(pic('squashed_60', 9.8, 181, 17.5, 15.5))
    q(txt('有訪客來了！', 28, 179.6, 5.4, 0, 'b')); q(txt('看牠頭上的記號', 28, 189, 4.2))
    q(pic('heart', 62, 182, h=12)); q(txt('愛心', 74.4, 180.4, 6, 0, 'b')); q(txt('按黃，變朋友', 74.4, 189, 4.2))
    q(pic('angry', 105, 182, h=12)); q(txt('生氣', 117.6, 180.4, 6, 0, 'b', col='#c81e14')); q(txt('按了我會死', 117.6, 189, 4.2))
    return K, 'Iansui', INK, svg(*o) + ''.join(t)

def b():
    C, D = '#efe7d0', '#df1b22'; o = []; p = o.append; t = []; q = t.append
    p(f'<path d="M20 -3V213M20 24H151" stroke="{D}" stroke-width=".35"/><path d="M4 92H15M4 122H15" stroke="{D}" stroke-width=".35"/>')
    q(txt('BYE BYE GOLDFISH', 12.6, 6, 3.1, 0, 'k v', col=D)); q(txt('玩法', 6.2, 100.5, 5.4, 0, 'k v', col=D)); q(txt('HOW TO PLAY', 12.6, 176, 3.1, 0, 'k v', col=D))
    q(txt('看畫面，按按鈕。只有這樣而已。', 27, 6.4, 5.2, 0, 'm', col=D)); q(txt('認識畫面上的每一個記號，金魚會死得更精彩。', 27, 14, 3.9, 0, '', col=D))
    q(f'<div class="k v" style="left:20.8mm;top:28mm;font-size:18.4mm;line-height:1;color:{D};letter-spacing:-.6mm;white-space:nowrap">HOW TO DIE</div>')
    X, Y, W = 48, 31, 60; K = W / 160
    p(f'<rect x="{X - 1.4}" y="{Y - 1.4}" width="{W + 2.8}" height="{240 * K + 2.8}" rx="1.6" fill="#1c1a18"/>'); q(pic('screen', X, Y, w=W))
    def num(n, x, y, r=2.9): p2(f'<circle cx="{x}" cy="{y}" r="{r}" fill="{D}"/>'); q2(txt(str(n), x - 4, y - 2.35, 3.7, 8, 'k', 'center', '#fff'))
    o2 = []; t2 = []; p2 = o2.append; q2 = t2.append
    for n, sx, sy, tx, ty in ((1, 119, 72, 113.5, 38), (2, 119, 160, 113.5, 63), (3, 8, 110, 113.5, 96), (4, 26, 233, 56, 126.4), (5, 88, 233, 81, 126.4), (6, 142, 233, 101.5, 126.4)):
        p2(f'<path d="M{X + sx * K} {Y + sy * K}L{tx} {ty}" stroke="{D}" stroke-width=".4"/><circle cx="{X + sx * K}" cy="{Y + sy * K}" r=".7" fill="{D}"/>'); num(n, tx, ty)
    for n, x, y, h, s in ((1, 118, 35, '想要的事', '按同一種<br>按鈕就對了'), (2, 118, 60, '這次的做法', '一開始會出現。<br>照次數做，就會<br>死成那樣。<br>時鐘＝不理牠')): q(txt(h, x, y, 4.9, 0, 'm', col=D)); q(txt(s, x, y + 7, 3.8))
    q(txt('壽命', 118, 93, 4.9, 0, 'm', col=D)); q(txt('照顧滿 15 次，<br>一生就結束', 118, 100, 3.8))
    for x, h in ((59.6, '肚子'), (84.6, '壓力'), (105.1, '髒污')): q(txt(h, x, 123.2, 4.7, 0, 'm', col=D))
    p(f'<path d="M50 135H142" stroke="#fff" stroke-width=".7"/>')
    q(txt('四個按鈕', 50, 137.5, 5.4, 0, 'm', col=D))
    for i, (c, n) in enumerate((('food', '餵食'), ('clean', '清潔'), ('touch', '互動'), ('net', '撈起來'))):
        x = 57 + i * 24; p(dot(c, x, 151, 5.2, '#1c1a18', .7)); q(pic('i_' + c, x + 3.4, 151.6, h=5.4)); q(txt(n, x - 11, 159, 4.8, 22, 'm', 'center'))
    p(f'<path d="M58 172H142V206H26V172H33M35 170L31.8 174.6M59.6 170L56.4 174.6" stroke="{D}" stroke-width=".5" fill="none"/>'); q(txt('column', 34, 169, 4.6, 23, 'k', 'center', D))
    q(txt('你做對了嗎？面對訪客的禮儀', 62, 174.4, 5, 0, 'm', col=D))
    q(pic('squashed_60', 28.5, 177.5, 30, 22)); q(txt('（不守禮儀的下場）', 27.5, 200.4, 3, 32, '', 'center'))
    q(pic('heart', 63, 184, h=12)); q(txt('愛心', 76, 183.6, 4.8, 0, 'm', col=D)); q(txt('按黃色按鈕，<br>變成好朋友', 76, 190.4, 3.7))
    q(pic('angry', 102, 184, h=12)); q(txt('生氣', 115, 183.6, 4.8, 0, 'm', col=D)); q(txt('不要按！會死。<br>等牠變成愛心', 115, 190.4, 3.7))
    q(pic('fishman_82', 25, 137, h=29))
    return C, 'Noto Sans TC', '#1c1a18', svg(*o) + ''.join(t) + svg(*o2) + ''.join(t2)

def e(): return c('cream')   # c を、元のゲームの色で（紙＝ゲームの札のクリーム色）
def f(): return c('water')   # 同じく（紙＝ゲームの水の色）
def c(mode=''):
    P, T, N, L, W = (0xf5, 0x6f, 0xa8), (0x1f, 0xae, 0x9c), (0x2f, 0x56, 0x86), (0xc4, 0xdc, 0x3a), (0xf7, 0xf0, 0xe2)   # 主な色 2 つ、字、丸、紙
    if mode == 'cream': P, T, N, L, W = (0xf2, 0x6e, 0x12), (0x22, 0x9c, 0x88), (0x2a, 0x14, 0x08), (0xff, 0xd2, 0x3a), (0xff, 0xf8, 0xe8)
    if mode == 'water': P, T, N, L, W = (0xff, 0xf8, 0xe8), (0x2a, 0x14, 0x08), (0x2a, 0x14, 0x08), (0xff, 0xd2, 0x3a), (0x5d, 0xcd, 0xb7)
    TI = (0xff, 0x7d, 0x1e) if mode else N; RED = (0xa8, 0x10, 0x08) if mode == 'water' else (0xc8, 0x1e, 0x14) if mode else P; LF = (0xf2, 0xc8, 0x30) if mode else P; LE = N if mode else P
    OUT = f'-webkit-text-stroke:1.5mm {"#2a1408"};paint-order:stroke fill;' if mode else ''
    hx = lambda c: '#%02x%02x%02x' % c; o = []; p = o.append; t = []; q = t.append
    def ink(a, main):
        if mode: return a   # ゲームの色のまま
        # 絵を、少ない色のインクに置きかえる（オレンジ→その絵の色、暗い所→紺、明るい所→紙）
        import colorsys
        def f(z):
            if z[3] < 90: return (0, 0, 0, 0)
            h, s, v = colorsys.rgb_to_hsv(*(k / 255 for k in z[:3]))
            if v < .42: k = N
            elif s < .22 or (v > .93 and s < .38): k = W
            elif h < .02 or h > .9: k = P if main != P else N
            elif h < .13: k = main
            elif h < .4: k = L
            else: k = T
            return k + (255,)
        a = a.copy(); a.putdata([f(z) for z in a.getdata()]); return a
    q(f'<div style="left:8.5mm;top:1.2mm;font-size:40mm;line-height:1;{OUT}color:{hx(TI)};white-space:nowrap;font-weight:900;letter-spacing:2.6mm;font-family:Noto Sans TC">玩法</div>')
    p(f'<circle cx="122" cy="22" r="17.5" fill="{hx(L)}"{f' stroke="{hx(N)}" stroke-width=".9"' if mode else ''}/>'); q(txt('死法共', 104.5, 8.8, 5.6, 35, 'z', 'center', hx(N))); q(txt('40 種', 104.5, 16.2, 11.4, 35, 'm', 'center', hx(N), lh=1.1)); q(txt('來收集吧！', 104.5, 29.4, 4.6, 35, 'z', 'center', hx(N)))
    p(f'<path d="M7 45H141M7 46.4H141" stroke="{hx(T)}" stroke-width=".5"/>')
    s = '金魚一不小心就會死…'; q(txt(''.join(f'<span style="color:{hx((P, T)[i % 2])}">{z}</span>' for i, z in enumerate(s)), 7, 47.6, 12.6, 134, 'm', 'center', lh=1.2))
    G = ['overeat_130', 'moss_140', 'sushi_80', 'bubblegone_28', 'frozen_60', 'golden_130', 'poison_60', 'flower_60', 'burnt_18', 'floataway_36', 'skeleton_66', 'split_86', 'stone_120', 'fishman_130', 'possessed_92', 'boiled_210', 'dizzy_28', 'nowake_46', 'oldage_130', 'shock_12', 'photo_100', 'haircut_52', 'overpolished_32', 'kicked_18']
    cyc = (P, T, L, P, T, L)
    for i, n in enumerate(G):
        x, y = 7 + i % 8 * 16.9, 65 + i // 8 * 18.6; m = cyc[(i + i // 8 * 2) % 6]; q(pic(n, x, y, 15.4, 16.4, f=lambda a, m=m: ink(a, m)))
    dl = lambda x0, y0, x1, y1, c: p(f'<path d="M{x0} {y0}L{x1} {y1}" stroke="{hx(c)}" stroke-width="1.1" stroke-dasharray=".01 2.3" stroke-linecap="round"/>')
    dl(7, 123.5, 141, 123.5, P); dl(93, 127, 93, 163, T); dl(7, 166, 141, 166, T); dl(52, 169.5, 52, 205, P); dl(97, 169.5, 97, 205, P)
    H = lambda s, x, y, c, z=7: q(txt(s, x, y, z, 0, 'm', col=hx(c)))
    H('想要什麼，就按什麼！', 7, 125, P)
    for i, (b_, n) in enumerate((('food', '餵食'), ('clean', '清潔'), ('touch', '互動'), ('net', '撈起來'))):
        x = 16.5 + i * 21; p(dot(b_, x, 143.5, 7, hx(N), .8)); q(txt(n, x - 11, 152.4, 5.8, 22, 'z', 'center', hx(N)))
    H('訪客的記號', 97, 125, T)
    q(pic('heart', 97, 136, h=11)); q(txt('按黃色<br>變朋友', 109.4, 135.2, 4.8, 0, 'z', col=hx(N), lh=1.25)); q(pic('angry', 97, 150, h=11)); q(txt('不要按！<br>金魚會死', 109.4, 149.2, 4.8, 0, 'z', col=hx(RED), lh=1.25))
    q(pic('cat_58', 129.6, 137, 11.4, 25, f=lambda a: ink(a, P)))
    H('只有 15 次', 7, 168, T); q(txt('照顧滿 15 次，<br>一生就結束。', 7, 177.6, 5, 0, 'z', col=hx(N)))
    for i in range(15): p(f'<rect x="{7.4 + i % 8 * 5}" y="{192 + i // 8 * 6}" width="4" height="4.6" rx=".6" fill="{hx(LF) if i < 11 else "none"}" stroke="{hx(LE)}" stroke-width=".5"/>')
    H('死了就撈', 56, 168, P); q(txt('按綠色，<br>換下一隻。', 56, 177.6, 5, 0, 'z', col=hx(N))); q(pic('instant_60', 66, 191, 20, 14, f=lambda a: ink(a, P)))
    H('兩個一起按', 101, 168, T)
    for i, (b_, n) in enumerate((('food', '圖鑑'), ('clean', '選單'), ('touch', '音量'))):
        y = 182.5 + i * 8.6; p(dot(b_, 105, y, 3.2, hx(N), .5)); p(dot('net', 117, y, 3.2, hx(N), .5)); q(txt('＋', 108.4, y - 3, 4.8, 0, 'm', col=hx(N))); q(txt(n, 123, y - 3.9, 6, 0, 'z', col=hx(N)))
    return hx(W), 'Noto Sans TC', hx(N), svg(*o) + ''.join(t)

DIE20 = ('overeat_130', 'frozen_60', 'sushi_80', 'moss_140', 'fishman_130', 'poison_60', 'burnt_18', 'skeleton_66', 'flower_60', 'kicked_18',
         'golden_130', 'split_86', 'floataway_36', 'stone_120', 'photo_100', 'dizzy_28', 'bubblegone_28', 'oldage_130', 'shock_12', 'haircut_52')
def g(n8=True):   # c の構図のまま、話をしぼった案：死に方 20 匹（5 匹 × 4 段）と、ボタンと文字だけ。ドットの字は「ひどい」と言われてやめた。お客さんの段も外した
    ink, W, HD = '#2a1408', '#fff8e8', '#f26e12'; o = []; p = o.append; t = []; q = t.append
    q(f'<div style="left:8.5mm;top:1.2mm;font-size:40mm;line-height:1;-webkit-text-stroke:1.5mm {ink};paint-order:stroke fill;color:#ff7d1e;white-space:nowrap;font-weight:900;letter-spacing:2.6mm;font-family:Noto Sans TC">玩法</div>')
    p(f'<circle cx="122" cy="22" r="17.5" fill="#ffd23a" stroke="{ink}" stroke-width=".9"/>'); q(txt('死法共', 104.5, 10.4, 6, 35, 'z', 'center')); q(txt('40 種', 104.5, 18.6, 11, 35, 'm', 'center'))
    ph, fh, y0 = (18.6, 17, 46) if n8 else (22.2, 20, 46.5)
    for i, n in enumerate(DIE20): q(pic(n, 8 + i % 5 * 27.25, y0 + i // 5 * ph, 23, fh))
    y1 = 122.5 if n8 else 137.5; p(f'<path d="M7 {y1}H141" stroke="{HD}" stroke-width="1.1" stroke-dasharray=".01 2.3" stroke-linecap="round"/>')
    q(txt('怎麼死，看你怎麼照顧', 7, y1 + 1.6, 12.8, 134, 'm', 'center', HD))
    cy, r, z, ly = (152, 9.3, 7, 162.4) if n8 else (170.5, 12.5, 7.9, 184.6)
    for i, (b_, n) in enumerate((('food', '餵食'), ('clean', '清潔'), ('touch', '互動'), ('net', '死了就撈'))):
        x = 23 + i * 34; p(dot(b_, x, cy, r, ink, 1)); q(txt(n, x - 17, ly, z, 34, 'z', 'center'))
    if n8:   # 下の 4 つ：同時押し 3 つと、お客さんのハートの時の黄色
        for i, (b_, n) in enumerate((('food', '圖鑑'), ('clean', '選單'), ('touch', '音量'), ('heart', '交朋友'))):
            x = 23 + i * 34; y = 183; p(dot('touch' if b_ == 'heart' else b_, x + (8.4 if b_ == 'heart' else -8.4), y, 6, ink, .8))
            if b_ == 'heart': q(pic('heart', x - 15, y - 6.4, h=13.4))
            else: p(dot('net', x + 8.4, y, 6, ink, .8)); p(f'<path d="M{x - 1.5} {y}h3M{x} {y - 1.5}v3" stroke="{ink}" stroke-width=".9" stroke-linecap="round"/>')
            q(txt(n, x - 17, 190.6, 7, 34, 'z', 'center'))
    return W, 'Noto Sans TC', ink, svg(*o) + ''.join(t)
def h(): return g(False)

def i(tile=False):   # h をみがいた物：話は増やさず、下を水にして 2 つに分け、ボタンに絵を入れ、金魚の大きさをそろえる
    ink, W, HD, SEA = '#2a1408', '#fff8e8', '#f26e12', '#5dcdb7'; o = []; p = o.append; t = []; q = t.append
    q(f'<div style="left:8.5mm;top:1.2mm;font-size:40mm;line-height:1;-webkit-text-stroke:1.5mm {ink};paint-order:stroke fill;color:#ff7d1e;white-space:nowrap;font-weight:900;letter-spacing:2.6mm;font-family:Noto Sans TC">玩法</div>')
    p(f'<circle cx="122" cy="22" r="17.5" fill="#ffd23a" stroke="{ink}" stroke-width="1"/>'); q(txt('死法共', 104.5, 10.4, 6, 35, 'z', 'center')); q(txt('40 種', 104.5, 18.6, 11, 35, 'm', 'center'))
    cw, ch, y0 = 26.8, 21.4, 46
    for k, n in enumerate(DIE20):
        x, y = 7 + k % 5 * cw, y0 + k // 5 * ch; a = load(n); a = a.crop(a.getbbox())
        if tile: p(f'<rect x="{x + .6}" y="{y + .5}" width="{cw - 1.2}" height="{ch - 1}" rx="2.6" fill="{("#ffe08a", "#bfeadf")[(k + k // 5) % 2]}"/>')
        z = min((21 if tile else 23) / a.width, (17.4 if tile else 19.6) / a.height, math.sqrt((285 if tile else 340) / (a.width * a.height)))   # 広さをそろえる
        w, h_ = a.width * z, a.height * z; q(pic(a, x + (cw - w) / 2, y + (ch - h_) / 2, w=w))
    y1 = 137; d = f'M-22.25 {y1}' + ''.join(f'q4.8125 -3.4 9.625 0t9.625 0' for _ in range(10)) + 'V220H-22.25Z'
    p(f'<path d="{d}" fill="{SEA}" stroke="{ink}" stroke-width="1"/>')
    q(txt('怎麼死，看你怎麼照顧', 7, 141.4, 12.8, 134, 'm', 'center', ink))
    for k, (b_, n) in enumerate((('food', '餵食'), ('clean', '清潔'), ('touch', '互動'), ('net', '死了就撈'))):
        x, y, r = 23 + k * 34, 173.4, 12.4
        p(f'<circle cx="{x}" cy="{y + 2.4}" r="{r}" fill="{ink}" stroke="{ink}" stroke-width="1"/><circle cx="{x}" cy="{y}" r="{r}" fill="{BTN[b_]}" stroke="{ink}" stroke-width="1"/><path d="M{x - r * .8} {y - r * .12}A{r * .81} {r * .81} 0 0 1 {x - r * .12} {y - r * .8}" stroke="#fff" stroke-width="1.7" fill="none" stroke-linecap="round"/>')
        a = load('i_' + b_); a = a.crop(a.getbbox()); z = min(14 / a.width, 14 / a.height); q(pic(a, x - a.width * z / 2, y - a.height * z / 2, w=a.width * z)); q(txt(n, x - 17, 190.4, 7.9, 34, 'z', 'center'))
    return W, 'Noto Sans TC', ink, svg(*o) + ''.join(t)
def j(): return i(True)

def dots(D, shapes, M=3):   # 字を、今の字体の形のままドットにする（1 マス D mm。金魚の絵の細かさに近い）。字体そのものをドットの物に変えると「ひどい」と言われた
    import re
    from PIL import ImageChops, ImageDraw, ImageFilter, ImageFont
    S = 8; N = lambda v: round((v + M) / D); cv = Image.new('RGBA', (round((148 + 2 * M) / D), round((210 + 2 * M) / D)))   # M＝紙の外にはみ出して描く幅（mm）
    dr = ImageDraw.Draw(cv); hx = lambda c: tuple(int(c[k:k + 2], 16) for k in (1, 3, 5)) + (255,)
    base = get('noto-sans-tc'); css = {w: re.findall(r"url\(\./files/([^)]+?\.woff2)\).*?unicode-range: ([^;]+);", open(f'{base}/{w}.css').read(), re.S) for w in (700, 900)}
    def face(ch, w, px):
        if w == 'H': return ImageFont.truetype(os.path.expanduser('~/.cache/kingyo-fonts/Huninn-Regular.ttf'), px)
        for f, ur in css[w]:
            for r_ in ur.replace('U+', '').split(','):
                a, _, b = r_.strip().partition('-')
                if int(a, 16) <= ord(ch) <= int(b or a, 16): return ImageFont.truetype(f'{base}/files/{f}', px)
        raise SystemExit('字がない ' + ch)
    def word(s, cx, cy, n, w, col, gap=0, th=118, out=0, oc='', big=1):   # big＝マスを何倍に大きくするか
        n, gap = round(n / big), round(gap / big)
        #   # cx, cy＝字の並びのまん中（mm）、n＝1 字のマスの数
        a = Image.new('L', ((n * len(s) * 2) * S, n * 2 * S)); d_ = ImageDraw.Draw(a); x = n * S // 2
        for ch in s:
            f = face(ch, w, n * S)
            if ch != ' ': d_.text((x, int(n * 1.45 * S)), ch, font=f, fill=255, anchor='ls')
            x += round((f.getlength(ch) / S) + gap) * S if ch != ' ' else n * S // 4
        a = a.resize((a.width // S, a.height // S), Image.BOX).point(lambda v: 255 if v >= th else 0); a = a.crop(a.getbbox()); a = a.resize((a.width * big, a.height * big), 0)
        c_ = Image.new('L', (a.width + out * 2, a.height + out * 2)); c_.paste(a, (out, out)); a = b = c_; X, Y = N(cx) - a.width // 2, N(cy) - a.height // 2
        for m_ in range(out):   # ふち。十字と四角を交代に広げて、ななめの所もだいたい同じ太さにする（out＝細かいマスの数）
            b = b.filter(ImageFilter.MaxFilter(3)) if m_ % 2 else ImageChops.lighter(ImageChops.lighter(b, ImageChops.offset(b, 1, 0)), ImageChops.lighter(ImageChops.offset(b, -1, 0), ImageChops.lighter(ImageChops.offset(b, 0, 1), ImageChops.offset(b, 0, -1))))
        if out: cv.paste(Image.new('RGBA', a.size, hx(oc)), (X, Y), b)
        cv.paste(Image.new('RGBA', a.size, hx(col)), (X, Y), a)
    def disk(cx, cy, r, c):
        X, Y, q_ = (cx + M) / D, (cy + M) / D, r / D
        for y in range(int(Y - q_ - 1), int(Y + q_ + 2)):
            for x in range(int(X - q_ - 1), int(X + q_ + 2)):
                if 0 <= x < cv.width and 0 <= y < cv.height and (x + .5 - X) ** 2 + (y + .5 - Y) ** 2 <= q_ * q_: cv.putpixel((x, y), hx(c))
    return cv, word, disk, dr, hx
SWAP = {'haircut_52': 'possessed_92', 'fishman_130': 'boiled_210', 'kicked_18': 'bug_82'}   # ユーザーの希望で外した死に方（カニ・人になる・エビ）→ 代わり
TB = (2, 3)   # 題「玩法」のマスの大きさ（ほかの字の何倍か）と、ふちの太さ（細かいマス 0.35mm の数）
def k(shapes=False, D=.35, top=False):   # i の字をドットに。shapes＝丸・波・ボタンも同じ細かさのドットにする（l）
    ink, W, SEA = '#2a1408', '#fff8e8', '#5dcdb7'; cv, word, disk, dr, hx = dots(D, shapes); o = []; p = o.append; t = []; q = t.append; f = lambda mm: round(mm / D)
    if shapes:
        cy = 26 if top else 22; disk(122, cy, 18, ink); disk(122, cy, 17, '#ffd23a')
        for x in range(cv.width):
            y = round(((153 if top else 137) + 3 - 1.7 * math.sin((x * D + 19.25 - 3) / 19.25 * 2 * math.pi)) / D); dr.line((x, y - 1, x, y + 1), hx(ink)); dr.line((x, y + 2, x, cv.height), hx(SEA))
    else:
        p(f'<circle cx="122" cy="22" r="17.5" fill="#ffd23a" stroke="{ink}" stroke-width="1"/>')
        p(f'<path d="M-22.25 137{"q4.8125 -3.4 9.625 0t9.625 0" * 10}V220H-22.25Z" fill="{SEA}" stroke="{ink}" stroke-width="1"/>')
    word('玩法', 51.5 if top else 49.5, 23, f(40), 900, '#ff7d1e', gap=f(6.8 if top else 2.5), out=TB[1] if top else max(1, f(.9)), oc=ink, big=TB[0] if top else 1)
    up = 4 if top else 0; word('死法共', 122, 14.2 + up, f(6.5), 'H', ink, gap=1, th=100); word('40種' if top else '40 種', 122, 25.6 + up, f(12 if top else 11.2), 700, ink, gap=1 if top else 0, th=145)
    word('怎麼死，看你怎麼照顧', 51.7 if top else 74, 49.4 if top else 149.6, f(8.4 if top else 12.8), 'H' if top else 700, ink, gap=1 if top else 0, th=116 if top else 118)
    cw, ch, y0 = 26.8, 23.1 if top else 21.4, 56.4 if top else 46
    for m, n in enumerate([SWAP.get(v, v) for v in DIE20] if top else DIE20):
        x, y = 7 + m % 5 * cw, y0 + m // 5 * ch; a = load(n); a = a.crop(a.getbbox()); a = a.transpose(Image.FLIP_TOP_BOTTOM) if top and n == 'oldage_130' else a; z = min(23.6 / a.width, (20.8 if top else 19.6) / a.height, math.sqrt((375 if top else 340) / (a.width * a.height))); q(pic(a, x + (cw - a.width * z) / 2, y + (ch - a.height * z) / 2, w=a.width * z))
    for m, (b_, n) in enumerate((('food', '餵食'), ('clean', '清潔'), ('touch', '互動'), ('net', '撈網' if top else '死了就撈'))):
        x, y, r = 23 + m * 34, 174.6 if top else 173.4, 13.2 if top else 12.4
        if shapes:
            disk(x, y + 2.5, r + .5, ink); disk(x, y, r + .5, ink); disk(x, y, r - .5, BTN[b_])
            for g_ in range(190, 256): dr.rectangle([int((v + 3) / D) + u for u in (0, 3) for v in (x + r * .84 * math.cos(math.radians(g_)), y + r * .84 * math.sin(math.radians(g_)))], hx('#ffffff'))
        else:
            p(f'<circle cx="{x}" cy="{y + 2.4}" r="{r}" fill="{ink}" stroke="{ink}" stroke-width="1"/><circle cx="{x}" cy="{y}" r="{r}" fill="{BTN[b_]}" stroke="{ink}" stroke-width="1"/><path d="M{x - r * .8} {y - r * .12}A{r * .81} {r * .81} 0 0 1 {x - r * .12} {y - r * .8}" stroke="#fff" stroke-width="1.7" fill="none" stroke-linecap="round"/>')
        a = load('i_' + b_); a = a.crop(a.getbbox()); z = (15.2 if top else 14) / max(a.width, a.height); q(pic(a, x - a.width * z / 2, y - a.height * z / 2, w=a.width * z)); word(n, x, 197.2 if top else 195.4, f(8), 'H', ink, th=96)
    return W, 'Noto Sans TC', ink, svg(*o) + pic(cv, -3, -3, w=154) + ''.join(t)
def l(): return k(True)
def m(): return k(True, top=True)   # l の、スローガンを題の下に上げて、下をボタンだけにした物。カニの死に方は外した

def big_fish(w):   # QR の紙の大きな金魚。前からある細かい絵（見上げている金魚）を左右反転し、横 w マスのドットにして、ゲームの金魚の色にそろえる
    from PIL import ImageDraw
    pal = [(42, 20, 8), (245, 130, 30), (255, 205, 160), (230, 60, 40), (255, 255, 255)]; src = [(12, 3, 3), (255, 138, 25), (255, 197, 155), (252, 52, 25), (255, 255, 255)]
    a = Image.open('../firmware/art/ref_gpt/style_ref_goldfish.png').convert('RGB').crop((770, 55, 1070, 335)); W_, H_ = a.size
    near = lambda p: min(range(5), key=lambda i: sum((u - v) ** 2 for u, v in zip(p, src[i])))
    k_ = Image.new('L', a.size); k_.putdata([near(p) for p in a.getdata()])
    ImageDraw.floodfill(k_, (0, 0), 9)   # 外の白
    ImageDraw.floodfill(k_, (W_ - 1, H_ - 1), 9); m_ = k_.point(lambda v: 0 if v == 9 else 255); ImageDraw.floodfill(m_, (150, 80), 128)   # つながった体だけ（エサと線は外れる）
    k_ = Image.composite(k_, Image.new('L', a.size, 9), m_.point(lambda v: 255 if v == 128 else 0)); k_ = k_.crop(m_.point(lambda v: 255 if v == 128 else 0).getbbox()).transpose(Image.FLIP_LEFT_RIGHT)
    h = round(w * k_.height / k_.width); L_ = {v: k_.point(lambda q, v=v: 255 if q == v else 0).resize((w, h), Image.BOX).load() for v in (0, 1, 2, 3, 4, 9)}; o = Image.new('RGBA', (w, h)); g_ = {}
    for y in range(h):
        for x in range(w):
            g_[x, y] = max(L_, key=lambda n_: L_[n_][x, y] * (1.15 if n_ == 0 else 1))
    nb = lambda x, y: [(x + i, y + j) for i, j in ((1, 0), (-1, 0), (0, 1), (0, -1)) if (x + i, y + j) in g_]
    while True:   # 黒いふちの外に残った色（にじみ）をけずる
        z = [p for p, v in g_.items() if v not in (0, 9) and any(g_[q] == 9 for q in nb(*p))]
        if not z: break
        for p in z: g_[p] = 9
    seen = set()
    for p0 in list(g_):   # 色の小さいかけらを、まわりで一番多い色にする
        if p0 in seen or g_[p0] == 9: continue
        st, c = [p0], {p0}
        while st:
            for q in nb(*st.pop()):
                if q not in c and g_[q] == g_[p0]: c.add(q); st.append(q)
        seen |= c
        if len(c) < 30:
            e = [g_[q] for p in c for q in nb(*p) if q not in c]; v = 4 if 4 in e else max(set(e), key=e.count)
            for p in c: g_[p] = v
    for p, v in g_.items():
        if v != 9: o.putpixel(p, pal[v] + (255,))
    return o
def web(text=True):   # ウェブ版の QR の紙（web_A6.pdf。寸法は A5 のつもりで書き、最後に A6 へ縮める。だから下の mm は紙の上では約 0.71 倍）。ユーザーの手描きの下がきの通り：水から顔を出した大きな金魚が、もくもくの雲で QR を思いうかべている。文は「用手機也能玩！」（決定版は文字あり）。全部 0.9mm のドット
    D = .9; ink, W, SEA = '#2a1408', '#fff8e8', '#5dcdb7'; cv, word, disk, dr, hx = dots(D, True, M := 6.6); N = lambda v: round((v + M) / D); f = lambda mm: round(mm / D)
    CX, CY, QM = 74, 57, 2.3; QS = QM * 33   # QR のまん中と、1 つの大きさ（mm）。33×33 で約 76mm 角
    bumps = [(15, 33.4, 24), (50, 51.4, 48), (98, 51.4, 48), (132, 39.4, 24), (136, 98, 20), (99, 81.5, 46), (49, 81.5, 46), (14, 101, 23)]   # 雲。左右だけ紙からはみ出し、上は紙のはしの近くまで（ユーザーの下がき 4 枚目＋「上をもう少し上げて」）
    for u, c in ((1.8, ink), (0, '#ffffff')):
        for x, y, r in bumps: disk(x, y, r + u, c)
        for x, y, r in ((104.4, 141.9, 9), (87.3, 160.8, 6.3)): disk(x, y, r + u, c)   # 頭から雲への小さい丸
    dr.rectangle([0, N(38), cv.width, N(92)], fill=hx('#ffffff'))
    dr.rectangle([N(24), N(20), N(124), N(116)], fill=hx('#ffffff'))   # 雲の中に残る線のかけらを消す
    qz = QS / 2 + QM * 4; assert set(cv.crop((N(CX - qz), N(CY - qz), N(CX + qz), N(CY + qz))).getdata()) == {hx('#ffffff')}, 'QR のまわりの白い所（4 つ分）が足りない'
    a = Image.open('qr.png').convert('L').resize((41, 41), Image.BOX).crop((4, 4, 37, 37)); qr = Image.new('RGBA', (33, 33)); qr.putdata([hx(ink) if v < 128 else (0, 0, 0, 0) for v in a.getdata()])
    b = big_fish(108); sea = [hx(c) for c in ('#e6fff7', '#8fe3d1', '#5dcdb7', '#45b39f')]; wave = [0, 0, 0, 1, 1, 1, 1, 0, 0, 0, -1, -1, -1, -1]
    T0 = N(177) // 2; FX, FY, R, B = 14, 187, 53, 9   # 奥の水面の高さと、頭が水面をつきぬけるだ円（まん中 FX, FY、横 R、手前へのふくらみ B。mm）
    cell = lambda X, Y, c: dr.rectangle([X * 2, Y * 2, X * 2 + 1, Y * 2 + 1], fill=c)   # 水は 1.8mm の四角いドット
    mm = lambda V: (V * 2 + 1) * D - M; ring = lambda X, Y, k_: math.hypot((mm(X) - FX) / (R + 11 * k_), (mm(Y) - FY) / (B + 4.5 * k_)); inn = lambda X, Y, k_: ring(X, Y, k_) <= 1
    edge = lambda X, Y, k_: inn(X, Y, k_) and not all(inn(X + i, Y + j, k_) for i, j in ((1, 0), (-1, 0), (0, 1), (0, -1)))
    def water(X, Y):
        k_ = Y - T0 - wave[(X - 2) % len(wave)]; e = (X + Y) % 2
        return None if k_ < 0 else hx(ink) if k_ == 0 else sea[0] if k_ == 1 else sea[1] if k_ < 5 or (k_ == 5 and e) else sea[2]
    grid = [(X, Y) for X in range(cv.width // 2 + 1) for Y in range(T0 - 1, cv.height // 2 + 1)]
    for X, Y in grid:   # 金魚の後ろの水面
        c = water(X, Y)
        if c: cell(X, Y, sea[0] if Y > T0 + 2 and (edge(X, Y, 1)) else c)
    cv.paste(b, (N(70.4) - b.width, N(130)), b)
    for X, Y in grid:   # 頭より手前の水と、頭のまわりの白いあわ・波紋
        if mm(Y) <= FY or (inn(X, Y, 0) and not edge(X, Y, 0)): continue
        c = water(X, Y); cell(X, Y, sea[0] if edge(X, Y, 0) or edge(X, Y, 1) else c)
    out = pic(cv, -M, -M, w=cv.width * D) + pic(qr.resize((330, 330), 0), CX - QS / 2, CY - QS / 2, w=QS)
    if text:   # QR の下に 1 行。字だけ 0.3mm のドット（0.9mm だと「機」がつぶれる）
        c2, w2, *_ = dots(.3, True); w2('用手機也能玩!', 74, 100, round(10.5 / .3), 700, ink, gap=1, th=220); t_ = c2.crop(c2.getbbox()); w_ = t_.width * .3; out += pic(t_, CX - w_ / 2, 107.8 - t_.height * .3 / 2, w=w_)
    return W, 'Noto Sans TC', ink, out

def d():
    B, F, L = '#4f74c0', '#dbe6f7', '#bfd2f0'; o = []; p = o.append; t = []; q = t.append; S = .55
    ln = lambda *a: [p(shape(f'M{x0} {y0}Q{(x0 + x1) / 2 + R.uniform(-.3, .3)} {(y0 + y1) / 2 + R.uniform(-.3, .3)} {x1} {y1}', 'none', B, S)) for x0, y0, x1, y1 in a]
    p(shape(rr(5, 5, 138, 200, 1, .15), 'none', B, .7)); q(txt('履歷表', 14, 9, 10.5, 0, 'h', col=B)); q(txt('（遊戲說明）', 48, 14, 5, 0, 'h', col=B))
    lab = lambda s, x, y, z=4: q(txt(s, x, y, z, 0, 'h', col=B)); ent = lambda s, x, y, z=6.2, **k: q(txt(s, x, y, z, 0, 'w', **k))
    p(shape(rr(14, 25, 84, 44, .4, .12), '#fff', B, S)); ln((14, 40, 98, 40), (14, 50, 98, 50), (14, 60, 98, 60), (56, 40, 56, 50))
    lab('姓名', 17, 30); ent('金　魚', 36, 26.6, 10.5); lab('種類', 17, 42.4); ent('金魚', 31, 40.8); lab('壽命', 59, 42.4); ent('照顧 15 次', 69.5, 41.6, 5.4); lab('住址', 17, 52.4); ent('你面前的水槽', 31, 50.8); lab('專長', 17, 62.4); ent('死（共 40 種）', 31, 60.8, col='#c81e14')
    p(f'<rect x="102" y="20" width="32" height="49" fill="#5dcdb7"/>'); q(pic('fishman_82:bust', 103, 20.3, 30, 48.4)); p(shape(rr(102, 20, 32, 49, .3, .1), 'none', B, .8))
    y0 = 74; rows = [('肚子餓的時候', 'food', '請按紅色，餵我吃飯'), ('水髒的時候', 'clean', '請按藍色，幫我打掃'), ('想玩的時候', 'touch', '請按黃色，陪我玩'), ('死掉的時候', 'net', '請按綠色，撈我出來'), ('喜歡的訪客', 'heart', '有愛心的。請按黃色'), ('害怕的訪客', 'angry', '生氣的。按了我會死！')]
    h = 12; p(shape(rr(14, y0, 120, h * 6 + 21, .4, .12), '#fff', B, S)); p(f'<rect x="14.2" y="{y0 + .2}" width="33.6" height="{h * 6}" fill="{L}"/>'); ln((48, y0, 48, y0 + h * 6))
    for i, (l, c_, s) in enumerate(rows):
        y = y0 + i * h; ln((14, y + h, 134, y + h)); q(txt(l, 16, y + 3.4, 4.5, 0, 'h', col=B))
        if c_ in BTN: p(dot(c_, 56, y + 6, 4)); q(pic('i_' + c_, 123.4, y + 1.8, 9, 8.4))
        else: q(pic(c_, 50.8, y + 1, 10.4, 10))
        ent(s, 63.5, y + 1.8)
    y = y0 + h * 6; ln((48, y, 48, y + 21)); p(f'<rect x="14.2" y="{y + .2}" width="33.6" height="20.6" fill="{L}"/>'); q(txt('兩個一起按', 16, y + 7.4, 4.5, 0, 'h', col=B)); ln((14, y + 21, 134, y + 21))
    for i, (b_, n) in enumerate((('food', '圖鑑'), ('clean', '選單'), ('touch', '音量'))):
        x = 53.5 + i * 28; p(dot(b_, x, y + 7, 3.1)); p(dot('net', x + 11.5, y + 7, 3.1)); q(txt('＋', x + 3.4, y + 4, 4.6, 0, 'w')); q(txt(n, x - 4, y + 11, 5.8, 20, 'w', 'center'))
    p(shape(rr(14, 171, 120, 29, .4, .12), '#fff', B, S)); lab('本人希望', 17, 173); ent('請好好照顧我，', 20, 178.6, 8); ent('讓我死得精彩一點！', 20, 188.4, 8); q(pic('possessed_92', 105, 176, 26, 21))
    return F, 'Iansui', INK, svg(*o) + ''.join(t)

FD = glob.glob(os.path.expanduser('~/.cache/kingyo-fonts/npm/fontsource-*/package'))
get = lambda n: next(f for f in FD if n in f)
links = ''.join(f'<link rel="stylesheet" href="file://{get(n)}/{c_}.css">' for n, c_ in (('iansui', '400'), ('noto-sans-tc', '400'), ('noto-sans-tc', '700'), ('noto-sans-tc', '900'), ('dela', '400')))
FINAL = 'final' in sys.argv; names = ['m', 'web'] if FINAL else [n for n in sys.argv[1:] if n in 'abcdefghijklm'] or list('abcdefghijklm')
hu = os.path.expanduser('~/.cache/kingyo-fonts/Huninn-Regular.ttf')
PAPER = {'web': (105, 148, 105 / 148, 1)}   # 名前: (幅, 高さ, 縮める率, 下へずらす mm)。書いていない物は A5。1mm 下げるのは、雲の上の線を切り口から離すため
for n in names:
    PW, PH, Z, DY = PAPER.get(n, (148, 210, 1, 0))
    bg, font, ink, body = globals()[n]()
    open(f'/tmp/kingyo_idea_{n}.html', 'w', encoding='utf-8').write(f'''<!doctype html><html lang="zh-Hant-TW"><meta charset="utf-8">{links}<style>
@font-face {{ font-family: H; src: url(file://{hu}); }} @page {{ size: {PW + 6}mm {PH + 6}mm; margin: 0; }} * {{ box-sizing: border-box; margin: 0; }} html {{ overflow: hidden; background: {bg}; }}
body {{ width: {PW + 6}mm; height: {PH + 6}mm; position: relative; overflow: hidden; background: {bg}; color: {ink}; font-family: '{font}', H; print-color-adjust: exact; }}
main {{ position: absolute; left: 3mm; top: {3 + DY * Z:.3f}mm; width: 148mm; height: 210mm;{f' transform: scale({Z:.6f}); transform-origin: 0 0;' if Z != 1 else ''} }} main > * {{ position: absolute; display: block; }} img {{ image-rendering: pixelated; }}
.b {{ text-shadow: .035em 0 0 currentColor, -.02em 0 0 currentColor, 0 .03em 0 currentColor; }} .w {{ font-family: Iansui; color: #2b2622; text-shadow: .02em 0 0 currentColor; }} .h {{ font-family: H; }}
.z {{ font-family: H; font-weight: 400; text-shadow: .018em 0 0 currentColor; }}   /* 小さい字：ゲームと同じ丸い字体。太字にしない（つぶれるので） */
.k {{ font-weight: 900; }} .m {{ font-weight: 700; }} .v {{ writing-mode: vertical-rl; }} u {{ text-decoration-color: #f0483a; text-decoration-thickness: .6mm; text-underline-offset: 1mm; }} .hl {{ background: linear-gradient(transparent 62%, #ffd23a 62%); }}
</style><body><main>{body}</main>''')
subprocess.run(['node', '-e', f'''const {{chromium}}=require('playwright');(async()=>{{const k=96/25.4,S={json.dumps({n: PAPER.get(n, (148, 210))[:2] for n in names})};const b=await chromium.launch();await Promise.all({names}.map(async n=>{{const p=await b.newPage({{viewport:{{width:582,height:816}},deviceScaleFactor:2}});await p.goto('file:///tmp/kingyo_idea_'+n+'.html');await p.evaluate(()=>document.fonts.ready);
console.log(n,'紙の外に出た字',await p.evaluate(()=>{{const k=96/25.4;return [...document.querySelectorAll('main>div')].filter(e=>{{const r=e.getBoundingClientRect();return r.left<5*k||r.right>149.5*k||r.top<3*k||r.bottom>213.5*k}}).map(e=>e.textContent)}}));
await p.screenshot({{path:'ideas/howto_'+n+'.png',clip:{{x:11.34,y:11.34,width:S[n][0]*k,height:S[n][1]*k}}}});await p.pdf({{path:'ideas/howto_'+n+'.pdf',width:S[n][0]+6+'mm',height:S[n][1]+6+'mm',printBackground:true,pageRanges:'1'}})}}));await b.close()}})()'''], check=True)
if FINAL:
    from pypdf import PdfReader, PdfWriter
    from pypdf.generic import RectangleObject
    for src, out, prev, ti in (('m', 'howto_A5.pdf', 'preview_howto.png', 'how to play'), ('web', 'web_A6.pdf', 'preview_web.png', 'web version')):
        PW, PH, *_ = PAPER.get(src, (148, 210)); MM = 72 / 25.4; w = PdfWriter(clone_from=PdfReader(f'ideas/howto_{src}.pdf')); p = w.pages[0]; H = float(p.mediabox.height)
        p.bleedbox = RectangleObject((0, H - (PH + 6) * MM, (PW + 6) * MM, H)); p.trimbox = RectangleObject((3 * MM, H - (PH + 3) * MM, (PW + 3) * MM, H - 3 * MM))
        w.add_metadata({'/Title': f'Bye Bye Goldfish {ti} {out[-6:-4]}'}); w.write(out)
        subprocess.run(['pdftoppm', '-r', '300', '-png', '-singlefile', out, '/tmp/kingyo_howto'], check=True)
        im = Image.open('/tmp/kingyo_howto.png'); k = 300 / 25.4; im.crop([round(v * k) for v in (3, 3, PW + 3, PH + 3)]).save(prev)
