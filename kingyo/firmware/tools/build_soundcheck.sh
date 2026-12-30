#!/usr/bin/env bash
# build_soundcheck.sh — 音の確認ページ web/soundcheck.html を作る（遊べる画面＋鳴った音の名前＋場面を選んで起こす）
# 使い方（kingyo/firmware で）:  bash tools/build_soundcheck.sh   要るもの：build_web.sh と同じ＋ node
#   場面ごとの「何が鳴るか」の表は、tools/soundcheck_scan.js が全部の場面を早送りで動かして調べる（手で書かない）
set -euo pipefail
cd "$(dirname "$0")/.."
OUT=$(mktemp -d)
trap 'rm -rf "$OUT"' EXIT
export OUT FLAGS="--target=wasm32-wasi -std=c++20 -O2 -fno-exceptions -DCANVAS_RGB888 -Isrc -w"
(ls src/*.cpp | grep -v main.cpp; echo native/web_sound.cpp) | xargs -P4 -I{} sh -c 'clang++ $FLAGS -c {} -o "$OUT/$(basename {} .cpp).o"'
W=""; for s in _ZN6kingyo5Audio4playEPKc _ZN6kingyo5Audio7setSongEPKc _ZN6kingyo5Audio4toneEddNS_4WaveEdddNS_3BusE; do W="$W -Wl,--wrap=$s"; done
clang++ --target=wasm32-wasi -mexec-model=reactor -O2 -fno-exceptions "$OUT"/*.o -o "$OUT/k.wasm" -Wl,--strip-all -Wl,-z,stack-size=1048576 $W
node tools/soundcheck_scan.js "$OUT/k.wasm" "$OUT/scan.json"
python3 - "$OUT" <<'P'
import base64, sys
o = sys.argv[1]
h = open('web/soundcheck_template.html', encoding='utf-8').read()
h = h.replace('%%SCAN%%', open(o + '/scan.json', encoding='utf-8').read().replace('</', '<\\/')).replace('%%WASM_BASE64%%', base64.b64encode(open(o + '/k.wasm', 'rb').read()).decode())
open('web/soundcheck.html', 'w', encoding='utf-8').write(h); print('web/soundcheck.html', len(h.encode()))
P
