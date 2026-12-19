// bake_cards.js — 死亡カードの絵の窓と図鑑のアイコンを、ブラウザ版（game.full.html）で描いて RGB を書き出す
// ESP32 版はこの絵をそのまま使う（死因ごとの小物を全部 C++ にしなくてよい・1ドットまで同じ）
// node tools/bake_cards.js game.full.html out.json
// 出力：{ card: {x,y,w,h}, cells: [{x,y,w,h}], colors: [...], ids: [...], cardPix: {id: {color: base64 RGB}}, cellPix: {id: base64 RGB} }
const { chromium } = require('playwright'); const fs = require('fs'), path = require('path');
(async () => {
  const [file, out] = process.argv.slice(2);
  const b = await chromium.launch(); const pg = await b.newPage();
  const errs = []; pg.on('pageerror', e => errs.push(e.message));
  await pg.goto('file://' + path.resolve(file)); await pg.waitForFunction(() => window.GoldfishSprites);
  await pg.waitForTimeout(500);   // 画像の読み込み
  const res = await pg.evaluate(() => {
    (window.__games || []).forEach(g => g.stop && g.stop());
    const S = GoldfishSprites, C = GoldfishLogic.CAUSES;
    const COLORS = ['orange', 'lime', 'pink', 'yellow', 'sky', 'purple'];
    const c = document.createElement('canvas'); c.width = 160; c.height = 240; const x = c.getContext('2d', { willReadFrequently: true });
    const grab = (r) => {
      const d = x.getImageData(r.x, r.y, r.w, r.h).data, o = new Uint8Array(r.w * r.h * 3);
      for (let i = 0; i < r.w * r.h; i++) { o[i * 3] = d[i * 4]; o[i * 3 + 1] = d[i * 4 + 1]; o[i * 3 + 2] = d[i * 4 + 2]; }
      let s = ''; for (let i = 0; i < o.length; i++) s += String.fromCharCode(o[i]); return btoa(s);
    };
    const clear = () => { x.setTransform(1, 0, 0, 1, 0, 0); x.globalAlpha = 1; x.imageSmoothingEnabled = false; x.fillStyle = '#000'; x.fillRect(0, 0, 160, 240); };
    // カードの絵の窓（sprites.js drawCard：x=10,y=40,w=140 → bx=17, by=65, 126×83）
    const card = { x: 17, y: 65, w: 126, h: 83 };
    const cardPix = {};
    for (const cs of C) {
      cardPix[cs.id] = {};
      for (const col of COLORS) { clear(); S.drawCard(x, cs, false, { no: 1, total: C.length, color: col }); cardPix[cs.id][col] = grab(card); }
    }
    // 図鑑のマス（drawZukan と同じ計算）。アイコンの clip の四角
    const COLS = C.length > 48 ? 7 : 6, nTot = Math.max(24, C.length), rows = Math.ceil(nTot / COLS), compact = rows > 4;
    const gap = compact ? 2 : 3, gy = compact ? 27 : 30, cw = COLS === 7 ? 20 : 23, gx = 11;
    const ch = compact ? Math.max(15, Math.floor((192 - gy - (rows - 1) * gap) / rows)) : 30;
    const cells = [];
    for (let k = 0; k < C.length; k++) {
      const cx = gx + (k % COLS) * cw, cy = gy + ((k / COLS) | 0) * (ch + gap);
      cells.push({ x: cx + 2, y: cy + 2, w: cw - 5, h: ch - (compact ? 8 : 10) });
    }
    // drawZukan のアイコンだけ（番号の文字は ESP32 のフォントで描くので、ここでは描かない）
    const cellPix = {};
    C.forEach((cs, k) => {
      const r = cells[k], cx = gx + (k % COLS) * cw, cy = gy + ((k / COLS) | 0) * (ch + gap), ending = cs.kind === 'ending';
      const iy = cy + (compact ? Math.round((ch - 7) / 2) : 12);
      clear(); x.fillStyle = ending ? '#c8eee2' : '#bfeee2'; x.fillRect(cx + 1, cy + 1, cw - 3, ch - 2);
      x.save(); x.beginPath(); x.rect(r.x, r.y, r.w, r.h); x.clip();
      S.drawCauseIcon(x, cx + cw / 2 - 1, iy, cs.id, compact ? (COLS === 7 ? 0.68 : 0.75) : 0.8); x.restore();
      cellPix[cs.id] = grab(r);
    });
    // 図鑑の下の枠の小さな絵（main.js drawZukanUI：34×28、動きは止めて t=0.2）
    const small = { x: 12, y: 197, w: 34, h: 28 }, smallPix = {};
    for (const cs of C) {
      clear(); x.fillStyle = '#bfe8df'; x.fillRect(small.x, small.y, small.w, small.h);
      x.save(); x.beginPath(); x.rect(small.x, small.y, small.w, small.h); x.clip(); S.drawCauseIcon(x, 29, 194 + 18, cs.id, 1, 0.2); x.restore();
      smallPix[cs.id] = grab(small);
    }
    const recipe = {}; for (const cs of C) recipe[cs.id] = GoldfishLogic.recipe ? GoldfishLogic.recipe(cs.id) : [];
    return { card, cells, small, smallPix, recipe, colors: COLORS, ids: C.map(q => q.id), cardPix, cellPix, layout: { COLS, gap, gy, cw, gx, ch, compact } };
  });
  // 図鑑のヒント（main.js の HINTS）
  const mj = fs.readFileSync(path.join(__dirname, '../src/main.js'), 'utf8');
  const m = /const HINTS = (\{[\s\S]*?\n  \});/.exec(mj);
  res.hints = eval('(' + m[1] + ')');
  fs.writeFileSync(out, JSON.stringify(res)); console.log('errs', errs, 'ids', res.ids.length, 'layout', JSON.stringify(res.layout)); await b.close();
})();
