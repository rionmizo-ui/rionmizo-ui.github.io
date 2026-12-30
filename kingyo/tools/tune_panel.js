// 100人パネルの「満タン時の状態」を使って、結末の重みを合わせる（v24.2）
// node tools/tune_panel.js <パネル結果フォルダ> [回数=40] [write]
//   panel.js が fish[].st に満タン時の状態を残すので、それぞれの金魚で「当てはまる結末」と重みから
//   出る確率を計算し、14種がなるべく同じ割合になるように重みを少しずつ直す（抽選はしないので毎回同じ結果）。
//   write を付けると src/logic.js の ENDING_RULES の w: を書きかえる。
const fs = require('fs'), path = require('path');
const root = path.join(__dirname, '..');
const L = require(path.join(root, 'src/logic.js'));
const [dir, itArg, write] = process.argv.slice(2);
const ITERS = +(itArg || 40);
const fish = [];
for (const f of fs.readdirSync(dir).filter(f => /^r_\d+\.json$/.test(f))) {
  try {
    const r = JSON.parse(fs.readFileSync(path.join(dir, f), 'utf8').trim().split('\n').pop());
    for (const x of r.fish) if (x.full && x.st) fish.push(x.st);
  } catch (e) {}
}
// 2つ目のフォルダ（任意）：tune.js の DUMP で書き出した r_sim.json など。MIX=0.25 なら全体の25%ぶんの重さで混ぜる
const MIX = +(process.env.MIX || 0), SIMF = process.env.SIM;
const wt = fish.map(() => 1);
if (SIMF && MIX > 0) {
  const sim = JSON.parse(fs.readFileSync(SIMF, 'utf8')).fish.map(x => x.st);
  const n0 = fish.length, k = MIX / (1 - MIX) * n0 / sim.length;
  for (const st of sim) { fish.push(st); wt.push(k); }
  console.log('tune.js の金魚', sim.length, '匹を', Math.round(MIX * 100) + '% ぶん混ぜる');
}
const WSUM = wt.reduce((a, b) => a + b, 0);
const rules = L.ENDING_RULES, W = {};
for (const r of rules) W[r.id] = r.w;
const fits = fish.map(st => rules.filter(r => r.test(st)).map(r => {
  let m = 1;
  if (r.id === 'bug') m *= Math.min(400, Math.pow(1 + (st.bugPoints || 0), 2));
  if (!(st.zukan || []).includes(r.id)) m *= st.qAll ? 4 : 2;
  if (r.id === st.last) m *= 0.5;
  return [r.id, m];
}));
function shares() {
  const p = {}; for (const r of rules) p[r.id] = 0;
  fits.forEach((c, i) => {
    const sum = c.reduce((a, [id, m]) => a + W[id] * m, 0);
    for (const [id, m] of c) p[id] += W[id] * m / sum * wt[i] / WSUM;
  });
  return p;
}
const show = p => rules.map(r => `${r.id}:${(p[r.id] * 100).toFixed(1)}`).join(' ');
const cv = p => { const v = Object.values(p), m = v.reduce((a, b) => a + b) / v.length; return Math.sqrt(v.reduce((a, b) => a + (b - m) ** 2, 0) / v.length) / m; };
// どの結末に当てはまる金魚が何%いるか（条件の広さ）
const reach = {}; for (const r of rules) reach[r.id] = 0;
for (const c of fits) for (const [id] of c) reach[id]++;
console.log('満タンの金魚', fish.length, '匹');
console.log('条件に当てはまる割合 ', rules.map(r => `${r.id}:${Math.round(reach[r.id] / fish.length * 100)}%`).join(' '));
let p = shares();
console.log('いまの重み          ', show(p), ' CV', cv(p).toFixed(3));
const target = 1 / rules.length;
for (let i = 0; i < ITERS; i++) {
  for (const r of rules) if (p[r.id] > 0) W[r.id] = Math.min(2000, Math.max(0.001, W[r.id] * Math.pow(target / p[r.id], 0.6)));
  p = shares();
}
console.log('合わせたあと        ', show(p), ' CV', cv(p).toFixed(3));
const sig = v => +v.toPrecision(3);
console.log('W=' + JSON.stringify(Object.fromEntries(rules.map(r => [r.id, sig(W[r.id])]))));
if (write === 'write') {
  const file = path.join(root, 'src/logic.js');
  let src = fs.readFileSync(file, 'utf8');
  for (const r of rules) src = src.replace(new RegExp(`(\\{ id: '${r.id}',\\s*w: )[0-9.e-]+`), `$1${sig(W[r.id])}`);
  fs.writeFileSync(file, src);
  console.log('src/logic.js を書きかえました');
}
