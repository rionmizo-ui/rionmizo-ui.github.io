// soundcheck_scan.js — 全部の場面を早送りで動かして、鳴った音と時刻を JSON にする（build_soundcheck.sh から呼ぶ）
const fs = require('fs'), dec = new TextDecoder();
const GEST = ['こっちを見る', 'あくび', 'しゃっくり', '泡をはく', '芸をじまんする', 'ダンス', '砂をつつく', 'くしゃみ', 'ガラスにぶつかる', 'うたた寝 → 起こす'];
const VIS = ['タニシ', 'カニ', 'エビ', 'カメ', 'ドジョウ', 'ナマズ', 'カエル'];
const EV = ['猫の手', '停電', 'なぞの粒', 'UFO', '板前の手', 'おばけ', '釣り針', '猛暑', 'カメラ'];
const CARE = ['ゲームをはじめる', '次の金魚が来る', '図鑑の飾りが増えた時', '餌を食べる', '金の餌を食べる', '餌を入れすぎる', '大きくなる', '汚れた水槽を掃除', 'きれいな水槽を掃除', 'なでる', 'なでられるのを嫌がる', 'おせわ 3 つを続ける', '生きている金魚に網', '網に 3 回にげきる', '図鑑を開いて選ぶ', 'ごきげんの曲', 'ピンチの曲', '芸：ふくらんで、元にもどる', '芸：ジャンプして指にタッチ', '芸：指とくるくる回る', '芸：泡を追いかけてつつく', '芸：輪くぐり', '芸：死んだふり', '芸：ボールでシュート', '芸：リンボー', '芸：泡のハート', '芸：歌', '芸：指ずもう', '芸：ロケット', '芸：ムーンウォーク'];
(async () => {
  const mod = await WebAssembly.compile(fs.readFileSync(process.argv[2]));
  let ex, t = 0, log = [];
  const str = (p, n) => dec.decode(new Uint8Array(ex.memory.buffer, p, n));
  const imports = { env: { js_measure: (p, n, px) => n * px * 0.4, js_text() {}, js_save() {}, js_sound: (p, n) => log.push([t, str(p, n)]), js_tone: (...a) => log.push([t, '~' + a.map((v) => +v.toFixed(3)).join(',')]) },
    wasi_snapshot_preview1: { fd_write: () => 0, fd_seek: () => 70, fd_close: () => 0 } };
  const boot = async () => { ex = (await WebAssembly.instantiate(mod, imports)).exports; ex._initialize(); ex.kg_init(5, 0, 0, 1, 0, 2, 0); };
  await boot();
  const list = [], add = (g, k, i, n) => list.push({ g, k, i, n });
  CARE.forEach((n, i) => add('おせわ・画面', 1, i, n)); GEST.forEach((n, i) => add('金魚のしぐさ', 2, i, n));
  VIS.forEach((n, i) => { add('お客さん', 3, i * 2 + 1, n + '：仲よし'); add('お客さん', 3, i * 2, n + '：失敗'); });
  EV.forEach((n, i) => { add('できごと', 4, i * 2 + 1, n + '：成功'); add('できごと', 4, i * 2, n + '：失敗'); });
  const cstr = (p) => { const m = new Uint8Array(ex.memory.buffer); let e = p; while (m[e]) e++; return dec.decode(m.slice(p, e)); };
  const dead = []; for (let i = 0; i < ex.kg_causes(); i++) { const s = cstr(ex.kg_cause(i)); if (s) { const [no, end, name, id] = s.split('|'); dead.push({ no: +no, end: +end, i, name, id }); } }
  // お客さん・できごとから起きる死因は、その場面の「失敗」で見る（同じ演出を 2 回ならべない）
  const via = { cat: [4, 0], abducted: [4, 6], sushi: [4, 8], possessed: [4, 10], fished: [4, 12], boiled: [4, 14], photo: [4, 16], haircut: [3, 2], kicked: [3, 4], squashed: [3, 6], loach: [3, 8], catfish: [3, 10], frog: [3, 12] };
  dead.sort((a, b) => a.no - b.no).forEach((d) => { const v = via[d.id]; if (v) { const s = list.find((x) => x.k === v[0] && x.i === v[1]); s.n += ' → No.' + d.no + ' ' + d.name; s.want = d.i; } else { add(d.end ? '結末' : '途中の死因', 5, d.i, 'No.' + d.no + ' ' + d.name); list[list.length - 1].want = d.i; } });
  for (const s of list) {
    await boot(); t = 0; log = []; ex.kg_scene(s.k, s.i); let done = 0, last = 0;
    while (!done && t < 95) { done = ex.kg_scene_frame(1 / 30); t += 1 / 30; const w = ex.kg_where(); if (w >= 500) last = w - 500; }
    if (s.k === 4 && s.i === 4) { s.n = 'なぞの粒：食べた（毒だった時）'; s.want = 1; }
    const died = last || (s.want === 0 && ex.kg_where() === 500);
    if (s.want !== undefined ? last !== s.want : died) console.log('ちがう結果', s.n, last);
    if (t > 60) console.log('長い', s.n, t.toFixed(0));
    s.sec = Math.round(t); s.s = log.map(([a, b]) => [+a.toFixed(1), b]); delete s.want;
  }
  const names = [...new Set(list.flatMap((s) => s.s.map((q) => q[1])))];
  fs.writeFileSync(process.argv[3], JSON.stringify({ list, dead: Object.fromEntries(dead.map((d) => [d.i, 'No.' + d.no + ' ' + d.name])), gest: GEST, vis: VIS, ev: EV }));
  console.log('場面', list.length, '音', names.length, names.join(' ')); console.log('曲だけの場面', list.filter((s) => !s.s.some((q) => !q[1].startsWith('bgm:'))).map((s) => s.n).join('、') || 'なし');
})();
