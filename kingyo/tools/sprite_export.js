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
    GoldfishSprites.setHook((kind, g, name, frames) => {
      if (seen.has(g)) return; seen.add(g);
      let w, h, idx;
      if (kind === 'grid') {
        w = g.w; h = g.h; idx = new Array(w * h);
        for (let i = 0; i < w * h; i++) idx[i] = g.c[i] ? palOf(css(g.c[i])) : -1;
      } else {
        w = g.width; h = g.height; const d = g.getContext('2d').getImageData(0, 0, w, h).data; idx = new Array(w * h);
        for (let i = 0; i < w * h; i++) idx[i] = d[i * 4 + 3] < 128 ? -1 : palOf('#' + [0, 1, 2].map(k => d[i * 4 + k].toString(16).padStart(2, '0')).join(''));
      }
      const key = w + 'x' + h + ':' + idx.join(',');
      if (keys.has(key)) { sprites[keys.get(key)].uses++; return; }
      keys.set(key, sprites.length);
      sprites.push({ kind, name: name || null, frames: frames || 1, w, h, ox: g.ox || 0, oy: g.oy || 0, idx, uses: 1 });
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
  for (let k = 0; k < 6; k++) n = await run(null, null, 240 * 24);
  console.log('ふつうの遊び（6回×4分）のあと', n, '枚');
  const data = await pg.evaluate(() => ({ spr: window.__spr, pal: [...window.__pal.keys()] }));
  await b.close();

  // 書き出し：1枚ずつ「行ごとのランレングス（透明の長さ・色番号つきの長さ）」で詰める
  fs.mkdirSync(outDir, { recursive: true });
  const bufs = [], index = []; let raw565 = 0, rawIdx = 0, off = 0;
  for (const [i, s] of data.spr.entries()) {
    const out = [];
    for (let y = 0; y < s.h; y++) {
      let x = 0; const row = [];
      while (x < s.w) {
        let skip = 0; while (x < s.w && s.idx[y * s.w + x] < 0 && skip < 255) { skip++; x++; }
        if (x >= s.w) break;
        const c = s.idx[y * s.w + x]; let len = 0;
        while (x < s.w && s.idx[y * s.w + x] === c && len < 255) { len++; x++; }
        row.push(skip, len, c & 255, c >> 8);
      }
      out.push(row.length / 4, ...row);
    }
    const buf = Buffer.from(out.flatMap(v => (v > 255 ? [v & 255, v >> 8] : [v])));
    // 上の詰め方は、数が 255 以下なので 1 バイトずつ（色番号は下位・上位の2バイト）
    bufs.push(buf); index.push({ i, kind: s.kind, name: s.name, frames: s.frames, w: s.w, h: s.h, ox: s.ox, oy: s.oy, uses: s.uses, off, len: buf.length });
    off += buf.length; raw565 += s.w * s.h * 2; rawIdx += s.w * s.h;
  }
  const bin = Buffer.concat(bufs);
  fs.writeFileSync(path.join(outDir, 'sprites.bin'), bin);
  fs.writeFileSync(path.join(outDir, 'sprites.json'), JSON.stringify(index));
  fs.writeFileSync(path.join(outDir, 'palette.json'), JSON.stringify(data.pal));
  const gz = zlib.gzipSync(bin, { level: 9 }).length;
  const report = {
    sprites: data.spr.length, grids: data.spr.filter(s => s.kind === 'grid').length, assets: data.spr.filter(s => s.kind === 'asset').length,
    colors: data.pal.length, pixels: rawIdx,
    bytes: { rgb565_raw: raw565, index8_raw: rawIdx, rle: bin.length, rle_gzip: gz, index_json: fs.statSync(path.join(outDir, 'sprites.json')).size },
    errs: errs.slice(0, 5),
  };
  fs.writeFileSync(path.join(outDir, 'report.json'), JSON.stringify(report, null, 1));
  console.log(JSON.stringify(report, null, 1));

  // 一覧の画像（使われた回数の多い順、最大 1200 枚）
  const top = data.spr.map((s, i) => [s, i]).sort((a, b) => b[0].uses - a[0].uses).slice(0, 1200);
  const b2 = await chromium.launch(); const p2 = await b2.newPage();
  const png = await p2.evaluate(({ top, pal }) => {
    const W = 1200, pad = 2; let x = 0, y = 0, rowH = 0; const pos = [];
    for (const [s] of top) { if (x + s.w > W) { x = 0; y += rowH + pad; rowH = 0; } pos.push([x, y]); x += s.w + pad; rowH = Math.max(rowH, s.h); }
    const c = document.createElement('canvas'); c.width = W; c.height = y + rowH; const g = c.getContext('2d');
    g.fillStyle = '#5fcfb8'; g.fillRect(0, 0, c.width, c.height);
    top.forEach(([s], k) => { const [px, py] = pos[k]; for (let i = 0; i < s.w * s.h; i++) if (s.idx[i] >= 0) { g.fillStyle = pal[s.idx[i]]; g.fillRect(px + i % s.w, py + ((i / s.w) | 0), 1, 1); } });
    return c.toDataURL('image/png');
  }, { top: top.map(([s, i]) => [{ w: s.w, h: s.h, idx: s.idx }, i]), pal: data.pal });
  fs.writeFileSync(path.join(outDir, 'sheet.png'), Buffer.from(png.split(',')[1], 'base64'));
  await b2.close();
})();
