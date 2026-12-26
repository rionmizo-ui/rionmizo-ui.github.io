// esp_ref.js — firmware/native/scenes.txt の場面を sprites.js と偽 canvas で描き、RGB の答えを書き出す
// node tools/esp_ref.js firmware/native/scenes.txt out.bin
'use strict';
const fs = require('fs'), path = require('path');
const { FakeCtx, W, H } = require('./fakecanvas');
const S = require(path.join(__dirname, '../src/sprites.js'));
const lines = fs.readFileSync(process.argv[2], 'utf8').split('\n').map(s => s.trim()).filter(s => s && s[0] !== '#');
const parseSpec = parts => {
  const o = {};
  for (const p of parts) {
    const i = p.indexOf('='); const k = i < 0 ? p : p.slice(0, i); let v = i < 0 ? 'true' : p.slice(i + 1);
    if (v === 'true') o[k] = true; else if (v === 'false') o[k] = false; else if (v === 'null') o[k] = null;
    else if (v[0] === "'") o[k] = v.slice(1, -1); else if (v !== '' && !isNaN(+v)) o[k] = +v; else o[k] = v;
  }
  return o;
};
const out = [];
for (const ln of lines) {
  const parts = ln.split(/\s+/);
  const ctx = new FakeCtx();
  ctx.fillStyle = '#5fcfb8'; ctx.fillRect(0, 0, W, H);
  if (parts[0] === 'fish') S.drawFish(ctx, +parts[1], +parts[2], parseSpec(parts.slice(3)));
  else if (parts[0] === 'die') S.drawFish(ctx, +parts[1], +parts[2], Object.assign(parseSpec(parts.slice(5)), { die: { k: parts[3], f: +parts[4] } }));
  else if (parts[0] === 'call') {   // call 関数名 引数...（数・'文字'・true/false）
    const args = parts.slice(2).map(v => v === 'true' ? true : v === 'false' ? false : v[0] === "'" ? v.slice(1, -1) : +v);
    const fn = parts[1];
    if (fn === 'drawNetBack' || fn === 'drawNetFront' || fn === 'drawNet') {   // x y t sag tilt wet drip
      const o = { t: args[2], sag: args[3], tilt: args[4], wet: !!args[5], drip: !!args[6] };
      if (fn !== 'drawNetFront') S.drawNetBack(ctx, args[0], args[1], o);
      if (fn !== 'drawNetBack') S.drawNetFront(ctx, args[0], args[1], o);
    } else S[fn](ctx, ...args);
  }
  const b = Buffer.alloc(W * H * 3);
  for (let i = 0; i < W * H; i++) { const c = ctx.fb[i]; b[i * 3] = c >> 16; b[i * 3 + 1] = (c >> 8) & 255; b[i * 3 + 2] = c & 255; }
  out.push(b);
}
fs.writeFileSync(process.argv[3], Buffer.concat(out));
console.log(lines.length + ' scenes');
