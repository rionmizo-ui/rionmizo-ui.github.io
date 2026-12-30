// 案B 試作ページを作る：主役の金魚だけ図形で描く版 out/game-vec(.full).html（build2.js のあとに実行）
const fs = require('fs'), path = require('path');
const root = path.join(__dirname, '..'), out = path.join(root, 'out');
const code = fs.readFileSync(path.join(root, 'src', 'fishvec.js'), 'utf8');
let min = code;
const write = () => {
  for (const [from, to, js] of [['game.full.html', 'game-vec.full.html', code], ['game.html', 'game-vec.html', min]]) {
    let h = fs.readFileSync(path.join(out, from), 'utf8');
    h = h.replace(/<title>[^<]*<\/title>/, '<title>bye bye 金魚（なめらか金魚・試作）</title>')
      .replace('bye bye 金魚</div>', 'bye bye 金魚 <small style="font-size:11px">なめらか金魚</small></div>')
      .replace('image-rendering:pixelated;image-rendering:crisp-edges;', '').replace('image-rendering: pixelated; image-rendering: crisp-edges; ', '');
    const i = h.indexOf('<script');
    h = h.slice(0, i) + '<script>window.GF_HIRES=4;' + js + '</script>\n' + h.slice(i);
    fs.writeFileSync(path.join(out, to), h); console.log(to, Buffer.byteLength(h));
  }
};
try { Promise.resolve(require(process.env.TERSER || 'terser').minify(code)).then(r => { min = r.code; write(); }); } catch (e) { write(); }
