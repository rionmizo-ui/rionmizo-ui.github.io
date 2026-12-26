// なめらか版を作る：out/game.html と out/game.full.html に src/smooth.js を足して
// out/game-smooth.html と out/game-smooth.full.html を書く（build2.js のあとに実行）
const fs = require('fs'), path = require('path');
const root = path.join(__dirname, '..'), out = path.join(root, 'out');
let code = fs.readFileSync(path.join(root, 'src', 'smooth.js'), 'utf8');
let min = code;
try {
  const terser = require(process.env.TERSER || 'terser');
  Promise.resolve(terser.minify(code)).then(r => { min = r.code; write(); });
} catch (e) { write(); }
function write() {
  for (const [from, to, js] of [['game.full.html', 'game-smooth.full.html', code], ['game.html', 'game-smooth.html', min]]) {
    let h = fs.readFileSync(path.join(out, from), 'utf8');
    h = h.replace(/<title>[^<]*<\/title>/, '<title>bye bye 金魚（なめらか版・試作）</title>')
      .replace('bye bye 金魚</div>', 'bye bye 金魚 <small style="font-size:11px">なめらか版</small></div>');
    const i = h.lastIndexOf('</body>');
    h = h.slice(0, i) + '<script>' + js + '</script>\n' + h.slice(i);
    fs.writeFileSync(path.join(out, to), h);
    console.log(to, Buffer.byteLength(h));
  }
}
