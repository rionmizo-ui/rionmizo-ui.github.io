# case3d.py — 箱（縦長の携帯機。前と背中の 2 つ）を寸法から作る。pip install cadquery vtk
#   python3 case3d.py draft <出力先>   仮の寸法でも動く。確認の絵（PNG）だけを出す。STL は出さない
#   python3 case3d.py fit   <出力先>   ためし片の STL（ボタン・スイッチ・画面・ケーブルの穴だけ）。使う寸法がすべて実測の時だけ
#   python3 case3d.py final <出力先>   本番の STL（前・背中）。すべて実測の時だけ
# 直す所は下の DIM だけ。実物を測ったら値を書きかえ、True（実測）にする。単位 mm
# 向き：x＝正面から見て右、y＝上、z＝正面の外側が 0 で、背中へ向かって増える
import sys, pathlib
import cadquery as cq

DIM = {  # 名前: (値, 実測か, 何の寸法か)
    'scr_w':    (61.74, False, '画面の基板 横'),
    'scr_h':    (108.04, False, '画面の基板 縦'),
    'view_w':   (55.68, False, '映る部分 横'),
    'view_h':   (83.52, False, '映る部分 縦'),
    'view_x':   (3.03, False, '映る部分：正面から見て、基板の左の端から'),
    'view_far': (9.40, False, '映る部分：ピンの反対側の端から'),
    'hole_x':   (54.90, False, '画面のネジ穴の間隔 横'),
    'hole_y':   (102.04, False, '画面のネジ穴の間隔 縦'),
    'scr_lcd':  (4.05, False, '画面の基板の表から、ガラスの表まで'),
    'scr_back': (8.70, False, 'ガラスの表から、裏の部品の一番高い所まで（ピンは除く）'),
    'plug_z':   (28.0, False, 'ガラスの表から、ピンに線をつないで曲げた所まで'),
    'pin_top':  (1, False, 'ピンの列が上の端なら 1、下の端なら 0（絵が正しい向きの時）'),
    'pcb_w':    (82.0, False, '配線の基板 横'),
    'pcb_h':    (84.0, False, '配線の基板 縦'),
    'pcb_t':    (1.6, False, '配線の基板の厚さ'),
    'pcb_up':   (17.0, False, '基板の表から一番高い部品まで（ESP32 はソケット込み。緑の端子台も）'),
    'pcb_down': (3.0, False, '基板の裏のはんだ・線の高さ'),
    'usb_y':    (63.6, False, '基板の上の端から、USB の口 2 つの真ん中まで'),
    'usb_z':    (11.7, False, '基板の表から、USB の口の真ん中の高さまで'),
    'usb_span': (26.0, False, 'USB の穴の長さ（口 2 つ分＋ケーブルの持ち手）'),
    'usb_h':    (9.0, False, 'USB の穴の高さ（ケーブルの持ち手の厚さ＋すき間）'),
    'cable_d':  (4.0, False, '電源ケーブルの太さ'),
    'btn_d':    (12.0, False, 'ボタンのネジの太さ'),
    'btn_nut':  (17.0, False, 'ボタンの頭とナットの大きい方（角から角）'),
    'btn_deep': (28.0, False, 'ボタンの頭の裏から、足と線の曲がりまで'),
    'sw_l':     (13.5, False, '電源スイッチの胴 長い方'),
    'sw_s':     (8.7, False, '電源スイッチの胴 短い方'),
    'sw_rim':   (15.0, False, '電源スイッチの外わく 長い方'),
    'sw_deep':  (22.0, False, '電源スイッチの外わくの裏から、足と線まで'),
    'spk_w':    (40.0, False, 'スピーカー 横'),
    'spk_h':    (28.0, False, 'スピーカー 縦'),
    'spk_t':    (12.0, False, 'スピーカー 厚さ'),
}
globals().update({k: v[0] for k, v in DIM.items()})

# 設計で決める値
USB_HOLE = False   # ESP32 の USB の穴。ふだんの電気は「充電器 → 電源スイッチ → 緑の端子」。書き込みは箱を開けて行う（両方を同時につながない）
WALL = 2.8; GAP = 0.5; R = 7.0; FIT = 0.2          # 壁、部品のまわりのすき間、角の丸み、はめ合いのすき間
LIP = 2.4                                          # 前と背中の重なりの高さ
BTN_HOLE = btn_d + 0.4; PITCH = btn_nut + 2.5
AMP = (30, 30, 15)                                 # アンプのためにあける場所
PILOT, SCREW, HEAD = 2.6, 3.4, 6.6                 # M3：ねじ込む穴、通す穴、頭の穴

# 置き場所（内側の下の端を y=0、真ん中を x=0）
IN_W = max(pcb_w + 2, scr_w + 2 * 8.9, 3 * PITCH + btn_nut + 2)   # 画面の両わきに、箱をとめるネジの柱が入る幅
SPK_Y = 3 + spk_h / 2
BTN_Y = max(3 + spk_h + 2, 11 + sw_rim + 5) + btn_nut / 2
SCR_Y0 = BTN_Y + btn_nut / 2 + 2                   # 画面の基板の下の端
IN_H = SCR_Y0 + scr_h + 1.0
PCB_Y1 = SCR_Y0 + pcb_h if pin_top else IN_H - 11  # 配線の基板の上の端。残りの帯にピンの線を通す
PCB_Y0 = PCB_Y1 - pcb_h
STAND = pcb_down + 1.0                             # 基板の裏と背中の板のすき間
D = max(WALL + scr_back + 2 + pcb_up + pcb_t + STAND + WALL, WALL + plug_z + 2 + WALL, WALL + btn_deep + 2 + WALL)
PCB_Z = D - WALL - STAND - pcb_t                   # 基板の表（部品の面。前を向く）
USB_Z, USB_Y = PCB_Z - usb_z, PCB_Y1 - usb_y
SPLIT = min(12.0, USB_Z - usb_h / 2 - 1.5) if USB_HOLE else 12.0         # 前の箱の深さ（合わせ目が USB の穴にかからない所）
SW_Y, SW_Z = 11 + sw_rim / 2 + 1, D - WALL - 10
TIE_H = 5.0; CAB_Y, CAB_Z = 20.0, D - WALL - TIE_H - cable_d / 2   # 電源ケーブル（左の横の下。中の台に結束バンドでとめる）
VIEW_CX = -scr_w / 2 + view_x + view_w / 2
VIEW_Y0 = SCR_Y0 + (view_far if pin_top else scr_h - view_far - view_h)
BOSS = [(sx * (IN_W / 2 - 4.2), y) for sx in (-1, 1) for y in (4.2, IN_H - 4.2)]
SCR_HOLES = [(sx * hole_x / 2, SCR_Y0 + scr_h / 2 + sy * hole_y / 2) for sx in (-1, 1) for sy in (-1, 1)]
BTNS = [((i - 1.5) * PITCH, BTN_Y) for i in range(4)]

def box(x0, x1, y0, y1, z0, z1):
    return cq.Workplane('XY').box(x1 - x0, y1 - y0, z1 - z0, centered=False).translate((x0, y0, z0))
def rbox(grow, z0, z1):                            # 内側の形を grow だけ広げた、角の丸い箱
    r = R - WALL + grow
    return box(-IN_W / 2 - grow, IN_W / 2 + grow, -grow, IN_H + grow, z0, z1).edges('|Z').fillet(max(r, 0.5))
def cyl(x, y, z0, z1, d):
    return cq.Workplane('XY').center(x, y).circle(d / 2).extrude(z1 - z0).translate((0, 0, z0))

def front():
    b = rbox(WALL, 0, SPLIT).faces('<Z').edges().chamfer(1.2).cut(rbox(0, WALL, SPLIT))
    b = b.cut(rbox(WALL / 2 + FIT / 2, SPLIT - LIP - 0.3, SPLIT))                       # 背中の舌が入る段
    for x, y in BOSS: b = b.union(cyl(x, y, WALL - .01, SPLIT, 8.4).intersect(rbox(WALL / 2, 0, SPLIT - LIP - 0.3).union(rbox(-WALL / 2, 0, SPLIT))))
    for x, y in SCR_HOLES: b = b.union(cyl(x, y, WALL - .01, WALL + scr_lcd, 6))
    win = box(VIEW_CX - view_w / 2 - .4, VIEW_CX + view_w / 2 + .4, VIEW_Y0 - .4, VIEW_Y0 + view_h + .4, -1, WALL + 1)
    b = b.cut(win)
    s = (cq.Workplane('XY').center(VIEW_CX, VIEW_Y0 + view_h / 2).rect(view_w + 4.4, view_h + 4.4)       # 窓の斜めのふち
         .workplane(offset=1.8).rect(view_w + .8, view_h + .8).loft())
    b = b.cut(s)
    for x, y in BOSS: b = b.cut(cyl(x, y, 1.6, SPLIT + 1, PILOT))
    for x, y in SCR_HOLES: b = b.cut(cyl(x, y, 1.2, WALL + scr_lcd + 1, PILOT))
    for x, y in BTNS: b = b.cut(cyl(x, y, -1, WALL + 1, BTN_HOLE))
    n = 6
    for i in range(n):                                                                  # 音の穴
        y = SPK_Y + (i - (n - 1) / 2) * 3.6
        b = b.cut(box(-spk_w * .36, spk_w * .36, y - .8, y + .8, -1, WALL + 1))
    return b.union(rim(spk_w, spk_h))
def rim(w, h):                                     # スピーカーのまわりの低いわく（両面テープや接着で固定）
    o = box(-w / 2 - GAP - 1.2, w / 2 + GAP + 1.2, SPK_Y - h / 2 - GAP - 1.2, SPK_Y + h / 2 + GAP + 1.2, WALL - .01, WALL + 3)
    return o.cut(box(-w / 2 - GAP, w / 2 + GAP, SPK_Y - h / 2 - GAP, SPK_Y + h / 2 + GAP, 0, WALL + 4))

PCB_SCREW = [(sx * pcb_w * .28, y) for sx in (-1, 1) for y in (PCB_Y0 - 2.0, PCB_Y1 + 2.0)]
def usb_cut(): return box(-IN_W / 2 - WALL - 1, -IN_W / 2 + 1, USB_Y - usb_span / 2, USB_Y + usb_span / 2, USB_Z - usb_h / 2, USB_Z + usb_h / 2)
def sw_cut(): return box(IN_W / 2 - 1, IN_W / 2 + WALL + 1, SW_Y - sw_l / 2 - .15, SW_Y + sw_l / 2 + .15, SW_Z - sw_s / 2 - .15, SW_Z + sw_s / 2 + .15)
def back():
    b = rbox(WALL, SPLIT, D).faces('>Z').edges().chamfer(1.2)
    b = b.union(rbox(WALL / 2 - FIT / 2, SPLIT - LIP, SPLIT + .01)).cut(rbox(0, SPLIT - LIP - 1, D - WALL))
    for x, y in BOSS: b = b.union(cyl(x, y, SPLIT + .1, D - .5, 10).intersect(rbox(WALL / 2, SPLIT, D)))
    for x, y in BOSS: b = b.cut(cyl(x, y, 0, D + 1, SCREW)).cut(cyl(x, y, SPLIT + 4, D + 1, HEAD))
    for sx in (-1, 1):                                                                  # 基板の角をのせる台
        for y0 in (PCB_Y0, PCB_Y1 - 5):
            x0 = sx * (pcb_w / 2 - 2.5)
            b = b.union(box(x0 - 2.5, x0 + 2.5, y0, y0 + 5, PCB_Z + pcb_t, D - WALL + .01))
    for x, y in PCB_SCREW: b = b.union(cyl(x, y, PCB_Z + pcb_t + .3, D - WALL + .01, 7).cut(box(x - 5, x + 5, PCB_Y0 - .2, PCB_Y1 + .2, PCB_Z, PCB_Z + pcb_t)))
    for x, y in PCB_SCREW: b = b.cut(cyl(x, y, 0, D - 1.0, PILOT))                      # M3＋ワッシャーで基板のふちを押さえる
    for i in range(6):                                                                  # 熱をにがす穴
        y = PCB_Y0 + pcb_h / 2 + (i - 2.5) * 7
        b = b.cut(box(-22, 22, y - 1, y + 1, D - WALL - 1, D + 1))
    x0 = -IN_W / 2 + 7                                                                  # ケーブルをとめる台。下のトンネルに結束バンドを通す
    b = b.union(box(x0, x0 + 9, CAB_Y - 5, CAB_Y + 5, D - WALL - TIE_H, D - WALL + .01)).cut(box(x0 + 2.2, x0 + 6.8, CAB_Y - 6, CAB_Y + 6, D - WALL - 3, D - WALL))
    b = b.cut(cyl(0, 0, 0, WALL + 2, cable_d + .8).rotate((0, 0, 0), (0, 1, 0), 90).translate((-IN_W / 2 - WALL - 1, CAB_Y, CAB_Z)))
    return (b.cut(usb_cut()) if USB_HOLE else b).cut(sw_cut())

def parts():                                       # 部品の場所（ぶつかりの確認と絵に使う）
    pin_y = SCR_Y0 + scr_h - 3 if pin_top else SCR_Y0 + 3
    esp_x = -pcb_w / 2 + 2
    p = {'画面': box(-scr_w / 2, scr_w / 2, SCR_Y0, SCR_Y0 + scr_h, WALL + scr_lcd, WALL + scr_lcd + 1.6).union(
                 box(-scr_w / 2 + .5, scr_w / 2 - .5, SCR_Y0 + 6.5, SCR_Y0 + scr_h - 6.5, WALL + .02, WALL + scr_back)),
         '画面の線': box(-19, 19, pin_y - 3, pin_y + 3, WALL + scr_lcd + 1.6, WALL + plug_z),
         '配線の基板': box(-pcb_w / 2, pcb_w / 2, PCB_Y0, PCB_Y1, PCB_Z, PCB_Z + pcb_t),
         '基板の部品': box(-pcb_w / 2 + 2, pcb_w / 2 - 2, PCB_Y0 + 4, PCB_Y1 - 4, PCB_Z - pcb_up, PCB_Z),
         'USBの口': box(esp_x, esp_x + 7, USB_Y - 10, USB_Y + 10, USB_Z - 1.6, USB_Z + 1.6),
         'スピーカー': box(-spk_w / 2, spk_w / 2, SPK_Y - spk_h / 2, SPK_Y + spk_h / 2, WALL + .02, WALL + spk_t),
         'アンプ': box(-20, -20 + AMP[0], 1, 1 + AMP[1], D - WALL - AMP[2] - .5, D - WALL - .5),
         '電源スイッチ': box(IN_W / 2 - sw_deep + WALL, IN_W / 2, SW_Y - sw_l / 2, SW_Y + sw_l / 2, SW_Z - sw_s / 2, SW_Z + sw_s / 2)}
    if not USB_HOLE: del p['USBの口']
    p['電源ケーブル'] = cyl(0, 0, 0, 24, cable_d).rotate((0, 0, 0), (0, 1, 0), 90).translate((-IN_W / 2 - WALL - 4, CAB_Y, CAB_Z))
    for n, (x, y) in zip(('赤', '水色', '黄', '緑'), BTNS):
        p['ボタン ' + n] = cyl(x, y, -4, 0, btn_nut - 3).union(cyl(x, y, 0, btn_deep, btn_d)).union(cyl(x, y, WALL + .02, WALL + 3, btn_nut))
    return p

def vol(s): return sum(x.Volume() for x in s.vals()) if s.vals() else 0
def check(f, b, p):
    ng = []
    names = list(p)
    shells = {'前': f, '背中': b}
    if vol(f.intersect(b)) > .5: ng.append('前と背中が重なる')
    for n in names:
        for sn, s in shells.items():
            v = vol(p[n].intersect(s))
            if v > .5: ng.append(f'{n} と {sn} の箱が {v:.0f}mm3 重なる')
    for i, n in enumerate(names):
        for m in names[i + 1:]:
            if {n, m} == {'基板の部品', 'USBの口'}: continue
            v = vol(p[n].intersect(p[m]))
            if v > .5: ng.append(f'{n} と {m} が {v:.0f}mm3 重なる')
    def solid(s, x, y, z0, z1, d, hole):                                                # 柱がちゃんとあるか（穴のまわりが全部うまっているか）
        r = cyl(x, y, z0, z1, d).cut(cyl(x, y, z0 - 1, z1 + 1, hole)); return vol(r.intersect(s)) > .98 * vol(r)
    for t, s, pos, a in (('箱をとめる柱（前）', f, BOSS, (4, SPLIT - 3, 8, 2.8)), ('箱をとめる柱（背中）', b, BOSS, (SPLIT + 1, SPLIT + 3.5, 8.2, 3.6)),
                         ('画面の柱', f, SCR_HOLES, (3, WALL + scr_lcd - .2, 5.8, 2.8)), ('基板の柱', b, PCB_SCREW, (PCB_Z + pcb_t + .5, D - 3, 6.8, 2.8))):
        for x, y in pos:
            if not solid(s, x, y, *a): ng.append(f'{t} が欠けている x={x:.0f} y={y:.0f}')
    if SPLIT < 10: ng.append('前の箱が浅すぎて、とめるネジがきかない（USB の穴の位置を見直す）')
    if max(IN_W, IN_H) + 2 * WALL > 180: ng.append('長さが 180mm をこえる（小さいプリンタに入らない）')
    for n, s in shells.items():
        if len(s.solids().vals()) != 1 or not s.val().isValid(): ng.append(f'{n} の箱が 1 つの立体でない')
    return ng

def render(items, path, view, up=(0, 1, 0), size=(1100, 1300)):
    import vtk
    ren = vtk.vtkRenderer(); ren.SetBackground(1, 1, 1)
    for s, col, op in items:
        vs, ts = s.val().tessellate(.15, .3) if len(s.vals()) == 1 else cq.Compound.makeCompound(s.vals()).tessellate(.15, .3)
        pts = vtk.vtkPoints(); tri = vtk.vtkCellArray()
        for v in vs: pts.InsertNextPoint(v.x, v.y, -v.z)                                # 見る人の側を ＋z に
        for t in ts:
            tri.InsertNextCell(3)
            for i in t: tri.InsertCellPoint(i)
        pd = vtk.vtkPolyData(); pd.SetPoints(pts); pd.SetPolys(tri)
        nm = vtk.vtkPolyDataNormals(); nm.SetInputData(pd); nm.SplittingOn(); nm.SetFeatureAngle(30)
        m = vtk.vtkPolyDataMapper(); m.SetInputConnection(nm.GetOutputPort())
        a = vtk.vtkActor(); a.SetMapper(m); a.GetProperty().SetColor(*[c / 255 for c in col]); a.GetProperty().SetOpacity(op)
        a.GetProperty().SetAmbient(.25); a.GetProperty().SetDiffuse(.75); ren.AddActor(a)
    cam = ren.GetActiveCamera(); cam.SetFocalPoint(0, 0, 0); cam.SetPosition(*view); cam.SetViewUp(*up); cam.SetViewAngle(20)
    ren.ResetCamera(); cam.Zoom(1.0)
    w = vtk.vtkRenderWindow(); w.SetOffScreenRendering(1); w.SetMultiSamples(8); w.SetSize(*size); w.AddRenderer(ren); w.Render()
    g = vtk.vtkWindowToImageFilter(); g.SetInput(w); g.Update()
    o = vtk.vtkPNGWriter(); o.SetFileName(str(path)); o.SetInputConnection(g.GetOutputPort()); o.Write()

COL = {'電源ケーブル': (20, 20, 20), '画面': (40, 60, 80), '画面の線': (120, 120, 120), '配線の基板': (215, 170, 90), '基板の部品': (90, 160, 110), 'USBの口': (150, 150, 160), 'スピーカー': (70, 70, 70),
       'アンプ': (120, 80, 170), '電源スイッチ': (30, 30, 30), 'ボタン 赤': (225, 50, 50), 'ボタン 水色': (60, 170, 225), 'ボタン 黄': (240, 200, 40), 'ボタン 緑': (50, 165, 80)}

FIT_USES = {'btn_d', 'sw_l', 'sw_s', 'cable_d', 'usb_span', 'usb_h', 'scr_w', 'scr_h', 'view_w', 'view_h', 'view_x', 'view_far', 'hole_x', 'hole_y', 'scr_lcd'}
def fit_piece():                                   # 左：画面のわく（厚さ 1.2。柱つき）。右：ボタン 3 とおり・スイッチ・電源ケーブルの穴（本番と同じ壁の厚さ）
    t = 1.2; w, h = scr_w + 4, scr_h + 4
    a = box(-w / 2, w / 2, -h / 2, h / 2, 0, t).cut(box(-hole_x / 2 + 5, hole_x / 2 - 5, -h / 2 + 11, h / 2 - 11, -1, 9))
    vy = -scr_h / 2 + (view_far if pin_top else scr_h - view_far - view_h)
    a = a.cut(box(VIEW_CX - view_w / 2 - .4, VIEW_CX + view_w / 2 + .4, vy - .4, vy + view_h + .4, -1, 9))
    for sx in (-1, 1):
        for sy in (-1, 1): a = a.union(cyl(sx * hole_x / 2, sy * hole_y / 2, 0, t + scr_lcd, 6)).cut(cyl(sx * hole_x / 2, sy * hole_y / 2, -1, 20, PILOT))
    L = 3 * (btn_d + 6) + 4
    c = box(0, L, 0, 48, 0, WALL)
    for i, e in enumerate((.2, .4, .7)): c = c.cut(cyl(11 + i * (btn_d + 6), 11, -1, 9, btn_d + e))
    c = c.cut(box(4, 4 + sw_l + .3, 25, 25 + sw_s + .3, -1, 9))
    c = c.cut(box(L - 4 - usb_span, L - 4, 37, 37 + usb_h, -1, 9) if USB_HOLE else cyl(L - 12, 38, -1, 9, cable_d + .8))
    return a, c.translate((w / 2 + 6, 0, 0))

def main():
    mode, out = sys.argv[1], pathlib.Path(sys.argv[2]); out.mkdir(parents=True, exist_ok=True)
    guess = [k for k, v in DIM.items() if not v[1] and (mode != 'fit' or k in FIT_USES) and (USB_HOLE or not k.startswith('usb_'))]
    if mode in ('fit', 'final') and guess:
        sys.exit('STL は出しません。まだ仮の寸法：\n' + '\n'.join(f'  {k} = {DIM[k][0]}  {DIM[k][2]}' for k in guess))
    if mode == 'fit':
        for n, s in zip(('fit_screen', 'fit_holes'), fit_piece()): cq.exporters.export(s, str(out / f'{n}.stl'), tolerance=.05, angularTolerance=.15)
        return
    f, b, p = front(), back(), parts()
    ng = check(f, b, p)
    print(f'外の大きさ 幅{IN_W + 2 * WALL:.1f} × 高さ{IN_H + 2 * WALL:.1f} × 厚さ{D:.1f}mm ／ 立体の体積 前 {vol(f) / 1000:.0f}cm3・背中 {vol(b) / 1000:.0f}cm3 ／ 仮の寸法 {len(guess)} 個')
    print('ぶつかり：' + ('なし' if not ng else '\n  '.join([''] + ng)))
    if mode == 'final':
        if ng: sys.exit('ぶつかりがあるので STL は出しません')
        cq.exporters.export(f, str(out / 'front.stl'), tolerance=.05, angularTolerance=.15)
        cq.exporters.export(b.rotate((0, 0, 0), (1, 0, 0), 180).translate((0, 0, D)), str(out / 'back.stl'), tolerance=.05, angularTolerance=.15)  # 背中の面を下に
        return
    ps = [(s, COL[n], 1) for n, s in p.items()]
    A, B = (245, 150, 90), (250, 235, 215)
    render([(f, A, 1), (b, B, 1)] + ps, out / 'draft_front.png', (-.55, .3, 1))
    render([(f, A, .18), (b, B, .18)] + ps, out / 'draft_inside.png', (-1, .25, .55))
    render([(b, B, 1)], out / 'draft_back_open.png', (-.35, .35, 1))
    render([(f, A, 1)], out / 'draft_front_open.png', (.35, .35, -1))
main()
