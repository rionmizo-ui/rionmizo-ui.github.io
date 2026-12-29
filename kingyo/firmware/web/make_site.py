#!/usr/bin/env python3
"""公開用のフォルダを作る（kingyo/firmware で：python3 web/make_site.py 出力フォルダ）。build_web.sh の後に動かす
  index.html … 画面・ボタン・文字・色（軽いので、GitHub の画面でも直せる）   game.js … ゲーム本体と字体（さわらない）   OFL.txt … 字体の利用条件
  icon-*.png・app.webmanifest … ホーム画面に追加した時のアイコンと名前（絵は make_icon.py）
もとは web/ipad_template.html と web/ipad.html。main の byebye/ にはこれだけを置く
main の index.html を直接直した時は、同じ直しを ipad_template.html にも入れてから作り直す（入れないと、直しが消える）"""
import hashlib, json, os, re, shutil, sys
from make_icon import save as save_icon
out = sys.argv[1]; os.makedirs(out, exist_ok=True)
t, built = (open(f'web/{n}', encoding='utf-8').read() for n in ('ipad_template.html', 'ipad.html'))
big = [next(l for l in built.splitlines() if l.startswith(k)) for k in ('const WASM_B64', 'const FONTS_B64')]
js = '\n'.join(big) + '\n'
ver = hashlib.sha256(js.encode()).hexdigest()[:8]   # 本体が変わったら、スマホに残った古い方を使わせない
def sub(pat, new):
    global t
    t, n = re.subn(pat, lambda m: new, t, flags=re.M); assert n == 1, (pat, n)
sub(r'<title>.*</title>', '<title>Bye Bye 金魚</title>')
sub(r'^<meta name="claude:search".*$', '<meta name="description" content="用紅、藍、黃、綠四個按鈕照顧一隻金魚，收集 40 種結局的像素遊戲。">\n<meta property="og:title" content="Bye Bye 金魚">\n<link rel="icon" type="image/png" sizes="192x192" href="icon-192.png">\n<link rel="apple-touch-icon" sizes="180x180" href="icon-180.png">\n<link rel="manifest" href="app.webmanifest">\n<meta name="theme-color" content="#f4793b">')
sub(r'<button id="start"><b>…</b></button>', '<button id="start"><b>讀取中…</b></button>')
sub(r'^<script>\n"use strict";\nconst WASM_B64.*\nconst FONTS_B64.*$', f'<script src="game.js?v={ver}"></script>\n<script>\n"use strict";')
assert '%%' not in t
open(f'{out}/index.html', 'w', encoding='utf-8').write(t); open(f'{out}/game.js', 'w', encoding='utf-8').write(js)
shutil.copy('art/FONT_LICENSES.txt', f'{out}/OFL.txt')
save_icon('a', out)
json.dump({'name': 'Bye Bye 金魚', 'short_name': 'Bye Bye 金魚', 'id': './', 'start_url': './', 'scope': './', 'display': 'standalone', 'background_color': '#f4793b', 'theme_color': '#f4793b',
           'icons': [{'src': f'icon-{z}.png', 'sizes': f'{z}x{z}', 'type': 'image/png', 'purpose': p} for z in (192, 512) for p in ('any', 'maskable')]}, open(f'{out}/app.webmanifest', 'w', encoding='utf-8'), ensure_ascii=False, indent=1)
