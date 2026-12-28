#!/usr/bin/env bash
# build_web.sh — 本体と同じ C++（src/）を WebAssembly にして、1 枚の HTML（web/kingyo.html と、iPad 版の web/ipad.html）にまとめる
# 使い方（kingyo/firmware で）:  bash tools/build_web.sh
# 要るもの：clang（18 で確認）、wasm-ld、wasi-libc、libc++-dev-wasm32（Ubuntu: apt install wasi-libc libc++-18-dev-wasm32）
set -euo pipefail
cd "$(dirname "$0")/.."
OUT=$(mktemp -d)
trap 'rm -rf "$OUT"' EXIT
FLAGS="--target=wasm32-wasi -std=c++20 -O2 -fno-exceptions -DCANVAS_RGB888 -Isrc"
for f in $(ls src/*.cpp | grep -v main.cpp) native/web.cpp; do
  clang++ $FLAGS -c "$f" -o "$OUT/$(basename "$f" .cpp).o"
done
clang++ --target=wasm32-wasi -mexec-model=reactor -O2 -fno-exceptions "$OUT"/*.o -o "$OUT/kingyo.wasm" -Wl,--strip-all -Wl,-z,stack-size=1048576
python3 - "$OUT/kingyo.wasm" <<'EOF'
import base64, sys
wasm = open(sys.argv[1], 'rb').read()
for src, out in (('web/template.html', 'web/kingyo.html'), ('web/ipad_template.html', 'web/ipad.html')):
  html = open(src, encoding='utf-8').read().replace('%%WASM_BASE64%%', base64.b64encode(wasm).decode())
  for k in ('ja', 'tc', 'uija', 'uitc'): html = html.replace('%%FONT_' + k.upper() + '%%', base64.b64encode(open(f'web/font_{k}.woff2', 'rb').read()).decode())   # tools/make_zh_font.py と web/make_ui_font.py が作る
  open(out, 'w', encoding='utf-8').write(html)
  print('%s  wasm=%d bytes  html=%d bytes' % (out, len(wasm), len(html.encode())))
EOF
