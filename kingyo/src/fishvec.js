// 案B 試作：主役の金魚1匹だけを、ドットではなく図形（なめらかな線）で描く。
// ゲーム本体（main.js）が細かい画面（GF_HIRES 倍）で動いているときだけ使う。
// 描けない姿（死に際・変身・特別な飾りなど）は false を返し、今までのドット絵にまかせる。
(function (root) {
  var FK = '#2a1408';
  var COLS = {
    orange: ['#ff890a', '#e06a00'], lime: ['#bdf51c', '#89c017'], pink: ['#ff82ac', '#dc5987'],
    yellow: ['#ffda29', '#e5a719'], sky: ['#60ddf3', '#32afce'], purple: ['#df9bf4', '#b471ce']
  };
  var BELLY = '#ffd2a8', FIN_LOW = '#ff890a', LIP = '#ff4a14', LIP_L = '#ff8a5a', MOUTH_IN = '#5a1a12',
    TONGUE = '#ff6a7a', BLUSH = 'rgba(255,122,138,0.55)', TEAR = '#8ad8ff', HEART = '#ff3a6a';
  // 大きさは今のドット絵と同じ（rx, ry＝体の半径、tl＝尾の長さ、er＝目の半径）
  var ST = {
    1: { rx: 13, ry: 12, tl: 10, th: 0.68, er: 3.6 },
    2: { rx: 15.5, ry: 13.8, tl: 12.5, th: 0.83, er: 4.1 },
    3: { rx: 17, ry: 14.4, tl: 14, th: 1.02, er: 4.3 }
  };
  // このキーだけなら図形で描ける。ほかのキーがあればドット絵にまかせる
  var OK = { dir: 1, t: 1, mouth: 1, eyes: 1, stage: 1, color: 1, swimF8: 1, swimF: 1, turnF: 1, turn: 1, eatF: 1, surpF: 1,
    sx: 1, sy: 1, cheeks: 1, chewF: 1, chew: 1, blinkF: 1, rot: 1, look: 1, blush: 1, sweat: 1, wag: 1, front: 1, brows: 1,
    mark: 1, scale: 1, fx: 1 };
  function can(o) {
    for (var k in o) if (o[k] != null && o[k] !== false && !OK[k]) return false;
    return true;
  }
  function mouthOf(o) {
    if (o.chew != null && o.chew !== false && isFinite(+o.chew)) {
      var cp = ((+o.chew % 1) + 1) % 1, op = 0.5 - 0.5 * Math.cos(cp * Math.PI * 2);
      return op < 0.3 ? 'shut' : op < 0.75 ? 'half' : 'open';
    }
    var m = o.mouth;
    if (o.eatF != null) return ['open', 'open', 'half'][o.eatF] || 'open';
    if (m === 1 || m === true || m === 'o' || m === 'yawn') return 'open';
    if (m === 0 || m == null || m === false) return 'shut';
    return String(m);
  }
  function ell(c, x, y, rx, ry) { c.beginPath(); c.ellipse(x, y, Math.max(0.01, rx), Math.max(0.01, ry), 0, 0, Math.PI * 2); }
  function line(c, pts, w, col) {
    c.beginPath(); c.moveTo(pts[0], pts[1]); for (var i = 2; i < pts.length; i += 2) c.lineTo(pts[i], pts[i + 1]);
    c.lineWidth = w; c.strokeStyle = col || FK; c.lineCap = 'round'; c.lineJoin = 'round'; c.stroke();
  }
  function heart(c, x, y, s, col) {
    c.beginPath(); c.moveTo(x, y + s * 0.9);
    c.bezierCurveTo(x - s * 1.4, y - s * 0.1, x - s * 0.6, y - s * 1.1, x, y - s * 0.35);
    c.bezierCurveTo(x + s * 0.6, y - s * 1.1, x + s * 1.4, y - s * 0.1, x, y + s * 0.9);
    c.fillStyle = col; c.fill(); c.lineWidth = 0.8; c.strokeStyle = FK; c.stroke();
  }

  function eye(c, ex, ey, r, o, far) {
    var e = o.eyes || 'normal';
    if (o.blinkF === 2) e = 'closed';
    var lw = 1.1;
    if (e === 'closed' || e === 'calm') { line(c, [ex - r * 0.9, ey + r * 0.1, ex, ey + r * 0.45, ex + r * 0.9, ey + r * 0.1], 1.3); return; }
    if (e === 'happy') { line(c, [ex - r * 0.9, ey + r * 0.3, ex, ey - r * 0.4, ex + r * 0.9, ey + r * 0.3], 1.3); return; }
    if (e === 'tight') { line(c, [ex - r * 0.8, ey - r * 0.6, ex + r * 0.5, ey, ex - r * 0.8, ey + r * 0.6], 1.3); return; }
    if (e === 'x') { line(c, [ex - r * 0.7, ey - r * 0.7, ex + r * 0.7, ey + r * 0.7], 1.3); line(c, [ex + r * 0.7, ey - r * 0.7, ex - r * 0.7, ey + r * 0.7], 1.3); return; }
    var big = (e === 'surprised' || e === 'wide') ? 1.15 : 1;
    ell(c, ex, ey, r * big, r * big * 1.05); c.fillStyle = '#ffffff'; c.fill(); c.lineWidth = lw; c.strokeStyle = FK; c.stroke();
    if (e === 'dizzy') {
      c.beginPath(); for (var a = 0; a < 12; a += 0.4) { var rr = r * 0.08 * a; c.lineTo(ex + Math.cos(a + (o.t || 0) * 6) * rr, ey + Math.sin(a + (o.t || 0) * 6) * rr); }
      c.lineWidth = 0.9; c.strokeStyle = FK; c.stroke(); return;
    }
    var px = r * 0.28, py = 0, pr = r * 0.48;
    if (e === 'surprised' || e === 'wide') pr = r * 0.28;
    if (e === 'side') px = -r * 0.35;
    if (o.look === 'up') { px = r * 0.1; py = -r * 0.4; }
    if (o.look === 'down') { px = r * 0.1; py = r * 0.4; }
    if (o.look === 'front') px = 0;
    if (e === 'sparkle') pr = r * 0.6;
    ell(c, ex + px, ey + py, pr, pr * 1.08); c.fillStyle = FK; c.fill();
    // ひかり
    ell(c, ex + px - pr * 0.35, ey + py - pr * 0.4, pr * 0.32, pr * 0.32); c.fillStyle = '#ffffff'; c.fill();
    if (e === 'sparkle') { ell(c, ex + px + pr * 0.35, ey + py + pr * 0.35, pr * 0.16, pr * 0.16); c.fill(); }
    // まぶた
    var lid = null;
    if (o.blinkF === 1 || e === 'annoyed') lid = 0.05;
    if (e === 'smug') lid = 0.15;
    if (lid != null) {
      c.save(); ell(c, ex, ey, r * big, r * big * 1.05); c.clip();
      c.fillStyle = o._body; c.fillRect(ex - r * 1.5, ey - r * 1.5, r * 3, r * 1.5 + lid * r);
      c.restore(); line(c, [ex - r, ey + lid * r, ex + r, ey + lid * r], 1.1);
    }
    if (e === 'angry') { c.save(); ell(c, ex, ey, r, r * 1.05); c.clip(); c.beginPath(); c.moveTo(ex - r * 1.2, ey - r * 1.3); c.lineTo(ex + r * 1.2, ey - r * 1.3); c.lineTo(ex + r * 1.2, ey - r * 0.1); c.lineTo(ex - r * 1.2, ey - r * 0.75); c.closePath(); c.fillStyle = o._body; c.fill(); c.restore();
      line(c, [ex - r * 1.1, ey - r * 0.78, ex + r * 1.1, ey - r * 0.08], 1.2); }
    if (e === 'teary') { c.beginPath(); c.moveTo(ex + r * 0.2, ey + r * 0.9); c.quadraticCurveTo(ex - r * 0.5, ey + r * 2, ex + r * 0.2, ey + r * 2.2); c.quadraticCurveTo(ex + r * 0.9, ey + r * 2, ex + r * 0.2, ey + r * 0.9); c.fillStyle = TEAR; c.fill(); }
  }

  function mouth(c, mx, my, o, s) {
    var m = mouthOf(o);
    c.lineJoin = 'round';
    if (m === 'open' || m === 'half') {
      var h = m === 'open' ? 1 : 0.65;
      ell(c, mx, my, 4.2 * s, 3.4 * s * h); c.fillStyle = LIP; c.fill(); c.lineWidth = 1; c.strokeStyle = FK; c.stroke();
      ell(c, mx + 0.3 * s, my, 2.2 * s, 1.6 * s * h); c.fillStyle = MOUTH_IN; c.fill();
      if (o.mouth === 'tongue') { ell(c, mx + 0.6 * s, my + 1 * s, 1.4 * s, 1 * s); c.fillStyle = TONGUE; c.fill(); }
      ell(c, mx - 1.6 * s, my - 2 * s * h, 1.2 * s, 0.6 * s); c.fillStyle = LIP_L; c.fill();
      return;
    }
    if (m === 'grin' || m === 'smile') {
      c.beginPath(); c.moveTo(mx - 4 * s, my - 1.2 * s); c.quadraticCurveTo(mx, my + (m === 'grin' ? 4.5 : 3) * s, mx + 4 * s, my - 1.2 * s);
      c.quadraticCurveTo(mx, my + 0.8 * s, mx - 4 * s, my - 1.2 * s); c.fillStyle = m === 'grin' ? MOUTH_IN : LIP; c.fill();
      c.lineWidth = 1; c.strokeStyle = FK; c.stroke(); return;
    }
    if (m === 'wavy') {
      c.beginPath(); c.moveTo(mx - 4 * s, my);
      for (var i = 1; i <= 8; i++) c.lineTo(mx - 4 * s + i * s, my + (i % 2 ? -1 : 1) * 0.9 * s);
      c.lineWidth = 1.1; c.strokeStyle = FK; c.stroke(); return;
    }
    // 閉じた口（今の絵と同じ、ぷっくり赤いくちびる）
    var pw = m === 'pout' ? 3 : 4.4;
    ell(c, mx, my, pw * s, 3.2 * s); c.fillStyle = LIP; c.fill(); c.lineWidth = 1.2; c.strokeStyle = FK; c.stroke();
    ell(c, mx, my + 0.2 * s, pw * 0.55 * s, 0.9 * s); c.fillStyle = MOUTH_IN; c.fill();
    ell(c, mx - 1.2 * s, my - 1.4 * s, 1.1 * s, 0.5 * s); c.fillStyle = LIP_L; c.fill();
  }

  function mark(c, x, y, k, t) {
    c.save(); c.textAlign = 'center'; c.textBaseline = 'middle';
    var bob = Math.sin(t * 6) * 1;
    if (k === 'heart') heart(c, x, y + bob, 3.5, HEART);
    else if (k === '!' || k === '?' || k === 'note' || k === 'zzz') {
      var s = k === 'note' ? '♪' : k === 'zzz' ? 'z z' : k;
      c.font = 'bold 11px sans-serif'; c.lineWidth = 2.5; c.strokeStyle = '#ffffff'; c.strokeText(s, x, y + bob);
      c.fillStyle = k === '!' ? '#e0453a' : k === '?' ? '#3a7ad8' : FK; c.fillText(s, x, y + bob);
    } else if (k === 'anger') {
      for (var i = 0; i < 4; i++) { var a = i * Math.PI / 2 + Math.PI / 4; line(c, [x + Math.cos(a) * 1.2, y + Math.sin(a) * 1.2, x + Math.cos(a) * 3.6, y + Math.sin(a) * 3.6], 1.6, '#e0453a'); }
    } else { c.restore(); return false; }
    c.restore(); return true;
  }

  function drawFish(c, x, y, o) {
    o = o || {};
    if (!can(o)) return false;
    if (o.mark && !{ heart: 1, '!': 1, '?': 1, note: 1, zzz: 1, anger: 1 }[o.mark]) return false;
    var s = Math.round(+o.stage || 2); s = s < 1 ? 1 : s > 3 ? 3 : s;
    var S = ST[s], col = COLS[o.color] || COLS.orange, B = col[0], D = col[1];
    var t = +o.t || 0, wag = o.wag == null ? 1 : +o.wag || 0;
    var tv = o.front ? 0.5 : Math.max(0, Math.min(1, +o.turn || 0));
    var cs = Math.cos(Math.PI * tv), back = cs < 0;
    var dir = (+o.dir || 1) < 0 ? -1 : 1; if (back) dir = -dir;
    var sc = o.scale === true ? 2 : (+o.scale || 1);
    var front = Math.abs(cs) < 0.45;
    var kx = (front ? 1 : Math.max(0.6, Math.abs(cs))) * (o.sx == null ? 1 : +o.sx), ky = (o.sy == null ? 1 : +o.sy);
    var rx = S.rx, ry = S.ry;
    var oo = { eyes: o.eyes, blinkF: o.blinkF, look: o.look, t: t, _body: B };
    if (front) { drawFront(c, x, y, o, S, B, D, t, sc, kx, ky, oo); return true; }
    c.save();
    c.translate(x, y);
    if (o.rot) c.rotate(+o.rot);
    c.scale(dir * sc * kx, sc * ky);
    c.translate(2, 0);   // 体の中心（今のドット絵の位置に合わせる）
    // 尾びれ（体のうしろで、泳ぎに合わせてゆれる）
    var sw = Math.sin(t * Math.PI * 2 * 1.1 * wag) * 0.28;
    var tb = -rx + 3, th = ry * (0.5 + 0.35 * S.th);
    c.save(); c.translate(tb, 0); c.rotate(sw);
    c.beginPath(); c.moveTo(1, -3.5);
    c.quadraticCurveTo(-S.tl * 0.5, -th * 1.1, -S.tl - 1, -th);
    c.quadraticCurveTo(-S.tl * 0.55, -th * 0.15, -S.tl * 0.8, 0);
    c.quadraticCurveTo(-S.tl * 0.55, th * 0.15, -S.tl - 1, th);
    c.quadraticCurveTo(-S.tl * 0.5, th * 1.1, 1, 3.5); c.closePath();
    c.fillStyle = B; c.fill(); c.lineWidth = 1.3; c.strokeStyle = FK; c.stroke();
    line(c, [-1, -1.5, -S.tl * 0.75, -th * 0.6], 0.8, D); line(c, [-1, 1.5, -S.tl * 0.75, th * 0.6], 0.8, D);
    c.restore();
    // 背びれ
    var dp = Math.sin(t * Math.PI * 2 * 0.9) * 0.6;
    c.beginPath(); c.moveTo(-rx * 0.55, -ry * 0.78);
    c.quadraticCurveTo(-rx * 0.35 + dp, -ry - 6, rx * 0.05 + dp, -ry - 4.5);
    c.quadraticCurveTo(rx * 0.1, -ry - 1, rx * 0.3, -ry * 0.92); c.closePath();
    c.fillStyle = B; c.fill(); c.lineWidth = 1.2; c.strokeStyle = FK; c.stroke();
    line(c, [-rx * 0.3, -ry * 0.9, -rx * 0.15 + dp, -ry - 3], 0.7, D);
    // 下のひれ（足のような小さいひれ）
    var fp = Math.sin(t * Math.PI * 2 * 1.6) * 0.8;
    [[-rx * 0.25, 0], [rx * 0.3, 1]].forEach(function (f, i) {
      c.beginPath(); c.moveTo(f[0] - 2.4, ry * 0.86); c.quadraticCurveTo(f[0] - 2 + fp * (i ? -1 : 1), ry + 4.5, f[0] + 1.5, ry + 3.6);
      c.quadraticCurveTo(f[0] + 2.6, ry + 1.6, f[0] + 2.6, ry * 0.82); c.closePath();
      c.fillStyle = FIN_LOW; c.fill(); c.lineWidth = 1; c.strokeStyle = FK; c.stroke();
    });
    // 体
    var puff = o.cheeks ? 1.06 : 1;
    ell(c, 0, 0, rx, ry * puff); c.fillStyle = B; c.fill();
    c.save(); ell(c, 0, 0, rx, ry * puff); c.clip();
    // おなか
    c.beginPath(); c.moveTo(-rx - 2, ry * 0.32); c.quadraticCurveTo(0, ry * 0.12, rx + 2, ry * 0.2); c.lineTo(rx + 2, ry + 2); c.lineTo(-rx - 2, ry + 2); c.closePath();
    c.fillStyle = BELLY; c.fill();
    // 背中の影とうろこ
    ell(c, -rx * 0.55, -ry * 0.55, rx * 0.7, ry * 0.55); c.fillStyle = D; c.globalAlpha = 0.35; c.fill(); c.globalAlpha = 1;
    [[-rx * 0.45, -ry * 0.1], [-rx * 0.15, -ry * 0.35], [-rx * 0.62, -ry * 0.45]].forEach(function (p) {
      c.beginPath(); c.arc(p[0], p[1], 2.6, -Math.PI * 0.45, Math.PI * 0.45); c.lineWidth = 0.9; c.strokeStyle = D; c.stroke();
    });
    // つや
    ell(c, -rx * 0.15, -ry * 0.62, rx * 0.32, ry * 0.12); c.fillStyle = 'rgba(255,255,255,0.35)'; c.fill();
    c.restore();
    ell(c, 0, 0, rx, ry * puff); c.lineWidth = 1.5; c.strokeStyle = FK; c.stroke();
    // ほお
    if (o.blush || o.cheeks) { ell(c, -rx * 0.05, ry * 0.25, 2.8, 1.6); c.fillStyle = BLUSH; c.fill(); }
    // 目（奥の目→手前の目）
    var er = S.er * 1.4;
    eye(c, rx * 0.74, -ry * 0.26, er * 0.88, oo, true);
    eye(c, rx * 0.18, -ry * 0.24, er, oo, false);
    if (o.brows) {
      var bt = { angry: [1, -1], worried: [-1, 1], up: [0, 0], down: [0.6, -0.6] }[o.brows] || [0, 0];
      var by = -ry * 0.25 - er - (o.brows === 'up' ? 3 : 1.8);
      line(c, [rx * 0.18 - er, by + bt[0] * 1.2, rx * 0.18 + er, by + bt[1] * 1.2], 1.2);
      line(c, [rx * 0.74 - er * 0.8, by + bt[0], rx * 0.74 + er * 0.8, by + bt[1]], 1.1);
    }
    // 口（顔の前、下より）
    mouth(c, rx * 0.5, ry * 0.36, o, s === 1 ? 1.05 : 1.2);
    if (o.sweat) { c.beginPath(); c.moveTo(rx * 0.95, -ry * 0.75); c.quadraticCurveTo(rx * 0.95 - 2.2, -ry * 0.5, rx * 0.95, -ry * 0.4); c.quadraticCurveTo(rx * 0.95 + 2.2, -ry * 0.5, rx * 0.95, -ry * 0.75); c.fillStyle = TEAR; c.fill(); }
    c.restore();
    if (o.mark && o.fx !== false) mark(c, x + dir * 4, y - S.ry * sc - 9, o.mark, t);
    return true;
  }
  // 正面の姿（振り返りの途中）
  function drawFront(c, x, y, o, S, B, D, t, sc, kx, ky, oo) {
    var rx = S.rx * 0.82, ry = S.ry, er = S.er * 1.35;
    c.save(); c.translate(x, y); if (o.rot) c.rotate(+o.rot); c.scale(sc * kx, sc * ky);
    var fp = Math.sin(t * Math.PI * 2 * 1.3) * 0.25;
    // 尾の先（体のうしろから左右にのぞく）
    [-1, 1].forEach(function (sd) {
      c.save(); c.translate(sd * rx * 0.5, ry * 0.1); c.rotate(sd * (0.5 + fp));
      ell(c, 0, -ry * 0.75, 3, 5.5); c.fillStyle = B; c.fill(); c.lineWidth = 1.2; c.strokeStyle = FK; c.stroke(); c.restore();
    });
    // 背びれ
    c.beginPath(); c.moveTo(-2, -ry * 0.9); c.quadraticCurveTo(0, -ry - 6, 2, -ry * 0.9); c.closePath();
    c.fillStyle = B; c.fill(); c.lineWidth = 1.1; c.strokeStyle = FK; c.stroke();
    // 胸びれ
    [-1, 1].forEach(function (sd) {
      c.save(); c.translate(sd * rx * 0.92, ry * 0.25); c.rotate(sd * (0.6 + fp));
      ell(c, sd * 2.5, 0, 3.5, 2); c.fillStyle = B; c.fill(); c.lineWidth = 1; c.strokeStyle = FK; c.stroke(); c.restore();
    });
    [-1, 1].forEach(function (sd) {
      ell(c, sd * 3.5, ry + 1.5, 2.2, 3); c.fillStyle = FIN_LOW; c.fill(); c.lineWidth = 1; c.strokeStyle = FK; c.stroke();
    });
    ell(c, 0, 0, rx, ry); c.fillStyle = B; c.fill();
    c.save(); ell(c, 0, 0, rx, ry); c.clip();
    c.beginPath(); c.moveTo(-rx - 2, ry * 0.25); c.quadraticCurveTo(0, ry * 0.05, rx + 2, ry * 0.25); c.lineTo(rx + 2, ry + 2); c.lineTo(-rx - 2, ry + 2); c.closePath();
    c.fillStyle = BELLY; c.fill();
    ell(c, 0, -ry * 0.62, rx * 0.4, ry * 0.12); c.fillStyle = 'rgba(255,255,255,0.35)'; c.fill();
    c.restore();
    ell(c, 0, 0, rx, ry); c.lineWidth = 1.5; c.strokeStyle = FK; c.stroke();
    if (o.blush || o.cheeks) { [-1, 1].forEach(function (sd) { ell(c, sd * rx * 0.6, ry * 0.22, 2.4, 1.4); c.fillStyle = BLUSH; c.fill(); }); }
    var eo = merge1(oo, { look: o.look || 'front' });
    eye(c, -rx * 0.4, -ry * 0.22, er, eo); eye(c, rx * 0.4, -ry * 0.22, er, eo);
    mouth(c, 0, ry * 0.38, o, 1.1);
    c.restore();
    if (o.mark && o.fx !== false) mark(c, x + 6, y - S.ry * sc - 9, o.mark, t);
  }
  function merge1(a, b) { var r = {}, k; for (k in a) r[k] = a[k]; for (k in b) r[k] = b[k]; return r; }
  root.GoldfishVec = { drawFish: drawFish, can: can };
})(typeof window !== 'undefined' ? window : this);
