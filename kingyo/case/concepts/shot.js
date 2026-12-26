const { chromium } = require('playwright'); const http = require('http'); const fs = require('fs'); const path = require('path');
const srv = http.createServer((q, s) => { const f = path.join(__dirname, decodeURIComponent(q.url.split('?')[0]));
  const t = f.endsWith('.js') ? 'text/javascript' : f.endsWith('.json') ? 'application/json' : 'text/html';
  fs.readFile(f, (e, d) => { if (e) { s.writeHead(404); s.end(); } else { s.writeHead(200, {'Content-Type': t}); s.end(d); } }); }).listen(8765);
(async () => { const b = await chromium.launch({args:['--use-gl=swiftshader','--enable-unsafe-swiftshader']}); const p = await b.newPage({viewport:{width:700,height:760}});
  p.on('console', m => console.log(m.text())); p.on('pageerror', e => console.log('ERR', e.message));
  for (const a of process.argv.slice(2)) { const [n, az, el, out] = a.split(',');
    await p.goto(`http://localhost:8765/render.html?f=${n}.json&az=${az}&el=${el}`); await p.waitForFunction('window.done', null, {timeout: 20000});
    await p.screenshot({path: out}); }
  await b.close(); srv.close(); })();
