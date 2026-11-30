// 前と後で画面が同じか比べる。乱数・時計を固定して、見本の49場面（sample）か本編6本（game）の画面ハッシュ列を出す
// 使い方: node tools/sameview.js sample 前/sample.html > a.json; node tools/sameview.js sample 後/sample.html > b.json; で a と b の out を比べる
const { chromium } = require('playwright');
const { resolve } = require('path'); const { pathToFileURL } = require('url');
(async () => {
  const [kind, file] = process.argv.slice(2);
  const b = await chromium.launch(); const pg = await b.newPage(); const errs = [];
  pg.on('pageerror', e => errs.push(e.message));
  await pg.addInitScript(() => {
    let st = 1; window.__seed = n => { st = n >>> 0 || 1; };
    Math.random = () => { st ^= st << 13; st >>>= 0; st ^= st >>> 17; st ^= st << 5; st >>>= 0; return st / 4294967296; };
    let pt = 0; performance.now = () => (pt += 16); Date.now = () => 1700000000000;
    window.GF_NO_AUTOMOUNT = true;
  });
  await pg.goto(pathToFileURL(resolve(file)).href);
  await pg.waitForTimeout(1500);
  const out = await pg.evaluate(async (kind) => {
    document.querySelectorAll('.tank').forEach(t => t.remove()); (window.__games || []).forEach(g => g.stop());
    const h = cv => { const d = cv.getContext('2d').getImageData(0, 0, cv.width, cv.height).data; let x = 2166136261; for (let i = 0; i < d.length; i++) { x ^= d[i]; x = Math.imul(x, 16777619); } return (x >>> 0).toString(36); };
    const res = {};
    if (kind === 'sample') {
      const cases = [...GoldfishLogic.CAUSES.map(c => ({ id: c.id })), { id: 'bird', touch: 'rocket' }];
      for (const c of cases) {
        __seed(12345); const cv = document.createElement('canvas'); cv.width = 160; cv.height = 240;
        const g = GoldfishGame.mount(cv, { demo: c.id, touch: c.touch, manual: true }); const hs = [];
        for (let f = 0; f < 70 * 24; f++) { g.step(1 / 24); if (f % 6 === 0) hs.push(h(cv)); if (g.mode === 'card') { hs.push('card:' + g.cause + ':' + h(cv)); for (let k = 0; k < 24; k++) g.step(1/24); hs.push(h(cv)); break; } }
        g.stop(); res[c.id + (c.touch || '')] = hs.join(',');
      }
    } else {
      for (const seed of [1, 2, 3, 4, 5, 6]) {
        __seed(seed * 7919); const cv = document.createElement('canvas'); cv.width = 160; cv.height = 240;
        const g = GoldfishGame.mount(cv, { manual: true }); const hs = []; const btn = ['feed', 'clean', 'touch', 'net'];
        let r = seed;
        for (let f = 0; f < 24 * 600; f++) {
          g.step(1 / 24);
          if (f % 30 === 0) { r = (r * 1103515245 + 12345) & 0x7fffffff; const m = g.mode; if (m === 'title' || m === 'card') g.press('touch'); else if (m === 'dead') g.press('net'); else if (g.evNeed) g.press(g.evNeed); else if (!g.busy) g.press(btn[r % (r % 20 === 0 ? 4 : 3)]); }
          if (f % 12 === 0) hs.push(g.mode + ':' + h(cv));
        }
        g.stop(); res['seed' + seed] = hs.join(',');
      }
    }
    return res;
  }, kind);
  console.log(JSON.stringify({ out, errs }));
  await b.close();
})();
