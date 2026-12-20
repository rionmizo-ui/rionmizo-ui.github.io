// ※ 2026-12-20：これは古いコピー（kingyo/esp32/src）を比べる。本体のルール（kingyo/firmware/src/logic.cpp）は
//   その25・その28 で JS 版とちがうルールになったので、firmware/native/logic_test.cpp で確かめる。
// JS 版のルール（src/logic.js）と ESP32 用 C++ 版（esp32/src/logic.cpp）が、1手ごとに同じ結果になるか比べる。
// node tools/logic_difftest.js [回数=200] [1回の手数=400]
// C++ は g++ でこの場でビルドする。乱数は両方とも同じ Park-Miller（seed は回ごとに変える）。
const L = require('../src/logic.js');
const { execFileSync } = require('child_process');
const fs = require('fs'), path = require('path'), os = require('os');
const root = path.join(__dirname, '..');
const bin = path.join(os.tmpdir(), 'kingyo_difftest');
execFileSync('g++', ['-std=c++11', '-O1', '-Wall', '-I', path.join(root, 'esp32/src'), path.join(root, 'esp32/src/logic.cpp'), path.join(root, 'esp32/test/difftest.cpp'), '-o', bin], { stdio: 'inherit' });

const RUNS = +(process.argv[2] || 200), STEPS = +(process.argv[3] || 400);
const g17 = x => (typeof x === 'boolean' ? (x ? 1 : 0) : x);
const pmk = seed => { let s = seed; return () => (s = (s * 16807) % 2147483647) / 2147483647; };

function stateLine(g) {
  const s = g.s, wc = k => s.wantCool[k] || 0;
  return ' | ' + [s.gauge, s.satiety, s.dirt, s.dirtAcc, s.poopToDirt, s.rotToDirt, s.stress, s.feeds, s.polishes, s.touches, s.swimTime, s.starveTime,
    s.netEscapes, s.smugCount, s.touchStreak, s.maxStress, s.netCount, s.fullTime, s.sinceTouch, s.want, s.wantScore, s.wantLeft,
    wc('feed'), wc('clean'), wc('touch'), s.combo.length ? s.combo.join(',') : '-',
    s.wantsMet, s.combos, s.totalEaten, s.poopCount, s.pelletCount, s.okawariLeft, g17(s.okawariUsed), s.okawariFed, s.goldEaten, s.bugPoints,
    s.phase, s.cause || '-', s.persona || '-', s.growAcc, s.careN, s.lastEnding || '-', s.zukan.size, s.fishNo].join(' ') +
    '   Q ' + [...s.quests, s.qDone, s.tricks, s.cleaned, s.friends, s.evOk, s.okawaris, g17(s.reachedFull), s.stars].join(' ');
}

const GEST = ['bonk', 'hiccup', 'tail', 'sneeze', 'nap', 'peek'], VIS = ['crab', 'turtle', 'loach', 'catfish', 'shrimp', 'frog'], BTN = ['feed', 'clean', 'touch', 'net'];
const IDS = L.CAUSES.map(c => c.id);

// 手順を作る（ゲームらしい流れを多めに、でたらめな手も混ぜる）
function makeScript(R, n) {
  const out = []; let t = 0;
  const pick = a => a[Math.floor(R() * a.length)];
  out.push('N');
  for (let i = 0; i < n; i++) {
    const r = R();
    if (r < 0.25) { const dt = [0.0417, 0.1, 0.5, 1, 3, 7.3][Math.floor(R() * 6)]; t += dt; out.push(`T ${dt} ${R() < 0.85 ? 1 : 0}`); if (R() < 0.5) out.push('QC'); }
    else if (r < 0.37) { out.push(`F ${Math.floor(R() * 4) * 3}`); const k = Math.floor(R() * 4); for (let j = 0; j < k; j++) out.push('E'); if (R() < 0.2) out.push('R'); out.push(`FF ${k === 3 ? 1 : 0} ${R() < 0.2 ? 1 : 0}`); }
    else if (r < 0.45) { out.push('C'); if (R() < 0.9) out.push('CF'); }
    else if (r < 0.57) { out.push('RC'); out.push('H'); if (R() < 0.9) out.push('HF'); }
    else if (r < 0.61) out.push('X');
    else if (r < 0.67) { t += R() * 0.4; out.push(`P ${pick(BTN)} ${t.toFixed(3)}`); }
    else if (r < 0.70) out.push(`G ${pick(GEST)}`);
    else if (r < 0.73) out.push(`V ${pick(VIS)}`);
    else if (r < 0.74) out.push('O');
    else if (r < 0.77) out.push(`S ${[-20, -5, 3, 10, 30][Math.floor(R() * 5)]}`);
    else if (r < 0.78) out.push(`B ${1 + Math.floor(R() * 3)}`);
    else if (r < 0.80) out.push('W');
    else if (r < 0.83) out.push('L');
    else if (r < 0.85) out.push('Y');
    else if (r < 0.87) out.push('CAN ' + Math.floor(R() * 16));
    else if (r < 0.89) out.push('CAND');
    else if (r < 0.91) { out.push('D'); out.push('CAND'); }
    else if (r < 0.93) { const id = R() < 0.1 ? 'nosuch' : pick(IDS); out.push('K ' + id); out.push('Q ' + id); }
    else if (r < 0.95) out.push(R() < 0.5 ? 'SL' : 'QC');
    else if (r < 0.955) out.push('QE ' + (R() < 0.5 ? 'event' : 'friend'));
    else if (r < 0.97) out.push('N');
    else out.push('E');
  }
  return out;
}

function runJS(script, seedA, seedB) {
  const store = {}; const storage = { getItem: k => store[k] || null, setItem: (k, v) => { store[k] = v; } };
  const lines = []; let g;
  for (const ln of script) {
    const [op, a, b] = ln.split(' ');
    if (op === 'SEED') { g = L.create({ rng: pmk(+a), aux: pmk(+b), storage }); lines.push('SEED' + stateLine(g)); continue; }
    let res = [];
    const s = g.s;
    switch (op) {
      case 'N': res = [g.newFish().instantDeath]; break;
      case 'T': { const o = g.tick(+a, b === '1'); res = [o.dirtUp, !!o.grew, !!o.wantChanged]; break; }
      case 'CAN': res = [g.canFeed(+a)]; break;
      case 'F': { const o = g.startFeed(+a); res = [o.willEat, o.accident || '-', o.gold, o.pellets, o.okawari]; break; }
      case 'E': { const o = g.eatPellet(); res = [o.poop, o.dirtUp]; break; }
      case 'R': res = [g.pelletRotted().dirtUp]; break;
      case 'FF': { const o = g.finishFeed(a === '1', b === '1'); res = [o.gaugeUp, !!o.wantMet, !!o.combo, !!o.okawari]; break; }
      case 'C': { const o = g.startClean(); res = [o.effective, o.accident || '-']; break; }
      case 'CF': { const o = g.finishClean(); res = [o.gaugeUp, !!o.wantMet, !!o.combo, !!o.okawari]; break; }
      case 'RC': res = [g.refuseChance()]; break;
      case 'H': { const o = g.startTouch(); res = [o.hungry, !!o.refused, o.reaction || '-', o.accident || '-']; break; }
      case 'HF': { const o = g.finishTouch(); res = [o.gaugeUp, !!o.wantMet, !!o.combo, !!o.okawari]; break; }
      case 'X': { const o = g.net(); res = [o.caught, o.smug, !!o.ignored]; break; }
      case 'P': res = [g.press(a, +b).bugPoint]; break;
      case 'G': res = [g.gestureAccident(a) || '-']; break;
      case 'V': res = [g.visitorAccident(a) || '-']; break;
      case 'O': res = [g.ateGold()]; break;
      case 'S': g.addStress(+a); break;
      case 'B': res = [g.bonus(+a)]; break;
      case 'W': res = [g.favorite() || '-']; break;
      case 'D': res = [g.decideEnding()]; break;
      case 'K': g.die(L.CAUSE_BY_ID[a] ? a : null); break;
      case 'Q': res = [g.record(L.CAUSE_BY_ID[a] ? a : null).isNew]; break;
      case 'QC': res = [g.checkQuests().reduce((a, i) => a | (1 << i), 0)]; break;
      case 'QE': g.questEvent(a); break;
      case 'L': res = [g.leaning()]; break;
      case 'Y': res = [g.thought() || '-']; break;
      case 'CAND': res = g.candidates().map(c => c.id + ':' + c.w); break;
      case 'SL': { const ok = g.save(); const before = JSON.stringify([s, [...s.zukan]]); const ok2 = g.load(); res = [ok, ok2 && JSON.stringify([s, [...s.zukan]]) === before]; break; }
    }
    lines.push(op + (res.length ? ' ' + res.map(g17).join(' ') : '') + stateLine(g));
  }
  return lines;
}

const tokEq = (x, y) => x === y || (/^[-\d.e+]+$/.test(x) && /^[-\d.e+]+$/.test(y) && Number(x) === Number(y)) ||
  (x.includes(':') && y.includes(':') && x.split(':')[0] === y.split(':')[0] && Number(x.split(':')[1]) === Number(y.split(':')[1]));

let total = 0, bad = 0; const opCount = {};
for (let run = 0; run < RUNS; run++) {
  const R = pmk(777 + run * 131);
  const seedA = 1 + run * 7919, seedB = 2 + run * 104729;
  const script = ['SEED ' + seedA + ' ' + seedB, ...makeScript(R, STEPS)];
  const js = runJS(script, seedA, seedB);
  const cpp = execFileSync(bin, { input: script.join('\n') + '\n' }).toString().trim().split('\n');
  for (let i = 0; i < script.length; i++) {
    total++; const op = script[i].split(' ')[0]; opCount[op] = (opCount[op] || 0) + 1;
    const a = (js[i] || '').trim().split(/\s+/), b = (cpp[i] || '').trim().split(/\s+/);
    const same = a.length === b.length && a.every((x, k) => tokEq(x, b[k]));
    if (!same) {
      bad++;
      if (bad <= 5) {
        console.log(`ちがう: 回${run} 手${i} 「${script[i]}」`);
        console.log('  JS : ' + js[i]); console.log('  C++: ' + cpp[i]);
        const k = a.findIndex((x, j) => !tokEq(x, b[j])); console.log(`  ${k}番目の値: JS=${a[k]} C++=${b[k]}`);
      }
      break;   // 1回ずれたら、その回の残りは比べない
    }
  }
}
const kinds = Object.keys(opCount).length;
console.log(`比べた手: ${total}（${RUNS}回×約${STEPS}手、手の種類 ${kinds}） 一致しなかった回: ${bad}`);
console.log('手ごとの回数: ' + Object.entries(opCount).map(([k, v]) => k + '=' + v).join(' '));
process.exit(bad ? 1 : 0);
