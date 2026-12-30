// 仮想プレイヤー1人に本物のゲームを遊ばせて、体験の記録を JSON で出す
// node tools/panel.js <game.full.html の絶対パス> <personas.json> <番号> [speed]
// 人物の性格（遊び方・せっかちさ・飽きやすさ）は personas.json に書く（tools/panel_make.py で作る）
const { chromium } = require('playwright'); const fs = require('fs');
(async () => {
  const [file, pfile, idx, speed = '16'] = process.argv.slice(2);
  const P = JSON.parse(fs.readFileSync(pfile, 'utf8'))[+idx];
  const b = await chromium.launch(); const pg = await b.newPage();
  const errs = [];
  pg.on('pageerror', e => errs.push('pageerror: ' + e.message));
  await pg.addInitScript(seed => { let s = seed; Math.random = () => (s = (s * 16807) % 2147483647) / 2147483647; }, 1000 + +idx * 7919);
  await pg.goto('file://' + file + '?fresh=1&speed=' + speed);
  await pg.waitForFunction(() => window.__gf);
  await pg.evaluate(P => {
    const gf = window.__gf, R = Math.random;
    const log = window.__log = { fish: [], quit: null, quitT: 0, ev: { seen: 0, ok: 0 }, mini: 0, gest: 0, visit: 0, presses: 0, mash: 0, zukanEnd: 0 };
    let lastMode = '', nextAct = 0, evAt = 0, evPlan = null, cur = null, sinceNew = 0, pgst = false, pvis = null, wasMini = false, miniNext = 0;
    const pick = s => {
      if (R() < P.follow && s.want && s.want !== 'none') return s.want;
      if (R() < P.net) return 'net';
      const w = P.bias, r = R() * (w[0] + w[1] + w[2]);
      return r < w[0] ? 'feed' : r < w[0] + w[1] ? 'clean' : 'touch';
    };
    const press = k => { gf.press(k); log.presses++; if (cur && cur.n && gf.mode === 'play') cur.n[k]++; };
    // 満タン時（結末を決める直前）の状態。結末の重み合わせ（tools/tune_panel.js）に使う
    const snap = s => ({ feeds: s.feeds, polishes: s.polishes, touches: s.touches, netCount: s.netCount, stress: s.stress, maxStress: s.maxStress,
      dirt: s.dirt, combos: s.combos, wantsMet: s.wantsMet, goldEaten: s.goldEaten || 0, starveTime: s.starveTime, swimTime: s.swimTime,
      satiety: s.satiety, bugPoints: s.bugPoints, qAll: !!(gf.g.allQuests && gf.g.allQuests()), last: s.lastEnding || null, zukan: [...s.zukan] });
    setInterval(() => {
      const m = gf.mode, T = gf.T, s = gf.g.s;
      if (log.quit) return;
      if (gf.gest && !pgst) log.gest++; pgst = gf.gest;
      if (gf.visitor && gf.visitor !== pvis) log.visit++; pvis = gf.visitor;
      if (m !== lastMode) {
        if (m === 'play' && lastMode !== 'play') cur = { t0: T, z0: s.zukan.size, n: { feed: 0, clean: 0, touch: 0, net: 0 } };
        if (m === 'card' && cur) {
          const isNew = s.zukan.size > cur.z0;
          log.fish.push({ c: gf.cause, life: Math.round(T - cur.t0), isNew, full: !!cur.full, n: cur.n, st: cur.st || snap(s) });
          sinceNew = isNew ? 0 : sinceNew + 1;
          // やめどき：持ち時間・新しいカードが出ない回数・最初の数匹で即死つづき
          if (T > P.budget) { log.quit = '持ち時間'; log.quitT = T; }
          else if (sinceNew >= P.boredFish) { log.quit = '同じ死因のくり返しで飽きた'; log.quitT = T; }
          else if (log.fish.length <= 3 && log.fish.filter(f => f.life < 15).length >= P.frustr) { log.quit = 'すぐ死んでいらいら'; log.quitT = T; }
          cur = null;
        }
        if (m === 'ending' && cur) { cur.full = true; cur.st = snap(s); }
        lastMode = m;
      }
      if (m === 'title') { press('touch'); return; }
      if (m === 'card') { if (!evAt) evAt = T + P.cardLook; if (T > evAt) { press('feed'); evAt = 0; } return; }
      if (m === 'dead') { press('net'); return; }
      if (m !== 'play') return;
      if (gf.mini) {   // ミニゲーム：その人の腕前で、ほどよい間をあけて押す
        if (!wasMini) { log.mini++; wasMini = true; }
        if (T > miniNext) { press('touch'); miniNext = T + 0.25 + (1 - P.skill) * 1.2 * R(); }
        return;
      }
      wasMini = false;
      const need = gf.evNeed;
      if (need) {
        if (!evPlan) { log.ev.seen++; evPlan = { at: T + P.react * (0.7 + R() * 0.6), ok: R() < P.skill }; }
        if (T > evPlan.at) { const k = evPlan.ok ? need : ['feed', 'clean', 'touch', 'net'].filter(x => x !== need)[R() * 3 | 0]; press(k); if (evPlan.ok) log.ev.ok++; evPlan = null; }
        return;
      }
      evPlan = null;
      if (gf.busy || T < nextAct) return;
      if (R() < P.mash) { for (let i = 0; i < 6; i++) press(['feed', 'clean', 'touch'][R() * 3 | 0]); log.mash++; nextAct = T + P.gap; return; }
      nextAct = T + P.gap * (0.5 + R());
      if (R() < P.idle) return;   // ながめているだけ
      press(pick(s));
    }, 10);
  }, P);
  const t0 = Date.now();
  while (true) {
    await pg.waitForTimeout(1000);
    const st = await pg.evaluate(() => ({ T: window.__gf.T, q: window.__log.quit }));
    if (st.q || st.T > P.budget + 240 || Date.now() - t0 > 240000) break;
  }
  const log = await pg.evaluate(() => { const l = window.__log; l.zukanEnd = window.__gf.g.s.zukan.size; l.T = Math.round(window.__gf.T); if (!l.quit) { l.quit = '持ち時間'; l.quitT = l.T; } return l; });
  console.log(JSON.stringify({ id: P.id, ...log, errs: [...new Set(errs)].slice(0, 5) }));
  await b.close();
})();
