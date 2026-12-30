// fakecanvas.js — ESP32 版（firmware/src/canvas.cpp）と同じ塗り方をする、node 用の偽 canvas
// ドットの中心が図形に入れば塗る／ぼかしなし／アルファは 8bit に丸めて混ぜる。文字は描かない（幅 0）。
// 本体版の C++ が JS 版と1ドットずつ同じ絵を出すかを確かめるための「答え」を作る。
'use strict';
const W = 160, H = 240;

function parseColor(s) {
  if (typeof s !== 'string') return { rgb: 0, a: 1 };
  s = s.trim();
  if (s[0] === '#') {
    let h = s.slice(1);
    if (h.length === 3) h = h.split('').map(c => c + c).join('');
    return { rgb: parseInt(h.slice(0, 6), 16), a: 1 };
  }
  const m = s.match(/^rgba?\(([^)]*)\)$/);
  if (m) {
    const p = m[1].split(',').map(x => parseFloat(x));
    return { rgb: ((p[0] & 255) << 16) | ((p[1] & 255) << 8) | (p[2] & 255), a: p.length > 3 ? p[3] : 1 };
  }
  const named = { white: 0xffffff, black: 0, red: 0xff0000 };
  return { rgb: named[s] || 0, a: 1 };
}

class FakeCtx {
  constructor() {
    this.fb = new Uint32Array(W * H);
    this.m = [1, 0, 0, 1, 0, 0];
    this.globalAlpha = 1;
    this._fill = { rgb: 0, a: 1 }; this._fillStr = '#000000';
    this.textAlign = 'left'; this.textBaseline = 'alphabetic'; this.font = '10px sans-serif';
    this.imageSmoothingEnabled = false;
    this.globalCompositeOperation = 'source-over';
    this.stack = []; this.clipMask = null; this.path = [];
    this.canvas = { width: W, height: H };
  }
  set fillStyle(v) { this._fillStr = v; this._fill = parseColor(v); }
  get fillStyle() { return this._fillStr; }
  set strokeStyle(v) {} get strokeStyle() { return '#000'; }
  save() { this.stack.push({ m: this.m.slice(), ga: this.globalAlpha, f: this._fill, fs: this._fillStr, ta: this.textAlign, tb: this.textBaseline, font: this.font, clip: this.clipMask }); }
  restore() {
    const s = this.stack.pop(); if (!s) return;
    this.m = s.m; this.globalAlpha = s.ga; this._fill = s.f; this._fillStr = s.fs; this.textAlign = s.ta; this.textBaseline = s.tb; this.font = s.font; this.clipMask = s.clip;
  }
  setTransform(a, b, c, d, e, f) { this.m = [a, b, c, d, e, f]; }
  resetTransform() { this.m = [1, 0, 0, 1, 0, 0]; }
  translate(x, y) { const m = this.m; m[4] += m[0] * x + m[2] * y; m[5] += m[1] * x + m[3] * y; }
  scale(x, y) { const m = this.m; m[0] *= x; m[1] *= x; m[2] *= y; m[3] *= y; }
  rotate(r) {
    const c = Math.cos(r), s = Math.sin(r), m = this.m, a = m[0], b = m[1], cc = m[2], d = m[3];
    m[0] = a * c + cc * s; m[1] = b * c + d * s; m[2] = a * -s + cc * c; m[3] = b * -s + d * c;
  }
  _blend(x, y, rgb, a) {
    if (this.clipMask && !this.clipMask[y * W + x]) return;
    const i = y * W + x;
    if (a >= 1) { this.fb[i] = rgb; return; }
    const a8 = Math.floor(a * 255 + 0.5); if (a8 <= 0) return;
    const d = this.fb[i], ia = 255 - a8;
    const r = Math.floor((((rgb >> 16) & 255) * a8 + ((d >> 16) & 255) * ia + 127) / 255);
    const g = Math.floor((((rgb >> 8) & 255) * a8 + ((d >> 8) & 255) * ia + 127) / 255);
    const b = Math.floor(((rgb & 255) * a8 + (d & 255) * ia + 127) / 255);
    this.fb[i] = (r << 16) | (g << 8) | b;
  }
  clearRect() { this.fb.fill(0); }
  fillRect(x, y, w, h) {
    const a = this._fill.a * this.globalAlpha, m = this.m, rgb = this._fill.rgb;
    if (a <= 0 || w === 0 || h === 0) return;
    const span = (p, q) => { if (p > q) { const t = p; p = q; q = t; } return [Math.ceil(p - 0.5), Math.ceil(q - 0.5)]; };
    if (m[1] === 0 && m[2] === 0) {
      let [x0, x1] = span(m[0] * x + m[4], m[0] * (x + w) + m[4]);
      let [y0, y1] = span(m[3] * y + m[5], m[3] * (y + h) + m[5]);
      x0 = Math.max(0, x0); x1 = Math.min(W, x1); y0 = Math.max(0, y0); y1 = Math.min(H, y1);
      for (let yy = y0; yy < y1; yy++) for (let xx = x0; xx < x1; xx++) this._blend(xx, yy, rgb, a);
      return;
    }
    const xs = [x, x + w, x, x + w], ys = [y, y, y + h, y + h];
    let mnx = 1e9, mny = 1e9, mxx = -1e9, mxy = -1e9;
    for (let i = 0; i < 4; i++) {
      const X = m[0] * xs[i] + m[2] * ys[i] + m[4], Y = m[1] * xs[i] + m[3] * ys[i] + m[5];
      mnx = Math.min(mnx, X); mxx = Math.max(mxx, X); mny = Math.min(mny, Y); mxy = Math.max(mxy, Y);
    }
    const det = m[0] * m[3] - m[1] * m[2]; if (det === 0) return;
    const ia = m[3] / det, ib = -m[1] / det, ic = -m[2] / det, id = m[0] / det;
    const lx0 = w < 0 ? x + w : x, lx1 = w < 0 ? x : x + w, ly0 = h < 0 ? y + h : y, ly1 = h < 0 ? y : y + h;
    for (let py = Math.floor(mny); py <= Math.ceil(mxy); py++) {
      if (py < 0 || py >= H) continue;
      for (let px = Math.floor(mnx); px <= Math.ceil(mxx); px++) {
        if (px < 0 || px >= W) continue;
        const dx = px + 0.5 - m[4], dy = py + 0.5 - m[5], lx = ia * dx + ic * dy, ly = ib * dx + id * dy;
        if (lx >= lx0 && lx < lx1 && ly >= ly0 && ly < ly1) this._blend(px, py, rgb, a);
      }
    }
  }
  beginPath() { this.path = []; }
  moveTo() {}
  closePath() {}
  rect(x, y, w, h) { this.path.push({ k: 0, a: x, b: y, c: w, d: h, m: this.m.slice() }); }
  arc(x, y, r) { this.path.push({ k: 1, a: x, b: y, c: r, m: this.m.slice() }); }
  clip() {
    const mk = new Uint8Array(W * H);
    for (const p of this.path) {
      const t = p.m;
      if (p.k === 0) {
        const span = (a, b) => { if (a > b) { const q = a; a = b; b = q; } return [Math.ceil(a - 0.5), Math.ceil(b - 0.5)]; };
        const [x0, x1] = span(t[0] * p.a + t[4], t[0] * (p.a + p.c) + t[4]);
        const [y0, y1] = span(t[3] * p.b + t[5], t[3] * (p.b + p.d) + t[5]);
        for (let y = Math.max(0, y0); y < y1 && y < H; y++) for (let x = Math.max(0, x0); x < x1 && x < W; x++) mk[y * W + x] = 1;
      } else {
        const cx = t[0] * p.a + t[2] * p.b + t[4], cy = t[1] * p.a + t[3] * p.b + t[5];
        const r = p.c * Math.sqrt(Math.abs(t[0] * t[3] - t[1] * t[2]));
        for (let y = Math.max(0, Math.floor(cy - r - 1)); y <= Math.ceil(cy + r + 1) && y < H; y++)
          for (let x = Math.max(0, Math.floor(cx - r - 1)); x <= Math.ceil(cx + r + 1) && x < W; x++) {
            const dx = x + 0.5 - cx, dy = y + 0.5 - cy; if (dx * dx + dy * dy <= r * r) mk[y * W + x] = 1;
          }
      }
    }
    if (this.clipMask) for (let i = 0; i < W * H; i++) mk[i] &= this.clipMask[i];
    this.clipMask = mk;
  }
  fill() {}
  stroke() {}
  fillText() {}
  strokeText() {}
  measureText() { return { width: 0 }; }
  createRadialGradient() { return { addColorStop() {} }; }
  createLinearGradient() { return { addColorStop() {} }; }
  getImageData() { return { data: new Uint8ClampedArray(4) }; }
  putImageData() {}
  drawImage() { /* 画像は別に確かめる */ }
}

module.exports = { FakeCtx, W, H, parseColor };
