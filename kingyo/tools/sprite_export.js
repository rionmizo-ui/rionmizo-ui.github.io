// ESP32 用の絵の書き出し：node tools/sprite_export.js [out/sample.full.html] [esp32/assets]
// 見本再生（死因50種・しぐさ・イベント・ミニゲーム）と、ふつうの遊び（でたらめに押す）を最後まで流し、
// そのあいだに描かれた絵（sprites.js の Grid と画像素材）を全部あつめて、色番号つきの絵として書き出す。
// 出力：sprites.bin（全部の絵）／ sprites.json（目次）／ palette.json ／ sheet.png（一覧の画像）／ report.json（大きさ）
// 画面に直接描く線・四角（波・泡・ゲージなど）は絵ではないので入らない。ESP32 側でプログラムとして描く。
const { chromium } = require('playwright');
const fs = require('fs'), path = require('path'), zlib = require('zlib');
const root = path.join(__dirname, '..');
const file = path.resolve(process.argv[2] || path.join(root, 'out/sample.full.html'));
const outDir = path.resolve(process.argv[3] || path.join(root, 'esp32/assets'));
const gestures = [...new Set((fs.readFileSync(path.join(root, 'src/sample.template.html'), 'utf8').match(/'g:[a-z-]+'/g) || []).map(s => s.slice(1, -1)))];

(async () => {
  const b = await chromium.launch(); const pg = await b.newPage();
  const errs = []; pg.on('pageerror', e => errs.push(e.message));
  await pg.goto('file://' + file);
  await pg.evaluate(() => {
    document.querySelectorAll('.tank').forEach(t => t.remove());
    (window.__games || []).forEach(g => g.stop());
    const seen = new WeakSet(), keys = new Map();   // 中身 → 番号
    const pal = new Map(); const palOf = c => { if (!pal.has(c)) pal.set(c, pal.size); return pal.get(c); };
    const cv = document.createElement('canvas'), cx = cv.getContext('2d');
    const css = c => { cx.fillStyle = '#000'; cx.fillStyle = c; return cx.fillStyle; };   // 色の書き方をそろえる
    const sprites = window.__spr = [];
    window.__pal = pal;
    // 1枚を「行ごと：区切り数, (透明の長さ, 色の長さ, 色番号の下位, 上位)…」のバイト列にする（長さは最大255で区切る）
    const enc = (w, h, at) => {
      const out = [];
      for (let y = 0; y < h; y++) {
        const row = []; let x = 0;
        while (x < w) {
          let skip = 0; while (x < w && at(y * w + x) < 0 && skip < 255) { skip++; x++; }
          if (x >= w) break;
          const c = at(y * w + x); let len = 0;
          while (x < w && at(y * w + x) === c && len < 255) { len++; x++; }
          row.push(skip, len, c & 255, c >> 8);
        }
        const n = row.length / 4; out.push(n & 255, n >> 8, ...row);
      }
      return Uint8Array.from(out);
    };
    GoldfishSprites.setHook((kind, g, name, frames) => {
      if (seen.has(g)) return; seen.add(g);
      let w, h, at;
      if (kind === 'grid') { w = g.w; h = g.h; at = i => (g.c[i] ? palOf(css(g.c[i])) : -1); }
      else {
        w = g.width; h = g.height; const d = g.getContext('2d').getImageData(0, 0, w, h).data;
        at = i => (d[i * 4 + 3] < 128 ? -1 : palOf('#' + [0, 1, 2].map(k => d[i * 4 + k].toString(16).padStart(2, '0')).join('')));
      }
      const bytes = enc(w, h, at);
      let key = w + 'x' + h + ':'; for (let i = 0; i < bytes.length; i += 4096) key += String.fromCharCode.apply(null, bytes.subarray(i, i + 4096));
      if (keys.has(key)) { sprites[keys.get(key)].uses++; return; }
      keys.set(key, sprites.length);
      sprites.push({ kind, name: name || null, frames: frames || 1, w, h, ox: g.ox || 0, oy: g.oy || 0, bytes, uses: 1 });
    });
  });
  const run = async (demo, extra, frames) => pg.evaluate(({ demo, extra, frames }) => {
    const c = document.createElement('canvas'); c.width = 160; c.height = 240;
    const game = GoldfishGame.mount(c, Object.assign({ manual: true }, demo ? { demo } : {}, extra || {}));
    try {
      for (let f = 0; f < frames; f++) {
        game.step(1 / 24);
        if (!demo && f % 20 === 0) game.press(['feed', 'clean', 'touch', 'touch', 'feed', 'net'][(Math.random() * 6) | 0]);
        if (demo && game.mode === 'card' && f % 24 === 0) game.press('feed');
      }
    } finally { game.stop(); }
    return window.__spr.length;
  }, { demo, extra, frames });
  const causes = await pg.evaluate(() => GoldfishLogic.CAUSES.map(c => c.id));
  let n = 0;
  for (const id of causes) n = await run(id, null, 75 * 24);
  n = await run('bird', { touch: 'rocket' }, 75 * 24);
  console.log('死因の見本のあと', n, '枚');
  for (const gname of gestures) n = await run(gname, null, 40 * 24);
  console.log('しぐさ・イベント・ミニゲームのあと', n, '枚');
  for (let k = 0; k < 3; k++) n = await run(null, null, 240 * 24);
  console.log('ふつうの遊び（3回×4分）のあと', n, '枚');
  const pal = await pg.evaluate(() => [...window.__pal.keys()]);
  const spr = [];
  for (let k = 0; k < n; k += 1500) {
    const part = await pg.evaluate(({ k }) => window.__spr.slice(k, k + 1500).map(s => {
      let b = ''; for (let i = 0; i < s.bytes.length; i += 4096) b += String.fromCharCode.apply(null, s.bytes.subarray(i, i + 4096));
      return { kind: s.kind, name: s.name, frames: s.frames, w: s.w, h: s.h, ox: s.ox, oy: s.oy, uses: s.uses, b64: btoa(b) };
    }), { k });
    spr.push(...part);
  }
  // 一覧の画像（使われた回数の多い順、最大 1500 枚）をページの中で作る
  const png = await pg.evaluate(() => {
    const pal = [...window.__pal.keys()];
    const top = window.__spr.slice().sort((a, b) => b.uses - a.uses).slice(0, 1500);
    const W = 1200, pad = 2; let x = 0, y = 0, rowH = 0; const pos = [];
    for (const s of top) { if (x + s.w > W) { x = 0; y += rowH + pad; rowH = 0; } pos.push([x, y]); x += s.w + pad; rowH = Math.max(rowH, s.h); }
    const c = document.createElement('canvas'); c.width = W; c.height = y + rowH; const g = c.getContext('2d');
    g.fillStyle = '#5fcfb8'; g.fillRect(0, 0, c.width, c.height);
    top.forEach((s, k) => {
      const [px, py] = pos[k], b = s.bytes; let p = 0;
      for (let yy = 0; yy < s.h; yy++) { const nr = b[p] | (b[p + 1] << 8); p += 2; let xx = 0;
        for (let r = 0; r < nr; r++) { xx += b[p]; const len = b[p + 1], ci = b[p + 2] | (b[p + 3] << 8); p += 4; g.fillStyle = pal[ci]; g.fillRect(px + xx, py + yy, len, 1); xx += len; } }
    });
    return c.toDataURL('image/png');
  });
  await b.close();

  fs.mkdirSync(outDir, { recursive: true });
  const bufs = [], index = []; let raw565 = 0, rawIdx = 0, off = 0;
  for (const [i, s] of spr.entries()) {
    const buf = Buffer.from(s.b64, 'base64');
    bufs.push(buf); index.push({ i, kind: s.kind, name: s.name, frames: s.frames, w: s.w, h: s.h, ox: s.ox, oy: s.oy, uses: s.uses, off, len: buf.length });
    off += buf.length; raw565 += s.w * s.h * 2; rawIdx += s.w * s.h;
  }
  const bin = Buffer.concat(bufs);
  fs.writeFileSync(path.join(outDir, 'sprites.bin'), bin);
  fs.writeFileSync(path.join(outDir, 'sprites.json'), JSON.stringify(index));
  fs.writeFileSync(path.join(outDir, 'palette.json'), JSON.stringify(pal));
  fs.writeFileSync(path.join(outDir, 'sheet.png'), Buffer.from(png.split(',')[1], 'base64'));
  const gz = zlib.gzipSync(bin, { level: 9 }).length;
  const once = index.filter(s => s.uses === 1);
  const report = {
    sprites: spr.length, grids: spr.filter(s => s.kind === 'grid').length, assets: spr.filter(s => s.kind === 'asset').length,
    usedOnce: once.length, usedOnceBytes: once.reduce((a, s) => a + s.len, 0),
    colors: pal.length, pixels: rawIdx,
    bytes: { rgb565_raw: raw565, index8_raw: rawIdx, rle: bin.length, rle_gzip: gz, index_json: fs.statSync(path.join(outDir, 'sprites.json')).size },
    errs: errs.slice(0, 5),
  };
  fs.writeFileSync(path.join(outDir, 'report.json'), JSON.stringify(report, null, 1));
  console.log(JSON.stringify(report, null, 1));
})();
