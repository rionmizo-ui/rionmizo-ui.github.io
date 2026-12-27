# perfboard.py — 穴あき基板（J-2。30 列 × 30 段）の配置と線。つながりを調べて、配置図 SVG を書き出す
#   python3 perfboard.py <表.svg> <裏.svg>
# 列 c1〜c30 は左から、段 r1〜r30 は上から（部品をのせた面を正面から見た番号）。基板の形とピンの穴は 2026-12-24 の写真から数えた。銅は両面で、同じ模様
import sys
W = 30
ESP = ['GND', '5Vin', '14', '13', '12', '11', '10', '9', '46', '3', '8', '18', '17', '16', '15', '7', '6', '5', '4', 'RST', '3V3', '3V3']  # r19 の c1〜c22
AMP = ['LRC', 'BCLK', 'DIN', 'GAIN', 'SD', 'GND', 'Vin']   # r14 の c24〜c30。字の面が上、本体は上（r8〜r13）へのびる（Vin を左にすると、本体が ESP32 の先に当たりそう。2026-12-27 に直した）
R_3V3, R_GND = 15, 16
PINS = {(i + 1, 19): 'ESP ' + n for i, n in enumerate(ESP)} | {(24 + i, 14): 'AMP ' + n for i, n in enumerate(AMP)} | {(3, 16): '端子 −', (2, 17): '端子 ＋'}
# ESP32 の側は r18 に入れる（r17 をあけて、となりの GND の列にはんだが広がらないように。2026-12-27 の 1 枚目で、3V3 と GND のショートを疑ったため）
# 基板の上の線：番号, 始まり, 終わり, 色, 何の線か
WIRES = [(1, (1, 18), (1, 16), '#222', 'ESP32 GND → GND の列'), (2, (22, 18), (22, 15), '#d22', 'ESP32 3V3 → 3V3 の列'),
         (3, (30, 13), (30, 15), '#d22', 'アンプ Vin → 3V3 の列'), (4, (28, 13), (28, 15), '#d22', 'アンプ SD → 3V3 の列'),
         (5, (29, 13), (29, 16), '#222', 'アンプ GND → GND の列'), (6, (26, 13), (17, 18), '#28c', 'アンプ DIN → 6'),
         (7, (25, 13), (19, 18), '#a3c', 'アンプ BCLK → 4'), (8, (24, 13), (18, 18), '#e80', 'アンプ LRC → 5')]
# 外の部品から来る線：部品, ピン, 穴
OUT = [('画面', 'VCC', (4, 15)), ('画面', 'GND', (5, 16)), ('画面', 'CS', (7, 18)), ('画面', 'RESET', (8, 18)), ('画面', 'DC/RS', (11, 18)), ('画面', 'MOSI', (6, 18)),
       ('画面', 'SCK', (5, 18)), ('画面', 'LED', (6, 15)), ('画面', 'MISO', (4, 18)),
       ('赤', 'OUT', (12, 18)), ('水色', 'OUT', (13, 18)), ('黄', 'OUT', (14, 18)), ('緑', 'OUT', (15, 18))]
OUT += [(b, 'VCC', (12 + 2 * i, 15)) for i, b in enumerate(['赤', '水色', '黄', '緑'])] + [(b, 'GND', (13 + 2 * i, 16)) for i, b in enumerate(['赤', '水色', '黄', '緑'])]
WANT = {'画面 VCC': 'ESP 3V3', '画面 LED': 'ESP 3V3', '画面 GND': 'ESP GND', '画面 CS': 'ESP 10', '画面 RESET': 'ESP 9', '画面 DC/RS': 'ESP 8', '画面 MOSI': 'ESP 11', '画面 SCK': 'ESP 12', '画面 MISO': 'ESP 13',
        '赤 OUT': 'ESP 18', '水色 OUT': 'ESP 17', '黄 OUT': 'ESP 16', '緑 OUT': 'ESP 15', 'AMP Vin': 'ESP 3V3', 'AMP SD': 'ESP 3V3', 'AMP GND': 'ESP GND', 'AMP DIN': 'ESP 6', 'AMP BCLK': 'ESP 4', 'AMP LRC': 'ESP 5',
        '端子 ＋': 'ESP 5Vin', '端子 −': 'ESP GND'} | {f'{b} {p}': n for b in ['赤', '水色', '黄', '緑'] for p, n in (('VCC', 'ESP 3V3'), ('GND', 'ESP GND'))}

def check(low=29):   # low：ESP32 の下の列の段
    up = {}
    def f(x):
        while up.setdefault(x, x) != x: x = up[x]
        return x
    def join(a, b): up[f(a)] = f(b)
    for c in range(1, W + 1):
        for r0 in (2, 7, 12, 17, 22, 27): join((c, r0), (c, r0 + 1)); join((c, r0), (c, r0 + 2))
    for rows, name in (((5, 10, 15, 20, 25), 'L'), ((6, 11, 16, 21, 26), 'R')):
        for r in rows:
            for c in range(1, W + 1): join((c, r), name)
    for r in (1, 2): join((1, r), 'L')      # 端の 1 列だけ、太い線につながっている
    for r in (27, 30): join((W, r), 'R')
    for _, p, q, *_ in WIRES: join(p, q)
    pins = dict(PINS) | {(1, low): 'ESP GND', (2, low): 'ESP GND', (22, low): 'ESP GND'} | {(c, low): f'ESP 下{c}' for c in range(3, 22)}
    nets = {}
    for h, n in pins.items(): nets.setdefault(f(h), set()).add(n)
    used = [h for h in pins] + [x for w in WIRES for x in w[1:3]] + [h for *_, h in OUT]
    assert len(used) == len(set(used)), '同じ穴を 2 回使っている'
    for d, p, h in OUT: nets.setdefault(f(h), set()).add(f'{d} {p}')
    for s in nets.values(): assert len({n for n in s if n.startswith('ESP')}) <= 1, f'ショート {s}'
    for a_, b_ in WANT.items(): assert any(a_ in s and b_ in s for s in nets.values()), f'つながっていない {a_} {b_}'
check()
print('OK：つながり', len(WANT), '本・ショートなし')

def draw(back):
    S, X0, Y0 = 34, 70, 110
    X = lambda c: X0 + ((W - c) if back else (c - 1)) * S
    L_, R_ = min(X(1), X(W)), max(X(1), X(W))   # 図の左端・右端
    Y = lambda r: Y0 + (r - 12) * S
    o = []; a = o.append
    T = lambda x, y, s, z=13, fill='#222', an='middle', ex='': a(f'<text x="{x}" y="{y}" font-size="{z}" fill="{fill}" text-anchor="{an}" {ex}>{s}</text>')
    w, h = R_ + 60, Y(21) + 300
    a(f'<svg xmlns="http://www.w3.org/2000/svg" width="{w}" height="{h}" font-family="Noto Sans CJK JP,IPAGothic,sans-serif"><rect width="100%" height="100%" fill="#fff"/>')
    T(L_ - 40, 32, ('裏から見た図（はんだづけする面。左右が逆。r12〜r21 だけ）' if back else '表から見た図（部品をのせた面。r12〜r21 だけ）'), 20, an='start', ex='font-weight="bold"')
    T(L_ - 40, 56, '丸い数字＝基板の上の線の番号。色のついた穴＝外の部品の線を入れる所', 14, '#555', 'start')
    a(f'<rect x="{L_-36}" y="{Y(12)-20}" width="{S*29+72}" height="{S*9+40}" fill="#e9c98a"/>')
    for c in range(1, W + 1):
        T(X(c), Y(12) - 26, c, 11, '#777')
        for r0 in (12, 17): a(f'<rect x="{X(c)-9}" y="{Y(r0)-9}" width="18" height="{2*S+18}" rx="9" fill="#fff"/>')
    for r, col, n in ((15, '#ffd9d9', '3V3'), (16, '#cfd3d8', 'GND'), (20, '#fff', ''), (21, '#fff', '')):
        a(f'<rect x="{L_-10}" y="{Y(r)-9}" width="{29*S+20}" height="18" rx="9" fill="{col}"/>')
        if n: T(R_ + 20, Y(r) + 5, n, 13, '#b00' if n == '3V3' else '#222', 'start', 'font-weight="bold"')
    for r in range(12, 22): T(L_ - 42, Y(r) + 4, f'r{r}', 11, '#777', 'end')
    a(f'<rect x="{min(X(1), X(22))-14}" y="{Y(19)-13}" width="{21*S+28}" height="{S*2+34}" fill="#222" opacity=".88"/>')
    a(f'<rect x="{min(X(24), X(30))-13}" y="{Y(14)-13}" width="{6*S+26}" height="26" fill="#40266b" opacity=".9"/>')
    a(f'<path d="M{X(2)} {Y(17)} L{X(3)} {Y(16)}" stroke="#4a9" stroke-width="30" stroke-linecap="round" opacity=".6"/>')
    for c in range(1, W + 1):
        for r in range(12, 22): a(f'<circle cx="{X(c)}" cy="{Y(r)}" r="3.5" fill="#555"/>')
    for i, n in enumerate(ESP): a(f'<circle cx="{X(i+1)}" cy="{Y(19)}" r="6" fill="#ddd"/>'); T(X(i + 1), Y(19) + 25, n, 12, '#fff')
    T(X(11), Y(19) + 60, 'ESP32（表にある。USB の口が右）' if back else 'ESP32（USB の口が左）', 15, '#fff')
    for i, n in enumerate(AMP): a(f'<circle cx="{X(24+i)}" cy="{Y(14)}" r="6" fill="#ddd"/>')
    for i, n in enumerate(AMP): T(X(24 + i), Y(12) - 42, n, 11, '#40266b')
    T(X(21), Y(12) - 42, 'アンプのピン（r14）', 12, '#40266b')
    for c_, r_, t_ in ((3, 16, '−'), (2, 17, '＋')): a(f'<circle cx="{X(c_)}" cy="{Y(r_)}" r="10" fill="#063"/>'); T(X(c_), Y(r_) + 5, t_, 15, '#fff')
    COL = {'画面': '#28c', '赤': '#e33', '水色': '#3bd', '黄': '#db0', '緑': '#3a4'}
    for d, p, hh in OUT: a(f'<circle cx="{X(hh[0])}" cy="{Y(hh[1])}" r="8" fill="{COL[d]}" stroke="#fff"/>')
    for n, p, q, col, _ in WIRES:
        x1, y1, x2, y2 = X(p[0]), Y(p[1]), X(q[0]), Y(q[1])
        if n >= 6: d = f'M{x1} {y1} C{x1-60*(-1 if back else 1)} {Y(15)+(n-6)*10} {x2+60*(-1 if back else 1)} {Y(15)+(n-6)*10} {x2} {y2}'
        else: d = f'M{x1} {y1} C{x1+16} {y1} {x2+16} {y2} {x2} {y2}'
        a(f'<path d="{d}" fill="none" stroke="{col}" stroke-width="3.5" opacity=".85"/>')
        for x, y in ((x1, y1), (x2, y2)): a(f'<circle cx="{x}" cy="{y}" r="8.5" fill="{col}"/>'); T(x, y + 4, n, 11, '#fff')
    y = Y(21) + 62; T(L_ - 40, y, '基板の上の線', 15, an='start', ex='font-weight="bold"'); T(L_ + 408, y, '外から来る線（穴）', 15, an='start', ex='font-weight="bold"')
    H = lambda t: f'c{t[0]} r{t[1]}'
    for i, (n, p, q, col, s) in enumerate(WIRES): T(L_ - 40, y + 24 + i * 22, f'{n}　{H(p)} → {H(q)}　{s}', 14, col, 'start')
    for j, dev in enumerate(['画面', '赤', '水色', '黄', '緑']):
        L = [(p, hh) for d, p, hh in OUT if d == dev]
        for k in range(0, len(L), 5): 
            yy = y + 24 + ((k // 5) if j == 0 else j + 1) * 24
            T(L_ + 408, yy, (f'{dev}　' if not k else '　　　') + '　'.join(f'{p}＝{H(hh)}' for p, hh in L[k:k + 5]), 13, '#222', 'start')
    a('</svg>')
    return ''.join(o)
for path, back in zip(sys.argv[1:3], (False, True)): open(path, 'w', encoding='utf-8').write(draw(back))
