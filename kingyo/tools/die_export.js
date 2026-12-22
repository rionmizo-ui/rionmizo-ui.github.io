// die_export.js — sprites.js の死に際のコマ表（DIE、中割り後）を C++ の表（firmware/src/die_data.h）に書き出す
// node tools/die_export.js firmware/src/die_data.h
'use strict';
const fs = require('fs'), path = require('path'), Module = require('module');
const src = fs.readFileSync(path.join(__dirname, '../src/sprites.js'), 'utf8')
  .replace('DEATH_FRAMES: DIE_FRAMES,', 'DEATH_FRAMES: DIE_FRAMES, _DIE: DIE,');
const m = new Module('die'); m._compile(src, 'sprites_die.js'); const S = m.exports;
const DIE = S._DIE, FR = S.DEATH_FRAMES;

// drawDie が特別に扱う項目（それ以外は opts にそのまま入る）
const SPECIAL = { dx: 1, dy: 1, sc: 1, r: 1, a: 1, sx: 1, sy: 1, mix: 1, wipe: 1, beak: 1, wing: 1, spikes: 1, legK: 1, twin: 1, mound: 1, clipT: 1, clipB: 1, draw: 1, fx: 1, roll: 1, flap: 1 };
const FXN = [];   // 演出の名前（番号は出てきた順）
const fxId = n => { let i = FXN.indexOf(n); if (i < 0) { i = FXN.length; FXN.push(n); } return i; };
const optStr = o => Object.keys(o).filter(k => k[0] !== '_').map(k => {
  const v = o[k];
  if (typeof v === 'boolean' || v === null) return k + '=' + v;
  if (typeof v === 'number') return k + '=' + String(v);
  if (typeof v === 'string') { if (/\s/.test(v)) throw new Error('space in ' + k); return k + '=' + (v !== '' && !isNaN(+v) ? "'" + v + "'" : v); }
  throw new Error('opts value ' + k + ' ' + JSON.stringify(v));
}).join(' ');
const num = v => (v == null ? 'NAN' : (typeof v === 'number' ? (Number.isInteger(v) ? v + '.0' : String(v)) : (() => { throw new Error('num ' + v); })()));
const cstr = s => '"' + s.replace(/\\/g, '\\\\').replace(/"/g, '\\"') + '"';

// 死に際専用のパレット（RED_P など）は B の色で名前をつける（die.cpp の DIE_PALS と同じ名前）
const PALN = { '#ff4a3a': 'red', '#ffd83a': 'duck', '#6a9a3a': 'moss', '#ff2aa0': 'bug', '#ff5040': 'boil' };
const palName = p => { const n = PALN[p.B]; if (!n) throw new Error('unknown pal ' + JSON.stringify(p)); return n; };
const seqs = [], poses = [];
// ゲームから消した死に方：コマを本体に入れない（演出の番号がずれないよう、読むだけは読む）
const SKIP = ['hiccupfly', 'star', 'bird', 'knotted', 'flat', 'meteor', 'pigeon', 'duck', 'hermit'];
for (const k of Object.keys(DIE)) {
  const start = poses.length, skip = SKIP.includes(k);
  for (const P of DIE[k]) {
    const plain = {}; for (const q in P) if (!SPECIAL[q] && q[0] !== '_') plain[q] = P[q];
    if (P.flap != null) throw new Error('flap ' + k);
    let mix = 'nullptr', mixK = 'NAN';
    if (P.mix) { mix = cstr(typeof P.mix[0] === 'string' ? P.mix[0] : '@' + palName(P.mix[0])); mixK = num(P.mix[1]); }
    let wipe = 'nullptr', wipeK = 'NAN';
    if (P.wipe) { wipe = cstr(optStr(P.wipe[0])); wipeK = num(P.wipe[1]); if (P.wipe[0]._pal) throw new Error('wipe _pal ' + k); }
    const fx = (P.fx || []).map(f => '{' + fxId(f[0]) + ',' + (f[1] || 0) + '}');
    if (fx.length > 3) throw new Error('fx>3 ' + k);
    while (fx.length < 3) fx.push('{255,0}');
    const draw = P.draw == null ? 0 : { duck: 1, star: 2, eyeball: 3 }[P.draw];
    if (draw === undefined) throw new Error('draw ' + P.draw);
    poses.push('{' + [cstr(optStr(plain)), num(P.dx), num(P.dy), num(P.sc), num(P.r), num(P.a), num(P.sx), num(P.sy),
      num(P.roll), num(P.twin), num(P.legK), num(P.clipT), num(P.clipB), mix, mixK, wipe, wipeK,
      P.beak || 0, P.wing || 0, P.spikes || 0, P.mound ? 1 : 0, draw, P.t != null ? 1 : 0, P._pid || 0,
      '{' + fx.join(',') + '}'].join(', ') + '}');
  }
  if (skip) { poses.length = start; continue; }
  const F = FR[k];
  seqs.push('{' + [cstr(k), start, DIE[k].length, F.hold, F.fps || 12, F.sub || 1, F.keys || DIE[k].length].join(', ') + '}');
}
const L = [];
L.push('// die_data.h — tools/die_export.js が sprites.js の DIE（死に際のコマ、中割り後）から作る表（手で書きかえない）');
L.push('#pragma once');
L.push('#include "real.h"');
L.push('#include <math.h>');
L.push('#include <stdint.h>');
L.push('namespace kingyo {');
L.push('struct DieFxRef { uint8_t id; int8_t k; };');
L.push('struct DiePose {');
L.push('  const char* opts;   // 魚の opts（Opts::parse の形）');
L.push('  real dx, dy, sc, r, a, sx, sy, roll, twin, legK, clipT, clipB;   // NAN＝なし');
L.push('  const char* mix; real mixK; const char* wipe; real wipeK;');
L.push('  int8_t beak, wing, spikes, mound, draw, hasT; uint16_t pid;');
L.push('  DieFxRef fx[3];   // id 255＝なし');
L.push('};');
L.push('struct DieSeq { const char* k; uint16_t start, n, hold, fps, sub, keys; };');
L.push('enum DieFxId : uint8_t { ' + FXN.map(n => 'DFX_' + n).join(', ') + ', DFX_COUNT };');
L.push('static const char* const DIE_FX_NAMES[DFX_COUNT] = {' + FXN.map(cstr).join(', ') + '};');
L.push('static const int DIE_NSEQ = ' + seqs.length + ', DIE_NPOSE = ' + poses.length + ';');
L.push('static const DieSeq DIE_SEQ[' + seqs.length + '] = {');
L.push('  ' + seqs.join(',\n  '));
L.push('};');
L.push('static const DiePose DIE_POSE[' + poses.length + '] = {');
L.push('  ' + poses.join(',\n  '));
L.push('};');
L.push('}  // namespace kingyo');
fs.writeFileSync(process.argv[2], L.join('\n') + '\n');
console.log('seqs', seqs.length, 'poses', poses.length, 'fx', FXN.join(' '));
