"""外見の案を 3 つ、仮の寸法で立体にする（見た目の検討用。印刷用データではない）"""
import numpy as np, trimesh
from trimesh.creation import box, cylinder, icosphere

# 仮の寸法（mm）。実物を測ったら直す
SCR_ACTIVE = (49.0, 73.4)      # 画面の映る部分 3.5 インチ
BTN = 12.0                      # ボタンの帽子

def B(x, y, z, sx, sy, sz):     # 左下手前の角 (x,y,z) と大きさ
    m = box((sx, sy, sz)); m.apply_translation((x + sx/2, y + sy/2, z + sz/2)); return m
def C(x, y, z, r, h, axis="z"):
    m = cylinder(radius=r, height=h, sections=32)
    if axis == "y": m.apply_transform(trimesh.transformations.rotation_matrix(np.pi/2, (1, 0, 0)))
    if axis == "x": m.apply_transform(trimesh.transformations.rotation_matrix(np.pi/2, (0, 1, 0)))
    m.apply_translation((x, y, z)); return m

COL = dict(body="#f4efe6", frame="#2f6f8f", water="#7fd3f0", screen="#1b2b3a", sand="#e9c98a",
           btn=["#ff8a3d", "#4fc3a1", "#ff6fa5", "#6b8cff"], dark="#444444", lid="#2f6f8f", grill="#555555")

def concept_tank():
    """A：縦長の水槽。画面が水、下の台座に部品とボタン、上は照明のふた"""
    P = []; W, D = 78, 46
    P.append((B(0, 0, 0, W, D, 30), COL["sand"]))                    # 台座（砂利色）
    P.append((B(0, 0, 30, 5, D, 100), COL["frame"])); P.append((B(W-5, 0, 30, 5, D, 100), COL["frame"]))
    P.append((B(5, 2, 30, W-10, D-4, 100), COL["water"]))            # 水槽のガラス部分
    sx, sz = SCR_ACTIVE
    P.append((B((W-sx)/2, -0.4, 30+(100-sz)/2, sx, 1, sz), COL["screen"]))
    P.append((B(-2, -2, 130, W+4, D+4, 10), COL["lid"]))              # 照明のふた
    P.append((B(10, D/2-4, 140, W-20, 8, 3), COL["dark"]))
    for i in range(4):                                                # ボタン 4 つ（台座の正面）
        P.append((C(13+i*17.3, -1.5, 15, BTN/2, 4, "y"), COL["btn"][i]))
    P.append((B(W-0.1, D/2-5, 8, 1, 10, 4), COL["dark"]))            # USB-C の穴（右の側面）
    for k in range(5): P.append((B(-0.6, 8+k*6, 6, 1, 3, 18), COL["grill"]))  # スピーカー（左の側面）
    return P

def concept_bowl():
    """B：金魚鉢。丸い鉢の中に画面、台座にボタン"""
    P = []
    P.append((C(45, 35, 12, 42, 24), COL["sand"]))
    s = icosphere(subdivisions=3, radius=48); s.apply_scale((1, 0.62, 1)); s.apply_translation((45, 35, 70))
    P.append((s, COL["water"]))
    P.append((C(45, 35, 112, 30, 8), COL["frame"]))
    sx, sz = SCR_ACTIVE
    P.append((B(45-sx/2, 35-30.5, 70-sz/2, sx, 1, sz), COL["screen"]))
    for i in range(4):
        a = np.radians(-60 + i*40)
        P.append((C(45+40*np.sin(a), 35-40*np.cos(a), 26, BTN/2, 5), COL["btn"][i]))
    return P

def concept_handheld():
    """C：縦長の携帯機。画面の下にボタン 4 つ"""
    P = []; W, D, H = 72, 22, 140
    P.append((B(0, 0, 0, W, D, H), COL["body"]))
    sx, sz = SCR_ACTIVE
    P.append((B((W-60)/2, -0.5, H-12-86, 60, 1, 86), COL["frame"]))
    P.append((B((W-sx)/2, -0.9, H-12-86+6, sx, 1, sz), COL["screen"]))
    for i in range(4):
        P.append((C(12+i*16, -1.5, 22, BTN/2, 3, "y"), COL["btn"][i]))
    for k in range(4): P.append((B(W/2-12+k*7, -0.6, 6, 3, 1, 6), COL["grill"]))
    P.append((B(W/2-5, D/2-2, -0.6, 10, 4, 1), COL["dark"]))
    return P

def export_json(parts, path):
    """three.js で描くための形と色（render.html が読む）"""
    import json
    out = []
    for m, c in parts:
        out.append(dict(p=np.round(m.vertices, 3).ravel().tolist(), i=m.faces.ravel().tolist(), c=c,
                        a=0.45 if c == COL["water"] else 1.0))
    json.dump(out, open(path, "w"))

if __name__ == "__main__":
    import sys, os
    out = sys.argv[1] if len(sys.argv) > 1 else "concepts"
    os.makedirs(out, exist_ok=True)
    # 形を JSON に書き出す。絵にするのは concepts/shot.js（three.js をヘッドレスの Chromium で描く）
    for n, f in [("A_tank", concept_tank), ("B_bowl", concept_bowl), ("C_handheld", concept_handheld)]:
        export_json(f(), f"{out}/{n}.json")
