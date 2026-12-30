#!/usr/bin/env python3
"""ウェブ版の QR コードを作り、読み取れるか確かめる（kingyo/poster で python3 make_qr.py）。要るもの：pip の segno・opencv-python-headless
URL を変えると、印刷した QR は使えなくなる"""
import os, cv2, segno
os.chdir(os.path.dirname(os.path.abspath(__file__)))
URL = 'https://rionmizo-ui.github.io/byebye/'
q = segno.make(URL, error='q', micro=False)
q.save('qr.png', scale=40, border=4, dark='#2a1408', light='#ffffff')
q.save('qr.svg', scale=10, border=4, dark='#2a1408', light='#ffffff')
im = cv2.imread('qr.png')
for size in (im.shape[0], 300, 120):   # 小さく写った時も
    got = cv2.QRCodeDetector().detectAndDecode(cv2.resize(im, (size, size), interpolation=cv2.INTER_AREA))[0]
    print(size, got == URL, got)
print(q.designator, im.shape)
